// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyMoveBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    struct TimerState {
        be<f32> mValue{};
        be<f32> mField04{};
        be<f32> mField08{};
    };
    BOTW_CHECK_SIZE(TimerState, 0x0c);

    u8 mStatePad[0x2c]{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<s32>> mLimitMoveTime_s{};
    gptr<const be<f32>> mMoveDist_s{};
    TimerState mTimer58{};
    TimerState mTimer64{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mLimitMoveTime_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mMoveDist_s, 0x54);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mTimer58, 0x58);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mTimer64, 0x64);
    }
};
BOTW_CHECK_SIZE(EnemyMoveBattle, 0x70);

} // namespace uking::ai
