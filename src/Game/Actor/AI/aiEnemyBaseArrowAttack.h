// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyBaseArrowAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mIntervalIntensity_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyBaseArrowAttack, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyBaseArrowAttack, mIntervalIntensity_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyBaseArrowAttack, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(EnemyBaseArrowAttack, 0x2c);

} // namespace uking::ai
