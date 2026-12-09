// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmBlownOff : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mOnGroundTime_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mBlownHeight_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<f32>> mWeaponDropSpeedXZ_s{};
    gptr<const be<f32>> mWeaponDropSpeedY_s{};
    gptr<const be<bool>> mIsFinishByAnm_s{};
    gptr<const be<bool>> mIsWaitForAnmEnd_s{};
    gptr<const be<bool>> mIsItemDrop_s{};
    gptr<const be<bool>> mIsFinishByWater_s{};
    gptr<const be<bool>> mUseKnockbackDir_s{};
    sead::SafeString mAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmBlownOff, mOnGroundTime_s, 0x10);
        BOTW_CHECK_OFFSET(AnmBlownOff, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(AnmBlownOff, mBlownHeight_s, 0x18);
        BOTW_CHECK_OFFSET(AnmBlownOff, mPosReduceRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmBlownOff, mRotReduceRatio_s, 0x20);
        BOTW_CHECK_OFFSET(AnmBlownOff, mWeaponDropSpeedXZ_s, 0x24);
        BOTW_CHECK_OFFSET(AnmBlownOff, mWeaponDropSpeedY_s, 0x28);
        BOTW_CHECK_OFFSET(AnmBlownOff, mIsFinishByAnm_s, 0x2c);
        BOTW_CHECK_OFFSET(AnmBlownOff, mIsWaitForAnmEnd_s, 0x30);
        BOTW_CHECK_OFFSET(AnmBlownOff, mIsItemDrop_s, 0x34);
        BOTW_CHECK_OFFSET(AnmBlownOff, mIsFinishByWater_s, 0x38);
        BOTW_CHECK_OFFSET(AnmBlownOff, mUseKnockbackDir_s, 0x3c);
        BOTW_CHECK_OFFSET(AnmBlownOff, mAS_s, 0x40);
    }
};
BOTW_CHECK_SIZE(AnmBlownOff, 0x48);

} // namespace uking::action
