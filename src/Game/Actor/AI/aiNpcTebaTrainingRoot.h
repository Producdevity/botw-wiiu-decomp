// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NpcTebaTrainingRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x180);
    u8 mTrainingTargetCtrl[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcTebaTrainingRoot, mTrainingTargetCtrl, 0x1a0);
    }
};

} // namespace uking::ai
