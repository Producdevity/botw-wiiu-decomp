// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCurveMoveToTargetBase.h"

namespace uking::action {

void CurveMoveToTargetBase::loadParams_() {
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mTimeScale_s, "TimeScale");
    getStaticParam(&mIsDebugDrawTargetPos_s, "IsDebugDrawTargetPos");
}

BOTW_EXPORT(0x0214e984, &CurveMoveToTargetBase::loadParams_);

} // namespace uking::action
