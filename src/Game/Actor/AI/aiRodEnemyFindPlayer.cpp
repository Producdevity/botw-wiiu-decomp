// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRodEnemyFindPlayer.h"

namespace uking::ai {

void RodEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x026f977cu, this); // uking::ai::LandHumEnemyFindPlayer::loadParams_
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mMagicIntervalIntensity_s, "MagicIntervalIntensity");
    getStaticParam(&mMagicCheckInterval_s, "MagicCheckInterval");
    getStaticParam(&mRodWeaponIdx_s, "RodWeaponIdx");
    getStaticParam(&mMagicAttackDir_s, "MagicAttackDir");
}

BOTW_EXPORT(0x028763a0, &RodEnemyFindPlayer::loadParams_);

} // namespace uking::ai
