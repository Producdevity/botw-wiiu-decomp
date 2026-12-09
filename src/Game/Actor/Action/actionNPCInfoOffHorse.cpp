// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCInfoOffHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCInfoOffHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d30u, 0x10489d34u, 0x10083ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083cd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083cc8u>>(type);
}

BOTW_EXPORT(0x02317910, &constructAction<NPCInfoOffHorse, 0x10083d0cu>);
BOTW_EXPORT(0x02317974, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02317cd0, &NPCInfoOffHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
