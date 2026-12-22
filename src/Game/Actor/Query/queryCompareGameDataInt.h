// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CompareGameDataInt : public ksys::act::ai::Query {
  public:
    static CompareGameDataInt* construct(CompareGameDataInt* self, const InitArg* arg);
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mGameDataIntName_A;
    sead::SafeString mOperator;
    sead::SafeString mGameDataIntName_B;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CompareGameDataInt, mGameDataIntName_A, 0x10);
        BOTW_CHECK_OFFSET(CompareGameDataInt, mOperator, 0x18);
        BOTW_CHECK_OFFSET(CompareGameDataInt, mGameDataIntName_B, 0x20);
    }
};
BOTW_CHECK_SIZE(CompareGameDataInt, 0x28);

} // namespace uking::query
