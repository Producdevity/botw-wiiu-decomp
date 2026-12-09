// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTowingPlayer.h"

namespace uking::ai {

void TowingPlayer::loadParams_() {
    botw::abi::call<void>(0x0293a11cu, this); // uking::ai::Towing::loadParams_
    getStaticParam(&mInterruptDef_s, "InterruptDef");
    getStaticParam(&mCheckPlayerStateDef_s, "CheckPlayerStateDef");
}

BOTW_EXPORT(0x0293b8a0, &TowingPlayer::loadParams_);

} // namespace uking::ai
