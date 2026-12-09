// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackWalkBase.h"

namespace uking::action {

void BackWalkBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCliffCheck_s, "IsCliffCheck");
}

BOTW_EXPORT(0x02100304, &BackWalkBase::loadParams_);

} // namespace uking::action
