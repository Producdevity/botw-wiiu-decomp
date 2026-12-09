// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLAndResetGimmick.h"

namespace uking::action {

void WarpPLAndResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mStartPosName_d, "StartPosName");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

BOTW_EXPORT(0x0244d554, &WarpPLAndResetGimmick::loadParams_);

} // namespace uking::action
