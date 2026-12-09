// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetPaletteType.h"

namespace uking::action {

void EventSetPaletteType::loadParams_() {
    getDynamicParam(&mPaletteType_d, "PaletteType");
    getDynamicParam(&mChangeFrame_d, "ChangeFrame");
    getDynamicParam(&mEndFrame_d, "EndFrame");
    getDynamicParam(&mSpeed_d, "Speed");
}

BOTW_EXPORT(0x021c15e8, &EventSetPaletteType::loadParams_);

} // namespace uking::action
