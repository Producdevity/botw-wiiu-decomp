// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckDieCnt : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCount{};
    sead::SafeString mActorName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckDieCnt, mCount, 0x10);
        BOTW_CHECK_OFFSET(CheckDieCnt, mActorName, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckDieCnt, 0x1C);

} // namespace uking::query
