// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/System/UI/LayoutResourceMgr.h"

#include "prim/seadSafeString.h"

namespace ksys::ui {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHandleRequestUnload = 0x037e7144u;
constexpr u32 kHandleWaitForResource = 0x037e6fc0u;
constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
constexpr u32 kLoadRequestDtor = 0x037e5be8u;
constexpr u32 kHandleLoad = 0x037e6210u;
constexpr u32 kHandleRequestLoad = 0x037e63a4u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kGetLanguage = 0x030adc50u;
constexpr u32 kGetRegionLanguage = 0x030adcf0u;
constexpr u32 kGetBootupLangPack = 0x033910c8u;
constexpr u32 kStarterPackMgrInstance = 0x1046e12cu;
constexpr u32 kEnumGetLock = 0x030ac724u;
constexpr u32 kCriticalSectionLock = 0x030bb668u;
constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
constexpr u32 kEnumParseText = 0x030ac648u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kRegisterAtexit = 0x0420ce6cu;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString32Vtable = 0x102f6858u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

struct LoadRequestBuf {
    BOTW_PAD(0x00, 0x08);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x05);
    be<u8> mFlag15;
    be<u8> mFlag16;
    BOTW_PAD(0x17, 0x03);
    be<u8> mFlag1a;
    BOTW_PAD(0x1b, 0x05);
    be<u32> mBufferSize;
    BOTW_PAD(0x24, 0x18);
    gptr<void> mPackHandle;
    BOTW_PAD(0x40, 0x10);
};
BOTW_CHECK_SIZE(LoadRequestBuf, 0x50);
BOTW_CHECK_OFFSET(LoadRequestBuf, mRequester, 0x08);
BOTW_CHECK_OFFSET(LoadRequestBuf, mFlag15, 0x15);
BOTW_CHECK_OFFSET(LoadRequestBuf, mFlag16, 0x16);
BOTW_CHECK_OFFSET(LoadRequestBuf, mFlag1a, 0x1a);
BOTW_CHECK_OFFSET(LoadRequestBuf, mBufferSize, 0x20);
BOTW_CHECK_OFFSET(LoadRequestBuf, mPackHandle, 0x3c);

struct EnumTextStorage {
    gptr<char> mStringTop;
    gptr<const void> mVtable;
    be<s32> mBufferSize;
    char mBuffer[1];
};

struct EnumTableDesc {
    u32 count;
    s32 buf_size;
    u32 expected_len;
    u32 table_guard;
    u32 table_ptr;
    u32 table_array;
    u32 text_guard;
    u32 text_buf;
    u32 raw_text;
    u32 init_vtbl;
    u32 final_vtbl;
    u32 atexit_node;
};

u32 boundedStrLen(const char* str, u8 nul) {
    u32 len = 0;
    if (static_cast<u8>(str[0]) == nul)
        return 0;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > 0x80000)
            return len;
        if (static_cast<u8>(str[len]) == nul)
            return len;
    }
}

const char* lookupEnumText(u32 id, const EnumTableDesc& desc) {
    auto* table_guard = botw::guest_to_host<be<u32>>(desc.table_guard);
    auto* table_ptr = botw::guest_to_host<be<u32>>(desc.table_ptr);
    if (static_cast<u32>(*table_guard) == 0u) {
        *table_guard = 1u;
        *table_ptr = 0u;
    }
    if (id >= desc.count)
        return nullptr;

    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    if (static_cast<u32>(*table_ptr) == 0u) {
        void* lock = botw::abi::call<void*>(kEnumGetLock);
        botw::abi::call<void>(kCriticalSectionLock, lock);
        if (static_cast<u32>(*table_ptr) == 0u) {
            auto* text_guard = botw::guest_to_host<be<u32>>(desc.text_guard);
            auto* text_str = botw::guest_to_host<EnumTextStorage>(desc.text_buf);
            if (static_cast<u32>(*text_guard) == 0u) {
                *text_guard = 1u;
                text_str->mStringTop = text_str->mBuffer;
                text_str->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
                text_str->mBufferSize = desc.buf_size;
                botw::abi::call<void>(kBufferedSafeStringInit, text_str);
                text_str->mVtable = botw::guest_to_host<const void>(desc.init_vtbl);

                botw::GuestLocal<sead::SafeString> src(
                    sead::SafeString::fromGuestAddr(desc.raw_text));
                botw::abi::vcall<void>(src.ptr(), kSafeStringVtable, 2);
                const char* src_ptr = src->cstr();
                char* dst_ptr = text_str->mStringTop.get();
                if (dst_ptr != src_ptr) {
                    botw::abi::vcall<void>(src.ptr(), kSafeStringVtable, 2);
                    u32 len = boundedStrLen(src->cstr(), nul);
                    const s32 cap = text_str->mBufferSize.get();
                    if (static_cast<s32>(len) >= cap)
                        len = static_cast<u32>(cap - 1);
                    botw::abi::call<void>(kOSBlockMove, dst_ptr, src_ptr, len, 0u);
                    dst_ptr[len] = static_cast<char>(nul);
                }
                text_str->mVtable = botw::guest_to_host<const void>(desc.final_vtbl);
                botw::abi::call<void>(kRegisterAtexit, botw::guest_to_host<void>(desc.atexit_node));
            }
            const u32 vtbl = text_str->mVtable.raw();
            const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 28u);
            botw::abi::call<void>(fn, text_str);
            const u32 len = boundedStrLen(text_str->mStringTop.get(), nul);
            if (len == desc.expected_len) {
                const u32 vtbl2 = text_str->mVtable.raw();
                const u32 fn2 = *botw::guest_to_host<be<u32>>(vtbl2 + 28u);
                botw::abi::call<void>(fn2, text_str);
                botw::abi::call<void>(kEnumParseText, botw::guest_to_host<void>(desc.table_array),
                                      text_str->mStringTop.get(), desc.count);
            }
            *table_ptr = desc.table_array;
        }
        botw::abi::call<void>(kCriticalSectionUnlock, lock);
    }

    const u32 table_addr = static_cast<u32>(*table_ptr);
    const u32 entry_addr = *botw::guest_to_host<be<u32>>(table_addr + id * 4u);
    return botw::guest_to_host<const char>(entry_addr);
}
#endif

} // namespace

void* LayoutResourceMgr::loadMsgPack(be<u32>* out_size) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kHandleRequestUnload, mMsgPackHandle.get());
    botw::abi::call<void>(kHandleWaitForResource, mMsgPackHandle.get());

    botw::GuestLocal<LoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x102f69acu));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag16 = 1;
    req->mFlag15 = 1;
    req->mBufferSize = 128u;
    req->mFlag1a = 0;
    void* starter_pack_mgr = botw::guest_to_host<gptr<void>>(kStarterPackMgrInstance)->get();
    req->mPackHandle = botw::abi::call<void*>(kGetBootupLangPack, starter_pack_mgr);

    botw::GuestLocal<sead::FixedSafeString<32>> path;
    path->mStringTop = path->mBuffer;
    path->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
    path->mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    path->mBuffer[0] = static_cast<char>(nul);
    path->mVtable = botw::guest_to_host<const void>(kFixedSafeString32Vtable);

    const u32 region_lang = botw::abi::call<u32>(kGetRegionLanguage);
    constexpr EnumTableDesc kRegionLangDesc{
        16u,         95,          94u,         0x10485d30u, 0x10490df0u, 0x10490df4u,
        0x10485d34u, 0x10490d84u, 0x102f6930u, 0x102f6728u, 0x102f6758u, 0x1047b028u,
    };
    const char* text = lookupEnumText(region_lang, kRegionLangDesc);
    botw::abi::call<void>(kBufferedSafeStringFormat, path.ptr(),
                          botw::guest_to_host<const char>(0x102f6990u), text);

    botw::GuestLocal<be<u32>> status;
    void* res = botw::abi::call<void*>(kHandleLoad, mMsgPackHandle.get(), path.ptr(), req.ptr(),
                                       status.ptr());

    auto* guard = botw::guest_to_host<be<u32>>(0x10485eecu);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x104868ecu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = 0x102f6890u;
    }
    if (res) {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(res));
        const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 12u);
        if (botw::abi::call<u32>(check_fn, res, typeinfo) == 0u)
            res = nullptr;
    }

    const u32 res_addr = botw::host_to_guest(res);
    *out_size = *botw::guest_to_host<be<u32>>(res_addr + 8u);
    void* data = botw::guest_to_host<gptr<void>>(res_addr + 4u)->get();
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
    return data;
#else
    (void)out_size;
    return nullptr;
#endif
}

void LayoutResourceMgr::loadLangFont() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kHandleRequestUnload, mLangFontHandle.get());
    botw::abi::call<void>(kHandleWaitForResource, mLangFontHandle.get());
    mLangFontState = 0u;

    botw::GuestLocal<LoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x102f69f8u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag1a = 0;
    req->mBufferSize = 8192u;
    req->mFlag16 = 1;

    botw::GuestLocal<sead::FixedSafeString<32>> path;
    path->mStringTop = path->mBuffer;
    path->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
    path->mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringInit, path.ptr());
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    path->mBuffer[0] = static_cast<char>(nul);
    path->mVtable = botw::guest_to_host<const void>(kFixedSafeString32Vtable);

    const u32 lang = botw::abi::call<u32>(kGetLanguage);
    constexpr EnumTableDesc kLangDesc{
        6u,          23,          22u,         0x10485d20u, 0x10492484u, 0x1049246cu,
        0x10485d24u, 0x10492410u, 0x102f6918u, 0x102f66b0u, 0x102f66e0u, 0x1047b01cu,
    };
    const char* text = lookupEnumText(lang, kLangDesc);
    botw::abi::call<void>(kBufferedSafeStringFormat, path.ptr(),
                          botw::guest_to_host<const char>(0x102f6a0cu), text);

    botw::abi::call<void>(kHandleRequestLoad, mLangFontHandle.get(), path.ptr(), req.ptr(), 0u);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#endif
}

void LayoutResourceMgr::loadVersion() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<LoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());

    botw::GuestLocal<sead::SafeString> req_name(sead::SafeString::fromGuestAddr(0x102f6a94u));
    botw::abi::call<void>(kSafeStringAssign, &req->mRequester, req_name.ptr());

    req->mFlag1a = 0;
    botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(0x102f6aa8u));
    botw::abi::call<void>(kHandleRequestLoad, mVersionHandle.get(), path.ptr(), req.ptr(), 0u);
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

BOTW_EXPORT(0x035f7d70, &LayoutResourceMgr::loadMsgPack);
BOTW_EXPORT(0x035f82a4, &LayoutResourceMgr::loadLangFont);
BOTW_EXPORT(0x035f8728, &LayoutResourceMgr::loadVersion);
BOTW_EXPORT(0x035f89d4, &LayoutResourceMgr::loadCommonLayoutArchive);

} // namespace ksys::ui
