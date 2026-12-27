// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SandwormRoot : public ksys::act::ai::Ai {
  public:
    static SandwormRoot* construct(SandwormRoot* self, const InitArg* arg);
    void calc_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x180);
};
BOTW_CHECK_SIZE(SandwormRoot, 0x1a0);

} // namespace uking::ai
