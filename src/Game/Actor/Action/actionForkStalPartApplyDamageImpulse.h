// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStalPartApplyDamageImpulse : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mMaxAddSpeed_s{};
    gptr<const be<f32>> mSwordRate_s{};
    gptr<const be<f32>> mSpearRate_s{};
    gptr<const be<f32>> mLswordRate_s{};
    gptr<const be<f32>> mArrowRate_s{};
    gptr<const be<f32>> mBombRate_s{};
    gptr<const be<f32>> mGustRate_s{};
    gptr<const be<f32>> mLargeAttackAddRate_s{};
    gptr<const be<f32>> mMaxAddSpeedY_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mRotAccRatio_s{};
    gptr<const be<f32>> mRotAccMaxSpeedRatio_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<bool>> mIsViewHitDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mMaxAddSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mSwordRate_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mSpearRate_s, 0x20);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mLswordRate_s, 0x24);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mArrowRate_s, 0x28);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mBombRate_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mGustRate_s, 0x30);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mLargeAttackAddRate_s, 0x34);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mMaxAddSpeedY_s, 0x38);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mRotSpd_s, 0x3c);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mFinRotate_s, 0x40);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mRotAccRatio_s, 0x44);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mRotAccMaxSpeedRatio_s, 0x48);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mBaseRotRatio_s, 0x4c);
        BOTW_CHECK_OFFSET(ForkStalPartApplyDamageImpulse, mIsViewHitDir_s, 0x50);
    }
};
BOTW_CHECK_SIZE(ForkStalPartApplyDamageImpulse, 0x54);

} // namespace uking::action
