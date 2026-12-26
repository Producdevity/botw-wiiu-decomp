// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "prim/seadSafeString.h"

namespace uking::ai {

class EnemyTargetGearSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;
    void calc_();

  protected:
    gptr<const be<s32>> mGearThreshold_s{};
    gptr<const be<bool>> mIsSelectEveryFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyTargetGearSelect, mGearThreshold_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyTargetGearSelect, mIsSelectEveryFrame_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyTargetGearSelect, 0x28);

} // namespace uking::ai
