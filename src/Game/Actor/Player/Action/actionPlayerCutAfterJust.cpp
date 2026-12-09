// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutAfterJust.h"

namespace uking::action {

void PlayerCutAfterJust::loadParams_() {
    getStaticParam(&mSlowContTime_s, "SlowContTime");
    getStaticParam(&mLastCutAcceptTime_s, "LastCutAcceptTime");
    getStaticParam(&mLastCutAcceptTimeLSword_s, "LastCutAcceptTimeLSword");
    getStaticParam(&mLastCutAcceptTimeSpear_s, "LastCutAcceptTimeSpear");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
}

BOTW_EXPORT(0x02c6c3e4, &PlayerCutAfterJust::loadParams_);

} // namespace uking::action
