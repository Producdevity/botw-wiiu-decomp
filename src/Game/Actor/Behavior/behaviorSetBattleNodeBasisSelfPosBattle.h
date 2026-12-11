// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetBattleNodeBasisSelfPosBattle : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<u32>> mModeParam;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetBattleNodeBasisSelfPosBattle, mModeParam, 0x14);
    }
};
BOTW_CHECK_SIZE(SetBattleNodeBasisSelfPosBattle, 0x18);

} // namespace uking::behavior
