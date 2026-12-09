// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokGoalTimerRootAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mGoalCountLimit_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mGoalCountLimit_m, 0x20);
    }
};
BOTW_CHECK_SIZE(KorokGoalTimerRootAI, 0x24);

} // namespace uking::ai
