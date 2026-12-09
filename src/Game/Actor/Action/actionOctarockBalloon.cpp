// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockBalloon.h"

namespace uking::action {

void OctarockBalloon::loadParams_() {
    botw::abi::call<void>(0x02103f64u, this); // uking::action::BalloonRopeBase::loadParams_
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mStartSignTimer_s, "StartSignTimer");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mSignASName_s, "SignASName");
}

BOTW_EXPORT(0x0233f30c, &OctarockBalloon::loadParams_);

} // namespace uking::action
