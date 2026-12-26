// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetThroughArrow : public ksys::act::ai::Behavior {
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

    static void destroy(SetThroughArrow* self, u32 flags);
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x04);
    DamageCallback mCallback;
    u8 mThroughArrowNode[0x14];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetThroughArrow, mCallback, 0x18);
        BOTW_CHECK_OFFSET(SetThroughArrow, mThroughArrowNode, 0x2c);
    }
};
BOTW_CHECK_SIZE(SetThroughArrow, 0x40);

} // namespace uking::behavior
