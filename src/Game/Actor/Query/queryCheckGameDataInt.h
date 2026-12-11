// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckGameDataInt : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mValue{};
    sead::SafeString mGameDataIntName;
    sead::SafeString mOperator;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckGameDataInt, mValue, 0x10);
        BOTW_CHECK_OFFSET(CheckGameDataInt, mGameDataIntName, 0x14);
        BOTW_CHECK_OFFSET(CheckGameDataInt, mOperator, 0x1C);
    }
};
BOTW_CHECK_SIZE(CheckGameDataInt, 0x24);

} // namespace uking::query
