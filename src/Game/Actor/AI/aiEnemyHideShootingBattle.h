// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyHideShootingBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

    bool isFailed() const;

  protected:
    u8 mStatePad[0x14]{};
};
BOTW_CHECK_SIZE(EnemyHideShootingBattle, 0x34);

} // namespace uking::ai
