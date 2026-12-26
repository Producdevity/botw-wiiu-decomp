// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckFadeState : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mFadeType{};
    gptr<be<s32>> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckFadeState, mFadeType, 0x10);
        BOTW_CHECK_OFFSET(CheckFadeState, mState, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckFadeState, 0x18);

} // namespace uking::query
