// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class EnemyKeepAnimeDriven : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    sead::SafeString mASName;
    u8 mIsActive;
    BOTW_PAD(0x1d, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyKeepAnimeDriven, mASName, 0x14);
        BOTW_CHECK_OFFSET(EnemyKeepAnimeDriven, mIsActive, 0x1c);
    }
};
BOTW_CHECK_SIZE(EnemyKeepAnimeDriven, 0x20);

} // namespace uking::behavior
