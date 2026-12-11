// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActivateAttackSensor.h"

#include "Game/Actor/Action/actionCommon.h"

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

void ActivateAttackSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 frames = static_cast<f32>(*detail::ptrOf(mFramesActive_s));
    mDeactivated = 0;
    mTimerCur = frames;
    mTimerMax = frames;
    mTimerElapsed = detail::readGlobal<f32>(0x1000a4fcu);
    if (detail::readBool(*detail::ptrOf(mIsChangeable_s))) {
        mFlags.set(Flag_Changeable);
    }
    auto* sensor_ctrl = botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor));
    const s32 damage = detail::readBool(*detail::ptrOf(mUseMapUnitParamForDamage_s))
                           ? static_cast<s32>(*detail::ptrOf(mAttackPower_m))
                           : static_cast<s32>(*detail::ptrOf(mAtDamage_s));
    const f32 power_reduce = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mAtPowerReduce_s)));
    botw::abi::call<void>(0x02c14f90u, sensor_ctrl, static_cast<s32>(*detail::ptrOf(mAtType_s)),
                          static_cast<s32>(*detail::ptrOf(mAtAttr_s)), damage,
                          static_cast<s32>(*detail::ptrOf(mAtPower_s)),
                          static_cast<s32>(*detail::ptrOf(mAtImpact_s)),
                          static_cast<s32>(*detail::ptrOf(mAtShieldBreakPower_s)),
                          static_cast<s32>(*detail::ptrOf(mAtDirType_s)), power_reduce);
    botw::abi::call<void>(0x02c19ac4u, detail::ptrOf(mActor), &mAtkSensorName_s, 0u);
    botw::abi::call<void>(0x02c19ee0u, detail::ptrOf(mActor), &mAtkSensorName_s, 0u);
}

void ActivateAttackSensor::calc_() {
    if (static_cast<u8>(mDeactivated) != 0) {
        return;
    }
    botw::abi::call<void>(0x037924b4u, &mTimerCur);
    if (static_cast<f32>(mTimerCur) > 1.1920929e-07f) {
        return;
    }
    botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), &mAtkSensorName_s);
    botw::abi::call<void>(0x02c1a178u, detail::ptrOf(mActor), &mAtkSensorName_s, 0u);
    mDeactivated = 1;
    if (!detail::readBool(*detail::ptrOf(mIsSuccessFinishCounterEnd_s))) {
        return;
    }
    detail::setFinished(this);
}

void ActivateAttackSensor::leave_() {
    botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), &mAtkSensorName_s);
    botw::abi::call<void>(0x02c1a178u, detail::ptrOf(mActor), &mAtkSensorName_s, 0u);
}

BOTW_EXPORT(0x02065fdc, &ActivateAttackSensor::enter_);
BOTW_EXPORT(0x020661a0, &ActivateAttackSensor::calc_);
BOTW_EXPORT(0x0206622c, &ActivateAttackSensor::leave_);
BOTW_EXPORT(0x02066270, &ActivateAttackSensor::loadParams_);

BOTW_EXPORT(0x02065f80, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02065fd4, &ActivateAttackSensor::init_);
BOTW_EXPORT(0x02066544, &ActivateAttackSensor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
