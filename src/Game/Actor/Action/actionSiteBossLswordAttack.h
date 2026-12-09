// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordAttack : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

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
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mNearMoveSpeed_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mFarMoveSpeed_s{};
    gptr<const be<bool>> mIsIgnoreCancelAttack_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mAddAttackPower_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mFinRotate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mPosReduceRatio_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mBaseRotRatio_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mJustAvoidAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mJustAvoidSideDist_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mJustAvoidBackDist_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mNearDist_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mNearMoveSpeed_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mFarDist_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mFarMoveSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mIsIgnoreCancelAttack_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mASName_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttack, mTargetPos_d, 0x54);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordAttack, 0x58);

} // namespace uking::action
