// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossRandomHighWarp.h"

namespace uking::action {

void LastBossRandomHighWarp::loadParams_() {
    botw::abi::call<void>(0x022d78fcu, this); // uking::action::LastBossNormalWarp::loadParams_
    getStaticParam(&mHighPosWarpRate_s, "HighPosWarpRate");
    getStaticParam(&mRandomRate_s, "RandomRate");
    getStaticParam(&mHighOffsetY_s, "HighOffsetY");
    getStaticParam(&mLifeCondition_s, "LifeCondition");
}

BOTW_EXPORT(0x022ddb28, &LastBossRandomHighWarp::loadParams_);

} // namespace uking::action
