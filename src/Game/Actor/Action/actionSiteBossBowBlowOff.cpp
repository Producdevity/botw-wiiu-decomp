// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowBlowOff.h"

namespace uking::action {

void SiteBossBowBlowOff::loadParams_() {
    botw::abi::call<void>(0x022ce468u, this); // base::loadParams_
    getStaticParam(&mAddForceRecoverTime_s, "AddForceRecoverTime");
    getStaticParam(&mIsRemoveCharacterController_s, "IsRemoveCharacterController");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
}

BOTW_EXPORT(0x023bdcf8, &SiteBossBowBlowOff::loadParams_);

} // namespace uking::action
