// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideChargeAttack.h"

namespace uking::ai {

void HorseRideChargeAttack::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackableAngle_s, "AttackableAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideChargeAttack::init_(sead::Heap* heap) { return true; }

void HorseRideChargeAttack::leave_() {}

bool HorseRideChargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5f8u, 0x1048c5f4u, 0x10110ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110aa4u>>(type);
}

BOTW_EXPORT(0x026c19ec, &HorseRideChargeAttack::loadParams_);

BOTW_EXPORT(0x026c11c4, &HorseRideChargeAttack::init_);
BOTW_EXPORT(0x026c19e8, &HorseRideChargeAttack::leave_);
BOTW_EXPORT(0x026c21f4, &HorseRideChargeAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
