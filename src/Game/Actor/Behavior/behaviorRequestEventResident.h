// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class RequestEventResident : public ksys::act::ai::Behavior {
  public:
    static void destroy(RequestEventResident* self, u32 flags);
    void enter();
    void leave();

  protected:
    sead::SafeString mEventName;
    sead::SafeString mEntryPointName;
    be<u32> mEventHandle;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RequestEventResident, mEventName, 0x14);
        BOTW_CHECK_OFFSET(RequestEventResident, mEntryPointName, 0x1c);
        BOTW_CHECK_OFFSET(RequestEventResident, mEventHandle, 0x24);
    }
};

} // namespace uking::behavior
