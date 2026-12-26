// Verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckHorseDeadCause : public ksys::act::ai::Query {
  public:
  public:
    s32 doQuery();
};
BOTW_CHECK_SIZE(CheckHorseDeadCause, 0x10);

} // namespace uking::query
