// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DgnObj_DLC_CW_WithEntityBody00 : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<void> mConstraint{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObj_DLC_CW_WithEntityBody00, mConstraint, 0x60);
    }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CW_WithEntityBody00, 0x64);

} // namespace uking::ai
