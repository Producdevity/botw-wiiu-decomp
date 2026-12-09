// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoAutoPlacementEnemyDeadlyQuest.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NoAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870b8u, 0x104870bcu, 0x100102ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100102dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100102ccu>>(type);
}

BOTW_EXPORT(0x020879a8, &constructAction<NoAutoPlacementEnemyDeadlyQuest, 0x10010304u>);
BOTW_EXPORT(0x02087a0c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02087ba0, &NoAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
