// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedDeadlyBlowWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EquipedDeadlyBlowWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f04u, 0x10486f08u, 0x1000d520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1000d510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d4e0u>>(type);
}

BOTW_EXPORT(0x020784bc, &EquipedDeadlyBlowWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02077f04,
            &constructActionWithPad<EquipedDeadlyBlowWeapon, 0x1000d564u, 0x032676b0u, 0x10u>);

} // namespace uking::action
