// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckDownloadItemNum : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCheckNum{};
    gptr<be<bool>> mIsUnityCheckBomb{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckDownloadItemNum, mCheckNum, 0x10);
        BOTW_CHECK_OFFSET(CheckDownloadItemNum, mIsUnityCheckBomb, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckDownloadItemNum, 0x18);

} // namespace uking::query
