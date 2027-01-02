// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceMgrTask.h"

#include <initializer_list>
#include <type_traits>

#include "prim/seadSafeString.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
static constexpr u32 kAppendWithFormat = 0x030b0f34u;
// Returns its argument.
static constexpr u32 kConvertThreadPriority = 0x030bcb98u;
static constexpr u32 kMakeControlThread = 0x037d7cf0u;
static constexpr u32 kMakeMemoryThread = 0x037d6ef4u;
static constexpr u32 kCompareExtension = 0x037f4204u;
static constexpr u32 kBlockMove = 0x04004fd0u;
static constexpr u32 kEmptyCharAddr = 0x10263a00u;
static constexpr u32 kResMgrThreadNameAddr = 0x1031fadcu;
static constexpr u32 kExtCompressed1Addr = 0x1031fd70u;
static constexpr u32 kExtCompressed2Addr = 0x1031fd7cu;
static constexpr u32 kExtCompressed3Addr = 0x1031fd88u;
static constexpr u32 kExtAppendFmtAddr = 0x1031fd78u;

static constexpr u32 kTaskCanSubmitRequest = 0x037d8324u;
static constexpr u32 kTaskSubmitRequest = 0x037d8690u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
static constexpr u32 kTexHandleMgrPreCalc = 0x034f59a4u;
static constexpr u32 kUpdateCompaction = 0x037ec1d8u;
static constexpr u32 kTexHandleMgrCalc = 0x034f58f0u;

static constexpr u32 kThreadIsPaused = 0x037d7204u;
static constexpr u32 kReturnFalse = 0x037fbcf8u;
static constexpr u32 kStubbedLog = 0x037fbff0u;
static constexpr u32 kDeleteUnit = 0x037ea740u;
static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;

static constexpr u32 kUnitIsStatusFlag8000 = 0x037f599cu;
static constexpr u32 kUnitIsStatus1 = 0x037f57acu;
static constexpr u32 kUnitGetRefCount = 0x037f56e0u;
static constexpr u32 kUnitIsStatusFlag10000 = 0x037f61f8u;
static constexpr u32 kUnitSetStatusFlag10000 = 0x037f61e8u;
static constexpr u32 kUnitRemoveTask3 = 0x037f5aa4u;
static constexpr u32 kUnitClearCacheForSync = 0x037f9f94u;
static constexpr u32 kUnitClearCache = 0x037fa180u;
static constexpr u32 kUnitGetStatus = 0x037f56e8u;
static constexpr u32 kRequestDeleteUnit = 0x037eefacu;

static constexpr u32 kUnitPoolTryAlloc = 0x038ea924u;
static constexpr u32 kUnitPoolAlloc = 0x038ea99cu;
static constexpr u32 kTaskQueueLockCtor = 0x03629268u;
static constexpr u32 kTaskQueueLockDtor = 0x036292fcu;
static constexpr u32 kTaskQueueActiveBegin = 0x036283ecu;
static constexpr u32 kTaskQueueActiveEnd = 0x03628460u;
static constexpr u32 kTaskGetLaneId = 0x037d88f4u;
static constexpr u32 kTaskRemoveFromQueue2 = 0x037d8188u;
static constexpr u32 kTaskProcessDirectly = 0x037d85a8u;
static constexpr u32 kUnitInit = 0x037f48a0u;

struct TaskRequestBuf {
    u8 mHasHandle;
    u8 mSynchronous;
    u8 mLaneId;
    u8 pad_03;
    gptr<void> mThread;
    be<u32> mUnknown08;
    gptr<void> mDelegate;
    gptr<void> mUserData;
    be<u32> mUnknown14;
    be<u32> mUnknown18;
    sead::SafeString mName;
    gptr<const void> mVtable;
};
BOTW_CHECK_SIZE(TaskRequestBuf, 0x28);

struct ControlTaskRequestBuf {
    u8 mHasHandle;
    u8 mSynchronous;
    u8 mLaneId;
    u8 pad_03;
    gptr<void> mThread;
    be<u32> mUnknown08;
    gptr<void> mDelegate;
    gptr<void> mUserData;
    be<u32> mUnknown14;
    be<u32> mUnknown18;
    sead::SafeString mName;
    gptr<const void> mVtable;
    u8 mFlag38;
    u8 pad_39[3];
    be<u32> mUnknown3c;
    be<u32> mUnknown40;
    sead::FixedSafeString<128> mPath;
    u8 mLoadReq[0x48];
};

void initControlTaskRequest(ControlTaskRequestBuf& req) {
    req.mHasHandle = 0;
    req.mSynchronous = 1;
    req.mLaneId = 0;
    req.mThread = nullptr;
    req.mUnknown08 = 0u;
    req.mDelegate = nullptr;
    req.mUserData = nullptr;
    req.mUnknown14 = 0u;
    req.mUnknown18 = 0u;
    req.mName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    req.mName.mVtable = gptr<const void>::from_raw(0x10263910u);
    req.mVtable = gptr<const void>::from_raw(0x1031f7ccu);
    req.mFlag38 = 0;
    req.mUnknown3c = 0u;
    req.mUnknown40 = 0u;
    req.mPath.mStringTop = req.mPath.mBuffer;
    req.mPath.mVtable = gptr<const void>::from_raw(0x10263950u);
    req.mPath.mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, &req.mPath);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(req.mPath.cstr()) = static_cast<char>(nul);
    req.mPath.mVtable = gptr<const void>::from_raw(0x1031f704u);
    botw::abi::call<void>(kLoadRequestCtor, req.mLoadReq);
}

static constexpr u32 kOperatorNew = 0x0308e578u;
static constexpr u32 kPtrArraySetBuffer = 0x0308ea24u;
static constexpr u32 kCalculateTaskCtor = 0x0309d500u;
static constexpr u32 kDisposerCtor = 0x030a594cu;
static constexpr u32 kCriticalSectionCtor = 0x030bb49cu;
static constexpr u32 kCriticalSectionHeapCtor = 0x030bb508u;
static constexpr u32 kReadWriteLockCtor = 0x030bc318u;
static constexpr u32 kTaskCtor = 0x037d7f88u;
static constexpr u32 kOverlayArenaCtor = 0x037ddbf0u;
static constexpr u32 kCallSystemCalc = 0x037f32b4u;
static constexpr u32 kCounterBaseCtor = 0x038e9ee0u;
static constexpr u32 kResourceInfoContainerCtor = 0x038e9fe0u;
static constexpr u32 kUnitPoolCtor = 0x038ea760u;
static constexpr u32 kGetSystemTime = 0x040050a8u;

static constexpr u32 kMemoryTaskDelegateBaseVtable = 0x1031f75cu;
static constexpr u32 kUnitDelegateVtable = 0x1031f774u;
static constexpr u32 kTaskCallbackBaseVtable = 0x1031f78cu;
static constexpr u32 kTaskCallbackVtable = 0x1031f7a4u;
static constexpr u32 kMemoryTaskDelegateVtable = 0x1031f84cu;
static constexpr u32 kLoadCallbackVtable = 0x1031f864u;
static constexpr u32 kTaskRemoveCallbackBaseVtable = 0x1031f87cu;
static constexpr u32 kTaskRemoveCallbackVtable = 0x1031f894u;

// Byte offsets of the list nodes within the elements.
static constexpr s32 kUnitListNodeOffset = 0x84;
static constexpr s32 kUnknownUnitListNodeOffset = 0x128;

struct ResMgrHeapArray {
    gptr<sead::Heap> mHeaps[5];
    be<s32> mPrimaryIndex;
};
BOTW_CHECK_OFFSET(ResMgrHeapArray, mPrimaryIndex, 0x14);

sead::Heap* getPrimaryHeap(const sead::TaskConstructArg& arg) {
    const ResMgrHeapArray* const heaps = reinterpret_cast<const gptr<ResMgrHeapArray>&>(arg);
    return heaps->mHeaps[static_cast<s32>(heaps->mPrimaryIndex)];
}

// Returns the address of a field with the 32-bit arithmetic of the original. It is null if the
// object is placed so that the field is at address zero.
template <typename T> T* guestAddressOf(T& field) {
    return botw::guest_to_host<T>(botw::host_to_guest(&field));
}

template <typename T, typename Value> void storeField(T& field, Value value) {
    *guestAddressOf(field) = value;
}

// Like the original, constructors allocate the object if they get a null pointer. They return null
// if that fails.
template <typename T> T* allocateIfNull(T* self) {
    return self ? self : botw::abi::call<T*>(kOperatorNew, static_cast<u32>(sizeof(T)));
}

template <typename T> void constructValue(T& field, std::type_identity_t<T> value) {
    if (T* const self = allocateIfNull(guestAddressOf(field)))
        *self = value;
}

void constructBuffer(sead::Buffer<gptr<void>>& field) {
    auto* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->mSize = 0;
    self->mBuffer = nullptr;
}

void constructDelegate(DelegateView& field, u32 vtable) {
    DelegateView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(vtable);
    self->mInstance = nullptr;
}

void constructDelegatePair(DelegatePairView& field) {
    constructDelegate(field.mFn, kUnitDelegateVtable);
    constructDelegate(field.mCallback, kTaskCallbackVtable);
}

void constructMemberDelegate(MemberDelegateView& field, u32 base_vtable, u32 vtable) {
    MemberDelegateView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(base_vtable);
    self->mInstance = nullptr;
    self->mThisAdjustment = s16{0};
    self->mVirtualIndex = s16{0};
    self->mFunction = 0u;
    self->mVtable = gptr<const void>::from_raw(vtable);
}

void constructAnyDelegate(AnyDelegateView& field) {
    AnyDelegateView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(0x1031f9b4u);
    self->mIsUnbound = 1u;
}

void constructOffsetList(OffsetListView& field) {
    OffsetListView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    sead::ListNode* const start_end = &self->mList.mStartEnd;
    start_end->mPrev = start_end;
    start_end->mNext = start_end;
    self->mList.mCount = 0;
    self->mOffset = -1;
}

void initObjArray(ObjArrayView& array) {
    array.mPtrNum = 0;
    array.mPtrNumMax = 0;
    array.mPtrs = nullptr;
    array.mFreeListHead = nullptr;
    array.mFreeListWork = nullptr;
}

void constructObjArray(ObjArrayView& field) {
    if (ObjArrayView* const self = allocateIfNull(guestAddressOf(field)))
        initObjArray(*self);
}

void constructThreadIdArray(ThreadIdArrayView& field) {
    ThreadIdArrayView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    initObjArray(self->mArray);
    self->mArray.mFreeListHead = self->mWork;
    for (s32 i = 0; i < ThreadIdArrayView::kCapacity - 1; ++i)
        self->mWork[i] = &self->mWork[i + 1];
    self->mWork[ThreadIdArrayView::kCapacity - 1] = nullptr;
    self->mArray.mFreeListWork = self->mWork;
    botw::abi::call<void>(kPtrArraySetBuffer, self, ThreadIdArrayView::kCapacity, self->mPtrBuffer);
}

void setDriveName(sead::FixedSafeString<32>& drive_name, const sead::SafeString& name) {
    const u32 dst = drive_name.mStringTop.raw();
    name.callAssureTermination();
    const u32 src = name.mStringTop.raw();
    if (dst == src)
        return;
    s32 length = name.calcLength();
    if (length >= drive_name.mBufferSize)
        length = drive_name.mBufferSize - 1;
    botw::abi::call<void>(kBlockMove, dst, src, length, 0u);
    *botw::guest_to_host<u8>(dst + static_cast<u32>(length)) =
        *botw::guest_to_host<u8>(kEmptyCharAddr);
}

void constructArchiveFileDevice(ArchiveFileDeviceView& field) {
    ArchiveFileDeviceView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    const botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("arc"));

    self->mListNode.mPrev = nullptr;
    self->mListNode.mNext = nullptr;
    self->mListData = self;
    self->mList = nullptr;
    botw::abi::call<void>(kDisposerCtor, self->mDisposer);
    self->mVtable = gptr<const void>::from_raw(0x1025f928u);
    self->mDisposerVtable = gptr<const void>::from_raw(0x1025fa20u);

    sead::FixedSafeString<32>& drive_name = self->mDriveName;
    drive_name.mStringTop = drive_name.mBuffer;
    drive_name.mVtable = gptr<const void>::from_raw(0x10263950u);
    drive_name.mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringInit, &drive_name);
    drive_name.mVtable = gptr<const void>::from_raw(0x1031f564u);
    *botw::guest_to_host<u8>(drive_name.mStringTop.raw()) =
        *botw::guest_to_host<u8>(kEmptyCharAddr);
    drive_name.mVtable = gptr<const void>::from_raw(0x1031f594u);
    self->mPermission = 1;
    setDriveName(drive_name, *name);

    self->mArchive = nullptr;
    self->mDisposerVtable = gptr<const void>::from_raw(0x1025f814u);
    self->mVtable = gptr<const void>::from_raw(0x1025f6fcu);
}

void constructCounter(CounterView& field, sead::Heap* heap) {
    CounterView* const self = allocateIfNull(guestAddressOf(field));
    if (!self)
        return;
    botw::abi::call<void>(kCounterBaseCtor, self, heap);
    self->mUnknown0c = 0u;
    self->mVtable = gptr<const void>::from_raw(0x1031f8acu);
}

void constructCriticalSection(sead::CriticalSection& field) {
    botw::abi::call<void>(kCriticalSectionCtor, guestAddressOf(field));
}
#endif
} // namespace

ResourceMgrTask* ResourceMgrTask::construct(ResourceMgrTask* self,
                                            const sead::TaskConstructArg& arg) {
#if BOTW_GUEST_LAYOUT
    self = allocateIfNull(self);
    if (!self)
        return nullptr;

    botw::abi::call<void>(kCalculateTaskCtor, self, &arg,
                          botw::guest_rodata_cstr("res::ResourceMgrTask"));
    storeField(self->mVtable70, gptr<const void>::from_raw(0x1031fe80u));
    storeField(self->mVtable20, gptr<const void>::from_raw(0x1031ff38u));
    storeField(self->mHostIONodeVtable, gptr<const void>::from_raw(0x1031ff48u));
    storeField(self->mClearInstanceOnDestruction, u8{0});

    constructValue(self->mFlags, 0u);
    constructValue(self->mCacheControlFlags, u8{0});
    storeField(self->mUnknownD8, 0u);
    // mResourceMemoryTaskMgr is left uninitialized.
    storeField(self->mResSystemHeap, nullptr);
    storeField(self->mResourceLoadingThread, nullptr);
    storeField(self->mResourceControlThread, nullptr);
    storeField(self->mResourceMemoryThread, nullptr);
    storeField(self->mMovableMemoryThread, nullptr);
    storeField(self->mActorCreateInitializerThreads, nullptr);
    storeField(self->mResourceControlTaskMgr, nullptr);
    storeField(self->mControlTask, nullptr);
    storeField(self->mTask1, nullptr);
    storeField(self->mTask2, nullptr);
    storeField(self->mClearCachesTask, nullptr);
    storeField(self->mEntryFactoryBase, nullptr);
    storeField(self->mDefaultEntryFactory, nullptr);
    constructBuffer(self->mCaches);
    constructThreadIdArray(self->mThreadIds);
    storeField(self->mOffsetReadBuf, nullptr);
    botw::abi::call<void>(kCriticalSectionHeapCtor, guestAddressOf(self->mSzsDecompressorCS),
                          getPrimaryHeap(arg));
    constructCriticalSection(self->mFactoryCS);

    constructDelegatePair(self->mUnitInitLoadFn);
    constructDelegate(self->mUnitPrepareLoadFn, kUnitDelegateVtable);
    constructDelegate(self->mUnitAdjustHeapFn, kUnitDelegateVtable);
    constructDelegatePair(self->mUnitUnloadForSyncFn);
    constructDelegatePair(self->mUnitUnloadFn);
    constructDelegatePair(self->mUnitClearCacheForSyncFn);
    constructDelegatePair(self->mUnitClearCacheFn);
    for (auto* fn : {&self->mClearAllCachesFn, &self->mClearCachesFn, &self->mDefragAllMemoryMgrFn,
                     &self->mLoadFn})
        constructMemberDelegate(*fn, kMemoryTaskDelegateBaseVtable, kMemoryTaskDelegateVtable);
    constructMemberDelegate(self->mLoadCallback, kTaskCallbackBaseVtable, kLoadCallbackVtable);
    constructMemberDelegate(self->mLoadTaskRemoveCallback, kTaskRemoveCallbackBaseVtable,
                            kTaskRemoveCallbackVtable);
    for (auto* fn : {&self->mCalcFn, &self->mCalcArenaHeapSizeFn})
        constructMemberDelegate(*fn, kMemoryTaskDelegateBaseVtable, kMemoryTaskDelegateVtable);
    constructDelegate(self->mUnitDelegate17, kUnitDelegateVtable);
    constructDelegate(self->mUnitDeleteFn, kUnitDelegateVtable);
    storeField(self->mUnknown2bc, -1);
    storeField(self->mUnknown2c0, 0);

    botw::abi::call<void>(kUnitPoolCtor, guestAddressOf(self->mUnitPool));
    constructCriticalSection(self->mUnitsCS);
    constructOffsetList(self->mUnits);
    constructOffsetList(self->mUnknownUnitList);
    storeField(self->mMainFileDevice, nullptr);
    storeField(self->mOffsetReadFileDevice, nullptr);
    storeField(self->mPackHandle, nullptr);
    for (ArchiveFileDeviceView& device : self->mArchiveFileDevices)
        constructArchiveFileDevice(device);
    constructCriticalSection(self->mCriticalSection2);

    storeField(self->mUnknown488704, 0u);
    constructObjArray(self->mExtensions1);
    constructObjArray(self->mUncompressedExtensions);
    constructOffsetList(self->mArenas);
    constructCriticalSection(self->mArenasCS);
    botw::abi::call<void>(kOverlayArenaCtor, guestAddressOf(self->mArenaForResourceS));
    botw::abi::call<void>(kOverlayArenaCtor, guestAddressOf(self->mArenaForResourceL));
    botw::abi::call<void>(kResourceInfoContainerCtor, guestAddressOf(self->mResourceInfoContainer));
    constructOffsetList(self->mFileDevicePrefixes);
    botw::abi::call<void>(kReadWriteLockCtor, guestAddressOf(self->mFileDevicePrefixesLock));

    storeField(self->mTexHandleMgr, nullptr);
    storeField(self->mTexHandleList, nullptr);
    constructCriticalSection(self->mCriticalSection3);
    storeField(self->mCompactedHeapMainSeadHeap, nullptr);
    storeField(self->mCompactedHeapMainBuffer, nullptr);
    storeField(self->mCompactedHeapMain, nullptr);
    storeField(self->mCompactedHeapMip0Buffer, nullptr);
    storeField(self->mCompactedHeapMip0, nullptr);
    storeField(self->mCompactedHeapMainBuffer2, nullptr);
    constructValue(self->mCompactionCounter, 0u);
    constructValue(self->mUnknown488a08, 0u);
    constructValue(self->mUnknown488a0c, 0u);
    constructAnyDelegate(self->mCompactionThreadFn);
    storeField(self->mCompactionThread, nullptr);
    constructCounter(self->mCounter, getPrimaryHeap(arg));
    constructValue(self->mUnknown488a34, 1u);
    storeField(self->mUnknown488a38, 0u);
    storeField(self->mArenaIdx, 0u);
    storeField(self->mUnknown488a40, u8{1});
    storeField(self->mUnknown488a48, u64{500});
    botw::abi::call<void>(kTaskCtor, guestAddressOf(self->mSystemTask), getPrimaryHeap(arg));
    constructCriticalSection(self->mSystemTaskCS);
    storeField(self->mTickTime, botw::abi::call<u64>(kGetSystemTime));
    constructMemberDelegate(self->mSystemCalcFn, kMemoryTaskDelegateBaseVtable,
                            kMemoryTaskDelegateVtable);

    storeField(self->mArenas.mOffset, 0);
    storeField(self->mUnits.mOffset, kUnitListNodeOffset);
    storeField(self->mUnknownUnitList.mOffset, kUnknownUnitListNodeOffset);
    storeField(self->mSystemCalcFn.mInstance, self);
    storeField(self->mSystemCalcFn.mThisAdjustment, s16{0});
    storeField(self->mSystemCalcFn.mVirtualIndex, s16{-1});
    storeField(self->mSystemCalcFn.mFunction, kCallSystemCalc);
    storeField(self->mFileDevicePrefixes.mOffset, 0);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void* ResourceMgrTask::makeResourceLoadingThread(sead::Heap* heap, s32 is_control) {
#if BOTW_GUEST_LAYOUT
    const u32 size = is_control != 0 ? 0x138u : 0x130u;
    void* mem = botw::abi::call<void*>(kOperatorNewHeap, size, heap, 4u);
    if (!mem)
        return nullptr;
    const botw::GuestLocal<sead::SafeString> name(
        sead::SafeString::fromGuestAddr(kResMgrThreadNameAddr));
    const s32 priority = botw::abi::call<s32>(kConvertThreadPriority, 0x13);
    const u32 ctor = is_control != 0 ? kMakeControlThread : kMakeMemoryThread;
    return botw::abi::call<void*>(ctor, mem, name.ptr(), heap, priority, 0u, 0x7fffffffu, 0xa000u,
                                  0x20u);
#else
    (void)heap;
    (void)is_control;
    return nullptr;
#endif
}

bool ResourceMgrTask::dropSFromExtensionIfNeeded(const sead::SafeString& path,
                                                 sead::BufferedSafeString* out, s32 ext_pos,
                                                 const sead::SafeString& ext) {
#if BOTW_GUEST_LAYOUT
    const botw::GuestLocal<sead::SafeString> ext1(
        sead::SafeString::fromGuestAddr(kExtCompressed1Addr));
    const botw::GuestLocal<sead::SafeString> ext2(
        sead::SafeString::fromGuestAddr(kExtCompressed2Addr));
    const botw::GuestLocal<sead::SafeString> ext3(
        sead::SafeString::fromGuestAddr(kExtCompressed3Addr));

    const bool is_compressed = ext.isEqual(*ext1) || ext.isEqual(*ext2) || ext.isEqual(*ext3);
    if (is_compressed) {
        const u32 dst_raw = out->mStringTop.raw();
        s32 copy_len = ext_pos;
        if (copy_len < 0)
            copy_len = path.calcLength();
        const s32 buf_size = static_cast<s32>(out->mBufferSize);
        if (copy_len >= buf_size)
            copy_len = buf_size - 1;
        const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
        if (copy_len > 0) {
            path.callAssureTermination();
            botw::abi::call<void>(kBlockMove, dst_raw, path.mStringTop.raw(),
                                  static_cast<u32>(copy_len), 0u);
            *botw::guest_to_host<u8>(dst_raw + static_cast<u32>(copy_len)) = nul;
        }
        const s32 ext_len = ext.calcLength();
        const u32 tail_addr = ext_len > 0 ? ext.mStringTop.raw() + 1u : kEmptyCharAddr;
        botw::abi::call<void>(kAppendWithFormat, out, kExtAppendFmtAddr, tail_addr);
        return true;
    }

    const ObjArrayView* const ext_arr = &mUncompressedExtensions;
    const s32 count = static_cast<s32>(ext_arr->mPtrNum);
    if (count == 0)
        return false;

    s32 low = 0;
    s32 high = count - 1;
    while (low < high) {
        const s32 mid = static_cast<s32>(static_cast<u32>(low) + static_cast<u32>(high)) / 2;
        const s32 cmp =
            botw::abi::call<s32>(kCompareExtension, static_cast<void*>(ext_arr->mPtrs[mid]), &ext);
        if (cmp < 0)
            low = mid + 1;
        else if (cmp > 0)
            high = mid;
        else
            return mid != -1;
    }

    if (botw::abi::call<s32>(kCompareExtension, static_cast<void*>(ext_arr->mPtrs[low]), &ext) == 0)
        return low != -1;
    return false;
#else
    (void)path;
    (void)out;
    (void)ext_pos;
    (void)ext;
    return false;
#endif
}

ResourceUnitView* ResourceMgrTask::clearCachesAndGetUnit(const void* arg) {
#if BOTW_GUEST_LAYOUT
    struct TaskQueueLockBuf {
        u8 data[0x10];
    };
    struct RobustIter {
        gptr<void> cur;
        gptr<u8> next_node;
        be<u32> node_offset;
    };
    struct ClearCachesTaskDataBuf {
        gptr<const void> vtable;
        u8 flag_04;
        u8 pad_05[3];
        be<s32> max_count;
        sead::SafeString name;
    };

    auto* unit = botw::abi::call<ResourceUnitView*>(kUnitPoolTryAlloc, mUnitPool);
    if (!unit) {
        {
            botw::GuestLocal<TaskQueueLockBuf> lock;
            botw::abi::call<void>(kTaskQueueLockCtor, &*lock);
            auto* queue = static_cast<void*>(
                *reinterpret_cast<gptr<void>*>(mResourceControlThread.get() + 0x12c));
            botw::GuestLocal<RobustIter> it;
            botw::GuestLocal<RobustIter> end;
            botw::abi::call<void>(kTaskQueueActiveBegin, &*it, queue, &*lock);
            botw::abi::call<void>(kTaskQueueActiveEnd, &*end, queue);
            while (it->cur != end->cur) {
                if (botw::abi::call<u32>(kTaskGetLaneId, static_cast<void*>(it->cur)) < 5u)
                    break;
                botw::abi::call<void>(kTaskRemoveFromQueue2, static_cast<void*>(it->cur));
                botw::abi::call<void>(kTaskProcessDirectly, static_cast<void*>(it->cur),
                                      static_cast<void*>(mResourceControlThread));
                const u32 next_addr = it->next_node.raw();
                it->cur = gptr<void>::from_raw(next_addr - static_cast<u32>(it->node_offset));
                it->next_node = *botw::guest_to_host<gptr<u8>>(next_addr + 4u);
            }
            unit = botw::abi::call<ResourceUnitView*>(kUnitPoolTryAlloc, mUnitPool);
            botw::abi::call<void>(kTaskQueueLockDtor, &*lock, 2);
        }
        if (!unit) {
            botw::GuestLocal<ClearCachesTaskDataBuf> data;
            data->vtable = gptr<const void>::from_raw(0x1031f82cu);
            data->flag_04 = 1;
            data->max_count = 100;
            data->name.mStringTop = gptr<const char>::from_raw(0x10263a00u);
            data->name.mVtable = gptr<const void>::from_raw(0x10263910u);

            botw::GuestLocal<TaskRequestBuf> req;
            req->mHasHandle = 1;
            req->mSynchronous = 1;
            req->mLaneId = 8;
            req->mThread = mResourceMemoryThread;
            req->mUnknown08 = 0u;
            req->mDelegate = &mClearCachesFn;
            req->mUserData = &*data;
            req->mUnknown14 = 0u;
            req->mUnknown18 = 0u;
            req->mName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
            req->mName.mVtable = gptr<const void>::from_raw(0x10263910u);
            req->mVtable = gptr<const void>::from_raw(0x1031f6b4u);
            {
                botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("ClearCaches"));
                botw::abi::call<void>(kSafeStringCopy, &req->mName, &*name);
            }
            botw::abi::call<void>(kTaskSubmitRequest, static_cast<void*>(mClearCachesTask), &*req);

            unit = botw::abi::call<ResourceUnitView*>(kUnitPoolTryAlloc, mUnitPool);
            if (!unit) {
                botw::GuestLocal<TaskQueueLockBuf> lock;
                botw::abi::call<void>(kTaskQueueLockCtor, &*lock);
                auto* queue = static_cast<void*>(
                    *reinterpret_cast<gptr<void>*>(mResourceControlThread.get() + 0x12c));
                botw::GuestLocal<RobustIter> it;
                botw::GuestLocal<RobustIter> end;
                botw::abi::call<void>(kTaskQueueActiveBegin, &*it, queue, &*lock);
                botw::abi::call<void>(kTaskQueueActiveEnd, &*end, queue);
                while (it->cur != end->cur) {
                    if (botw::abi::call<u32>(kTaskGetLaneId, static_cast<void*>(it->cur)) < 5u)
                        break;
                    botw::abi::call<void>(kTaskRemoveFromQueue2, static_cast<void*>(it->cur));
                    botw::abi::call<void>(kTaskProcessDirectly, static_cast<void*>(it->cur),
                                          static_cast<void*>(mResourceControlThread));
                    const u32 next_addr = it->next_node.raw();
                    it->cur = gptr<void>::from_raw(next_addr - static_cast<u32>(it->node_offset));
                    it->next_node = *botw::guest_to_host<gptr<u8>>(next_addr + 4u);
                }
                unit = botw::abi::call<ResourceUnitView*>(kUnitPoolAlloc, mUnitPool);
                botw::abi::call<void>(kTaskQueueLockDtor, &*lock, 2);
            }
        }
    }
    const u32 init_arg = static_cast<u32>(*reinterpret_cast<const be<u32>*>(arg));
    if (!botw::abi::call<bool>(kUnitInit, unit, init_arg))
        unit = nullptr;
    return unit;
#else
    (void)arg;
    return nullptr;
#endif
}

void ResourceMgrTask::systemCalc_() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<bool>(kTaskCanSubmitRequest, static_cast<void*>(mTask1))) {
        botw::GuestLocal<TaskRequestBuf> req;
        req->mHasHandle = 0;
        req->mSynchronous = 0;
        req->mLaneId = 6;
        req->mThread = static_cast<void*>(mResourceControlThread);
        req->mUnknown08 = 0u;
        req->mDelegate = nullptr;
        req->mUserData = nullptr;
        req->mUnknown14 = 0u;
        req->mUnknown18 = 0u;
        req->mName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        req->mName.mVtable = gptr<const void>::from_raw(0x10263910u);
        req->mVtable = gptr<const void>::from_raw(0x1031f6b4u);
        botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("res::System::calc"));
        botw::abi::call<void>(kSafeStringCopy, &req->mName, &*name);
        botw::abi::call<void>(kTaskSubmitRequest, static_cast<void*>(mTask1), &*req);
    }
    botw::abi::call<void>(kTexHandleMgrPreCalc, static_cast<void*>(mTexHandleMgr));
    botw::abi::call<void>(kUpdateCompaction, this);
    botw::abi::call<void>(kTexHandleMgrCalc, static_cast<void*>(mTexHandleMgr));
#endif
}

void ResourceMgrTask::requestDeleteUnit(gptr<ResourceUnitView>* p_unit) {
#if BOTW_GUEST_LAYOUT
    if (!p_unit || *p_unit == nullptr) {
        botw::abi::call<void>(kStubbedLog);
        return;
    }

    if (botw::abi::call<bool>(kThreadIsPaused, static_cast<void*>(mResourceControlThread))) {
        if (botw::abi::call<bool>(kReturnFalse))
            botw::abi::call<void>(kStubbedLog);
        botw::abi::call<void>(kDeleteUnit, this, p_unit, false);
        *p_unit = nullptr;
        return;
    }

    botw::GuestLocal<ControlTaskRequestBuf> req;
    initControlTaskRequest(*req);
    req->mHasHandle = 0;
    req->mSynchronous = 0;
    req->mLaneId = 5;
    req->mThread = static_cast<void*>(mResourceControlThread);
    req->mDelegate = &mUnitDeleteFn;
    {
        botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("DeleteUnit"));
        botw::abi::call<void>(kSafeStringCopy, &req->mName, &*name);
    }
    auto* unit = static_cast<ResourceUnitView*>(*p_unit);
    req->mUserData = unit;
    botw::abi::call<void>(kTaskSubmitRequest, unit->mTask1, &*req);
    botw::abi::call<void>(kLoadRequestDtor, req->mLoadReq, 0);
    *p_unit = nullptr;
#else
    (void)p_unit;
#endif
}

void ResourceMgrTask::requestClearCacheForSync(gptr<ResourceUnitView>* p_unit,
                                               bool clear_immediately, bool delete_immediately) {
#if BOTW_GUEST_LAYOUT
    if (!p_unit || *p_unit == nullptr ||
        !botw::abi::call<bool>(kUnitIsStatusFlag8000, static_cast<ResourceUnitView*>(*p_unit))) {
        botw::abi::call<void>(kStubbedLog);
        return;
    }

    if (botw::abi::call<bool>(kUnitIsStatus1, static_cast<ResourceUnitView*>(*p_unit)))
        return;

    auto* unit = static_cast<ResourceUnitView*>(*p_unit);
    if (unit->mCache == nullptr)
        return;

    if (botw::abi::call<s32>(kUnitGetRefCount, unit) > 0)
        return;

    if (botw::abi::call<bool>(kUnitIsStatusFlag10000, static_cast<ResourceUnitView*>(*p_unit))) {
        botw::abi::call<void>(kStubbedLog);
        return;
    }

    botw::abi::call<void>(kUnitSetStatusFlag10000, static_cast<ResourceUnitView*>(*p_unit));

    if (clear_immediately) {
        botw::abi::call<void>(kUnitRemoveTask3, static_cast<ResourceUnitView*>(*p_unit));
        botw::abi::call<void>(kUnitClearCacheForSync, static_cast<ResourceUnitView*>(*p_unit),
                              true);
        botw::abi::call<void>(kUnitClearCache, static_cast<ResourceUnitView*>(*p_unit), nullptr);
        botw::abi::call<s32>(kUnitGetStatus, static_cast<ResourceUnitView*>(*p_unit));
        botw::GuestLocal<gptr<ResourceUnitView>> ptr(*p_unit);
        if (delete_immediately)
            botw::abi::call<void>(kDeleteUnit, this, &*ptr, true);
        else
            botw::abi::call<void>(kRequestDeleteUnit, this, &*ptr);
        *p_unit = nullptr;
        return;
    }

    botw::GuestLocal<ControlTaskRequestBuf> req;
    initControlTaskRequest(*req);
    req->mHasHandle = 1;
    req->mSynchronous = 1;
    req->mLaneId = 4;
    req->mThread = static_cast<void*>(mResourceControlThread);
    req->mDelegate = &mUnitClearCacheForSyncFn;
    req->mUserData = static_cast<ResourceUnitView*>(*p_unit);
    {
        botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("ClearCache(ForSync)"));
        botw::abi::call<void>(kSafeStringCopy, &req->mName, &*name);
    }
    auto* cur_unit = static_cast<ResourceUnitView*>(*p_unit);
    botw::abi::call<void>(kTaskSubmitRequest, cur_unit->mTask3, &*req);
    botw::abi::call<void>(kLoadRequestDtor, req->mLoadReq, 0);
    *p_unit = nullptr;
#else
    (void)p_unit;
    (void)clear_immediately;
    (void)delete_immediately;
#endif
}

BOTW_EXPORT(0x037e94e4, &ResourceMgrTask::construct);
BOTW_EXPORT(0x037ea588, &ResourceMgrTask::makeResourceLoadingThread);
BOTW_EXPORT(0x037ec2f0, &ResourceMgrTask::systemCalc_);
BOTW_EXPORT(0x037eefac, &ResourceMgrTask::requestDeleteUnit);
BOTW_EXPORT(0x037ef144, &ResourceMgrTask::requestClearCacheForSync);
BOTW_EXPORT(0x037f050c, &ResourceMgrTask::dropSFromExtensionIfNeeded);
BOTW_EXPORT(0x037f24e0, &ResourceMgrTask::clearCachesAndGetUnit);

} // namespace ksys::res
