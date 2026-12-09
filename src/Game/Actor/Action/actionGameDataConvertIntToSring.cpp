// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataConvertIntToSring.h"

namespace uking::action {

void GameDataConvertIntToSring::loadParams_() {
    getDynamicParam(&mGameDataIntInput_d, "GameDataIntInput");
    getDynamicParam(&mGameDataStringOutput_d, "GameDataStringOutput");
}

BOTW_EXPORT(0x02235a3c, &GameDataConvertIntToSring::loadParams_);

} // namespace uking::action
