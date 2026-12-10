// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class XLinkCreateForSandworm : public ksys::act::ai::Behavior {
  public:
    static void destroy(XLinkCreateForSandworm* self, u32 flags);
    void calc();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x34);
    be<s16> mStateA;
    be<s16> mStateB;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mStateA, 0x48);
        BOTW_CHECK_OFFSET(XLinkCreateForSandworm, mStateB, 0x4a);
    }
};
BOTW_CHECK_SIZE(XLinkCreateForSandworm, 0x4c);

} // namespace uking::behavior
