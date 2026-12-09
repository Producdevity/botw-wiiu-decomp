// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiViewWaitRiskAvoid.h"

namespace uking::ai {

void ViewWaitRiskAvoid::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getStaticParam(&mAvoidFrame_s, "AvoidFrame");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mSpaceAngle_s, "SpaceAngle");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
}

BOTW_EXPORT(0x0296108c, &ViewWaitRiskAvoid::loadParams_);

} // namespace uking::ai
