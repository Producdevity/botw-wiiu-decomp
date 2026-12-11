// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckMiniGameTime : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mMinute{};
    gptr<be<s32>> mSecond{};
    gptr<be<s32>> mConditionType{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckMiniGameTime, mMinute, 0x10);
        BOTW_CHECK_OFFSET(CheckMiniGameTime, mSecond, 0x14);
        BOTW_CHECK_OFFSET(CheckMiniGameTime, mConditionType, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckMiniGameTime, 0x1c);

} // namespace uking::query
