// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class IsSoldOut : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mTableName;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(IsSoldOut, mTableName, 0x10); }
};
BOTW_CHECK_SIZE(IsSoldOut, 0x18);

} // namespace uking::query
