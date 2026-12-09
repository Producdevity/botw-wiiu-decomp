// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingActorDamageBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<f32>> mHitImpactForceSmallSwordS_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordL_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordS_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordL_s{};
    gptr<const be<f32>> mHitImpactForceSpearS_s{};
    gptr<const be<f32>> mHitImpactForceSpearL_s{};
    gptr<const be<f32>> mRiseSpeed_s{};
    gptr<const be<f32>> mLastSpeedRatio_s{};
    gptr<const be<f32>> mPosReduceRatioOnGround_s{};
    gptr<const be<f32>> mRotReduceRatioOnGround_s{};
    gptr<const be<bool>> mIsCheckFallASFinished_s{};
    gptr<const be<bool>> mIsIgnoreSameAS4Fall_s{};
    gptr<const be<bool>> mIsIgnoreSameAS4OnGround_s{};
    sead::SafeString mFallAS_s{};
    sead::SafeString mOnGroundAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceSmallSwordS_s, 0x50);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceSmallSwordL_s, 0x54);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceLargeSwordS_s, 0x58);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceLargeSwordL_s, 0x5c);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceSpearS_s, 0x60);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mHitImpactForceSpearL_s, 0x64);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mRiseSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mLastSpeedRatio_s, 0x6c);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mPosReduceRatioOnGround_s, 0x70);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mRotReduceRatioOnGround_s, 0x74);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mIsCheckFallASFinished_s, 0x78);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mIsIgnoreSameAS4Fall_s, 0x7c);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mIsIgnoreSameAS4OnGround_s, 0x80);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mFallAS_s, 0x84);
        BOTW_CHECK_OFFSET(FlyingActorDamageBase, mOnGroundAS_s, 0x8c);
    }
};
BOTW_CHECK_SIZE(FlyingActorDamageBase, 0x94);

} // namespace uking::action
