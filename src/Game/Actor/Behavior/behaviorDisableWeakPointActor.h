// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class DisableWeakPointActor : public ksys::act::ai::Behavior {
  public:
    static DisableWeakPointActor* construct(DisableWeakPointActor* self, const InitArg* arg);

    void enter();
    void leave();

  protected:
    sead::SafeString mPartName;
    be<u32> mMsgEnter[4];
    be<u32> mMsgLeave[4];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DisableWeakPointActor, mPartName, 0x14);
        BOTW_CHECK_OFFSET(DisableWeakPointActor, mMsgEnter, 0x1c);
        BOTW_CHECK_OFFSET(DisableWeakPointActor, mMsgLeave, 0x2c);
    }
};
BOTW_CHECK_SIZE(DisableWeakPointActor, 0x3c);

} // namespace uking::behavior
