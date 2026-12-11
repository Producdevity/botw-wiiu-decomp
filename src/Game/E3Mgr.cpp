// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/E3Mgr.h"

#include "prim/seadSafeString.h"

namespace uking {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
constexpr u32 kLoadRequestDtor = 0x037e5be8u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;

struct ResLoadRequestBuf {
    u8 data[0x50];
};
BOTW_CHECK_SIZE(ResLoadRequestBuf, 0x50);
#endif
} // namespace

void E3Mgr::loadBuildTimeStubbed() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ResLoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, &*req);
    req->data[0x15] = 1;
    req->data[0x16] = 1;
    req->data[0x19] = 1;
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("E3Mgr"));
        botw::abi::call<void>(kSafeStringAssign, req->data + 0x08, &*requester);
    }
    {
        botw::GuestLocal<sead::SafeString> path(botw::guest_rodata_cstr("System/BuildTime.txt"));
        botw::abi::call<void>(kSafeStringAssign, req->data + 0x48, &*path);
    }
    botw::abi::call<void>(kLoadRequestDtor, &*req, 0);
#endif
}

BOTW_EXPORT(0x02dbfe04, &E3Mgr::loadBuildTimeStubbed);

} // namespace uking
