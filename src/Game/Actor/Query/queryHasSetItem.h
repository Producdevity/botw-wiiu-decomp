// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class HasSetItem : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCount{};
    sead::SafeString mItemName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HasSetItem, mCount, 0x10);
        BOTW_CHECK_OFFSET(HasSetItem, mItemName, 0x14);
    }
};
BOTW_CHECK_SIZE(HasSetItem, 0x1c);

} // namespace uking::query
