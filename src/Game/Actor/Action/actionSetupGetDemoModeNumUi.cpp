// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetupGetDemoModeNumUi.h"

namespace uking::action {

void SetupGetDemoModeNumUi::loadParams_() {
    getDynamicParam(&mNumUiType_d, "NumUiType");
    getDynamicParam(&mAddNum_d, "AddNum");
}

BOTW_EXPORT(0x023ab3e8, &SetupGetDemoModeNumUi::loadParams_);

} // namespace uking::action
