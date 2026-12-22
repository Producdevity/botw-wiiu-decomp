// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class RandomChoiceExceptOnFlag : public ksys::act::ai::Query {
  public:
    static RandomChoiceExceptOnFlag* construct(RandomChoiceExceptOnFlag* self, const InitArg* arg);

    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    sead::SafeString mCheckFlag0;
    sead::SafeString mCheckFlag1;
    sead::SafeString mCheckFlag2;
    sead::SafeString mCheckFlag3;
    sead::SafeString mCheckFlag4;
    sead::SafeString mCheckFlag5;
    sead::SafeString mCheckFlag6;
    sead::SafeString mCheckFlag7;
    sead::SafeString mCheckFlag8;
    sead::SafeString mCheckFlag9;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag0, 0x10);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag1, 0x18);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag2, 0x20);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag3, 0x28);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag4, 0x30);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag5, 0x38);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag6, 0x40);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag7, 0x48);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag8, 0x50);
        BOTW_CHECK_OFFSET(RandomChoiceExceptOnFlag, mCheckFlag9, 0x58);
    }
};
BOTW_CHECK_SIZE(RandomChoiceExceptOnFlag, 0x60);

} // namespace uking::query
