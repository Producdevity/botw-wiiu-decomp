// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearCheckPointNum.h"

namespace uking::action {

void EventAppearCheckPointNum::loadParams_() {
    getDynamicParam(&mIconType_d, "IconType");
    getDynamicParam(&mGameDataIntTargetCounter_d, "GameDataIntTargetCounter");
}

BOTW_EXPORT(0x02197cb0, &EventAppearCheckPointNum::loadParams_);

} // namespace uking::action
