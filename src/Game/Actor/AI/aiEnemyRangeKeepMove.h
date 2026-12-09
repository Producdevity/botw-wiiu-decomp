// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRangeKeepMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    gptr<void> mRefPosVibrateCheckerForAI_a{};
    gptr<void> mRefVelRotVibrateCheckerforAI_a{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mBackTimeMin_s{};
    gptr<const be<s32>> mBackTimeMax_s{};
    gptr<const be<s32>> mLeaveTimerMin_s{};
    gptr<const be<s32>> mLeaveTimerMax_s{};
    gptr<const be<s32>> mPosVibrateFrame_s{};
    gptr<const be<s32>> mRotVelVibrateFrame_s{};
    gptr<const be<f32>> mCloseDist_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mSpaceDist_s{};
    gptr<const be<f32>> mSpaceAngle_s{};
    gptr<const be<bool>> mIsCheckBack_s{};
    gptr<const be<bool>> mIsCheckReachable_s{};
    gptr<const be<f32>> mNoMoveDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mRefPosVibrateCheckerForAI_a, 0x20);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mRefVelRotVibrateCheckerforAI_a, 0x24);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mBackTimeMin_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mBackTimeMax_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mLeaveTimerMin_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mLeaveTimerMax_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mPosVibrateFrame_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mRotVelVibrateFrame_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mCloseDist_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mFarDist_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mOutDist_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mBaseDist_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mSpaceDist_s, 0x54);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mSpaceAngle_s, 0x58);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mIsCheckBack_s, 0x5c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mIsCheckReachable_s, 0x60);
        BOTW_CHECK_OFFSET(EnemyRangeKeepMove, mNoMoveDist_s, 0x64);
    }
};
BOTW_CHECK_SIZE(EnemyRangeKeepMove, 0x68);

} // namespace uking::ai
