// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SiteBossSetFlinchFlag : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();
};
BOTW_CHECK_SIZE(SiteBossSetFlinchFlag, 0x14);

} // namespace uking::behavior
