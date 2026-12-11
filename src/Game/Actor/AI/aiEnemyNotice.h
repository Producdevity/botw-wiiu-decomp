// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyNotice : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mTurnStartAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNotice, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyNotice, mTurnStartAngle_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyNotice, 0x28);

} // namespace uking::ai
