// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckStarter : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mActorName;
    sead::SafeString mUniqueName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckStarter, mActorName, 0x10);
        BOTW_CHECK_OFFSET(CheckStarter, mUniqueName, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckStarter, 0x20);

} // namespace uking::query
