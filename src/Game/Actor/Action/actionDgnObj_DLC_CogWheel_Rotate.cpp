// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_Rotate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DgnObj_DLC_CogWheel_Rotate::loadParams_() {
    getStaticParam(&mTargetAngularDisplPerSec_s, "TargetAngularDisplPerSec");
    getDynamicParam(&mIsRegisteredFrame_d, "IsRegisteredFrame");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mIsClockWiseRotation_m, "IsClockWiseRotation");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

bool DgnObj_DLC_CogWheel_Rotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487eacu, 0x10487ea8u, 0x100314acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003149cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003148cu>>(type);
}

void DgnObj_DLC_CogWheel_Rotate::leave_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x7c);
    botw::abi::tail_call<void>(0x0348e0e0u, val_1, val_2);
}

BOTW_EXPORT(0x0215ea98, &DgnObj_DLC_CogWheel_Rotate::leave_);
BOTW_EXPORT(0x0215eabc, &DgnObj_DLC_CogWheel_Rotate::loadParams_);

BOTW_EXPORT(0x0215e124, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215efa8, &DgnObj_DLC_CogWheel_Rotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
