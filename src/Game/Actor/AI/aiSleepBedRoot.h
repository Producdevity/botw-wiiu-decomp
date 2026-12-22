// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SleepBedRoot : public ksys::act::ai::Ai {
  public:
    static SleepBedRoot* construct(SleepBedRoot* self, const InitArg* arg);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x1c);
    be<u8> mFlag3c{};
    u8 mPad3d[0xf]{};
    be<u32> mSub4c{};
    BOTW_PAD(0x50, 0x168);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SleepBedRoot, mFlag3c, 0x3c);
        BOTW_CHECK_OFFSET(SleepBedRoot, mSub4c, 0x4c);
    }
};
BOTW_CHECK_SIZE(SleepBedRoot, 0x1b8);

} // namespace uking::ai
