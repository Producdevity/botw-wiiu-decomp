// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SwarmPatternDoubleRing : public ksys::act::ai::Behavior {
  public:
    static void destroy(SwarmPatternDoubleRing* self, u32 flags);
    void enter();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x14);
    gptr<const be<f32>> mRadius;
    gptr<const be<f32>> mCenterOffsetHalf;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmPatternDoubleRing, mRadius, 0x28);
        BOTW_CHECK_OFFSET(SwarmPatternDoubleRing, mCenterOffsetHalf, 0x2c);
    }
};
BOTW_CHECK_SIZE(SwarmPatternDoubleRing, 0x30);

} // namespace uking::behavior
