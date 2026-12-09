// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialog.h"

namespace uking::action {

void OpenGetDemoDialog::loadParams_() {
    getDynamicParam(&mIsInvalidOpenPouch_d, "IsInvalidOpenPouch");
    getDynamicParam(&mUseLastTryGetItemName_d, "UseLastTryGetItemName");
    getDynamicParam(&mEnableMultiGet_d, "EnableMultiGet");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

BOTW_EXPORT(0x0234be58, &OpenGetDemoDialog::loadParams_);

} // namespace uking::action
