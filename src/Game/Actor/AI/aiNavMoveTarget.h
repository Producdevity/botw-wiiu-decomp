// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NavMoveTarget : public ksys::act::ai::Ai {
  public:
    static NavMoveTarget* construct(NavMoveTarget* self, const InitArg* arg);
    void leave_();
    void loadParams_();

    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<void> mRefPosVibrateCheckerForAI_a{};
    gptr<void> mRefVelRotVibrateCheckerforAI_a{};
    u8 mPad_1[0x20c]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mReachTargetArea_s{};
    gptr<const be<f32>> mRepathTime_s{};
    gptr<const be<f32>> mTooFarDist_s{};
    gptr<const be<bool>> mUseCharacterRadius_s{};
    gptr<const be<s32>> mVibrateCheckTime_s{};
    gptr<const be<s32>> mRotVibrateCheckTime_s{};
    gptr<const be<bool>> mIsLastLineReachCheck_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x25c, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMoveTarget, mRefPosVibrateCheckerForAI_a, 0x24);
        BOTW_CHECK_OFFSET(NavMoveTarget, mRefVelRotVibrateCheckerforAI_a, 0x28);
        BOTW_CHECK_OFFSET(NavMoveTarget, mWeaponIdx_s, 0x238);
        BOTW_CHECK_OFFSET(NavMoveTarget, mReachTargetArea_s, 0x23c);
        BOTW_CHECK_OFFSET(NavMoveTarget, mRepathTime_s, 0x240);
        BOTW_CHECK_OFFSET(NavMoveTarget, mTooFarDist_s, 0x244);
        BOTW_CHECK_OFFSET(NavMoveTarget, mUseCharacterRadius_s, 0x248);
        BOTW_CHECK_OFFSET(NavMoveTarget, mVibrateCheckTime_s, 0x24c);
        BOTW_CHECK_OFFSET(NavMoveTarget, mRotVibrateCheckTime_s, 0x250);
        BOTW_CHECK_OFFSET(NavMoveTarget, mIsLastLineReachCheck_s, 0x254);
        BOTW_CHECK_OFFSET(NavMoveTarget, mTargetPos_d, 0x258);
    }
};
BOTW_CHECK_SIZE(NavMoveTarget, 0x26c);

} // namespace uking::ai
