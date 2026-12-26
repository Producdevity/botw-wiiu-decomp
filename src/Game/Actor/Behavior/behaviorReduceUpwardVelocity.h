// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ReduceUpwardVelocity : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<f32>> mImpulseScale_s;
    gptr<const be<f32>> mMinDownImpulse_s;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReduceUpwardVelocity, mImpulseScale_s, 0x14);
        BOTW_CHECK_OFFSET(ReduceUpwardVelocity, mMinDownImpulse_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ReduceUpwardVelocity, 0x1c);

} // namespace uking::behavior
