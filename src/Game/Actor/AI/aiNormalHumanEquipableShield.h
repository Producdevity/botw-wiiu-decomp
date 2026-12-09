// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NormalHumanEquipableShield : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0x4]{};
};
BOTW_CHECK_SIZE(NormalHumanEquipableShield, 0x24);

} // namespace uking::ai
