// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<const be<bool>> mIsForceGuardBreak_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpAttack, mMaxSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(JumpAttack, mTargetPos_d, 0x14);
        BOTW_CHECK_OFFSET(JumpAttack, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(JumpAttack, mJumpHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(JumpAttack, mJustAvoidSideDist_s, 0x20);
        BOTW_CHECK_OFFSET(JumpAttack, mJustAvoidBackDist_s, 0x24);
        BOTW_CHECK_OFFSET(JumpAttack, mJustAvoidAngle_s, 0x28);
        BOTW_CHECK_OFFSET(JumpAttack, mIsForceGuardBreak_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(JumpAttack, 0x30);

} // namespace uking::action
