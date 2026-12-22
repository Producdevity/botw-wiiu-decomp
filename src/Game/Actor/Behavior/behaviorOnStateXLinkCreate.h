// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class OnStateXLinkCreate : public ksys::act::ai::Behavior {
  public:
    static OnStateXLinkCreate* construct(OnStateXLinkCreate* self, const InitArg* arg);

    void enter();

  protected:
    BOTW_PAD(0x14, 0x08);
    sead::SafeString mKeyName;
    BOTW_PAD(0x24, 0x08);
    u8 mHandle[0x0c];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnStateXLinkCreate, mKeyName, 0x1c);
        BOTW_CHECK_OFFSET(OnStateXLinkCreate, mHandle, 0x2c);
    }
};
BOTW_CHECK_SIZE(OnStateXLinkCreate, 0x38);

} // namespace uking::behavior
