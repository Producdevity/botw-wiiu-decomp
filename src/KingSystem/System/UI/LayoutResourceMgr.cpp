// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::ui {

struct LoadRequest {
    u8 data[0x50];
};
BOTW_CHECK_SIZE(LoadRequest, 0x50);

class LayoutResourceMgr {
  public:
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kResHandleLoad = 0x037e63a4u;

    void loadVersion();
    void loadCommonLayoutArchive(void* arg);

    BOTW_PAD(0x00, 0x1c);
    gptr<void> mVersionHandle;
    gptr<void> mCommonLayoutMgr;
};
BOTW_CHECK_OFFSET(LayoutResourceMgr, mVersionHandle, 0x1c);
BOTW_CHECK_OFFSET(LayoutResourceMgr, mCommonLayoutMgr, 0x20);

void LayoutResourceMgr::loadVersion() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());

    botw::GuestLocal<sead::SafeString> req_name(sead::SafeString::fromGuestAddr(0x102f6a94u));
    botw::abi::call<void>(kSafeStringAssign, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          req_name.ptr());

    *(reinterpret_cast<u8*>(req.ptr()) + 0x1a) = 0;
    botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(0x102f6aa8u));
    botw::abi::call<void>(kResHandleLoad, static_cast<void*>(mVersionHandle), path.ptr(), req.ptr(),
                          0u);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#endif
}

void LayoutResourceMgr::loadCommonLayoutArchive(void* arg) {
#if BOTW_GUEST_LAYOUT
    auto* mgr = static_cast<u8*>(mCommonLayoutMgr.get());
    const u32 vtbl_addr = static_cast<u32>(*reinterpret_cast<const be<u32>*>(mgr + 0x10));
    const u32 load_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0x1cu));
    botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(0x102f6abcu));
    botw::abi::call<void>(load_fn, mgr, arg, path.ptr());
#else
    (void)arg;
#endif
}

BOTW_EXPORT(0x035f8728, &LayoutResourceMgr::loadVersion);
BOTW_EXPORT(0x035f89d4, &LayoutResourceMgr::loadCommonLayoutArchive);

} // namespace ksys::ui
