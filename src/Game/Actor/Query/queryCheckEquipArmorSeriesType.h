// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckEquipArmorSeriesType : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<bool>> mCheckHead{};
    gptr<be<bool>> mCheckUpper{};
    gptr<be<bool>> mCheckLower{};
    sead::SafeString mCheckType;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckEquipArmorSeriesType, mCheckHead, 0x10);
        BOTW_CHECK_OFFSET(CheckEquipArmorSeriesType, mCheckUpper, 0x14);
        BOTW_CHECK_OFFSET(CheckEquipArmorSeriesType, mCheckLower, 0x18);
        BOTW_CHECK_OFFSET(CheckEquipArmorSeriesType, mCheckType, 0x1C);
    }
};
BOTW_CHECK_SIZE(CheckEquipArmorSeriesType, 0x24);

} // namespace uking::query
