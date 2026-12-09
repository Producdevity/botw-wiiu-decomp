// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordRoot.h"

namespace uking::ai {

void SiteBossLswordRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mFireBallAttackPower_s, "FireBallAttackPower");
    getStaticParam(&mFireBallMinDamage_s, "FireBallMinDamage");
    getStaticParam(&mBigFireBallAttackPower_s, "BigFireBallAttackPower");
    getStaticParam(&mBigFireBallMinDamage_s, "BigFireBallMinDamage");
    getStaticParam(&mWearFlameAttackPower_s, "WearFlameAttackPower");
    getStaticParam(&mWearFlameMinDamage_s, "WearFlameMinDamage");
    getStaticParam(&mBigFireBallScaleTime0_s, "BigFireBallScaleTime0");
    getStaticParam(&mBigFireBallScaleMax_s, "BigFireBallScaleMax");
    getStaticParam(&mBigFireBallScaleTime1_s, "BigFireBallScaleTime1");
    getStaticParam(&mBigFireBallMoveSpeed0_s, "BigFireBallMoveSpeed0");
    getStaticParam(&mBigFireBallMoveSpeed1_s, "BigFireBallMoveSpeed1");
    getStaticParam(&mBigFireBallPosOffset_s, "BigFireBallPosOffset");
    getStaticParam(&mBigFireBallRotOffset_s, "BigFireBallRotOffset");
}

BOTW_EXPORT(0x028bc3bc, &SiteBossLswordRoot::loadParams_);

} // namespace uking::ai
