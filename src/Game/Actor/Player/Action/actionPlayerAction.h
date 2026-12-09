// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerAction : public ksys::act::ai::Action {
  public:
    void leave_();
};

} // namespace uking::action
