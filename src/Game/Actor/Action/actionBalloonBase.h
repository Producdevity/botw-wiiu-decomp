// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <math/seadVector.h>

namespace uking::action {

class BalloonBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<f32>> mUpLimitSpeed_s{};
    gptr<const be<f32>> mMaxAccel_s{};
    gptr<const be<f32>> mMassScale_s{};
    gptr<const be<f32>> mHeightLimit_s{};
    gptr<const be<f32>> mBreakTimer_s{};
    gptr<const be<f32>> mWindAccScale_s{};
    gptr<const be<f32>> mWindSpdScale_s{};
    gptr<const be<f32>> mStayAccScale_s{};
    gptr<const be<f32>> mReturnStrengthFactor_s{};
    gptr<const be<f32>> mRemainsHeightLimit_s{};
    gptr<const be<bool>> mIsChaseInitHeight_s{};
    gptr<const be<bool>> mReturnToOriginalPos_s{};
    gptr<be<s32>> mBalloonHungActorBaseProcID_a{};
    gptr<be<bool>> mIsFlyingBalloon_a{};
    be<f32> mMass54{};
    BOTW_PAD(0x58, 0x4);
    be<f32> mUpSpeed5c{};
    be<f32> mScale60{};
    be<f32> mScaleAdj64{};
    be<u8> mPad68{};
    be<u8> mFlag69{};
    BOTW_PAD(0x6a, 0x12);
    be<f32> mBreakTimer7c{};
    be<f32> mBreakTimerInit80{};
    be<f32> mState84{};
    sead::Vector3f mStartPos88{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BalloonBase, mUpLimitSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(BalloonBase, mMaxAccel_s, 0x20);
        BOTW_CHECK_OFFSET(BalloonBase, mMassScale_s, 0x24);
        BOTW_CHECK_OFFSET(BalloonBase, mHeightLimit_s, 0x28);
        BOTW_CHECK_OFFSET(BalloonBase, mBreakTimer_s, 0x2c);
        BOTW_CHECK_OFFSET(BalloonBase, mWindAccScale_s, 0x30);
        BOTW_CHECK_OFFSET(BalloonBase, mWindSpdScale_s, 0x34);
        BOTW_CHECK_OFFSET(BalloonBase, mStayAccScale_s, 0x38);
        BOTW_CHECK_OFFSET(BalloonBase, mReturnStrengthFactor_s, 0x3c);
        BOTW_CHECK_OFFSET(BalloonBase, mRemainsHeightLimit_s, 0x40);
        BOTW_CHECK_OFFSET(BalloonBase, mIsChaseInitHeight_s, 0x44);
        BOTW_CHECK_OFFSET(BalloonBase, mReturnToOriginalPos_s, 0x48);
        BOTW_CHECK_OFFSET(BalloonBase, mBalloonHungActorBaseProcID_a, 0x4c);
        BOTW_CHECK_OFFSET(BalloonBase, mIsFlyingBalloon_a, 0x50);
        BOTW_CHECK_OFFSET(BalloonBase, mMass54, 0x54);
        BOTW_CHECK_OFFSET(BalloonBase, mUpSpeed5c, 0x5c);
        BOTW_CHECK_OFFSET(BalloonBase, mScale60, 0x60);
        BOTW_CHECK_OFFSET(BalloonBase, mScaleAdj64, 0x64);
        BOTW_CHECK_OFFSET(BalloonBase, mFlag69, 0x69);
        BOTW_CHECK_OFFSET(BalloonBase, mBreakTimer7c, 0x7c);
        BOTW_CHECK_OFFSET(BalloonBase, mBreakTimerInit80, 0x80);
        BOTW_CHECK_OFFSET(BalloonBase, mState84, 0x84);
        BOTW_CHECK_OFFSET(BalloonBase, mStartPos88, 0x88);
    }
};
BOTW_CHECK_SIZE(BalloonBase, 0x94);

} // namespace uking::action
