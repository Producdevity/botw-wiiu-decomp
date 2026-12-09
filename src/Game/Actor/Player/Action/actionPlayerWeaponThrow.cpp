// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWeaponThrow.h"

namespace uking::action {

void PlayerWeaponThrow::loadParams_() {
    getStaticParam(&mThrowSpeedY_s, "ThrowSpeedY");
    getStaticParam(&mThrowSpeedF_s, "ThrowSpeedF");
    getStaticParam(&mSquatThrowSpeedF_s, "SquatThrowSpeedF");
}

bool PlayerWeaponThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d4u, 0x10491178u, 0x101dda2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dda1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd9bcu>>(type);
}

bool PlayerWeaponThrow::isChangeable() const { return false; }

BOTW_EXPORT(0x02cfb304, &PlayerWeaponThrow::loadParams_);

BOTW_EXPORT(0x02cfb68c, &PlayerWeaponThrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfb7cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfb820, &PlayerWeaponThrow::isChangeable);

} // namespace uking::action
