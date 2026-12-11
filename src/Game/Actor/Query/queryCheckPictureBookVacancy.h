// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckPictureBookVacancy : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mVacancyNum{};
    sead::SafeString mCategory;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckPictureBookVacancy, mVacancyNum, 0x10);
        BOTW_CHECK_OFFSET(CheckPictureBookVacancy, mCategory, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckPictureBookVacancy, 0x1c);

} // namespace uking::query
