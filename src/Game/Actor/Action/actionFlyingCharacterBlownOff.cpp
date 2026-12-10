// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterBlownOff.h"

namespace uking::action {

bool FlyingCharacterBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048869cu, 0x104886a0u, 0x100478b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100478a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047888u>>(type);
}

bool FlyingCharacterBlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d8208u, this, heap);
}
void FlyingCharacterBlownOff::calc_() { botw::abi::tail_call<void>(0x021d83a0u, this); }
void FlyingCharacterBlownOff::leave_() { botw::abi::tail_call<void>(0x021d8494u, this); }

void FlyingCharacterBlownOff::loadParams_() {
    botw::abi::call<void>(0x021d84e4u, this);
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

BOTW_EXPORT(0x021d6db0, &FlyingCharacterBlownOff::loadParams_);
BOTW_EXPORT(0x021d6bfc, &FlyingCharacterBlownOff::init_);
BOTW_EXPORT(0x021d6da8, &FlyingCharacterBlownOff::calc_);
BOTW_EXPORT(0x021d6dac, &FlyingCharacterBlownOff::leave_);
BOTW_EXPORT(0x021d6ba8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);
BOTW_EXPORT(0x021d72f8, &FlyingCharacterBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
