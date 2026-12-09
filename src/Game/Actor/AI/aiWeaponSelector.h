// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WeaponSelector : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;
    bool isFailed() const;
};
BOTW_CHECK_SIZE(WeaponSelector, 0x20);

} // namespace uking::ai
