// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallDie.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FlyingCharacterFreeFallDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886c4u, 0x104886c8u, 0x100482ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100482bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100482acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004829cu>>(type);
}

bool FlyingCharacterFreeFallDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d8208u, this, heap);
}
void FlyingCharacterFreeFallDie::calc_() { botw::abi::tail_call<void>(0x021d83a0u, this); }
void FlyingCharacterFreeFallDie::leave_() { botw::abi::tail_call<void>(0x021d8494u, this); }

void FlyingCharacterFreeFallDie::loadParams_() {
    botw::abi::call<void>(0x021d84e4u, this);
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

void FlyingCharacterFreeFallDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021d830cu, this);
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x021d8aec, &FlyingCharacterFreeFallDie::enter_);
BOTW_EXPORT(0x021d8b28, &FlyingCharacterFreeFallDie::loadParams_);
BOTW_EXPORT(0x021d8ae8, &FlyingCharacterFreeFallDie::init_);
BOTW_EXPORT(0x021d8b20, &FlyingCharacterFreeFallDie::calc_);
BOTW_EXPORT(0x021d8b24, &FlyingCharacterFreeFallDie::leave_);
BOTW_EXPORT(0x021d8a94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);
BOTW_EXPORT(0x021d8f7c, &FlyingCharacterFreeFallDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
