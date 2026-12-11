// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetActorDistanceSelect : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(TargetActorDistanceSelect, 0x30);

} // namespace uking::ai
