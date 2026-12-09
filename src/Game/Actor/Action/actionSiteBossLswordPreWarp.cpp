// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordPreWarp.h"

namespace uking::action {

void SiteBossLswordPreWarp::loadParams_() {
    botw::abi::call<void>(0x022da958u, this); // uking::action::LastBossPreNormalWarp::loadParams_
    getStaticParam(&mSleepPartsName_s, "SleepPartsName");
}

BOTW_EXPORT(0x023ca9ac, &SiteBossLswordPreWarp::loadParams_);

} // namespace uking::action
