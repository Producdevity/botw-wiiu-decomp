// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartDecrease.h"

namespace uking::action {

void IchigekiHeartDecrease::loadParams_() {
    getDynamicParam(&mUseFrame_d, "UseFrame");
    getDynamicParam(&mIsUseConstSpeed_d, "IsUseConstSpeed");
}

BOTW_EXPORT(0x0207f2f0, &IchigekiHeartDecrease::loadParams_);

} // namespace uking::action
