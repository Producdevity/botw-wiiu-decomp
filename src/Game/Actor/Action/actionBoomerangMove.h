// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BoomerangMove : public ksys::act::ai::Action {
  public:
    static BoomerangMove* construct(BoomerangMove* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPreCurveTimer_s{};
    gptr<const be<f32>> mRadSpeed_s{};
    gptr<const be<f32>> mCurveSpeedRate_s{};
    gptr<const be<f32>> mStraightSpeedRate_s{};
    gptr<const be<f32>> mCurvePredictFrame_s{};
    gptr<const be<f32>> mCurveCheckYDist_s{};
    gptr<const be<f32>> mStraightPredictFrame_s{};
    gptr<const be<f32>> mStraightCheckYDist_s{};
    gptr<const be<f32>> mFlyLimitTime_s{};
    sead::SafeString mCatchAttentionName_s{};
    gptr<const sead::Vector3f> mTargetOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x44, 0x64);
    be<f32> mSavedParam{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BoomerangMove, mPreCurveTimer_s, 0x10);
        BOTW_CHECK_OFFSET(BoomerangMove, mRadSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(BoomerangMove, mCurveSpeedRate_s, 0x18);
        BOTW_CHECK_OFFSET(BoomerangMove, mStraightSpeedRate_s, 0x1c);
        BOTW_CHECK_OFFSET(BoomerangMove, mCurvePredictFrame_s, 0x20);
        BOTW_CHECK_OFFSET(BoomerangMove, mCurveCheckYDist_s, 0x24);
        BOTW_CHECK_OFFSET(BoomerangMove, mStraightPredictFrame_s, 0x28);
        BOTW_CHECK_OFFSET(BoomerangMove, mStraightCheckYDist_s, 0x2c);
        BOTW_CHECK_OFFSET(BoomerangMove, mFlyLimitTime_s, 0x30);
        BOTW_CHECK_OFFSET(BoomerangMove, mCatchAttentionName_s, 0x34);
        BOTW_CHECK_OFFSET(BoomerangMove, mTargetOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(BoomerangMove, mTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(BoomerangMove, mSavedParam, 0xa8);
    }
};
BOTW_CHECK_SIZE(BoomerangMove, 0xac);

} // namespace uking::action
