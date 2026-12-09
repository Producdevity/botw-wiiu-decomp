// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmBlownOff.h"

namespace uking::action {

void AnmBlownOff::loadParams_() {
    getStaticParam(&mOnGroundTime_s, "OnGroundTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mBlownHeight_s, "BlownHeight");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mIsFinishByAnm_s, "IsFinishByAnm");
    getStaticParam(&mIsWaitForAnmEnd_s, "IsWaitForAnmEnd");
    getStaticParam(&mIsItemDrop_s, "IsItemDrop");
    getStaticParam(&mIsFinishByWater_s, "IsFinishByWater");
    getStaticParam(&mUseKnockbackDir_s, "UseKnockbackDir");
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x020cdb04, &AnmBlownOff::loadParams_);

} // namespace uking::action
