// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PreyChemicalDeadReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;
    bool isFailed() const;
};
BOTW_CHECK_SIZE(PreyChemicalDeadReaction, 0x20);

} // namespace uking::ai
