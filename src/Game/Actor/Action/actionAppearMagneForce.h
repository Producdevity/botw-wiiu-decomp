// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AppearMagneForce : public ksys::act::ai::Action {
  public:
    static AppearMagneForce* construct(AppearMagneForce* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxMagneForceRange_s{};
    gptr<const be<f32>> mMinMagneForceRange_s{};
    gptr<const be<f32>> mMagneControlSpeed_s{};
    gptr<const be<f32>> mMagneForceRadius_s{};
    gptr<const be<f32>> mMagneForceDamp_s{};
    gptr<const be<f32>> mMagneForceVelRate_s{};
    gptr<const be<f32>> mObjectTerror_s{};
    gptr<const be<f32>> mMagneShootSpeed_s{};
    gptr<const be<f32>> mMagneControlRotateSpeed_s{};
    gptr<const be<f32>> mMagneControlUpDownSpeed_s{};
    gptr<const be<f32>> mResistanceSpeedScale_s{};
    gptr<const be<f32>> mMaxMagneHeight_s{};
    gptr<const be<f32>> mCancelAngle_s{};
    gptr<const be<f32>> mCancelHeight_s{};
    gptr<const be<f32>> mCancelAngleFixed_s{};
    gptr<const be<f32>> mCancelHeightFixed_s{};
    gptr<const be<f32>> mGyroUpDownSpeed_s{};
    gptr<const be<f32>> mGyroRotateSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AppearMagneForce, mMaxMagneForceRange_s, 0x10);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMinMagneForceRange_s, 0x14);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneControlSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneForceRadius_s, 0x1c);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneForceDamp_s, 0x20);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneForceVelRate_s, 0x24);
        BOTW_CHECK_OFFSET(AppearMagneForce, mObjectTerror_s, 0x28);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneShootSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneControlRotateSpeed_s, 0x30);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMagneControlUpDownSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(AppearMagneForce, mResistanceSpeedScale_s, 0x38);
        BOTW_CHECK_OFFSET(AppearMagneForce, mMaxMagneHeight_s, 0x3c);
        BOTW_CHECK_OFFSET(AppearMagneForce, mCancelAngle_s, 0x40);
        BOTW_CHECK_OFFSET(AppearMagneForce, mCancelHeight_s, 0x44);
        BOTW_CHECK_OFFSET(AppearMagneForce, mCancelAngleFixed_s, 0x48);
        BOTW_CHECK_OFFSET(AppearMagneForce, mCancelHeightFixed_s, 0x4c);
        BOTW_CHECK_OFFSET(AppearMagneForce, mGyroUpDownSpeed_s, 0x50);
        BOTW_CHECK_OFFSET(AppearMagneForce, mGyroRotateSpeed_s, 0x54);
    }
};
BOTW_CHECK_SIZE(AppearMagneForce, 0x58);

} // namespace uking::action
