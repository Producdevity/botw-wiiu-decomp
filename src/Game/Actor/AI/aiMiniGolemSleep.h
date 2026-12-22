// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MiniGolemSleep : public ksys::act::ai::Ai {
  public:
    static MiniGolemSleep* construct(MiniGolemSleep* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
