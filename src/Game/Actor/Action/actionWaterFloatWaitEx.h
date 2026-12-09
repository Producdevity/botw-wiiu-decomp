// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatWaitEx : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<f32>> mAdditionalPosReduceRatio_s{};
    gptr<const be<f32>> mAdditionalAngleReduceRatio_s{};
    gptr<const be<f32>> mAdditionalVelocityMax_s{};
    gptr<const be<f32>> mWaterEffectSpeedRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalPosReduceRatio_s, 0x60);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalAngleReduceRatio_s, 0x64);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalVelocityMax_s, 0x68);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mWaterEffectSpeedRate_s, 0x6c);
    }
};
BOTW_CHECK_SIZE(WaterFloatWaitEx, 0x70);

} // namespace uking::action
