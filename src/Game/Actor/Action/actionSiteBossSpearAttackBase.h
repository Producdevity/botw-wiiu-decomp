// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSpearAttackBase : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool isFinished() const;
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
    gptr<const be<f32>> mTargetOffsetLowAtRotate_s{};
    gptr<const be<f32>> mTargetOffsetHighAtRotate_s{};
    gptr<const be<bool>> mCanBreakIceBlock_s{};
    gptr<const be<bool>> mIsOnSpine1Rotate_s{};
    gptr<const be<bool>> mIsOnSpine2Rotate_s{};
    gptr<const be<bool>> mIsOnSpine3Rotate_s{};
    gptr<const be<bool>> mCanJustAvoid_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mAddAttackPower_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mFinRotate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mPosReduceRatio_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mBaseRotRatio_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mJustAvoidAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mJustAvoidSideDist_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mJustAvoidBackDist_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mTargetOffsetLowAtRotate_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mTargetOffsetHighAtRotate_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mCanBreakIceBlock_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mIsOnSpine1Rotate_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mIsOnSpine2Rotate_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mIsOnSpine3Rotate_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mCanJustAvoid_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mASName_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackBase, mTargetPos_d, 0x5c);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearAttackBase, 0x60);

} // namespace uking::action
