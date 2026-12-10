// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OffOcculutionCulling : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();
    void leave();
};
BOTW_CHECK_SIZE(OffOcculutionCulling, 0x14);

} // namespace uking::behavior
