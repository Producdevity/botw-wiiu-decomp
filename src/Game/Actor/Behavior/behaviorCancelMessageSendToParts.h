// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CancelMessageSendToParts : public ksys::act::ai::Behavior {
  public:
    static CancelMessageSendToParts* construct(CancelMessageSendToParts* self, const InitArg* arg);
    static void destroy(CancelMessageSendToParts* self, u32 flags);

  protected:
    BOTW_PAD(0x14, 0x24);
    u8 mTargetHandle[0x0c];
    BOTW_PAD(0x44, 0x04);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CancelMessageSendToParts, mTargetHandle, 0x38);
    }
};
BOTW_CHECK_SIZE(CancelMessageSendToParts, 0x48);

} // namespace uking::behavior
