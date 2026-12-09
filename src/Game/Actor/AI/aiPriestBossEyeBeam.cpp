// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossEyeBeam.h"

namespace uking::ai {

void PriestBossEyeBeam::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mShotReviseAngleXU_s, "ShotReviseAngleXU");
    getStaticParam(&mShotReviseAngleXD_s, "ShotReviseAngleXD");
    getStaticParam(&mShotReviseAngleY_s, "ShotReviseAngleY");
    getStaticParam(&mIsCreateGuardEffect_s, "IsCreateGuardEffect");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getStaticParam(&mShotOffset_s, "ShotOffset");
}

BOTW_EXPORT(0x028162a4, &PriestBossEyeBeam::loadParams_);

} // namespace uking::ai
