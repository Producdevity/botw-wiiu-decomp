// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NewMannequinRoot : public ksys::act::ai::Ai {
  public:
    static NewMannequinRoot* construct(NewMannequinRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
