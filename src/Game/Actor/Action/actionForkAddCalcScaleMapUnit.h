// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAddCalcScaleMapUnit : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mStartRate_s{};
    gptr<const be<f32>> mAddRate_s{};
    gptr<const be<f32>> mMinAddScaleRate_s{};
    gptr<const be<f32>> mScaleTime_m{};
    be<f32> mMinScale{0.0f};
    be<f32> mScaleSpeed{1.0f};
    be<f32> mBaseScale{1.0f};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mStartRate_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mAddRate_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mMinAddScaleRate_s, 0x20);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mScaleTime_m, 0x24);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mMinScale, 0x28);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mScaleSpeed, 0x2c);
        BOTW_CHECK_OFFSET(ForkAddCalcScaleMapUnit, mBaseScale, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkAddCalcScaleMapUnit, 0x34);

} // namespace uking::action
