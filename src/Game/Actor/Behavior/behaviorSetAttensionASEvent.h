// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SetAttensionASEvent : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();

  protected:
    sead::SafeString mEventName;
    u8 mIsTriggered;
    BOTW_PAD(0x1d, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetAttensionASEvent, mEventName, 0x14);
        BOTW_CHECK_OFFSET(SetAttensionASEvent, mIsTriggered, 0x1c);
    }
};
BOTW_CHECK_SIZE(SetAttensionASEvent, 0x20);

} // namespace uking::behavior
