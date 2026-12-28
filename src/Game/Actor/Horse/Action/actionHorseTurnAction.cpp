// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseTurnAction.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"
#include "Game/Actor/Action/actionMath.h"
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
        const f32 inv = detail::invSqrt(len_sq);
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

void HorseTurnAction::calc_() {
    constexpr f32 kRadToDeg = 57.2957763671875f;
    void* actor = detail::ptrOf(mActor);
    void* nav = botw::abi::call<void*>(0x037966a8u, actor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (!nav || !comp) {
        detail::setFailed(this);
        return;
    }

    void* as_list = detail::readPtr(actor, 0x394);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        botw::abi::call<void>(0x032fdfbcu, detail::fieldPtr(comp, 0x08), 0u);
        botw::abi::call<void>(0x03309c1cu, comp, as_list, nav);
        return;
    }

    struct RawSafeString {
        be<u32> str;
        be<u32> vtbl;
    };
    botw::GuestLocal<RawSafeString> desc;
    desc->str = detail::readGlobal<u32>(0x102a9434u);
    desc->vtbl = detail::readGlobal<u32>(0x102a9438u);
    if (botw::abi::call<u32>(0x0370f324u, as_list, 22u, 0u, 0u, 0u, desc.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x03309c1cu, comp, as_list, nav);
        return;
    }

    f32 dx = static_cast<f32>(mTargetDirection_d->x);
    f32 dz = static_cast<f32>(mTargetDirection_d->z);
    const f32 len_sq = std::fma(dx, dx, dz * dz);
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        dx *= inv;
        dz *= inv;
    }

    const f32 fx = detail::readField<f32>(nav, 0x34);
    const f32 fz = detail::readField<f32>(nav, 0x3c);
    f32 dot = std::fma(fz, dz, fx * dx + detail::readField<f32>(nav, 0x38) * 0.0f);
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;

    const f32 angle_deg = botw::abi::call<f32>(0x04211114u, dot) * kRadToDeg;
    const f32 cross_y = std::fma(fx, dz, -(fz * dx));
    const bool turn_left = cross_y >= 0.0f;
    const f32 tol = static_cast<f32>(*detail::ptrOf(mGoalDegTolerance_s));
    if (!(angle_deg > tol)) {
        detail::setFinished(this);
        return;
    }

    const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    const u32 target_addr = turn_left ? 0x1054d5f8u : 0x1054d5f0u;
    auto* target = detail::globalPtr<const sead::SafeString>(target_addr);
    if (!horse_detail::safeStringEqual(*cur_as, *target)) {
        botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08), target, 0u);
    }
    botw::abi::call<void>(0x03309c1cu, comp, as_list, nav);
}

BOTW_EXPORT(0x032d27ac, &HorseTurnAction::enter_);
BOTW_EXPORT(0x032d2ae0, &HorseTurnAction::calc_);
BOTW_EXPORT(0x032d3000, &HorseTurnAction::leave_);
BOTW_EXPORT(0x032d349c, &HorseTurnAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d2750, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d27a4, &HorseTurnAction::init_);
BOTW_EXPORT(0x032d3044, &HorseTurnAction::loadParams_);

BOTW_EXPORT(0x032d26c4, &constructAction<HorseTurnAction, 0x102a94c8u>);

} // namespace uking::action
