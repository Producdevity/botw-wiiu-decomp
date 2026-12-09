// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AnimalRushAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0x28]{};
};
BOTW_CHECK_SIZE(AnimalRushAttack, 0x48);

} // namespace uking::ai
