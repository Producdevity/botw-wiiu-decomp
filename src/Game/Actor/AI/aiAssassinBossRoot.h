// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x194]{};
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<s32>> mBattleAvoidNum_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossRoot, mIronBallNum_s, 0x1b4);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mBattleAvoidNum_s, 0x1b8);
    }
};
BOTW_CHECK_SIZE(AssassinBossRoot, 0x1bc);

} // namespace uking::ai
