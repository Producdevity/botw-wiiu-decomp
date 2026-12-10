// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossThunderAppear : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<f32>> mAppearTime_s{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossThunderAppear, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossThunderAppear, mAppearTime_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossThunderAppear, mAtMinDamage_m, 0x18);
        BOTW_CHECK_OFFSET(LastBossThunderAppear, mAttackPower_m, 0x1c);
        BOTW_CHECK_OFFSET(LastBossThunderAppear, mAttackPowerForPlayer_m, 0x20);
    }
};
BOTW_CHECK_SIZE(LastBossThunderAppear, 0x24);

} // namespace uking::action
