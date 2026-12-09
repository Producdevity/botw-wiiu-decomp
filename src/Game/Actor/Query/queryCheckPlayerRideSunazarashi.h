// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckPlayerRideSunazarashi : public ksys::act::ai::Query {
  public:
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mSunazarashiType{};
    sead::SafeString mSunazarashiName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckPlayerRideSunazarashi, mSunazarashiType, 0x10);
        BOTW_CHECK_OFFSET(CheckPlayerRideSunazarashi, mSunazarashiName, 0x14);
    }
};
BOTW_CHECK_SIZE(CheckPlayerRideSunazarashi, 0x1c);

} // namespace uking::query
