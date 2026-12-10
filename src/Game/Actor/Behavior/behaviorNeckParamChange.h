// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckParamChange : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x28);
    be<u32> mSavedParam;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NeckParamChange, mSavedParam, 0x3c); }
};
BOTW_CHECK_SIZE(NeckParamChange, 0x40);

} // namespace uking::behavior
