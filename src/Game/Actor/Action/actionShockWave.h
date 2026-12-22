// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShockWave : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackAttr_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<f32>> mScaleTime_m{};
    gptr<const be<bool>> mIsReuseActor_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShockWave, mAttackPower_m, 0x10);
        BOTW_CHECK_OFFSET(ShockWave, mAttackAttr_m, 0x14);
        BOTW_CHECK_OFFSET(ShockWave, mAtMinDamage_m, 0x18);
        BOTW_CHECK_OFFSET(ShockWave, mScaleTime_m, 0x1c);
        BOTW_CHECK_OFFSET(ShockWave, mIsReuseActor_m, 0x20);
    }
};
BOTW_CHECK_SIZE(ShockWave, 0x24);

} // namespace uking::action
