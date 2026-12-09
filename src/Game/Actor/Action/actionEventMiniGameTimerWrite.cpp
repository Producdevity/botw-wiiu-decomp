// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTimerWrite.h"

namespace uking::action {

void EventMiniGameTimerWrite::loadParams_() {
    getDynamicParam(&mGameDataIntNameMintues_d, "GameDataIntNameMintues");
    getDynamicParam(&mGameDataIntNameSeconds_d, "GameDataIntNameSeconds");
    getDynamicParam(&mGameDataIntNameMiliseconds_d, "GameDataIntNameMiliseconds");
}

bool EventMiniGameTimerWrite::init_(sead::Heap* heap) { return true; }

bool EventMiniGameTimerWrite::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883e4u, 0x104883e8u, 0x1003f008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003eff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003efe8u>>(type);
}

BOTW_EXPORT(0x021aa218, &EventMiniGameTimerWrite::loadParams_);

BOTW_EXPORT(0x021aa060, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021aa210, &EventMiniGameTimerWrite::init_);
BOTW_EXPORT(0x021aaa5c, &EventMiniGameTimerWrite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
