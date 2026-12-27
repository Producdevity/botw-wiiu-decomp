// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LargeAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mAttackRatio_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LargeAttack, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(LargeAttack, mRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(LargeAttack, mTargetPos_d, 0x18);
        BOTW_CHECK_OFFSET(LargeAttack, mAttackRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(LargeAttack, mJustAvoidSideDist_s, 0x20);
        BOTW_CHECK_OFFSET(LargeAttack, mJustAvoidBackDist_s, 0x24);
        BOTW_CHECK_OFFSET(LargeAttack, mJustAvoidAngle_s, 0x28);
    }
};
BOTW_CHECK_SIZE(LargeAttack, 0x2c);

} // namespace uking::action
