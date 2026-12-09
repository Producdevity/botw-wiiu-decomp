// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886acu, 0x104886b0u, 0x10047c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488688u, 0x10488684u, 0x10047c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10047c3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047c1cu>>(type);
}

BOTW_EXPORT(0x021d786c, &FlyingCharacterDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d79ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d54c0u>);

BOTW_EXPORT(0x021d774c,
            &constructActionWithPad<FlyingCharacterDamage, 0x10047c6cu, 0x021d53acu, 0x84u>);

} // namespace uking::action
