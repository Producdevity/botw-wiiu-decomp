// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordApproachRoot.h"

namespace uking::ai {

void SiteBossSwordApproachRoot::loadParams_() {
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveWidth_s, "MoveWidth");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mPredictMoveFrame_s, "PredictMoveFrame");
    getStaticParam(&mIsCloseMove_s, "IsCloseMove");
    getStaticParam(&mIsPlayRunStartAS_s, "IsPlayRunStartAS");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mOldTargetPos_d, "OldTargetPos");
}

BOTW_EXPORT(0x028dacac, &SiteBossSwordApproachRoot::loadParams_);

} // namespace uking::ai
