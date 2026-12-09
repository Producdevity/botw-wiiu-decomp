// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKakarikoKokkoTimeline.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void KakarikoKokkoTimeline::loadParams_() {
    botw::abi::call<void>(0x024deb20u, this); // base::loadParams_
    getStaticParam(&mForceChangeChildKeyName_s, "ForceChangeChildKeyName");
    getStaticParam(&mStartForceChangeFlagName_s, "StartForceChangeFlagName");
    getStaticParam(&mEndForceChangeFlagName_s, "EndForceChangeFlagName");
    getMapUnitParam(&mCheckGatheredFlagName_m, "CheckGatheredFlagName");
}

void KakarikoKokkoTimeline::leave_() { botw::abi::call<void>(0x024deb1cu, this); }

BOTW_EXPORT(0x026ddf84, &KakarikoKokkoTimeline::loadParams_);

BOTW_EXPORT(0x026ddc88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024de950u>);
BOTW_EXPORT(0x026ddf80, &KakarikoKokkoTimeline::leave_);
BOTW_EXPORT(0x026de0d4, &aiHandlePendingChildChange);

} // namespace uking::ai
