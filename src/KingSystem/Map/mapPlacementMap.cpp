// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Map/mapPlacementMap.h"

namespace ksys::map {

namespace {

#if BOTW_GUEST_LAYOUT
[[maybe_unused]] s32 calcSafeStringLength(sead::SafeString& str, u8 nul) {
    str.callAssureTermination();
    const u32 raw = str.mStringTop.raw();
    if (*botw::guest_to_host<const u8>(raw) == nul)
        return 0;
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > 0x80000)
            return 0;
        if (*botw::guest_to_host<const u8>(raw + static_cast<u32>(len)) == nul)
            return len;
    }
}

[[maybe_unused]] void appendDynamicSuffix(sead::FixedSafeString<128>& path, u32 suffix_addr,
                                          u8 nul) {
    botw::GuestLocal<sead::SafeString> suffix(sead::SafeString::fromGuestAddr(suffix_addr));
    const u32 dst_raw = path.mStringTop.raw();
    const s32 cur_len = calcSafeStringLength(path, nul);
    const s32 pos = (cur_len < 0) ? 0 : cur_len;
    s32 add_len = calcSafeStringLength(*suffix, nul);
    const s32 avail = static_cast<s32>(path.mBufferSize) - pos;
    if (add_len >= avail)
        add_len = avail - 1;
    if (add_len <= 0)
        return;

    suffix->callAssureTermination();
    const u32 src_raw = suffix->mStringTop.raw();
    botw::abi::call<void>(PlacementMap::kOSBlockMove,
                          botw::guest_to_host<char>(dst_raw + static_cast<u32>(pos)),
                          botw::guest_to_host<const char>(src_raw), static_cast<u32>(add_len), 0u);
    const s32 new_len = pos + add_len;
    if (new_len > cur_len)
        *botw::guest_to_host<u8>(dst_raw + static_cast<u32>(new_len)) = nul;
}
#endif

} // namespace

bool PlacementMap::loadDynamicMap() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(mDynamicMapIndex) >= 0)
        return true;

    u8* lock = mDynamicPool.get() + 0x10;
    botw::abi::call<void>(kMutexLock, lock);
    mDynamicMapIndex = botw::abi::call<s32>(kAllocDynamicMapIndex, mDynamicPool.get(), this);
    botw::abi::call<void>(kMutexUnlock, lock);
    if (static_cast<s32>(mDynamicMapIndex) < 0)
        return false;

    botw::GuestLocal<res::LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x102847b0u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    *botw::guest_to_host<u8>(botw::host_to_guest(req.ptr()) + 0x16u) = 1;

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 128;
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(kBufferedAssureTerm, path.ptr());
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    *botw::guest_to_host<u8>(path->mStringTop.raw()) = nul;
    path->mVtable = gptr<const void>::from_raw(0x10284500u);

    botw::GuestLocal<sead::SafeString> dot(sead::SafeString::fromGuestAddr(0x10284790u));
    const s32 base_len = calcSafeStringLength(mFileName, nul);
    const s32 dot_len = calcSafeStringLength(*dot, nul);
    const s32 max_idx = base_len - dot_len;

    s32 dot_idx = -1;
    if (max_idx >= 0) {
        botw::GuestLocal<sead::SafeString> sub(sead::SafeString::NoInitTag{});
        for (s32 i = 0; i <= max_idx; ++i) {
            sub->mStringTop =
                gptr<const char>::from_raw(mFileName.mStringTop.raw() + static_cast<u32>(i));
            sub->mVtable = gptr<const void>::from_raw(0x10263910u);
            sub->callAssureTermination();
            sub->callAssureTermination();
            const u32 sub_raw = sub->mStringTop.raw();
            dot->callAssureTermination();
            const u32 dot_raw = dot->mStringTop.raw();

            bool matched = true;
            if (sub_raw != dot_raw && dot_len > 0) {
                const u32 cmp_dot_raw = dot->mStringTop.raw();
                const u32 cmp_sub_raw = sub->mStringTop.raw();
                for (s32 k = 0; k < dot_len; ++k) {
                    const u8 c1 = *botw::guest_to_host<const u8>(cmp_sub_raw + static_cast<u32>(k));
                    const u8 c2 = *botw::guest_to_host<const u8>(cmp_dot_raw + static_cast<u32>(k));
                    if (c1 != c2) {
                        matched = false;
                        break;
                    }
                    if (c1 == nul)
                        break;
                }
            }
            if (matched) {
                dot_idx = i;
                break;
            }
        }
    }

    const u32 dst_raw = path->mStringTop.raw();
    mFileName.callAssureTermination();
    const u32 src_raw = mFileName.mStringTop.raw();
    if (dst_raw != src_raw) {
        s32 copy_len = dot_idx;
        if (copy_len < 0)
            copy_len = calcSafeStringLength(mFileName, nul);
        const s32 buf_size = static_cast<s32>(path->mBufferSize);
        if (copy_len >= buf_size)
            copy_len = buf_size - 1;
        botw::abi::call<void>(kOSBlockMove, botw::guest_to_host<char>(dst_raw),
                              botw::guest_to_host<const char>(src_raw), static_cast<u32>(copy_len),
                              0u);
        *botw::guest_to_host<u8>(dst_raw + static_cast<u32>(copy_len)) = nul;
    }

    const u8* world_mgr = botw::guest_to_host<gptr<u8>>(0x1046ca64u)->get();
    if (world_mgr && ((static_cast<u32>(*reinterpret_cast<const be<u32>*>(world_mgr + 0x18)) &
                       0x10000000u) != 0u)) {
        appendDynamicSuffix(*path, 0x102847c0u, nul);
    } else {
        const u8* phys_mgr = botw::guest_to_host<gptr<u8>>(0x1047b420u)->get();
        if (phys_mgr && phys_mgr[0x13] != 0u) {
            appendDynamicSuffix(*path, 0x10284794u, nul);
        } else {
            const u16 global_flags =
                static_cast<u16>(*botw::guest_to_host<const be<u16>>(0x10580378u));
            if ((global_flags & 0x0020u) == 0u && mMgr->mIsShrineOrDivineBeast == 0u) {
                appendDynamicSuffix(*path, 0x102847d4u, nul);
            } else {
                appendDynamicSuffix(*path, 0x102847f4u, nul);
            }
        }
    }

    void* aoc_mgr = botw::guest_to_host<gptr<void>>(kAocManagerPtr)->get();
    if (aoc_mgr) {
        void* dev = botw::abi::call<void*>(kGetFileDeviceForDynamicMap, aoc_mgr, path.ptr());
        *botw::guest_to_host<gptr<void>>(botw::host_to_guest(req.ptr()) + 0x34u) = dev;
    }

    const bool loaded =
        botw::abi::call<bool>(kHandleRequestLoad, &mDynamicRes, path.ptr(), req.ptr(), 0u);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
    return loaded;
#else
    return false;
#endif
}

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

BOTW_EXPORT(0x0312cff0, &PlacementMap::loadDynamicMap);
BOTW_EXPORT(0x0312eb0c, &PlacementMap::loadStaticCompound);

} // namespace ksys::map
