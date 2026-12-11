// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class ComparePlayerFireResistantLevel : public ksys::act::ai::Query {
  public:
    s32 doQuery();
};
BOTW_CHECK_SIZE(ComparePlayerFireResistantLevel, 0x10);

} // namespace uking::query
