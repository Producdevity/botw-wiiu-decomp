// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRestraintCheckBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCheckInterval_s{};
    gptr<const be<s32>> mCheckRandTime_s{};
    gptr<const be<f32>> mCheckDist_s{};
    gptr<const be<f32>> mCheckVmin_s{};
    gptr<const be<f32>> mCheckVmax_s{};
    gptr<const be<f32>> mCheckAngle_s{};
    gptr<const be<bool>> mIsResetInterval_s{};
    be<f32> mIntervalTimer{};
    be<f32> mIntervalDuration{};
    be<f32> mIntervalSuspend{};
    be<f32> mRandTimer{};
    be<f32> mRandDuration{};
    be<f32> mRandSuspend{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckInterval_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckRandTime_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckDist_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckVmin_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckVmax_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckAngle_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mIsResetInterval_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mIntervalTimer, 0x3c);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mIntervalDuration, 0x40);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mIntervalSuspend, 0x44);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mRandTimer, 0x48);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mRandDuration, 0x4c);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mRandSuspend, 0x50);
    }
};
BOTW_CHECK_SIZE(EnemyRestraintCheckBattle, 0x54);

} // namespace uking::ai
