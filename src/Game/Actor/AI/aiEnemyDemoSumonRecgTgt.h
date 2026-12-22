// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyDemoSumonRecgTgt : public ksys::act::ai::Ai {
  public:
    static EnemyDemoSumonRecgTgt* construct(EnemyDemoSumonRecgTgt* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
