// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "botw/mem.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace ksys {

namespace {

struct BaseProcInitializerArgs {
    be<s32> queue_size;
    sead::SafeString thread_name;
    gptr<void> task_selector;
};
BOTW_CHECK_SIZE(BaseProcInitializerArgs, 0x10);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, queue_size, 0x00);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, thread_name, 0x04);
BOTW_CHECK_OFFSET(BaseProcInitializerArgs, task_selector, 0x0c);

#if BOTW_GUEST_LAYOUT
constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
constexpr u32 kThreadMgrInstance = 0x1046c920u;
constexpr u32 kBaseProcMgrInstance = 0x1047c244u;
constexpr u32 kTaskSelectorInstance = 0x1047c2c0u;
constexpr u32 kHavokWorkerMgrInstance = 0x1047c370u;

constexpr u32 kBaseProcMgrConst0 = 0x1047c2a0u;
constexpr u32 kBaseProcMgrConst1 = 0x1047c2a4u;
constexpr u32 kBaseProcMgrConst2 = 0x1047c2a8u;
constexpr u32 kBaseProcMgrConst4 = 0x1047c2acu;

constexpr u32 kSetCurrentHeap = 0x030aa420u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kBaseProcMgrCreateInstance = 0x0378e770u;
constexpr u32 kBaseProcMgrInit = 0x0378e978u;
constexpr u32 kTaskSelectorCreateInstance = 0x037b7778u;
constexpr u32 kGetWorkerThreadId = 0x037da06cu;

constexpr u32 kDefaultThreadName = 0x102c1620u;
constexpr u32 kActorCreateName = 0x102c1fe8u;
#endif

} // namespace

void initBaseProcMgr(void* heap) {
#if BOTW_GUEST_LAYOUT
    u32 prev_heap = 1u;
    if (heap) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        prev_heap = botw::abi::call<u32>(kSetCurrentHeap, heap_mgr, heap);
    }

    botw::abi::call<void>(kBaseProcMgrCreateInstance, heap);
    botw::abi::call<void>(kTaskSelectorCreateInstance, heap);

    void* worker_mgr = botw::guest_to_host<gptr<void>>(kHavokWorkerMgrInstance)->get();

    botw::GuestLocal<BaseProcInitializerArgs> args;
    args->queue_size = 1024;
    args->thread_name = sead::SafeString::fromGuestAddr(kDefaultThreadName);
    args->task_selector = nullptr;

    botw::GuestLocal<sead::SafeString> thread_name(
        sead::SafeString::fromGuestAddr(kActorCreateName));
    botw::abi::call<void>(kSafeStringAssign, &args->thread_name, thread_name.ptr());

    auto* selector = botw::guest_to_host<gptr<u8>>(kTaskSelectorInstance)->get();
    args->task_selector = selector + 0x10;

    auto* thread_mgr = botw::guest_to_host<gptr<u8>>(kThreadMgrInstance)->get();
    auto* main_thread = reinterpret_cast<gptr<u8>*>(thread_mgr + 0x5c)->get();
    const u32 main_thread_id =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(main_thread + 0x80));

    const u32 worker_id_1 = botw::abi::call<u32>(kGetWorkerThreadId, worker_mgr, 1);
    const u32 worker_id_2 = botw::abi::call<u32>(kGetWorkerThreadId, worker_mgr, 2);

    void* base_proc_mgr = botw::guest_to_host<gptr<void>>(kBaseProcMgrInstance)->get();
    botw::abi::call<void>(kBaseProcMgrInit, base_proc_mgr, heap, 7u, main_thread_id, worker_id_1,
                          worker_id_2, args.ptr());

    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst0) = 0u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst1) = 1u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst2) = 2u;
    *botw::guest_to_host<be<u32>>(kBaseProcMgrConst4) = 4u;

    if (prev_heap != 1u) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        botw::abi::call<void>(kSetCurrentHeap, heap_mgr, prev_heap);
    }
#else
    (void)heap;
#endif
}

BOTW_EXPORT(0x03412158, &initBaseProcMgr);

} // namespace ksys
