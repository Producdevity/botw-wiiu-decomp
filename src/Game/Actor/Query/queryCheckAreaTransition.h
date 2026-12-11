// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckAreaTransition : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<const be<f32>> mCheckDistFront{};
    gptr<be<s32>> mCurrentAreaNo{};
    gptr<be<s32>> mPostAreaNo{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckAreaTransition, mCheckDistFront, 0x10);
        BOTW_CHECK_OFFSET(CheckAreaTransition, mCurrentAreaNo, 0x14);
        BOTW_CHECK_OFFSET(CheckAreaTransition, mPostAreaNo, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckAreaTransition, 0x1c);

} // namespace uking::query
