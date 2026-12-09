// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyAttackAndAway : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mAwayStartDist_s{};
    gptr<const be<f32>> mCheckCliffDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyAttackAndAway, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyAttackAndAway, mAwayStartDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyAttackAndAway, mCheckCliffDist_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyAttackAndAway, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyAttackAndAway, 0x30);

} // namespace uking::ai
