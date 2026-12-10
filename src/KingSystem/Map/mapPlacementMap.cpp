// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Map/mapPlacementMap.h"

namespace ksys::map {

bool PlacementMap::loadStaticCompound(s32 idx, bool is_field, bool flag) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<256>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 256;
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(kBufferedAssureTerm, path.ptr());
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(path->cstr()) = static_cast<char>(nul);
    path->mVtable = gptr<const void>::from_raw(0x102845d0u);

    botw::GuestLocal<res::LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x10284a28u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    *botw::guest_to_host<u8>(botw::host_to_guest(req.ptr())) = flag ? 1 : 0;
    *botw::guest_to_host<u8>(botw::host_to_guest(req.ptr()) + 0x16u) = 1;

    botw::abi::call<void>(kCriticalSectionLock, mCs);

    if (!is_field) {
        const bool is_shrine = mMgr->mIsShrineOrDivineBeast != 0;
        mMapName.callAssureTermination();
        if (is_shrine) {
            botw::abi::call<void>(kBufferedFormat, path.ptr(),
                                  botw::guest_to_host<const char>(0x10284a38u), mMapName.cstr());
        } else {
            botw::abi::call<void>(kBufferedFormat, path.ptr(),
                                  botw::guest_to_host<const char>(0x102849d4u), mMapName.cstr(),
                                  idx);
        }
    } else {
        mMapName.callAssureTermination();
        botw::abi::call<void>(kBufferedFormat, path.ptr(),
                              botw::guest_to_host<const char>(0x102849f8u), mMapName.cstr(), idx);
    }

    void* aoc_mgr = botw::guest_to_host<gptr<void>>(kAocManagerPtr)->get();
    if (aoc_mgr) {
        void* dev = botw::abi::call<void*>(kGetFileDeviceForStaticCompound, aoc_mgr, path.ptr());
        *botw::guest_to_host<gptr<void>>(botw::host_to_guest(req.ptr()) + 0x34u) = dev;
    }

    HkscRes& entry = (static_cast<u32>(idx) < 4u) ? mRes[idx] : mRes[0];
    const bool loaded =
        botw::abi::call<bool>(kHandleRequestLoad, &entry.mRes, path.ptr(), req.ptr(), 0u);
    botw::abi::call<void>(kCriticalSectionUnlock, mCs);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
    return loaded;
#else
    (void)idx;
    (void)is_field;
    (void)flag;
    return false;
#endif
}

BOTW_EXPORT(0x0312eb0c, &PlacementMap::loadStaticCompound);

} // namespace ksys::map
