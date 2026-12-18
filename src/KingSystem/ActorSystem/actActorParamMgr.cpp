// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actActorParamMgr.h"

#include "utility/aglParameterIO.h"
#include "utility/aglParameterList.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kCreateExpHeap = 0x03625220u;
constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
constexpr u32 kOperatorNewArrayHeap = 0x0308e5b4u;
constexpr u32 kVecCtorWithDtor = 0x0420cb94u;
constexpr u32 kIDisposerCtor = 0x030a594cu;
constexpr u32 kRegisterFactory = 0x037fbbf4u;
constexpr u32 kResourceBaseCtor = 0x037e591cu;
constexpr u32 kGetGeneralParamListSize = 0x037720e8u;
constexpr u32 kLocalSafeStringCtor = 0x03722a58u;
constexpr u32 kLocalSafeStringDtor = 0x03721240u;
constexpr u32 kDummyHandleAt = 0x0372e63cu;
constexpr u32 kHandleGetResource = 0x037e61fcu;
constexpr u32 kNullCharAddr = 0x10263a00u;

void writeU32(u8* base, u32 offset, u32 val) { *reinterpret_cast<be<u32>*>(base + offset) = val; }

void writeF32(u8* base, u32 offset, f32 val) { *reinterpret_cast<be<f32>*>(base + offset) = val; }

void initDirectFactoryBase(u8* factory, f32 work_scale, u32 work_add, u32 vtbl_4c, u32 vtbl_1c) {
    const u32 self_addr = botw::host_to_guest(factory);
    writeU32(factory, 0x00u, 0u);
    writeU32(factory, 0x04u, 0u);
    writeU32(factory, 0x08u, self_addr);
    writeU32(factory, 0x0cu, 0u);
    botw::abi::call<void>(kIDisposerCtor, factory + 0x10u);
    writeU32(factory, 0x4cu, 0x1027a5dcu);
    writeU32(factory, 0x1cu, 0x1027a614u);

    auto* ext_str = reinterpret_cast<sead::FixedSafeString<32>*>(factory + 0x20u);
    ext_str->mStringTop = ext_str->mBuffer;
    ext_str->mBufferSize = 32;
    ext_str->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(ActorParamMgr::kBufferedAssureTerm, ext_str);
    ext_str->mVtable = gptr<const void>::from_raw(0x1030bde8u);
    ext_str->mBuffer[0] = *botw::guest_to_host<const char>(kNullCharAddr);
    ext_str->mVtable = gptr<const void>::from_raw(0x1030be18u);

    writeU32(factory, 0x4cu, 0x1027a624u);
    writeU32(factory, 0x1cu, 0x1027a664u);
    writeU32(factory, 0x4cu, 0x1030c608u);
    writeF32(factory, 0x50u, work_scale);
    writeU32(factory, 0x54u, work_add);
    writeU32(factory, 0x1cu, 0x1030bee8u);
    writeU32(factory, 0x4cu, vtbl_4c);
    writeU32(factory, 0x1cu, vtbl_1c);
}

void initEmbeddedParamIOResource(u8* res, u32 ext_addr, u32 vtbl_20, u32 vtbl_18c, u32 vtbl_238,
                                 u32 vtbl_220) {
    {
        botw::GuestLocal<sead::SafeString> ext(sead::SafeString::fromGuestAddr(ext_addr));
        botw::abi::call<void>(agl::utl::kIParameterIOCtor, res, ext.ptr(), 0u);
    }
    writeU32(res, 0x190u, 0x1cu);
    writeU32(res, 0x20u, 0x1030c550u);
    writeU32(res, 0x18cu, 0x1030beb8u);

    auto* path_str = reinterpret_cast<sead::FixedSafeString<128>*>(res + 0x194u);
    path_str->mStringTop = path_str->mBuffer;
    path_str->mBufferSize = 128;
    path_str->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(ActorParamMgr::kBufferedAssureTerm, path_str);
    path_str->mVtable = gptr<const void>::from_raw(0x1030bd08u);
    path_str->mBuffer[0] = *botw::guest_to_host<const char>(kNullCharAddr);
    path_str->mVtable = gptr<const void>::from_raw(0x1030bd38u);

    botw::abi::call<void>(kResourceBaseCtor, res + 0x220u);
    writeU32(res, 0x20u, vtbl_20);
    writeU32(res, 0x18cu, vtbl_18c);
    writeU32(res, 0x238u, vtbl_238);
    writeU32(res, 0x220u, vtbl_220);
}

void registerFactoryInline(void* factory, u32 ext_addr) {
    botw::GuestLocal<sead::SafeString> ext(sead::SafeString::fromGuestAddr(ext_addr));
    botw::abi::call<void>(kRegisterFactory, factory, ext.ptr());
}

void registerFactoryLocal(void* factory, u32 ext_addr) {
    botw::GuestLocal<sead::SafeString> ext(sead::SafeString::NoInitTag{});
    auto* ext_ptr = botw::abi::call<sead::SafeString*>(
        kLocalSafeStringCtor, ext.ptr(), botw::guest_to_host<const char>(ext_addr), 0u);
    botw::abi::call<void>(kRegisterFactory, factory, ext_ptr);
    botw::abi::call<void>(kLocalSafeStringDtor, ext.ptr(), 2u);
}
#endif

} // namespace

void ActorParamMgr::init(sead::Heap* heap, sead::Heap* debug_heap) {
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1030d0e8u));
        auto* tmp_heap = botw::abi::call<sead::Heap*>(kCreateExpHeap, 0x200000u, name.ptr(), heap,
                                                      debug_heap, 4u, 1u, 0u);
        mTempHeap = tmp_heap;
        auto* flags = botw::guest_to_host<be<u16>>(botw::host_to_guest(tmp_heap) + 0x90u);
        *flags = static_cast<u16>(static_cast<u16>(*flags) | 1u);
    }
    mDebugHeap = debug_heap;

    {
        const u32 cookie = *botw::guest_to_host<const be<u32>>(0x104809b8u);
        auto* raw =
            botw::abi::call<u8*>(kOperatorNewArrayHeap, cookie + 0x59000u, mTempHeap.get(), 4u);
        if (raw) {
            const u32 cookie2 = *botw::guest_to_host<const be<u32>>(0x104809b8u);
            auto* arr = raw + cookie2;
            mParams =
                botw::abi::call<ActorParam*>(kVecCtorWithDtor, arr, 1024u, 356u, 0x03743110u, 0u);
        } else {
            mParams = nullptr;
        }
    }

    // 1. bxml (ActorLink)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x500u, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 1.0f, 0x1000u, 0x1030c658u, 0x1030bf48u);
            botw::abi::call<void>(0x0371a2e4u, f + 0x58u);
        }
        registerFactoryInline(f, 0x1030cf30u);
    }

    // 2. bgparamlist (GeneralParamList)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x2a0u, mTempHeap.get(), 4u);
        if (f) {
            const u32 base_sz = botw::abi::call<u32>(kGetGeneralParamListSize);
            initDirectFactoryBase(f, 1.0f, base_sz + 0x800u, 0x1030c6a8u, 0x1030bf58u);
            initEmbeddedParamIOResource(f + 0x58u, 0x1030c140u, 0x103169c0u, 0x10316a60u,
                                        0x10316a70u, 0x10316a80u);
            writeU32(f, 0x298u, 0u);
            writeU32(f, 0x29cu, 0u);
        }
        registerFactoryInline(f, 0x1030cf40u);
    }

    // 3. bmodellist (ModelList)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x560u, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 2.0f, 0u, 0x1030c6f8u, 0x1030bf68u);
            botw::abi::call<void>(0x0377d4bcu, f + 0x58u);
        }
        registerFactoryInline(f, 0x1030d108u);
    }

    // 4. baslist (ASList)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x34cu, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 0.0f, 0x80000u, 0x1030c748u, 0x1030bf78u);
            botw::abi::call<void>(0x03779170u, f + 0x58u);
        }
        registerFactoryInline(f, 0x1030cee4u);
    }

    // 5. baiprog (AIProgram)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x364u, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 1.0f, 0x300000u, 0x1030c798u, 0x1030bf88u);
            initEmbeddedParamIOResource(f + 0x58u, 0x1030bc80u, 0x103171c8u, 0x10317268u,
                                        0x10317278u, 0x10317288u);
            writeU32(f, 0x298u, 0u);
            writeU32(f, 0x29cu, kNullCharAddr);
            writeU32(f, 0x2a0u, sead::SafeString::kWiiUVtable);
            for (u32 off = 0x2a4u; off <= 0x2c0u; off += 4u)
                writeU32(f, off, 0u);
            for (u32 off : {0x2c4u, 0x2e8u, 0x30cu, 0x330u}) {
                botw::abi::call<void>(agl::utl::kIParameterListCtor, f + off);
                writeU32(f, off + 0x20u, 0x1030c508u);
            }
            for (u32 off = 0x354u; off <= 0x360u; off += 4u)
                writeU32(f, off, 0u);
        }
        registerFactoryInline(f, 0x1030ceecu);
    }

    // 6. bphysics (Physics)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x37cu, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 6.0f, 0u, 0x1030c7e8u, 0x1030bf98u);
            initEmbeddedParamIOResource(f + 0x58u, 0x1030bc74u, 0x103189a4u, 0x10318a3cu,
                                        0x10318a4cu, 0x10318a5cu);
            botw::abi::call<void>(0x034c89e4u, f + 0x298u);
        }
        registerFactoryInline(f, 0x1030d114u);
    }

    // 7. bchemical (Chemical)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x324u, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 0.0f, 0x2000u, 0x1030c838u, 0x1030bfa8u);
            botw::abi::call<void>(0x0393b1d8u, f + 0x58u);
        }
        registerFactoryInline(f, 0x1030d028u);
    }

    // 8. bas (AS)
    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x328u, mTempHeap.get(), 4u);
        if (f) {
            initDirectFactoryBase(f, 0.0f, 0x80000u, 0x1030c888u, 0x1030bfb8u);
            botw::abi::call<void>(0x03776accu, f + 0x58u);
        }
        registerFactoryLocal(f, 0x1030cefcu);
    }

    struct FactoryDesc {
        u32 alloc_size;
        u32 ctor_addr;
        u32 work_add;
        f32 work_scale;
        u32 ext_addr;
    };
    static constexpr FactoryDesc kFactories[] = {
        {0x344u, 0x037248a0u, 0x2000u, 1.0f, 0x1030d034u},
        {0x39cu, 0x03724fd0u, 0x2000u, 1.0f, 0x1030cf00u},
        {0x29cu, 0x03725c04u, 0x800u, 1.0f, 0x1030cf4cu},
        {0xa48u, 0x03727458u, 0x20000u, 1.0f, 0x1030d040u},
        {0x32cu, 0x03727824u, 0x2000u, 1.0f, 0x1030d04cu},
        {0x2b24u, 0x03727bf0u, 0x20000u, 1.0f, 0x1030d05cu},
        {0x2a0u, 0x03727fbcu, 0x20000u, 1.0f, 0x1030cf08u},
        {0x764u, 0x03728638u, 0u, 1.0f, 0x1030d120u},
        {0x2d4u, 0x0372a40cu, 0x5000u, 1.0f, 0x1030cf10u},
        {0x2d4u, 0x0372ab48u, 0x20000u, 1.0f, 0x1030cf18u},
        {0x2d4u, 0x0372b284u, 0x20000u, 1.0f, 0x1030cef4u},
        {0x324u, 0x0372b9c0u, 0x20000u, 1.0f, 0x1030cf38u},
        {0x5bcu, 0x0372c248u, 0x40000u, 1.0f, 0x1030d068u},
        {0x3b4u, 0x0372c614u, 0x20000u, 1.0f, 0x1030d12cu},
        {0x29cu, 0x0372cf58u, 0u, 1.0f, 0x1030cf20u},
        {0x2a4u, 0x0372d324u, 0u, 1.5f, 0x1030d074u},
        {0x6cu, 0x0372d6f0u, 0u, 1.0f, 0x1030cf28u},
    };

    for (const auto& desc : kFactories) {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, desc.alloc_size, mTempHeap.get(), 4u);
        if (f)
            f = botw::abi::call<u8*>(desc.ctor_addr, f, desc.work_add, desc.work_scale);
        registerFactoryLocal(f, desc.ext_addr);
    }

    botw::GuestLocal<res::LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::NoInitTag{});
        auto* req_ptr =
            botw::abi::call<sead::SafeString*>(kLocalSafeStringCtor, requester.ptr(),
                                               botw::guest_to_host<const char>(0x1030d13cu), 0u);
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, req_ptr);
        botw::abi::call<void>(kLocalSafeStringDtor, requester.ptr(), 2u);
    }

    struct DummyLoadDesc {
        u32 idx;
        u32 path_addr;
        bool destroy_str;
    };
    static constexpr DummyLoadDesc kDummyLoads[] = {
        {0x03u, 0x1030d080u, true}, {0x02u, 0x1030d150u, true},  {0x07u, 0x1030cf58u, true},
        {0x01u, 0x1030d16cu, true}, {0x05u, 0x1030d190u, true},  {0x06u, 0x1030d1b0u, true},
        {0x08u, 0x1030d1d0u, true}, {0x09u, 0x1030d1f4u, true},  {0x19u, 0x1030d20cu, true},
        {0x1au, 0x1030cf7cu, true}, {0x0au, 0x1030d0a0u, true},  {0x0bu, 0x1030cf98u, true},
        {0x1bu, 0x1030cfc4u, true}, {0x0cu, 0x1030d220u, true},  {0x0du, 0x1030d248u, true},
        {0x11u, 0x1030cfe8u, true}, {0x12u, 0x1030d26cu, true},  {0x13u, 0x1030d288u, true},
        {0x14u, 0x1030d2a4u, true}, {0x15u, 0x1030d0c4u, true},  {0x16u, 0x1030d2bcu, true},
        {0x17u, 0x1030d2e8u, true}, {0x18u, 0x1030d004u, false},
    };

    for (const auto& d : kDummyLoads) {
        botw::GuestLocal<sead::SafeString> path(sead::SafeString::NoInitTag{});
        auto* path_ptr = botw::abi::call<sead::SafeString*>(
            kLocalSafeStringCtor, path.ptr(), botw::guest_to_host<const char>(d.path_addr), 0u);
        void* handle = botw::abi::call<void*>(kDummyHandleAt, mDummyHandles, d.idx);
        botw::abi::call<void*>(kHandleLoad, handle, path_ptr, req.ptr(), 0u);
        if (d.destroy_str)
            botw::abi::call<void>(kLocalSafeStringDtor, path.ptr(), 2u);
    }

    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x2a0u, mTempHeap.get(), 4u);
        if (f) {
            const u32 base_sz = botw::abi::call<u32>(kGetGeneralParamListSize);
            f = botw::abi::call<u8*>(0x0372daa4u, f, base_sz + 0x1400u, 1.0f);
        }
        *reinterpret_cast<gptr<u8>*>(reinterpret_cast<u8*>(req.ptr()) + 0x30u) = f;
        {
            botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(0x1030d300u));
            botw::abi::call<void*>(kHandleLoad, mDummyHandles + 0xc0u, path.ptr(), req.ptr(), 0u);
        }
        if (f) {
            const u32 vtbl = *reinterpret_cast<const be<u32>*>(f + 0x4cu);
            const u32 dtor = *botw::guest_to_host<const be<u32>>(vtbl + 0x1cu);
            botw::abi::call<void>(dtor, f, 3u);
        }
    }

    {
        auto* res = botw::abi::call<u8*>(kHandleGetResource, mDummyHandles + 0x30u);
        if (res)
            res -= 0x220;
        res[0x504] = 1u;
    }

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);

    {
        auto* f = botw::abi::call<u8*>(kOperatorNewHeap, 0x230u, mTempHeap.get(), 4u);
        if (f)
            f = botw::abi::call<u8*>(0x0372e1b0u, f, 0x80000u, 0.0f);
        registerFactoryInline(f, 0x1030d32cu);
    }

    botw::abi::call<void>(0x03932d5cu, mTempHeap.get());
    {
        void* as_setting = botw::guest_to_host<gptr<void>>(0x1047d740u)->get();
        botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(0x1030d338u));
        botw::abi::call<void>(0x03932e7cu, as_setting, path.ptr(), mTempHeap.get());
    }
    botw::abi::call<void>(0x03743d94u);
#else
    (void)heap;
    (void)debug_heap;
#endif
}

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

BOTW_EXPORT(0x0371c270, &ActorParamMgr::init);
BOTW_EXPORT(0x0371e954, &ActorParamMgr::loadActorPack);

} // namespace ksys::act
