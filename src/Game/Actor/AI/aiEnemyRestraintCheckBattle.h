// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRestraintCheckBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckInterval_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckRandTime_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckDist_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckVmin_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckVmax_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mCheckAngle_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRestraintCheckBattle, mIsResetInterval_s, 0x38);
    }
};
BOTW_CHECK_SIZE(EnemyRestraintCheckBattle, 0x3c);

} // namespace uking::ai
