// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LowCeilingController : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void enter();
    void leave();
};
BOTW_CHECK_SIZE(LowCeilingController, 0x14);

} // namespace uking::behavior
