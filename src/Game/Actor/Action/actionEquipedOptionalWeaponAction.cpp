// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedOptionalWeaponAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EquipedOptionalWeaponAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488244u, 0x10488248u, 0x1029aa0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x1029a9fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a9ccu>>(type);
}

BOTW_EXPORT(0x03268830, &EquipedOptionalWeaponAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x03268698,
            &constructActionWithPad<EquipedOptionalWeaponAction, 0x1029aa34u, 0x03261350u, 0x78u>);

} // namespace uking::action
