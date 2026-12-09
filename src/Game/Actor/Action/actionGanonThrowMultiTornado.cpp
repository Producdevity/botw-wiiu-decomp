// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowMultiTornado.h"

namespace uking::action {

void GanonThrowMultiTornado::loadParams_() {
    botw::abi::call<void>(0x0224aa50u, this); // uking::action::GanonThrowTornado::loadParams_
    getStaticParam(&mAppearOffset1_s, "AppearOffset1");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
}

BOTW_EXPORT(0x0224998c, &GanonThrowMultiTornado::loadParams_);

} // namespace uking::action
