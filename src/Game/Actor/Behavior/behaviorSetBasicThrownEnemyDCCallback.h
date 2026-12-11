// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetBasicThrownEnemyDCCallback : public ksys::act::ai::Behavior {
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

    static void destroy(SetBasicThrownEnemyDCCallback* self, u32 flags);
    void enter();
    void leave();

  protected:
    union {
        be<u32> mCallbackA;
        DamageCallback mCbA;
    };
    union {
        be<u32> mCallbackB;
        DamageCallback mCbB;
    };
    union {
        be<u32> mCallbackC;
        DamageCallback mCbC;
    };

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackA, 0x14);
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackB, 0x28);
        BOTW_CHECK_OFFSET(SetBasicThrownEnemyDCCallback, mCallbackC, 0x3c);
    }
};
BOTW_CHECK_SIZE(SetBasicThrownEnemyDCCallback, 0x50);

} // namespace uking::behavior
