// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_Rotate.h"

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

BOTW_EXPORT(0x0215eabc, &DgnObj_DLC_CogWheel_Rotate::loadParams_);

BOTW_EXPORT(0x0215e124, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215efa8, &DgnObj_DLC_CogWheel_Rotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
