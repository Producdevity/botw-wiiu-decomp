// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoAccelerateHorse.h"

namespace uking::action {

void PlayerDemoAccelerateHorse::loadParams_() {
    getStaticParam(&mInputAccelerateFrame_s, "InputAccelerateFrame");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02c7c9cc, &PlayerDemoAccelerateHorse::loadParams_);

} // namespace uking::action
