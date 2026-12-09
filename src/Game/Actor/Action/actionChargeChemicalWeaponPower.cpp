// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChargeChemicalWeaponPower.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e1cu, 0x10486e20u, 0x1000bb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e14u, 0x10486e18u, 0x1000bb08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000baf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000bae8u>>(type);
}

BOTW_EXPORT(0x0206fdc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020919f4u>);
BOTW_EXPORT(0x020703c4, &ChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0206fd60,
            &constructActionWithPad<ChargeChemicalWeaponPower, 0x1000bb74u, 0x02091988u, 0x4u>);

} // namespace uking::action
