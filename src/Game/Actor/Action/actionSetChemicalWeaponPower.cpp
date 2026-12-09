// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetChemicalWeaponPower.h"

namespace uking::action {

bool SetChemicalWeaponPower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e14u, 0x10486e18u, 0x10011ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011ed0u>>(type);
}

BOTW_EXPORT(0x020919f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02091fb8, &SetChemicalWeaponPower::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
