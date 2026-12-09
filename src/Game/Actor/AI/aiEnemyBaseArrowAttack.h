// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyBaseArrowAttack : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(EnemyBaseArrowAttack, 0x2c);

} // namespace uking::ai
