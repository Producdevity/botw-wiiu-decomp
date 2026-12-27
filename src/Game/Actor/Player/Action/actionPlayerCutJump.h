// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void calcCutJump_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mAttackRatioNSword_s{};
    gptr<const be<f32>> mAttackRatioLSword_s{};
    gptr<const be<f32>> mAttackRatioSpear_s{};
    gptr<const be<f32>> mCutJumpSpeedF_s{};
    gptr<const be<f32>> mCutJumpHeight_s{};
    gptr<const be<f32>> mCutJumpShortSpeedF_s{};
    gptr<const be<f32>> mCutJumpShortHeight_s{};
    gptr<const be<f32>> mCutJumpSpeedFLSword_s{};
    gptr<const be<f32>> mAimDistOffset_s{};
    gptr<const be<f32>> mSwingFrameBeforeGround_s{};
    gptr<const be<f32>> mFallSpAttackHeight_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMin_s{};
    gptr<const be<f32>> mFallSpAttackRadiusMax_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAdd_s{};
    gptr<const be<f32>> mFallSpAttackRadiusAddLSword_s{};
    gptr<const be<f32>> mFallSpAttackCheckUnderDist_s{};
    gptr<const be<f32>> mFallSpLargeAttackRadius_s{};
    gptr<const be<s32>> mRumbleType_s{};
    gptr<const be<f32>> mRumblePowerMin_s{};
    gptr<const be<f32>> mRumblePowerMax_s{};
    gptr<const be<f32>> mParashawlInvalidTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutJump, mAttackRatioNSword_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutJump, mAttackRatioLSword_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutJump, mAttackRatioSpear_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutJump, mCutJumpSpeedF_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutJump, mCutJumpHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutJump, mCutJumpShortSpeedF_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutJump, mCutJumpShortHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutJump, mCutJumpSpeedFLSword_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutJump, mAimDistOffset_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerCutJump, mSwingFrameBeforeGround_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackHeight_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackRadiusMin_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackRadiusMax_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackRadiusAdd_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackRadiusAddLSword_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpAttackCheckUnderDist_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerCutJump, mFallSpLargeAttackRadius_s, 0x54);
        BOTW_CHECK_OFFSET(PlayerCutJump, mRumbleType_s, 0x58);
        BOTW_CHECK_OFFSET(PlayerCutJump, mRumblePowerMin_s, 0x5c);
        BOTW_CHECK_OFFSET(PlayerCutJump, mRumblePowerMax_s, 0x60);
        BOTW_CHECK_OFFSET(PlayerCutJump, mParashawlInvalidTime_s, 0x64);
    }
};
BOTW_CHECK_SIZE(PlayerCutJump, 0x68);

} // namespace uking::action
