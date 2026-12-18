// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseTurnAction.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

[[maybe_unused]] f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * half_est;
}

[[maybe_unused]] void calcTurnAngleAndSign(const sead::Vector3f& target_dir,
                                           const void* motion_ctrl, f32& out_deg, f32& out_sign) {
    f32 dx = static_cast<f32>(target_dir.x);
    f32 dy = 0.0f;
    f32 dz = static_cast<f32>(target_dir.z);
    const f32 len_sq = std::fmaf(dx, dx, dz * dz);
    const auto* front =
        reinterpret_cast<const sead::Vector3f*>(reinterpret_cast<const u8*>(motion_ctrl) + 0x34);
    if (len_sq > 0.0f) {
        const f32 inv = rsqrtFast(len_sq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    const f32 fx = static_cast<f32>(front->x);
    const f32 fy = static_cast<f32>(front->y);
    const f32 fz = static_cast<f32>(front->z);
    f32 dot = std::fmaf(fz, dz, fx * dx + fy * dy);
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;

    const f32 rad = botw::abi::call<f32>(0x04211114u, dot);
    out_deg = rad * 57.2957763671875f;
    const f32 cross_y = std::fmaf(fx, dz, -(fz * dx));
    out_sign = (cross_y >= 0.0f) ? 1.0f : -1.0f;
}

} // namespace

bool HorseTurnAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdf8u, 0x10492d0cu, 0x102a945cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a944cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a943cu>>(type);
}

bool HorseTurnAction::init_([[maybe_unused]] sead::Heap* heap) { return true; }

void HorseTurnAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.setDirect(mFlags.getDirect() | 0x4u);
    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    auto* horse_unit = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!motion_ctrl || !horse_unit) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    f32 deg = 0.0f;
    f32 sign = 0.0f;
    calcTurnAngleAndSign(*mTargetDirection_d, motion_ctrl, deg, sign);

    if (deg > static_cast<f32>(*mGoalDegToleranceAtEnter_s)) {
        if (sign > 0.0f) {
            botw::abi::call<void>(0x032fe034u, horse_unit + 8, detail::globalPtr(0x1054d5f8u), 0u);
        } else {
            botw::abi::call<void>(0x032fe034u, horse_unit + 8, detail::globalPtr(0x1054d5f0u), 0u);
        }
    } else {
        botw::abi::call<void>(0x032fdfbcu, horse_unit + 8, 0u);
        botw::abi::call<void>(0x030ea2ccu, this);
    }
}

void HorseTurnAction::loadParams_() {
    getStaticParam(&mGoalDegToleranceAtEnter_s, "GoalDegToleranceAtEnter");
    getStaticParam(&mGoalDegTolerance_s, "GoalDegTolerance");
    getDynamicParam(&mTargetDirection_d, "TargetDirection");
}

void HorseTurnAction::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
}

BOTW_EXPORT(0x032d27ac, &HorseTurnAction::enter_);
BOTW_EXPORT(0x032d3000, &HorseTurnAction::leave_);
BOTW_EXPORT(0x032d349c, &HorseTurnAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d2750, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d27a4, &HorseTurnAction::init_);
BOTW_EXPORT(0x032d3044, &HorseTurnAction::loadParams_);

BOTW_EXPORT(0x032d26c4, &constructAction<HorseTurnAction, 0x102a94c8u>);

} // namespace uking::action
