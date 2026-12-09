// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DieSelectChemicalPlus : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(DieSelectChemicalPlus, 0x20);

} // namespace uking::ai
