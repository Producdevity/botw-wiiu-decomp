// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFrontRoll.h"

namespace uking::action {

void PlayerFrontRoll::loadParams_() {
    getStaticParam(&mEnergyDec_s, "EnergyDec");
    getStaticParam(&mSpeedDecByAngle_s, "SpeedDecByAngle");
}

BOTW_EXPORT(0x02c8f920, &PlayerFrontRoll::loadParams_);

} // namespace uking::action
