// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

class HorseTerrorBehavior : public TerrorBehavior {
  public:
    static void destroy(HorseTerrorBehavior* self, u32 flags);
    void calc();
    bool updateForPreDelete();

  protected:
    gptr<const be<s32>> mParamD8;
    gptr<const be<s32>> mParamDC;
    gptr<const be<s32>> mParamE0;
    gptr<const be<s32>> mParamE4;
    gptr<const be<f32>> mParamE8;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseTerrorBehavior, mParamD8, 0xd8);
        BOTW_CHECK_OFFSET(HorseTerrorBehavior, mParamDC, 0xdc);
        BOTW_CHECK_OFFSET(HorseTerrorBehavior, mParamE0, 0xe0);
        BOTW_CHECK_OFFSET(HorseTerrorBehavior, mParamE4, 0xe4);
        BOTW_CHECK_OFFSET(HorseTerrorBehavior, mParamE8, 0xe8);
    }
};
BOTW_CHECK_SIZE(HorseTerrorBehavior, 0xec);

} // namespace uking::behavior
