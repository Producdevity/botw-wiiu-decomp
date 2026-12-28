// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTakeoffFromCeilLook.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct RangePairTakeoffCeil {
    be<u32> lo{};
    be<u32> hi{};
};
BOTW_CHECK_SIZE(RangePairTakeoffCeil, 0x08);

f32 invSqrtTakeoffCeil(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

} // namespace

void TakeoffFromCeilLook::loadParams_() {
    getStaticParam(&mDescentSpeed_s, "DescentSpeed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

bool TakeoffFromCeilLook::init_(sead::Heap* heap) { return true; }

void TakeoffFromCeilLook::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* sub = botw::abi::call<void*>(0x037966a8u, actor);
    if (sub == nullptr) {
        setFailed();
        return;
    }

    void* as_ctrl = detail::readPtr<void>(actor, 0x394);
    if (as_ctrl != nullptr) {
        botw::GuestLocal<RangePairTakeoffCeil> move_range{};
        move_range->lo = detail::readGlobal<u32>(0x100afac8u);
        move_range->hi = detail::readGlobal<u32>(0x100afaccu);
        if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x2fu, 0u, 0u, 0u, move_range.ptr(), 1u) !=
            0u) {
            const f32 descent_speed = detail::readField<f32>(detail::ptrOf(mDescentSpeed_s), 0x0);
            const f32 target_x = detail::readField<f32>(sub, 0x4c) * descent_speed;
            const f32 target_y = detail::readField<f32>(sub, 0x50) * descent_speed;
            const f32 target_z = detail::readField<f32>(sub, 0x54) * descent_speed;

            botw::GuestLocal<sead::Vector3f> cur_vel{};
            botw::abi::call<void>(0x0344a890u, sub, cur_vel.ptr());

            const f32 vel_scale = detail::readGlobal<f32>(0x100afb18u);
            const f32 one_val = detail::readGlobal<f32>(0x100afb1cu);
            const f32 scaled_x = static_cast<f32>(cur_vel->x) * vel_scale;
            const f32 scaled_y = static_cast<f32>(cur_vel->y) * vel_scale;
            const f32 scaled_z = static_cast<f32>(cur_vel->z) * vel_scale;

            const f32 acc_ratio = detail::readField<f32>(detail::ptrOf(mAccRatio_s), 0x0);
            const u32 core_id = botw::abi::call<u32>(0x04005070u);
            const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
            void* world_mgr = detail::readGlobalPtr<void>(0x1047c258u);
            const s32 dt_off = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
            const f32 dt = detail::readField<f32>(detail::readPtr<void>(world_mgr, dt_off), 0x0);
            const f32 pow_val = botw::abi::call<f32>(0x0421067cu, one_val - acc_ratio, dt);
            const f32 blend = one_val - pow_val;

            botw::GuestLocal<sead::Vector3f> out_vel{};
            out_vel->x = scaled_x + (target_x - scaled_x) * blend;
            out_vel->y = scaled_y + (target_y - scaled_y) * blend;
            out_vel->z = scaled_z + (target_z - scaled_z) * blend;
            botw::abi::call<void>(0x02b738c8u, sub, out_vel.ptr());
        } else {
            const f32 pos_reduce = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
            botw::abi::call<void>(0x02b73a54u, sub, pos_reduce);
        }

        botw::GuestLocal<RangePairTakeoffCeil> rot_range{};
        rot_range->lo = detail::readGlobal<u32>(0x100afac8u);
        rot_range->hi = detail::readGlobal<u32>(0x100afaccu);
        if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x29u, 0u, 0u, 0u, rot_range.ptr(), 1u) !=
            0u) {
            botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x28), actor);

            botw::GuestLocal<sead::Vector3f> gravity{};
            botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);

            f32 nx = -static_cast<f32>(gravity->x);
            f32 ny = -static_cast<f32>(gravity->y);
            f32 nz = -static_cast<f32>(gravity->z);
            const f32 sq_len = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
            const f32 norm_thresh = detail::readGlobal<f32>(0x100afb04u);
            f32 len = sq_len;
            if (sq_len > norm_thresh) {
                const f32 inv = invSqrtTakeoffCeil(sq_len, detail::readGlobal<f32>(0x100afb08u),
                                                   detail::readGlobal<f32>(0x100afb0cu));
                nx *= inv;
                ny *= inv;
                nz *= inv;
                len = sq_len * inv;
            }

            botw::GuestLocal<sead::Vector3f> target_up{};
            if (len < detail::readGlobal<f32>(0x100afb20u)) {
                detail::writeField<u32>(target_up.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
                detail::writeField<u32>(target_up.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
                detail::writeField<u32>(target_up.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));
            } else {
                detail::writeField<f32>(target_up.ptr(), 0x0, nx);
                detail::writeField<f32>(target_up.ptr(), 0x4, ny);
                detail::writeField<f32>(target_up.ptr(), 0x8, nz);
            }

            const f32 rot_ratio = detail::readField<f32>(detail::ptrOf(mRotRatio_s), 0x0);
            const f32 rot_speed = detail::readField<f32>(detail::ptrOf(mRotSpeed_s), 0x0);
            botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x28),
                                  detail::fieldPtr(this, 0x4c), target_up.ptr(), 1u, rot_ratio,
                                  rot_speed, norm_thresh);
            botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x28), sub);
        } else {
            const f32 rot_reduce = detail::readField<f32>(detail::ptrOf(mRotReduceRatio_s), 0x0);
            botw::abi::call<void>(0x02b744a0u, sub, rot_reduce);
        }
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        setFinished();
    }
}

void TakeoffFromCeilLook::leave_() {}

bool TakeoffFromCeilLook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab98u, 0x1048ab94u, 0x100afaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afad0u>>(type);
}

BOTW_EXPORT(0x0241d744, &TakeoffFromCeilLook::loadParams_);

BOTW_EXPORT(0x0241d100, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0241d154, &TakeoffFromCeilLook::init_);
BOTW_EXPORT(0x0241d2d4, &TakeoffFromCeilLook::calc_);
BOTW_EXPORT(0x0241d740, &TakeoffFromCeilLook::leave_);
BOTW_EXPORT(0x0241d92c, &TakeoffFromCeilLook::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
