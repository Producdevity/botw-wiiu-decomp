// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAcceptOnlyBombDCCallback : public ksys::act::ai::Behavior {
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

    static void destroy(SetAcceptOnlyBombDCCallback* self, u32 flags);
    void enter();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const u8> mAcceptBombParam;
    gptr<const u8> mAcceptRemoteBombParam;
    DamageCallback mCallback;
    u8 mAcceptBomb;
    u8 mAcceptRemoteBomb;
    BOTW_PAD(0x36, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptBombParam, 0x18);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptRemoteBombParam, 0x1c);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mCallback, 0x20);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptBomb, 0x34);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptRemoteBomb, 0x35);
    }
};
BOTW_CHECK_SIZE(SetAcceptOnlyBombDCCallback, 0x38);

} // namespace uking::behavior
