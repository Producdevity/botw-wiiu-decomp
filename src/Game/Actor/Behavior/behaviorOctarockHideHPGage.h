// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OctarockHideHPGage : public ksys::act::ai::Behavior {
  public:
    void calc();
};
BOTW_CHECK_SIZE(OctarockHideHPGage, 0x14);

} // namespace uking::behavior
