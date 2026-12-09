// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowSkyShootMove.h"

namespace uking::action {

void ArrowSkyShootMove::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mSkyShootDist_s, "SkyShootDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mPosOffset_d, "PosOffset");
}

BOTW_EXPORT(0x020e932c, &ArrowSkyShootMove::loadParams_);

} // namespace uking::action
