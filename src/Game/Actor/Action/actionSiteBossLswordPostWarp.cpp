// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordPostWarp.h"

namespace uking::action {

void SiteBossLswordPostWarp::loadParams_() {
    botw::abi::call<void>(0x022d931cu, this); // uking::action::LastBossPostNormalWarp::loadParams_
    getStaticParam(&mCancelSleepPartsName_s, "CancelSleepPartsName");
}

BOTW_EXPORT(0x023ca2d4, &SiteBossLswordPostWarp::loadParams_);

} // namespace uking::action
