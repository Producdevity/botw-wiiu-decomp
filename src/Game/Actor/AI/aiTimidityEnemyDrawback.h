// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TimidityEnemyDrawback : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mEscapeDist_s{};
    gptr<const be<f32>> mEscapeDistFromHome_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    RandomTimer mLostTimer{};
    u8 mIsRunAway{};
    u8 mPad45[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mEscapeDist_s, 0x20);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mEscapeDistFromHome_s, 0x24);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mLostRange_s, 0x28);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mLostVMin_s, 0x2c);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mLostVMax_s, 0x30);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mLostTimer, 0x38);
        BOTW_CHECK_OFFSET(TimidityEnemyDrawback, mIsRunAway, 0x44);
    }
};
BOTW_CHECK_SIZE(TimidityEnemyDrawback, 0x48);

} // namespace uking::ai
