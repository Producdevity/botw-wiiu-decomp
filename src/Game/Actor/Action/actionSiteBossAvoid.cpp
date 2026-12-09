// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossAvoid.h"

namespace uking::action {

void SiteBossAvoid::loadParams_() {
    getStaticParam(&mAvoidEndTime_s, "AvoidEndTime");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getDynamicParam(&mAvoidDist_d, "AvoidDist");
    getDynamicParam(&mIsAvoidHorizon_d, "IsAvoidHorizon");
    getDynamicParam(&mIsSlerp_d, "IsSlerp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAvoidVec_d, "AvoidVec");
    getDynamicParam(&mPlayerPos_d, "PlayerPos");
}

BOTW_EXPORT(0x023bcb24, &SiteBossAvoid::loadParams_);

} // namespace uking::action
