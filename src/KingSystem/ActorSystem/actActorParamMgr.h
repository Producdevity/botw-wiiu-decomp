// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Physics/System/physSystemData.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Archive;

struct SimpleLoadRequest {
    BOTW_PAD(0x00, 0x04);
    be<u32> mLaneId;
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x04);
    sead::SafeString mPath;
    BOTW_PAD(0x1c, 0x34);
};
BOTW_CHECK_SIZE(SimpleLoadRequest, 0x50);

struct TempResourceLoader {
    struct InitArg {
        be<u32> raw;
    };
    BOTW_CHECK_SIZE(InitArg, 4);

    struct LoadArg {
        u8 retry_on_failure;
        u8 use_handle;
        BOTW_PAD(0x02, 0x02);
        be<u32> unk4;
        LoadRequest load_req;
        BOTW_PAD(0x58, 0x20);
    };
    BOTW_CHECK_SIZE(LoadArg, 0x78);
    BOTW_CHECK_OFFSET(LoadArg, load_req, 0x08);

    BOTW_PAD(0x00, 0x120);
};
} // namespace ksys::res

namespace ksys::act {

class ActorParam;

class ActorParamMgr {
  public:
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kSimpleLoadRequestCtor = 0x037e5dd4u;
    static constexpr u32 kPrepareLoadActorPack = 0x0371e88cu;
    static constexpr u32 kTempLoaderCtor = 0x034eeb00u;
    static constexpr u32 kTempLoaderDtor = 0x034eedf4u;
    static constexpr u32 kTempLoaderLoad = 0x034ef34cu;
    static constexpr u32 kInitTempLoader = 0x037eff94u;
    static constexpr u32 kResourceMgrTaskPtr = 0x1047c3c8u;
    static constexpr u32 kHandleLoad = 0x037e6210u;

    void init(sead::Heap* heap, sead::Heap* debug_heap);
    res::Archive* loadActorPack(res::Handle* handle, const sead::SafeString& actor_name,
                                u32 lane_id);

    BOTW_PAD(0x00, 0x24);
    gptr<ActorParam> mParams;
    BOTW_PAD(0x28, 0x80);
    gptr<sead::Heap> mDebugHeap;
    gptr<sead::Heap> mTempHeap;
    u8 mDummyHandles[0x30 * 28];
};
BOTW_CHECK_OFFSET(ActorParamMgr, mParams, 0x24);
BOTW_CHECK_OFFSET(ActorParamMgr, mDebugHeap, 0xa8);
BOTW_CHECK_OFFSET(ActorParamMgr, mTempHeap, 0xac);
BOTW_CHECK_OFFSET(ActorParamMgr, mDummyHandles, 0xb0);

} // namespace ksys::act
