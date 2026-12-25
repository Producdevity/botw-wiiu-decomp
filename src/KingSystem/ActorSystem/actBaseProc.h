// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

class BaseProcLinkData;

// Per job type state of a BaseProc; only the priority is known so far.
class BaseProcJobHandler {
  public:
    u8 getPriority() const { return mPriority; }

  protected:
    BOTW_PAD(0x00, 0x10);
    u8 mPriority;
};

class BaseProc {
  public:
    enum class State : u8 {
        Init = 0,
        Calc = 1,
        Sleep = 2,
        Delete = 3,
    };

    static constexpr u32 kNumJobTypes = 7;

    static constexpr u32 kBaseProcMgrPtr = 0x1047c244u;
    static constexpr u32 kCriticalSectionLock = 0x030bb668u;
    static constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
    static constexpr u32 kGetSleepReasonBit = 0x0378a1b0u;
    static constexpr u32 kRequestStateChange = 0x0378a1b8u;
    static constexpr u32 kGetConnectedCalcChild = 0x0378af4cu;
    static constexpr u32 kGetConnectedCalcParent = 0x0378af6cu;
    static constexpr u32 kCheckUnitWakeWarning = 0x0378d210u;
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kBufferedFormat = 0x030b0e10u;

    void wakeUp(u32 reason);

    State getState() const { return static_cast<State>(mState); }
    bool isInit() const { return getState() == State::Init; }
    bool isDeletedOrDeleting() const { return getState() == State::Delete || (mFlags2 & 1u) != 0; }

    BaseProc* getConnectedCalcParent() const {
        return botw::abi::call<BaseProc*>(kGetConnectedCalcParent, this);
    }
    BaseProc* getConnectedCalcChild() const {
        return botw::abi::call<BaseProc*>(kGetConnectedCalcChild, this);
    }
    BaseProcJobHandler* getJobHandler(u32 type) const {
        return mJobHandlers[type < kNumJobTypes ? type : 0u];
    }

    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
    BOTW_PAD(0x0c, 0x44);
    be<u32> mId;
    u8 mState;
    BOTW_PAD(0x55, 0x03);
    gptr<BaseProcLinkData> mBaseProcLinkData;
    BOTW_PAD(0x5c, 0x04);
    be<u32> mFlags;
    be<u32> mFlags2;
    gptr<BaseProc> mConnectedCalcParent;
    gptr<BaseProc> mConnectedCalcChild;
    BOTW_PAD(0x70, 0x08);
    gptr<BaseProcJobHandler> mJobHandlers[kNumJobTypes];
    BOTW_PAD(0x94, 0x4c);
    gptr<void> mUnit;
    BOTW_PAD(0xe4, 0x04);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(BaseProc, mName, 0x04);
BOTW_CHECK_OFFSET(BaseProc, mId, 0x50);
BOTW_CHECK_OFFSET(BaseProc, mState, 0x54);
BOTW_CHECK_OFFSET(BaseProc, mBaseProcLinkData, 0x58);
BOTW_CHECK_OFFSET(BaseProc, mFlags, 0x60);
BOTW_CHECK_OFFSET(BaseProc, mFlags2, 0x64);
BOTW_CHECK_OFFSET(BaseProc, mConnectedCalcParent, 0x68);
BOTW_CHECK_OFFSET(BaseProc, mConnectedCalcChild, 0x6c);
BOTW_CHECK_OFFSET(BaseProc, mJobHandlers, 0x78);
BOTW_CHECK_OFFSET(BaseProc, mUnit, 0xe0);
BOTW_CHECK_OFFSET(BaseProc, mVtable, 0xe8);

} // namespace ksys::act
