// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actActorCaptureMgr.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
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

BOTW_EXPORT(0x02db33fc, &ActorCaptureMgr::loadCaptureParam);

} // namespace ksys::act
