// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEatForSunazarashiSPC.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EatForSunazarashiSPC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488118u, 0x1048811cu, 0x100373d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488110u, 0x10488114u, 0x100373c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100373b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100373a8u>>(type);
}

bool EatForSunazarashiSPC::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032c7334u, this, heap);
}
void EatForSunazarashiSPC::calc_() { botw::abi::tail_call<void>(0x032c7440u, this); }

void EatForSunazarashiSPC::loadParams_() {
    botw::abi::call<void>(0x032c7ac8u, this);
    getAITreeVariable(&mPrevEatActorName_a, "PrevEatActorName");
}

BOTW_EXPORT(0x0217d1ec, &EatForSunazarashiSPC::loadParams_);
BOTW_EXPORT(0x0217cecc, &EatForSunazarashiSPC::init_);
BOTW_EXPORT(0x0217d0bc, &EatForSunazarashiSPC::calc_);
BOTW_EXPORT(0x0217ce78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032c72e0u>);
BOTW_EXPORT(0x0217d9f8, &EatForSunazarashiSPC::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0217ce0c,
            &constructActionWithPad<EatForSunazarashiSPC, 0x10037624u, 0x032c71d4u, 0x2cu>);

} // namespace uking::action
