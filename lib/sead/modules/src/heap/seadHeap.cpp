#include <mutex>

#include "botw/abi.h"
#include "heap/seadDisposer.h"
#include "thread/seadCriticalSection.h"

namespace sead {

class HeapDisposerList {
  public:
    void appendDisposer(IDisposer* disposer);
    void removeDisposer(IDisposer* disposer);

    BOTW_PAD(0x00, 0x40);
    ListImpl mDisposers;
    be<s32> mNodeOffset;
    BOTW_PAD(0x50, 0x04);
    CriticalSection mLock;
    be<u16> mFlags;
    be<u16> mHeapId;

  private:
    std::unique_lock<CriticalSection> lockIfEnabled() {
        std::unique_lock lock(mLock, std::defer_lock);
        if (mFlags & 1u)
            lock.lock();
        return lock;
    }

    ListNode* nodeFor(IDisposer* disposer) const {
#if BOTW_GUEST_LAYOUT
        return botw::guest_to_host<ListNode>(botw::host_to_guest(disposer) + mNodeOffset);
#else
        return &disposer->mListNode;
#endif
    }
};
BOTW_CHECK_SIZE(HeapDisposerList, 0x94);
BOTW_CHECK_OFFSET(HeapDisposerList, mDisposers, 0x40);
BOTW_CHECK_OFFSET(HeapDisposerList, mNodeOffset, 0x4c);
BOTW_CHECK_OFFSET(HeapDisposerList, mLock, 0x54);
BOTW_CHECK_OFFSET(HeapDisposerList, mFlags, 0x90);

void HeapDisposerList::appendDisposer(IDisposer* disposer) {
    auto lock = lockIfEnabled();
    mDisposers.mStartEnd.insertFront(nodeFor(disposer));
    ++mDisposers.mCount;
}

void HeapDisposerList::removeDisposer(IDisposer* disposer) {
    auto lock = lockIfEnabled();
    nodeFor(disposer)->erase();
    --mDisposers.mCount;
}

BOTW_EXPORT(0x030a9944, &HeapDisposerList::appendDisposer);
BOTW_EXPORT(0x030a99c8, &HeapDisposerList::removeDisposer);

} // namespace sead
