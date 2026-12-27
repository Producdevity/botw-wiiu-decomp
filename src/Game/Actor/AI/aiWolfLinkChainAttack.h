// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkChainAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<s32>> mNumAttacks_s{};
    gptr<const be<f32>> mAnimalUnitRate_s{};
    gptr<const be<f32>> mBeginEndAnimASPlayRate_s{};
    gptr<const be<f32>> mTurnAnimPlayRate_s{};
    gptr<const be<f32>> mAttackAnimPlayRate_s{};
    gptr<const be<f32>> mAttackAnimMinDistance_s{};
    gptr<const be<f32>> mAttackDistanceOffset_s{};
    gptr<const be<bool>> mIsInvincible_s{};
    gptr<const be<bool>> mIsIncrementHitOnMiss_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mNumAttacks_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mAnimalUnitRate_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mBeginEndAnimASPlayRate_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mTurnAnimPlayRate_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mAttackAnimPlayRate_s, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mAttackAnimMinDistance_s, 0x34);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mAttackDistanceOffset_s, 0x38);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mIsInvincible_s, 0x3c);
        BOTW_CHECK_OFFSET(WolfLinkChainAttack, mIsIncrementHitOnMiss_s, 0x40);
    }
};
BOTW_CHECK_SIZE(WolfLinkChainAttack, 0x44);

} // namespace uking::ai
