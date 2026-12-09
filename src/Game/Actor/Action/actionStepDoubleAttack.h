// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StepDoubleAttack : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mCloseDist_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StepDoubleAttack, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mCloseDist_s, 0x14);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mJustAvoidSideDist_s, 0x20);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mJustAvoidBackDist_s, 0x24);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mJustAvoidAngle_s, 0x28);
        BOTW_CHECK_OFFSET(StepDoubleAttack, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(StepDoubleAttack, 0x30);

} // namespace uking::action
