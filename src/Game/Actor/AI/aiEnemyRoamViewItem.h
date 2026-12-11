// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyRoamViewItem : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsChanged_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRoamViewItem, mIsChanged_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyRoamViewItem, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(EnemyRoamViewItem, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(EnemyRoamViewItem, 0x2c);

} // namespace uking::ai
