// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class FldObjIvyBurnRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(FldObjIvyBurnRoot, 0x30);

} // namespace uking::ai
