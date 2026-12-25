// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "thread/seadCriticalSection.h"

namespace ksys::act {

class BaseProcLinkData {
  public:
    static constexpr u32 kInvalidId = 0xffffffffu;

    bool isFree() const { return mId == kInvalidId; }

    void attach(BaseProc* proc);
    void detach(BaseProc* proc);
    void waitForLock();

  protected:
    sead::CriticalSection mCS;
    be<u32> mId;
    gptr<BaseProc> mProc;
    be<s32> mRefCount;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BaseProcLinkData, mId, 0x3c);
        BOTW_CHECK_OFFSET(BaseProcLinkData, mProc, 0x40);
        BOTW_CHECK_OFFSET(BaseProcLinkData, mRefCount, 0x44);
    }
};
BOTW_CHECK_SIZE(BaseProcLinkData, 0x48);

// Weak reference to a BaseProc.
class BaseProcLink {
  public:
    static constexpr u32 kInvalidId = BaseProcLinkData::kInvalidId;

    static constexpr u32 kReset = 0x0378da14u;
    static constexpr u32 kAssign = 0x0378dc60u;
    static constexpr u32 kAcquire = 0x0378dce8u;

    BaseProcLink& operator=(const BaseProcLink& rhs) {
        botw::abi::call<void>(kAssign, this, &rhs);
        return *this;
    }

    // Links to `proc`, releasing any previous one. The reference count is only incremented right
    // away if `acquire_immediately` is set.
    bool acquire(BaseProc* proc, bool acquire_immediately) {
        return botw::abi::call<bool>(kAcquire, this, proc, acquire_immediately);
    }
    void reset() { botw::abi::call<void>(kReset, this); }

  protected:
    gptr<BaseProcLinkData> mData;
    be<u32> mId;
    // Nonzero if this link holds a reference.
    u8 mAcquired;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BaseProcLink, mId, 0x04);
        BOTW_CHECK_OFFSET(BaseProcLink, mAcquired, 0x08);
    }
};
BOTW_CHECK_SIZE(BaseProcLink, 0x0c);

class BaseProcLinkDataMgr {
  public:
    static constexpr u32 kNumLinks = 2048;

    bool acquireLink(BaseProc* proc);

  protected:
    BaseProcLinkData& getData(u32 idx) { return mData[idx < kNumLinks ? idx : 0u]; }

    // SingletonDisposer.
    BOTW_PAD(0x00, 0x10);
    sead::CriticalSection mCS;
    be<u32> mIndex;
    BaseProcLinkData mData[kNumLinks];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BaseProcLinkDataMgr, mCS, 0x10);
        BOTW_CHECK_OFFSET(BaseProcLinkDataMgr, mIndex, 0x4c);
        BOTW_CHECK_OFFSET(BaseProcLinkDataMgr, mData, 0x50);
    }
};
BOTW_CHECK_SIZE(BaseProcLinkDataMgr, 0x24050);

} // namespace ksys::act
