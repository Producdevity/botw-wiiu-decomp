// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SwarmPatternCross : public ksys::act::ai::Behavior {
  public:
    static void destroy(SwarmPatternCross* self, u32 flags);
    void enter();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x14);
    gptr<const be<f32>> mWidth;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwarmPatternCross, mWidth, 0x28); }
};
BOTW_CHECK_SIZE(SwarmPatternCross, 0x2c);

} // namespace uking::behavior
