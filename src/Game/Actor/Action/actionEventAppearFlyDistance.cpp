// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearFlyDistance.h"

namespace uking::action {

void EventAppearFlyDistance::loadParams_() {
    getDynamicParam(&mGameDataFloatDistance_d, "GameDataFloatDistance");
}

BOTW_EXPORT(0x0219874c, &EventAppearFlyDistance::loadParams_);

} // namespace uking::action
