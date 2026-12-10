// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class IsOffLinkTag : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mSignalType{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(IsOffLinkTag, mSignalType, 0x10); }
};
BOTW_CHECK_SIZE(IsOffLinkTag, 0x14);

} // namespace uking::query
