// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantPunchWithAddEntitySensor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantPunchWithAddEntitySensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489160u, 0x10489164u, 0x100652bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489158u, 0x1048915cu, 0x100652acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x1006529cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1006528cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006527cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006526cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006525cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006524cu>>(type);
}

bool GiantPunchWithAddEntitySensor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0225efbcu, this, heap);
}
void GiantPunchWithAddEntitySensor::calc_() { botw::abi::tail_call<void>(0x0225eff4u, this); }
void GiantPunchWithAddEntitySensor::loadParams_() { botw::abi::tail_call<void>(0x0225f038u, this); }

BOTW_EXPORT(0x0225f4c4, &GiantPunchWithAddEntitySensor::init_);
BOTW_EXPORT(0x0225f568, &GiantPunchWithAddEntitySensor::calc_);
BOTW_EXPORT(0x0225f5fc, &GiantPunchWithAddEntitySensor::loadParams_);
BOTW_EXPORT(0x0225f470, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0225ef68u>);
BOTW_EXPORT(0x0225f738, &GiantPunchWithAddEntitySensor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0225f40c,
    &constructActionWithPad<GiantPunchWithAddEntitySensor, 0x100652d4u, 0x0225eeccu, 0x68u>);

} // namespace uking::action
