// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WildHorseDefWanderAI : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mWanderRate_s{};
    gptr<const be<f32>> mMaxWaitTime_s{};
    gptr<const be<f32>> mMinWaitTime_s{};
    be<f32> mWaitTimer{};
    u8 mSlotOwner{};
    s8 mSlotIndex{};
    be<u8> mFlag{};
    BOTW_PAD(0x33, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mWanderRate_s, 0x20);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mSlotOwner, 0x30);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mSlotIndex, 0x31);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mMaxWaitTime_s, 0x24);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mMinWaitTime_s, 0x28);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mWaitTimer, 0x2c);
        BOTW_CHECK_OFFSET(WildHorseDefWanderAI, mFlag, 0x32);
    }
};
BOTW_CHECK_SIZE(WildHorseDefWanderAI, 0x34);

} // namespace uking::ai
