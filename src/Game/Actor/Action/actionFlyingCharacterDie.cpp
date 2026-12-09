// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterDie.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886b4u, 0x104886b8u, 0x10047de4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488688u, 0x10488684u, 0x10047dd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10047dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047da4u>>(type);
}

BOTW_EXPORT(0x021d7ba4, &FlyingCharacterDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d7ce4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d54c0u>);

BOTW_EXPORT(0x021d7a00,
            &constructActionWithPad<FlyingCharacterDie, 0x10047dfcu, 0x021d53acu, 0x84u>);

} // namespace uking::action
