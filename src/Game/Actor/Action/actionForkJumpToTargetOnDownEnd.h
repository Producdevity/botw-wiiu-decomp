// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkJumpToTargetOnDownEnd : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    sead::Vector3f mJumpDir{};
    be<f32> mJumpSpeed{};
    be<f32> mInitJumpSpeed{};
    BOTW_PAD(0x48, 0x04);
    u8 mFlag4c{};
    u8 mFlag4d{};
    BOTW_PAD(0x4e, 0x02);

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
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mJumpDir, 0x34);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mJumpSpeed, 0x40);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mInitJumpSpeed, 0x44);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(ForkJumpToTargetOnDownEnd, mFlag4d, 0x4d);
    }
};
BOTW_CHECK_SIZE(ForkJumpToTargetOnDownEnd, 0x50);

} // namespace uking::action
