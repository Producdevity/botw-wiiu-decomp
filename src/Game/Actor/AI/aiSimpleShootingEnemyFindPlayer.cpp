// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleShootingEnemyFindPlayer.h"

namespace uking::ai {

void SimpleShootingEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02594ef8u, this); // uking::ai::EnemyBaseFindPlayer::loadParams_
    getStaticParam(&mShootBaseDist_s, "ShootBaseDist");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
}

BOTW_EXPORT(0x028a68b4, &SimpleShootingEnemyFindPlayer::loadParams_);

} // namespace uking::ai
