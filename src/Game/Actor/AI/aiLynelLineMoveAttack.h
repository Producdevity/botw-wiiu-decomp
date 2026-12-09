// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelLineMoveAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mGoalRadius_s{};
    gptr<be<bool>> mIsSkipPrepare_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelLineMoveAttack, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(LynelLineMoveAttack, mGoalRadius_s, 0x24);
        BOTW_CHECK_OFFSET(LynelLineMoveAttack, mIsSkipPrepare_d, 0x28);
        BOTW_CHECK_OFFSET(LynelLineMoveAttack, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(LynelLineMoveAttack, mTargetVel_d, 0x30);
    }
};
BOTW_CHECK_SIZE(LynelLineMoveAttack, 0x34);

} // namespace uking::ai
