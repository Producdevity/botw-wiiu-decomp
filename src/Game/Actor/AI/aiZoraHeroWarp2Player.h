// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ZoraHeroWarp2Player : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(ZoraHeroWarp2Player, 0x28);

} // namespace uking::ai
