// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRideJump.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtRideJump(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

f32 snapRideAngle(f32 diff_angle, f32 zero) {
    const f32 min_angle = detail::readGlobal<f32>(0x101d6d88u);
    const f32 max_angle = detail::readGlobal<f32>(0x101d6d8cu);
    if (diff_angle > max_angle) {
        diff_angle -= detail::readGlobal<f32>(0x101d6d90u);
    } else if (diff_angle < min_angle) {
        diff_angle += detail::readGlobal<f32>(0x101d6d90u);
    }

    if (diff_angle < detail::readGlobal<f32>(0x101d6d94u))
        return min_angle;
    if (diff_angle < detail::readGlobal<f32>(0x101d6d98u))
        return detail::readGlobal<f32>(0x101d6d9cu);
    if (diff_angle < detail::readGlobal<f32>(0x101d6da0u))
        return detail::readGlobal<f32>(0x101d6da4u);
    if (diff_angle < detail::readGlobal<f32>(0x101d6da8u))
        return detail::readGlobal<f32>(0x101d6dacu);
    if (diff_angle < detail::readGlobal<f32>(0x101d6db0u))
        return zero;
    if (diff_angle < detail::readGlobal<f32>(0x101d6db4u))
        return detail::readGlobal<f32>(0x101d6db8u);
    if (diff_angle < detail::readGlobal<f32>(0x101d6dbcu))
        return detail::readGlobal<f32>(0x101d6dc0u);
    return ((diff_angle - detail::readGlobal<f32>(0x101d6dc8u)) >= 0.0f)
               ? max_angle
               : detail::readGlobal<f32>(0x101d6dc4u);
}

} // namespace

void PlayerRideJump::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x80000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00100000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x840, detail::readField<u32>(actor, 0x840) | 0x2u);
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);

    botw::GuestLocal<std::array<u8, 12>> link_handle{};
    void* player_mgr = detail::readGlobalPtr(0x10463f38u);
    const f32 half = detail::readGlobal<f32>(0x101d6d7cu);
    const f32 zero = detail::readGlobal<f32>(0x101d6d78u);
    const f32 three = detail::readGlobal<f32>(0x101d6d80u);

    u32 acquired = 0u;
    if (detail::readField<s32>(player_mgr, 0x44) == -1) {
        botw::abi::call<void>(0x031f9dc0u, link_handle.ptr(), nullptr);
    } else {
        void* locker =
            botw::abi::call<void*>(0x0378d87cu, detail::readField<u32>(player_mgr, 0x40));
        void* target_actor = botw::abi::call<void*>(
            0x0378d8dcu, detail::readField<u32>(player_mgr, 0x40),
            detail::readField<u32>(player_mgr, 0x44), detail::readField<u8>(player_mgr, 0x48));
        if (target_actor != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x101d6d40u);
            }
            if (detail::vcallAt<u32>(target_actor, 0xe8, 0x0c,
                                     botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                target_actor = nullptr;
            }
            acquired = botw::abi::call<u32>(0x031f9dc0u, link_handle.ptr(), target_actor);
        }
        if (locker != nullptr)
            botw::abi::call<void>(0x030bb69cu, locker);
    }

    if (acquired != 0u) {
        void* target_mtx = botw::abi::call<void*>(0x030e3a9cu, link_handle.ptr());
        f32 fwd_x = detail::readField<f32>(target_mtx, 0x08);
        f32 fwd_y = detail::readField<f32>(target_mtx, 0x18);
        f32 fwd_z = detail::readField<f32>(target_mtx, 0x28);
        const f32 fwd_sq = std::fmaf(fwd_z, fwd_z, std::fmaf(fwd_x, fwd_x, fwd_y * fwd_y));
        if (fwd_sq > zero) {
            const f32 inv_len = invSqrtRideJump(fwd_sq, half, three);
            fwd_x *= inv_len;
            fwd_y *= inv_len;
            fwd_z *= inv_len;
        }
        const f32 target_angle = botw::abi::call<f32>(0x04210e90u, fwd_x, fwd_z);
        const f32 rad_to_deg = detail::readGlobal<f32>(0x101d6d84u);
        const f32 base_angle = target_angle * rad_to_deg;

        actor = detail::ptrOf(mActor);
        void* target_pos = botw::abi::call<void*>(0x030e3b74u, link_handle.ptr());
        const f32 rel_x =
            detail::readField<f32>(actor, 0x1238) - detail::readField<f32>(target_pos, 0x00);
        const f32 rel_z =
            detail::readField<f32>(actor, 0x1240) - detail::readField<f32>(target_pos, 0x08);
        const f32 rel_angle = botw::abi::call<f32>(0x04210e90u, rel_x, rel_z);
        const f32 snapped_diff = snapRideAngle(std::fmaf(rel_angle, rad_to_deg, -base_angle), zero);

        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              snapped_diff);
        const f32 total_rad = (base_angle + snapped_diff) * detail::readGlobal<f32>(0x101d6dccu);

        void* copy_mtx = botw::abi::call<void*>(0x030e3a9cu, link_handle.ptr());
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12c8, detail::readField<u32>(copy_mtx, 0x0c));
        detail::writeField<u32>(actor, 0x12cc, detail::readField<u32>(copy_mtx, 0x1c));
        detail::writeField<u32>(actor, 0x12d0, detail::readField<u32>(copy_mtx, 0x2c));

        void* extent_vec = botw::abi::call<void*>(0x030e4334u, link_handle.ptr());
        const f32 ext_z = detail::readField<f32>(extent_vec, 0x08);
        const f32 ext_x = detail::readField<f32>(extent_vec, 0x00);
        const f32 ext_sq = std::fmaf(ext_x, ext_x, ext_z * ext_z);
        const f32 ext_len =
            (ext_sq > zero) ? (invSqrtRideJump(ext_sq, half, three) * ext_sq) : (zero * ext_sq);

        actor = detail::ptrOf(mActor);
        detail::writeField<f32>(actor, 0x12c8,
                                detail::readField<f32>(actor, 0x12c8) + fwd_x * ext_len);
        detail::writeField<f32>(actor, 0x12cc,
                                detail::readField<f32>(actor, 0x12cc) + fwd_y * ext_len);
        detail::writeField<f32>(actor, 0x12d0,
                                detail::readField<f32>(actor, 0x12d0) + fwd_z * ext_len);

        actor = detail::ptrOf(mActor);
        const f32 offset_y = detail::readField<f32>(detail::ptrOf(mRideOffsetPosY_s), 0x0);
        detail::writeField<f32>(actor, 0x12cc, detail::readField<f32>(actor, 0x12cc) + offset_y);

        const f32 sin_angle = botw::abi::call<f32>(0x04210514u, total_rad);
        const f32 offset_xz_sin = detail::readField<f32>(detail::ptrOf(mRideOffsetPosXZ_s), 0x0);
        actor = detail::ptrOf(mActor);
        detail::writeField<f32>(
            actor, 0x12c8,
            std::fmaf(sin_angle, offset_xz_sin, detail::readField<f32>(actor, 0x12c8)));

        const f32 cos_angle = botw::abi::call<f32>(0x04210d48u, total_rad);
        const f32 offset_xz_cos = detail::readField<f32>(detail::ptrOf(mRideOffsetPosXZ_s), 0x0);
        actor = detail::ptrOf(mActor);
        detail::writeField<f32>(
            actor, 0x12d0,
            std::fmaf(cos_angle, offset_xz_cos, detail::readField<f32>(actor, 0x12d0)));
    }

    actor = detail::ptrOf(mActor);
    f32 move_x = detail::readField<f32>(actor, 0x12c8) - detail::readField<f32>(actor, 0x1238);
    f32 move_y = detail::readField<f32>(actor, 0x12cc) - detail::readField<f32>(actor, 0x123c);
    f32 move_z = detail::readField<f32>(actor, 0x12d0) - detail::readField<f32>(actor, 0x1240);

    void* mover = botw::abi::call<void*>(0x037966a8u, actor);
    if (mover != nullptr) {
        botw::GuestLocal<be<u32>> mode_first(4u);
        botw::abi::call<void>(0x0344ba94u, mover, mode_first.ptr());
        botw::GuestLocal<be<u32>> mode_second(3u);
        botw::abi::call<void>(0x0344a898u, mover, mode_second.ptr());
    }

    const f32 move_sq = std::fmaf(move_z, move_z, std::fmaf(move_x, move_x, move_y * move_y));
    if (move_sq > zero) {
        const f32 inv_len = invSqrtRideJump(move_sq, half, three);
        move_x *= inv_len;
        move_y *= inv_len;
        move_z *= inv_len;
    }

    const f32 yaw = botw::abi::call<f32>(0x04210e90u, move_x, move_z);
    botw::abi::call<void>(0x02d6859cu, detail::ptrOf(mActor), yaw);

    botw::GuestLocal<be<u32>> anim_out{};
    actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02d5a5d8u, actor, anim_out.ptr());
    detail::writeField<u32>(actor, 0x1694, static_cast<u32>(*anim_out));

    botw::abi::call<void>(0x02cc8a84u, this);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          botw::global_ptr_at<u8, 0x101d6dd0u>(), 1u,
                          detail::readGlobal<f32>(0x101d6d70u));
    botw::abi::call<void>(0x031f9d70u, link_handle.ptr(), 2u);
}

void PlayerRideJump::loadParams_() {
    getStaticParam(&mRideOffsetPosY_s, "RideOffsetPosY");
    getStaticParam(&mRideOffsetPosXZ_s, "RideOffsetPosXZ");
    getStaticParam(&mRideJumpTime_s, "RideJumpTime");
}

bool PlayerRideJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffecu, 0x1049108cu, 0x101d6d60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6d10u>>(type);
}

bool PlayerRideJump::isChangeable() const { return false; }

void PlayerRideJump::calc_() {
    botw::abi::call<void>(0x02cc9540u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x12fc);
    if (fval_1 > 1.1920929e-07f) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02cc8b6c, &PlayerRideJump::enter_);
BOTW_EXPORT(0x02cc97c8, &PlayerRideJump::calc_);
BOTW_EXPORT(0x02cc9a34, &PlayerRideJump::loadParams_);

BOTW_EXPORT(0x02cc9d8c, &PlayerRideJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc9ecc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc9f20, &PlayerRideJump::isChangeable);

} // namespace uking::action
