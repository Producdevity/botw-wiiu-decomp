// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportForceApperPosition.h"

namespace uking::action {

void TeleportForceApperPosition::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this); // uking::action::TeleportBase::loadParams_
    getStaticParam(&mArriveAtTargetTimeOut_s, "ArriveAtTargetTimeOut");
    getStaticParam(&mArriveAtTargetRange_s, "ArriveAtTargetRange");
    getStaticParam(&mIsArriveAtTarget_s, "IsArriveAtTarget");
    getStaticParam(&mHideEffectName_s, "HideEffectName");
    getDynamicParam(&mAppearPosition_d, "AppearPosition");
}

BOTW_EXPORT(0x02422818, &TeleportForceApperPosition::loadParams_);

} // namespace uking::action
