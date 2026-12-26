// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SwarmPatternBeeAttack : public ksys::act::ai::Behavior {
  public:
    static void destroy(SwarmPatternBeeAttack* self, u32 flags);
    void calc();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x14);
    gptr<const be<f32>> mDepth;
    gptr<const be<f32>> mWidth;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmPatternBeeAttack, mDepth, 0x28);
        BOTW_CHECK_OFFSET(SwarmPatternBeeAttack, mWidth, 0x2c);
    }
};
BOTW_CHECK_SIZE(SwarmPatternBeeAttack, 0x30);

} // namespace uking::behavior
