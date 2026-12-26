// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CutGrass : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<f32>> mCutRange_s;
    gptr<const be<f32>> mIntensity_s;
    gptr<const be<bool>> mIsCallEffect_s;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CutGrass, mCutRange_s, 0x14);
        BOTW_CHECK_OFFSET(CutGrass, mIntensity_s, 0x18);
        BOTW_CHECK_OFFSET(CutGrass, mIsCallEffect_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(CutGrass, 0x20);

} // namespace uking::behavior
