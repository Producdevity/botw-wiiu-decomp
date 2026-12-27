// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveToTargetCollisionFeedback.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

namespace detail = uking::action::detail;

struct CollisionFeedbackParamsBuf {
    u8 bytes[0x688]{};
};
BOTW_CHECK_SIZE(CollisionFeedbackParamsBuf, 0x688);

inline f32 rsqrtFastFeedback(f32 value, f32 three, f32 half) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 half_est = static_cast<f32>(est * half);
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 nr = -std::fmaf(est_sq, value, -three);
    return nr * half_est;
}

inline void sendAdjustedTarget(MoveToTargetCollisionFeedback* self, const void* target_pos) {
    botw::GuestLocal<CollisionFeedbackParamsBuf> params_buf{};
    botw::abi::call<void>(0x0420cbd8u, params_buf.ptr(), 0x20u, 0x34u, 0x0277cf18u);
    detail::writeField<u32>(params_buf.ptr(), 0x680, 0u);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012af74u));
    botw::abi::call<void>(0x030ec7dcu, params_buf.ptr(), target_pos, key.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, detail::globalPtr(0x1012af6cu), params_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, params_buf.ptr(), 0x20u, 0x34u, 0x0277cfb4u, 0u, 0u);
}

} // namespace

bool MoveToTargetCollisionFeedback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd0cu, 0x1048cd08u, 0x1012af24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012af14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012af04u>>(type);
}

bool MoveToTargetCollisionFeedback::init_(sead::Heap* heap) { return true; }

void MoveToTargetCollisionFeedback::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    auto* child = vcallGetCurrentChild();
    if (child == nullptr) {
        return;
    }

    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u) {
            setFinished();
            return;
        }
        setFailed();
        return;
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x1012af34u);
    const f32 zero = std::bit_cast<f32>(zero_bits);
    const f32 timer_threshold = detail::readGlobal<f32>(0x1012af54u);

    if (detail::readBool(*detail::ptrOf(mRetryOriginalPos_s))) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x54));
        if (!(detail::readField<f32>(this, 0x54) > timer_threshold)) {
            const u32 reset_bits = detail::readGlobal<u32>(0x1012af3cu);
            detail::writeField<u32>(this, 0x5c, zero_bits);
            detail::writeField<u32>(this, 0x54, reset_bits);
            detail::writeField<u32>(this, 0x58, reset_bits);
            sendAdjustedTarget(this, detail::fieldPtr(this, 0x60));
        }
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x48));
    if (detail::readField<f32>(this, 0x48) > timer_threshold) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) == 0u &&
        botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) == 0u) {
        return;
    }

    const u32 cooldown_bits =
        detail::readField<u32>(detail::ptrOf(mCooldownFramesTargetAdjust_s), 0);
    detail::writeField<u32>(this, 0x4c, cooldown_bits);
    detail::writeField<u32>(this, 0x48, cooldown_bits);

    void* mover = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (mover == nullptr) {
        setFailed();
        return;
    }
    botw::abi::call<void>(0x03448b44u, mover, zero);

    const s32 contact_count = botw::abi::call<s32>(0x02c1b788u, detail::ptrOf(mActor));
    f32 normal_x = zero;
    f32 normal_y = zero;
    f32 normal_z = zero;
    if (contact_count <= 0) {
        return;
    }

    for (s32 i = 0; i < contact_count; ++i) {
        void* contact = botw::abi::call<void*>(0x02c1b74cu, detail::ptrOf(mActor), i);
        if (contact == nullptr) {
            continue;
        }
        const f32 hit_x = std::bit_cast<f32>(detail::readField<u32>(contact, 0x0c));
        f32 hit_y = std::bit_cast<f32>(detail::readField<u32>(contact, 0x10));
        const f32 hit_z = std::bit_cast<f32>(detail::readField<u32>(contact, 0x14));
        const f32 ignore_y = detail::readField<f32>(detail::ptrOf(mIgnoreYComponentThreshold_s), 0);
        if (hit_y < ignore_y) {
            hit_y = zero;
        }
        normal_x += hit_x;
        normal_y += hit_y;
        normal_z += hit_z;
    }

    if (normal_x == zero && normal_y == zero && normal_z == zero) {
        return;
    }

    const f32 half = detail::readGlobal<f32>(0x1012af58u);
    const f32 three = detail::readGlobal<f32>(0x1012af5cu);
    const f32 normal_sq =
        std::fmaf(normal_z, normal_z, std::fmaf(normal_x, normal_x, normal_y * normal_y));
    if (normal_sq > zero) {
        const f32 inv = rsqrtFastFeedback(normal_sq, three, half);
        normal_x *= inv;
        normal_y *= inv;
        normal_z *= inv;
    }

    actor = detail::ptrOf(mActor);
    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);
    const f32 step_decay = detail::readGlobal<f32>(0x1012af60u);

    if (detail::readBool(*detail::ptrOf(mUseMoveAwayFromPos_s))) {
        const void* away_ptr = detail::ptrOf(mMoveAwayFromPos_d);
        f32 away_x = std::bit_cast<f32>(detail::readField<u32>(away_ptr, 0x00)) - pos_x;
        f32 away_y = zero;
        f32 away_z = std::bit_cast<f32>(detail::readField<u32>(away_ptr, 0x08)) - pos_z;
        const f32 away_xz_sq = std::fmaf(away_x, away_x, away_z * away_z);
        if (away_xz_sq > zero) {
            const f32 inv = rsqrtFastFeedback(away_xz_sq, three, half);
            away_x *= inv;
            away_y *= inv;
            away_z *= inv;
        }
        const f32 dot = std::fmaf(normal_z, away_z, (normal_x * away_x) + (normal_y * away_y));
        if (dot > zero) {
            away_x *= step_decay;
            away_y *= step_decay;
            away_z *= step_decay;
            normal_x -= away_x;
            normal_y -= away_y;
            normal_z -= away_z;
        } else {
            detail::writeField<u32>(this, 0x6c, detail::readGlobal<u32>(0x1012af64u));
        }
    } else {
        f32 dir_x = std::bit_cast<f32>(detail::readField<u32>(this, 0x60)) - pos_x;
        f32 dir_y = std::bit_cast<f32>(detail::readField<u32>(this, 0x64)) - pos_y;
        f32 dir_z = std::bit_cast<f32>(detail::readField<u32>(this, 0x68)) - pos_z;
        const f32 dir_sq = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
        if (dir_sq > zero) {
            const f32 inv = rsqrtFastFeedback(dir_sq, three, half);
            dir_x *= inv;
            dir_y *= inv;
            dir_z *= inv;
        }
        const f32 dot = std::fmaf(normal_z, dir_z, (normal_x * dir_x) + (normal_y * dir_y));
        if (dot > zero) {
            const f32 bias_scale = detail::readGlobal<f32>(0x1012af68u);
            dir_x *= bias_scale;
            dir_y *= bias_scale;
            dir_z *= bias_scale;
            normal_x += dir_x;
            normal_y += dir_y;
            normal_z += dir_z;
        }
    }

    const f32 adjusted_sq =
        std::fmaf(normal_z, normal_z, std::fmaf(normal_x, normal_x, normal_y * normal_y));
    if (adjusted_sq > zero) {
        const f32 inv = rsqrtFastFeedback(adjusted_sq, three, half);
        normal_x *= inv;
        normal_y *= inv;
        normal_z *= inv;
    }

    const f32 dx = pos_x - detail::readField<f32>(this, 0x60);
    const f32 dz = pos_z - detail::readField<f32>(this, 0x68);
    const f32 dist_xz_sq = std::fmaf(dx, dx, dz * dz);
    const f32 dist_xz = (dist_xz_sq > zero)
                            ? (rsqrtFastFeedback(dist_xz_sq, three, half) * dist_xz_sq)
                            : (zero * dist_xz_sq);

    const f32 step_scale = detail::readField<f32>(this, 0x6c);
    const f32 step_dist = dist_xz * step_scale;
    const f32 next_scale = step_scale - step_decay;
    detail::writeField<f32>(this, 0x6c, next_scale);
    if (!(next_scale > zero)) {
        setFailed();
        return;
    }

    const f32 target_x = std::fmaf(normal_x, step_dist, pos_x);
    f32 target_y = std::fmaf(normal_y, step_dist, pos_y);
    const f32 target_z = std::fmaf(normal_z, step_dist, pos_z);

    if (detail::readBool(*detail::ptrOf(mIsAdjustDepthOnCollision_s))) {
        const f32 depth = botw::abi::call<f32>(0x03799940u, detail::ptrOf(mActor));
        const f32 min_depth = detail::readField<f32>(detail::ptrOf(mIdealDepthMin_s), 0);
        if (depth < min_depth) {
            const f32 diff = std::fabs(min_depth - depth);
            target_y = -std::fmaf(half, diff, -target_y);
        } else {
            const f32 max_depth = detail::readField<f32>(detail::ptrOf(mIdealDepthMax_s), 0);
            if (depth > max_depth) {
                const f32 diff = std::fabs(max_depth - depth);
                target_y = std::fmaf(half, diff, target_y);
            }
        }
    }

    child->setFinished();

    botw::GuestLocal<CollisionFeedbackParamsBuf> params_buf{};
    botw::abi::call<void>(0x0420cbd8u, params_buf.ptr(), 0x20u, 0x34u, 0x0277cf18u);
    detail::writeField<u32>(params_buf.ptr(), 0x680, 0u);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012af74u));
    botw::GuestLocal<sead::Vector3f> adjusted_target{};
    adjusted_target->x = target_x;
    adjusted_target->y = target_y;
    adjusted_target->z = target_z;
    botw::abi::call<void>(0x030ec7dcu, params_buf.ptr(), adjusted_target.ptr(), key.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1012af6cu), params_buf.ptr());

    if (detail::readBool(*detail::ptrOf(mRetryOriginalPos_s))) {
        const u32 retry_bits =
            detail::readField<u32>(detail::ptrOf(mFramesUntilRetryOriginalPos_s), 0);
        detail::writeField<u32>(this, 0x5c, detail::readGlobal<u32>(0x1012af38u));
        detail::writeField<u32>(this, 0x58, retry_bits);
        detail::writeField<u32>(this, 0x54, retry_bits);
    }

    botw::abi::call<void>(0x0420cd64u, params_buf.ptr(), 0x20u, 0x34u, 0x0277cfb4u, 0u, 0u);
}

void MoveToTargetCollisionFeedback::leave_() {}

void MoveToTargetCollisionFeedback::loadParams_() {
    getStaticParam(&mCooldownFramesTargetAdjust_s, "CooldownFramesTargetAdjust");
    getStaticParam(&mFramesUntilRetryOriginalPos_s, "FramesUntilRetryOriginalPos");
    getStaticParam(&mIdealDepthMin_s, "IdealDepthMin");
    getStaticParam(&mIdealDepthMax_s, "IdealDepthMax");
    getStaticParam(&mIgnoreYComponentThreshold_s, "IgnoreYComponentThreshold");
    getStaticParam(&mUseMoveAwayFromPos_s, "UseMoveAwayFromPos");
    getStaticParam(&mRetryOriginalPos_s, "RetryOriginalPos");
    getStaticParam(&mIsAdjustDepthOnCollision_s, "IsAdjustDepthOnCollision");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveAwayFromPos_d, "MoveAwayFromPos");
}

BOTW_EXPORT(0x0277d248, &MoveToTargetCollisionFeedback::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277c1e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277c238, &MoveToTargetCollisionFeedback::init_);
BOTW_EXPORT(0x0277c310, &MoveToTargetCollisionFeedback::calc_);
BOTW_EXPORT(0x0277cb30, &MoveToTargetCollisionFeedback::leave_);
BOTW_EXPORT(0x0277cb34, &MoveToTargetCollisionFeedback::loadParams_);

} // namespace uking::ai
