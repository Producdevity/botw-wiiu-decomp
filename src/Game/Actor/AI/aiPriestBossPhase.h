// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossPhase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<f32>> mPercentLifeTransition_s{};
    gptr<const be<f32>> mPercentLifePrevious_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhase, mPercentLifeTransition_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossPhase, mPercentLifePrevious_s, 0x30);
    }
};
BOTW_CHECK_SIZE(PriestBossPhase, 0x34);

} // namespace uking::ai
