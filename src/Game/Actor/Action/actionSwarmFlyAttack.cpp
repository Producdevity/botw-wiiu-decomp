// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyAttack.h"

namespace uking::action {

void SwarmFlyAttack::loadParams_() {
    botw::abi::call<void>(0x0240a110u, this); // base::loadParams_
    getStaticParam(&mFailTimeInClosePos_s, "FailTimeInClosePos");
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
}

BOTW_EXPORT(0x0240936c, &SwarmFlyAttack::loadParams_);

} // namespace uking::action
