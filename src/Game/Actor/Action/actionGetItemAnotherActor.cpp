// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetItemAnotherActor.h"

namespace uking::action {

void GetItemAnotherActor::loadParams_() {
    getDynamicParam(&mGetActorName_d, "GetActorName");
    getAITreeVariable(&mGetNumLeft_a, "GetNumLeft");
}

bool GetItemAnotherActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489058u, 0x1048905cu, 0x1006231cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006230cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100622fcu>>(type);
}

BOTW_EXPORT(0x02252a90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02252b3c, &GetItemAnotherActor::loadParams_);
BOTW_EXPORT(0x02253198, &GetItemAnotherActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
