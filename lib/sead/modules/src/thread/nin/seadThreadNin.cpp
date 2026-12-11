// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {

class Heap;

struct OSThreadView {
    BOTW_PAD(0x000, 0x394);
    be<u32> stackBase;
    be<u32> stackEnd;
};
BOTW_CHECK_OFFSET(OSThreadView, stackBase, 0x394);
BOTW_CHECK_OFFSET(OSThreadView, stackEnd, 0x398);

class Thread {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kDisposerCtor = 0x030a594cu;
    static constexpr u32 kMessageQueueCtor = 0x030deb34u;
    static constexpr u32 kMessageQueueAlloc = 0x030dec18u;
    static constexpr u32 kThreadListNodeCtor = 0x030aa464u;
    static constexpr u32 kOSGetThreadPriority = 0x040050b8u;

    static Thread* construct(Thread* self, Heap* heap, OSThreadView* os_thread);

    BOTW_PAD(0x00, 0x0c);
    be<u32> mVtable0c;
    SafeString mName;
    be<u32> mVtable18;
    u8 mMessageQueue[0x40];
    be<u32> mStackSize;
    be<u32> mListNode[4];
    gptr<void> mCurrentHeap;
    u8 mField74[0x04];
    be<u32> mBlockType;
    be<u32> mQuitMsg;
    gptr<OSThreadView> mId;
    be<u32> mState;
    be<u32> mAffinity;
    gptr<OSThreadView> mCoreThread;
    be<u32> mStackTop;
    be<s32> mPriority;
};
BOTW_CHECK_SIZE(Thread, 0x98);
BOTW_CHECK_OFFSET(Thread, mVtable0c, 0x0c);
BOTW_CHECK_OFFSET(Thread, mName, 0x10);
BOTW_CHECK_OFFSET(Thread, mVtable18, 0x18);
BOTW_CHECK_OFFSET(Thread, mMessageQueue, 0x1c);
BOTW_CHECK_OFFSET(Thread, mStackSize, 0x5c);
BOTW_CHECK_OFFSET(Thread, mListNode, 0x60);
BOTW_CHECK_OFFSET(Thread, mCurrentHeap, 0x70);
BOTW_CHECK_OFFSET(Thread, mBlockType, 0x78);
BOTW_CHECK_OFFSET(Thread, mQuitMsg, 0x7c);
BOTW_CHECK_OFFSET(Thread, mId, 0x80);
BOTW_CHECK_OFFSET(Thread, mState, 0x84);
BOTW_CHECK_OFFSET(Thread, mAffinity, 0x88);
BOTW_CHECK_OFFSET(Thread, mCoreThread, 0x8c);
BOTW_CHECK_OFFSET(Thread, mStackTop, 0x90);
BOTW_CHECK_OFFSET(Thread, mPriority, 0x94);

Thread* Thread::construct(Thread* self, Heap* heap, OSThreadView* os_thread) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<Thread*>(kOperatorNew, 0x98u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kDisposerCtor, self);
    self->mName = SafeString::fromGuestAddr(0x1027ac6cu);
    self->mVtable18 = 0x1027abb4u;
    self->mVtable0c = 0x1027ac94u;
    botw::abi::call<void>(kMessageQueueCtor, self->mMessageQueue);
    self->mStackSize = 0u;
    self->mListNode[0] = 0u;
    self->mListNode[1] = 0u;
    self->mListNode[2] = 0u;
    self->mListNode[3] = 0u;
    self->mCurrentHeap = nullptr;
    botw::abi::call<void>(kThreadListNodeCtor, self->mField74);
    self->mId = os_thread;
    self->mState = 1u;
    self->mQuitMsg = 0x7fffffffu;
    self->mBlockType = 1u;
    self->mStackTop = 0u;
    self->mCoreThread = os_thread;
    self->mAffinity = 1u;
    self->mPriority = botw::abi::call<s32>(kOSGetThreadPriority, os_thread);
    self->mListNode[2] = botw::host_to_guest(self);
    botw::abi::call<void>(kMessageQueueAlloc, self->mMessageQueue, 32, heap);
    self->mStackTop = static_cast<u32>(os_thread->stackEnd);
    self->mStackSize =
        static_cast<u32>(os_thread->stackBase) - static_cast<u32>(os_thread->stackEnd);
    return self;
#else
    (void)heap;
    (void)os_thread;
    return self;
#endif
}

BOTW_EXPORT(0x030bb8a0, &Thread::construct);

} // namespace sead
