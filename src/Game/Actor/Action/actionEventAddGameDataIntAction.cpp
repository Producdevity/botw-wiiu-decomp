// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAddGameDataIntAction.h"

namespace uking::action {

bool EventAddGameDataIntAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd44u, 0x10492920u, 0x1029ad10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ad00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029acf0u>>(type);
}

void EventAddGameDataIntAction::loadParams_() {
    getDynamicParam(&mIsSignInversion_d, "IsSignInversion");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
}

BOTW_EXPORT(0x032693d8, &EventAddGameDataIntAction::loadParams_);
BOTW_EXPORT(0x032691c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03269bc0, &EventAddGameDataIntAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
