// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchElectricOff.h"

namespace uking::action {

void SwitchElectricOff::loadParams_() {
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

BOTW_EXPORT(0x02414bb0, &SwitchElectricOff::loadParams_);

} // namespace uking::action
