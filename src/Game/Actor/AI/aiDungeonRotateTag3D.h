// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DungeonRotateTag3D : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xb0]{};
};
BOTW_CHECK_SIZE(DungeonRotateTag3D, 0xd0);

} // namespace uking::ai
