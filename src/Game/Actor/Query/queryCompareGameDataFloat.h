// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CompareGameDataFloat : public ksys::act::ai::Query {
  public:
    static CompareGameDataFloat* construct(CompareGameDataFloat* self, const InitArg* arg);
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mGameDataFloatName_A;
    sead::SafeString mOperator;
    sead::SafeString mGameDataFloatName_B;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CompareGameDataFloat, mGameDataFloatName_A, 0x10);
        BOTW_CHECK_OFFSET(CompareGameDataFloat, mOperator, 0x18);
        BOTW_CHECK_OFFSET(CompareGameDataFloat, mGameDataFloatName_B, 0x20);
    }
};
BOTW_CHECK_SIZE(CompareGameDataFloat, 0x28);

} // namespace uking::query
