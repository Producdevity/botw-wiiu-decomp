// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resModelResourceDivide.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kResHandleLoad = 0x037e6210u;
static constexpr u32 kResHandleGetResource = 0x037e61a8u;
static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
static constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
static constexpr u32 kByamlIterCtorDefault = 0x0396bd98u;
static constexpr u32 kByamlIterTryGetByKey = 0x0396c2bcu;
static constexpr u32 kByamlIterTryGetByIndex = 0x0396c904u;
static constexpr u32 kByamlIterTryGetStringByKey = 0x0396c384u;
static constexpr u32 kByamlIterGetSize = 0x0396ce3cu;
static constexpr u32 kFormatFixedStr128Ctor = 0x031264d8u;
static constexpr u32 kActorDebugInstanceAddr = 0x1046ca64u;
static constexpr u32 kResMgrTaskInstanceAddr = 0x1047c3c8u;
static constexpr u32 kIsHostPath = 0x037f43f8u;

struct ResLoadRequestBuf {
    u8 data[0x48];
};

struct DirectResourceView {
    gptr<const void> mVtable;
    gptr<const u8> mRawData;
};

bool checkDerivedTypeVirtual(const void* obj, const void* rtti) {
    u32 vtbl = *reinterpret_cast<const be<u32>*>(obj);
    u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
    return botw::abi::call<bool>(fn, obj, rtti);
}

void assureTerminationVirtual(const sead::SafeString* str) {
    u32 fn = *botw::guest_to_host<be<u32>>(str->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn, str);
}
#endif
} // namespace

void ModelResourceDivide::init(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ResLoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, &*req);
    {
        botw::GuestLocal<sead::SafeString> requester(
            botw::guest_rodata_cstr("ModelResourceDivide"));
        botw::abi::call<void>(kSafeStringCopy, req->data + 0x08, &*requester);
    }
    req->data[0x19] = 1;
    {
        botw::GuestLocal<sead::SafeString> path(
            botw::guest_rodata_cstr("System/Resource/ModelDivideTable.byml"));
        botw::abi::call<void*>(kResHandleLoad, mHandle, &*path, &*req);
    }
    void* raw_res = botw::abi::call<void*>(kResHandleGetResource, mHandle);

    auto* direct_rtti_guard = botw::guest_to_host<be<u32>>(0x10485eecu);
    auto* direct_rtti = botw::guest_to_host<be<u32>>(0x104868ecu);
    if (static_cast<u32>(*direct_rtti_guard) == 0u) {
        *direct_rtti_guard = 1u;
        *direct_rtti = 0x10284010u;
    }

    DirectResourceView* direct = nullptr;
    if (raw_res && checkDerivedTypeVirtual(raw_res, direct_rtti))
        direct = static_cast<DirectResourceView*>(raw_res);

    auto* iter = botw::abi::call<ByamlIterBuf*>(kOperatorNewHeap, 8u, heap, 4);
    if (iter)
        iter = botw::abi::call<ByamlIterBuf*>(kByamlIterCtorData, iter,
                                              static_cast<const u8*>(direct->mRawData));
    mIter = iter;
    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#else
    (void)heap;
#endif
}

const char* ModelResourceDivide::getModelResource(const sead::SafeString& model_name,
                                                  const sead::SafeString& fmdb_name) const {
#if BOTW_GUEST_LAYOUT
    if (auto debug = *botw::guest_to_host<gptr<u8>>(kActorDebugInstanceAddr); debug != nullptr) {
        const u32 flags = static_cast<u32>(*reinterpret_cast<const be<u32>*>(debug.get() + 0x18));
        if ((flags & 0x20000000u) == 0u)
            return nullptr;
    }

    assureTerminationVirtual(&model_name);
    botw::GuestLocal<sead::FixedSafeString<128>> model_path(sead::SafeString::NoInitTag{});
    botw::abi::call<void>(kFormatFixedStr128Ctor, &*model_path,
                          botw::guest_rodata_cstr("Model/%s.bfres"), model_name.cstr());

    void* res_mgr = *botw::guest_to_host<gptr<void>>(kResMgrTaskInstanceAddr);
    if (botw::abi::call<bool>(kIsHostPath, res_mgr, &*model_path))
        return nullptr;

    botw::GuestLocal<ByamlIterBuf> model_iter;
    botw::abi::call<void>(kByamlIterCtorDefault, &*model_iter);

    assureTerminationVirtual(&model_name);
    if (!botw::abi::call<bool>(kByamlIterTryGetByKey, static_cast<ByamlIterBuf*>(mIter),
                               &*model_iter, model_name.cstr()))
        return nullptr;

    assureTerminationVirtual(&fmdb_name);
    botw::GuestLocal<sead::FixedSafeString<128>> fmdb_file_name(sead::SafeString::NoInitTag{});
    botw::abi::call<void>(kFormatFixedStr128Ctor, &*fmdb_file_name,
                          botw::guest_rodata_cstr("%s.fmdb"), fmdb_name.cstr());

    for (s32 i = 0; i < botw::abi::call<s32>(kByamlIterGetSize, &*model_iter); ++i) {
        botw::GuestLocal<ByamlIterBuf> index_iter;
        botw::abi::call<void>(kByamlIterCtorDefault, &*index_iter);
        if (!botw::abi::call<bool>(kByamlIterTryGetByIndex, &*model_iter, &*index_iter, i))
            break;

        botw::GuestLocal<ByamlIterBuf> models_iter;
        botw::abi::call<void>(kByamlIterCtorDefault, &*models_iter);
        if (!botw::abi::call<bool>(kByamlIterTryGetByKey, &*index_iter, &*models_iter,
                                   botw::guest_rodata_cstr("models")))
            break;

        botw::GuestLocal<ByamlIterBuf> fmdb_iter;
        botw::abi::call<void>(kByamlIterCtorDefault, &*fmdb_iter);
        assureTerminationVirtual(&*fmdb_file_name);
        if (botw::abi::call<bool>(kByamlIterTryGetByKey, &*models_iter, &*fmdb_iter,
                                  fmdb_file_name->cstr())) {
            botw::GuestLocal<gptr<const char>> value;
            if (botw::abi::call<bool>(kByamlIterTryGetStringByKey, &*index_iter, &*value,
                                      botw::guest_rodata_cstr("model_resource")))
                return value->get();
            return nullptr;
        }
    }
    return nullptr;
#else
    (void)model_name;
    (void)fmdb_name;
    return nullptr;
#endif
}

BOTW_EXPORT(0x0312611c, &ModelResourceDivide::init);
BOTW_EXPORT(0x03126240, &ModelResourceDivide::getModelResource);

} // namespace ksys::res
