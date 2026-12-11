// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckGetDemoTypeFromArg : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<bool>> mUseLastTryGetItemName{};
    sead::SafeString mCheckTargetActorName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckGetDemoTypeFromArg, mUseLastTryGetItemName, 0x10);
        BOTW_CHECK_OFFSET(CheckGetDemoTypeFromArg, mCheckTargetActorName, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckGetDemoTypeFromArg, 0x1c);

} // namespace uking::query
