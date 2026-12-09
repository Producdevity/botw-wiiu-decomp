// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHoldUpDRC.h"

namespace uking::action {

void PlayerHoldUpDRC::loadParams_() {
    getDynamicParam(&mIsContinued_d, "IsContinued");
    getDynamicParam(&mASName_d, "ASName");
}

BOTW_EXPORT(0x02c9a898, &PlayerHoldUpDRC::loadParams_);

} // namespace uking::action
