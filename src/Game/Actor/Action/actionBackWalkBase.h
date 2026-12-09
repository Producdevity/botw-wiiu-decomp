// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackWalkBase : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mRotAddRatio_s{};
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mDecelRatio_s{};
    gptr<const be<bool>> mIsCliffCheck_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackWalkBase, mSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BackWalkBase, mRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(BackWalkBase, mRotAddRatio_s, 0x18);
        BOTW_CHECK_OFFSET(BackWalkBase, mTime_s, 0x1c);
        BOTW_CHECK_OFFSET(BackWalkBase, mFinishDist_s, 0x20);
        BOTW_CHECK_OFFSET(BackWalkBase, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(BackWalkBase, mDecelRatio_s, 0x28);
        BOTW_CHECK_OFFSET(BackWalkBase, mIsCliffCheck_s, 0x2c);
        BOTW_CHECK_OFFSET(BackWalkBase, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(BackWalkBase, 0x34);

} // namespace uking::action
