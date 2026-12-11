// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {

class Heap;

struct ArenaView {
    gptr<void> mStart;
    be<u32> mSize;
};
BOTW_CHECK_SIZE(ArenaView, 0x08);

struct RootHeapsView {
    be<s32> mSize;
    be<s32> mCapacity;
    gptr<gptr<Heap>> mPtrs;
};
BOTW_CHECK_SIZE(RootHeapsView, 0x0c);

class HeapMgr {
  public:
    static constexpr u32 kArenaAddr = 0x1046c8b4u;
    static constexpr u32 kRootHeapsAddr = 0x10549724u;
    static constexpr u32 kExpHeapCreate = 0x030a5fa4u;

    static void createRootHeap_();
};

void HeapMgr::createRootHeap_() {
#if BOTW_GUEST_LAYOUT
    auto* arena = botw::guest_to_host<gptr<ArenaView>>(kArenaAddr)->get();
    botw::GuestLocal<SafeString> name(SafeString::fromGuestAddr(0x1026117cu));
    auto* heap = botw::abi::call<Heap*>(kExpHeapCreate, arena->mStart.get(),
                                        static_cast<u32>(arena->mSize), name.ptr(), false);
    auto* root_heaps = botw::guest_to_host<RootHeapsView>(kRootHeapsAddr);
    const s32 count = static_cast<s32>(root_heaps->mSize);
    if (count < static_cast<s32>(root_heaps->mCapacity)) {
        root_heaps->mPtrs.get()[count] = heap;
        root_heaps->mSize = static_cast<s32>(root_heaps->mSize) + 1;
    }
#endif
}

BOTW_EXPORT(0x030a9d44, &HeapMgr::createRootHeap_);

} // namespace sead
