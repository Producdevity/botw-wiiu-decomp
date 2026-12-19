// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actActorCaptureMgr.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
struct DummyFactory {
    gptr<void> prev;
    gptr<void> next;
    gptr<void> owner;
    gptr<void> list;
    u8 disposer[0x0c];
    gptr<const void> vtable1;
    sead::FixedSafeString<32> name;
    gptr<const void> vtable2;
    be<f32> priority;
    be<u32> block_size;
    u8 dummy_res[0x3b4];
};
BOTW_CHECK_SIZE(DummyFactory, 0x40c);
BOTW_CHECK_OFFSET(DummyFactory, disposer, 0x10);
BOTW_CHECK_OFFSET(DummyFactory, vtable1, 0x1c);
BOTW_CHECK_OFFSET(DummyFactory, name, 0x20);
BOTW_CHECK_OFFSET(DummyFactory, vtable2, 0x4c);
BOTW_CHECK_OFFSET(DummyFactory, priority, 0x50);
BOTW_CHECK_OFFSET(DummyFactory, block_size, 0x54);
BOTW_CHECK_OFFSET(DummyFactory, dummy_res, 0x58);

struct InitLoadRequest {
    BOTW_PAD(0x00, 0x08);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x0a);
    be<u8> mFlag1a;
    BOTW_PAD(0x1b, 0x35);
};
BOTW_CHECK_SIZE(InitLoadRequest, 0x50);

u32 castActorCapture(void* res) {
    auto* guard = botw::guest_to_host<be<u32>>(0x10490d04u);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x1049136cu);
    if (static_cast<u32>(*guard) == 0u) {
        *typeinfo = 0x101e9c20u;
        *guard = 1u;
    }
    if (!res)
        return 0u;
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(res));
    const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
    if (!botw::abi::call<bool>(check_fn, res, typeinfo))
        return 0u;
    return botw::host_to_guest(res) - 0x220u;
}
#endif

} // namespace

void ActorCaptureMgr::init(const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    auto* factory =
        botw::abi::call<DummyFactory*>(kOperatorNewHeap, static_cast<u32>(sizeof(DummyFactory)),
                                       static_cast<sead::Heap*>(arg->heap), 4u);
    if (factory) {
        factory->prev = nullptr;
        factory->next = nullptr;
        factory->owner = factory;
        factory->list = nullptr;
        botw::abi::call<void>(kDisposerCtor, factory->disposer);
        factory->vtable2 = gptr<const void>::from_raw(0x1027a5dcu);
        factory->vtable1 = gptr<const void>::from_raw(0x1027a614u);

        factory->name.mStringTop = factory->name.mBuffer;
        factory->name.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        factory->name.mBufferSize = 32;
        factory->name.mVtable = gptr<const void>::from_raw(0x10263950u);
        botw::abi::call<void>(kBufferedSafeStringInit, &factory->name);
        factory->name.mVtable = gptr<const void>::from_raw(0x101e9a20u);
        *botw::guest_to_host<u8>(factory->name.mStringTop.raw()) =
            *botw::guest_to_host<const u8>(0x10263a00u);
        factory->name.mVtable = gptr<const void>::from_raw(0x101e9a50u);

        factory->vtable2 = gptr<const void>::from_raw(0x1027a624u);
        factory->vtable1 = gptr<const void>::from_raw(0x1027a664u);
        factory->priority = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x101e9f04u));
        factory->vtable1 = gptr<const void>::from_raw(0x101e9bf0u);
        factory->vtable2 = gptr<const void>::from_raw(0x101e9e58u);
        factory->block_size = 0x1000u;
        factory->vtable2 = gptr<const void>::from_raw(0x101e9ea8u);
        factory->vtable1 = gptr<const void>::from_raw(0x101e9cc8u);
        botw::abi::call<void>(kActorCaptureCtor, factory->dummy_res);
        mDummyFactory = factory;
    } else {
        mDummyFactory = nullptr;
    }

    {
        botw::GuestLocal<sead::SafeString> ext(botw::guest_rodata_cstr("bactcapt"));
        botw::abi::call<void>(kRegisterCaptureFactory, factory, ext.ptr());
    }

    botw::GuestLocal<InitLoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("ActorCaptureMgr"));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag1a = 0u;
    {
        botw::GuestLocal<sead::SafeString> path(
            botw::guest_rodata_cstr("Actor/ActorCapture/Dummy.bactcapt"));
        botw::abi::call<void>(kHandleLoad, &mDummyFile, path.ptr(), req.ptr(), 0u);
    }
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#else
    (void)arg;
#endif
}

void ActorCaptureMgr::loadCaptureParam() {
#if BOTW_GUEST_LAYOUT
    if (!mActor || !mActor->mParam)
        return;

    const char* name = botw::abi::call<const char*>(kGetCapturedActorName, this);
    if (!name)
        return;

    botw::GuestLocal<res::LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x101ea200u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    botw::abi::call<void>(kFormatPath128, path.ptr(), botw::guest_to_host<const char>(0x101ea210u),
                          name);

    void* res_mgr = botw::guest_to_host<gptr<void>>(kResourceMgrTaskPtr)->get();
    botw::abi::call<void>(kControlField9c0d88, res_mgr, 0u);
    void* file = botw::abi::call<void*>(kHandleLoad, &mCaptureParamFile, path.ptr(), req.ptr(), 0u);
    u32 param_addr = castActorCapture(file);

    res_mgr = botw::guest_to_host<gptr<void>>(kResourceMgrTaskPtr)->get();
    botw::abi::call<void>(kControlField9c0d88, res_mgr, 1u);

    if (param_addr == 0u) {
        void* dummy = botw::abi::call<void*>(kHandleGetResource, &mDummyFile);
        param_addr = castActorCapture(dummy);
    }

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
    botw::abi::call<void>(kParamObjCopy, &mCameraInfoObj,
                          botw::guest_to_host<void>(param_addr + 0x240u));
    botw::abi::call<void>(kParamObjCopy, &mActorInfoObj,
                          botw::guest_to_host<void>(param_addr + 0x2acu));
    botw::abi::call<void>(kParamObjCopy, &mLightInfoObj,
                          botw::guest_to_host<void>(param_addr + 0x380u));
#endif
}

BOTW_EXPORT(0x02db0d3c, &ActorCaptureMgr::init);
BOTW_EXPORT(0x02db33fc, &ActorCaptureMgr::loadCaptureParam);

} // namespace ksys::act
