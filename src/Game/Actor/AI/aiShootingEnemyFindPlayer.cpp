// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiShootingEnemyFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool ShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028a68a4u, this, heap);
}

void ShootingEnemyFindPlayer::leave_() { botw::abi::call<void>(0x028a68b0u, this); }

BOTW_EXPORT(0x0289f760, &ShootingEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x0289e7a8, &ShootingEnemyFindPlayer::init_);
BOTW_EXPORT(0x0289f75c, &ShootingEnemyFindPlayer::leave_);
BOTW_EXPORT(0x0289ffa0, &aiHandlePendingChildChange);

} // namespace uking::ai
