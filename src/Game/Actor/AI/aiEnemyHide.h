// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyHide : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x15c);
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mTurnStartAng_s{};
    gptr<const be<s32>> mRepathTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyHide, mTargetPos_d, 0x17c);
        BOTW_CHECK_OFFSET(EnemyHide, mTurnStartAng_s, 0x180);
        BOTW_CHECK_OFFSET(EnemyHide, mRepathTime_s, 0x184);
    }
};
BOTW_CHECK_SIZE(EnemyHide, 0x188);

} // namespace uking::ai
