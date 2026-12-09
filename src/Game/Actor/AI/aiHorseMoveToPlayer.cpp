// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseMoveToPlayer.h"

namespace uking::ai {

void HorseMoveToPlayer::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mDistanceSuccessEndIfInterrupted_s, "DistanceSuccessEndIfInterrupted");
    getStaticParam(&mDistanceResetGearInput_s, "DistanceResetGearInput");
}

BOTW_EXPORT(0x026b72f0, &HorseMoveToPlayer::loadParams_);

} // namespace uking::ai
