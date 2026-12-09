// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyDefaultReaction : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mJustGuardTimesMin_s{};
    gptr<const be<s32>> mJustGuardTimesMax_s{};
    gptr<const be<s32>> mSmallDamageCancelTimes_s{};
    gptr<const be<bool>> mInComboSmallDamageNoCancel_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mJustGuardTimesMin_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mJustGuardTimesMax_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mSmallDamageCancelTimes_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mInComboSmallDamageNoCancel_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyDefaultReaction, 0x30);

} // namespace uking::ai
