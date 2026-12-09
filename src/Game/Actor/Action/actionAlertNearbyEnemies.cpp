// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAlertNearbyEnemies.h"

namespace uking::action {

void AlertNearbyEnemies::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAlertRange_s, "AlertRange");
    getStaticParam(&mAlertTime_s, "AlertTime");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mUseNoise_s, "UseNoise");
}

BOTW_EXPORT(0x020bf33c, &AlertNearbyEnemies::loadParams_);

} // namespace uking::action
