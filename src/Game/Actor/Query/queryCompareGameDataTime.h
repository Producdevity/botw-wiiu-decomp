// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CompareGameDataTime : public ksys::act::ai::Query {
  public:
    static CompareGameDataTime* construct(CompareGameDataTime* self, const InitArg* arg);
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mGameDataIntMinA;
    sead::SafeString mGameDataIntSecA;
    sead::SafeString mGameDataIntMilliA;
    sead::SafeString mGameDataIntMinB;
    sead::SafeString mGameDataIntSecB;
    sead::SafeString mGameDataIntMilliB;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntMinA, 0x10);
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntSecA, 0x18);
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntMilliA, 0x20);
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntMinB, 0x28);
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntSecB, 0x30);
        BOTW_CHECK_OFFSET(CompareGameDataTime, mGameDataIntMilliB, 0x38);
    }
};
BOTW_CHECK_SIZE(CompareGameDataTime, 0x40);

} // namespace uking::query
