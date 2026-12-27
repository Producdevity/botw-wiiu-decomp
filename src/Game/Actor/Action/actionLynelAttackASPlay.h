// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelAttackASPlay : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mEndState_s{};
    gptr<const be<s32>> mChangeableTiming_s{};
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mTransAccRatio_s{};
    gptr<const be<f32>> mRotAccRatio_s{};
    gptr<const be<f32>> mRange_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<f32>> mJumpUpSpeedReduceRatio_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    gptr<const be<bool>> mUseAnimeDriven_s{};
    gptr<const be<bool>> mIsCheckNavMesh_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mEndState_s, 0x14);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mChangeableTiming_s, 0x18);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mRotSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mTransAccRatio_s, 0x24);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mRotAccRatio_s, 0x28);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mRange_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mPosReduceRatio_s, 0x30);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mRotReduceRatio_s, 0x34);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mJumpUpSpeedReduceRatio_s, 0x38);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mIsIgnoreSame_s, 0x3c);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mUseAnimeDriven_s, 0x40);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mIsCheckNavMesh_s, 0x44);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mASName_s, 0x48);
        BOTW_CHECK_OFFSET(LynelAttackASPlay, mTargetPos_d, 0x50);
    }
};
BOTW_CHECK_SIZE(LynelAttackASPlay, 0x54);

} // namespace uking::action
