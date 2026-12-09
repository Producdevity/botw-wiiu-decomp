// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyPursuingArrowBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x98]{};
    gptr<const be<s32>> mPursuingAttackInterval_s{};
    gptr<const be<s32>> mPursuingAttackIntervalRand_s{};
    gptr<const be<f32>> mPursuingAttackStartDist_s{};
    gptr<const be<f32>> mPursuingAttackStartAng_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyPursuingArrowBattle, mPursuingAttackInterval_s, 0xb8);
        BOTW_CHECK_OFFSET(EnemyPursuingArrowBattle, mPursuingAttackIntervalRand_s, 0xbc);
        BOTW_CHECK_OFFSET(EnemyPursuingArrowBattle, mPursuingAttackStartDist_s, 0xc0);
        BOTW_CHECK_OFFSET(EnemyPursuingArrowBattle, mPursuingAttackStartAng_s, 0xc4);
    }
};
BOTW_CHECK_SIZE(EnemyPursuingArrowBattle, 0xc8);

} // namespace uking::ai
