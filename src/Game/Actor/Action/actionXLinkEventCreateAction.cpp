// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionXLinkEventCreateAction.h"

namespace uking::action {

void XLinkEventCreateAction::loadParams_() {
    getDynamicParam(&mIsTargetDemoSLinkUser_d, "IsTargetDemoSLinkUser");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

BOTW_EXPORT(0x0311b5ac, &XLinkEventCreateAction::loadParams_);

} // namespace uking::action
