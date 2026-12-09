// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkJumpToTargetOnDownEnd : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAngleDir_s{};
    gptr<const be<f32>> mJumpDist_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mLimitSpeed_s{};
    gptr<const be<f32>> mEndGrSpeed_s{};
    gptr<const be<f32>> mJumpMinDist_s{};
    gptr<const be<bool>> mIsBasisByTarget_s{};
    gptr<const be<bool>> mOnGround_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mAngleDir_s, 0x10);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mJumpDist_s, 0x14);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mLimitSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mEndGrSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mJumpMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mIsBasisByTarget_s, 0x28);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mOnGround_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkJumpToTargetOnDownEnd, 0x34);

} // namespace uking::action
