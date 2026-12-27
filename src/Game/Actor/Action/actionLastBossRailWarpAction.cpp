// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossRailWarpAction.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "random/seadRandom.h"

namespace uking::action {

namespace {

struct RailWarpMatrix33Raw {
    be<u32> m[9]{};
};
BOTW_CHECK_SIZE(RailWarpMatrix33Raw, 0x24);

struct RailWarpMatrix34Raw {
    be<u32> m[12]{};
};
BOTW_CHECK_SIZE(RailWarpMatrix34Raw, 0x30);

void copyVec3Words(void* dst, const void* src) {
    be<u32> words[3]{};
    std::memcpy(words, src, sizeof(words));
    std::memcpy(dst, words, sizeof(words));
}

f32 invSqrtConst(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    const f32 corr = -std::fmaf(est_sq, x, -three);
    return corr * half_est;
}

f32 scaledInvSqrtConst(f32 x, f32 scale, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 scaled_est = static_cast<f32>(est * static_cast<f64>(scale)) * half;
    const f32 corr = -std::fmaf(est_sq, x, -three);
    return corr * scaled_est;
}

f32 getRailWarpDeltaTime() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* dt_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(dt_ptr, 0);
}

bool isLastBossActor(void* actor) {
    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x100782e4u);
    }
    return actor != nullptr &&
           detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<void>(0x10488f38u)) != 0u;
}

void extractBasisYFromDir(sead::Vector3f& out_dir, const sead::Vector3f& target_dir) {
    botw::GuestLocal<sead::Vector3f> dir_in{};
    copyVec3Words(dir_in.ptr(), &target_dir);
    botw::GuestLocal<RailWarpMatrix33Raw> mat{};
    botw::abi::call<void>(0x020344ecu, mat.ptr(), dir_in.ptr());
    out_dir.x = std::bit_cast<f32>(static_cast<u32>(mat->m[1]));
    out_dir.y = std::bit_cast<f32>(static_cast<u32>(mat->m[4]));
    out_dir.z = std::bit_cast<f32>(static_cast<u32>(mat->m[7]));
}

void applyRailWarpBodyMatrix(void* body, const be<u32>* rot, const sead::Vector3f& pos) {
    botw::GuestLocal<RailWarpMatrix34Raw> out_mtx{};
    out_mtx->m[0] = rot[0];
    out_mtx->m[1] = rot[1];
    out_mtx->m[2] = rot[2];
    out_mtx->m[3] = std::bit_cast<u32>(static_cast<f32>(pos.x));
    out_mtx->m[4] = rot[3];
    out_mtx->m[5] = rot[4];
    out_mtx->m[6] = rot[5];
    out_mtx->m[7] = std::bit_cast<u32>(static_cast<f32>(pos.y));
    out_mtx->m[8] = rot[6];
    out_mtx->m[9] = rot[7];
    out_mtx->m[10] = rot[8];
    out_mtx->m[11] = std::bit_cast<u32>(static_cast<f32>(pos.z));
    botw::abi::call<void>(0x0344b07cu, body, out_mtx.ptr());
}

bool computeWarpStep(sead::Vector3f& out_pos, const sead::Vector3f& actor_pos,
                     const sead::Vector3f& dst_pos, f32 rate, f32 speed_scale, f32 pow_base,
                     f32 one_val, f32 min_speed, f32 zero_eps, f32 half, f32 three) {
    const f32 dt_blend = getRailWarpDeltaTime();
    const f32 move_blend = one_val - botw::abi::call<f32>(0x0421067cu, pow_base, dt_blend);
    const f32 dt_max = getRailWarpDeltaTime();
    const f32 max_step = (speed_scale * rate) * dt_max;
    const f32 dt_min = getRailWarpDeltaTime();
    const f32 min_step = min_speed * dt_min;

    botw::GuestLocal<sead::Vector3f> delta{};
    delta->x = static_cast<f32>(dst_pos.x) - static_cast<f32>(actor_pos.x);
    delta->y = static_cast<f32>(dst_pos.y) - static_cast<f32>(actor_pos.y);
    delta->z = static_cast<f32>(dst_pos.z) - static_cast<f32>(actor_pos.z);

    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, delta.ptr());
    if (!(dist > min_step)) {
        out_pos.x = dst_pos.x;
        out_pos.y = dst_pos.y;
        out_pos.z = dst_pos.z;
        return true;
    }

    const f32 step_dist = botw::abi::call<f32>(0x03c6fcf0u, delta.ptr()) * move_blend;
    if (step_dist > max_step) {
        const f32 dx = static_cast<f32>(delta->x);
        const f32 dy = static_cast<f32>(delta->y);
        const f32 dz = static_cast<f32>(delta->z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (len_sq > zero_eps) {
            const f32 scale = scaledInvSqrtConst(len_sq, max_step, half, three);
            delta->x = dx * scale;
            delta->y = dy * scale;
            delta->z = dz * scale;
        }
    } else if (step_dist < min_step) {
        const f32 dx = static_cast<f32>(delta->x);
        const f32 dy = static_cast<f32>(delta->y);
        const f32 dz = static_cast<f32>(delta->z);
        const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (len_sq > zero_eps) {
            const f32 scale = scaledInvSqrtConst(len_sq, min_step, half, three);
            delta->x = dx * scale;
            delta->y = dy * scale;
            delta->z = dz * scale;
        }
    } else {
        delta->x = static_cast<f32>(delta->x) * move_blend;
        delta->y = static_cast<f32>(delta->y) * move_blend;
        delta->z = static_cast<f32>(delta->z) * move_blend;
    }

    out_pos.x = static_cast<f32>(actor_pos.x) + static_cast<f32>(delta->x);
    out_pos.y = static_cast<f32>(actor_pos.y) + static_cast<f32>(delta->y);
    out_pos.z = static_cast<f32>(actor_pos.z) + static_cast<f32>(delta->z);
    return false;
}

} // namespace

void LastBossRailWarpAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x0344bac4u, body);
    botw::abi::call<void>(0x03448a68u, body, 0u);
    botw::abi::call<void>(0x0344e9e0u, body, 0u);

    if (void* sub = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub != nullptr) {
        constexpr std::array<u32, 10> kIds = {8u, 2u, 10u, 9u, 4u, 13u, 3u, 0u, 1u, 5u};
        botw::GuestLocal<std::array<be<u32>, 10>> ids{};
        for (std::size_t i = 0; i < kIds.size(); ++i) {
            (*ids.ptr())[i] = kIds[i];
            botw::abi::call<void>(0x034c0d48u, sub, &(*ids.ptr())[i]);
        }
    }

    botw::abi::call<void>(0x02c1a5fcu, detail::ptrOf(mActor));

    const f32 zero_eps = detail::readGlobal<f32>(0x1007830cu);
    void* rail_mgr = detail::readPtr(detail::ptrOf(mActor), 0x4fc);
    if (rail_mgr == nullptr || botw::abi::call<void*>(0x0313834cu, rail_mgr) == nullptr) {
        setFailed();
        mRate = zero_eps;
        botw::abi::call<void>(0x02b7f998u, mRotMtx, detail::ptrOf(mActor));
        return;
    }

    const s32 rail_idx = static_cast<s32>(*detail::ptrOf(mRailIndex_d));
    void* rail_arr = botw::abi::call<void*>(0x0313834cu, rail_mgr);
    void* rail = detail::readPtr(rail_arr, rail_idx * 4);
    if (rail == nullptr) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const bool keep_current =
        isLastBossActor(actor) &&
        botw::abi::call<u32>(0x02476240u, actor, detail::readGlobal<f32>(0x100bf834u)) != 0u;

    botw::GuestLocal<sead::Vector3f> dir{};
    if (!keep_current) {
        const s32 num_points = botw::abi::call<s32>(0x0314dae8u, rail);
        const void* target_ptr = detail::ptrOf(mTargetPos_d);
        const f32 tx = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x0));
        const f32 tz = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x8));

        s32 best_idx[3]{};
        f32 best_dist[3]{};
        f32 max_dist = zero_eps;
        for (s32 i = 0; i < num_points; ++i) {
            const void* pt = botw::abi::call<const void*>(0x0314dba0u, rail, i);
            const f32 px = std::bit_cast<f32>(detail::readField<u32>(pt, 0x0));
            const f32 pz = std::bit_cast<f32>(detail::readField<u32>(pt, 0x8));
            const f32 dx = px - tx;
            const f32 dz = pz - tz;
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            if (i < 3) {
                best_idx[i] = i;
                best_dist[i] = dist_sq;
                if (max_dist < dist_sq)
                    max_dist = dist_sq;
            } else if (!(max_dist < dist_sq)) {
                f32 cur_dist = dist_sq;
                s32 cur_idx = i;
                for (s32 j = 0; j < 3; ++j) {
                    if (best_dist[j] > cur_dist) {
                        const f32 prev_dist = best_dist[j];
                        best_dist[j] = cur_dist;
                        cur_dist = prev_dist;
                        const s32 prev_idx = best_idx[j];
                        best_idx[j] = cur_idx;
                        cur_idx = prev_idx;
                    }
                }
            }
        }

        auto* rng = detail::readGlobalPtr<sead::Random>(0x1046c948u);
        u32 pick = rng->getU32(3u);
        if (best_idx[pick] == static_cast<s32>(mCurRailIdx)) {
            ++pick;
            if (pick >= 3u)
                pick = 0u;
        }
        mCurRailIdx = best_idx[pick];
    }

    const void* pos_ptr =
        botw::abi::call<const void*>(0x0314dba0u, rail, static_cast<s32>(mCurRailIdx));
    copyVec3Words(&mTargetPos, pos_ptr);
    const void* dir_ptr =
        botw::abi::call<const void*>(0x0314db80u, rail, static_cast<s32>(mCurRailIdx));
    copyVec3Words(&mTargetDir, dir_ptr);
    extractBasisYFromDir(*dir.ptr(), mTargetDir);

    const f32 half = detail::readGlobal<f32>(0x10078310u);
    const f32 three = detail::readGlobal<f32>(0x10078314u);
    const f32 dx = static_cast<f32>(dir->x);
    const f32 dy = static_cast<f32>(dir->y);
    const f32 dz = static_cast<f32>(dir->z);
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (len_sq > zero_eps) {
        const f32 scale = invSqrtConst(len_sq, half, three);
        dir->x = dx * scale;
        dir->y = dy * scale;
        dir->z = dz * scale;
    }

    const f32 y_off = static_cast<f32>(*detail::ptrOf(mYOffset_s));
    const f32 nx = static_cast<f32>(dir->x);
    const f32 ny = static_cast<f32>(dir->y);
    const f32 nz = static_cast<f32>(dir->z);
    mTargetPos.x = static_cast<f32>(mTargetPos.x) + nx * y_off;
    mTargetPos.y = static_cast<f32>(mTargetPos.y) + ny * y_off;
    mTargetPos.z = static_cast<f32>(mTargetPos.z) + nz * y_off;
    botw::abi::call<void>(0x0344a2d0u, body, dir.ptr());

    const f32 grav_len = botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(body, 0x40));
    const f32 neg_len = -grav_len;
    dir->x = nx * neg_len;
    dir->y = ny * neg_len;
    dir->z = -(nz * grav_len);
    botw::abi::call<void>(0x0344a2fcu, body, dir.ptr());

    const f32 warp_time = static_cast<f32>(*detail::ptrOf(mWarpTime_s));
    const f32 t = !(warp_time < zero_eps) ? warp_time : detail::readGlobal<f32>(0x10078318u);
    mTimer = t;
    mMaxTimer = t;
    mFloat34 = detail::readGlobal<f32>(0x1007831cu);
    mRate = zero_eps;
    mIsWarping = true;
    botw::abi::call<void>(0x02b7f998u, mRotMtx, detail::ptrOf(mActor));
}

void LastBossRailWarpAction::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    const f32 zero_eps = detail::readGlobal<f32>(0x1007830cu);
    const f32 warp_time = static_cast<f32>(*detail::ptrOf(mWarpTime_s));
    bool can_finish = !(!(warp_time > zero_eps) && detail::readBool(mIsWarping));

    const f32 half = detail::readGlobal<f32>(0x10078310u);
    const f32 three = detail::readGlobal<f32>(0x10078314u);
    const void* world_up = detail::globalPtr<void>(0x10549de8u);

    if (detail::readBool(mIsWarping)) {
        void* actor = detail::ptrOf(mActor);
        sead::Vector3f actor_pos{};
        actor_pos.x = detail::readField<f32>(actor, 0x204);
        actor_pos.y = detail::readField<f32>(actor, 0x214);
        actor_pos.z = detail::readField<f32>(actor, 0x224);

        botw::GuestLocal<sead::Vector3f> init_delta{};
        init_delta->x = static_cast<f32>(mTargetPos.x) - static_cast<f32>(actor_pos.x);
        init_delta->y = static_cast<f32>(mTargetPos.y) - static_cast<f32>(actor_pos.y);
        init_delta->z = static_cast<f32>(mTargetPos.z) - static_cast<f32>(actor_pos.z);
        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, init_delta.ptr());

        const f32 dt_rate = getRailWarpDeltaTime();
        const f32 one_val = detail::readGlobal<f32>(0x10078320u);
        const f32 accel = detail::readGlobal<f32>(0x10078324u);
        botw::abi::call<void>(0x02034490u, &mRate, one_val, accel * dt_rate);
        const f32 rate = static_cast<f32>(mRate);
        const f32 min_speed = detail::readGlobal<f32>(0x10078330u);

        sead::Vector3f pos{};
        if (dist > detail::readGlobal<f32>(0x10078328u)) {
            can_finish = computeWarpStep(pos, actor_pos, mTargetPos, rate + rate, 1.0f,
                                         detail::readGlobal<f32>(0x1007832cu), one_val, min_speed,
                                         zero_eps, half, three);
        } else if (dist < detail::readGlobal<f32>(0x10078334u)) {
            can_finish = computeWarpStep(pos, actor_pos, mTargetPos, rate, 1.0f,
                                         detail::readGlobal<f32>(0x10078338u), one_val, min_speed,
                                         zero_eps, half, three);
        } else {
            can_finish = computeWarpStep(pos, actor_pos, mTargetPos, rate, 1.0f,
                                         detail::readGlobal<f32>(0x1007833cu), one_val, min_speed,
                                         zero_eps, half, three);
        }

        botw::abi::call<void>(0x02b7f8a0u, mRotMtx, detail::ptrOf(mActor));
        const f32 turn_a = detail::readGlobal<f32>(0x10078340u);
        const f32 turn_b = detail::readGlobal<f32>(0x10078344u);
        const f32 turn_c = detail::readGlobal<f32>(0x10078348u);
        if (!detail::readBool(*detail::ptrOf(mIsTurnToPlayer_s))) {
            botw::GuestLocal<RailWarpMatrix33Raw> target_rot{};
            botw::abi::call<void>(0x020344ecu, target_rot.ptr(), &mTargetDir);
            botw::abi::call<void>(0x02b7fcf4u, mRotMtx, target_rot.ptr(), turn_a, turn_b, turn_c);
        } else {
            const void* target_ptr = detail::ptrOf(mTargetPos_d);
            botw::GuestLocal<sead::Vector3f> dir{};
            dir->x = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x0)) -
                     static_cast<f32>(mTargetPos.x);
            dir->y = zero_eps;
            dir->z = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x8)) -
                     static_cast<f32>(mTargetPos.z);
            const f32 dx = static_cast<f32>(dir->x);
            const f32 dz = static_cast<f32>(dir->z);
            const f32 len_sq = std::fmaf(dx, dx, dz * dz);
            if (len_sq > zero_eps) {
                const f32 scale = invSqrtConst(len_sq, half, three);
                dir->x = dx * scale;
                dir->y = zero_eps * scale;
                dir->z = dz * scale;
            }
            botw::abi::call<void>(0x02b7fe28u, mRotMtx, dir.ptr(), world_up, 1u, turn_a, turn_b,
                                  turn_c);
        }
        applyRailWarpBodyMatrix(body, mRotMtx, pos);
    }

    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (static_cast<f32>(mTimer) > detail::readGlobal<f32>(0x1007834cu) || !can_finish)
        return;

    botw::abi::call<void>(0x0344bafcu, body);
    if (void* sub = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub != nullptr)
        botw::abi::call<void>(0x034c0e98u, sub);
    if (void* obj = botw::abi::call<void*>(0x0344c5c4u, body); obj != nullptr) {
        if (void* sub = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub != nullptr) {
            botw::GuestLocal<be<u32>> flag(16u);
            botw::abi::call<void>(0x034875c8u, obj, flag.ptr(), detail::readField<u32>(sub, 0xd8));
        }
    }

    if (detail::readBool(mIsWarping)) {
        const f32 reset_timer = detail::readGlobal<f32>(0x10078350u);
        const f32 reset_f34 = detail::readGlobal<f32>(0x1007831cu);
        mIsWarping = false;
        mFloat34 = reset_f34;
        mTimer = reset_timer;
        mMaxTimer = reset_timer;

        botw::GuestLocal<RailWarpMatrix34Raw> out_mtx{};
        if (detail::readBool(*detail::ptrOf(mIsTurnToPlayer_s))) {
            const void* target_ptr = detail::ptrOf(mTargetPos_d);
            botw::GuestLocal<sead::Vector3f> dir{};
            dir->x = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x0)) -
                     static_cast<f32>(mTargetPos.x);
            dir->y = zero_eps;
            dir->z = std::bit_cast<f32>(detail::readField<u32>(target_ptr, 0x8)) -
                     static_cast<f32>(mTargetPos.z);
            const f32 dx = static_cast<f32>(dir->x);
            const f32 dz = static_cast<f32>(dir->z);
            const f32 len_sq = std::fmaf(dx, dx, dz * dz);
            if (len_sq > zero_eps) {
                const f32 scale = invSqrtConst(len_sq, half, three);
                dir->x = dx * scale;
                dir->y = zero_eps * scale;
                dir->z = dz * scale;
            }
            botw::abi::call<void>(0x037d045cu, out_mtx.ptr(), dir.ptr(), world_up, &mTargetPos, 0u);
        } else {
            botw::abi::call<void>(0x02000afcu, out_mtx.ptr(), &mTargetDir, &mTargetPos);
        }
        botw::abi::call<void>(0x0344b964u, body, out_mtx.ptr());
        botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr<void>(0x10549dd0u));
        if (detail::readBool(*detail::ptrOf(mIsUpdateHomePos_s)))
            botw::abi::call<void>(0x037986e4u, detail::ptrOf(mActor), out_mtx.ptr());
        return;
    }

    void* actor = detail::ptrOf(mActor);
    if (isLastBossActor(actor)) {
        if (void* xlink = detail::readPtr(actor, 0xe8c);
            xlink != nullptr &&
            detail::readField<u32>(xlink, 0x0c) == detail::readField<u32>(actor, 0xe90)) {
            void* user = detail::readPtr(xlink, 0x10);
            const void* key = detail::globalPtr<void>(0x100782f4u);
            botw::abi::call<void>(0x03b9f470u, user, key,
                                  detail::readField<u32>(detail::readPtr(xlink, 0x14), 0));
            void* xlink2 = detail::readPtr(actor, 0xe8c);
            botw::abi::call<void>(0x03ba12a8u, user, xlink2, key,
                                  detail::readField<u32>(detail::readPtr(xlink2, 0x14), 0));
            botw::abi::call<void>(0x03b95ad8u, detail::readPtr(actor, 0xe8c), 0xffffffffu);
        }
    }
    botw::abi::call<void>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr<void>(0x10078354u));
    setFinished();
}

bool LastBossRailWarpAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489908u, 0x10489904u, 0x10078294u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078284u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078274u>>(type);
}

bool LastBossRailWarpAction::init_(sead::Heap* heap) { return true; }

void LastBossRailWarpAction::loadParams_() {
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsUpdateHomePos_s, "IsUpdateHomePos");
    getStaticParam(&mIsTurnToPlayer_s, "IsTurnToPlayer");
    getDynamicParam(&mRailIndex_d, "RailIndex");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022db4a4, &LastBossRailWarpAction::enter_);
BOTW_EXPORT(0x022dbc2c, &LastBossRailWarpAction::calc_);
BOTW_EXPORT(0x022dd710, &LastBossRailWarpAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022db448, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022db49c, &LastBossRailWarpAction::init_);
BOTW_EXPORT(0x022dcac8, &LastBossRailWarpAction::loadParams_);

} // namespace uking::action
