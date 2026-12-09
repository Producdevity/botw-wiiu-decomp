// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DungeonRotateTagCont : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(DungeonRotateTagCont, 0x2c);

} // namespace uking::ai
