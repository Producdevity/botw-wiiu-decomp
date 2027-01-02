// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "container/seadListImpl.h"
#include "prim/seadSafeString.h"
#include "thread/seadCriticalSection.h"

namespace sead {
class Heap;
struct TaskConstructArg;
} // namespace sead

namespace ksys::res {

struct ResourceUnitView {
    BOTW_PAD(0x00, 0x5c);
    gptr<void> mCache;
    BOTW_PAD(0x60, 0x2c);
    u8 mTask1[0xe8];
    u8 mTask3[0x40];
};
BOTW_CHECK_OFFSET(ResourceUnitView, mCache, 0x5c);
BOTW_CHECK_OFFSET(ResourceUnitView, mTask1, 0x8c);
BOTW_CHECK_OFFSET(ResourceUnitView, mTask3, 0x174);

// Calls a function with the object it is bound to. Unbound delegates have no object.
struct DelegateView {
    gptr<const void> mVtable;
    gptr<void> mInstance;
};
BOTW_CHECK_SIZE(DelegateView, 0x08);

struct DelegatePairView {
    DelegateView mFn;
    DelegateView mCallback;
};
BOTW_CHECK_SIZE(DelegatePairView, 0x10);

// Calls a member function. The last three fields are a GHS pointer to member function.
struct MemberDelegateView {
    gptr<const void> mVtable;
    gptr<void> mInstance;
    be<s16> mThisAdjustment;
    be<s16> mVirtualIndex;
    be<u32> mFunction;
};
BOTW_CHECK_SIZE(MemberDelegateView, 0x10);

// Delegate with inline storage for any kind of callee.
struct AnyDelegateView {
    gptr<const void> mVtable;
    be<u32> mIsUnbound;
    BOTW_PAD(0x08, 0x08);
};
BOTW_CHECK_SIZE(AnyDelegateView, 0x10);

struct OffsetListView {
    sead::ListImpl mList;
    be<s32> mOffset;
};
BOTW_CHECK_SIZE(OffsetListView, 0x10);

struct ObjArrayView {
    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<void>> mPtrs;
    gptr<void> mFreeListHead;
    gptr<void> mFreeListWork;
};
BOTW_CHECK_SIZE(ObjArrayView, 0x14);

struct ThreadIdArrayView {
    static constexpr s32 kCapacity = 4;

    ObjArrayView mArray;
    gptr<void> mWork[kCapacity];
    gptr<void> mPtrBuffer[kCapacity];
};
BOTW_CHECK_SIZE(ThreadIdArrayView, 0x34);

struct ArchiveFileDeviceView {
    sead::ListNode mListNode;
    gptr<void> mListData;
    gptr<void> mList;
    u8 mDisposer[0x0c];
    gptr<const void> mDisposerVtable;
    sead::FixedSafeString<32> mDriveName;
    u8 mPermission;
    BOTW_PAD(0x4d, 0x03);
    gptr<const void> mVtable;
    gptr<void> mArchive;
};
BOTW_CHECK_SIZE(ArchiveFileDeviceView, 0x58);
BOTW_CHECK_OFFSET(ArchiveFileDeviceView, mDisposerVtable, 0x1c);
BOTW_CHECK_OFFSET(ArchiveFileDeviceView, mDriveName, 0x20);
BOTW_CHECK_OFFSET(ArchiveFileDeviceView, mVtable, 0x50);

struct CounterView {
    BOTW_PAD(0x00, 0x08);
    gptr<const void> mVtable;
    be<u32> mUnknown0c;
};
BOTW_CHECK_SIZE(CounterView, 0x10);

class ResourceMgrTask {
  public:
    // Allocates the object if self is null.
    static ResourceMgrTask* construct(ResourceMgrTask* self, const sead::TaskConstructArg& arg);

    void* makeResourceLoadingThread(sead::Heap* heap, s32 is_control);
    bool dropSFromExtensionIfNeeded(const sead::SafeString& path, sead::BufferedSafeString* out,
                                    s32 ext_pos, const sead::SafeString& ext);
    void systemCalc_();
    void requestDeleteUnit(gptr<ResourceUnitView>* p_unit);
    void requestClearCacheForSync(gptr<ResourceUnitView>* p_unit, bool clear_immediately,
                                  bool delete_immediately);
    ResourceUnitView* clearCachesAndGetUnit(const void* arg);

    BOTW_PAD(0x00, 0x20);
    gptr<const void> mVtable20;
    BOTW_PAD(0x24, 0x4c);
    gptr<const void> mVtable70;
    BOTW_PAD(0x74, 0x54);
    gptr<const void> mHostIONodeVtable;
    u8 mClearInstanceOnDestruction;
    be<u32> mFlags;
    u8 mCacheControlFlags;
    be<u32> mUnknownD8;
    gptr<sead::Heap> mResSystemHeap;
    gptr<void> mResourceLoadingThread;
    gptr<u8> mResourceControlThread;
    gptr<void> mResourceMemoryThread;
    gptr<void> mMovableMemoryThread;
    gptr<void> mActorCreateInitializerThreads;
    gptr<void> mResourceControlTaskMgr;
    gptr<void> mResourceMemoryTaskMgr;
    gptr<void> mControlTask;
    gptr<void> mTask1;
    gptr<void> mTask2;
    gptr<void> mClearCachesTask;
    gptr<void> mEntryFactoryBase;
    gptr<void> mDefaultEntryFactory;
    sead::Buffer<gptr<void>> mCaches;
    ThreadIdArrayView mThreadIds;
    gptr<u8> mOffsetReadBuf;
    sead::CriticalSection mSzsDecompressorCS;
    sead::CriticalSection mFactoryCS;
    DelegatePairView mUnitInitLoadFn;
    DelegateView mUnitPrepareLoadFn;
    DelegateView mUnitAdjustHeapFn;
    DelegatePairView mUnitUnloadForSyncFn;
    DelegatePairView mUnitUnloadFn;
    DelegatePairView mUnitClearCacheForSyncFn;
    DelegatePairView mUnitClearCacheFn;
    MemberDelegateView mClearAllCachesFn;
    MemberDelegateView mClearCachesFn;
    MemberDelegateView mDefragAllMemoryMgrFn;
    MemberDelegateView mLoadFn;
    MemberDelegateView mLoadCallback;
    MemberDelegateView mLoadTaskRemoveCallback;
    MemberDelegateView mCalcFn;
    MemberDelegateView mCalcArenaHeapSizeFn;
    DelegateView mUnitDelegate17;
    DelegateView mUnitDeleteFn;
    be<s32> mUnknown2bc;
    be<s32> mUnknown2c0;
    u8 mUnitPool[0x488294];
    sead::CriticalSection mUnitsCS;
    OffsetListView mUnits;
    OffsetListView mUnknownUnitList;
    gptr<void> mMainFileDevice;
    gptr<void> mOffsetReadFileDevice;
    gptr<void> mPackHandle;
    ArchiveFileDeviceView mArchiveFileDevices[3];
    sead::CriticalSection mCriticalSection2;
    be<u32> mUnknown488704;
    ObjArrayView mExtensions1;
    ObjArrayView mUncompressedExtensions;
    OffsetListView mArenas;
    sead::CriticalSection mArenasCS;
    u8 mArenaForResourceS[0xb0];
    u8 mArenaForResourceL[0xb0];
    u8 mResourceInfoContainer[0x44];
    OffsetListView mFileDevicePrefixes;
    u8 mFileDevicePrefixesLock[0x78];
    gptr<void> mTexHandleMgr;
    gptr<void> mTexHandleList;
    sead::CriticalSection mCriticalSection3;
    gptr<sead::Heap> mCompactedHeapMainSeadHeap;
    gptr<u8> mCompactedHeapMainBuffer;
    gptr<void> mCompactedHeapMain;
    gptr<u8> mCompactedHeapMip0Buffer;
    gptr<void> mCompactedHeapMip0;
    gptr<u8> mCompactedHeapMainBuffer2;
    be<u32> mCompactionCounter;
    be<u32> mUnknown488a08;
    be<u32> mUnknown488a0c;
    AnyDelegateView mCompactionThreadFn;
    gptr<void> mCompactionThread;
    CounterView mCounter;
    be<u32> mUnknown488a34;
    be<u32> mUnknown488a38;
    be<u32> mArenaIdx;
    u8 mUnknown488a40;
    be<u64> mUnknown488a48;
    u8 mSystemTask[0x74];
    sead::CriticalSection mSystemTaskCS;
    be<u64> mTickTime;
    MemberDelegateView mSystemCalcFn;
};
BOTW_CHECK_SIZE(ResourceMgrTask, 0x488b18);
BOTW_CHECK_OFFSET(ResourceMgrTask, mResourceControlThread, 0xe4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mResourceMemoryThread, 0xe8);
BOTW_CHECK_OFFSET(ResourceMgrTask, mTask1, 0x100);
BOTW_CHECK_OFFSET(ResourceMgrTask, mClearCachesTask, 0x108);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitClearCacheForSyncFn, 0x20c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mClearCachesFn, 0x23c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitDeleteFn, 0x2b4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitPool, 0x2c4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mTexHandleMgr, 0x4889a8);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUncompressedExtensions, 0x48871c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mHostIONodeVtable, 0xc8);
BOTW_CHECK_OFFSET(ResourceMgrTask, mCaches, 0x114);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitInitLoadFn, 0x1cc);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitsCS, 0x488558);
BOTW_CHECK_OFFSET(ResourceMgrTask, mArchiveFileDevices, 0x4885c0);
BOTW_CHECK_OFFSET(ResourceMgrTask, mArenaForResourceS, 0x48877c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mCompactionThreadFn, 0x488a10);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnknown488a48, 0x488a48);
BOTW_CHECK_OFFSET(ResourceMgrTask, mTickTime, 0x488b00);
BOTW_CHECK_OFFSET(ResourceMgrTask, mSystemCalcFn, 0x488b08);

} // namespace ksys::res
