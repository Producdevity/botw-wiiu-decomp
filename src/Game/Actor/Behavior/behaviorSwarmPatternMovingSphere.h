// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class SwarmPatternMovingSphere : public ksys::act::ai::Behavior {
  public:
    static SwarmPatternMovingSphere* construct(SwarmPatternMovingSphere* self, const InitArg* arg);
    static void destroy(SwarmPatternMovingSphere* self, u32 flags);

  protected:
    BOTW_PAD(0x14, 0x10);
    sead::Vector3f mCenter;
    sead::Vector3f mVelocity;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mCenter, 0x24);
        BOTW_CHECK_OFFSET(SwarmPatternMovingSphere, mVelocity, 0x30);
    }
};
BOTW_CHECK_SIZE(SwarmPatternMovingSphere, 0x3c);

} // namespace uking::behavior
