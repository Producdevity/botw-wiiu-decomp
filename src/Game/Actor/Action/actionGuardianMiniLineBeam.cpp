// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniLineBeam.h"

namespace uking::action {

void GuardianMiniLineBeam::loadParams_() {
    botw::abi::call<void>(0x023ba6f0u, this); // uking::action::SimpleLineBeam::loadParams_
    getStaticParam(&mIceBlockBreakTime_s, "IceBlockBreakTime");
}

BOTW_EXPORT(0x022732a8, &GuardianMiniLineBeam::loadParams_);

} // namespace uking::action
