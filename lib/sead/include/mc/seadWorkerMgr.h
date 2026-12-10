// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace sead {

class WorkerMgr {
  public:
    struct InitializeArg {
        static InitializeArg* construct(InitializeArg* self);

        be<s32> mWorkerPriorities[3];
        be<s32> mWorkerStackSizes[3];
        be<s32> mJobQueueMax;
        gptr<const char> mName;
    };
    BOTW_CHECK_SIZE(InitializeArg, 0x20);
    BOTW_CHECK_OFFSET(InitializeArg, mWorkerPriorities, 0x00);
    BOTW_CHECK_OFFSET(InitializeArg, mWorkerStackSizes, 0x0c);
    BOTW_CHECK_OFFSET(InitializeArg, mJobQueueMax, 0x18);
    BOTW_CHECK_OFFSET(InitializeArg, mName, 0x1c);
};

} // namespace sead
