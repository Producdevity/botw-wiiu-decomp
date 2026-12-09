// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyPursuingAttackCheck : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mPursuingAttackInterval_s{};
    gptr<const be<s32>> mPursuingAttackIntervalRand_s{};
    gptr<const be<f32>> mPursuingAttackStartAng_s{};
    gptr<const be<f32>> mAttackAng_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyPursuingAttackCheck, mPursuingAttackInterval_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyPursuingAttackCheck, mPursuingAttackIntervalRand_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyPursuingAttackCheck, mPursuingAttackStartAng_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyPursuingAttackCheck, mAttackAng_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyPursuingAttackCheck, 0x30);

} // namespace uking::ai
