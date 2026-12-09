// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DgnObj_DLC_CW_WithEntityBody00 : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x44]{};
};
BOTW_CHECK_SIZE(DgnObj_DLC_CW_WithEntityBody00, 0x64);

} // namespace uking::ai
