// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordFireBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101565a4u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x101565e4u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorLinkData, 0x0c);

struct BossFireBallView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
    BOTW_PAD(0xbf4, 0x310);
    be<u32> subF04;
};
BOTW_CHECK_OFFSET(BossFireBallView, subBf0, 0xbf0);
BOTW_CHECK_OFFSET(BossFireBallView, subF04, 0xf04);

constexpr u32 kFireBallOSGetCoreId = 0x04005070u;
constexpr u32 kFireBallSafeStringVtable = 0x10263910u;

struct FireBallSafeString {
    be<u32> cstr{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(FireBallSafeString, 0x08);

struct FireBallVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(FireBallVec3Bits, 0x0c);

u32 fireBallNegF32Bits(u32 bits) { return bits ^ 0x80000000u; }

u32 fireBallReadBeF32Bits(const be<f32>& val) {
    be<u32> raw{};
    std::memcpy(&raw, &val, sizeof(raw));
    return static_cast<u32>(raw);
}

void fireBallWriteBeF32Bits(be<f32>& dst, u32 bits) {
    be<u32> raw(bits);
    std::memcpy(&dst, &raw, sizeof(raw));
}

u32 fireBallReadGlobalU32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(guest_addr));
#else
    (void)guest_addr;
    return 0u;
#endif
}

f32 fireBallReadGlobalF32(u32 guest_addr) {
    return std::bit_cast<f32>(fireBallReadGlobalU32(guest_addr));
}

void* fireBallReadGlobalPtr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = static_cast<u32>(*botw::guest_to_host<be<u32>>(guest_addr));
    return raw != 0u ? botw::guest_to_host<void>(raw) : nullptr;
#else
    (void)guest_addr;
    return nullptr;
#endif
}

f32 fireBallInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void fireBallNormalizeUpFromGravity(const void* ctrl, FireBallVec3Bits& out_up, f32 zero, f32 half,
                                    f32 three, f32 eps) {
    u32 out_x = fireBallNegF32Bits(static_cast<u32>(fieldAt<be<u32>>(ctrl, 0x40u)));
    u32 out_y = fireBallNegF32Bits(static_cast<u32>(fieldAt<be<u32>>(ctrl, 0x44u)));
    u32 out_z = fireBallNegF32Bits(static_cast<u32>(fieldAt<be<u32>>(ctrl, 0x48u)));
    const f32 ux = std::bit_cast<f32>(out_x);
    const f32 uy = std::bit_cast<f32>(out_y);
    const f32 uz = std::bit_cast<f32>(out_z);
    const f32 sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 len = sq;
    if (sq > zero) {
        const f32 inv = fireBallInvSqrt(sq, half, three);
        out_x = std::bit_cast<u32>(ux * inv);
        out_y = std::bit_cast<u32>(uy * inv);
        out_z = std::bit_cast<u32>(uz * inv);
        len = sq * inv;
    }
    if (len < eps) {
        out_up.x = fireBallReadGlobalU32(0x10549de8u);
        out_up.y = fireBallReadGlobalU32(0x10549decu);
        out_up.z = fireBallReadGlobalU32(0x10549df0u);
    } else {
        out_up.x = out_x;
        out_up.y = out_y;
        out_up.z = out_z;
    }
}

f32 fireBallReadDeltaTime() {
    void* time_mgr = fireBallReadGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(kFireBallOSGetCoreId);
    const u32 slot_idx = fireBallReadGlobalU32(0x1054aba0u + core_id * 4u);
    u32 offset = 0xc0u;
    if (slot_idx < 3u)
        offset += slot_idx * 4u;
    void* dt_ptr = rawPtr(fieldAt<gptr<void>>(time_mgr, offset));
    return std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(dt_ptr, 0x0u)));
}

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

bool SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db14u, 0x1048db10u, 0x10156594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156574u>>(type);
}

void SiteBossLswordFireBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    aiChangeChildRaw(this, rodataStr<0x10156600u>("\346\272\226\345\202\231"));
    mSavedTargetPos.x = quietCopyF32(mTargetPos_d->x);
    mSavedTargetPos.y = quietCopyF32(mTargetPos_d->y);
    mSavedTargetPos.z = quietCopyF32(mTargetPos_d->z);
    mFlag50 = 0u;

    const s32 prev = static_cast<s32>(mMovePattern);
    const s32 roll = static_cast<s32>(randomU32(globalRandom(), 100u));
    s32 w1 = 43;
    s32 w2 = 13;
    if (prev == 0) {
        w1 = 43;
        w2 = 43;
    } else if (prev == 1) {
        w1 = 13;
        w2 = 43;
    }
    s32 next = 0;
    if (roll < w1) {
        next = 1;
    } else if (roll < w1 + w2) {
        next = 2;
    }
    mMovePattern = next;
    mTimer58 = 0.0f;
    mTimer5C = 0.0f;
}

void SiteBossLswordFireBallRoot::calc_() {
    void* actor = rawPtr(mActor);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (ctrl == nullptr) {
        setFailed();
        return;
    }

    const f32 zero = fireBallReadGlobalF32(0x101565f4u);
    const f32 half = fireBallReadGlobalF32(0x10156664u);
    const f32 three = fireBallReadGlobalF32(0x10156668u);
    const f32 eps = fireBallReadGlobalF32(0x1015666cu);

    botw::GuestLocal<FireBallVec3Bits> up_vec{};
    fireBallNormalizeUpFromGravity(ctrl, *up_vec, zero, half, three, eps);

    u8* rot_state = reinterpret_cast<u8*>(this) + 0x6cu;
    botw::abi::call<void>(0x02b7f8a0u, rot_state, rawPtr(mActor));

    void* target_pos_ptr = rawPtr(mTargetPos_d);
    const u32 tx_bits = static_cast<u32>(fieldAt<be<u32>>(target_pos_ptr, 0x0u));
    const u32 ty_bits = static_cast<u32>(fieldAt<be<u32>>(target_pos_ptr, 0x4u));
    const u32 tz_bits = static_cast<u32>(fieldAt<be<u32>>(target_pos_ptr, 0x8u));
    const f32 tx = std::bit_cast<f32>(tx_bits);
    const f32 ty = std::bit_cast<f32>(ty_bits);
    const f32 tz = std::bit_cast<f32>(tz_bits);
    const f32 prev_x = std::bit_cast<f32>(fireBallReadBeF32Bits(mSavedTargetPos.x));
    const f32 prev_y = std::bit_cast<f32>(fireBallReadBeF32Bits(mSavedTargetPos.y));
    const f32 prev_z = std::bit_cast<f32>(fireBallReadBeF32Bits(mSavedTargetPos.z));
    const f32 predict_rate =
        std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mPredictPosRate_s), 0x0u)));

    botw::GuestLocal<FireBallVec3Bits> pred_pos{};
    pred_pos->x = std::bit_cast<u32>(tx + (tx - prev_x) * predict_rate);
    pred_pos->y = std::bit_cast<u32>(ty + (ty - prev_y) * predict_rate);
    pred_pos->z = std::bit_cast<u32>(tz + (tz - prev_z) * predict_rate);

    fireBallWriteBeF32Bits(mSavedTargetPos.x, tx_bits);
    fireBallWriteBeF32Bits(mSavedTargetPos.y, ty_bits);
    fireBallWriteBeF32Bits(mSavedTargetPos.z, tz_bits);

    void* cur_actor = rawPtr(mActor);
    const u32 ax_bits = static_cast<u32>(fieldAt<be<u32>>(cur_actor, 0x204u));
    const u32 ay_bits = static_cast<u32>(fieldAt<be<u32>>(cur_actor, 0x214u));
    const u32 az_bits = static_cast<u32>(fieldAt<be<u32>>(cur_actor, 0x224u));

    botw::GuestLocal<FireBallVec3Bits> delta_vec{};
    delta_vec->x = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(pred_pos->x)) -
                                      std::bit_cast<f32>(ax_bits));
    delta_vec->y = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(pred_pos->y)) -
                                      std::bit_cast<f32>(ay_bits));
    delta_vec->z = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(pred_pos->z)) -
                                      std::bit_cast<f32>(az_bits));
    botw::abi::call<void>(0x037cfcc4u, delta_vec.ptr(), delta_vec.ptr(), up_vec.ptr());

    {
        const f32 dx = std::bit_cast<f32>(static_cast<u32>(delta_vec->x));
        const f32 dy = std::bit_cast<f32>(static_cast<u32>(delta_vec->y));
        const f32 dz = std::bit_cast<f32>(static_cast<u32>(delta_vec->z));
        const f32 sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (sq > zero) {
            const f32 inv = fireBallInvSqrt(sq, half, three);
            delta_vec->x = std::bit_cast<u32>(dx * inv);
            delta_vec->y = std::bit_cast<u32>(dy * inv);
            delta_vec->z = std::bit_cast<u32>(dz * inv);
        }
    }

    const f32 turn_rate = fireBallReadGlobalF32(0x10156670u);
    const f32 turn_max = fireBallReadGlobalF32(0x10156674u);
    botw::abi::call<void>(0x02b7fe28u, rot_state, delta_vec.ptr(), up_vec.ptr(), 1u, turn_rate,
                          turn_max, zero);
    botw::abi::call<void>(0x02b81480u, rot_state, ctrl);

    botw::GuestLocal<FireBallVec3Bits> vel_vec{};
    botw::abi::call<void>(0x0344a890u, ctrl, vel_vec.ptr());
    const f32 reduce_ratio =
        std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mPosReduceRatio_s), 0x0u)));
    botw::GuestLocal<FireBallVec3Bits> scaled_vel{};
    scaled_vel->x =
        std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(vel_vec->x)) * reduce_ratio);
    scaled_vel->y =
        std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(vel_vec->y)) * reduce_ratio);
    scaled_vel->z =
        std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(vel_vec->z)) * reduce_ratio);
    botw::abi::call<void>(0x0344ae90u, ctrl, scaled_vel.ptr());

    botw::GuestLocal<FireBallSafeString> prep_name{};
    prep_name->cstr = 0x10156698u;
    prep_name->vtbl = kFireBallSafeStringVtable;
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, prep_name.ptr()) != 0u) {
        const u8 is_throw = fieldAt<u8>(rawPtr(mIsThrowChildDevice_s), 0x0u);
        if (is_throw != 0u) {
            auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
            if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
                return;
            if (fieldAt<u8>(rawPtr(mIsNeedCreateChildDevice_s), 0x0u) == 0u) {
                botw::abi::call<void>(0x028b8fd4u, this, pred_pos.ptr());
                return;
            }
        }
        botw::abi::call<void>(0x028b8f14u, this, 0u);
        return;
    }

    botw::GuestLocal<FireBallSafeString> move_name{};
    move_name->cstr = 0x101566a0u;
    move_name->vtbl = kFireBallSafeStringVtable;
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, move_name.ptr()) != 0u) {
        FireBallVec3Bits move_pos{};
        move_pos.x = ax_bits;
        move_pos.y = ay_bits;
        move_pos.z = az_bits;

        const f32 dx = std::bit_cast<f32>(static_cast<u32>(delta_vec->x));
        const f32 dy = std::bit_cast<f32>(static_cast<u32>(delta_vec->y));
        const f32 dz = std::bit_cast<f32>(static_cast<u32>(delta_vec->z));
        const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        f32 dist = dir_sq;
        if (dir_sq > zero) {
            const f32 inv = fireBallInvSqrt(dir_sq, half, three);
            delta_vec->x = std::bit_cast<u32>(dx * inv);
            delta_vec->y = std::bit_cast<u32>(dy * inv);
            delta_vec->z = std::bit_cast<u32>(dz * inv);
            dist = dir_sq * inv;
        }

        const f32 keep_dist =
            std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mKeepDistance_s), 0x0u)));
        const f32 hi_dist = keep_dist * fireBallReadGlobalF32(0x10156678u);
        if (dist > hi_dist) {
            const f32 move_speed =
                std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMoveSpeed_s), 0x0u)));
            const f32 step = (move_speed - dist >= 0.0f) ? dist : move_speed;
            const f32 scale = step * fireBallReadDeltaTime();
            delta_vec->x =
                std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->x)) * scale);
            delta_vec->y =
                std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->y)) * scale);
            delta_vec->z =
                std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->z)) * scale);
        } else {
            const f32 lo_dist = keep_dist * fireBallReadGlobalF32(0x1015667cu);
            if (dist < lo_dist) {
                const f32 move_speed = std::bit_cast<f32>(
                    static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMoveSpeed_s), 0x0u)));
                const f32 step = (move_speed - dist >= 0.0f) ? dist : move_speed;
                const f32 scale = -(step * fireBallReadDeltaTime());
                delta_vec->x =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->x)) * scale);
                delta_vec->y =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->y)) * scale);
                delta_vec->z =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->z)) * scale);
            } else {
                botw::GuestLocal<FireBallVec3Bits> hold_vel{};
                botw::abi::call<void>(0x0344a890u, ctrl, hold_vel.ptr());
                delta_vec->x = static_cast<u32>(hold_vel->x);
                delta_vec->y = static_cast<u32>(hold_vel->y);
                delta_vec->z = static_cast<u32>(hold_vel->z);
                const f32 move_speed = std::bit_cast<f32>(
                    static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMoveSpeed_s), 0x0u)));
                const f32 scale = move_speed * fireBallReadDeltaTime();
                delta_vec->x =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->x)) * scale);
                delta_vec->y =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->y)) * scale);
                delta_vec->z =
                    std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(delta_vec->z)) * scale);
            }
        }

        move_pos.x = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(move_pos.x)) +
                                        std::bit_cast<f32>(static_cast<u32>(delta_vec->x)));
        move_pos.y = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(move_pos.y)) +
                                        std::bit_cast<f32>(static_cast<u32>(delta_vec->y)));
        move_pos.z = std::bit_cast<u32>(std::bit_cast<f32>(static_cast<u32>(move_pos.z)) +
                                        std::bit_cast<f32>(static_cast<u32>(delta_vec->z)));

        const f32 y_offset =
            std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mYOffset_s), 0x0u)));
        const f32 move_y = std::bit_cast<f32>(static_cast<u32>(move_pos.y));
        if (move_y - std::bit_cast<f32>(static_cast<u32>(pred_pos->y)) < y_offset) {
            const f32 move_speed =
                std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMoveSpeed_s), 0x0u)));
            const f32 y_scale = fireBallReadGlobalF32(0x10156680u);
            move_pos.y = std::bit_cast<u32>(std::fmaf(move_speed, y_scale, move_y));
        }

        const s32 pattern = static_cast<s32>(mMovePattern);
        if (pattern > 0) {
            const u32 is_right = pattern == 1 ? 1u : 0u;
            const f32 move_speed =
                std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMoveSpeed_s), 0x0u)));
            const f32 ang_limit = move_speed * fireBallReadGlobalF32(0x10156684u);
            const f32 ang_rate = move_speed * fireBallReadGlobalF32(0x10156688u);
            const f32 dt_ang = fireBallReadDeltaTime();
            botw::abi::call<void>(0x02034490u, &mTimer58, ang_limit, ang_rate * dt_ang);

            botw::GuestLocal<FireBallVec3Bits> orbit_offset{};
            botw::GuestLocal<u8> orbit_flag(0u);
            const f32 cur_timer58 = static_cast<f32>(mTimer58);
            if (botw::abi::call<u32>(0x02486a78u, orbit_offset.ptr(), orbit_flag.ptr(),
                                     rawPtr(mActor), pred_pos.ptr(), is_right, cur_timer58) != 0u) {
                const f32 goal_x = std::bit_cast<f32>(static_cast<u32>(move_pos.x)) +
                                   std::bit_cast<f32>(static_cast<u32>(orbit_offset->x));
                const f32 goal_y = std::bit_cast<f32>(static_cast<u32>(move_pos.y)) +
                                   std::bit_cast<f32>(static_cast<u32>(orbit_offset->y));
                const f32 goal_z = std::bit_cast<f32>(static_cast<u32>(move_pos.z)) +
                                   std::bit_cast<f32>(static_cast<u32>(orbit_offset->z));
                const f32 dt_blend = fireBallReadDeltaTime();
                const f32 blend_rate = fireBallReadGlobalF32(0x1015668cu);
                const f32 blend_target = fireBallReadGlobalF32(0x10156690u);
                botw::abi::call<void>(0x02034490u, &mTimer5C, blend_target, blend_rate * dt_blend);

                const f32 one = fireBallReadGlobalF32(0x10156694u);
                const f32 cur_timer5c = static_cast<f32>(mTimer5C);
                const f32 dt_pow = fireBallReadDeltaTime();
                const f32 blend =
                    one - botw::abi::call<f32>(0x0421067cu, one - cur_timer5c, dt_pow);
                const f32 mx = std::bit_cast<f32>(static_cast<u32>(move_pos.x));
                const f32 my = std::bit_cast<f32>(static_cast<u32>(move_pos.y));
                const f32 mz = std::bit_cast<f32>(static_cast<u32>(move_pos.z));
                move_pos.x = std::bit_cast<u32>(mx + (goal_x - mx) * blend);
                move_pos.y = std::bit_cast<u32>(my + (goal_y - my) * blend);
                move_pos.z = std::bit_cast<u32>(mz + (goal_z - mz) * blend);
            }
        }

        botw::GuestLocal<std::array<be<u32>, 12>> mtx_out{};
        (*mtx_out)[0] = fieldAt<be<u32>>(rot_state, 0x00u);
        (*mtx_out)[1] = fieldAt<be<u32>>(rot_state, 0x04u);
        (*mtx_out)[2] = fieldAt<be<u32>>(rot_state, 0x08u);
        (*mtx_out)[3] = move_pos.x;
        (*mtx_out)[4] = fieldAt<be<u32>>(rot_state, 0x0cu);
        (*mtx_out)[5] = fieldAt<be<u32>>(rot_state, 0x10u);
        (*mtx_out)[6] = fieldAt<be<u32>>(rot_state, 0x14u);
        (*mtx_out)[7] = move_pos.y;
        (*mtx_out)[8] = fieldAt<be<u32>>(rot_state, 0x18u);
        (*mtx_out)[9] = fieldAt<be<u32>>(rot_state, 0x1cu);
        (*mtx_out)[10] = fieldAt<be<u32>>(rot_state, 0x20u);
        (*mtx_out)[11] = move_pos.z;
        botw::abi::call<void>(0x0344b07cu, ctrl, mtx_out.ptr());

        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (aiIsChildFinished(child) || aiIsChildFailed(child))
            return;
        botw::abi::call<void>(0x028b8fd4u, this, pred_pos.ptr());
        return;
    }

    botw::GuestLocal<FireBallSafeString> throw_name{};
    throw_name->cstr = 0x101566acu;
    throw_name->vtbl = kFireBallSafeStringVtable;
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, throw_name.ptr()) == 0u)
        return;

    auto* node = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    botw::GuestLocal<FireBallSafeString> param_key{};
    param_key->cstr = 0x101566b8u;
    param_key->vtbl = kFireBallSafeStringVtable;
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf{};
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x028ba5a8u;

    while (node != nullptr) {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 29u, i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*setter_pmf);
                botw::abi::call<bool>(0x028bac38u, sub, pred_pos.ptr(), param_key.ptr(),
                                      pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x028ba5a8u, &node->mParams, pred_pos.ptr(), param_key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        node = virtualCall<ksys::act::ai::ActionBase*>(node, 0x0cu, 25u);
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
        mFlag50 = 1u;
        setFinished();
    }
}

void SiteBossLswordFireBallRoot::leave_() {
    if (static_cast<u8>(mFlag50) != 0u && botw::abi::call<u32>(0x030ea31cu, this) == 0u)
        return;

    auto* boss =
        reinterpret_cast<BossFireBallView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss == nullptr)
        return;

    for (u32 i = 0; i < 20u; ++i)
        botw::abi::call<void>(0x02a1f424u, &boss->subF04, i);

    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(mThrowActorName_d.cstr()[0]) == nul)
        return;

    void* check_link = botw::abi::call<void*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (botw::abi::call<u32>(0x0378da88u, check_link) == 0u)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u)
        botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void SiteBossLswordFireBallRoot::loadParams_() {
    getStaticParam(&mPredictPosRate_s, "PredictPosRate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsThrowChildDevice_s, "IsThrowChildDevice");
    getStaticParam(&mIsNeedCreateChildDevice_s, "IsNeedCreateChildDevice");
    getStaticParam(&mBindPosOffset_s, "BindPosOffset");
    getDynamicParam(&mThrowActorName_d, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SiteBossLswordFireBallRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028b8ddc, &SiteBossLswordFireBallRoot::enter_);
BOTW_EXPORT(0x028b9118, &SiteBossLswordFireBallRoot::calc_);
BOTW_EXPORT(0x028b9c5c, &SiteBossLswordFireBallRoot::leave_);
BOTW_EXPORT(0x028badcc, &SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b9e54, &SiteBossLswordFireBallRoot::loadParams_);

BOTW_EXPORT(0x028bae88, &SiteBossLswordFireBallRoot::isChangeable);

} // namespace uking::ai
