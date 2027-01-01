// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <atomic>
#include <mutex>
#include <new>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "container/seadListImpl.h"
#include "prim/seadSafeString.h"
#include "thread/seadCriticalSection.h"
#include "thread/seadThread.h"

namespace sead {

class HeapTree {
  public:
    bool contains(const void* ptr) const {
        return botw::abi::call<bool>(mVtable[0x8c / sizeof(u32)], this, ptr);
    }

    HeapTree* findContainHeap(const void* ptr);

    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x10, 0x18);
    ListImpl mChildren;
    be<s32> mNodeOffset;
};
BOTW_CHECK_SIZE(HeapTree, 0x38);
BOTW_CHECK_OFFSET(HeapTree, mVtable, 0x0c);
BOTW_CHECK_OFFSET(HeapTree, mChildren, 0x28);
BOTW_CHECK_OFFSET(HeapTree, mNodeOffset, 0x34);

HeapTree* HeapTree::findContainHeap(const void* ptr) {
    auto* heap = this;
    while (heap->contains(ptr)) {
        auto& children = heap->mChildren;
        ListNode* node = children.mStartEnd.mNext;
        while (true) {
            if (node == &children.mStartEnd)
                return heap;
            auto* child =
                reinterpret_cast<HeapTree*>(reinterpret_cast<u8*>(node) - heap->mNodeOffset);
            if (child->contains(ptr)) {
                heap = child;
                break;
            }
            node = node->mNext;
        }
    }
    return nullptr;
}

class HeapCache {
  public:
    HeapTree* setInUse(bool in_use) {
        auto heap = mHeap.load();
        while (!mHeap.compare_exchange_weak(heap, tag(heap, in_use))) {
        }
        return heap;
    }

    std::atomic<gptr<HeapTree>> mHeap;

  private:
    static HeapTree* tag(HeapTree* heap, bool in_use) {
#if BOTW_GUEST_LAYOUT
        const u32 address = botw::host_to_guest(heap);
        return botw::guest_to_host<HeapTree>(in_use ? address | 1u : address & ~1u);
#else
        const auto address = reinterpret_cast<uintptr_t>(heap);
        return reinterpret_cast<HeapTree*>(in_use ? address | 1u : address & ~uintptr_t{1});
#endif
    }
};
BOTW_CHECK_SIZE(HeapCache, 4);

struct ThreadHeaps {
    BOTW_PAD(0x00, 0x70);
    gptr<HeapTree> mCurrent;
    HeapCache mCache;
};
BOTW_CHECK_SIZE(ThreadHeaps, 0x78);
BOTW_CHECK_OFFSET(ThreadHeaps, mCurrent, 0x70);
BOTW_CHECK_OFFSET(ThreadHeaps, mCache, 0x74);

struct ArenaView {
    gptr<void> mStart;
    be<u32> mSize;
};
BOTW_CHECK_SIZE(ArenaView, 0x08);

struct RootHeapsView {
    be<s32> mSize;
    be<s32> mCapacity;
    gptr<gptr<HeapTree>> mPtrs;
};
BOTW_CHECK_SIZE(RootHeapsView, 0x0c);

class HeapMgr {
  public:
    static constexpr u32 kArenaAddr = 0x1046c8b4u;
    static constexpr u32 kRootHeapsAddr = 0x10549724u;
    static constexpr u32 kExpHeapCreate = 0x030a5fa4u;

    static HeapMgr* construct(HeapMgr* storage);
    static void initialize(ArenaView* arena);
    static void createRootHeap_();
    HeapTree* getCurrentHeap() const;
    HeapTree* setCurrentHeap(HeapTree* heap);
    HeapTree* findContainHeap(const void* ptr) const;

    gptr<const void> mVtable;
    gptr<HeapTree> mDefaultHeap;
    be<u32> mFlags;
};

BOTW_CHECK_SIZE(HeapMgr, 0x0c);
BOTW_CHECK_OFFSET(HeapMgr, mDefaultHeap, 4);

HeapMgr* HeapMgr::construct(HeapMgr* storage) {
    if (!storage)
        storage = botw::abi::call<HeapMgr*>(0x0308e578u, static_cast<u32>(sizeof(HeapMgr)));
    if (!storage)
        return nullptr;
    auto* mgr = new (storage) HeapMgr{};
#if BOTW_GUEST_LAYOUT
    mgr->mVtable = gptr<const void>::from_raw(0x10261188u);
#endif
    return mgr;
}

void HeapMgr::initialize(ArenaView* arena) {
    botw::global_at<gptr<ArenaView>, kArenaAddr>() = arena;
    botw::abi::tail_call<void>(0x030a9dc0u);
}

HeapTree* HeapMgr::getCurrentHeap() const {
    auto* thread = reinterpret_cast<ThreadHeaps*>(ThreadMgr::instance()->getCurrentThread());
    return thread ? thread->mCurrent : mDefaultHeap;
}

HeapTree* HeapMgr::setCurrentHeap(HeapTree* heap) {
    auto* thread = reinterpret_cast<ThreadHeaps*>(ThreadMgr::instance()->getCurrentThread());
    HeapTree* previous = thread->mCurrent;
    thread->mCurrent = heap;
    return previous;
}

HeapTree* HeapMgr::findContainHeap(const void* ptr) const {
    HeapCache* cache = nullptr;
    HeapTree* current = nullptr;
    HeapTree* rejected = nullptr;
    auto* mgr = ThreadMgr::instance();
    if (auto* thread = mgr ? reinterpret_cast<ThreadHeaps*>(mgr->getCurrentThread()) : nullptr) {
        cache = &thread->mCache;
        auto* cached = cache->setInUse(true);
        if (cached && !cached->mChildren.mCount) {
            if (cached->contains(ptr)) {
                cache->setInUse(false);
                return cached;
            }
            rejected = cached;
        }
        cache->setInUse(false);

        current = thread->mCurrent;
        if (current && current != rejected && !current->mChildren.mCount) {
            if (current->contains(ptr)) {
                cache->mHeap = current;
                return current;
            }
            current = nullptr;
        }
    }

    std::lock_guard lock(botw::global_at<CriticalSection, 0x10549740u>());
    if (cache) {
        HeapTree* cached = cache->mHeap.load();
        if (cached && cached != rejected) {
            if (auto* found = cached->findContainHeap(ptr)) {
                if (found != cached)
                    cache->mHeap = found;
                return found;
            }
            rejected = cached;
        }
    }
    if (current && current != rejected) {
        if (auto* found = current->findContainHeap(ptr)) {
            cache->mHeap = found;
            return found;
        }
    }
    for (auto* roots : {&botw::global_at<RootHeapsView, kRootHeapsAddr>(),
                        &botw::global_at<RootHeapsView, 0x1054977cu>()}) {
        gptr<HeapTree>* begin = roots->mPtrs;
        auto* end = begin + roots->mSize;
        for (auto* it = begin; it != end; ++it) {
            if (auto* found = (*it)->findContainHeap(ptr)) {
                if (cache)
                    cache->mHeap = found;
                return found;
            }
        }
    }
    return nullptr;
}

void HeapMgr::createRootHeap_() {
#if BOTW_GUEST_LAYOUT
    auto* arena = botw::guest_to_host<gptr<ArenaView>>(kArenaAddr)->get();
    botw::GuestLocal<SafeString> name(SafeString::fromGuestAddr(0x1026117cu));
    auto* heap = botw::abi::call<HeapTree*>(kExpHeapCreate, arena->mStart.get(),
                                            static_cast<u32>(arena->mSize), name.ptr(), false);
    auto* root_heaps = botw::guest_to_host<RootHeapsView>(kRootHeapsAddr);
    const s32 count = static_cast<s32>(root_heaps->mSize);
    if (count < static_cast<s32>(root_heaps->mCapacity)) {
        root_heaps->mPtrs.get()[count] = heap;
        root_heaps->mSize = static_cast<s32>(root_heaps->mSize) + 1;
    }
#endif
}

BOTW_EXPORT(0x030a93cc, &HeapTree::findContainHeap);
BOTW_EXPORT(0x030a9cf8, &HeapMgr::construct);
BOTW_EXPORT(0x030a9d44, &HeapMgr::createRootHeap_);
BOTW_EXPORT(0x030a9eac, &HeapMgr::initialize);
BOTW_EXPORT(0x030a9eb8, &HeapMgr::findContainHeap);
BOTW_EXPORT(0x030aa1ac, &HeapMgr::getCurrentHeap);
BOTW_EXPORT(0x030aa420, &HeapMgr::setCurrentHeap);

} // namespace sead
