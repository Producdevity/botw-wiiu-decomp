// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceASSetting.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
static constexpr u32 kSafeStringCopy = 0x030b0cb8u;
static constexpr u32 kResHandleLoad = 0x037e6210u;

struct LoadRequestBuf {
    u8 data[0x48];
};
#endif
} // namespace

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

BOTW_EXPORT(0x03932e7c, &ASSettingMgr::init);

} // namespace ksys::res
