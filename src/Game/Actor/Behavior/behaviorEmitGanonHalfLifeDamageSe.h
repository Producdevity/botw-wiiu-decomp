// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EmitGanonHalfLifeDamageSe : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    u8 mIsBelowHalfLife;
    BOTW_PAD(0x15, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EmitGanonHalfLifeDamageSe, mIsBelowHalfLife, 0x14);
    }
};
BOTW_CHECK_SIZE(EmitGanonHalfLifeDamageSe, 0x18);

} // namespace uking::behavior
