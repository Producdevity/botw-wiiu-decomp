// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

class BaseProc {
  public:
    static constexpr u32 kBaseProcMgrPtr = 0x1047c244u;
    static constexpr u32 kCriticalSectionLock = 0x030bb668u;
    static constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
    static constexpr u32 kGetSleepReasonBit = 0x0378a1b0u;
    static constexpr u32 kRequestStateChange = 0x0378a1b8u;
    static constexpr u32 kCheckUnitWakeWarning = 0x0378d210u;
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kBufferedFormat = 0x030b0e10u;

    void wakeUp(u32 reason);

    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
    BOTW_PAD(0x0c, 0x48);
    u8 mState;
    BOTW_PAD(0x55, 0x0b);
    be<u32> mFlags;
    be<u32> mFlags2;
    BOTW_PAD(0x68, 0x78);
    gptr<void> mUnit;
    BOTW_PAD(0xe4, 0x04);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(BaseProc, mName, 0x04);
BOTW_CHECK_OFFSET(BaseProc, mState, 0x54);
BOTW_CHECK_OFFSET(BaseProc, mFlags, 0x60);
BOTW_CHECK_OFFSET(BaseProc, mFlags2, 0x64);
BOTW_CHECK_OFFSET(BaseProc, mUnit, 0xe0);
BOTW_CHECK_OFFSET(BaseProc, mVtable, 0xe8);

} // namespace ksys::act
