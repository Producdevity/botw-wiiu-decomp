// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetGimmick.h"

namespace uking::action {

void ResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mIsResetCamera_d, "IsResetCamera");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

BOTW_EXPORT(0x02387340, &ResetGimmick::loadParams_);

} // namespace uking::action
