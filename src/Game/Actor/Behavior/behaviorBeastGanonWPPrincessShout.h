// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonWPPrincessShout : public ksys::act::ai::Behavior {
  public:
    static BeastGanonWPPrincessShout* construct(BeastGanonWPPrincessShout* self,
                                                const InitArg* arg);
    static void destroy(BeastGanonWPPrincessShout* self, u32 flags);
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x14, 0x28);
    gptr<gptr<void>> mAtvUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeastGanonWPPrincessShout, mAtvUnitHolder, 0x3c);
    }
};
BOTW_CHECK_SIZE(BeastGanonWPPrincessShout, 0x40);

} // namespace uking::behavior
