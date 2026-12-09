// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BalloonBase : public ksys::act::ai::Action {
  public:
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
    }
};
BOTW_CHECK_SIZE(BalloonBase, 0x54);

} // namespace uking::action
