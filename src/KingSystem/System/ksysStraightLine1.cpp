#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

struct GuestPairU32 {
    be<u32> first;
    be<u32> second;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = *botw::guest_to_host<be<u32>>(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline s32 readS32(const u8* p) { return *reinterpret_cast<const be<s32>*>(p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void writeGuestSafeString(u32 addr, u32 strAddr) {
    writeGuestU32(addr, strAddr);
    writeGuestU32(addr + 4u, 0x10263910u);
}

[[maybe_unused]] inline void writeGuestSafeStringRange(u32 startAddr, const u32* strAddrs,
                                                       u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeGuestSafeString(startAddr + i * 8u, strAddrs[i]);
    }
}

[[maybe_unused]] inline void addGraphEdgePairs(u8* graphObj, botw::GuestLocal<GuestPairU32>& pair,
                                               const u8 (*edges)[2], u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        pair->first = edges[i][0];
        pair->second = edges[i][1];
        callVoid(0x034d8b60u, graphObj, &pair->first, &pair->second, 1u);
    }
}

[[maybe_unused]] inline void emitDebugMetric(u8* ctx, u8* param2, u8* outBuf, u8* state,
                                             u32 styleWord, u32 labelStrAddr, u32 flag,
                                             u32 valueOffset, botw::GuestLocal<GuestSafeString>& ss,
                                             botw::GuestLocal<be<u32>>& outHandle) {
    ss->cstr = labelStrAddr;
    ss->vtbl = 0x10263910u;
    *outHandle = callU32(0x0398a7bcu, outBuf, flag, ss.ptr());
    const f32 metricVal = static_cast<f32>(readS32(state + valueOffset));
    callVoid(0x034332b0u, metricVal, ctx, param2, outBuf, styleWord, outHandle.ptr());
}

} // namespace

namespace ksys {

void registerParamEntries0371fbd4(u8* owner, u8* paramContainer, u32 callParam2, u32 callParam3,
                                  u32 callParam4) {
    struct Entry {
        u32 fieldOffset;
        u32 vtblOffset;
        u32 str1;
        u32 str2;
        u32 id;
        u32 callee;
    };

    static constexpr std::array<Entry, 20> kEntries = {{
        {0x288u, 0x28cu, 0x1030d6b8u, 0x1030d74cu, 1u, 0x0373ad88u},
        {0x42cu, 0x430u, 0x1030d7b8u, 0x1030d680u, 0x17u, 0x0373afd0u},
        {0x274u, 0x278u, 0x1030d7c4u, 0x1030d688u, 2u, 0x0373b218u},
        {0x350u, 0x354u, 0x1030d710u, 0x1030d7d4u, 7u, 0x0373b460u},
        {0x2ecu, 0x2f0u, 0x1030d6c8u, 0x1030d7e0u, 0xbu, 0x0373b6a8u},
        {0x2b0u, 0x2b4u, 0x1030d6e0u, 0x1030d690u, 3u, 0x0373b8f0u},
        {0x2c4u, 0x2c8u, 0x1030d7f0u, 0x1030d808u, 4u, 0x0373bb38u},
        {0x328u, 0x32cu, 0x1030d758u, 0x1030d674u, 5u, 0x0373bd80u},
        {0x33cu, 0x340u, 0x1030d814u, 0x1030d824u, 6u, 0x0373bfc8u},
        {0x2d8u, 0x2dcu, 0x1030d768u, 0x1030d830u, 10u, 0x0373c210u},
        {0x300u, 0x304u, 0x1030d83cu, 0x1030d698u, 0xcu, 0x0373c458u},
        {0x314u, 0x318u, 0x1030d6f0u, 0x1030d77cu, 0xdu, 0x0373c6a0u},
        {0x3a0u, 0x3a4u, 0x1030d700u, 0x1030d6a0u, 0x11u, 0x0373c8e8u},
        {0x3b4u, 0x3b8u, 0x1030d858u, 0x1030d6a8u, 0x12u, 0x0373cb30u},
        {0x3c8u, 0x3ccu, 0x1030d868u, 0x1030d6b0u, 0x13u, 0x0373cd78u},
        {0x3dcu, 0x3e0u, 0x1030d788u, 0x1030d67cu, 0x14u, 0x0373cfc0u},
        {0x404u, 0x408u, 0x1030d878u, 0x1030d88cu, 8u, 0x0373d208u},
        {0x3f0u, 0x3f4u, 0x1030d794u, 0x1030d898u, 0x15u, 0x0373d450u},
        {0x418u, 0x41cu, 0x1030d724u, 0x1030d7a8u, 0x16u, 0x0373d698u},
        {0x440u, 0x444u, 0x1030d738u, 0x1030d8a4u, 0x18u, 0x0373d8e0u},
    }};

    u8* holder = readPtr(paramContainer + 0x68u);
    botw::GuestLocal<GuestSafeString> str1;
    botw::GuestLocal<GuestSafeString> str2;
    botw::GuestLocal<GuestSafeString> str3;

    for (const Entry& entry : kEntries) {
        str1->cstr = entry.str1;
        str1->vtbl = 0x10263910u;
        str2->cstr = entry.str2;
        str2->vtbl = 0x10263910u;

        const u32 vtbl = readU32(holder + entry.vtblOffset);
        callVoid(readGuestU32(vtbl + 0x1cu), holder + entry.fieldOffset);

        str3->cstr = readU32(holder + entry.fieldOffset);
        str3->vtbl = 0x10263910u;

        callVoid(entry.callee, owner, paramContainer, entry.id, str1.ptr(), str2.ptr(), str3.ptr(),
                 callParam2, callParam3, callParam4);
    }
}

void initStaticTable033d2260() {
    static constexpr std::array<u32, 62> kEntryStrs = {
        0x102bc840u, 0x102bc9b0u, 0x102bc9d0u, 0x102bc858u, 0x102bc9e8u, 0x102bca04u, 0x102bca20u,
        0x102bca40u, 0x102bc688u, 0x102bc6a0u, 0x102bc6b8u, 0x102bc6d0u, 0x102bca60u, 0x102bca74u,
        0x102bca88u, 0x102bca9cu, 0x102bcab0u, 0x102bcac4u, 0x102bc874u, 0x102bc888u, 0x102bcad8u,
        0x102bcaf4u, 0x102bcb08u, 0x102bcb1cu, 0x102bcb30u, 0x102bc790u, 0x102bcb44u, 0x102bcb5cu,
        0x102bcb74u, 0x102bcb90u, 0x102bc8a0u, 0x102bc8b4u, 0x102bcbacu, 0x102bcbc8u, 0x102bcbe4u,
        0x102bc7a4u, 0x102bc7b8u, 0x102bc7ccu, 0x102bc8c8u, 0x102bc8e4u, 0x102bc900u, 0x102bc91cu,
        0x102bc938u, 0x102bc954u, 0x102bc970u, 0x102bc990u, 0x102bcc00u, 0x102bc6e8u, 0x102bc700u,
        0x102bc718u, 0x102bc730u, 0x102bc748u, 0x102bc760u, 0x102bc778u, 0x102bcc28u, 0x102bcc48u,
        0x102bcc68u, 0x102bc7e0u, 0x102bc7fcu, 0x102bcc88u, 0x102bc818u, 0x102bc82cu,
    };

    writeGuestU32(0x10552cb4u, readGuestU32(0x102bc684u));
    writeGuestU32(0x10552cb8u, readGuestU32(0x102bc4d0u));
    writeGuestU32(0x10552cbcu, 0x008004efu);
    writeGuestU32(0x10552cb0u, 0u);

    const u64 token = callU64(0x040050a8u);
    writeGuestU32(0x10552ca0u, static_cast<u32>(token >> 32));
    writeGuestU32(0x10552ca4u, static_cast<u32>(token));

    writeGuestU32(0x10552ca8u, 0u);
    writeGuestU32(0x10552cacu, 0u);
    writeGuestU32(0x10552eb0u, 0u);
    writeGuestU32(0x10552ed8u, 0x10263950u);
    writeGuestU32(0x10552eb4u, 1u);

    const u32 defaultFloat = readGuestU32(0x102bc1ecu);
    writeGuestU32(0x10552ebcu, defaultFloat);
    writeGuestU32(0x10552ec0u, defaultFloat);
    writeGuestU32(0x10552ec4u, defaultFloat);
    writeGuestU32(0x10552ec8u, defaultFloat);
    writeGuestU32(0x10552eccu, defaultFloat);
    writeGuestU32(0x10552ed0u, defaultFloat);

    writeGuestU32(0x10552edcu, 0x100u);
    writeGuestU32(0x10552ed4u, 0x10552ee0u);
    callVoid(0x030b0fbcu, guestPtr(0x10552ed4u));

    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeGuestU8(readGuestU32(0x10552ed4u), nul);
    writeGuestU32(0x10552ed8u, 0x102bbe58u);
    callVoid(0x0420ce6cu, guestPtr(0x1046ed4cu));

    for (u32 i = 0u; i < kEntryStrs.size(); ++i) {
        const u32 ssAddr = 0x10552cc0u + i * 8u;
        writeGuestSafeString(ssAddr, kEntryStrs[i]);
        writeGuestU32(0x1046ee0cu + i * 0x14u, ssAddr);
    }
}

void initCollisionGraph0336ae18(u8* self, u8* heap, u32 unusedArg, u8* param4, u32 param5) {
    (void)unusedArg;

    static constexpr u8 kPrimaryEdges[][2] = {
        {8u, 0u},  {8u, 1u},   {8u, 2u},  {8u, 5u},  {8u, 12u}, {8u, 4u},   {8u, 3u}, {9u, 4u},
        {9u, 3u},  {10u, 0u},  {10u, 1u}, {10u, 2u}, {10u, 5u}, {10u, 12u}, {0u, 0u}, {1u, 0u},
        {2u, 0u},  {5u, 0u},   {12u, 0u}, {4u, 0u},  {3u, 0u},  {1u, 1u},   {2u, 1u}, {5u, 1u},
        {12u, 1u}, {3u, 1u},   {2u, 2u},  {5u, 2u},  {12u, 2u}, {4u, 2u},   {3u, 2u}, {5u, 5u},
        {12u, 5u}, {12u, 12u}, {4u, 12u}, {3u, 12u},
    };
    static constexpr u8 kSecondaryEdges[][2] = {
        {6u, 0u}, {6u, 2u}, {6u, 3u}, {6u, 4u}, {6u, 14u}, {6u, 12u}, {6u, 1u},
    };

    u32 flags = readU32(self + 0x60u);
    self[0x58] = 1u;
    if (((flags >> 9) & 1u) != 0u) {
        callVoid(0x037b5e8cu, param4, guestPtr(0x102b5f2cu), param5, self + 0x28u, 0u, 0u, 1u);
        callVoid(0x037b5e8cu, param4, guestPtr(0x102b5f14u), param5, self + 0x30u, 0u, 0u, 1u);
        callVoid(0x037b5e8cu, param4, guestPtr(0x102b5f4cu), param5, self + 0x38u, 0u, 0u, 1u);
        callVoid(0x037b5e8cu, param4, guestPtr(0x102b5f3cu), param5, self + 0x40u, 0u, 0u, 1u);
        callVoid(0x037b5e8cu, param4, guestPtr(0x102b5f58u), param5, self + 0x48u, 0u, 0u, 1u);
        flags = readU32(self + 0x60u);
    }
    writeU32(self + 0x60u, flags | 0x100u);

    botw::GuestLocal<GuestSafeString> ss;
    ss->cstr = 0x102b5f20u;
    ss->vtbl = 0x10263910u;
    u8* primaryGraph = callPtr(0x034d8a3cu, heap, 0x800u, 0x25u, ss.ptr(), 0u, 0u, 0u);
    writePtr(self + 0x64u, primaryGraph);
    writeU32(primaryGraph + 0x24u, 1u);

    botw::GuestLocal<GuestPairU32> pair;
    addGraphEdgePairs(primaryGraph, pair, kPrimaryEdges,
                      static_cast<u32>(sizeof(kPrimaryEdges) / sizeof(kPrimaryEdges[0])));

    if (readGuestU8(0x1046e10au) != 0u) {
        pair->first = 0x10u;
        pair->second = 7u;
        callVoid(0x034d8b60u, readPtr(self + 0x64u), &pair->first, &pair->second, 1u);
    }

    ss->cstr = 0x102b5f20u;
    ss->vtbl = 0x10263910u;
    u8* secondaryGraph = callPtr(0x034d8a3cu, heap, 0x800u, 7u, ss.ptr(), 0u, 0u, 0u);
    writePtr(self + 0x68u, secondaryGraph);

    addGraphEdgePairs(secondaryGraph, pair, kSecondaryEdges,
                      static_cast<u32>(sizeof(kSecondaryEdges) / sizeof(kSecondaryEdges[0])));

    writePtr(self + 0x6cu, callPtr(0x03461848u, heap));

    u8* memA = callPtr(0x0308e5a0u, 0x2cu, heap, 4u);
    u8* objA = (memA != nullptr) ? callPtr(0x0389c830u, memA) : nullptr;
    writePtr(self + 0x50u, objA);
    callVoid(0x0389c8a0u, objA, heap);

    u8* memB = callPtr(0x0308e5a0u, 0xd4u, heap, 4u);
    u8* objB = (memB != nullptr) ? callPtr(0x0336ed00u, memB) : nullptr;
    writePtr(self + 0x54u, objB);
    callVoid(0x0336ee84u, objB, heap);

    writeU32(self + 0x70u, 0u);
}

void initStaticTable032f4b00() {
    static constexpr std::array<u32, 43> kGroup0 = {
        0x102ac344u, 0x102ac444u, 0x102ac454u, 0x102ac464u, 0x102ac3c8u, 0x102ac470u, 0x102ac47cu,
        0x102ac3d4u, 0x102ac39cu, 0x102ac34cu, 0x102ac320u, 0x102ac3e0u, 0x102ac328u, 0x102ac354u,
        0x102ac490u, 0x102ac304u, 0x102ac49cu, 0x102ac35cu, 0x102ac3b0u, 0x102ac3bcu, 0x102ac4b0u,
        0x102ac4bcu, 0x102ac364u, 0x102ac4ccu, 0x102ac4d8u, 0x102ac36cu, 0x102ac330u, 0x102ac374u,
        0x102ac31cu, 0x102ac4e8u, 0x102ac338u, 0x102ac4f4u, 0x102ac508u, 0x102ac30cu, 0x102ac518u,
        0x102ac528u, 0x102ac538u, 0x102ac314u, 0x102ac340u, 0x102ac340u, 0x102ac340u, 0x102ac544u,
        0x102ac554u,
    };
    static constexpr std::array<u32, 5> kGroup1 = {
        0x102ac340u, 0x102ac340u, 0x102ac340u, 0x102ac564u, 0x102ac570u,
    };
    static constexpr std::array<u32, 3> kGroup2 = {
        0x102ac3ecu,
        0x102ac57cu,
        0x102ac384u,
    };
    static constexpr std::array<u32, 3> kGroup3 = {
        0x102ac37cu,
        0x102ac3fcu,
        0x102ac594u,
    };
    static constexpr std::array<u32, 5> kGroup4 = {
        0x102ac5a8u, 0x102ac40cu, 0x102ac5c4u, 0x102ac420u, 0x102ac434u,
    };

    writeGuestSafeStringRange(0x1054d5e8u, kGroup0.data(), static_cast<u32>(kGroup0.size()));
    callVoid(0x0420ce6cu, guestPtr(0x1046d714u));

    writeGuestSafeStringRange(0x1054d740u, kGroup1.data(), static_cast<u32>(kGroup1.size()));
    callVoid(0x0420ce6cu, guestPtr(0x1046d720u));

    writeGuestSafeStringRange(0x1054d768u, kGroup2.data(), static_cast<u32>(kGroup2.size()));
    callVoid(0x0420ce6cu, guestPtr(0x1046d72cu));

    writeGuestSafeStringRange(0x1054d780u, kGroup3.data(), static_cast<u32>(kGroup3.size()));
    callVoid(0x0420ce6cu, guestPtr(0x1046d738u));

    writeGuestSafeStringRange(0x1054d798u, kGroup4.data(), static_cast<u32>(kGroup4.size()));
}

void initLayoutManager0341131c(u8* config) {
    static constexpr std::array<u32, 7> kPaletteColors = {
        0xff0a1affu, 0x64ff00ffu, 0x00ffffffu, 0xffffff40u, 0x007fffffu, 0xff4800ffu, 0x7f794affu,
    };

    struct LayoutInitInfo {
        be<u32> layoutMgr;
        be<u32> callParam5;
        be<u32> objA;
        be<u32> objB;
        be<s32> range0Start;
        be<s32> range0End;
        be<s32> range1Start;
        be<s32> range1End;
        be<u32> range2A;
        be<u32> range2B;
        u8 mode;
        u8 pad[3];
        be<u32> field2C;
        be<u32> field30;
        be<u32> field34;
    };

    struct LookupQuery {
        u8 head[0x20];
        be<u32> flags;
        u8 mid[0x24];
        u8 safeStr[8];
        be<u32> layoutMgr;
        u8 tail[4];
    };

    botw::GuestLocal<GuestSafeString> ss;
    ss->cstr = 0x102c1dd8u;
    ss->vtbl = 0x10263910u;

    u8* layoutMgr = callPtr(0x030a5fa0u, 0u, ss.ptr(), readU32(config), 4u, 1u, 0u);
    u8* resMgr = readGuestPtr(0x1047b04cu);
    callVoid(0x035f85c0u, resMgr, layoutMgr, 0u);

    botw::GuestLocal<be<u32>> msgSize{0u};
    u8* msgData = callPtr(0x035f7d70u, resMgr, msgSize.ptr());
    callVoid(0x03a37a70u, layoutMgr);

    u8* uiSys = readGuestPtr(0x1047e628u);
    callVoid(0x03a37b18u, uiSys, layoutMgr, 7u);

    const u32 uiVtbl = readU32(uiSys + 0x2cu);
    callVoid(readGuestU32(uiVtbl + 0x24u), uiSys, layoutMgr, msgData, static_cast<u32>(*msgSize));

    botw::GuestLocal<GuestPairU32> colorPair;
    for (u32 i = 0u; i < kPaletteColors.size(); ++i) {
        colorPair->first = kPaletteColors[i];
        colorPair->second = kPaletteColors[i];
        callVoid(0x03a37fe4u, uiSys, i, &colorPair->first, &colorPair->second);
    }

    callVoid(0x035f812cu, resMgr);

    botw::GuestLocal<LayoutInitInfo> initInfo{};
    initInfo->mode = 10u;
    initInfo->field34 = 0x200u;

    botw::GuestLocal<LookupQuery> query;
    callVoid(0x037e5bfcu, query.ptr());
    query->layoutMgr = 0u;
    ss->cstr = 0x102c1ddcu;
    ss->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, query->safeStr, ss.ptr());
    query->flags = 0x80u;
    query->layoutMgr = toGuestAddr(layoutMgr);

    u8* archiveMgr = readGuestPtr(0x1047c3c8u);
    u8* resInfo = callPtr(0x037f0eb8u, archiveMgr, query.ptr());
    callVoid(0x037e5be8u, query.ptr(), 0u);
    initInfo->range2A = readU32(resInfo + 4u);
    initInfo->range2B = readU32(resInfo + 8u);

    callVoid(0x037e5bfcu, query.ptr());
    query->layoutMgr = 0u;
    ss->cstr = 0x102c1e18u;
    ss->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, query->safeStr, ss.ptr());
    query->flags = 0x80u;
    query->layoutMgr = toGuestAddr(layoutMgr);

    resInfo = callPtr(0x037f0eb8u, archiveMgr, query.ptr());
    const s32 r1Start = readS32(resInfo + 4u);
    initInfo->range1Start = r1Start;
    initInfo->range1End = r1Start + readS32(resInfo + 8u);

    ss->cstr = 0x102c1df4u;
    ss->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, query->safeStr, ss.ptr());
    resInfo = callPtr(0x037f0eb8u, archiveMgr, query.ptr());
    const s32 r0Start = readS32(resInfo + 4u);
    initInfo->range0Start = r0Start;
    initInfo->range0End = r0Start + readS32(resInfo + 8u);
    callVoid(0x037e5be8u, query.ptr(), 0u);

    initInfo->callParam5 = readU32(config + 0x14u);
    initInfo->layoutMgr = toGuestAddr(layoutMgr);

    u8* memA = callPtr(0x0308e5a0u, 0x14u, layoutMgr, 4u);
    u8* objA = (memA != nullptr) ? callPtr(0x035ebbccu, memA) : nullptr;
    writePtr(resMgr + 0x20u, objA);
    initInfo->objA = toGuestAddr(objA);

    u8* memB = callPtr(0x0308e5a0u, 0x18u, layoutMgr, 4u);
    u8* objB = (memB != nullptr) ? callPtr(0x03a2ed34u, memB) : nullptr;
    initInfo->mode = 0x3eu;
    initInfo->objB = toGuestAddr(objB);

    callVoid(0x03a424e8u, layoutMgr);
    callVoid(0x03a4263cu, readGuestPtr(0x1047e650u), initInfo.ptr());
    callVoid(0x035f89d4u, resMgr, layoutMgr, readU32(config + 4u));
    callVoid(0x035fd518u, layoutMgr);
    callVoid(0x035fd5ccu, readGuestPtr(0x1047b054u), layoutMgr, readU32(config + 4u));
    callVoid(0x035ee404u, layoutMgr);

    u8* extraMgr = readGuestPtr(0x1047b014u);
    if (extraMgr != nullptr) {
        callVoid(0x035ee5acu, extraMgr, layoutMgr);
    }

    callVoid(0x03a353a0u, readGuestF32(0x102c1dd4u));
    const u32 lmVtbl = readU32(layoutMgr + 0x0cu);
    callVoid(readGuestU32(lmVtbl + 0x2cu), layoutMgr);
}

void drawDebugMetricsA03433360(u8* ctx, u8* param2, u8* outBuf, u8* state, u8* stylePtr) {
    const u32 styleWord = readU32(stylePtr);
    botw::GuestLocal<GuestSafeString> ss;
    botw::GuestLocal<be<u32>> outHandle;

    emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5dccu, 1u, 0x45cu, ss, outHandle);
    emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5d84u, 1u, 0x710u, ss, outHandle);
    emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5d90u, 1u, 0x4e4u, ss, outHandle);
    emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5df4u, 0u, 0x4d4u, ss, outHandle);
    emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5e04u, 1u, 0x638u, ss, outHandle);

    if (readS32(state + 0x488u) != 0x1e || readS32(state + 0x370u) >= 0) {
        emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5da0u, 1u, 0x498u, ss,
                        outHandle);
    }

    if (readS32(state + 0x7c8u) != 0) {
        emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5e10u, 1u, 0x7d8u, ss,
                        outHandle);
    }

    if (readS32(state + 0x76cu) != 0 || readS32(state + 0x78cu) != 0) {
        emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5d64u, 1u, 0x79cu, ss,
                        outHandle);
        if (readS32(state + 0x78cu) > 3) {
            emitDebugMetric(ctx, param2, outBuf, state, styleWord, 0x102c5db8u, 1u, 0x79cu, ss,
                            outHandle);
        }
    }
}

BOTW_EXPORT(0x0371fbd4, &registerParamEntries0371fbd4);
BOTW_EXPORT(0x033d2260, &initStaticTable033d2260);
BOTW_EXPORT(0x0336ae18, &initCollisionGraph0336ae18);
BOTW_EXPORT(0x032f4b00, &initStaticTable032f4b00);
BOTW_EXPORT(0x0341131c, &initLayoutManager0341131c);
BOTW_EXPORT(0x03433360, &drawDebugMetricsA03433360);

} // namespace ksys
