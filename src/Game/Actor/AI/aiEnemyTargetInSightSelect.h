// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyTargetInSightSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;
};
BOTW_CHECK_SIZE(EnemyTargetInSightSelect, 0x20);

} // namespace uking::ai
