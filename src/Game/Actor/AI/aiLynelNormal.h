// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LynelNormal : public ksys::act::ai::Ai {
  public:
    static LynelNormal* construct(LynelNormal* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

  protected:
    BOTW_PAD(0x20, 0x2a0);
    gptr<be<u32>> mField2c0{};
    gptr<be<u32>> mField2c4{};
    BOTW_PAD(0x2c8, 0x30);
    be<u32> mField2f8{};
    u8 mField2fc{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelNormal, mField2c0, 0x2c0);
        BOTW_CHECK_OFFSET(LynelNormal, mField2c4, 0x2c4);
        BOTW_CHECK_OFFSET(LynelNormal, mField2f8, 0x2f8);
        BOTW_CHECK_OFFSET(LynelNormal, mField2fc, 0x2fc);
    }
};

} // namespace uking::ai
