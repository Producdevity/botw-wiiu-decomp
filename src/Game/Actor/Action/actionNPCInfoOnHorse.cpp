// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCInfoOnHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCInfoOnHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d38u, 0x10489d3cu, 0x10083e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083e0cu>>(type);
}

BOTW_EXPORT(0x02317d8c, &constructAction<NPCInfoOnHorse, 0x10083e50u>);
BOTW_EXPORT(0x02317df0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231814c, &NPCInfoOnHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
