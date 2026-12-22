// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ReuseBulletPartsRoot : public ksys::act::ai::Ai {
  public:
    static ReuseBulletPartsRoot* construct(ReuseBulletPartsRoot* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
