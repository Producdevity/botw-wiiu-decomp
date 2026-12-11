// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMini2ndBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    void leave_();

  protected:
    u8 mStatePad[0xe8]{};
    gptr<const be<s32>> mAttackHitNum_s{};
    gptr<const be<s32>> mCounterStopTime_s{};
    be<s32> mHitCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMini2ndBattle, mAttackHitNum_s, 0x108);
        BOTW_CHECK_OFFSET(GuardianMini2ndBattle, mCounterStopTime_s, 0x10c);
        BOTW_CHECK_OFFSET(GuardianMini2ndBattle, mHitCount, 0x110);
    }
};
BOTW_CHECK_SIZE(GuardianMini2ndBattle, 0x114);

} // namespace uking::ai
