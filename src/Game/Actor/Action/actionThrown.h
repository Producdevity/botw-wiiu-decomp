// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Thrown : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mReactionLevel_s{};
    gptr<const be<bool>> mIsForceOnly_s{};
    gptr<const be<bool>> mIsOnImpact_s{};
    sead::SafeString mAS_s{};
    sead::SafeString mThrownKey_s{};
    gptr<const sead::Vector3f> mRotSpd_s{};
    gptr<be<f32>> mPower_d{};
    gptr<be<bool>> mIsShootByPlayer_d{};
    gptr<sead::Vector3f> mTargetDir_d{};
    u8 mSubState3c[0x18]{};
    be<u8> mIsFirstCalc{};
    be<u8> mIsLaunched{};
    be<u8> mIsWaitingStart{};
    be<u8> mSavedSubFlag{};
    be<f32> mSavedDamping1{};
    be<f32> mSavedDamping2{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Thrown, mReactionLevel_s, 0x10);
        BOTW_CHECK_OFFSET(Thrown, mIsForceOnly_s, 0x14);
        BOTW_CHECK_OFFSET(Thrown, mIsOnImpact_s, 0x18);
        BOTW_CHECK_OFFSET(Thrown, mAS_s, 0x1c);
        BOTW_CHECK_OFFSET(Thrown, mThrownKey_s, 0x24);
        BOTW_CHECK_OFFSET(Thrown, mRotSpd_s, 0x2c);
        BOTW_CHECK_OFFSET(Thrown, mPower_d, 0x30);
        BOTW_CHECK_OFFSET(Thrown, mIsShootByPlayer_d, 0x34);
        BOTW_CHECK_OFFSET(Thrown, mTargetDir_d, 0x38);
        BOTW_CHECK_OFFSET(Thrown, mSubState3c, 0x3c);
        BOTW_CHECK_OFFSET(Thrown, mIsFirstCalc, 0x54);
        BOTW_CHECK_OFFSET(Thrown, mIsLaunched, 0x55);
        BOTW_CHECK_OFFSET(Thrown, mIsWaitingStart, 0x56);
        BOTW_CHECK_OFFSET(Thrown, mSavedSubFlag, 0x57);
        BOTW_CHECK_OFFSET(Thrown, mSavedDamping1, 0x58);
        BOTW_CHECK_OFFSET(Thrown, mSavedDamping2, 0x5c);
    }
};
BOTW_CHECK_SIZE(Thrown, 0x60);

} // namespace uking::action
