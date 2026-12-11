// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetDynamicActorPos : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool isFinished() const;
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4);
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TargetDynamicActorPos, mTargetActor_d, 0x24); }
};
BOTW_CHECK_SIZE(TargetDynamicActorPos, 0x28);

} // namespace uking::ai
