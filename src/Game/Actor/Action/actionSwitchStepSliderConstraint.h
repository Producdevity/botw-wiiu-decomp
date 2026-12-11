// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchStepSliderConstraint : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<void> mConstraint{};
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<f32>> mImpulse_s{};
    gptr<const be<f32>> mMinLimit_s{};
    gptr<const be<f32>> mMaxLimit_s{};
    gptr<const be<f32>> mSwTh_s{};
    gptr<const be<f32>> mFriction_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mOnASName_s{};
    sead::SafeString mOffASName_s{};
    BOTW_PAD(0x44, 0x0c);
    sead::Vector3f mVec50{};
    be<f32> mLimitSpan{};
    BOTW_PAD(0x60, 0x04);
    sead::Vector3f mVec64{};
    BOTW_PAD(0x70, 0x08);
    be<f32> mDist78{};
    gptr<void> mActorSub3b8{};
    be<u8> mFlag80{};
    BOTW_PAD(0x81, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mConstraint, 0x10);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mTargetIdx_s, 0x14);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mSeqBankIdx_s, 0x18);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mImpulse_s, 0x1c);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mMinLimit_s, 0x20);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mMaxLimit_s, 0x24);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mSwTh_s, 0x28);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mFriction_s, 0x2c);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mIsIgnoreSame_s, 0x30);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mOnASName_s, 0x34);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mOffASName_s, 0x3c);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mVec50, 0x50);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mLimitSpan, 0x5c);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mVec64, 0x64);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mDist78, 0x78);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mActorSub3b8, 0x7c);
        BOTW_CHECK_OFFSET(SwitchStepSliderConstraint, mFlag80, 0x80);
    }
};
BOTW_CHECK_SIZE(SwitchStepSliderConstraint, 0x84);

} // namespace uking::action
