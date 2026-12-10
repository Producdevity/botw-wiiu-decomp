// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WillBallBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mReachRange_s{};
    gptr<const be<f32>> mTiredAngle_s{};
    gptr<const be<f32>> mRotBaseRatio_s{};
    gptr<const be<f32>> mAccel_s{};
    gptr<const be<bool>> mIsIgnoreLastSpRot_s{};
    gptr<const be<bool>> mIsAddAABBHeight_s{};
    gptr<const be<bool>> mIsGround_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallBase, mMaxSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(WillBallBase, mRotSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(WillBallBase, mReachRange_s, 0x18);
        BOTW_CHECK_OFFSET(WillBallBase, mTiredAngle_s, 0x1c);
        BOTW_CHECK_OFFSET(WillBallBase, mRotBaseRatio_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallBase, mAccel_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallBase, mIsIgnoreLastSpRot_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallBase, mIsAddAABBHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(WillBallBase, mIsGround_s, 0x30);
        BOTW_CHECK_OFFSET(WillBallBase, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(WillBallBase, 0x38);

} // namespace uking::action
