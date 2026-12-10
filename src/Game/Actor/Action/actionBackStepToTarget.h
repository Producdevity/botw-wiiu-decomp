// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackStepToTarget : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mStopSpeedRatio_s{};
    gptr<const be<f32>> mStopRotSpeedRatio_s{};
    gptr<const be<f32>> mJumpGravity_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<bool>> mCheckRotEvent_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackStepToTarget, mStopSpeedRatio_s, 0x10);
        BOTW_CHECK_OFFSET(BackStepToTarget, mStopRotSpeedRatio_s, 0x14);
        BOTW_CHECK_OFFSET(BackStepToTarget, mJumpGravity_s, 0x18);
        BOTW_CHECK_OFFSET(BackStepToTarget, mJumpHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(BackStepToTarget, mRotRatio_s, 0x20);
        BOTW_CHECK_OFFSET(BackStepToTarget, mCheckRotEvent_s, 0x24);
        BOTW_CHECK_OFFSET(BackStepToTarget, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(BackStepToTarget, 0x2c);

} // namespace uking::action
