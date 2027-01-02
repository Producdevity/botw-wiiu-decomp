// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Action/actionWaterFloatWait.h"

namespace uking::action {

class WaterFloatWaitEx : public WaterFloatWait {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAdditionalPosReduceRatio_s{};
    gptr<const be<f32>> mAdditionalAngleReduceRatio_s{};
    gptr<const be<f32>> mAdditionalVelocityMax_s{};
    gptr<const be<f32>> mWaterEffectSpeedRate_s{};
    /// Velocities that the actor had before this action. They fade out.
    sead::Vector3f mAdditionalVelocity{};
    sead::Vector3f mAdditionalAngularVelocity{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalPosReduceRatio_s, 0x60);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalAngleReduceRatio_s, 0x64);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalVelocityMax_s, 0x68);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mWaterEffectSpeedRate_s, 0x6c);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalVelocity, 0x70);
        BOTW_CHECK_OFFSET(WaterFloatWaitEx, mAdditionalAngularVelocity, 0x7c);
    }
};
BOTW_CHECK_SIZE(WaterFloatWaitEx, 0x88);

} // namespace uking::action
