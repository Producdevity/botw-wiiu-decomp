// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiPriestBossMeta.h"

namespace uking::ai {

class PriestBossPhase : public PriestBossMeta {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPercentLifeTransition_s{};
    gptr<const be<f32>> mPercentLifePrevious_s{};
    be<u16> mPhaseFlags{};
    u8 mPad36[0xe]{};
    be<f32> mPhaseTimer{};
    be<f32> mPhaseTimerMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossPhase, mPercentLifeTransition_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossPhase, mPercentLifePrevious_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossPhase, mPhaseFlags, 0x34);
        BOTW_CHECK_OFFSET(PriestBossPhase, mPhaseTimer, 0x44);
        BOTW_CHECK_OFFSET(PriestBossPhase, mPhaseTimerMax, 0x48);
    }
};
BOTW_CHECK_SIZE(PriestBossPhase, 0x4c);

} // namespace uking::ai
