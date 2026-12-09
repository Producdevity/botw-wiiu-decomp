// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyChemicalPowerSelect : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(EnemyChemicalPowerSelect, 0x20);

} // namespace uking::ai
