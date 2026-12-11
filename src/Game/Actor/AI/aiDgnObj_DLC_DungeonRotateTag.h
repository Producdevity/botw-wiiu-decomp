// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DgnObj_DLC_DungeonRotateTag : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(DgnObj_DLC_DungeonRotateTag, 0x2c);

} // namespace uking::ai
