// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallAvoidCenterDist.h"

namespace uking::action {

void WillBallAvoidCenterDist::loadParams_() {
    botw::abi::call<void>(0x02466d68u, this); // uking::action::WillBallBase::loadParams_
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mMiddleDist_s, "MiddleDist");
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

BOTW_EXPORT(0x024659cc, &WillBallAvoidCenterDist::loadParams_);

} // namespace uking::action
