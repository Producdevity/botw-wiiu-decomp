// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalBattleAggressive : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mForceAttackTimer_s{};
    gptr<const be<s32>> mCounterAttackTimer_s{};
    gptr<const be<f32>> mForceAttackRange_s{};
    gptr<const be<f32>> mCounterAttackRange_s{};
    gptr<be<bool>> mAnimalEnableCounterFlag_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalBattleAggressive, mForceAttackTimer_s, 0x4c);
        BOTW_CHECK_OFFSET(AnimalBattleAggressive, mCounterAttackTimer_s, 0x50);
        BOTW_CHECK_OFFSET(AnimalBattleAggressive, mForceAttackRange_s, 0x54);
        BOTW_CHECK_OFFSET(AnimalBattleAggressive, mCounterAttackRange_s, 0x58);
        BOTW_CHECK_OFFSET(AnimalBattleAggressive, mAnimalEnableCounterFlag_a, 0x5c);
    }
};
BOTW_CHECK_SIZE(AnimalBattleAggressive, 0x60);

} // namespace uking::ai
