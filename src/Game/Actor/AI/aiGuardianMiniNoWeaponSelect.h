// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniNoWeaponSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0x4]{};
};
BOTW_CHECK_SIZE(GuardianMiniNoWeaponSelect, 0x24);

} // namespace uking::ai
