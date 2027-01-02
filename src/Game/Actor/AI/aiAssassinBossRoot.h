// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossRoot : public ksys::act::ai::Ai {
  public:
    static AssassinBossRoot* construct(AssassinBossRoot* self, const InitArg* arg);
    static void destroy(AssassinBossRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    BOTW_PAD(0x20, 0x114);
    gptr<const be<f32>> mLifeRatio134{};
    BOTW_PAD(0x138, 0x7c);
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<s32>> mBattleAvoidNum_s{};
    BOTW_PAD(0x1bc, 0x2c);
    u8 mFlag1E8{};
    BOTW_PAD(0x1e9, 0x17);
    u8 mFlag200{};
    u8 mFlag201{};
    BOTW_PAD(0x202, 0x02);
    be<u32> mField204{};
    BOTW_PAD(0x208, 0x8c);
    u8 mFlag294{};
    BOTW_PAD(0x295, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossRoot, mLifeRatio134, 0x134);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mIronBallNum_s, 0x1b4);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mBattleAvoidNum_s, 0x1b8);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mFlag1E8, 0x1e8);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mFlag200, 0x200);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mFlag201, 0x201);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mField204, 0x204);
        BOTW_CHECK_OFFSET(AssassinBossRoot, mFlag294, 0x294);
    }
};
BOTW_CHECK_SIZE(AssassinBossRoot, 0x298);

} // namespace uking::ai
