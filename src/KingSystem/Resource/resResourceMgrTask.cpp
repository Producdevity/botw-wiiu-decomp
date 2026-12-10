// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceMgrTask.h"

#include "prim/seadSafeString.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kTaskCanSubmitRequest = 0x037d8324u;
static constexpr u32 kTaskSubmitRequest = 0x037d8690u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
static constexpr u32 kTexHandleMgrPreCalc = 0x034f59a4u;
static constexpr u32 kUpdateCompaction = 0x037ec1d8u;
static constexpr u32 kTexHandleMgrCalc = 0x034f58f0u;

static constexpr u32 kThreadIsPaused = 0x037d7204u;
static constexpr u32 kReturnFalse = 0x037fbcf8u;
static constexpr u32 kStubbedLog = 0x037fc000u;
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
#endif
} // namespace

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
            req->mDelegate = mClearCachesFn;
            req->mUserData = &*data;
            req->mUnknown14 = 0u;
            req->mUnknown18 = 0u;
            req->mName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
            req->mName.mVtable = gptr<const void>::from_raw(0x10263910u);
            req->mVtable = gptr<const void>::from_raw(0x1031f6b4u);
            {
                botw::GuestLocal<sead::SafeString> name(
                    botw::guest_rodata_cstr("ClearCaches(GetUnit)"));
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
                unit = botw::abi::call<ResourceUnitView*>(kUnitPoolTryAlloc, mUnitPool);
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
    req->mDelegate = mUnitDeleteFn;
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
    req->mDelegate = mUnitClearCacheForSyncFn;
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

BOTW_EXPORT(0x037ec2f0, &ResourceMgrTask::systemCalc_);
BOTW_EXPORT(0x037eefac, &ResourceMgrTask::requestDeleteUnit);
BOTW_EXPORT(0x037ef144, &ResourceMgrTask::requestClearCacheForSync);
BOTW_EXPORT(0x037f24e0, &ResourceMgrTask::clearCachesAndGetUnit);

} // namespace ksys::res
