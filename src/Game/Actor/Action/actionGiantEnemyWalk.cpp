// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantEnemyWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantEnemyWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489110u, 0x10489114u, 0x100647bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489108u, 0x1048910cu, 0x100647acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1006479cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006478cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006477cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006476cu>>(type);
}

BOTW_EXPORT(0x0225d56c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0225d218u>);
BOTW_EXPORT(0x0225d6cc, &GiantEnemyWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0225d508, &constructActionWithPad<GiantEnemyWalk, 0x100647dcu, 0x0225d1acu, 0x84u>);

} // namespace uking::action
