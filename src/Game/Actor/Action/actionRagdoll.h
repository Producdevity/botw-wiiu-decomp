// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Ragdoll : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mInWaterDownTime_s{};
    gptr<const be<s32>> mForceFinishTime_s{};
    gptr<const be<s32>> mOnGroundDownTime_s{};
    gptr<const be<s32>> mStartUpdateFriction_s{};
    gptr<const be<f32>> mWeaponDropSpeedXZ_s{};
    gptr<const be<f32>> mWeaponDropSpeedY_s{};
    gptr<const be<f32>> mGetUpGroundAngle_s{};
    gptr<const be<f32>> mForceEndWaterDepth_s{};
    gptr<const be<bool>> mIsWaitAS_s{};
    gptr<const be<bool>> mIsItemDrop_s{};
    gptr<const be<bool>> mIsCheckVibrate_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mPosBaseRagdollRbName_s{};
    sead::SafeString mStableASName_s{};
    gptr<const sead::Vector3f> mDownBackCtrlOffset_s{};
    gptr<const sead::Vector3f> mDownFrontCtrlOffset_s{};
    u8 mStatePad[0x48]{};
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Ragdoll, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(Ragdoll, mInWaterDownTime_s, 0x14);
        BOTW_CHECK_OFFSET(Ragdoll, mForceFinishTime_s, 0x18);
        BOTW_CHECK_OFFSET(Ragdoll, mOnGroundDownTime_s, 0x1c);
        BOTW_CHECK_OFFSET(Ragdoll, mStartUpdateFriction_s, 0x20);
        BOTW_CHECK_OFFSET(Ragdoll, mWeaponDropSpeedXZ_s, 0x24);
        BOTW_CHECK_OFFSET(Ragdoll, mWeaponDropSpeedY_s, 0x28);
        BOTW_CHECK_OFFSET(Ragdoll, mGetUpGroundAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(Ragdoll, mForceEndWaterDepth_s, 0x30);
        BOTW_CHECK_OFFSET(Ragdoll, mIsWaitAS_s, 0x34);
        BOTW_CHECK_OFFSET(Ragdoll, mIsItemDrop_s, 0x38);
        BOTW_CHECK_OFFSET(Ragdoll, mIsCheckVibrate_s, 0x3c);
        BOTW_CHECK_OFFSET(Ragdoll, mASName_s, 0x40);
        BOTW_CHECK_OFFSET(Ragdoll, mPosBaseRagdollRbName_s, 0x48);
        BOTW_CHECK_OFFSET(Ragdoll, mStableASName_s, 0x50);
        BOTW_CHECK_OFFSET(Ragdoll, mDownBackCtrlOffset_s, 0x58);
        BOTW_CHECK_OFFSET(Ragdoll, mDownFrontCtrlOffset_s, 0x5c);
        BOTW_CHECK_OFFSET(Ragdoll, mCRBOffsetUnit_a, 0xa8);
    }
};
BOTW_CHECK_SIZE(Ragdoll, 0xac);

} // namespace uking::action
