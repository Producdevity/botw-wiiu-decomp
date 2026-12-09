// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoTriggerToggleVisible.h"

namespace uking::action {

void DemoTriggerToggleVisible::loadParams_() {
    getDynamicParam(&mIsVisible_d, "IsVisible");
    getDynamicParam(&mIsXLinkHandling_d, "IsXLinkHandling");
    getDynamicParam(&mIsClothHandling_d, "IsClothHandling");
}

BOTW_EXPORT(0x02073aac, &DemoTriggerToggleVisible::loadParams_);

} // namespace uking::action
