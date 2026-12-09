// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateDragonChallengeXLink.h"

namespace uking::action {

void CreateDragonChallengeXLink::loadParams_() {
    getDynamicParam(&mXLinkHandleIndex_d, "XLinkHandleIndex");
}

BOTW_EXPORT(0x02070f64, &CreateDragonChallengeXLink::loadParams_);

} // namespace uking::action
