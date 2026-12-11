// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class KeyInputCheck : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mValidInput{};
    be<u32> mButtonMask{};
    be<u32> mInputType{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeyInputCheck, mValidInput, 0x10);
        BOTW_CHECK_OFFSET(KeyInputCheck, mButtonMask, 0x14);
        BOTW_CHECK_OFFSET(KeyInputCheck, mInputType, 0x18);
    }
};
BOTW_CHECK_SIZE(KeyInputCheck, 0x1c);

} // namespace uking::query
