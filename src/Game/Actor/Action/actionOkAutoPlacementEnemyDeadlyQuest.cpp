// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOkAutoPlacementEnemyDeadlyQuest.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OkAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870c8u, 0x104870ccu, 0x10010754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010734u>>(type);
}

BOTW_EXPORT(0x02088710, &constructAction<OkAutoPlacementEnemyDeadlyQuest, 0x1001076cu>);
BOTW_EXPORT(0x02088774, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208893c, &OkAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
