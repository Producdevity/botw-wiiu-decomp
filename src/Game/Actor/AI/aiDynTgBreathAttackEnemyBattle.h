// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DynTgBreathAttackEnemyBattle : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x44]{};
};
BOTW_CHECK_SIZE(DynTgBreathAttackEnemyBattle, 0x64);

} // namespace uking::ai
