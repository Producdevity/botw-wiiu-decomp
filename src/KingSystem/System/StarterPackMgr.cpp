// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/System/StarterPackMgr.h"

#include "prim/seadSafeString.h"

namespace ksys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kGameConfigInstance = 0x1047b3fcu;
constexpr u32 kRegisterPackExtension = 0x037fbd08u;
constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
constexpr u32 kLoadRequestDtor = 0x037e5be8u;
constexpr u32 kHandleRequestLoad = 0x037e63a4u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kGetRegionLanguage = 0x030adcf0u;
constexpr u32 kEnumGetLock = 0x030ac724u;
constexpr u32 kCriticalSectionLock = 0x030bb668u;
constexpr u32 kCriticalSectionUnlock = 0x030bb69cu;
constexpr u32 kEnumParseText = 0x030ac648u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kRegisterAtexit = 0x0420ce6cu;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString128Vtable = 0x102b8a98u;
constexpr u32 kFixedSafeString95InitVtable = 0x102b89f0u;
constexpr u32 kFixedSafeString95FinalVtable = 0x102b8a20u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kRegionLangTableGuard = 0x10485d30u;
constexpr u32 kRegionLangTextGuard = 0x10485d34u;
constexpr u32 kRegionLangTablePtr = 0x10490df0u;
constexpr u32 kRegionLangTableArray = 0x10490df4u;
constexpr u32 kRegionLangTextBuf = 0x10490d84u;
constexpr u32 kRegionLangRawText = 0x102b8c28u;
constexpr u32 kRegionLangAtexitNode = 0x1046e120u;

struct LoadRequestBuf {
    be<u8> mFlag00;
    BOTW_PAD(0x01, 0x07);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x0a);
    be<u8> mFlag1a;
    BOTW_PAD(0x1b, 0x1d);
    gptr<void> mArena;
    BOTW_PAD(0x3c, 0x14);
};
BOTW_CHECK_SIZE(LoadRequestBuf, 0x50);
BOTW_CHECK_OFFSET(LoadRequestBuf, mRequester, 0x08);
BOTW_CHECK_OFFSET(LoadRequestBuf, mFlag1a, 0x1a);
BOTW_CHECK_OFFSET(LoadRequestBuf, mArena, 0x38);

struct FixedString95 {
    gptr<char> mStringTop;
    gptr<const void> mVtable;
    be<s32> mBufferSize;
    char mBuffer[95];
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

const char* getRegionLanguageText(u32 region_lang) {
    auto* table_guard = botw::guest_to_host<be<u32>>(kRegionLangTableGuard);
    auto* table_ptr = botw::guest_to_host<be<u32>>(kRegionLangTablePtr);
    if (static_cast<u32>(*table_guard) == 0u) {
        *table_guard = 1u;
        *table_ptr = 0u;
    }
    if (region_lang >= 16u)
        return nullptr;

    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    if (static_cast<u32>(*table_ptr) == 0u) {
        void* lock = botw::abi::call<void*>(kEnumGetLock);
        botw::abi::call<void>(kCriticalSectionLock, lock);
        if (static_cast<u32>(*table_ptr) == 0u) {
            auto* text_guard = botw::guest_to_host<be<u32>>(kRegionLangTextGuard);
            auto* text_str = botw::guest_to_host<FixedString95>(kRegionLangTextBuf);
            if (static_cast<u32>(*text_guard) == 0u) {
                *text_guard = 1u;
                text_str->mStringTop = text_str->mBuffer;
                text_str->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
                text_str->mBufferSize = 95;
                botw::abi::call<void>(kBufferedSafeStringInit, text_str);
                text_str->mVtable = botw::guest_to_host<const void>(kFixedSafeString95InitVtable);

                botw::GuestLocal<sead::SafeString> src(
                    sead::SafeString::fromGuestAddr(kRegionLangRawText));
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
                text_str->mVtable = botw::guest_to_host<const void>(kFixedSafeString95FinalVtable);
                botw::abi::call<void>(kRegisterAtexit,
                                      botw::guest_to_host<void>(kRegionLangAtexitNode));
            }
            const u32 vtbl = text_str->mVtable.raw();
            const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 28u);
            botw::abi::call<void>(fn, text_str);
            const u32 len = boundedStrLen(text_str->mStringTop.get(), nul);
            if (len == 94u) {
                const u32 vtbl2 = text_str->mVtable.raw();
                const u32 fn2 = *botw::guest_to_host<be<u32>>(vtbl2 + 28u);
                botw::abi::call<void>(fn2, text_str);
                botw::abi::call<void>(kEnumParseText,
                                      botw::guest_to_host<void>(kRegionLangTableArray),
                                      text_str->mStringTop.get(), 16u);
            }
            *table_ptr = kRegionLangTableArray;
        }
        botw::abi::call<void>(kCriticalSectionUnlock, lock);
    }

    const u32 table_addr = static_cast<u32>(*table_ptr);
    const u32 entry_addr = *botw::guest_to_host<be<u32>>(table_addr + region_lang * 4u);
    return botw::guest_to_host<const char>(entry_addr);
}

void loadPackPair(res::HandleBuf* main_pack, res::HandleBuf* lang_pack, void* overlay_arena,
                  u32 ext_addr, u32 req_name_addr, u32 main_path_addr, u32 lang_fmt_addr) {
    u8* cfg = botw::guest_to_host<gptr<u8>>(kGameConfigInstance)->get();
    if (cfg[0x349] != 0)
        return;

    {
        botw::GuestLocal<sead::SafeString> ext(sead::SafeString::fromGuestAddr(ext_addr));
        botw::abi::call<void>(kRegisterPackExtension, 1u, ext.ptr());
    }

    botw::GuestLocal<LoadRequestBuf> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(
            sead::SafeString::fromGuestAddr(req_name_addr));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag00 = 1;
    req->mFlag1a = 0;
    req->mArena = overlay_arena;
    {
        botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(main_path_addr));
        botw::abi::call<void>(kHandleRequestLoad, main_pack, path.ptr(), req.ptr(), 0u);
    }

    botw::GuestLocal<sead::FixedSafeString<128>> lang_path;
    lang_path->mStringTop = lang_path->mBuffer;
    lang_path->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
    lang_path->mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, lang_path.ptr());
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    lang_path->mBuffer[0] = static_cast<char>(nul);
    lang_path->mVtable = botw::guest_to_host<const void>(kFixedSafeString128Vtable);

    const u32 region_lang = botw::abi::call<u32>(kGetRegionLanguage);
    const char* lang_text = getRegionLanguageText(region_lang);
    botw::abi::call<void>(kBufferedSafeStringFormat, lang_path.ptr(),
                          botw::guest_to_host<const char>(lang_fmt_addr), lang_text);
    botw::abi::call<void>(kHandleRequestLoad, lang_pack, lang_path.ptr(), req.ptr(), 0u);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
}
#endif

} // namespace

void StarterPackMgr::loadBootupPacks() {
#if BOTW_GUEST_LAYOUT
    loadPackPair(&mBootupPack, &mBootupLangPack, mOverlayArena.get(), 0x102b8cdcu, 0x102b8cf8u,
                 0x102b8d08u, 0x102b8ce4u);
#endif
}

void StarterPackMgr::loadTitleBGPacks() {
#if BOTW_GUEST_LAYOUT
    loadPackPair(&mTitleBGPack, &mTitleBGLangPack, mOverlayArena.get(), 0x102b8d44u, 0x102b8d60u,
                 0x102b8d4cu, 0x102b8d70u);
#endif
}

BOTW_EXPORT(0x0339044c, &StarterPackMgr::loadBootupPacks);
BOTW_EXPORT(0x03390880, &StarterPackMgr::loadTitleBGPacks);

} // namespace ksys
