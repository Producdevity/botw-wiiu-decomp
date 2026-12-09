// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossActorCloneRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x30]{};
    sead::SafeString mDisappearXLinkEventKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorCloneRoot, mDisappearXLinkEventKey_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PriestBossActorCloneRoot, 0x58);

} // namespace uking::ai
