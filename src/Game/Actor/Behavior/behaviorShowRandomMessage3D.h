// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ShowRandomMessage3D : public ksys::act::ai::Behavior {
  public:
    static void destroy(ShowRandomMessage3D* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0xd0);
    gptr<const be<s32>> mRandomWidth;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ShowRandomMessage3D, mRandomWidth, 0xe4); }
};
BOTW_CHECK_SIZE(ShowRandomMessage3D, 0xe8);

} // namespace uking::behavior
