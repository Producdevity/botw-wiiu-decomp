// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OptionalWeaponAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(OptionalWeaponAI, 0x20);

bool initSignalFlowchartRootAI(ksys::act::ai::Ai* self, sead::Heap* heap);
void destroySignalFlowchartRootAI(ksys::act::ai::Ai* self, u32 flags);

} // namespace uking::ai
