// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CanCreateMakeItemList : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mShopType{};
    gptr<be<bool>> mIncludePorchMainMat{};
    gptr<be<bool>> mIncludePorchSubMat{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CanCreateMakeItemList, mShopType, 0x10);
        BOTW_CHECK_OFFSET(CanCreateMakeItemList, mIncludePorchMainMat, 0x14);
        BOTW_CHECK_OFFSET(CanCreateMakeItemList, mIncludePorchSubMat, 0x18);
    }
};
BOTW_CHECK_SIZE(CanCreateMakeItemList, 0x1C);

} // namespace uking::query
