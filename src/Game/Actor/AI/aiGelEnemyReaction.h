// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GelEnemyReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();

    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
};
BOTW_CHECK_SIZE(GelEnemyReaction, 0x3c);

} // namespace uking::ai
