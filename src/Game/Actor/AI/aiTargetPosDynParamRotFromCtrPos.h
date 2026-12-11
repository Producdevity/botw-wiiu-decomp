// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetPosDynParamRotFromCtrPos : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool isFinished() const;
    bool isFailed() const;

  protected:
    BOTW_PAD(0x20, 0x10);
    gptr<sead::Vector3f> mCenterPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetPosDynParamRotFromCtrPos, mCenterPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(TargetPosDynParamRotFromCtrPos, 0x34);

} // namespace uking::ai
