// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetActorNameToGameDataString.h"

namespace uking::action {

void SetActorNameToGameDataString::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool SetActorNameToGameDataString::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a464u, 0x1048a468u, 0x100998c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100998b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100998a0u>>(type);
}

BOTW_EXPORT(0x0239da4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239db04, &SetActorNameToGameDataString::loadParams_);
BOTW_EXPORT(0x0239e03c, &SetActorNameToGameDataString::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
