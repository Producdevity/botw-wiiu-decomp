// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKakarikoKokkoTimeline.h"

namespace uking::ai {

void KakarikoKokkoTimeline::loadParams_() {
    botw::abi::call<void>(0x024deb20u, this); // base::loadParams_
    getStaticParam(&mForceChangeChildKeyName_s, "ForceChangeChildKeyName");
    getStaticParam(&mStartForceChangeFlagName_s, "StartForceChangeFlagName");
    getStaticParam(&mEndForceChangeFlagName_s, "EndForceChangeFlagName");
    getMapUnitParam(&mCheckGatheredFlagName_m, "CheckGatheredFlagName");
}

BOTW_EXPORT(0x026ddf84, &KakarikoKokkoTimeline::loadParams_);

} // namespace uking::ai
