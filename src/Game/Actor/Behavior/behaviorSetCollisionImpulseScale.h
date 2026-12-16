// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetCollisionImpulseScale : public ksys::act::ai::Behavior {
  public:
    static SetCollisionImpulseScale* construct(SetCollisionImpulseScale* self, const InitArg* arg);
    void enter();
    void leave();

  protected:
    gptr<const be<f32>> mScaleParam;
    be<f32> mSavedScale;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetCollisionImpulseScale, mScaleParam, 0x14);
        BOTW_CHECK_OFFSET(SetCollisionImpulseScale, mSavedScale, 0x18);
    }
};
BOTW_CHECK_SIZE(SetCollisionImpulseScale, 0x1c);

} // namespace uking::behavior
