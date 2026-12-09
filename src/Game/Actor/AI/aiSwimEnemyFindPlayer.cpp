// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwimEnemyFindPlayer.h"

namespace uking::ai {

void SwimEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02594ef8u, this); // uking::ai::EnemyBaseFindPlayer::loadParams_
    getStaticParam(&mIsAbleToLand_s, "IsAbleToLand");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

BOTW_EXPORT(0x0290fa5c, &SwimEnemyFindPlayer::loadParams_);

} // namespace uking::ai
