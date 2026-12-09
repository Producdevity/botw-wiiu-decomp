// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyTimelineAI : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(EnemyTimelineAI, 0x28);

} // namespace uking::ai
