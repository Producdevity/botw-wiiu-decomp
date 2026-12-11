// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SyncBodyASAndAnimalUnitAS : public ksys::act::ai::Behavior {
  public:
    struct SyncCallback {
        be<u32> mData;
        BOTW_PAD(0x04, 0x04);
        gptr<void> mOwner;
#if BOTW_GUEST_LAYOUT
        gptr<const void> mVtable;
#endif
    };
    BOTW_CHECK_SIZE(SyncCallback, 0x10);
    BOTW_CHECK_OFFSET(SyncCallback, mOwner, 0x08);
    BOTW_CHECK_OFFSET(SyncCallback, mVtable, 0x0c);

    static void destroy(SyncBodyASAndAnimalUnitAS* self, u32 flags);
    void enter();
    void leave();
    void loadParams();

  protected:
    union {
        be<u32> mSyncData;
        SyncCallback mCallback;
    };
    BOTW_PAD(0x24, 0x10);
    be<s32> mState;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SyncBodyASAndAnimalUnitAS, mSyncData, 0x14);
        BOTW_CHECK_OFFSET(SyncBodyASAndAnimalUnitAS, mCallback, 0x14);
        BOTW_CHECK_OFFSET(SyncBodyASAndAnimalUnitAS, mState, 0x34);
    }
};
BOTW_CHECK_SIZE(SyncBodyASAndAnimalUnitAS, 0x38);

} // namespace uking::behavior
