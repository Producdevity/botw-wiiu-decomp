// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LandHumEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02594ef8u, this); // uking::ai::EnemyBaseFindPlayer::loadParams_
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mChemicalSearchDist_s, "ChemicalSearchDist");
    getStaticParam(&mNoSearchDist_s, "NoSearchDist");
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mChemicalActionDist_s, "ChemicalActionDist");
    getStaticParam(&mThrowWeaponPer_s, "ThrowWeaponPer");
    getStaticParam(&mThrowWeaponDist_s, "ThrowWeaponDist");
    getStaticParam(&mNoChemSearchWpIdx_s, "NoChemSearchWpIdx");
    getStaticParam(&mNoBurnWaterDepth_s, "NoBurnWaterDepth");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

bool LandHumEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b788u, 0x1048b78cu, 0x1011991cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x101198fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101198ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101198dcu>>(type);
}

BOTW_EXPORT(0x026f977c, &LandHumEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x026fab38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026fabc4, &LandHumEnemyFindPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
