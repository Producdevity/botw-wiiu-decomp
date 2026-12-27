// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StalEnemyBlownOff : public ksys::act::ai::Action {
  public:
    static StalEnemyBlownOff* construct(StalEnemyBlownOff* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    bool handleMessage_(const ksys::Message& message);
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mDownTimeBase_s{};
    gptr<const be<s32>> mDownTimeRand_s{};
    gptr<const be<f32>> mRecoverTimer_s{};
    gptr<const be<f32>> mHeadShotSpeed_s{};
    gptr<const be<f32>> mWeaponDropSpeedY_s{};
    gptr<const be<f32>> mWeaponDropSpeedXZ_s{};
    gptr<const be<f32>> mHeadSpeedRate_s{};
    gptr<const be<f32>> mMinHeadSpeedY_s{};
    gptr<const be<f32>> mMinHeadSpeedXZ_s{};
    gptr<const be<bool>> mHeadShotUseAddVec_s{};
    sead::SafeString mPosBaseRagdollRbName_s{};
    sead::SafeString mDisableBoneName_s{};
    sead::SafeString mEnableConstraintName_s{};
    sead::SafeString mUseRagConName_s{};
    sead::SafeString mBlownOffASName_s{};
    sead::SafeString mPreUniteASName_s{};
    sead::SafeString mUniteASName_s{};
    sead::SafeString mDieASName_s{};
    sead::SafeString mHeadRagdollRigidNames_s{};
    sead::SafeString mArmRagdollRigidNames_s{};
    gptr<const sead::Vector3f> mDownBackCtrlOffset_s{};
    gptr<const sead::Vector3f> mDownFrontCtrlOffset_s{};
    gptr<const sead::Vector3f> mHeadShotAddVec_s{};
    gptr<const sead::Vector3f> mHeadRotateOffset_s{};
    BOTW_PAD(0x98, 0x24);
    be<s32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDownTimeBase_s, 0x10);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDownTimeRand_s, 0x14);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mRecoverTimer_s, 0x18);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadShotSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mWeaponDropSpeedY_s, 0x20);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mWeaponDropSpeedXZ_s, 0x24);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadSpeedRate_s, 0x28);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mMinHeadSpeedY_s, 0x2c);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mMinHeadSpeedXZ_s, 0x30);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadShotUseAddVec_s, 0x34);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mPosBaseRagdollRbName_s, 0x38);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDisableBoneName_s, 0x40);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mEnableConstraintName_s, 0x48);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mUseRagConName_s, 0x50);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mBlownOffASName_s, 0x58);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mPreUniteASName_s, 0x60);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mUniteASName_s, 0x68);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDieASName_s, 0x70);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadRagdollRigidNames_s, 0x78);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mArmRagdollRigidNames_s, 0x80);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDownBackCtrlOffset_s, 0x88);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mDownFrontCtrlOffset_s, 0x8c);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadShotAddVec_s, 0x90);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mHeadRotateOffset_s, 0x94);
        BOTW_CHECK_OFFSET(StalEnemyBlownOff, mState, 0xbc);
    }
};
BOTW_CHECK_SIZE(StalEnemyBlownOff, 0xc0);

} // namespace uking::action
