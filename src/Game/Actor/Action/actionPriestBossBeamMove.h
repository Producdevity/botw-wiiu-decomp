// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossBeamMove : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mShieldDamage_s{};
    gptr<const be<s32>> mContactWaitFrame_s{};
    gptr<const be<f32>> mReflectDeccel_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const sead::Vector3f> mPosOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mShieldDamage_s, 0x14);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mContactWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mReflectDeccel_s, 0x1c);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAttackPower_m, 0x20);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mAttackPowerForPlayer_m, 0x24);
        BOTW_CHECK_OFFSET(PriestBossBeamMove, mPosOffset_m, 0x28);
    }
};
BOTW_CHECK_SIZE(PriestBossBeamMove, 0x2c);

} // namespace uking::action
