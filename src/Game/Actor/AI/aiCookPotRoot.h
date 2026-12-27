// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CookPotRoot : public ksys::act::ai::Ai {
  public:
    static CookPotRoot* construct(CookPotRoot* self, const InitArg* arg);
    static void destroy(CookPotRoot* self, u32 flags);

    bool init_(sead::Heap* heap);
    void calc_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
