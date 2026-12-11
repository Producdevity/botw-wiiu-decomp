// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class FootstepReactionChanger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();
    void loadParams();

  protected:
    gptr<const be<s32>> mChangeDuration;
    sead::SafeString mReactionType;
    sead::SafeString mScaleType;
    be<s32> mReactionEnum;
    be<s32> mScaleEnum;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FootstepReactionChanger, mChangeDuration, 0x14);
        BOTW_CHECK_OFFSET(FootstepReactionChanger, mReactionType, 0x18);
        BOTW_CHECK_OFFSET(FootstepReactionChanger, mScaleType, 0x20);
        BOTW_CHECK_OFFSET(FootstepReactionChanger, mReactionEnum, 0x28);
        BOTW_CHECK_OFFSET(FootstepReactionChanger, mScaleEnum, 0x2c);
    }
};
BOTW_CHECK_SIZE(FootstepReactionChanger, 0x30);

} // namespace uking::behavior
