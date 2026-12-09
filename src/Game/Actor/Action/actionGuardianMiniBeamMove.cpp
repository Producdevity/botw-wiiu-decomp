// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniBeamMove.h"

namespace uking::action {

void GuardianMiniBeamMove::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this); // uking::action::BeamMove::loadParams_
    getStaticParam(&mReboundDeccel_s, "ReboundDeccel");
}

BOTW_EXPORT(0x0226f7e4, &GuardianMiniBeamMove::loadParams_);

} // namespace uking::action
