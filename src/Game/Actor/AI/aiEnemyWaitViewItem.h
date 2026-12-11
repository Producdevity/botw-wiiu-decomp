// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyWaitViewItem : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

    bool isFailed() const;

  protected:
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyWaitViewItem, mTargetActor_d, 0x20); }
};
BOTW_CHECK_SIZE(EnemyWaitViewItem, 0x24);

} // namespace uking::ai
