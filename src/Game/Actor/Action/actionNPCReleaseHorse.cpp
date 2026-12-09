// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCReleaseHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCReleaseHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489db8u, 0x10489dbcu, 0x10085130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085110u>>(type);
}

BOTW_EXPORT(0x0231d64c, &constructAction<NPCReleaseHorse, 0x10085154u>);
BOTW_EXPORT(0x0231d6b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231d848, &NPCReleaseHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
