// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LastBossShieldBash : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsAttackPatternFixed_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossShieldBash, mIsAttackPatternFixed_d, 0x20);
        BOTW_CHECK_OFFSET(LastBossShieldBash, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(LastBossShieldBash, 0x28);

} // namespace uking::ai
