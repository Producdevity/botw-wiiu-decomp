// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class UnderSelectedReactionNoAction : public ksys::act::ai::Behavior {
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

    static void destroy(UnderSelectedReactionNoAction* self, u32 flags);
    bool init_();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<s32>> mReactionID;
    DamageCallback mCallback;
    be<s32> mResolvedReaction;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(UnderSelectedReactionNoAction, mReactionID, 0x18);
        BOTW_CHECK_OFFSET(UnderSelectedReactionNoAction, mCallback, 0x1c);
        BOTW_CHECK_OFFSET(UnderSelectedReactionNoAction, mResolvedReaction, 0x30);
    }
};
BOTW_CHECK_SIZE(UnderSelectedReactionNoAction, 0x34);

} // namespace uking::behavior
