// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyWatchKeepingWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mIdleCheckMin_s{};
    gptr<const be<s32>> mIdleCheckMax_s{};
    gptr<const be<s32>> mIdlePer_s{};
    gptr<const be<f32>> mRotAngle_m{};
    gptr<const be<f32>> mWaitTime_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckMin_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdleCheckMax_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mIdlePer_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mRotAngle_m, 0x30);
        BOTW_CHECK_OFFSET(EnemyWatchKeepingWait, mWaitTime_m, 0x34);
    }
};
BOTW_CHECK_SIZE(EnemyWatchKeepingWait, 0x38);

} // namespace uking::ai
