// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAddGameDataToRupeeAction.h"

namespace uking::action {

void EventAddGameDataToRupeeAction::loadParams_() {
    getDynamicParam(&mIsSignInversion_d, "IsSignInversion");
    getDynamicParam(&mGameDataIntAddValueName_d, "GameDataIntAddValueName");
}

BOTW_EXPORT(0x02197414, &EventAddGameDataToRupeeAction::loadParams_);

} // namespace uking::action
