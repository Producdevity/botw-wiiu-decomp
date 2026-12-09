// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoBeastGanonGrudgeDrop.h"

namespace uking::action {

void DemoBeastGanonGrudgeDrop::loadParams_() {
    getStaticParam(&mGrudeRainObject_s, "GrudeRainObject");
    getDynamicParam(&mTimer_d, "Timer");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mFallPoint1_d, "FallPoint1");
}

BOTW_EXPORT(0x02154204, &DemoBeastGanonGrudgeDrop::loadParams_);

} // namespace uking::action
