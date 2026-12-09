// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckDistanceForWarp : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mWarpDestMapName;
    sead::SafeString mWarpDestPosName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckDistanceForWarp, mWarpDestMapName, 0x10);
        BOTW_CHECK_OFFSET(CheckDistanceForWarp, mWarpDestPosName, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckDistanceForWarp, 0x20);

} // namespace uking::query
