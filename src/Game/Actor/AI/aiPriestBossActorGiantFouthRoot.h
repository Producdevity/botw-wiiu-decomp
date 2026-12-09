// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossActorGiantFouthRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x80]{};
    gptr<const be<f32>> mStompDistance_s{};
    gptr<const be<f32>> mStompInAreaTimer_s{};
    gptr<const be<bool>> mStompAction_s{};
    gptr<const be<bool>> mStompAlwaysChange_s{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorGiantFouthRoot, mStompDistance_s, 0xa0);
        BOTW_CHECK_OFFSET(PriestBossActorGiantFouthRoot, mStompInAreaTimer_s, 0xa4);
        BOTW_CHECK_OFFSET(PriestBossActorGiantFouthRoot, mStompAction_s, 0xa8);
        BOTW_CHECK_OFFSET(PriestBossActorGiantFouthRoot, mStompAlwaysChange_s, 0xac);
        BOTW_CHECK_OFFSET(PriestBossActorGiantFouthRoot, mPriestBossMetaAIUnit_a, 0xb0);
    }
};
BOTW_CHECK_SIZE(PriestBossActorGiantFouthRoot, 0xb4);

} // namespace uking::ai
