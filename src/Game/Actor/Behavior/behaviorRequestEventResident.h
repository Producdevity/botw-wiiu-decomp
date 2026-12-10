// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class RequestEventResident : public ksys::act::ai::Behavior {
  public:
    void leave();

  protected:
    BOTW_PAD(0x14, 0x10);
    be<u32> mEventHandle;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RequestEventResident, mEventHandle, 0x24); }
};

} // namespace uking::behavior
