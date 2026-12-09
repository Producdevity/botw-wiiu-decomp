// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BackStepAndAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mBackStepMax_s{};
    gptr<const be<s32>> mTurnRepeatMax_s{};
    gptr<const be<f32>> mBackStepMinDist_s{};
    gptr<const be<f32>> mBackStepDist_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<const be<f32>> mNoBackStepRange_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackStepAndAttack, mBackStepMax_s, 0x20);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mTurnRepeatMax_s, 0x24);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mBackStepMinDist_s, 0x28);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mBackStepDist_s, 0x2c);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mFrontAngle_s, 0x30);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mNoBackStepRange_s, 0x34);
        BOTW_CHECK_OFFSET(BackStepAndAttack, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(BackStepAndAttack, 0x3c);

} // namespace uking::ai
