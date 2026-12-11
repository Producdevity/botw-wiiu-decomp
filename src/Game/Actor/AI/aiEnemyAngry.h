// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyAngry : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mTurnAng_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyAngry, mTurnAng_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyAngry, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyAngry, 0x28);

} // namespace uking::ai
