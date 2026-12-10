// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SwarmPatternDisc : public ksys::act::ai::Behavior {
  public:
    static void destroy(SwarmPatternDisc* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x14);
    gptr<const be<f32>> mRadius;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwarmPatternDisc, mRadius, 0x28); }
};
BOTW_CHECK_SIZE(SwarmPatternDisc, 0x2c);

} // namespace uking::behavior
