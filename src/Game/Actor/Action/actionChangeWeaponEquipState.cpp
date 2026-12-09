// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeWeaponEquipState.h"

namespace uking::action {

void ChangeWeaponEquipState::loadParams_() { getDynamicParam(&mEquipState_d, "EquipState"); }

bool ChangeWeaponEquipState::init_(sead::Heap* heap) { return true; }

bool ChangeWeaponEquipState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c0cu, 0x10487c10u, 0x1002ad20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ad10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ad00u>>(type);
}

BOTW_EXPORT(0x0213d134, &ChangeWeaponEquipState::loadParams_);

BOTW_EXPORT(0x0213cc38, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213d12c, &ChangeWeaponEquipState::init_);
BOTW_EXPORT(0x0213d720, &ChangeWeaponEquipState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
