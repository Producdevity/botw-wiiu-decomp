// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CastleBarrierCollisionSpecify : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);

  protected:
    BOTW_PAD(0x14, 0x08);
    be<s16> mCallbackSlot;
    be<s16> mCallbackState;
    gptr<const void> mCallbackFn;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CastleBarrierCollisionSpecify, mCallbackSlot, 0x1c);
        BOTW_CHECK_OFFSET(CastleBarrierCollisionSpecify, mCallbackState, 0x1e);
        BOTW_CHECK_OFFSET(CastleBarrierCollisionSpecify, mCallbackFn, 0x20);
    }
};
BOTW_CHECK_SIZE(CastleBarrierCollisionSpecify, 0x24);

} // namespace uking::behavior
