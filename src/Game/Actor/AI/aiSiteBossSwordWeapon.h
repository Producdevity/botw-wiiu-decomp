// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossSwordWeapon : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();

    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    u8 mStatePad[0x90]{};
    u8 mFlagB0{};
    u8 mPadB1[3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SiteBossSwordWeapon, mFlagB0, 0xb0); }
};
BOTW_CHECK_SIZE(SiteBossSwordWeapon, 0xb4);

} // namespace uking::ai
