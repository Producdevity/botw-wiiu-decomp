// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloon.h"

namespace uking::action {

void Balloon::loadParams_() {
    botw::abi::call<void>(0x02102ec4u, this); // uking::action::BalloonBase::loadParams_
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mRopeActorName_s, "RopeActorName");
    getMapUnitParam(&mRopeHungActOffset_m, "RopeHungActOffset");
}

BOTW_EXPORT(0x02101404, &Balloon::loadParams_);

} // namespace uking::action
