// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNeckSpin.h"

namespace uking::action {

void NeckSpin::loadParams_() {
    botw::abi::call<void>(0x023fe630u, this); // base::loadParams_
    getStaticParam(&mSpinSpeed_s, "SpinSpeed");
    getStaticParam(&mNeckUDAngle_s, "NeckUDAngle");
}

BOTW_EXPORT(0x02309b98, &NeckSpin::loadParams_);

} // namespace uking::action
