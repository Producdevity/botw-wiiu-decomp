// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetNoWeakHitReactionDCCallBack : public ksys::act::ai::Behavior {
  public:
    struct DamageCallback {
        BOTW_PAD(0x00, 0x08);
        gptr<void> mOwner;
        BOTW_PAD(0x0c, 0x04);
#if BOTW_GUEST_LAYOUT
        gptr<const void> mVtable;
#endif
    };
    BOTW_CHECK_SIZE(DamageCallback, 0x14);
    BOTW_CHECK_OFFSET(DamageCallback, mOwner, 0x08);
    BOTW_CHECK_OFFSET(DamageCallback, mVtable, 0x10);

    static void destroy(SetNoWeakHitReactionDCCallBack* self, u32 flags);

  protected:
    BOTW_PAD(0x14, 0x04);
    DamageCallback mCallback;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetNoWeakHitReactionDCCallBack, mCallback, 0x18);
    }
};
BOTW_CHECK_SIZE(SetNoWeakHitReactionDCCallBack, 0x2c);

} // namespace uking::behavior
