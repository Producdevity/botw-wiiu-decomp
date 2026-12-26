// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckTime : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mHour{};
    gptr<be<s32>> mMinute{};
    sead::SafeString mConditionType;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckTime, mHour, 0x10);
        BOTW_CHECK_OFFSET(CheckTime, mMinute, 0x14);
        BOTW_CHECK_OFFSET(CheckTime, mConditionType, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckTime, 0x20);

} // namespace uking::query
