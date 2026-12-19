// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Physics/System/physSystemData.h"
#include "botw/abi.h"
#include "utility/aglParameter.h"

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor {
  public:
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mParam;
};
BOTW_CHECK_OFFSET(Actor, mParam, 0x39c);

class ActorCaptureMgr {
  public:
    struct InitArg {
        gptr<sead::Heap> heap;
    };

    static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    static constexpr u32 kDisposerCtor = 0x030a594cu;
    static constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    static constexpr u32 kActorCaptureCtor = 0x035d46b8u;
    static constexpr u32 kRegisterCaptureFactory = 0x037fbbf4u;
    static constexpr u32 kGetCapturedActorName = 0x02db32b0u;
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kFormatPath128 = 0x02db4938u;
    static constexpr u32 kResourceMgrTaskPtr = 0x1047c3c8u;
    static constexpr u32 kControlField9c0d88 = 0x037f27d0u;
    static constexpr u32 kHandleLoad = 0x037e6210u;
    static constexpr u32 kHandleGetResource = 0x037e61a8u;
    static constexpr u32 kParamObjCopy = 0x03ad50b0u;

    void init(const InitArg* arg);
    void loadCaptureParam();

    BOTW_PAD(0x00, 0x04);
    gptr<Actor> mActor;
    BOTW_PAD(0x08, 0x04);
    gptr<void> mDummyFactory;
    res::Handle mDummyFile;
    res::Handle mCaptureParamFile;
    BOTW_PAD(0x70, 0x398);
    agl::utl::IParameterObj mCameraInfoObj;
    BOTW_PAD(0x424, 0x50);
    agl::utl::IParameterObj mActorInfoObj;
    BOTW_PAD(0x490, 0xb8);
    agl::utl::IParameterObj mLightInfoObj;
};
BOTW_CHECK_OFFSET(ActorCaptureMgr, mActor, 0x04);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mDummyFactory, 0x0c);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mDummyFile, 0x10);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mCaptureParamFile, 0x40);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mCameraInfoObj, 0x408);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mActorInfoObj, 0x474);
BOTW_CHECK_OFFSET(ActorCaptureMgr, mLightInfoObj, 0x548);

} // namespace ksys::act
