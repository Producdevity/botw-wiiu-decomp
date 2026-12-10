// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actActorParamMgr.h"

namespace ksys::act {

res::Archive* ActorParamMgr::loadActorPack(res::Handle* handle, const sead::SafeString& actor_name,
                                           u32 lane_id) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 128;
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(kBufferedAssureTerm, path.ptr());
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(path->cstr()) = static_cast<char>(nul);
    path->mVtable = gptr<const void>::from_raw(0x1030bd38u);

    botw::GuestLocal<res::TempResourceLoader::LoadArg> arg;
    arg->use_handle = 1;
    arg->retry_on_failure = 1;
    arg->unk4 = 0u;
    botw::abi::call<void>(kLoadRequestCtor, &arg->load_req);
    arg->retry_on_failure = 1;
    arg->use_handle = 1;

    if (!botw::abi::call<bool>(kPrepareLoadActorPack, this, path.ptr(), &arg->load_req, &actor_name,
                               lane_id)) {
        botw::abi::call<void>(kLoadRequestDtor, &arg->load_req, 0u);
        return nullptr;
    }

    auto* arg_path =
        botw::guest_to_host<sead::SafeString>(botw::host_to_guest(&arg->load_req) + 0x48u);
    botw::abi::call<void>(kSafeStringAssign, arg_path, path.ptr());

    botw::GuestLocal<res::TempResourceLoader> loader;
    botw::abi::call<void>(kTempLoaderCtor, loader.ptr());
    {
        botw::GuestLocal<res::TempResourceLoader::InitArg> init_arg;
        init_arg->raw = 0u;
        void* res_mgr = botw::guest_to_host<gptr<void>>(kResourceMgrTaskPtr)->get();
        botw::abi::call<void>(kInitTempLoader, res_mgr, loader.ptr(), init_arg.ptr());
    }
    botw::abi::call<void>(kTempLoaderLoad, loader.ptr(), arg.ptr());

    botw::GuestLocal<res::SimpleLoadRequest> req;
    botw::abi::call<void>(kSimpleLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x1030d370u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    botw::abi::call<void>(kSafeStringAssign, &req->mPath, path.ptr());
    req->mLaneId = 2u;

    void* res = botw::abi::call<void*>(kHandleLoad, handle, path.ptr(), req.ptr(), 0u);

    auto* guard = botw::guest_to_host<be<u32>>(0x10490becu);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x10492658u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = 0x1030bf38u;
    }
    if (res) {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(res));
        const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
        if (!botw::abi::call<bool>(check_fn, res, typeinfo))
            res = nullptr;
    }

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
    botw::abi::call<void>(kTempLoaderDtor, loader.ptr(), 2u);
    botw::abi::call<void>(kLoadRequestDtor, &arg->load_req, 0u);
    return static_cast<res::Archive*>(res);
#else
    (void)handle;
    (void)actor_name;
    (void)lane_id;
    return nullptr;
#endif
}

BOTW_EXPORT(0x0371e954, &ActorParamMgr::loadActorPack);

} // namespace ksys::act
