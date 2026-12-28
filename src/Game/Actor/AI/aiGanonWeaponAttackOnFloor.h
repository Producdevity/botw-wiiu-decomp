// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonWeaponAttackOnFloor : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mCloseDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonWeaponAttackOnFloor, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(GanonWeaponAttackOnFloor, mCloseDist_s, 0x24);
        BOTW_CHECK_OFFSET(GanonWeaponAttackOnFloor, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(GanonWeaponAttackOnFloor, mTimer, 0x2c);
    }
};
BOTW_CHECK_SIZE(GanonWeaponAttackOnFloor, 0x30);

} // namespace uking::ai
