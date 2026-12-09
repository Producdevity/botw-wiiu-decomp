// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventWatchCannonHit.h"

namespace uking::action {

void EventWatchCannonHit::loadParams_() {
    getDynamicParam(&mWatchFrame_d, "WatchFrame");
    getDynamicParam(&mXLinkKey_d, "XLinkKey");
}

BOTW_EXPORT(0x021c9da4, &EventWatchCannonHit::loadParams_);

} // namespace uking::action
