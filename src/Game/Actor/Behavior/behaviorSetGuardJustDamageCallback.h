// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetGuardJustDamageCallback : public ksys::act::ai::Behavior {
  public:
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const be<s32>> mDamageParam;
    BOTW_PAD(0x1c, 0x14);
    be<s32> mDamage;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetGuardJustDamageCallback, mDamageParam, 0x18);
        BOTW_CHECK_OFFSET(SetGuardJustDamageCallback, mDamage, 0x30);
    }
};
BOTW_CHECK_SIZE(SetGuardJustDamageCallback, 0x34);

} // namespace uking::behavior
