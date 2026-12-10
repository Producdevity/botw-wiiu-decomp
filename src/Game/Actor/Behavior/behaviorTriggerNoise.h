// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TriggerNoise : public ksys::act::ai::Behavior {
  public:
    static void destroy(TriggerNoise* self, u32 flags);
    void enter();
    void calc();

  protected:
    BOTW_PAD(0x14, 0x98);
    u8 mIsFirstFrame;
    u8 mHasTriggered;
    BOTW_PAD(0xae, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TriggerNoise, mIsFirstFrame, 0xac);
        BOTW_CHECK_OFFSET(TriggerNoise, mHasTriggered, 0xad);
    }
};
BOTW_CHECK_SIZE(TriggerNoise, 0xb0);

} // namespace uking::behavior
