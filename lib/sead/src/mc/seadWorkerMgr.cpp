// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "mc/seadWorkerMgr.h"

#include "botw/abi.h"

namespace sead {

namespace {
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kDefaultNameAddr = 0x1027c1f4u;
constexpr u32 kDefaultThreadPriorityAddr = 0x1027ac80u;
} // namespace

WorkerMgr::InitializeArg* WorkerMgr::InitializeArg::construct(InitializeArg* self) {
    if (!self) {
        self =
            botw::abi::call<InitializeArg*>(kOperatorNew, static_cast<u32>(sizeof(InitializeArg)));
        if (!self)
            return nullptr;
    }

    self->mJobQueueMax = 32;
#if BOTW_GUEST_LAYOUT
    self->mName = gptr<const char>::from_raw(kDefaultNameAddr);
    const s32 default_prio =
        static_cast<s32>(*botw::guest_to_host<be<s32>>(kDefaultThreadPriorityAddr));
#else
    self->mName = "sead::WorkerMgr";
    const s32 default_prio = 16;
#endif

    for (s32 i = 0; i < 3; ++i) {
        self->mWorkerPriorities[i] = default_prio;
        self->mWorkerStackSizes[i] = (i == 0) ? 0x1000 : 0x4000;
    }
    return self;
}

BOTW_EXPORT(0x030cbdb4, &WorkerMgr::InitializeArg::construct);

} // namespace sead
