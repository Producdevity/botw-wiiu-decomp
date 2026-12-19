// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldManager.h"

#include "prim/seadSafeString.h"

namespace ksys::world {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kOperatorNew = 0x0308e578u;
static constexpr u32 kParamIOCtor = 0x03ad3140u;
static constexpr u32 kResHandleCtor = 0x037e5ec0u;
static constexpr u32 kLoadRequestCtorArgs = 0x037e5cd4u;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kResHandleLoad = 0x037e6210u;
static constexpr u32 kJobQueueClear = 0x030df838u;
static constexpr u32 kJobQueueEnque = 0x030df7e8u;
static constexpr u32 kWorkerMgrPushJobQueue = 0x030cb7dcu;

struct ResLoadRequestBuf {
    u8 data[0x48];
};

void initDungeonEnvStrParam(agl::utl::Parameter<sead::FixedSafeString<32>>& param) {
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &param);
    param.mVtable = gptr<const void>::from_raw(0x103030d0u);
    auto& s = param.mValue;
    s.mStringTop = s.mBuffer;
    s.mVtable = gptr<const void>::from_raw(0x10263950u);
    s.mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, &s);
    s.mVtable = gptr<const void>::from_raw(0x10302b50u);
    *botw::guest_to_host<u8>(s.mStringTop.raw()) = *botw::guest_to_host<const u8>(0x10263a00u);
    s.mVtable = gptr<const void>::from_raw(0x10302b80u);
}
#endif
} // namespace

WorldInfo* WorldInfo::construct(WorldInfo* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WorldInfo*>(kOperatorNew, static_cast<u32>(sizeof(WorldInfo)));
        if (!self)
            return nullptr;
    }
    {
        botw::GuestLocal<sead::SafeString> ext;
        ext->mStringTop = gptr<const char>::from_raw(0x10303370u);
        ext->mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(kParamIOCtor, self, &*ext, 0u);
    }
    self->mParamIOVtable = gptr<const void>::from_raw(0x103031a8u);
    self->mResourceVtable = gptr<const void>::from_raw(0x10302ca8u);
    botw::abi::call<void>(kResHandleCtor, self->mHandle);
    self->mBufferSize = 0;
    self->mBufferData = nullptr;
    return self;
#else
    return self;
#endif
}

DungeonEnv* DungeonEnv::construct(DungeonEnv* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DungeonEnv*>(kOperatorNew, static_cast<u32>(sizeof(DungeonEnv)));
        if (!self)
            return nullptr;
    }
    {
        botw::GuestLocal<sead::SafeString> ext(botw::guest_rodata_cstr("dgnenv"));
        botw::abi::call<void>(kParamIOCtor, &self->mParamIO, ext.ptr(), 0u);
    }
    self->mParamIO.mVtable = gptr<const void>::from_raw(0x10303210u);
    self->mResourceVtable = gptr<const void>::from_raw(0x10302cb8u);
    botw::abi::call<void>(kResHandleCtor, self->mHandle);

    botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->mParam1d0);
    self->mParam1d0.mVtable = gptr<const void>::from_raw(0x10302fb0u);

    initDungeonEnvStrParam(self->mParam1e0);
    initDungeonEnvStrParam(self->mParam218);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mParamObj);
    self->mParamObj.mVtable = gptr<const void>::from_raw(0x10303160u);
    return self;
#else
    return self;
#endif
}

void Manager::loadWorldInfoRes() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ResLoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtorArgs, &*req, 0x2000u, 1u, false);
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("wiWorldMgr"));
        botw::abi::call<void>(kSafeStringCopy, req->data + 0x08, &*requester);
    }
    {
        botw::GuestLocal<sead::SafeString> path(botw::guest_rodata_cstr("WorldMgr/normal.bwinfo"));
        mInfoRes = botw::abi::call<void*>(kResHandleLoad, mWorldInfoResHandle, &*path, &*req);
    }
    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#endif
}

void Manager::calcManagers(sead::WorkerMgr* worker_mgr) {
#if BOTW_GUEST_LAYOUT
    if ((static_cast<u32>(mFlags) & 1u) == 0u)
        worker_mgr = nullptr;

    botw::abi::call<void>(kJobQueueClear, mJobQueue);

    const u32 count = static_cast<u32>(static_cast<s32>(mMgrs.mPtrNum));
    const u32 begin_addr = mMgrs.mPtrs.raw();
    const u32 end_addr = begin_addr + (count << 2);

    if (worker_mgr) {
        for (u32 cur = begin_addr; cur != end_addr; cur += 4u) {
            auto job = *botw::guest_to_host<gptr<JobView>>(cur);
            botw::abi::call<void>(kJobQueueEnque, mJobQueue, static_cast<JobView*>(job));
        }
        botw::GuestLocal<be<u32>> cores(7u);
        botw::GuestLocal<be<u32>> sync_type(0u);
        botw::GuestLocal<be<u32>> push_type(0u);
        botw::abi::call<void>(kWorkerMgrPushJobQueue, worker_mgr, botw::guest_rodata_cstr("calc"),
                              mJobQueue, &*cores, &*sync_type, &*push_type);
    } else {
        for (u32 cur = begin_addr; cur != end_addr; cur += 4u) {
            auto job = *botw::guest_to_host<gptr<JobView>>(cur);
            u32 invoke_fn = *botw::guest_to_host<be<u32>>(job->mVtable.raw() + 0x14u);
            botw::abi::call<void>(invoke_fn, static_cast<JobView*>(job));
        }
    }
#else
    (void)worker_mgr;
#endif
}

BOTW_EXPORT(0x03671b7c, &WorldInfo::construct);
BOTW_EXPORT(0x03671c28, &DungeonEnv::construct);
BOTW_EXPORT(0x03677574, &Manager::loadWorldInfoRes);
BOTW_EXPORT(0x03677d58, &Manager::calcManagers);

} // namespace ksys::world
