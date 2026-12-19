// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PlayerWaterFall : public ksys::act::ai::Ai {
  public:
    static PlayerWaterFall* construct(PlayerWaterFall* self, const InitArg* arg);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4c);
};
BOTW_CHECK_SIZE(PlayerWaterFall, 0x6c);

} // namespace uking::ai
