// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyChaseShield : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<ksys::act::BaseProcLink> mTargetWeapon_d{};
    gptr<const be<s32>> mEquipItemSearchIdx_s{};
    gptr<const be<f32>> mTurnAng_s{};
    gptr<const be<f32>> mShieldReachDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyChaseShield, mTargetWeapon_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyChaseShield, mEquipItemSearchIdx_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyChaseShield, mTurnAng_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyChaseShield, mShieldReachDist_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyChaseShield, 0x30);

} // namespace uking::ai
