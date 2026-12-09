// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetFogDirect.h"

namespace uking::action {

void EventSetFogDirect::loadParams_() {
    getDynamicParam(&mFogRatio_d, "FogRatio");
    getDynamicParam(&mNear_d, "Near");
    getDynamicParam(&mFar_d, "Far");
    getDynamicParam(&mNearUse_d, "NearUse");
    getDynamicParam(&mInstantSW_d, "InstantSW");
    getDynamicParam(&mFarUse_d, "FarUse");
}

BOTW_EXPORT(0x021bed24, &EventSetFogDirect::loadParams_);

} // namespace uking::action
