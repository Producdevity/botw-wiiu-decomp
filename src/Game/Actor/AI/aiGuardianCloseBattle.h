// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianCloseBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
