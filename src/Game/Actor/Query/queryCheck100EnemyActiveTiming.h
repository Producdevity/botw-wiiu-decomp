// Verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class Check100EnemyActiveTiming : public ksys::act::ai::Query {
  public:
  public:
    s32 doQuery();
};
BOTW_CHECK_SIZE(Check100EnemyActiveTiming, 0x10);

} // namespace uking::query
