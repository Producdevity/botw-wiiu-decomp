// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckEatActor : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mActorName;
    gptr<sead::SafeString> mPrevEatActorName{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckEatActor, mActorName, 0x10);
        BOTW_CHECK_OFFSET(CheckEatActor, mPrevEatActorName, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckEatActor, 0x1C);

} // namespace uking::query
