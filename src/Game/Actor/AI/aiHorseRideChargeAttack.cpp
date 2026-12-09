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

BOTW_EXPORT(0x026c19ec, &HorseRideChargeAttack::loadParams_);

} // namespace uking::ai
