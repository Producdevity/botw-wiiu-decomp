// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopChargeChemicalWeaponPower.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StopChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871acu, 0x104871b0u, 0x10012498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e14u, 0x10486e18u, 0x10012488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012478u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012468u>>(type);
}

bool StopChargeChemicalWeaponPower::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02091a48u, this, heap);
}
void StopChargeChemicalWeaponPower::loadParams_() { botw::abi::tail_call<void>(0x02091a70u, this); }

BOTW_EXPORT(0x02092a88, &StopChargeChemicalWeaponPower::init_);
BOTW_EXPORT(0x02092a8c, &StopChargeChemicalWeaponPower::loadParams_);
BOTW_EXPORT(0x020928d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020919f4u>);
BOTW_EXPORT(0x02092d50, &StopChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02092870,
            &constructActionWithPad<StopChargeChemicalWeaponPower, 0x100124ecu, 0x02091988u, 0x4u>);

} // namespace uking::action
