// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckPlayerWeaponFired : public ksys::act::ai::Query {
  public:
    s32 doQuery();
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<s32>> mCheckFireType{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CheckPlayerWeaponFired, mCheckFireType, 0x10); }
};
BOTW_CHECK_SIZE(CheckPlayerWeaponFired, 0x14);

} // namespace uking::query
