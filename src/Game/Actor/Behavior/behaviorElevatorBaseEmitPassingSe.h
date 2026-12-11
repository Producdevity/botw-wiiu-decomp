// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ElevatorBaseEmitPassingSe : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    u8 mIsPassing;
    BOTW_PAD(0x15, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ElevatorBaseEmitPassingSe, mIsPassing, 0x14); }
};
BOTW_CHECK_SIZE(ElevatorBaseEmitPassingSe, 0x18);

} // namespace uking::behavior
