// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoveToTargetCollisionFeedback : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCooldownFramesTargetAdjust_s{};
    gptr<const be<f32>> mFramesUntilRetryOriginalPos_s{};
    gptr<const be<f32>> mIdealDepthMin_s{};
    gptr<const be<f32>> mIdealDepthMax_s{};
    gptr<const be<f32>> mIgnoreYComponentThreshold_s{};
    gptr<const be<bool>> mUseMoveAwayFromPos_s{};
    gptr<const be<bool>> mRetryOriginalPos_s{};
    gptr<const be<bool>> mIsAdjustDepthOnCollision_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveAwayFromPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mCooldownFramesTargetAdjust_s, 0x20);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mFramesUntilRetryOriginalPos_s, 0x24);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mIdealDepthMin_s, 0x28);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mIdealDepthMax_s, 0x2c);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mIgnoreYComponentThreshold_s, 0x30);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mUseMoveAwayFromPos_s, 0x34);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mRetryOriginalPos_s, 0x38);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mIsAdjustDepthOnCollision_s, 0x3c);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(MoveToTargetCollisionFeedback, mMoveAwayFromPos_d, 0x44);
    }
};
BOTW_CHECK_SIZE(MoveToTargetCollisionFeedback, 0x48);

} // namespace uking::ai
