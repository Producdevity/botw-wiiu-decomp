// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCInfoOnNamedHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCInfoOnNamedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d40u, 0x10489d44u, 0x10083f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083f50u>>(type);
}

BOTW_EXPORT(0x02318208, &constructAction<NPCInfoOnNamedHorse, 0x10083f94u>);
BOTW_EXPORT(0x0231826c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023185c8, &NPCInfoOnNamedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
