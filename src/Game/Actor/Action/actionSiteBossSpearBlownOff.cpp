// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearBlownOff.h"

namespace uking::action {

void SiteBossSpearBlownOff::loadParams_() {
    botw::abi::call<void>(0x023bdcf8u, this); // uking::action::SiteBossBowBlowOff::loadParams_
    getStaticParam(&mDownTimeAtLater_s, "DownTimeAtLater");
}

BOTW_EXPORT(0x023d8c6c, &SiteBossSpearBlownOff::loadParams_);

} // namespace uking::action
