// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayASWithBurnState : public ksys::act::ai::Behavior {
  public:
    static PlayASWithBurnState* construct(PlayASWithBurnState* self, const InitArg* arg);
    void enter();
    void calc();
};
BOTW_CHECK_SIZE(PlayASWithBurnState, 0x14);

} // namespace uking::behavior
