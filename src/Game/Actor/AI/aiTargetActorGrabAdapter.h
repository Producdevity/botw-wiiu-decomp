// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetActorGrabAdapter : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<void> mTargetLink20{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TargetActorGrabAdapter, mTargetLink20, 0x20); }
};
BOTW_CHECK_SIZE(TargetActorGrabAdapter, 0x24);

} // namespace uking::ai
