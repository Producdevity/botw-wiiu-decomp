// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShelterFromRain.h"

namespace uking::action {

void ShelterFromRain::loadParams_() {
    getMapUnitParam(&mShelterFromRainTagType_m, "ShelterFromRainTagType");
}

BOTW_EXPORT(0x023ac800, &ShelterFromRain::loadParams_);

} // namespace uking::action
