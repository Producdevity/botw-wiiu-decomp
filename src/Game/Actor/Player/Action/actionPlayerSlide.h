// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSlide : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mUpKeyInvalidTime_s{};
    gptr<const be<f32>> mFrontSlideMaxSpeedF_s{};
    gptr<const be<f32>> mBackSlideMaxSpeedF_s{};
    gptr<const be<f32>> mLimitAngleDegStart_s{};
    gptr<const be<f32>> mMaxSlipSpeed_s{};
    gptr<const be<f32>> mSlipSpeedAdd_s{};
    gptr<const be<f32>> mSlipSpeedDec_s{};
    gptr<const be<f32>> mEffectContTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSlide, mUpKeyInvalidTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSlide, mFrontSlideMaxSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSlide, mBackSlideMaxSpeedF_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSlide, mLimitAngleDegStart_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSlide, mMaxSlipSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerSlide, mSlipSpeedAdd_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerSlide, mSlipSpeedDec_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerSlide, mEffectContTime_s, 0x30);
    }
};
BOTW_CHECK_SIZE(PlayerSlide, 0x34);

} // namespace uking::action
