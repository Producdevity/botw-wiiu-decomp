// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "botw/globals.h"

namespace ksys::act {

class BaseProcMgr {
  public:
    enum class Status : u8 {
        ProcessingActorJobs = 2,
    };

    // One past the last job type.
    static constexpr u8 kInvalidJobType = BaseProc::kNumJobTypes;

    static BaseProcMgr* instance() {
        return botw::global_at<gptr<BaseProcMgr>, BaseProc::kBaseProcMgrPtr>();
    }

    bool isHighPriorityThread() const;
    bool isAccessingProcSafe(BaseProc* proc, BaseProc* other) const;

  protected:
    BOTW_PAD(0x00, 0x14);
    u8 mStatus;
    u8 mJobType;
    u8 mCurrentPriority;
    BOTW_PAD(0x17, 0xf9);
    u8 mIsPushingJobs;
    BOTW_PAD(0x111, 0x03);
    u8 mSkipAccessCheck;
    BOTW_PAD(0x115, 0x07);
    be<u32> mMainThreadId;
    be<u32> mWorkerThreadId1;
    be<u32> mWorkerThreadId2;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BaseProcMgr, mStatus, 0x14);
        BOTW_CHECK_OFFSET(BaseProcMgr, mIsPushingJobs, 0x110);
        BOTW_CHECK_OFFSET(BaseProcMgr, mSkipAccessCheck, 0x114);
        BOTW_CHECK_OFFSET(BaseProcMgr, mMainThreadId, 0x11c);
        BOTW_CHECK_OFFSET(BaseProcMgr, mWorkerThreadId2, 0x124);
    }
};

} // namespace ksys::act
