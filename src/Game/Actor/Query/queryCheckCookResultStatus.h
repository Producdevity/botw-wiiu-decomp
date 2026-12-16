// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckCookResultStatus : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCheckType{};
    gptr<void> mCurrentCookResultHolder{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckCookResultStatus, mCheckType, 0x10);
        BOTW_CHECK_OFFSET(CheckCookResultStatus, mCurrentCookResultHolder, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckCookResultStatus, 0x18);

} // namespace uking::query
