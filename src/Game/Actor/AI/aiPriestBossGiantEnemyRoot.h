// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantEnemyRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossGiantEnemyRoot* construct(PriestBossGiantEnemyRoot* self, const InitArg* arg);
    bool handleMessage_(const ksys::Message& message);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x14c]{};
    gptr<const be<s32>> mInvalidateIronBallDamageFrame_s{};
    gptr<be<bool>> mPriestBossDownSideASPlaying_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    BOTW_PAD(0x178, 0x74);
    u8 mField1ec[0x4c]{};
    u8 mField238[0x4]{};
    BOTW_PAD(0x23c, 0x20);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mInvalidateIronBallDamageFrame_s, 0x16c);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mPriestBossDownSideASPlaying_a, 0x170);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mPriestBossMetaAIUnit_a, 0x174);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mField1ec, 0x1ec);
        BOTW_CHECK_OFFSET(PriestBossGiantEnemyRoot, mField238, 0x238);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantEnemyRoot, 0x25c);

} // namespace uking::ai
