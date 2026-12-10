// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchStepSliderConstraint : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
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

    static void checkOffsets_() {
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
    }
};
BOTW_CHECK_SIZE(SwitchStepSliderConstraint, 0x44);

} // namespace uking::action
