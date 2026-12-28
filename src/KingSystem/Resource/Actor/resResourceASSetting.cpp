// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceASSetting.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kOperatorNew = 0x0308e578u;
static constexpr u32 kParameterIOCtor = 0x03ad348cu;
static constexpr u32 kResourceBaseCtor = 0x037e591cu;
static constexpr u32 kParameterListCtor = 0x03ad417cu;
static constexpr u32 kIoVtbl = 0x1033b8a4u;
static constexpr u32 kResVtbl = 0x1033b944u;
static constexpr u32 kResSubVtbl = 0x1033b934u;
static constexpr u32 kListVtbl = 0x1033b4b0u;
static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kResHandleLoad = 0x037e6210u;

struct LoadRequestBuf {
    u8 data[0x48];
};
#endif
} // namespace

ASSetting* ASSetting::construct(ASSetting* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<ASSetting*>(kOperatorNew, static_cast<u32>(sizeof(ASSetting)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kParameterIOCtor, self);
    botw::abi::call<void>(kResourceBaseCtor, self->mResourceBase);
    self->mVtable = gptr<const void>::from_raw(kIoVtbl);
    auto* res_sub_vtbl = reinterpret_cast<gptr<const void>*>(reinterpret_cast<u8*>(self) + 0x1a4);
    *res_sub_vtbl = gptr<const void>::from_raw(kResSubVtbl);
    auto* res_vtbl = reinterpret_cast<gptr<const void>*>(self->mResourceBase);
    *res_vtbl = gptr<const void>::from_raw(kResVtbl);
    self->mBlenderBoneCount = 0;
    self->mBlenderBones = nullptr;
    botw::abi::call<void>(kParameterListCtor, self->mBlenderBoneList);
    auto* list_vtbl = reinterpret_cast<gptr<const void>*>(self->mBlenderBoneList + 0x20);
    *list_vtbl = gptr<const void>::from_raw(kListVtbl);

    botw::GuestLocal<sead::SafeString> src;
    detail::initSafeString(src.ptr(), detail::rodataStr<0x1033b724u>("assetting"),
                           sead::SafeString::kWiiUVtable);
    // Keep 32-bit guest-address indexing for the trailing NUL store: detail::bufferedStrCopy
    // indexes a host pointer by signed len, which faults if a mocked ctor leaves mBufferSize <= 0.
    src->callAssureTermination();
    const u32 src_ea = src->mStringTop.raw();
    const u32 dst_ea = self->mType.mStringTop.raw();
    if (dst_ea != src_ea) {
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        s32 len = detail::safeStrLen(src.ptr());
        const s32 cap = static_cast<s32>(self->mType.mBufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(detail::kMemMove, botw::guest_to_host<void>(dst_ea),
                              botw::guest_to_host<const void>(src_ea), static_cast<u32>(len), 0u);
        *botw::guest_to_host<char>(dst_ea + static_cast<u32>(len)) = static_cast<char>(nul);
    }
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x70) = 0u;
    return self;
#else
    return self;
#endif
}

void ASSettingMgr::init(const sead::SafeString& config_path, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    (void)heap;
    botw::GuestLocal<LoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, &*req);
    {
        botw::GuestLocal<sead::SafeString> requester;
        requester->mStringTop = gptr<const char>::from_raw(0x1034b730u);
        requester->mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(kSafeStringCopy, req->data + 0x08, &*requester);
    }
    req->data[0x16] = 1;
    botw::abi::call<void*>(kResHandleLoad, mHandle, &config_path, &*req, nullptr);
    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#else
    (void)config_path;
    (void)heap;
#endif
}

BOTW_EXPORT(0x03932ba0, &ASSetting::construct);
BOTW_EXPORT(0x03932e7c, &ASSettingMgr::init);

} // namespace ksys::res
