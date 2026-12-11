// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckPlayerDeadCause : public ksys::act::ai::Query {
  public:
    s32 doQuery();
};
BOTW_CHECK_SIZE(CheckPlayerDeadCause, 0x10);

} // namespace uking::query
