// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloonRopeBase.h"

namespace uking::action {

void BalloonRopeBase::loadParams_() {
    botw::abi::call<void>(0x02102ec4u, this); // uking::action::BalloonBase::loadParams_
    getStaticParam(&mConnectReleaseTimer_s, "ConnectReleaseTimer");
    getStaticParam(&mClampWindForceScale_s, "ClampWindForceScale");
    getStaticParam(&mReduceVel_s, "ReduceVel");
    getDynamicParam(&mConnectRigidName_d, "ConnectRigidName");
    getDynamicParam(&mConnectRigidOffset_d, "ConnectRigidOffset");
    getDynamicParam(&mRopeActorHandle_d, "RopeActorHandle");
}

BOTW_EXPORT(0x02103f64, &BalloonRopeBase::loadParams_);

} // namespace uking::action
