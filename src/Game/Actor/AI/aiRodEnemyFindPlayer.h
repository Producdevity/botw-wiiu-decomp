// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RodEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0xfc]{};
    gptr<const be<s32>> mMagicPer_s{};
    gptr<const be<s32>> mMagicCheckInterval_s{};
    gptr<const be<s32>> mRodWeaponIdx_s{};
    gptr<const be<f32>> mMagicAttackDir_s{};
    gptr<const be<f32>> mMagicIntervalIntensity_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RodEnemyFindPlayer, mMagicPer_s, 0x11c);
        BOTW_CHECK_OFFSET(RodEnemyFindPlayer, mMagicCheckInterval_s, 0x120);
        BOTW_CHECK_OFFSET(RodEnemyFindPlayer, mRodWeaponIdx_s, 0x124);
        BOTW_CHECK_OFFSET(RodEnemyFindPlayer, mMagicAttackDir_s, 0x128);
        BOTW_CHECK_OFFSET(RodEnemyFindPlayer, mMagicIntervalIntensity_s, 0x12c);
    }
};
BOTW_CHECK_SIZE(RodEnemyFindPlayer, 0x130);

} // namespace uking::ai
