// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpTackle : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mMinSpeed_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpHeightMaxOffset_s{};
    gptr<const be<bool>> mIsFinishedAtPreLandFrame_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpTackle, mMaxSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(JumpTackle, mMinSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(JumpTackle, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(JumpTackle, mJumpHeightMaxOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(JumpTackle, mIsFinishedAtPreLandFrame_s, 0x20);
        BOTW_CHECK_OFFSET(JumpTackle, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(JumpTackle, 0x28);

} // namespace uking::action
