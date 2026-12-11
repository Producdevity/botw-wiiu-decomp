// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StalEnemyChasePart : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsCarried_d{};
    gptr<be<bool>> mIsCarriedByPlayer_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyChasePart, mIsCarried_d, 0x20);
        BOTW_CHECK_OFFSET(StalEnemyChasePart, mIsCarriedByPlayer_d, 0x24);
        BOTW_CHECK_OFFSET(StalEnemyChasePart, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(StalEnemyChasePart, 0x2c);

} // namespace uking::ai
