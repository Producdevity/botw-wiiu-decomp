// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys {

struct ReportQueueSlot {
    gptr<void> mBuffer;
    be<s32> mCapacity;
    be<s32> mHead;
    be<s32> mCount;
};
BOTW_CHECK_SIZE(ReportQueueSlot, 0x10);

struct ReportWorkerThread {
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

class ProductReporter {
  public:
    static constexpr u32 kExpHeapCreate = 0x030a5fa0u;
    static constexpr u32 kOperatorNewHeapAlign = 0x0308e5a0u;
    static constexpr u32 kOperatorNewArrayHeapAlign = 0x0308e60cu;
    static constexpr u32 kWorkerThreadCtor = 0x038de5a4u;
    static constexpr u32 kInitWork = 0x034dc064u;
    static constexpr u32 kPlayReportCtor = 0x034da890u;
    static constexpr u32 kPlayReportInit = 0x034da928u;

    void init(sead::Heap* heap);

    BOTW_PAD(0x00, 0x04);
    ReportQueueSlot mQueues[4];
    BOTW_PAD(0x44, 0x18);
    gptr<sead::Heap> mHeap;
    be<u8> mInitialized;
    BOTW_PAD(0x61, 0x07);
    gptr<void> mPlayReport;
    gptr<ReportWorkerThread> mWorkerThread;
    be<s32> mIds[18];
};
BOTW_CHECK_OFFSET(ProductReporter, mQueues, 0x04);
BOTW_CHECK_OFFSET(ProductReporter, mHeap, 0x5c);
BOTW_CHECK_OFFSET(ProductReporter, mInitialized, 0x60);
BOTW_CHECK_OFFSET(ProductReporter, mPlayReport, 0x68);
BOTW_CHECK_OFFSET(ProductReporter, mWorkerThread, 0x6c);
BOTW_CHECK_OFFSET(ProductReporter, mIds, 0x70);

void ProductReporter::init(sead::Heap* heap) {
    if (static_cast<u8>(mInitialized) != 0)
        return;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> heap_name(sead::SafeString::fromGuestAddr(0x102ce040u));
    mHeap =
        botw::abi::call<sead::Heap*>(kExpHeapCreate, 0x18000u, heap_name.ptr(), heap, 4u, 1u, 1u);

    auto* thread_mem = botw::abi::call<ReportWorkerThread*>(kOperatorNewHeapAlign, 0xd0u, heap, 4u);
    if (thread_mem) {
        thread_mem =
            botw::abi::call<ReportWorkerThread*>(kWorkerThreadCtor, thread_mem, heap, 0x8000u, 22u);
    }
    mWorkerThread = thread_mem;
    const u32 start_fn = *botw::guest_to_host<be<u32>>(thread_mem->mVtable.raw() + 0x34u);
    botw::abi::call<void>(start_fn, thread_mem);

    botw::abi::call<void>(kInitWork, this);
    for (s32 i = 0; i < 18; ++i)
        mIds[i] = -1;

    void* report = botw::abi::call<void*>(kOperatorNewHeapAlign, 0x20u, heap, 4u);
    if (report)
        report = botw::abi::call<void*>(kPlayReportCtor, report);
    mPlayReport = report;
    botw::abi::call<void>(kPlayReportInit, report, heap);

    for (s32 i = 0; i < 4; ++i) {
        void* buf = botw::abi::call<void*>(kOperatorNewArrayHeapAlign, 0x400u, heap, 4u,
                                           botw::guest_to_host<const void>(0x102cdc6cu));
        if (buf) {
            mQueues[i].mCount = 0;
            mQueues[i].mHead = 0;
            mQueues[i].mBuffer = buf;
            mQueues[i].mCapacity = 32;
        }
    }
    mInitialized = 1;
#else
    (void)heap;
#endif
}

BOTW_EXPORT(0x034dc08c, &ProductReporter::init);

} // namespace ksys
