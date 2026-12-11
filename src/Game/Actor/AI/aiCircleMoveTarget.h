// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CircleMoveTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x18);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CircleMoveTarget, mTargetPos_d, 0x38); }
};
BOTW_CHECK_SIZE(CircleMoveTarget, 0x3c);

} // namespace uking::ai
