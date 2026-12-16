// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OctarockRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();

  protected:
    struct OctarockEntry18C {
        be<u32> mVal0{};
        u8 mFlag4{};
        u8 mPad5[3]{};
    };
    BOTW_CHECK_SIZE(OctarockEntry18C, 0x8);

    BOTW_PAD(0x20, 0x110);
    gptr<const be<u8>> mFlag130{};
    BOTW_PAD(0x134, 0x58);
    OctarockEntry18C mEntries18C[3]{};
    BOTW_PAD(0x1a4, 0x48);
    be<u32> mSub1ec{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockRoot, mFlag130, 0x130);
        BOTW_CHECK_OFFSET(OctarockRoot, mEntries18C, 0x18c);
        BOTW_CHECK_OFFSET(OctarockRoot, mSub1ec, 0x1ec);
    }
};
BOTW_CHECK_SIZE(OctarockRoot, 0x1f0);

} // namespace uking::ai
