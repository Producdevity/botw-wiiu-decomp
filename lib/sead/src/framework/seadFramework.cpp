// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "container/seadPtrArray.h"
#include "prim/seadSafeString.h"

namespace sead {

struct Arena;
class ThreadMgr;

struct Heap {
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(Heap, 0x10);

class Framework {
  public:
    struct InitializeArg {
        be<u32> heap_size;
        gptr<Arena> arena;
    };

    static constexpr u32 kHeapMgrInitArena = 0x030a9eacu;
    static constexpr u32 kHeapMgrInitSize = 0x030a9e4cu;
    static constexpr u32 kExpHeapCreate = 0x030a5fa0u;
    static constexpr u32 kThreadMgrCreateInstance = 0x030bb800u;
    static constexpr u32 kThreadMgrInitialize = 0x030bca18u;
    static constexpr u32 kGlobalRandomCreateInstance = 0x030c47b4u;
    static constexpr u32 kThreadMgrHeapNameAddr = 0x10260254u;

    static void initialize(const InitializeArg& arg);
};
BOTW_CHECK_SIZE(Framework::InitializeArg, 0x08);

void Framework::initialize(const InitializeArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (arg.arena) {
        botw::abi::call<void>(kHeapMgrInitArena, static_cast<Arena*>(arg.arena));
    } else {
        botw::abi::call<void>(kHeapMgrInitSize, static_cast<u32>(arg.heap_size));
    }

    const PtrArrayImpl& root_heaps = botw::global_at<PtrArrayImpl, 0x10549724u>();
    Heap* root_heap = (static_cast<s32>(root_heaps.mPtrNum) != 0)
                          ? static_cast<Heap*>(static_cast<void*>(root_heaps.mPtrs[0]))
                          : nullptr;

    botw::GuestLocal<SafeString> heap_name(SafeString::fromGuestAddr(kThreadMgrHeapNameAddr));
    Heap* thread_heap =
        botw::abi::call<Heap*>(kExpHeapCreate, 0u, heap_name.ptr(), root_heap, 4u, 1u, 0u);

    botw::abi::call<void>(kThreadMgrCreateInstance, thread_heap);
    ThreadMgr* thread_mgr = botw::global_at<gptr<ThreadMgr>, 0x1046c920u>();
    botw::abi::call<void>(kThreadMgrInitialize, thread_mgr, thread_heap);

    const u32 adjust_fn = *botw::guest_to_host<be<u32>>(thread_heap->mVtable.raw() + 0x2cu);
    botw::abi::call<void>(adjust_fn, thread_heap);

    botw::abi::call<void>(kGlobalRandomCreateInstance, root_heap);
#else
    (void)arg;
#endif
}

BOTW_EXPORT(0x0309ecb4, &Framework::initialize);

} // namespace sead
