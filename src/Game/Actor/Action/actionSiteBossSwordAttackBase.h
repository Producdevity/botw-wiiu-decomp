// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordAttackBase : public ksys::act::ai::Action {
  public:
    void calc_();
    bool isFinished() const;
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mKeepDistance_s{};
    gptr<const be<bool>> mIsIgnoreCancelAttack_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mAddAttackPower_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mFinRotate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mPosReduceRatio_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mBaseRotRatio_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mJustAvoidAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mJustAvoidSideDist_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mJustAvoidBackDist_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mMoveSpeed_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mKeepDistance_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mIsIgnoreCancelAttack_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mASName_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackBase, mTargetPos_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordAttackBase, 0x50);

} // namespace uking::action
