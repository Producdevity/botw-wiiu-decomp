// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAnimalSupportNormalCalc : public ksys::act::ai::Behavior {
  public:
    void leave();
};
BOTW_CHECK_SIZE(SetAnimalSupportNormalCalc, 0x14);

} // namespace uking::behavior
