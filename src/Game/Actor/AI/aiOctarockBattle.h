// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OctarockBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<f32>> mActorDisplayRadius_s{};
    gptr<const be<f32>> mAttackDistMin_s{};
    gptr<const be<bool>> mIsAttackOnlyOutScreen_s{};
    gptr<const be<bool>> mIsHideMode_s{};
    gptr<const be<bool>> mIsFirstAttackIntervalZero_s{};
    gptr<const be<bool>> mIsLostAttack_s{};
    sead::SafeString mShootActorKey_s{};
    sead::SafeString mVacuumPartsKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockBattle, mActorDisplayRadius_s, 0x70);
        BOTW_CHECK_OFFSET(OctarockBattle, mAttackDistMin_s, 0x74);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsAttackOnlyOutScreen_s, 0x78);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsHideMode_s, 0x7c);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsFirstAttackIntervalZero_s, 0x80);
        BOTW_CHECK_OFFSET(OctarockBattle, mIsLostAttack_s, 0x84);
        BOTW_CHECK_OFFSET(OctarockBattle, mShootActorKey_s, 0x88);
        BOTW_CHECK_OFFSET(OctarockBattle, mVacuumPartsKey_s, 0x90);
    }
};
BOTW_CHECK_SIZE(OctarockBattle, 0x98);

} // namespace uking::ai
