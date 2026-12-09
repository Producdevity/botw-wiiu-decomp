// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingBirdDie.h"

namespace uking::action {

void FlyingBirdDie::loadParams_() {
    botw::abi::call<void>(0x021d5a2cu, this); // uking::action::FlyingActorDamageBase::loadParams_
    getStaticParam(&mEnableHitGroundCheckTimer_s, "EnableHitGroundCheckTimer");
    getStaticParam(&mIsChangeStateFallOnce_s, "IsChangeStateFallOnce");
}

bool FlyingBirdDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488694u, 0x10488698u, 0x100476f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488688u, 0x10488684u, 0x100476e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x100476d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100476c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100476b8u>>(type);
}

bool FlyingBirdDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d5514u, this, heap);
}
void FlyingBirdDie::calc_() { botw::abi::tail_call<void>(0x021d59ccu, this); }
void FlyingBirdDie::leave_() { botw::abi::tail_call<void>(0x021d5a28u, this); }

BOTW_EXPORT(0x021d66c8, &FlyingBirdDie::init_);
BOTW_EXPORT(0x021d6724, &FlyingBirdDie::calc_);
BOTW_EXPORT(0x021d6728, &FlyingBirdDie::leave_);
BOTW_EXPORT(0x021d672c, &FlyingBirdDie::loadParams_);

BOTW_EXPORT(0x021d6674, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d54c0u>);
BOTW_EXPORT(0x021d698c, &FlyingBirdDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
