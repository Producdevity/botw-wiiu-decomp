// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIgnoreReboundDCCallback : public ksys::act::ai::Behavior {
  public:
    struct DamageCallback {
        be<u32> mNode;
        BOTW_PAD(0x04, 0x04);
        gptr<void> mOwner;
        BOTW_PAD(0x0c, 0x04);
#if BOTW_GUEST_LAYOUT
        gptr<const void> mVtable;
#endif
    };
    BOTW_CHECK_SIZE(DamageCallback, 0x14);
    BOTW_CHECK_OFFSET(DamageCallback, mOwner, 0x08);
    BOTW_CHECK_OFFSET(DamageCallback, mVtable, 0x10);

    static void destroy(SetIgnoreReboundDCCallback* self, u32 flags);
    void leave();

  protected:
    BOTW_PAD(0x14, 0x0c);
    union {
        be<u32> mCallbackNode;
        DamageCallback mCallback;
    };

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetIgnoreReboundDCCallback, mCallbackNode, 0x20);
        BOTW_CHECK_OFFSET(SetIgnoreReboundDCCallback, mCallback, 0x20);
    }
};
BOTW_CHECK_SIZE(SetIgnoreReboundDCCallback, 0x34);

} // namespace uking::behavior
