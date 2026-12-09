// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"
#include "prim/seadSafeString.h"

namespace uking::query {

class CheckExistActor : public ksys::act::ai::Query {
  public:
    void loadParams();
    void loadParams(const evfl::QueryArg& arg);

  protected:
    gptr<be<bool>> mIsCheckEquipStand{};
    gptr<be<bool>> mIsCheckLife{};
    sead::SafeString mActorName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CheckExistActor, mIsCheckEquipStand, 0x10);
        BOTW_CHECK_OFFSET(CheckExistActor, mIsCheckLife, 0x14);
        BOTW_CHECK_OFFSET(CheckExistActor, mActorName, 0x18);
    }
};
BOTW_CHECK_SIZE(CheckExistActor, 0x20);

} // namespace uking::query
