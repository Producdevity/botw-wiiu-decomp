// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelChaseBattleMove.h"

namespace uking::ai {

void LynelChaseBattleMove::loadParams_() {
    getStaticParam(&mSlowDownDist_s, "SlowDownDist");
    getStaticParam(&mSpeedUpDist_s, "SpeedUpDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
}

BOTW_EXPORT(0x0273fe98, &LynelChaseBattleMove::loadParams_);

} // namespace uking::ai
