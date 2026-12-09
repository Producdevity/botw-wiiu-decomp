// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandTeleportConsiderCameraDir.h"

namespace uking::action {

void LandTeleportConsiderCameraDir::loadParams_() {
    botw::abi::call<void>(0x022cc3e4u, this); // uking::action::LandTeleport::loadParams_
    getStaticParam(&mCameraDirCoeff_s, "CameraDirCoeff");
}

BOTW_EXPORT(0x0208241c, &LandTeleportConsiderCameraDir::loadParams_);

} // namespace uking::action
