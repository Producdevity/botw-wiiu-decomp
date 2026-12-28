// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossMove.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SiteBossMoveActorView {
    BOTW_PAD(0x00, 0x25c);
    sead::Vector3f mVel;
};
BOTW_CHECK_OFFSET(SiteBossMoveActorView, mVel, 0x25c);

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

f32 invSqrtConst(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

void copyVec3Raw(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

void normalizeVec3(sead::Vector3f& vec, f32 zero, f32 half, f32 three) {
    const f32 vx = static_cast<f32>(vec.x);
    const f32 vy = static_cast<f32>(vec.y);
    const f32 vz = static_cast<f32>(vec.z);
    const f32 sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (sq > zero) {
        const f32 inv = invSqrtConst(sq, half, three);
        vec.x = vx * inv;
        vec.y = vy * inv;
        vec.z = vz * inv;
    }
}

f32 readCoreDt(u32 table_offset) {
    void* sys = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const u32 idx = (slot < 3u) ? slot : 0u;
    void* entry = detail::readPtr(sys, static_cast<s32>(table_offset + idx * 4u));
    return detail::readField<f32>(entry, 0x0);
}

} // namespace

void SiteBossMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor)) == 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u,
                          detail::readGlobal<f32>(0x100a2dd4u));

    auto* actor = reinterpret_cast<SiteBossMoveActorView*>(detail::ptrOf(mActor));
    mPrevVel.x = static_cast<f32>(actor->mVel.x);
    mPrevVel.y = static_cast<f32>(actor->mVel.y);
    mPrevVel.z = static_cast<f32>(actor->mVel.z);
    mSpeedVal = botw::abi::call<f32>(0x03c6fcf0u, &actor->mVel);
    botw::abi::call<void>(0x02b7f998u, mSub50, detail::ptrOf(mActor), 1u);

    auto* dst = detail::ptrOf(mMoveDstPos_d);
    mMoveDst.x = static_cast<f32>(dst->x);
    mMoveDst.y = static_cast<f32>(dst->y);
    mMoveDst.z = static_cast<f32>(dst->z);
    mFlags.set(Flag_Changeable);
    mElapsed = detail::readGlobal<f32>(0x100a2dd0u);
}

void SiteBossMove::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, mSub50, detail::ptrOf(mActor));

    botw::GuestLocal<std::array<be<u32>, 12>> actor_mtx{};
    const void* actor_src = detail::fieldPtr<const void>(detail::ptrOf(mActor), 0x1f8);
    for (u32 i = 0; i < 12u; ++i)
        (*actor_mtx.ptr())[i] = detail::readField<u32>(actor_src, static_cast<s32>(i * 4u));

    botw::GuestLocal<sead::Vector3f> up_vec{};
    copyVec3Raw(up_vec.ptr(), detail::globalPtr<const void>(0x10549de8u));

    botw::GuestLocal<sead::Vector3f> actor_pos{};
    actor_pos->x = std::bit_cast<f32>(static_cast<u32>((*actor_mtx.ptr())[3]));
    actor_pos->y = std::bit_cast<f32>(static_cast<u32>((*actor_mtx.ptr())[7]));
    actor_pos->z = std::bit_cast<f32>(static_cast<u32>((*actor_mtx.ptr())[11]));

    botw::GuestLocal<sead::Vector3f> dir_to_target{};
    copyVec3Raw(dir_to_target.ptr(), detail::ptrOf(mTargetPos_d));
    dir_to_target->x = static_cast<f32>(dir_to_target->x) - static_cast<f32>(actor_pos->x);
    dir_to_target->y = static_cast<f32>(dir_to_target->y) - static_cast<f32>(actor_pos->y);
    dir_to_target->z = static_cast<f32>(dir_to_target->z) - static_cast<f32>(actor_pos->z);
    botw::abi::call<void>(0x037cfcc4u, dir_to_target.ptr(), dir_to_target.ptr(), up_vec.ptr());

    const f32 half = detail::readGlobal<f32>(0x100a2ddcu);
    const f32 zero = detail::readGlobal<f32>(0x100a2dd0u);
    const f32 three = detail::readGlobal<f32>(0x100a2dd8u);
    normalizeVec3(*dir_to_target.ptr(), zero, half, three);

    botw::abi::call<void>(0x02b7fe28u, mSub50, dir_to_target.ptr(), up_vec.ptr(),
                          static_cast<f32>(*detail::ptrOf(mRotateRate_s)),
                          detail::readGlobal<f32>(0x100a2de0u),
                          detail::readGlobal<f32>(0x100a2de4u), 1u);

    botw::GuestLocal<sead::Vector3f> next_pos{};
    copyVec3Raw(next_pos.ptr(), actor_pos.ptr());

    botw::GuestLocal<sead::Vector3f> dst_copy{};
    copyVec3Raw(dst_copy.ptr(), detail::ptrOf(mMoveDstPos_d));

    botw::GuestLocal<sead::Vector3f> move_dir{};
    copyVec3Raw(move_dir.ptr(), dst_copy.ptr());
    move_dir->x = static_cast<f32>(move_dir->x) - static_cast<f32>(actor_pos->x);
    move_dir->y = static_cast<f32>(move_dir->y) - static_cast<f32>(actor_pos->y);
    move_dir->z = static_cast<f32>(move_dir->z) - static_cast<f32>(actor_pos->z);
    normalizeVec3(*move_dir.ptr(), zero, half, three);

    const void* dst_ptr = detail::ptrOf(mMoveDstPos_d);
    const f32 eps_lo = detail::readGlobal<f32>(0x100a2de8u);
    const f32 eps_hi = detail::readGlobal<f32>(0x100a2decu);
    const f32 dx_dst = static_cast<f32>(mMoveDst.x) - detail::readField<f32>(dst_ptr, 0x0);
    const f32 dy_dst = static_cast<f32>(mMoveDst.y) - detail::readField<f32>(dst_ptr, 0x4);
    const f32 dz_dst = static_cast<f32>(mMoveDst.z) - detail::readField<f32>(dst_ptr, 0x8);
    const bool dst_changed = (eps_lo > dx_dst || dx_dst > eps_hi) ||
                             (eps_lo > dy_dst || dy_dst > eps_hi) ||
                             (eps_lo > dz_dst || dz_dst > eps_hi);

    if (dst_changed) {
        botw::GuestLocal<sead::Vector3f> vec_cur{};
        copyVec3Raw(vec_cur.ptr(), &mMoveDst);
        vec_cur->x = static_cast<f32>(vec_cur->x) - static_cast<f32>(actor_pos->x);
        vec_cur->y = static_cast<f32>(vec_cur->y) - static_cast<f32>(actor_pos->y);
        vec_cur->z = static_cast<f32>(vec_cur->z) - static_cast<f32>(actor_pos->z);
        normalizeVec3(*vec_cur.ptr(), zero, half, three);

        const f32 blend_k = detail::readGlobal<f32>(0x100a2df0u);
        const f32 bx =
            (static_cast<f32>(vec_cur->x) * three + static_cast<f32>(move_dir->x)) * blend_k;
        const f32 by =
            (static_cast<f32>(vec_cur->y) * three + static_cast<f32>(move_dir->y)) * blend_k;
        const f32 bz =
            (static_cast<f32>(vec_cur->z) * three + static_cast<f32>(move_dir->z)) * blend_k;
        vec_cur->x = bx;
        vec_cur->y = by;
        vec_cur->z = bz;

        const f32 speed_param = static_cast<f32>(*detail::ptrOf(mSpeed_s));
        const f32 mx = ((bx * speed_param) * three) + static_cast<f32>(actor_pos->x);
        const f32 my = ((by * speed_param) * three) + static_cast<f32>(actor_pos->y);
        const f32 mz = ((bz * speed_param) * three) + static_cast<f32>(actor_pos->z);
        mMoveDst.x = mx;
        mMoveDst.y = my;
        mMoveDst.z = mz;
        dst_copy->x = mx;
        dst_copy->y = my;
        dst_copy->z = mz;
        move_dir->x = bx;
        move_dir->y = by;
        move_dir->z = bz;
    }

    botw::GuestLocal<sead::Vector3f> target_copy{};
    copyVec3Raw(target_copy.ptr(), detail::ptrOf(mTargetPos_d));
    const f32 dz_t = static_cast<f32>(target_copy->z) - static_cast<f32>(actor_pos->z);
    const f32 dx_t = static_cast<f32>(target_copy->x) - static_cast<f32>(actor_pos->x);
    const f32 dist_tgt_sq = std::fmaf(dx_t, dx_t, dz_t * dz_t);

    const void* cur_dst = detail::ptrOf(mMoveDstPos_d);
    const f32 dz_d = static_cast<f32>(target_copy->z) - detail::readField<f32>(cur_dst, 0x8);
    const f32 dx_d = static_cast<f32>(target_copy->x) - detail::readField<f32>(cur_dst, 0x0);
    const f32 dist_dst_sq = std::fmaf(dx_d, dx_d, dz_d * dz_d);

    const f32 one = detail::readGlobal<f32>(0x100a2df4u);
    const f32 tgt_sq_hi = detail::readGlobal<f32>(0x100a2df8u);
    const f32 dst_sq_hi = detail::readGlobal<f32>(0x100a2dfcu);

    f32 target_speed = zero;
    f32 pow_val = zero;
    if (dist_tgt_sq > tgt_sq_hi || dist_dst_sq > dst_sq_hi) {
        const f32 spd_param = static_cast<f32>(*detail::ptrOf(mSpeed_s));
        if (dist_dst_sq < spd_param * spd_param) {
            if (dist_dst_sq > zero)
                target_speed = invSqrtConst(dist_dst_sq, half, three) * dist_dst_sq;
            else
                target_speed = zero * dist_dst_sq;
            const f32 acc_base = one - static_cast<f32>(*detail::ptrOf(mAccRatio_s));
            pow_val = botw::abi::call<f32>(0x0421067cu, acc_base, readCoreDt(0xc0u));
        } else {
            const f32 acc_base = one - static_cast<f32>(*detail::ptrOf(mAccRatio_s));
            pow_val = botw::abi::call<f32>(0x0421067cu, acc_base, readCoreDt(0xc0u));
            target_speed = static_cast<f32>(*detail::ptrOf(mSpeed_s));
        }
    } else {
        const f32 min_spd = detail::readGlobal<f32>(0x100a2e00u);
        const f32 spd_param = static_cast<f32>(*detail::ptrOf(mSpeed_s));
        target_speed = (spd_param - min_spd >= 0.0f) ? min_spd : spd_param;
        const f32 acc_base = one - static_cast<f32>(*detail::ptrOf(mAccRatio_s));
        pow_val = botw::abi::call<f32>(0x0421067cu, acc_base, readCoreDt(0xc0u));
    }

    const f32 cur_spd = static_cast<f32>(mSpeedVal);
    mSpeedVal = std::fmaf(target_speed - cur_spd, one - pow_val, cur_spd);

    const f32 dot_xy = static_cast<f32>(dir_to_target->x) * static_cast<f32>(move_dir->x) +
                       static_cast<f32>(dir_to_target->y) * static_cast<f32>(move_dir->y);
    const f32 dot_val =
        std::fmaf(static_cast<f32>(dir_to_target->z), static_cast<f32>(move_dir->z), dot_xy);

    f32 speed_scale = one;
    if (dot_val > zero) {
        const bool not_special = ((botw::abi::call<u32>(0x02488020u) ^ 1u) & 0xffu) != 0u;
        botw::GuestLocal<sead::SafeString> link_key(detail::globalPtr<const char>(0x100a2e18u));
        const u32 linked = botw::abi::call<u32>(0x02488de4u, detail::ptrOf(mActor), link_key.ptr());
        if (not_special || linked != 0u) {
            if (dist_tgt_sq < detail::readGlobal<f32>(0x100a2e04u)) {
                mElapsed = zero;
                speed_scale = detail::readGlobal<f32>(0x100a2dd4u);
            } else {
                botw::abi::call<void>(0x0379241cu, &mElapsed, one);
                if (!(static_cast<f32>(mElapsed) < detail::readGlobal<f32>(0x100a2e08u)) &&
                    dist_tgt_sq < detail::readGlobal<f32>(0x100a2e0cu)) {
                    mSpeedVal = zero;
                }
            }
        }
    }

    const f32 dy_cur = static_cast<f32>(dst_copy->y) - static_cast<f32>(actor_pos->y);
    const f32 orig_move_y = static_cast<f32>(move_dir->y);
    if (std::fabs(orig_move_y) > std::fabs(dy_cur)) {
        const f32 mx = static_cast<f32>(move_dir->x);
        const f32 mz = static_cast<f32>(move_dir->z);
        const f32 xz_sq = std::fmaf(mx, mx, mz * mz);
        const bool y_gt_zero = orig_move_y > zero;
        if (xz_sq > zero) {
            move_dir->y = zero;
            const f32 inv = invSqrtConst(xz_sq, half, three);
            move_dir->x = mx * inv;
            move_dir->y = zero * inv;
            move_dir->z = mz * inv;
        }
        f32 clamped_y = std::fabs(dy_cur);
        if (!y_gt_zero)
            clamped_y = -clamped_y;
        move_dir->y = clamped_y * detail::readGlobal<f32>(0x100a2e00u);
    }

    void* sys = detail::readGlobalPtr(0x1047c258u);
    const f32 time_scale = readCoreDt(0xccu);
    const u32 frame_rate = detail::readField<u32>(sys, 0xe8);
    const f64 bias = detail::readGlobal<f64>(0x100a2e10u);
    const f32 dt_step =
        static_cast<f32>(std::bit_cast<f64>((0x43300000ull << 32) | frame_rate) - bias) *
        time_scale;
    const f32 step_len = (static_cast<f32>(mSpeedVal) * speed_scale) * dt_step;

    move_dir->x = static_cast<f32>(move_dir->x) * step_len;
    move_dir->y = static_cast<f32>(move_dir->y) * step_len;
    move_dir->z = static_cast<f32>(move_dir->z) * step_len;

    const f32 phase = detail::readField<f32>(this, 0x74);
    const f32 bob_sin =
        static_cast<f32>(botw::abi::call<f64>(0x04210514u, static_cast<f64>(phase)));
    move_dir->y = std::fmaf(bob_sin, static_cast<f32>(*detail::ptrOf(mAmplitude_s)),
                            static_cast<f32>(move_dir->y));
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x74),
                          static_cast<f32>(*detail::ptrOf(mUpdownSpeed_s)));

    const f32 pvx = static_cast<f32>(mPrevVel.x);
    const f32 pvy = static_cast<f32>(mPrevVel.y);
    const f32 pvz = static_cast<f32>(mPrevVel.z);
    const f32 vel_sq = std::fmaf(pvz, pvz, std::fmaf(pvx, pvx, pvy * pvy));
    f32 vel_len = vel_sq;
    if (vel_sq > zero) {
        const f32 inv = invSqrtConst(vel_sq, half, three);
        mPrevVel.x = pvx * inv;
        mPrevVel.y = pvy * inv;
        mPrevVel.z = pvz * inv;
        vel_len = vel_sq * inv;
    }
    const f32 prev_scale = vel_len * dt_step;
    mPrevVel.x = static_cast<f32>(mPrevVel.x) * prev_scale;
    mPrevVel.y = static_cast<f32>(mPrevVel.y) * prev_scale;
    mPrevVel.z = static_cast<f32>(mPrevVel.z) * prev_scale;

    const f32 vel_acc_base = one - static_cast<f32>(*detail::ptrOf(mAccRatio_s));
    const f32 vel_pow = botw::abi::call<f32>(0x0421067cu, vel_acc_base, readCoreDt(0xc0u));
    const f32 vel_blend = one - vel_pow;

    const f32 nx = static_cast<f32>(mPrevVel.x) +
                   (static_cast<f32>(move_dir->x) - static_cast<f32>(mPrevVel.x)) * vel_blend;
    const f32 ny = static_cast<f32>(mPrevVel.y) +
                   (static_cast<f32>(move_dir->y) - static_cast<f32>(mPrevVel.y)) * vel_blend;
    const f32 nz = static_cast<f32>(mPrevVel.z) +
                   (static_cast<f32>(move_dir->z) - static_cast<f32>(mPrevVel.z)) * vel_blend;
    mPrevVel.x = nx;
    mPrevVel.y = ny;
    mPrevVel.z = nz;

    next_pos->x = static_cast<f32>(next_pos->x) + nx;
    next_pos->y = static_cast<f32>(next_pos->y) + ny;
    next_pos->z = static_cast<f32>(next_pos->z) + nz;

    botw::GuestLocal<std::array<be<u32>, 12>> out_mtx{};
    (*out_mtx.ptr())[0] = detail::readField<u32>(mSub50, 0x00);
    (*out_mtx.ptr())[1] = detail::readField<u32>(mSub50, 0x04);
    (*out_mtx.ptr())[2] = detail::readField<u32>(mSub50, 0x08);
    (*out_mtx.ptr())[3] = std::bit_cast<u32>(static_cast<f32>(next_pos->x));
    (*out_mtx.ptr())[4] = detail::readField<u32>(mSub50, 0x0c);
    (*out_mtx.ptr())[5] = detail::readField<u32>(mSub50, 0x10);
    (*out_mtx.ptr())[6] = detail::readField<u32>(mSub50, 0x14);
    (*out_mtx.ptr())[7] = std::bit_cast<u32>(static_cast<f32>(next_pos->y));
    (*out_mtx.ptr())[8] = detail::readField<u32>(mSub50, 0x18);
    (*out_mtx.ptr())[9] = detail::readField<u32>(mSub50, 0x1c);
    (*out_mtx.ptr())[10] = detail::readField<u32>(mSub50, 0x20);
    (*out_mtx.ptr())[11] = std::bit_cast<u32>(static_cast<f32>(next_pos->z));

    botw::abi::call<void>(0x0344b07cu, body, out_mtx.ptr());
}

void SiteBossMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mUpdownSpeed_s, "UpdownSpeed");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

bool SiteBossMove::init_(sead::Heap* heap) { return true; }

void SiteBossMove::leave_() {}

bool SiteBossMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a758u, 0x1048a754u, 0x100a2dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2da0u>>(type);
}

BOTW_EXPORT(0x023cffe0, &SiteBossMove::loadParams_);

BOTW_EXPORT(0x023cf2a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023cf2f8, &SiteBossMove::init_);
BOTW_EXPORT(0x023cf300, &SiteBossMove::enter_);
BOTW_EXPORT(0x023cf3f0, &SiteBossMove::calc_);
BOTW_EXPORT(0x023cffdc, &SiteBossMove::leave_);
BOTW_EXPORT(0x023d07bc, &SiteBossMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
