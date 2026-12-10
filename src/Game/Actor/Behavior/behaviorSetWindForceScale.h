// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetWindForceScale : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    gptr<const be<f32>> mWindScaleParam;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SetWindForceScale, mWindScaleParam, 0x14); }
};
BOTW_CHECK_SIZE(SetWindForceScale, 0x18);

} // namespace uking::behavior
