// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseGoToEatAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTimeoutFrame_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<f32> mTimer28{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseGoToEatAI, mTimeoutFrame_s, 0x20);
        BOTW_CHECK_OFFSET(HorseGoToEatAI, mTargetActor_d, 0x24);
        BOTW_CHECK_OFFSET(HorseGoToEatAI, mTimer28, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseGoToEatAI, 0x2c);

} // namespace uking::ai
