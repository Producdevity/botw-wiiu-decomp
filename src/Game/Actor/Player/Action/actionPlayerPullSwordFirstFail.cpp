// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSwordFirstFail.h"

namespace uking::action {

void PlayerPullSwordFirstFail::loadParams_() {
    getStaticParam(&mFirstFailureWait_s, "FirstFailureWait");
}

BOTW_EXPORT(0x02cc0108, &PlayerPullSwordFirstFail::loadParams_);

} // namespace uking::action
