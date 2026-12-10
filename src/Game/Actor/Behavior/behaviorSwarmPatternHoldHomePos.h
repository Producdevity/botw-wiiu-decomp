// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SwarmPatternHoldHomePos : public ksys::act::ai::Behavior {
  public:
    static void destroy(SwarmPatternHoldHomePos* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x10);
    gptr<const be<s32>> mRotateType;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwarmPatternHoldHomePos, mRotateType, 0x24); }
};
BOTW_CHECK_SIZE(SwarmPatternHoldHomePos, 0x28);

} // namespace uking::behavior
