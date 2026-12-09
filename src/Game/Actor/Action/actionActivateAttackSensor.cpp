// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActivateAttackSensor.h"

namespace uking::action {

void ActivateAttackSensor::loadParams_() {
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mFramesActive_s, "FramesActive");
    getStaticParam(&mIsSuccessFinishCounterEnd_s, "IsSuccessFinishCounterEnd");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUseMapUnitParamForDamage_s, "UseMapUnitParamForDamage");
    getStaticParam(&mAtkSensorName_s, "AtkSensorName");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

bool ActivateAttackSensor::init_(sead::Heap* heap) { return true; }

bool ActivateAttackSensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d40u, 0x10486d44u, 0x1000a4e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a4d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a4c8u>>(type);
}

BOTW_EXPORT(0x02066270, &ActivateAttackSensor::loadParams_);

BOTW_EXPORT(0x02065f80, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02065fd4, &ActivateAttackSensor::init_);
BOTW_EXPORT(0x02066544, &ActivateAttackSensor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
