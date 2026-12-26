// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "heap/seadDisposer.h"

#include <new>

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

namespace {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kOperatorDelete = 0x0308e6d0u;
constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
constexpr u32 kHeapMgrFindContainHeap = 0x030a9eb8u;
constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
constexpr u32 kHeapAppendDisposer = 0x030a9944u;
constexpr u32 kHeapRemoveDisposer = 0x030a99c8u;
[[maybe_unused]] constexpr u32 kDisposerVtable = 0x10260c74u;

// Marks a disposer that has already been destroyed.
Heap* getDestructedMarker() {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<Heap>(1u);
#else
    static u8 marker{};
    return reinterpret_cast<Heap*>(&marker);
#endif
}

} // namespace

IDisposer::IDisposer() : IDisposer(nullptr, HeapNullOption::FindContainHeap) {}

IDisposer::IDisposer(Heap* heap, HeapNullOption option) {
    mDisposerHeap = heap;
    mListNode.mPrev = nullptr;
    mListNode.mNext = nullptr;
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kDisposerVtable);
#endif

    if (!heap) {
        if (option == HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified ||
            option > HeapNullOption::UseSpecifiedOrCurrentHeap ||
            !botw::global_at<gptr<void>, kHeapMgrInstance>()) {
            return;
        }
        heap = findHeap_(option);
        mDisposerHeap = heap;
        if (!heap)
            return;
    }
    botw::abi::call<void>(kHeapAppendDisposer, heap, this);
}

Heap* IDisposer::findHeap_(HeapNullOption option) const {
    const void* const heap_mgr = botw::global_at<gptr<void>, kHeapMgrInstance>();
    if (option == HeapNullOption::UseSpecifiedOrCurrentHeap)
        return botw::abi::call<Heap*>(kHeapMgrGetCurrentHeap, heap_mgr);
    return botw::abi::call<Heap*>(kHeapMgrFindContainHeap, heap_mgr, this);
}

IDisposer::~IDisposer() {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kDisposerVtable);
#endif
    Heap* const heap = mDisposerHeap;
    if (heap == getDestructedMarker())
        return;
    if (heap)
        botw::abi::call<void>(kHeapRemoveDisposer, heap, this);
    mDisposerHeap = getDestructedMarker();
}

namespace {

[[maybe_unused]] IDisposer* constructDisposer(IDisposer* self) {
    if (!self)
        self = botw::abi::call<IDisposer*>(kOperatorNew, static_cast<u32>(sizeof(IDisposer)));
    return self ? new (self) IDisposer : nullptr;
}

[[maybe_unused]] IDisposer* constructDisposerInHeap(IDisposer* self, Heap* heap,
                                                    IDisposer::HeapNullOption option) {
    if (!self)
        self = botw::abi::call<IDisposer*>(kOperatorNew, static_cast<u32>(sizeof(IDisposer)));
    return self ? new (self) IDisposer(heap, option) : nullptr;
}

[[maybe_unused]] void destroyDisposer(IDisposer* self, s32 flags) {
    if (!self)
        return;
    self->~IDisposer();
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
}

} // namespace

BOTW_EXPORT(0x030a594c, &constructDisposer);
BOTW_EXPORT(0x030a59d4, &constructDisposerInHeap);
BOTW_EXPORT(0x030a5ab4, &destroyDisposer);

} // namespace sead
