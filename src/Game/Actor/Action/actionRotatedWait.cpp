// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRotatedWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RotatedWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 axis = static_cast<u32>(*detail::ptrOf(mRotAxis_m));
    if (axis == 0) {
        const auto* src = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549ddcu));
        mAxis.x = static_cast<f32>(src->x);
        mAxis.y = static_cast<f32>(src->y);
        mAxis.z = static_cast<f32>(src->z);
    } else if (axis == 1) {
        const auto* src = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549de8u));
        mAxis.x = static_cast<f32>(src->x);
        mAxis.y = static_cast<f32>(src->y);
        mAxis.z = static_cast<f32>(src->z);
    } else if (axis == 2) {
        const auto* src = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549df4u));
        mAxis.x = static_cast<f32>(src->x);
        mAxis.y = static_cast<f32>(src->y);
        mAxis.z = static_cast<f32>(src->z);
    }
    mFlags.set(Flag_Changeable);
    botw::abi::tail_call<void>(0x030ea2ccu, this);
}

void RotatedWait::loadParams_() {
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

bool RotatedWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a390u, 0x1048a394u, 0x1009709cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009708cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009707cu>>(type);
}

BOTW_EXPORT(0x02391778, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023917d4, &RotatedWait::enter_);
BOTW_EXPORT(0x02391960, &RotatedWait::loadParams_);
BOTW_EXPORT(0x02391ab4, &RotatedWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
