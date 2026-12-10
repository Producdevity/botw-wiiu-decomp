// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

class BaseProc;
class BaseProcHandle;

class BaseProcUnit {
  public:
    enum class Status : u32 {
        Unused = 0,
        Initializing = 1,
        Ready = 2,
        NoProc = 3,
        Cancelled = 5,
    };

    static constexpr u32 kDummyHandleAddr = 0x105597b8u;
    static constexpr u32 kCriticalSectionLock = 0x030bb668u;
    static constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kBufferedFormat = 0x030b0e10u;

    void reset();
    void cleanUp(BaseProc* proc, bool is_cancellation);

    be<u32> mStatus;
    gptr<BaseProcHandle> mHandle;
    gptr<BaseProc> mProc;
    BOTW_PAD(0x0c, 0x214);
    u8 mCS[0x3c];
};
BOTW_CHECK_OFFSET(BaseProcUnit, mStatus, 0x00);
BOTW_CHECK_OFFSET(BaseProcUnit, mHandle, 0x04);
BOTW_CHECK_OFFSET(BaseProcUnit, mProc, 0x08);
BOTW_CHECK_OFFSET(BaseProcUnit, mCS, 0x220);

} // namespace ksys::act
