// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EnemyNoticeMasqueradeFlagSetter : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<s32>> mTiming;
    gptr<const u8> mFlagValue;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNoticeMasqueradeFlagSetter, mTiming, 0x14);
        BOTW_CHECK_OFFSET(EnemyNoticeMasqueradeFlagSetter, mFlagValue, 0x18);
    }
};
BOTW_CHECK_SIZE(EnemyNoticeMasqueradeFlagSetter, 0x1c);

} // namespace uking::behavior
