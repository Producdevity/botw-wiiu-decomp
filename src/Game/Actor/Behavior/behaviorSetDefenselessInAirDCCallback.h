// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetDefenselessInAirDCCallback : public ksys::act::ai::Behavior {
  public:
    static void destroy(SetDefenselessInAirDCCallback* self, u32 flags);
    void calc();

  protected:
    gptr<const be<s32>> mPriorityParam;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetDefenselessInAirDCCallback, mPriorityParam, 0x14);
    }
};
BOTW_CHECK_SIZE(SetDefenselessInAirDCCallback, 0x18);

} // namespace uking::behavior
