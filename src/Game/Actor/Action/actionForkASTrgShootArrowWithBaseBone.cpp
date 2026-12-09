// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgShootArrowWithBaseBone.h"

namespace uking::action {

void ForkASTrgShootArrowWithBaseBone::loadParams_() {
    botw::abi::call<void>(0x021f1258u, this); // uking::action::ForkASTrgShootArrow::loadParams_
    getStaticParam(&mFrontDirAngle_s, "FrontDirAngle");
    getStaticParam(&mIsAddTargetActorAimPosHeight_s, "IsAddTargetActorAimPosHeight");
    getStaticParam(&mBaseBoneName_s, "BaseBoneName");
    getStaticParam(&mFrontDirOfBaseBone_s, "FrontDirOfBaseBone");
}

BOTW_EXPORT(0x021f1c4c, &ForkASTrgShootArrowWithBaseBone::loadParams_);

} // namespace uking::action
