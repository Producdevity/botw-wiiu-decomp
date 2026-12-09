// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowArrowShoot.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BowArrowShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a98u, 0x10487a9cu, 0x10027574u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10027564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027534u>>(type);
}

BOTW_EXPORT(0x02122bec, &BowArrowShoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02122560, &constructActionWithPad<BowArrowShoot, 0x100275c4u, 0x03261350u, 0x7cu>);

} // namespace uking::action
