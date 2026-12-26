// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MoveAndFreeFallGondola : public ksys::act::ai::Ai {
  public:
    static MoveAndFreeFallGondola* construct(MoveAndFreeFallGondola* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
