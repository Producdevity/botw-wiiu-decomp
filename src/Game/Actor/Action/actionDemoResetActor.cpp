// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoResetActor.h"

namespace uking::action {

void DemoResetActor::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool DemoResetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcfcu, 0x104925d0u, 0x1028129cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028128cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1028127cu>>(type);
}

BOTW_EXPORT(0x03112738, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x031128f8, &DemoResetActor::loadParams_);
BOTW_EXPORT(0x03112cfc, &DemoResetActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
