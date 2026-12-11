// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckGameDataFloat : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<f32>> mValue{};
    sead::SafeString mGameDataFloatName;
    sead::SafeString mOperator;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckGameDataFloat, mValue, 0x10);
        BOTW_CHECK_OFFSET(CheckGameDataFloat, mGameDataFloatName, 0x14);
        BOTW_CHECK_OFFSET(CheckGameDataFloat, mOperator, 0x1c);
    }
};
BOTW_CHECK_SIZE(CheckGameDataFloat, 0x24);

} // namespace uking::query
