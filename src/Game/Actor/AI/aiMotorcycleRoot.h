// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MotorcycleRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterRateForDisappear_s{};
    gptr<const be<f32>> mDistanceToPlayerForDisappear_s{};
    gptr<const be<f32>> mNoiseEnergyEmpty_s{};
    gptr<const be<f32>> mNoiseNotRidden_s{};
    gptr<const be<f32>> mNoiseThrottleClose_s{};
    gptr<const be<f32>> mNoiseThrottleOpen_s{};
    gptr<const be<f32>> mForestFogRatioForDisappear_s{};
    gptr<const be<f32>> mModelWarpEffectFrames_d{};
    be<u32> mPendingAppearMsgData{};
    u8 mState{};
    u8 mFlags{};
    BOTW_PAD(0x46, 0x2);
    be<s32> mStopFrameCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MotorcycleRoot, mInWaterRateForDisappear_s, 0x20);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mDistanceToPlayerForDisappear_s, 0x24);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mNoiseEnergyEmpty_s, 0x28);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mNoiseNotRidden_s, 0x2c);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mNoiseThrottleClose_s, 0x30);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mNoiseThrottleOpen_s, 0x34);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mForestFogRatioForDisappear_s, 0x38);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mModelWarpEffectFrames_d, 0x3c);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mPendingAppearMsgData, 0x40);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mState, 0x44);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mFlags, 0x45);
        BOTW_CHECK_OFFSET(MotorcycleRoot, mStopFrameCount, 0x48);
    }
};
BOTW_CHECK_SIZE(MotorcycleRoot, 0x4c);

} // namespace uking::ai
