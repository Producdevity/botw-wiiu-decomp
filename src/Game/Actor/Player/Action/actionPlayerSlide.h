// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerSlide : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mUpKeyInvalidTime_s{};
    gptr<const be<f32>> mFrontSlideMaxSpeedF_s{};
    gptr<const be<f32>> mBackSlideMaxSpeedF_s{};
    gptr<const be<f32>> mLimitAngleDegStart_s{};
    gptr<const be<f32>> mMaxSlipSpeed_s{};
    gptr<const be<f32>> mSlipSpeedAdd_s{};
    gptr<const be<f32>> mSlipSpeedDec_s{};
    gptr<const be<f32>> mEffectContTime_s{};
    gptr<void> mEffect34{};
    be<u32> mEffect38{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSlide, mUpKeyInvalidTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSlide, mFrontSlideMaxSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSlide, mBackSlideMaxSpeedF_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSlide, mLimitAngleDegStart_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSlide, mMaxSlipSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerSlide, mSlipSpeedAdd_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerSlide, mSlipSpeedDec_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerSlide, mEffectContTime_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerSlide, mEffect34, 0x34);
        BOTW_CHECK_OFFSET(PlayerSlide, mEffect38, 0x38);
    }
};
BOTW_CHECK_SIZE(PlayerSlide, 0x3c);

} // namespace uking::action
