// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiShootingEnemyFindPlayer.h"

namespace uking::ai {

void ShootingEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x028a68b4u,
                          this); // uking::ai::SimpleShootingEnemyFindPlayer::loadParams_
    getStaticParam(&mReHideTime_s, "ReHideTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mHideStartDistMin_s, "HideStartDistMin");
    getStaticParam(&mHideStartDistMax_s, "HideStartDistMax");
}

BOTW_EXPORT(0x0289f760, &ShootingEnemyFindPlayer::loadParams_);

} // namespace uking::ai
