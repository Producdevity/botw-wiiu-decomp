// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AddPlayerLargeAttackJustGuard : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;
    void calc_();
};
BOTW_CHECK_SIZE(AddPlayerLargeAttackJustGuard, 0x20);

} // namespace uking::ai
