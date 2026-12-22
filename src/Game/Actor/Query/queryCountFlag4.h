// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CountFlag4 : public ksys::act::ai::Query {
  public:
    static CountFlag4* construct(CountFlag4* self, const InitArg* arg);
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mGameDataFlagNo0;
    sead::SafeString mGameDataFlagNo1;
    sead::SafeString mGameDataFlagNo2;
    sead::SafeString mGameDataFlagNo3;
    sead::SafeString mGameDataFlagNo4;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CountFlag4, mGameDataFlagNo0, 0x10);
        BOTW_CHECK_OFFSET(CountFlag4, mGameDataFlagNo1, 0x18);
        BOTW_CHECK_OFFSET(CountFlag4, mGameDataFlagNo2, 0x20);
        BOTW_CHECK_OFFSET(CountFlag4, mGameDataFlagNo3, 0x28);
        BOTW_CHECK_OFFSET(CountFlag4, mGameDataFlagNo4, 0x30);
    }
};
BOTW_CHECK_SIZE(CountFlag4, 0x38);

} // namespace uking::query
