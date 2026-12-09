// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantEnemyRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x14c]{};
    gptr<const be<s32>> mInvalidateIronBallDamageFrame_s{};
    gptr<be<bool>> mPriestBossDownSideASPlaying_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mInvalidateIronBallDamageFrame_s, 0x16c);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mPriestBossDownSideASPlaying_a, 0x170);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mPriestBossMetaAIUnit_a, 0x174);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantEnemyRoot, 0x178);

} // namespace uking::ai
