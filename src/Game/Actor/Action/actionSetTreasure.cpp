// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTreasure.h"

namespace uking::action {

bool SetTreasure::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a574u, 0x1048a578u, 0x1009c938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c918u>>(type);
}

void SetTreasure::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
}

BOTW_EXPORT(0x023aa674, &SetTreasure::loadParams_);
BOTW_EXPORT(0x023aa544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023aaa98, &SetTreasure::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
