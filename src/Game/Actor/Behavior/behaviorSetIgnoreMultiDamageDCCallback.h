// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIgnoreMultiDamageDCCallback : public ksys::act::ai::Behavior {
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

    static void destroy(SetIgnoreMultiDamageDCCallback* self, u32 flags);
    bool init_(void* heap);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    DamageCallback mCallback;
    u8 mEnableMask;
    BOTW_PAD(0x2d, 3);
    gptr<const u8> mEnableCritical;
    gptr<const u8> mEnableSmallHit;
    gptr<const u8> mEnableMiddleHit;
    gptr<const u8> mEnableLargeHit;
    gptr<const u8> mEnableBlowOff;
    gptr<const u8> mEnableGust;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetIgnoreMultiDamageDCCallback, mCallback, 0x18);
    }
};
BOTW_CHECK_SIZE(SetIgnoreMultiDamageDCCallback, 0x48);

} // namespace uking::behavior
