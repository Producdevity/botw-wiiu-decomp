// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredNeckSpin.h"

namespace uking::action {

void TimeredNeckSpin::loadParams_() {
    botw::abi::call<void>(0x02309b98u, this); // uking::action::NeckSpin::loadParams_
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSpinSpeedRatio_s, "SpinSpeedRatio");
    getStaticParam(&mInitSpinSpeed_s, "InitSpinSpeed");
}

BOTW_EXPORT(0x0242afa4, &TimeredNeckSpin::loadParams_);

} // namespace uking::action
