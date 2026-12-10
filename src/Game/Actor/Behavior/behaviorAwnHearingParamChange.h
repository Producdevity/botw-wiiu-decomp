// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AwnHearingParamChange : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x08);
    be<u32> mHearingParam;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AwnHearingParamChange, mHearingParam, 0x1c); }
};
BOTW_CHECK_SIZE(AwnHearingParamChange, 0x20);

} // namespace uking::behavior
