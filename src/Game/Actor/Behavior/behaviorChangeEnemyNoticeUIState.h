// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeEnemyNoticeUIState : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    gptr<const be<s32>> mStateParam;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ChangeEnemyNoticeUIState, mStateParam, 0x14); }
};
BOTW_CHECK_SIZE(ChangeEnemyNoticeUIState, 0x18);

} // namespace uking::behavior
