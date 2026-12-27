// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackSwim : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mRotAddRatio_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<const be<f32>> mDecelRatio_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsCheckCliff_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackSwim, mTime_s, 0x34);
        BOTW_CHECK_OFFSET(BackSwim, mWeaponIdx_s, 0x38);
        BOTW_CHECK_OFFSET(BackSwim, mSpeed_s, 0x3c);
        BOTW_CHECK_OFFSET(BackSwim, mRotSpd_s, 0x40);
        BOTW_CHECK_OFFSET(BackSwim, mRotAddRatio_s, 0x44);
        BOTW_CHECK_OFFSET(BackSwim, mFinishDist_s, 0x48);
        BOTW_CHECK_OFFSET(BackSwim, mDecelRatio_s, 0x4c);
        BOTW_CHECK_OFFSET(BackSwim, mTargetPos_d, 0x50);
        BOTW_CHECK_OFFSET(BackSwim, mIsCheckCliff_s, 0x54);
    }
};
BOTW_CHECK_SIZE(BackSwim, 0x58);

} // namespace uking::action
