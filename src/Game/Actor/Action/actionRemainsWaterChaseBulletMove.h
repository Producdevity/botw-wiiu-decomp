// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterChaseBulletMove : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<f32>> mBaseChaseSpd_s{};
    gptr<const be<f32>> mMaxChaseSpd_s{};
    gptr<const be<f32>> mChaseSpdRate_s{};
    gptr<const be<f32>> mChaseAngleRate_s{};
    gptr<const be<f32>> mDepthOffset_s{};
    gptr<const be<f32>> mMaxPredictFrame_s{};
    gptr<const be<f32>> mMinPredictFrame_s{};
    gptr<const be<f32>> mStartPredictDist_s{};
    gptr<const be<f32>> mEndPredictDist_s{};
    gptr<const be<f32>> mWeakChaseTimer_s{};
    gptr<const sead::Vector3f> mBaseTargetOffset_s{};
    gptr<const sead::Vector3f> mBaseTargetRandOffset_s{};
    gptr<const be<f32>> mRemainsWaterBulletAngle_m{};
    gptr<const sead::Vector3f> mRemainsWaterBulletOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mBaseChaseSpd_s, 0x4c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mMaxChaseSpd_s, 0x50);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mChaseSpdRate_s, 0x54);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mChaseAngleRate_s, 0x58);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mDepthOffset_s, 0x5c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mMaxPredictFrame_s, 0x60);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mMinPredictFrame_s, 0x64);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mStartPredictDist_s, 0x68);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mEndPredictDist_s, 0x6c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mWeakChaseTimer_s, 0x70);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mBaseTargetOffset_s, 0x74);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mBaseTargetRandOffset_s, 0x78);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mRemainsWaterBulletAngle_m, 0x7c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletMove, mRemainsWaterBulletOffset_m, 0x80);
    }
};
BOTW_CHECK_SIZE(RemainsWaterChaseBulletMove, 0x84);

} // namespace uking::action
