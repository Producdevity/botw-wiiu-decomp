// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class SwarmPatternMovingSphere : public ksys::act::ai::Behavior {
  public:
    static SwarmPatternMovingSphere* construct(SwarmPatternMovingSphere* self, const InitArg* arg);
    static void destroy(SwarmPatternMovingSphere* self, u32 flags);
    void calc();

  protected:
    BOTW_PAD(0x14, 0x10);
    gptr<const be<s32>> mCount_s{};
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mSpeed_s{};
    be<f32> mTimer{};
    BOTW_PAD(0x34, 0x08);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mCount_s, 0x24);
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mRadius_s, 0x28);
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(SwarmPatternMovingSphere, 0x3c);

} // namespace uking::behavior
