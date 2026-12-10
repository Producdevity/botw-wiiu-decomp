// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GuardFrontBarrier : public ksys::act::ai::Behavior {
  public:
    static void destroy(GuardFrontBarrier* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x28);
    sead::SafeString mTgtName;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GuardFrontBarrier, mTgtName, 0x3c); }
};
BOTW_CHECK_SIZE(GuardFrontBarrier, 0x44);

} // namespace uking::behavior
