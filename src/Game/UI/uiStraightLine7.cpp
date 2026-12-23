#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(addr);
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f64>>(addr);
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u16>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u32>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s32>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<f32>*>(p);
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

struct GuestVector3f {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};

struct GuestEventRequest {
    std::array<u8, 0x30> pad0;
    be<u8> flag30;
    be<u8> flag31;
    be<u8> flag32;
    be<u8> flag33;
    be<u32> entryPtr;
    be<u32> val38;
    be<u32> callerPtr;
};
BOTW_CHECK_SIZE(GuestEventRequest, 0x40);
BOTW_CHECK_OFFSET(GuestEventRequest, flag30, 0x30);
BOTW_CHECK_OFFSET(GuestEventRequest, callerPtr, 0x3c);

struct GuestEventEntry {
    std::array<u8, 5> header;
    be<u8> flag5;
    be<u8> pad6;
    be<u8> flag7;
    std::array<u8, 0x118> body;
};
BOTW_CHECK_SIZE(GuestEventEntry, 0x120);
BOTW_CHECK_OFFSET(GuestEventEntry, flag5, 5);
BOTW_CHECK_OFFSET(GuestEventEntry, flag7, 7);

struct GuestOverlayArenaArg {
    be<u8> flag0;
    be<u8> flag1;
    be<u8> flag2;
    be<u8> flag3;
    be<u8> flag4;
    be<u8> flag5;
    be<u8> flag6;
    be<u8> pad7;
    be<u32> alignment;
    be<u32> size;
    be<f32> floatVal;
    be<u32> heap1;
    be<u32> heap2;
    GuestSafeString name;
};
BOTW_CHECK_SIZE(GuestOverlayArenaArg, 0x24);

struct GuestLoadArg {
    be<u8> flag0;
    std::array<u8, 7> pad1;
    GuestSafeString name;
    std::array<u8, 0x0a> pad10;
    be<u8> flag1a;
    std::array<u8, 0x19> pad1b;
    be<u32> device;
    be<u32> arena;
    std::array<u8, 0x14> tail;
};
BOTW_CHECK_SIZE(GuestLoadArg, 0x50);
BOTW_CHECK_OFFSET(GuestLoadArg, name, 0x08);
BOTW_CHECK_OFFSET(GuestLoadArg, flag1a, 0x1a);
BOTW_CHECK_OFFSET(GuestLoadArg, device, 0x34);
BOTW_CHECK_OFFSET(GuestLoadArg, arena, 0x38);

struct GuestSearchResult {
    be<u8> valid;
    std::array<u8, 3> pad1;
    be<u32> hasResult;
    be<u8> tailFlag;
    std::array<u8, 3> pad9;
};
BOTW_CHECK_SIZE(GuestSearchResult, 0x0c);

struct GuestUiProfileArg {
    GuestSafeString keyA;
    GuestSafeString keyB;
    be<f32> val0;
    be<f32> val1;
    be<f32> val2;
    be<f32> val3;
    be<u8> flag20;
    std::array<u8, 3> pad21;
};
BOTW_CHECK_SIZE(GuestUiProfileArg, 0x24);

template <size_t N>
[[maybe_unused]] inline void
initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& str, u32 customVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = 0x10263950u;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str->cstr)), readGuestU8(0x10263a00u));
    str->vtable = customVtable;
}

[[maybe_unused]] inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

[[maybe_unused]] inline f32 fmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

[[maybe_unused]] inline f64 packedUintToDouble(u32 val) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline void formatUiDualEntry(u8* self, u8* outBuf, u8* ctx, u32 vtableAddr,
                                               u32 fmtAddr) {
    botw::GuestLocal<GuestBufferedSafeString<32>> bufA;
    initBufferedSafeString(bufA, vtableAddr);

    botw::GuestLocal<GuestBufferedSafeString<32>> bufB;
    initBufferedSafeString(bufB, vtableAddr);

    callVoid(readGuestU32(readU32(self) + 0x44u), self, bufA.ptr(), ctx);
    callVoid(readGuestU32(readU32(self) + 0x4cu), self, bufB.ptr(), ctx);

    callVoid(readGuestU32(static_cast<u32>(bufA->vtable) + 0x1cu), bufA.ptr());
    u8* cstrA = guestPtr(static_cast<u32>(bufA->cstr));

    callVoid(readGuestU32(static_cast<u32>(bufB->vtable) + 0x1cu), bufB.ptr());
    u8* cstrB1 = guestPtr(static_cast<u32>(bufB->cstr));

    callVoid(readGuestU32(static_cast<u32>(bufB->vtable) + 0x1cu), bufB.ptr());
    u8* cstrB2 = guestPtr(static_cast<u32>(bufB->cstr));

    callVoid(0x030b0e10u, outBuf, guestPtr(fmtAddr), cstrA, cstrB1, cstrB2);
}

[[maybe_unused]] inline void initUiCaptureTexture(u8* self, u8* texData, u8* texParam,
                                                  u32 slotOffset, u32 modeId) {
    callVoid(0x04004e58u, texData, texParam);
    writePtr(self + 0xc8u, callPtr(0x03c07520u, texData));

    u8* texObj = callPtr(0x02f38ec0u, readGuestPtr(0x1046bdd8u) + slotOffset);
    callVoid(0x03aee228u, texObj, texData, 0u);
    callVoid(0x04004fd0u, self + 0x2cu, texObj + 0x18u, 0x74u, 0u);

    writeU32(self + 0xacu, readU32(self + 0x38u));
    writeU32(self + 0xa4u, readU32(self + 0x3cu));
    writeU32(self + 0xb0u, 0x00010203u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xa0u, 0u);
    callVoid(0x040046c8u, self + 0x2cu);

    botw::GuestLocal<std::array<u8, 4>> flagBuf;
    callVoid(0x03c53d80u, flagBuf.ptr(), modeId, 1u);

    s32 width = readS32(texObj + 0x1cu);
    if (width < 1) {
        width = 1;
    }
    s32 height = static_cast<s32>(callU32(0x03a7e470u, texObj));
    const s32 texHeight = readS32(texObj + 0x20u);
    if (height < texHeight) {
        height = texHeight;
    }

    writeU32(self + 0x20u, 1u);
    writeU16(self + 0x24u, static_cast<u16>(width));
    writeU16(self + 0x26u, static_cast<u16>(height));
    writeU8(self + 0xccu, 1u);
    writeU8(self + 0x28u, flagBuf.ptr()->data()[3]);
}

} // namespace

namespace uking::ui {

void updateUiNoticeStatus(u8* screen) {
    if (readGuestU32(0x1054498cu) != 0u) {
        botw::GuestLocal<GuestSafeString> statusTag;
        statusTag->cstr = 0x1024df4cu;
        statusTag->vtable = 0x10263910u;
        callVoid(0x030b0cb8u, screen + 0x1c34u, statusTag.ptr());
        callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10545190u));
        return;
    }
    if (readGuestU32(0x10544988u) == 0u) {
        botw::GuestLocal<GuestBufferedSafeString<20>> msgBuf;
        initBufferedSafeString(msgBuf, 0x1024dbb4u);

        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr->cstr = callU32(0x02ec9a50u, readGuestPtr(0x10469a78u));
        nameStr->vtable = 0x10263930u;

        callVoid(readGuestU32(static_cast<u32>(msgBuf->vtable) + 0x1cu), msgBuf.ptr());
        u8* dstPtr = guestPtr(static_cast<u32>(msgBuf->cstr));
        callVoid(readGuestU32(static_cast<u32>(nameStr->vtable) + 0x1cu), nameStr.ptr());
        callVoid(0x030b45d4u, dstPtr, static_cast<u32>(msgBuf->bufferSize),
                 guestPtr(static_cast<u32>(nameStr->cstr)), 0xffffffffu);
        callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10545220u));
        return;
    }
    writeU8(screen + 0x1ba1u, 1u);
    callVoid(0x030030f0u, screen);
}

void registerUiParamFields(u8* self, u8* paramPack) {
    struct FieldDesc {
        u32 offset;
        u32 keyAddr;
    };
    static constexpr std::array<FieldDesc, 9> kFields = {{
        {0x04u, 0x101ada28u},
        {0x08u, 0x101ada3cu},
        {0x0cu, 0x101ad9ecu},
        {0x10u, 0x101ada50u},
        {0x14u, 0x101ad9fcu},
        {0x18u, 0x101ada10u},
        {0x20u, 0x101ada68u},
        {0x24u, 0x101ad9d8u},
        {0x1cu, 0x101ada78u},
    }};

    botw::GuestLocal<GuestSafeString> keyStr;
    for (const auto& field : kFields) {
        keyStr->cstr = field.keyAddr;
        keyStr->vtable = 0x10263910u;
        callVoid(0x030e9be0u, paramPack, self + field.offset, keyStr.ptr());
    }
}

void initUiShopScreenPanes(u8* screen) {
    u8* rootGroup = callPtr(0x03a307b8u, readPtr(screen + 0x0cu), guestPtr(0x10224ce4u));
    writePtr(screen + 0xbcu, rootGroup);
    if (rootGroup != nullptr) {
        u8* headerPane = callPtr(0x03a2f710u, rootGroup, guestPtr(0x10224cbcu), 1u);
        writePtr(screen + 0xc0u, headerPane);
        if (headerPane != nullptr) {
            callVoid(readGuestU32(readU32(headerPane + 0x14u) + 0xccu), headerPane);
        }

        struct PaneDesc {
            u32 offset;
            u32 nameAddr;
        };
        static constexpr std::array<PaneDesc, 8> kSubPanes = {{
            {0xc4u, 0x10224ca4u},
            {0xc8u, 0x10224cc4u},
            {0xccu, 0x10224cacu},
            {0xd0u, 0x10224cb4u},
            {0xd4u, 0x10224cf4u},
            {0xd8u, 0x10224d04u},
            {0xdcu, 0x10224cd4u},
            {0xe0u, 0x10224cccu},
        }};
        for (const auto& pane : kSubPanes) {
            writePtr(screen + pane.offset,
                     callPtr(0x03a2f710u, readPtr(screen + 0xbcu), guestPtr(pane.nameAddr), 1u));
        }
    }

    u8* listObj = readPtr(screen + 0x40u);
    u8* subObj = callPtr(readGuestU32(readU32(listObj) + 0x14u), listObj, guestPtr(0x1055846cu));
    writePtr(screen + 0x48u, subObj);
    callVoid(readGuestU32(readU32(subObj) + 0x1cu), subObj);
}

u32 dispatchUiEventRequest(u8* caller, u8* eventName, u8* entryName, u8* posPtr, u8 flagA,
                           u8 flagB) {
    u8* eventMgr = readGuestPtr(0x1046d3acu);
    if (eventMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<GuestEventEntry> entryBuf;
    callVoid(0x031ce948u, entryBuf.ptr());

    const u8 emptyChar = readGuestU8(0x10263a00u);
    const u8 firstEntryChar = readU8(readPtr(entryName));
    callVoid(readGuestU32(readU32(eventName + 4u) + 0x1cu), eventName);
    u8* eventCstr = readPtr(eventName);

    const u32 suffixAddr = (firstEntryChar == emptyChar) ? 0x101edf04u : 0x101edf02u;
    callVoid(readGuestU32(readU32(entryName + 4u) + 0x1cu), entryName);
    callVoid(0x031cf3d4u, entryBuf.ptr(), eventCstr, readPtr(entryName), guestPtr(suffixAddr));

    entryBuf->flag5 = flagB;
    entryBuf->flag7 = flagB;

    botw::GuestLocal<GuestEventRequest> req;
    req->callerPtr = 0u;
    req->flag30 = 1u;
    req->flag31 = 0u;
    req->entryPtr = 0u;
    req->flag32 = 0u;
    req->flag33 = 0u;
    req->val38 = 0u;

    callVoid(0x03c6fe5cu, posPtr, req.ptr());

    req->flag31 = flagA;
#if BOTW_GUEST_LAYOUT
    req->entryPtr = botw::host_to_guest(entryBuf.ptr());
    req->callerPtr = botw::host_to_guest(caller);
#else
    (void)caller;
    req->entryPtr = 0u;
    req->callerPtr = 0u;
#endif

    const u32 result = callU32(0x031ca008u, eventMgr, req.ptr());
    callVoid(0x031cf8d0u, entryBuf.ptr(), 2u);
    return result;
}

void initUiLayoutPreset57() {
    static constexpr std::array<u32, 3> kConstantPairs = {
        0x10527b14u,
        0x10527b18u,
        0x10527b1cu,
    };
    writeGuestU32(kConstantPairs[0], 0x101ea278u);
    writeGuestU32(kConstantPairs[1], 0x10263910u);
    writeGuestU32(kConstantPairs[2], 0x101ea25cu);
    writeGuestU32(0x10527b20u, 0x10263910u);
    writeGuestU32(0x10527b24u, 0u);
    writeGuestU32(0x10527b28u, 0u);
    writeGuestU32(0x10527b2cu, 0u);
    writeGuestU32(0x10527b30u, 0u);
    writeGuestU32(0x10527b34u, 0u);
    writeGuestU32(0x10527b38u, readGuestU32(0x101ea238u));
    writeGuestU32(0x10527b3cu, readGuestU32(0x101ea23cu));
    writeGuestU32(0x10527b40u, 0x008004efu);

    static constexpr std::array<u32, 20> kEntrySources = {
        0x101e9ef8u, 0x101ea240u, 0x101ea244u, 0x101e9ef8u, 0x101ea240u, 0x101e9ef8u, 0x101ea258u,
        0x101ea258u, 0x101ea258u, 0x101ea248u, 0x101ea24cu, 0x101e9ef8u, 0x101ea250u, 0x101ea24cu,
        0x101e9ef8u, 0x101ea248u, 0x101ea254u, 0x101e9ef8u, 0x101ea250u, 0x101ea254u,
    };
    for (u32 i = 0u; i < static_cast<u32>(kEntrySources.size()); ++i) {
        writeGuestU32(0x10527b44u + i * 4u, readGuestU32(kEntrySources[i]));
    }
    writeGuestU32(0x10527b94u, readGuestU32(0x101e9ef8u));
}

void initUiMapScreenPanes(u8* screen) {
    struct PaneDesc {
        u32 offset;
        u32 nameAddr;
    };
    static constexpr std::array<PaneDesc, 4> kMainPanes = {{
        {0x1b68u, 0x1024dfa8u},
        {0x1b70u, 0x1024dfbcu},
        {0x1b6cu, 0x1024dfb0u},
        {0x1b74u, 0x1024dfa0u},
    }};
    for (const auto& pane : kMainPanes) {
        writePtr(screen + pane.offset,
                 callPtr(0x03a2fe80u, readPtr(screen + 0x18u), guestPtr(pane.nameAddr), 1u));
    }

    writePtr(screen + 0x1b7cu,
             callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x1024dfc8u)));
    writePtr(screen + 0x1b80u,
             callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x1024dfd4u)));
    writePtr(screen + 0x1b78u,
             callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x1024dfe0u)));
    writePtr(screen + 0x1b84u, readPtr(screen + 0x18u));

    writePtr(screen + 0x1b88u, callPtr(0x03a3fd94u, screen, guestPtr(0x1024dfe0u)));
    writePtr(screen + 0x1b8cu, callPtr(0x03a3fd94u, screen, guestPtr(0x1024dfc8u)));
    writePtr(screen + 0x1b90u, callPtr(0x03a3fd94u, screen, guestPtr(0x1024dfd4u)));

    writeU8(screen + 0x1ba0u, 0u);
    writeU32(screen + 0x1b94u, 0xffffffffu);
    writeU32(screen + 0x1b98u, 0xffffffffu);

    callVoid(0x030b0cb8u, screen + 0x1c34u, guestPtr(0x10549fecu));

    u8* listObj = readPtr(screen + 0xd0u);
    u8* subObj = callPtr(readGuestU32(readU32(listObj) + 0x14u), listObj, guestPtr(0x105584dcu));
    writePtr(screen + 0xd8u, subObj);
    callVoid(readGuestU32(readU32(subObj) + 0x1cu), subObj);
}

u32 updateUiItemDetailWindow(u8* screen, u8* item) {
    u8* detailPane = readPtr(screen + 0x20e0u);
    if (item == nullptr || detailPane == nullptr) {
        return 0u;
    }

    botw::GuestLocal<GuestBufferedSafeString<256>> titleBuf;
    initBufferedSafeString(titleBuf, 0x10242b10u);
    callVoid(0x034e6f5cu, item, titleBuf.ptr());

    botw::GuestLocal<GuestBufferedSafeString<256>> descBuf;
    initBufferedSafeString(descBuf, 0x10242b10u);
    callVoid(0x034e6fc4u, item, descBuf.ptr());

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr());
    callVoid(0x03082c70u, titleBuf.ptr(), descBuf.ptr(), textBuf.ptr());

    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = 0x10243360u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x20e0u), paneName.ptr(), textBuf.ptr());

    callVoid(0x02fc49a4u, screen, item);
    callVoid(0x03a3fd18u, screen);
    callVoid(0x03a31b10u, readPtr(screen + 0x20e0u), 0u, 1u);
    callVoid(0x03060c94u, static_cast<f64>(readGuestF32(0x10242f6cu)), screen + 0x20f4u);
    return 1u;
}

void initUiOverlayArena(u8* self) {
    u8* heap = callPtr(0x02dbdd28u);
    writePtr(self + 0xd4u, heap);
    if (heap == nullptr) {
        return;
    }

    botw::GuestLocal<GuestSafeString> extName;
    extName->cstr = 0x101ea9acu;
    extName->vtable = 0x10263910u;
    callVoid(0x037fbbf4u, self + 0x10u, extName.ptr());

    u8* rawMem = callPtr(0x0308e5a0u, 0xb0u, readPtr(self + 0xd4u), 4u);
    u8* arena = (rawMem != nullptr) ? callPtr(0x037ddbf0u, rawMem) : nullptr;
    writePtr(self + 0xd8u, arena);

    botw::GuestLocal<GuestOverlayArenaArg> initArg;
    initArg->heap2 = 0u;
    initArg->alignment = 4u;
    initArg->flag4 = 1u;
    initArg->flag6 = 1u;
    initArg->floatVal = readGuestF32(0x101ea9a8u);
    initArg->flag0 = 0u;
    initArg->heap1 = 0u;
    initArg->flag1 = 0u;
    initArg->flag5 = 0u;
    initArg->flag3 = 0u;
    initArg->flag2 = 0u;
    initArg->name.cstr = 0x10263a00u;
    initArg->name.vtable = 0x10263910u;

    u8* curHeap = readPtr(self + 0xd4u);
    initArg->size = callU32(readGuestU32(readU32(curHeap + 0x0cu) + 0x84u), curHeap, 4u);
    initArg->flag2 = 0u;
    initArg->flag1 = 1u;
    initArg->flag0 = 1u;

    botw::GuestLocal<GuestSafeString> arenaName;
    arenaName->cstr = 0x101ea9b4u;
    arenaName->vtable = 0x10263910u;
    callVoid(0x030b0cb8u, &initArg->name, arenaName.ptr());

    initArg->heap2 = 0u;
    initArg->heap1 = readU32(self + 0xd4u);
    initArg->flag6 = 0u;
    initArg->flag4 = 0u;
    callVoid(0x037de078u, readPtr(self + 0xd8u), initArg.ptr());
}

void formatUiDistanceText(u8* self, u8* strOut) {
    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x101b4ee8u;
    paneKey->vtable = 0x10263910u;
    callVoid(readGuestU32(readU32(strOut + 4u) + 0x24u), strOut, paneKey.ptr());

    u8* target = callPtr(0x02c036e4u, self + 0x10u);
    if (target == nullptr) {
        return;
    }

    botw::GuestLocal<GuestVector3f> pos;
    pos->x = readF32(target + 0x798u);
    pos->y = readF32(target + 0x7a8u);
    pos->z = readF32(target + 0x7b8u);

    botw::GuestLocal<GuestBufferedSafeString<16>> distBuf;
    initBufferedSafeString(distBuf, 0x101b4e34u);
    callVoid(0x0307e008u, static_cast<f64>(readGuestF32(0x101b4edcu)), distBuf.ptr(), pos.ptr());

    callVoid(readGuestU32(readU32(self + 0xacu) + 0x1cu), self + 0xa8u);
    u8* labelCStr = readPtr(self + 0xa8u);
    callVoid(readGuestU32(static_cast<u32>(distBuf->vtable) + 0x1cu), distBuf.ptr());
    callVoid(0x030b0f34u, strOut, guestPtr(0x101b4ee0u), labelCStr,
             guestPtr(static_cast<u32>(distBuf->cstr)));
}

void updateUiQuestHeaderLabels(u8* screen, u8* argObj) {
    callVoid(0x02f2e2acu, screen, readPtr(screen + 0xa8u), screen + 0xd0u, argObj);

    u8* headerPane = readPtr(screen + 0xbcu);
    if (headerPane != nullptr) {
        callVoid(readGuestU32(readU32(headerPane + 0x14u) + 0xccu), headerPane);
    }

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr());

    botw::GuestLocal<GuestSafeString> msgKey;
    botw::GuestLocal<GuestSafeString> paneKey;

    msgKey->cstr = 0x10229078u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, guestPtr(0x105308bcu), msgKey.ptr(), textBuf.ptr());
    paneKey->cstr = 0x10229090u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x0cu), paneKey.ptr(), textBuf.ptr());

    msgKey->cstr = 0x10229080u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, guestPtr(0x105308bcu), msgKey.ptr(), textBuf.ptr());
    paneKey->cstr = 0x1022909cu;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(readPtr(screen + 0xc0u) + 0x0cu), paneKey.ptr(), textBuf.ptr());

    msgKey->cstr = 0x10229088u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, guestPtr(0x105308bcu), msgKey.ptr(), textBuf.ptr());
    paneKey->cstr = 0x1022909cu;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(readPtr(screen + 0xc4u) + 0x0cu), paneKey.ptr(), textBuf.ptr());
}

void formatUiDualEntryA(u8* self, u8* outBuf, u8* ctx) {
    formatUiDualEntry(self, outBuf, ctx, 0x101c4348u, 0x101c4418u);
}

void formatUiDualEntryB(u8* self, u8* outBuf, u8* ctx) {
    formatUiDualEntry(self, outBuf, ctx, 0x101c47bcu, 0x101c48acu);
}

void formatUiDualEntryC(u8* self, u8* outBuf, u8* ctx) {
    formatUiDualEntry(self, outBuf, ctx, 0x101c4d70u, 0x101c4f70u);
}

void loadUiArchiveResource(u8* self, u8* argStr) {
    botw::GuestLocal<GuestBufferedSafeString<128>> pathBuf;
    initBufferedSafeString(pathBuf, 0x101ea804u);

    callVoid(readGuestU32(readU32(argStr + 4u) + 0x1cu), argStr);
    callVoid(0x030b0e10u, pathBuf.ptr(), guestPtr(0x101ea9c4u), readPtr(argStr));

    botw::GuestLocal<GuestLoadArg> loadArg;
    callVoid(0x037e5bfcu, loadArg.ptr());

    botw::GuestLocal<GuestSafeString> resName;
    resName->cstr = 0x101ea9d4u;
    resName->vtable = 0x10263910u;
    callVoid(0x030b0cb8u, &loadArg->name, resName.ptr());

    loadArg->arena = readU32(self + 0xd8u);
    loadArg->flag0 = 1u;
    loadArg->flag1a = 0u;

    u8* aocMgr = readGuestPtr(0x1046cd60u);
    if (aocMgr != nullptr) {
        const u32 dev = callU32(0x0316709cu, aocMgr, pathBuf.ptr());
        loadArg->device = dev;
        writeU8(self + 0xdcu, (dev != 0u) ? 1u : 0u);
    }

    callVoid(0x037e63a4u, self + 0xa4u, pathBuf.ptr(), loadArg.ptr(), 0u);
    callVoid(0x037e5be8u, loadArg.ptr(), 0u);
}

u8* constructUiViewHelper(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x17cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02bc17a8u, self, argObj);
    writeU32(self + 0x0cu, 0x101b81bcu);
    writeU32(self + 0x14u, 0x101b83c4u);

    callVoid(0x04211384u, self + 0x70u, 0x0cu);
    callVoid(0x04211384u, self + 0x7cu, 0x18u);
    callVoid(0x0420cbd8u, self + 0x7cu, 3u, 8u, 0x02bc3410u);
    callVoid(0x04211384u, self + 0x94u, 0x18u);
    callVoid(0x0420cbd8u, self + 0x94u, 3u, 8u, 0x02bc3410u);
    callVoid(0x04211384u, self + 0xacu, 0x0cu);
    callVoid(0x04211384u, self + 0xb8u, 0x0cu);
    callVoid(0x04211384u, self + 0xc4u, 0x24u);
    callVoid(0x0420cbd8u, self + 0xc4u, 3u, 0x0cu, 0x02bc3530u);
    callVoid(0x04211384u, self + 0xe8u, 0x90u);
    callVoid(0x0420cbd8u, self + 0xe8u, 3u, 0x30u, 0x02bc345cu);
    writeU32(self + 0x178u, 0u);
    return self;
}

void initUiAlbumScreenPanes(u8* screen) {
    struct PaneDesc {
        u32 offset;
        u32 nameAddr;
    };
    static constexpr std::array<PaneDesc, 3> kPanes = {{
        {0x1b68u, 0x1023c624u},
        {0x1b70u, 0x1023c638u},
        {0x1b6cu, 0x1023c62cu},
    }};
    for (const auto& pane : kPanes) {
        writePtr(screen + pane.offset,
                 callPtr(0x03a2fe80u, readPtr(screen + 0x18u), guestPtr(pane.nameAddr), 1u));
    }

    writePtr(screen + 0x1b7cu,
             callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x1023c644u)));
    writePtr(screen + 0x1b80u,
             callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x1023c650u)));
    writePtr(screen + 0x1b84u, readPtr(screen + 0x18u));

    writePtr(screen + 0x1b8cu, callPtr(0x03a3fd94u, screen, guestPtr(0x1023c644u)));
    writePtr(screen + 0x1b90u, callPtr(0x03a3fd94u, screen, guestPtr(0x1023c650u)));

    writeU32(screen + 0x1c20u, 0xffffffffu);
    writeU32(screen + 0x1c24u, 0u);
    writeU32(screen + 0x1c30u, 0xffffffffu);
    writeU8(readPtr(screen + 0x1b94u), readGuestU8(0x10263a00u));

    u8* listObj = readPtr(screen + 0xd0u);
    u8* subObj = callPtr(readGuestU32(readU32(listObj) + 0x14u), listObj, guestPtr(0x105584dcu));
    writePtr(screen + 0xd8u, subObj);
    callVoid(readGuestU32(readU32(subObj) + 0x1cu), subObj);
}

void initUiSubWindowPanes(u8* self, u8* argObj) {
    u8* rootPane = readPtr(self);
    if (rootPane == nullptr) {
        return;
    }

    u8* mainPane = callPtr(0x03a2f710u, rootPane, guestPtr(0x1022bec4u), 0u);
    writePtr(self + 0x2f8u, mainPane);
    if (mainPane != nullptr) {
        callVoid(readGuestU32(readU32(mainPane + 0x14u) + 0xccu), mainPane);
    }

    struct PaneDesc {
        u32 offset;
        u32 nameAddr;
    };
    static constexpr std::array<PaneDesc, 6> kPanes = {{
        {0x2fcu, 0x1022bf00u},
        {0x300u, 0x1022bed4u},
        {0x304u, 0x1022beccu},
        {0x308u, 0x1022bedcu},
        {0x30cu, 0x1022bf0cu},
        {0x310u, 0x1022bee4u},
    }};
    for (const auto& pane : kPanes) {
        writePtr(self + pane.offset,
                 callPtr(0x03a2f710u, readPtr(self), guestPtr(pane.nameAddr), 0u));
    }

    u8* foundGroup = callPtr(0x03a307b8u, readPtr(self), guestPtr(0x1022bef0u));
    callVoid(0x02f3d1c8u, self + 0x30u, argObj, foundGroup, 1u);
}

void handleUiPromptMessage(u8* screen, u8* msgObj) {
    const u32 msgKind = readU32(msgObj + 0x28u);
    u32 msgNameAddr = 0u;
    if (msgKind == 0x78u) {
        msgNameAddr = 0x1023a890u;
    } else if (msgKind == 0x79u) {
        msgNameAddr = 0x1023a898u;
    } else {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr());

    botw::GuestLocal<GuestSafeString> groupName;
    groupName->cstr = 0x1023a8a0u;
    groupName->vtable = 0x10263910u;

    botw::GuestLocal<GuestSafeString> msgKey;
    msgKey->cstr = msgNameAddr;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, groupName.ptr(), msgKey.ptr(), textBuf.ptr());

    msgKey->cstr = 0x1023a8b8u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x18u), msgKey.ptr(), textBuf.ptr());
}

void resetOrUpdateUiProfile(s32 mode, u8* argObj) {
    if (mode == -99) {
        writeGuestU8(0x10463e6cu, 0u);
        callVoid(0x02c26748u);

        const f32 defaultVal = readGuestF32(0x101c1dc8u);
        botw::GuestLocal<GuestUiProfileArg> profileArg;
        profileArg->keyA.cstr = 0x10263a00u;
        profileArg->keyA.vtable = 0x10263910u;
        profileArg->keyB.cstr = 0x10263a00u;
        profileArg->keyB.vtable = 0x10263910u;
        profileArg->val0 = defaultVal;
        profileArg->val1 = defaultVal;
        profileArg->val2 = defaultVal;
        profileArg->val3 = defaultVal;
        profileArg->flag20 = 0u;

        botw::GuestLocal<GuestBufferedSafeString<32>> bufA;
        initBufferedSafeString(bufA, 0x101c152cu);

        botw::GuestLocal<GuestBufferedSafeString<32>> bufB;
        initBufferedSafeString(bufB, 0x101c152cu);

        callVoid(0x02c26110u, profileArg.ptr(), bufA.ptr(), bufB.ptr(), argObj);
        callVoid(0x02c3867cu, profileArg.ptr());
        return;
    }

    writeGuestU8(0x10463e6cu, 1u);
    callVoid(0x02c3dc0cu, mode, argObj);
}

u8* constructUiSaveScreen(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x213cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03008710u, self);
    writeU32(self + 0x10u, 0x10232300u);
    writeU32(self + 0x0cu, 0x10231dd0u);
    writeU32(self + 0xa8u, 0x10232310u);
    writeU32(self + 0xa4u, 0x10232328u);

    for (u32 off = 0x1b68u; off <= 0x1b90u; off += 4u) {
        writeU32(self + off, 0u);
    }

    callVoid(0x04211384u, self + 0x1b94u, 0x1d4u);
    callVoid(0x0420cbd8u, self + 0x1b94u, 3u, 0x9cu, 0x02f7b530u);
    callVoid(0x04211384u, self + 0x1d68u, 0x1d4u);
    callVoid(0x0420cbd8u, self + 0x1d68u, 3u, 0x9cu, 0x02f7b530u);
    writeU8(self + 0x1f3cu, 0u);
    writeU32(self + 0x1f40u, 0u);
    writeU32(self + 0x1f44u, 0u);
    callVoid(0x04211384u, self + 0x1f48u, 0x1f4u);
    writeGuestU32(0x1053469cu, 0u);
    return self;
}

void updateUiCharaPreview(u8* screen, u8* argStr, u32 flag) {
    callVoid(readGuestU32(readU32(argStr + 4u) + 0x1cu), argStr);
    botw::GuestLocal<be<u32>> slotA;
    *slotA.ptr() = callU32(0x0310de2cu, readGuestPtr(0x1046ca84u), readPtr(argStr));

    callVoid(readGuestU32(readU32(argStr + 4u) + 0x1cu), argStr);
    botw::GuestLocal<be<u32>> slotB;
    *slotB.ptr() = callU32(0x0310de04u, readGuestPtr(0x1046ca84u), readPtr(argStr));

    const u32 resIdAddr = (flag != 0u) ? 0x10545a04u : 0x105459dcu;
    u8* iconTex = callPtr(0x02e1d68cu, guestPtr(resIdAddr), readPtr(screen + 0x1bc4u), 0u);
    callVoid(0x03017754u, screen, slotA.ptr(), slotB.ptr(), iconTex);

    const u32 msgIdAddr = (flag != 0u) ? 0x105459f4u : 0x105459ccu;
    botw::GuestLocal<be<u32>> outMsgAddr;
    callVoid(0x02e1d794u, outMsgAddr.ptr(), guestPtr(msgIdAddr), readPtr(screen + 0x1bc4u), 0u);

    botw::GuestLocal<GuestSafeString> textStr;
    textStr->cstr = static_cast<u32>(*outMsgAddr.ptr());
    textStr->vtable = 0x10263910u;
    callVoid(0x030174e0u, screen, readPtr(screen + 0x1becu), textStr.ptr());
}

void updateUiCounterText(u8* self, u32 value) {
    u8* target = readPtr(self + 8u);
    if (target != nullptr) {
        const u32 count = callU32(0x03c457dcu, target);
        const f32 expectedVal =
            static_cast<f32>(packedUintToDouble(count) - readGuestF64(0x10227f08u));
        if (readF32(target + 0x0cu) != expectedVal) {
            u8* curTarget = readPtr(self + 8u);
            callVoid(readGuestU32(readU32(curTarget + 0x14u) + 0xd4u), curTarget);
        }
    }

    botw::GuestLocal<GuestBufferedSafeString<128>> strBuf;
    initBufferedSafeString(strBuf, 0x10227e50u);
    callVoid(0x030b0e10u, strBuf.ptr(), guestPtr(0x10227f10u), value);

    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = 0x10227f14u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082e18u, readPtr(self), paneName.ptr(), strBuf.ptr());
}

u32 handleUiTargetMessage(u8* self, u8* msg) {
    if (callU32(0x02b343fcu, self, msg) != 0u) {
        return 1u;
    }

    u8* typePtr = callPtr(readGuestU32(readU32(msg) + 0x24u), msg);
    if (readU32(typePtr) == 0x08000001u) {
        u8* sender = callPtr(readGuestU32(readU32(msg) + 0x2cu), msg);
        callVoid(0x0378dce8u, self, sender, 0u);
        writeU8(self + 0x1cu, 1u);

        u8* dataPtr = callPtr(readGuestU32(readU32(msg) + 0x14u), msg);
        writeU32(self + 0x0cu, readU32(dataPtr + 0x00u));
        writeU32(self + 0x10u, readU32(dataPtr + 0x04u));
        writeU32(self + 0x14u, readU32(dataPtr + 0x08u));
        writeU32(self + 0x18u, readU32(dataPtr + 0x0cu));
        return 1u;
    }
    return 0u;
}

void initUiCursorPanes(u8* screen) {
    u8* itemCtrl = callPtr(0x03a28580u, readPtr(screen + 0x1cu), guestPtr(0x10230954u));
    writePtr(screen + 0x1b6cu, itemCtrl);
    if (itemCtrl != nullptr) {
        u8* inner = readPtr(readPtr(itemCtrl + 0x0cu) + 0x0cu);
        writeU8(inner + 0x44u, readU8(inner + 0x44u) & 0xfeu);

        callVoid(0x03a31898u, readPtr(readPtr(screen + 0x1b6cu) + 0x0cu), 0u, 1u, 1u);

        itemCtrl = readPtr(screen + 0x1b6cu);
        writeU16(itemCtrl + 0x1eu, readU16(itemCtrl + 0x1eu) | 0x0200u);
        itemCtrl = readPtr(screen + 0x1b6cu);
        writeU16(itemCtrl + 0x1eu, readU16(itemCtrl + 0x1eu) | 0x0020u);

        u8* subPane = callPtr(0x03a2f84cu, readPtr(readPtr(screen + 0x1b6cu) + 0x0cu),
                              guestPtr(0x10230960u), 1u);
        writePtr(screen + 0x1b68u, subPane);
    }

    callVoid(readGuestU32(readGuestU32(0x10534298u) + 0x1cu), guestPtr(0x10534294u));
    u8* bgCtrl = callPtr(0x03a28580u, readPtr(screen + 0x1cu), readGuestPtr(0x10534294u));
    if (bgCtrl != nullptr) {
        callVoid(readGuestU32(readU32(bgCtrl + 0x10u) + 0x64u), bgCtrl, 1u);
        u8* inner = readPtr(readPtr(bgCtrl + 0x0cu) + 0x0cu);
        writeU8(inner + 0x44u, static_cast<u8>((readU8(inner + 0x44u) & 0xfeu) + 1u));
    }
}

void setUiNoticeTexts(u8* screen, u8* key0, u8* key1, u8* key2, u8* key3) {
    botw::GuestLocal<std::array<u8, 8>> textBuf0;
    botw::GuestLocal<std::array<u8, 8>> textBuf1;
    botw::GuestLocal<std::array<u8, 8>> textBuf2;
    botw::GuestLocal<std::array<u8, 8>> textBuf3;

    callVoid(0x03a38bf4u, textBuf0.ptr());
    callVoid(0x03a38bf4u, textBuf1.ptr());
    callVoid(0x03a38bf4u, textBuf2.ptr());
    callVoid(0x03a38bf4u, textBuf3.ptr());

    callVoid(0x03082c70u, guestPtr(0x1054496cu), key0, textBuf0.ptr());
    callVoid(0x03082c70u, guestPtr(0x1054496cu), key1, textBuf1.ptr());
    callVoid(0x03082c70u, guestPtr(0x1054496cu), key2, textBuf2.ptr());
    callVoid(0x03082c70u, guestPtr(0x1054496cu), key3, textBuf3.ptr());

    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = 0x1024ddc4u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b84u), paneName.ptr(), textBuf0.ptr());

    paneName->cstr = 0x1024ddd0u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b88u), paneName.ptr(), textBuf1.ptr());

    paneName->cstr = 0x1024ddd0u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b90u), paneName.ptr(), textBuf2.ptr());

    paneName->cstr = 0x1024ddd0u;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b8cu), paneName.ptr(), textBuf3.ptr());
}

BOTW_EXPORT(0x0300357c, &updateUiNoticeStatus);
BOTW_EXPORT(0x02b3b838, &registerUiParamFields);
BOTW_EXPORT(0x02f17bf0, &initUiShopScreenPanes);
BOTW_EXPORT(0x02ddf834, &dispatchUiEventRequest);
BOTW_EXPORT(0x02db3eac, &initUiLayoutPreset57);
BOTW_EXPORT(0x030050d4, &initUiMapScreenPanes);
BOTW_EXPORT(0x02fc5028, &updateUiItemDetailWindow);
BOTW_EXPORT(0x02dbddf8, &initUiOverlayArena);
BOTW_EXPORT(0x02ba804c, &formatUiDistanceText);
BOTW_EXPORT(0x02f2e3a8, &updateUiQuestHeaderLabels);
BOTW_EXPORT(0x02c426ec, &formatUiDualEntryA);
BOTW_EXPORT(0x02c451c8, &formatUiDualEntryB);
BOTW_EXPORT(0x02c48564, &formatUiDualEntryC);
BOTW_EXPORT(0x02dbdfc4, &loadUiArchiveResource);
BOTW_EXPORT(0x02bc2570, &constructUiViewHelper);
BOTW_EXPORT(0x02fa1f50, &initUiAlbumScreenPanes);
BOTW_EXPORT(0x02f3d658, &initUiSubWindowPanes);
BOTW_EXPORT(0x02f9ba3c, &handleUiPromptMessage);
BOTW_EXPORT(0x02c2b850, &resetOrUpdateUiProfile);
BOTW_EXPORT(0x02f7422c, &constructUiSaveScreen);
BOTW_EXPORT(0x03019934, &updateUiCharaPreview);
BOTW_EXPORT(0x02f27a2c, &updateUiCounterText);
BOTW_EXPORT(0x02b35f3c, &handleUiTargetMessage);
BOTW_EXPORT(0x02f6ee5c, &initUiCursorPanes);
BOTW_EXPORT(0x03001368, &setUiNoticeTexts);

} // namespace uking::ui
