// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFollowGround.h"

namespace uking::action {

void ForkFollowGround::loadParams_() {
    getStaticParam(&mUpdateFrameCountAfterNoMove_s, "UpdateFrameCountAfterNoMove");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mUpdateTargetUpDirMinAngle_s, "UpdateTargetUpDirMinAngle");
    getStaticParam(&mUpdateTargetUpDirRatio_s, "UpdateTargetUpDirRatio");
}

BOTW_EXPORT(0x022055c8, &ForkFollowGround::loadParams_);

} // namespace uking::action
