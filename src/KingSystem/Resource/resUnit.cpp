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

#if BOTW_GUEST_LAYOUT
constexpr u32 kResourceMgrTaskInstance = 0x1047c3c8u;
constexpr u32 kUpdateArenaSizes = 0x037f5cf8u;
constexpr u32 kSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
constexpr u32 kLoadRequestDtor = 0x037e5be8u;
constexpr u32 kSubmitRequest = 0x037d8690u;
#endif

} // namespace

class ResourceUnit {
  public:
    void adjustHeapAndArena();

    BOTW_PAD(0x00, 0x08);
    be<u32> mStatusFlags;
    BOTW_PAD(0x0c, 0xf4);
    u8 mTask2[4];
};
BOTW_CHECK_OFFSET(ResourceUnit, mStatusFlags, 0x08);
BOTW_CHECK_OFFSET(ResourceUnit, mTask2, 0x100);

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

BOTW_EXPORT(0x037f5da0, &ResourceUnit::adjustHeapAndArena);

} // namespace ksys::res
