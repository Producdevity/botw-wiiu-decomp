// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWaitEx.h"

namespace uking::action {

bool WaterFloatWaitEx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af9cu, 0x1048af98u, 0x100bbb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048af90u, 0x1048af94u, 0x100bbb8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bbb7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bbb6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbb5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbb4cu>>(type);
}

bool WaterFloatWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f5e4u, this, heap);
}

void WaterFloatWaitEx::leave_() { botw::abi::tail_call<void>(0x0245f7c0u, this); }

void WaterFloatWaitEx::loadParams_() {
    botw::abi::call<void>(0x0245f7c4u, this); // uking::action::WaterFloatWait::loadParams_
    getStaticParam(&mAdditionalPosReduceRatio_s, "AdditionalPosReduceRatio");
    getStaticParam(&mAdditionalAngleReduceRatio_s, "AdditionalAngleReduceRatio");
    getStaticParam(&mAdditionalVelocityMax_s, "AdditionalVelocityMax");
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
}

BOTW_EXPORT(0x02460470, &WaterFloatWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245fc48, &WaterFloatWaitEx::init_);
BOTW_EXPORT(0x024602d0, &WaterFloatWaitEx::leave_);
BOTW_EXPORT(0x024602d4, &WaterFloatWaitEx::loadParams_);

} // namespace uking::action
