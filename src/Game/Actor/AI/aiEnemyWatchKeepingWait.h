// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyWatchKeepingWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mIdleCheckMin_s{};
    gptr<const be<s32>> mIdleCheckMax_s{};
    gptr<const be<s32>> mIdlePer_s{};
    gptr<const be<f32>> mRotAngle_m{};
    gptr<const be<f32>> mWaitTime_m{};
    be<f32> mIdleCheckTimer{0.0f};
    be<s32> mIdleCheckDuration{0};
    be<s32> mIdlePercent{0};
    u8 mIsIdle{0};
    BOTW_PAD(0x45, 0x03);
    be<f32> mRotDuration{0.0f};
    be<s8> mRotDir{1};
    u8 mRotSteps{0};
    u8 mIsWaiting{0};
    BOTW_PAD(0x4f, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckMin_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckMax_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdlePer_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mRotAngle_m, 0x30);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mWaitTime_m, 0x34);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckTimer, 0x38);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckDuration, 0x3c);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdlePercent, 0x40);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIsIdle, 0x44);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mRotDuration, 0x48);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mRotDir, 0x4c);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mRotSteps, 0x4d);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIsWaiting, 0x4e);
    }
};
BOTW_CHECK_SIZE(EnemyWatchKeepingWait, 0x50);

} // namespace uking::ai
