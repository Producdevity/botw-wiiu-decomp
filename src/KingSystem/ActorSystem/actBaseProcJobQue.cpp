// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys::act {

class BaseProcJobQue {
  public:
    static constexpr u32 kQueueInit = 0x030df838u;
    static constexpr u32 kSetupQueue = 0x03949e58u;
    static constexpr u32 kSubmitJob = 0x030cb7dcu;

    bool pushJobQueue(void* mgr, void* job_ctx, u32 job_type, u32 prio_flag);

    BOTW_PAD(0x00, 0x04);
    u8 mQueue[0x04];
};
BOTW_CHECK_OFFSET(BaseProcJobQue, mQueue, 0x04);

bool BaseProcJobQue::pushJobQueue(void* mgr, void* job_ctx, u32 job_type, u32 prio_flag) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kQueueInit, mQueue);
    const bool ok =
        botw::abi::call<bool>(kSetupQueue, this, mQueue, job_ctx, job_type, 1u, prio_flag);
    if (ok) {
        botw::GuestLocal<be<u32>> prio(7u);
        botw::GuestLocal<be<u32>> zero1(0u);
        botw::GuestLocal<be<u32>> zero2(0u);
        botw::abi::call<void>(kSubmitJob, mgr, botw::guest_to_host<const char>(0x1033fb94u), mQueue,
                              prio.ptr(), zero1.ptr(), zero2.ptr(), 1u, 2u);
    }
    return ok;
#else
    (void)mgr;
    (void)job_ctx;
    (void)job_type;
    (void)prio_flag;
    return false;
#endif
}

BOTW_EXPORT(0x0394a080, &BaseProcJobQue::pushJobQueue);

} // namespace ksys::act
