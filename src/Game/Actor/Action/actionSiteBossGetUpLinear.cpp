// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossGetUpLinear.h"

namespace uking::action {

void SiteBossGetUpLinear::loadParams_() {
    botw::abi::call<void>(0x022566f0u, this); // base::loadParams_
    getStaticParam(&mIsRestoreRigidBody_s, "IsRestoreRigidBody");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
}

BOTW_EXPORT(0x023c4074, &SiteBossGetUpLinear::loadParams_);

} // namespace uking::action
