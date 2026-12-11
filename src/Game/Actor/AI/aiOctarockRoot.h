// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OctarockRoot : public ksys::act::ai::Ai {
  public:
    void calc_();

  protected:
    BOTW_PAD(0x20, 0x110);
    gptr<const be<u8>> mFlag130{};
    BOTW_PAD(0x134, 0xb8);
    be<u32> mSub1ec{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockRoot, mFlag130, 0x130);
        BOTW_CHECK_OFFSET(OctarockRoot, mSub1ec, 0x1ec);
    }
};
BOTW_CHECK_SIZE(OctarockRoot, 0x1f0);

} // namespace uking::ai
