// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class HasCookResultInPorch : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCount{};
    sead::SafeString mPorchItemName;
    sead::SafeString mCookEffectType;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HasCookResultInPorch, mCount, 0x10);
        BOTW_CHECK_OFFSET(HasCookResultInPorch, mPorchItemName, 0x14);
        BOTW_CHECK_OFFSET(HasCookResultInPorch, mCookEffectType, 0x1c);
    }
};
BOTW_CHECK_SIZE(HasCookResultInPorch, 0x24);

} // namespace uking::query
