// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "botw/mem.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace ksys::res {

namespace {

struct ControlTaskRequest {
    be<u8> mHasHandle;
    be<u8> mSynchronous;
    be<u8> mLaneId;
    u8 mPad03;
    gptr<void> mThread;
    be<u32> mField08;
    gptr<void> mDelegate;
    gptr<void> mUserData;
    be<u32> mField14;
    be<u32> mField18;
    sead::SafeString mName;
    be<u32> mField24;
    be<u8> mField28;
    u8 mPad29[3];
    be<u32> mField2C;
    be<u32> mField30;
    gptr<char> mPathPtr;
    be<u32> mPathVtable;
    be<s32> mPathBufSize;
    char mPathBuf[128];
    u8 mLoadRequest[0x50];
};
BOTW_CHECK_OFFSET(ControlTaskRequest, mThread, 0x04);
BOTW_CHECK_OFFSET(ControlTaskRequest, mDelegate, 0x0c);
BOTW_CHECK_OFFSET(ControlTaskRequest, mUserData, 0x10);
BOTW_CHECK_OFFSET(ControlTaskRequest, mName, 0x1c);
BOTW_CHECK_OFFSET(ControlTaskRequest, mPathPtr, 0x34);
BOTW_CHECK_OFFSET(ControlTaskRequest, mPathBuf, 0x40);
BOTW_CHECK_OFFSET(ControlTaskRequest, mLoadRequest, 0xc0);

struct LoadRequestView {
    BOTW_PAD(0x00, 0x18);
    u8 mFlag18;
    BOTW_PAD(0x19, 2);
    u8 mFlag1b;
    BOTW_PAD(0x1c, 4);
    be<u32> mField20;
    be<u32> mField24;
    be<u32> mField28;
    be<u32> mField2c;
    be<u32> mField30;
    gptr<u8> mField34;
    be<u32> mField38;
    be<u32> mField3c;
    BOTW_PAD(0x40, 4);
    be<u32> mField44;
};
BOTW_CHECK_OFFSET(LoadRequestView, mFlag18, 0x18);
BOTW_CHECK_OFFSET(LoadRequestView, mFlag1b, 0x1b);
BOTW_CHECK_OFFSET(LoadRequestView, mField20, 0x20);
BOTW_CHECK_OFFSET(LoadRequestView, mField34, 0x34);
BOTW_CHECK_OFFSET(LoadRequestView, mField3c, 0x3c);
BOTW_CHECK_OFFSET(LoadRequestView, mField44, 0x44);

struct UnitInitArg {
    u8 mFlag0;
    u8 mFlag1;
    u8 mFlag2;
    u8 mFlag3;
    u8 mFlag4;
    BOTW_PAD(0x05, 3);
    gptr<void> mField08;
    gptr<void> mField0c;
    BOTW_PAD(0x10, 4);
    be<u32> mField14;
    gptr<LoadRequestView> mReq;
    be<u32> mField1c;
    be<u32> mField20;
    sead::SafeString mPath;
};
BOTW_CHECK_OFFSET(UnitInitArg, mField08, 0x08);
BOTW_CHECK_OFFSET(UnitInitArg, mField0c, 0x0c);
BOTW_CHECK_OFFSET(UnitInitArg, mField14, 0x14);
BOTW_CHECK_OFFSET(UnitInitArg, mReq, 0x18);
BOTW_CHECK_OFFSET(UnitInitArg, mField1c, 0x1c);
BOTW_CHECK_OFFSET(UnitInitArg, mField20, 0x20);
BOTW_CHECK_OFFSET(UnitInitArg, mPath, 0x24);

struct SubRequestBuf {
    u8 data[0x50];
};

struct TaskTmpBuf {
    u8 data[0x08];
};

#if BOTW_GUEST_LAYOUT
constexpr u32 kResourceMgrTaskInstance = 0x1047c3c8u;
constexpr u32 kUpdateArenaSizes = 0x037f5cf8u;
constexpr u32 kSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kCalcStringHash = 0x030c5d30u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
constexpr u32 kSubRequestCtor = 0x037e5e60u;
constexpr u32 kLoadRequestDtor = 0x037e5be8u;
constexpr u32 kHandleLoad = 0x037e6210u;
constexpr u32 kSubmitRequest = 0x037d8690u;

[[maybe_unused]] void setBit(be<u32>& flags, u32 mask, bool cond) {
    const u32 cur = static_cast<u32>(flags);
    flags = cond ? (cur | mask) : (cur & ~mask);
}

[[maybe_unused]] void setBit8(u8& flags, u8 mask, bool cond) {
    flags = cond ? static_cast<u8>(flags | mask) : static_cast<u8>(flags & ~mask);
}

[[maybe_unused]] void copyBufferedString(sead::BufferedSafeString& dst,
                                         const sead::SafeString& src) {
    const u32 dst_raw = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_raw = src.mStringTop.raw();
    if (dst_raw == src_raw)
        return;

    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const char* p = src.cstr();
    s32 len = 0;
    if (static_cast<u8>(p[0]) != nul) {
        for (;;) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (static_cast<u8>(p[len]) == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(kOSBlockMove, botw::guest_to_host<char>(dst_raw),
                          botw::guest_to_host<const char>(src_raw), static_cast<u32>(len), 0u);
    *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) = static_cast<char>(nul);
}
#endif

} // namespace

class ResourceUnit {
  public:
    bool init(const UnitInitArg& arg);
    void adjustHeapAndArena();

    BOTW_PAD(0x00, 0x04);
    u8 mFlag04;
    u8 mFlag05;
    BOTW_PAD(0x06, 2);
    be<u32> mStatusFlags;
    be<u32> mField0c;
    be<u32> mField10;
    be<u32> mField14;
    be<u32> mField18;
    be<u32> mField1c;
    be<u32> mField20;
    u8 mArchiveHandle[0x30];
    gptr<void> mArchiveRes;
    be<u32> mField58;
    gptr<void> mField5c;
    be<u32> mField60;
    be<u32> mField64;
    be<u32> mField68;
    be<u32> mField6c;
    be<u32> mField70;
    BOTW_PAD(0x74, 0x18);
    u8 mTask1[0x74];
    u8 mTask2[0xf4];
    be<u32> mPathHash;
    sead::SafeString mPathView;
    BOTW_PAD(0x200, 0x08);
    be<u32> mField208;
    u8 mField20c[0x40];
    sead::SafeString mLoadArgName;
    be<u32> mLoadArg254;
    be<u32> mLoadArg258;
    be<u32> mLoadArg25c;
    be<u32> mLoadArg260;
    be<u32> mLoadArg264;
    be<u32> mLoadArg268;
    be<u32> mLoadArg26c;
    be<u32> mLoadArg270;
    gptr<u8> mLoadArg274;
    be<u32> mLoadArg278;
    u8 mLoadArg27c;
    BOTW_PAD(0x27d, 3);
    be<u32> mLoadArg280;
    sead::FixedSafeString<128> mPath;
    be<u32> mField310;
};
BOTW_CHECK_OFFSET(ResourceUnit, mStatusFlags, 0x08);
BOTW_CHECK_OFFSET(ResourceUnit, mArchiveHandle, 0x24);
BOTW_CHECK_OFFSET(ResourceUnit, mArchiveRes, 0x54);
BOTW_CHECK_OFFSET(ResourceUnit, mTask1, 0x8c);
BOTW_CHECK_OFFSET(ResourceUnit, mTask2, 0x100);
BOTW_CHECK_OFFSET(ResourceUnit, mPathHash, 0x1f4);
BOTW_CHECK_OFFSET(ResourceUnit, mPathView, 0x1f8);
BOTW_CHECK_OFFSET(ResourceUnit, mField208, 0x208);
BOTW_CHECK_OFFSET(ResourceUnit, mField20c, 0x20c);
BOTW_CHECK_OFFSET(ResourceUnit, mLoadArgName, 0x24c);
BOTW_CHECK_OFFSET(ResourceUnit, mLoadArg27c, 0x27c);
BOTW_CHECK_OFFSET(ResourceUnit, mPath, 0x284);
BOTW_CHECK_OFFSET(ResourceUnit, mField310, 0x310);

bool ResourceUnit::init(const UnitInitArg& arg) {
#if BOTW_GUEST_LAYOUT
    mFlag05 = 0u;
    mStatusFlags = 0u;
    mFlag04 = 0u;
    mField0c = 0u;
    mField14 = 0u;
    mField10 = arg.mField1c;
    mField18 = 0u;
    mField20 = 0u;
    mField1c = arg.mReq->mField38;
    mArchiveRes = nullptr;
    mField58 = arg.mReq->mField44;
    mField5c = arg.mField0c;
    mField60 = arg.mReq->mField2c;
    mField64 = arg.mReq->mField28;
    mField70 = 0u;
    mField6c = 0u;
    mField68 = arg.mField20;
    mField208 = 0u;
    botw::abi::call<void>(0x03627028u, mField20c);

    {
        botw::GuestLocal<sead::SafeString> empty_ss(sead::SafeString::fromGuestAddr(0x10263a00u));
        botw::abi::call<void>(kSafeStringAssign, &mLoadArgName, empty_ss.ptr());
    }
    mLoadArg254 = 0u;
    mLoadArg258 = 0u;
    mLoadArg25c = 32u;
    mLoadArg260 = 0u;
    mLoadArg264 = 0u;
    mLoadArg268 = 0u;
    mLoadArg26c = 0u;
    mLoadArg270 = 0u;
    mLoadArg274 = nullptr;
    mLoadArg278 = 0u;
    mLoadArg27c = 1u;
    mLoadArg280 = 0u;

    copyBufferedString(mPath, arg.mPath);
    mField310 = arg.mField14;

    if (static_cast<u32>(arg.mReq->mField3c) != 0u) {
        botw::GuestLocal<SubRequestBuf> sub_req;
        botw::abi::call<void>(kSubRequestCtor, sub_req.ptr());
        sub_req->data[0] = 1u;
        {
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x103202f4u));
            botw::abi::call<void>(kSafeStringAssign, sub_req->data + 8, name.ptr());
        }
        *reinterpret_cast<be<u32>*>(sub_req->data + 4) = 2u;
        *reinterpret_cast<be<u32>*>(sub_req->data + 20) = arg.mReq->mField3c;
        botw::GuestLocal<sead::SafeString> dummy_path(sead::SafeString::fromGuestAddr(0x103202f0u));
        void* res = botw::abi::call<void*>(kHandleLoad, mArchiveHandle, dummy_path.ptr(),
                                           sub_req.ptr(), 0u);
        auto* guard = botw::guest_to_host<be<u32>>(0x104867c8u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x1049160cu);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x10320160u;
        }
        if (res) {
            const u32 vtbl = *reinterpret_cast<const be<u32>*>(res);
            const u32 fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x0cu);
            if (botw::abi::call<u32>(fn, res, rtti) == 0u)
                res = nullptr;
        }
        mArchiveRes = res;
        botw::abi::call<void>(kLoadRequestDtor, sub_req.ptr(), 0);
    }

    mPath.callAssureTermination();
    mPathHash = botw::abi::call<u32>(kCalcStringHash, mPath.cstr());
    {
        botw::GuestLocal<sead::SafeString> path_ss(mPath.cstr());
        botw::abi::call<void>(kSafeStringAssign, &mPathView, path_ss.ptr());
    }
    botw::abi::call<void>(kSafeStringAssign, &mLoadArgName, &mPath);

    mLoadArg258 = 0u;
    mLoadArg254 = 0u;
    mLoadArg25c = 4u;
    mLoadArg264 = 0u;
    mLoadArg260 = arg.mReq->mField20;
    mLoadArg268 = arg.mReq->mField24;
    mLoadArg270 = arg.mReq->mField30;
    u8* factory = arg.mReq->mField34.get();
    mLoadArg274 = factory;
    mLoadArg27c = 0u;

    auto* fac_guard = botw::guest_to_host<be<u32>>(0x104867ccu);
    auto* fac_rtti = botw::guest_to_host<be<u32>>(0x10492360u);
    if (static_cast<u32>(*fac_guard) == 0u) {
        *fac_guard = 1u;
        *fac_rtti = 0x10320100u;
    }

    bool is_arc = false;
    if (factory) {
        const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(factory + 0x50));
        const u32 fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x0cu);
        if (botw::abi::call<u32>(fn, factory, fac_rtti) != 0u)
            is_arc = true;
    }
    if (!is_arc)
        is_arc = (static_cast<u32>(arg.mReq->mField3c) != 0u);

    setBit(mStatusFlags, 0x10u, static_cast<u32>(arg.mReq->mField24) != 0u);
    setBit(mStatusFlags, 0x20u, is_arc);
    setBit(mStatusFlags, 0x40u, arg.mReq->mFlag18 != 0u);

    setBit8(mFlag05, 0x01u, arg.mFlag0 != 0u);
    setBit8(mFlag05, 0x02u, arg.mFlag1 != 0u);
    setBit8(mFlag05, 0x04u, arg.mFlag2 != 0u);

    setBit(mStatusFlags, 0x20000u, arg.mFlag3 != 0u && arg.mFlag4 == 0u);
    setBit(mStatusFlags, 0x40000u, arg.mReq->mFlag1b != 0u);
    setBit(mStatusFlags, 0x01u, static_cast<u32>(arg.mField14) != 0u);
    setBit(mStatusFlags, 0x80000u, arg.mFlag4 != 0u);

    if (arg.mField08.get() != nullptr)
        botw::abi::call<void>(0x037f4860u, this, arg.mField08.get());

    {
        botw::GuestLocal<TaskTmpBuf> tmp;
        botw::abi::call<void>(0x037d7f24u, tmp.ptr());
        botw::abi::call<void>(0x037d82c8u, mTask1, tmp.ptr());
        botw::abi::call<void>(0x037d7f6cu, tmp.ptr(), 2);
    }
    {
        botw::GuestLocal<TaskTmpBuf> tmp;
        botw::abi::call<void>(0x037d7f24u, tmp.ptr());
        botw::abi::call<void>(0x037d82c8u, mTask2, tmp.ptr());
        botw::abi::call<void>(0x037d7f6cu, tmp.ptr(), 2);
    }
    botw::abi::call<void>(0x037f4868u, this);
    return true;
#else
    (void)arg;
    return true;
#endif
}

void ResourceUnit::adjustHeapAndArena() {
#if BOTW_GUEST_LAYOUT
    const u32 flags = static_cast<u32>(mStatusFlags);
    if ((flags & 1u) != 0u) {
        mStatusFlags = flags | 8u;
        return;
    }

    if ((flags & 8u) != 0u || (flags & 0x40000u) == 0u) {
        botw::abi::call<void>(kUpdateArenaSizes, this);
        return;
    }

    botw::GuestLocal<ControlTaskRequest> req;
    req->mHasHandle = 0;
    req->mSynchronous = 1;
    req->mLaneId = 0;
    req->mThread = nullptr;
    req->mField08 = 0u;
    req->mDelegate = nullptr;
    req->mUserData = nullptr;
    req->mField14 = 0u;
    req->mField18 = 0u;
    req->mName = sead::SafeString::fromGuestAddr(0x10263a00u);
    req->mField24 = 0x10320110u;
    req->mField28 = 0;
    req->mField2C = 0u;
    req->mField30 = 0u;
    req->mPathPtr = req->mPathBuf;
    req->mPathVtable = 0x10263950u;
    req->mPathBufSize = 128;
    botw::abi::call<void>(kSafeStringAssureTerm, &req->mPathPtr);
    *req->mPathPtr.get() = *botw::guest_to_host<const char>(0x10263a00u);
    req->mPathVtable = 0x1031fff8u;
    botw::abi::call<void>(kLoadRequestCtor, req->mLoadRequest);

    auto* res_mgr = botw::guest_to_host<gptr<u8>>(kResourceMgrTaskInstance)->get();
    req->mHasHandle = 0;
    req->mSynchronous = 0;
    req->mLaneId = 10;
    req->mThread = reinterpret_cast<gptr<void>*>(res_mgr + 0xe8)->get();
    req->mDelegate = res_mgr + 0x1e4;
    req->mUserData = this;

    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1032030cu));
    botw::abi::call<void>(kSafeStringAssign, &req->mName, name.ptr());

    botw::abi::call<void>(kSubmitRequest, mTask2, req.ptr());
    botw::abi::call<void>(kLoadRequestDtor, req->mLoadRequest, 0);
#endif
}

BOTW_EXPORT(0x037f48a0, &ResourceUnit::init);
BOTW_EXPORT(0x037f5da0, &ResourceUnit::adjustHeapAndArena);

} // namespace ksys::res
