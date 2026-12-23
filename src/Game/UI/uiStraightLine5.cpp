#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<s32>>(addr);
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<s32>>(addr) = val;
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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

struct GuestThreadWorkA {
    std::array<u8, 0x28> header;
    be<u32> outA;
    be<u32> outB;
};

struct GuestThreadStartArgs {
    be<u32> kindA;
    be<u32> callbackA;
    be<u32> argWord0;
    be<u32> argWord1;
    std::array<u8, 8> pad;
    be<u32> kindB;
    be<u32> callbackB;
    std::array<u8, 0x70> body;
    be<u32> priorityFlag;
};

[[maybe_unused]] inline s32 fctiwz(f64 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (value <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline void writeAnchorTableEntries(u32 tableAddr, u32 c0Addr, u32 c1Addr,
                                                     u32 c2Addr, u32 trailValAddr) {
    static constexpr std::array<u8, 76> kAnchorPattern = {
        0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
        1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
        0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
        0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
    };

    const u32 vals[3] = {readGuestU32(c0Addr), readGuestU32(c1Addr), readGuestU32(c2Addr)};
    const u32 trailVal = readGuestU32(trailValAddr);

    for (u32 i = 0u; i < static_cast<u32>(kAnchorPattern.size()); ++i) {
        writeGuestU32(tableAddr + i * 4u, vals[kAnchorPattern[i]]);
    }

    writeGuestU32(tableAddr + 0x130u, trailVal);
    writeGuestU32(tableAddr + 0x134u, trailVal);
    writeGuestU32(tableAddr + 0x138u, trailVal);
}

[[maybe_unused]] inline void initAnchorTableBlock(u32 tableAddr, u32 c0Addr, u32 c1Addr, u32 c2Addr,
                                                  u32 trailValAddr) {
    writeGuestU8(tableAddr - 4u, 0u);
    writeGuestU8(tableAddr - 3u, 0xfeu);
    writeAnchorTableEntries(tableAddr, c0Addr, c1Addr, c2Addr, trailValAddr);
}

[[maybe_unused]] inline void initUntimedAnchorConfig(u32 baseAddr, u32 valA0Addr, u32 valA1Addr,
                                                     u32 c0Addr, u32 c1Addr, u32 c2Addr) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, readGuestU32(valA0Addr));
    writeGuestU32(baseAddr + 0x08u, readGuestU32(valA1Addr));
    writeGuestU32(baseAddr + 0x0cu, 0x8004efu);
    initAnchorTableBlock(baseAddr + 0x14u, c0Addr, c1Addr, c2Addr, valA1Addr);
}

[[maybe_unused]] inline void initCompactAnchorConfig(u32 baseAddr, u32 valA0Addr, u32 valA1Addr,
                                                     u32 c0Addr, u32 c1Addr, u32 c2Addr) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, readGuestU32(valA0Addr));
    writeGuestU32(baseAddr + 0x08u, readGuestU32(valA1Addr));
    writeGuestU32(baseAddr + 0x0cu, 0x8004efu);
    writeAnchorTableEntries(baseAddr + 0x10u, c0Addr, c1Addr, c2Addr, valA1Addr);
}

[[maybe_unused]] inline void finishPlayerCaughtSetup(u8* self, u8* actor, u8* targetObj) {
    callVoid(0x0378dce8u, self + 0x14u, targetObj, 0u);
    callVoid(readGuestU32(readU32(self + 0x28u) + 0x54u), self + 0x14u, self + 0x14u);

    u8* boneCtrl = callPtr(0x02951ce0u, actor);
    callVoid(readGuestU32(readU32(boneCtrl + 4u) + 0x1cu), boneCtrl);

    writeU32(self + 0x30u, 0x101c95a8u);
    writeU16(self + 0x38u, 0xffffu);
    writeU32(self + 0x2cu, readU32(boneCtrl));
    writeU16(self + 0x3au, 0xffffu);
    writeU16(self + 0x34u, 0xffffu);
    writeU16(self + 0x36u, 0xffffu);

    u8* posPtr = callPtr(0x02951ca0u, actor);
    callVoid(0x03c6fe5cu, posPtr, self + 0x3cu);
}

[[maybe_unused]] inline void writeBoundsFromBlend(u8* self, f32 minX, f32 maxX, f32 minY, f32 maxY,
                                                  f32 t) {
    const f32 absMinX = std::fabs(minX);
    const f32 absMaxX = std::fabs(maxX);
    const f32 absMinY = std::fabs(minY);
    const f32 absMaxY = std::fabs(maxY);
    const f32 halfW = static_cast<f32>(std::fma(static_cast<f64>(absMaxX - absMinX),
                                                static_cast<f64>(t), static_cast<f64>(absMinX)));
    const f32 halfH = static_cast<f32>(std::fma(static_cast<f64>(absMaxY - absMinY),
                                                static_cast<f64>(t), static_cast<f64>(absMinY)));
    writeF32(self + 0x16cu, halfW);
    writeF32(self + 0x174u, halfH);
    writeF32(self + 0x168u, -halfW);
    writeF32(self + 0x170u, -halfH);
}

} // namespace

namespace uking::ui {

void initUiLayoutPreset40() {
    writeGuestU32(0x10513674u, 0x101c6bbcu);
    writeGuestU32(0x10513678u, 0x10263910u);
    writeGuestU32(0x1051367cu, 1u);
    writeGuestU32(0x10513680u, 0x10513674u);
    writeGuestU32(0x10513684u, readGuestU32(0x101c6bb4u));
    writeGuestU32(0x10513688u, readGuestU32(0x101c6bb8u));
    writeGuestU32(0x1051368cu, 0u);
    writeGuestU32(0x10513690u, readGuestU32(0x101c6bacu));
    writeGuestU32(0x10513694u, readGuestU32(0x101c6bb0u));
    writeGuestU32(0x10513698u, 0x8004efu);

    if (readGuestS32(0x10486770u) == 0) {
        writeGuestS32(0x10490b54u, 0);
        writeGuestS32(0x10486770u, 1);
    }
    const s32 baseIndex = readGuestS32(0x10490b54u);

    struct EntryDesc {
        u32 titleAddr;
        std::array<u32, 4> keys;
    };
    static constexpr std::array<EntryDesc, 2> kEntries = {{
        {0x101c6be0u, {4u, 5u, 6u, 7u}},
        {0x101c6bf4u, {8u, 9u, 10u, 11u}},
    }};

    for (u32 i = 0u; i < static_cast<u32>(kEntries.size()); ++i) {
        const u32 entryAddr = 0x1051369cu + i * 0x30u;
        writeGuestS32(entryAddr + 0x00u, baseIndex + static_cast<s32>(i + 1u));
        writeGuestU32(entryAddr + 0x04u, kEntries[i].titleAddr);
        writeGuestU32(entryAddr + 0x08u, 0x101c681cu);
        for (u32 k = 0u; k < 4u; ++k) {
            writeGuestU32(entryAddr + 0x0cu + k * 8u, kEntries[i].keys[k]);
            writeGuestU32(entryAddr + 0x10u + k * 8u, 0x64cu);
        }
        writeGuestU32(entryAddr + 0x2cu, 0x1055890cu);
    }
    writeGuestS32(0x10490b54u, baseIndex + 2);
}

void initUiLayoutPreset41() {
    initUntimedAnchorConfig(0x10516344u, 0x101cc1a0u, 0x101cc1a4u, 0x101cc190u, 0x101cc194u,
                            0x101cc1a8u);
}

void initUiLayoutPreset42() {
    initUntimedAnchorConfig(0x10516494u, 0x101cc204u, 0x101cc208u, 0x101cc1fcu, 0x101cc200u,
                            0x101cc20cu);
}

void initUiLayoutPreset43() {
    initUntimedAnchorConfig(0x105165e4u, 0x101cc270u, 0x101cc274u, 0x101cc260u, 0x101cc26cu,
                            0x101cc278u);
}

void initUiLayoutPreset44() {
    initUntimedAnchorConfig(0x10523a3cu, 0x101e3f88u, 0x101e3f8cu, 0x101e3f78u, 0x101e3f90u,
                            0x101e3f94u);
}

void initUiLayoutPreset45() {
    initUntimedAnchorConfig(0x10524108u, 0x101e485cu, 0x101e4860u, 0x101e4818u, 0x101e4864u,
                            0x101e4868u);
}

void initUiLayoutPreset46() {
    initUntimedAnchorConfig(0x105247e8u, 0x101e7288u, 0x101e728cu, 0x101e6ec0u, 0x101e6f84u,
                            0x101e6f78u);
}

void initUiLayoutPreset47() {
    initUntimedAnchorConfig(0x10524a98u, 0x101e75e4u, 0x101e75e8u, 0x101e7598u, 0x101e7594u,
                            0x101e75dcu);
}

void initUiLayoutPreset48() {
    initUntimedAnchorConfig(0x10524be8u, 0x101e7640u, 0x101e7644u, 0x101e7614u, 0x101e7608u,
                            0x101e7618u);
}

void initUiLayoutPreset49() {
    initUntimedAnchorConfig(0x10524d38u, 0x101e7658u, 0x101e765cu, 0x101e7654u, 0x101e7660u,
                            0x101e764cu);
}

void initUiLayoutPreset50() {
    initUntimedAnchorConfig(0x10525288u, 0x101e7dacu, 0x101e7db0u, 0x101e7db4u, 0x101e7db8u,
                            0x101e7dbcu);
}

void initUiLayoutPreset51() {
    initUntimedAnchorConfig(0x10525548u, 0x101e85e4u, 0x101e85e8u, 0x101e85ecu, 0x101e85f0u,
                            0x101e85f4u);
}

void initUiLayoutPreset52() {
    initUntimedAnchorConfig(0x10525698u, 0x101e8784u, 0x101e8788u, 0x101e8688u, 0x101e868cu,
                            0x101e8694u);
}

void initUiLayoutPreset53() {
    initUntimedAnchorConfig(0x105257e8u, 0x101e895cu, 0x101e8960u, 0x101e87ecu, 0x101e87f0u,
                            0x101e8904u);
}

void initUiLayoutPreset54() {
    initUntimedAnchorConfig(0x10525c0cu, 0x101e8ddcu, 0x101e8de0u, 0x101e8d40u, 0x101e8de4u,
                            0x101e8d44u);
}

u32 remapUiInputFlags(u8* controller, u32 inputFlags) {
    struct MaskPair {
        u32 maskA;
        u32 maskB;
    };
    static constexpr std::array<MaskPair, 25> kPairs = {{
        {0x00000200u, 0x00000001u}, {0x00000100u, 0x00004000u}, {0x00000800u, 0x00000002u},
        {0x00000400u, 0x00008000u}, {0x00008000u, 0x00000010u}, {0x00004000u, 0x00000040u},
        {0x00002000u, 0x00000008u}, {0x00001000u, 0x00000020u}, {0x00000002u, 0x00000800u},
        {0x00000008u, 0x00000400u}, {0x00000004u, 0x00001000u}, {0x00000020u, 0x00002000u},
        {0x00000010u, 0x00000200u}, {0x00000080u, 0x00000080u}, {0x00000040u, 0x00000004u},
        {0x00040000u, 0x00020000u}, {0x00020000u, 0x00010000u}, {0x10000000u, 0x00200000u},
        {0x08000000u, 0x00100000u}, {0x40000000u, 0x00040000u}, {0x20000000u, 0x00080000u},
        {0x01000000u, 0x02000000u}, {0x00800000u, 0x01000000u}, {0x04000000u, 0x00400000u},
        {0x02000000u, 0x00800000u},
    }};

    u32 combined = 0u;
    u32 curFlags = inputFlags;
    for (const auto& pair : kPairs) {
        const u64 result = callU64(0x02ec8e28u, controller, curFlags, pair.maskA, pair.maskB);
        combined |= static_cast<u32>(result >> 32u);
        curFlags = static_cast<u32>(result & 0xffffffffu);
    }
    return combined;
}

void initUiLayoutPreset55() {
    initCompactAnchorConfig(0x10523e6cu, 0x101e4350u, 0x101e4354u, 0x101e4358u, 0x101e435cu,
                            0x101e4360u);
}

void initUiLayoutPreset56() {
    initCompactAnchorConfig(0x10527db0u, 0x101ea790u, 0x101ea794u, 0x101ea798u, 0x101ea79cu,
                            0x101ea7a0u);
}

void initUiScreenPanesAndList(u8* screen, u8* argObj) {
    u8* rootPane = readPtr(screen + 0x0cu);
    static constexpr std::array<u32, 5> kPaneNameAddrs = {
        0x102241b8u, 0x102241c0u, 0x102241e0u, 0x102241c8u, 0x102241a8u,
    };
    static constexpr std::array<u32, 5> kPaneFieldOffsets = {
        0xa8u, 0xacu, 0xb0u, 0xb4u, 0xb8u,
    };
    for (size_t i = 0; i < kPaneNameAddrs.size(); ++i) {
        u8* pane = callPtr(0x03a2fe80u, rootPane, guestPtr(kPaneNameAddrs[i]), 0u);
        writePtr(screen + kPaneFieldOffsets[i], pane);
    }

    writePtr(screen + 0xbcu, callPtr(0x02f122c8u, screen, guestPtr(0x102241ecu)));
    writePtr(screen + 0xc0u, callPtr(0x02f122c8u, screen, guestPtr(0x10224200u)));
    writeU32(screen + 0xa4u, readGuestU32(0x1046ff38u));

    callVoid(0x02f124e0u, screen, argObj);

    u8* listObj = readPtr(screen + 0x40u);
    u8* subObj = callPtr(readGuestU32(readU32(listObj) + 0x14u), listObj, guestPtr(0x1055846cu));
    writePtr(screen + 0x48u, subObj);
    callVoid(readGuestU32(readU32(subObj) + 0x1cu), subObj);

    callVoid(0x02f12884u, screen, argObj);

    botw::GuestLocal<GuestSafeString> listTag;
    listTag->cstr = 0x102241d0u;
    listTag->vtable = 0x10263910u;
    callVoid(0x0305da9cu, screen + 0xfcu, argObj, 3u, 1u, listTag.ptr());

    u8* paneMgr = readPtr(readPtr(screen + 0x0cu) + 0x0cu);
    u8* foundGroup =
        callPtr(readGuestU32(readU32(paneMgr + 8u) + 0x5cu), paneMgr, guestPtr(0x10224214u), 1u);
    if (foundGroup != nullptr) {
        u8* firstPane = callPtr(readGuestU32(readU32(foundGroup + 8u) + 0x4cu), foundGroup, 0u);
        callVoid(0x0305e0c4u, screen + 0xfcu, 0u, firstPane, 1u);

        botw::GuestLocal<GuestSafeString> groupTag;
        groupTag->cstr = 0x102241b0u;
        groupTag->vtable = 0x10263910u;
        callVoid(0x0305e1c4u, screen + 0xfcu, 0u, readPtr(screen + 0x0cu), groupTag.ptr());
    }
}

void initUiLayoutStyleTable() {
    static constexpr std::array<u32, 5> kNameAddrs = {
        0x101ac6f0u, 0x101ac708u, 0x101ac6e8u, 0x101ac6d8u, 0x101ac6e0u,
    };
    static constexpr std::array<u32, 5> kNameSlotAddrs = {
        0x1050a814u, 0x1050a81cu, 0x1050a82cu, 0x1050a834u, 0x1050a83cu,
    };
    for (size_t i = 0; i < kNameAddrs.size(); ++i) {
        writeGuestU32(kNameSlotAddrs[i], kNameAddrs[i]);
        writeGuestU32(kNameSlotAddrs[i] + 4u, 0x10263910u);
    }
    writeGuestU32(0x1050a824u, readGuestU32(0x101ac6c4u));
    writeGuestU32(0x1050a828u, readGuestU32(0x101ac6c8u));

    callVoid(0x0420ce6cu, guestPtr(0x10463ca0u));

    static constexpr std::array<u32, 30> kValueSourceAddrs = {
        0x101ac6c4u, 0x101ac6c4u, 0x101ac6c0u, 0x101ac6c0u, 0x101ac6c0u, 0x101ac6c8u,
        0x101ac6ccu, 0x101ac6d0u, 0x101ac6d4u, 0x101ac6ccu, 0x101ac6d4u, 0x101ac6d4u,
        0x101ac6c0u, 0x101ac6c0u, 0x101ac6c8u, 0x10549dd0u, 0x10549dd4u, 0x10549dd8u,
        0x10549dd0u, 0x10549dd4u, 0x10549dd8u, 0x101ac6ccu, 0x101ac6d0u, 0x101ac6d4u,
        0x101ac6ccu, 0x101ac6d4u, 0x101ac6d4u, 0x101ac6ccu, 0x101ac6d4u, 0x101ac6d4u,
    };
    for (u32 i = 0u; i < static_cast<u32>(kValueSourceAddrs.size()); ++i) {
        writeGuestU32(0x1050a844u + i * 4u, readGuestU32(kValueSourceAddrs[i]));
    }
}

void formatUiTimerDisplay(u8* self, s32 seconds) {
    botw::GuestLocal<GuestBufferedSafeString<128>> strBuf;
#if BOTW_GUEST_LAYOUT
    strBuf->cstr = botw::host_to_guest(strBuf->buf.data());
#else
    strBuf->cstr = 0u;
#endif
    strBuf->vtable = 0x10263950u;
    strBuf->bufferSize = 0x80u;
    callVoid(0x030b0fbcu, strBuf.ptr());

    const u8 emptyChar = readGuestU8(0x10263a00u);
    writeU8(guestPtr(static_cast<u32>(strBuf->cstr)), emptyChar);
    strBuf->vtable = 0x101eaa34u;

    const u64 timeResA = callU64(0x030cae5cu, self + 0x28u);
    const s32 secA = static_cast<s32>(timeResA & 0xffffffffu);
    const u32 fmtA = (seconds < 0) ? 0x101ead60u : 0x101ead7cu;
    callVoid(0x030b0f34u, strBuf.ptr(), guestPtr(fmtA), secA / 60, secA % 60, seconds / 60,
             seconds % 60);
    writeU8(guestPtr(static_cast<u32>(strBuf->cstr)), emptyChar);

    const u64 timeResB = callU64(0x030cae5cu, self + 0x30u);
    const s32 secB = static_cast<s32>(timeResB & 0xffffffffu);
    if (seconds < 0) {
        callVoid(0x030b0f34u, strBuf.ptr(), guestPtr(0x101ead20u), secB / 60, secB % 60);
    } else {
        callVoid(0x030b0f34u, strBuf.ptr(), guestPtr(0x101ead3cu), secB / 60, secB % 60, 0u, 2u,
                 0u);
    }
}

u32 packUiStatParameters(u8* self, u8* paramPack, u32 statIndex) {
    if ((statIndex - 2u) >= 9u || statIndex == 2u) {
        return 0u;
    }
    if ((readU32(self + 0x6cu) & (1u << (statIndex & 0x3fu))) == 0u) {
        return 0u;
    }

    const s32 rawStat = readS32(self + 0x3cu + (statIndex - 2u) * 4u);
    const s32 absStat = (rawStat ^ (rawStat >> 31)) - (rawStat >> 31);
    const s32 valE8 = readS32(readGuestPtr(0x1047c258u) + 0xe8u);
    const f32 scaleE8 = static_cast<f32>(static_cast<f64>(valE8));
    const s32 stepA = fctiwz(static_cast<f64>(readF32(self + 0x34u) * scaleE8));
    const s32 stepB = fctiwz(static_cast<f64>(readF32(self + 0x38u) * scaleE8));

    const f32 curScaled = static_cast<f32>(static_cast<f64>(absStat * stepA));
    const f32 prevScaled = static_cast<f32>(static_cast<f64>((absStat - 1) * stepA));
    const f32 blendFactor = readGuestF32(0x101aec08u);
    const f32 blended = static_cast<f32>(-std::fma(
        static_cast<f64>(prevScaled), static_cast<f64>(blendFactor), -static_cast<f64>(curScaled)));
    const s32 packedVal = fctiwz(static_cast<f64>(blended));
    const s32 deltaUnits = (readS32(self + 0x60u) / 2) - absStat;

    botw::GuestLocal<GuestVector3f> vecParam;
    vecParam->x = static_cast<f32>(static_cast<f64>(rawStat)) * readF32(self + 0x30u);
    vecParam->y = readGuestF32(0x101aebf8u);
    vecParam->z = readGuestF32(0x101aebf8u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x101aec0cu;
    keyStr->vtable = 0x10263910u;
    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x101aec10u;
    labelStr->vtable = 0x10263910u;
    callVoid(readGuestU32(0x1026392cu), keyStr.ptr());
    callVoid(0x030ec604u, paramPack, guestPtr(static_cast<u32>(keyStr->cstr)), labelStr.ptr(), 0u,
             0xffffffffu);

    labelStr->cstr = 0x101aec18u;
    labelStr->vtable = 0x10263910u;
    callVoid(0x030ec7dcu, paramPack, vecParam.ptr(), labelStr.ptr(), 0xffffffffu);

    labelStr->cstr = 0x101aec20u;
    labelStr->vtable = 0x10263910u;
    callVoid(0x030ec67cu, paramPack, packedVal, labelStr.ptr(), 0xffffffffu);

    labelStr->cstr = 0x101aec30u;
    labelStr->vtable = 0x10263910u;
    callVoid(0x030ec67cu, paramPack, packedVal / 6, labelStr.ptr(), 0xffffffffu);

    labelStr->cstr = 0x101aec44u;
    labelStr->vtable = 0x10263910u;
    callVoid(0x030ec67cu, paramPack, deltaUnits * stepB, labelStr.ptr(), 0xffffffffu);
    return 1u;
}

u32 initUiSystemServices(u8* sysMgr, u8* config) {
    callVoid(0x03c70380u);
    callVoid(0x0308e740u, guestPtr(0x101c7ee8u));
    callVoid(0x0361dffcu, guestPtr(0x101c7ef4u));
    callVoid(0x0361dffcu, guestPtr(0x101c7ee0u));
    callVoid(0x03619128u, sysMgr, config);
    callVoid(0x036198fcu);

    botw::GuestLocal<GuestThreadWorkA> threadWork;
    callVoid(0x0309efb0u, threadWork.ptr());
    threadWork->header[0] = 0x3bu;
    threadWork->header[1] = 0x60u;
    threadWork->header[2] = 0x00u;
    threadWork->header[3] = 0x00u;
    callVoid(0x04005080u, 2u, &threadWork->outA, &threadWork->outB);
    callVoid(0x031fa0dcu, threadWork.ptr());

    u8* rootHeap = nullptr;
    if (readGuestU32(0x10549724u) != 0u) {
        rootHeap = readPtr(readGuestPtr(0x1054972cu));
    }

    botw::GuestLocal<GuestSafeString> heapName;
    heapName->cstr = 0x101c7f04u;
    heapName->vtable = 0x10263910u;
    const u32 activeHeap = callU32(0x037d36acu);
    u8* resHeap = nullptr;
    if (activeHeap == 0u) {
        resHeap = callPtr(0x030a5fa0u, 0u, heapName.ptr(), rootHeap, 4u, 1u, 0u);
    } else {
        u8* parentHeap = callPtr(0x037d36acu);
        resHeap = callPtr(0x030a5fa0u, 0u, heapName.ptr(), parentHeap, 4u, 1u, 0u);
    }

    callVoid(0x02de1984u, resHeap);
    callVoid(0x02de1fdcu, readGuestPtr(0x104640c0u), resHeap);
    callVoid(readGuestU32(readU32(resHeap + 0x0cu) + 0x2cu), resHeap);
    callVoid(0x02de644cu, rootHeap);
    writeGuestU32(0x1046c884u, 0x02e533dcu);

    u8* msgHeap = nullptr;
    if (readGuestU32(0x10549724u) != 0u) {
        msgHeap = readPtr(readGuestPtr(0x1054972cu));
    }
    callVoid(0x030aa57cu, guestPtr(0x10549798u), msgHeap, 100u, 1u);
    callVoid(0x030aa6a4u, guestPtr(0x10549798u));

    u8* threadMgr = callPtr(0x02c5e368u, rootHeap);
    callVoid(0x0361e0e0u, guestPtr(0x101c7ee0u));
    callVoid(0x0361dffcu, guestPtr(0x101c7f10u));

    botw::GuestLocal<GuestSafeString> threadTag;
    threadTag->cstr = 3u;
    threadTag->vtable = 0x101c7f10u;
    botw::GuestLocal<GuestThreadStartArgs> startArgs;
    callVoid(0x030a0b80u, &startArgs->kindB, threadTag.ptr());
    startArgs->kindB = 2u;
    startArgs->callbackB = 0x02c4c0dcu;
    startArgs->kindA = 2u;
    startArgs->callbackA = 0x02c4c0dcu;
    startArgs->priorityFlag = 1u;
    callVoid(0x0309eff4u, &startArgs->argWord0);
    startArgs->argWord1 = callU32(0x030bcb98u, 0x14u);

    callVoid(readGuestU32(readU32(threadMgr) + 0x2cu), threadMgr, rootHeap, &startArgs->kindB,
             &startArgs->argWord0);

    if (readGuestU32(0x1046c954u) != 0u) {
        callVoid(0x030c5f50u);
    }
    return 0u;
}

void enterPlayerCaughtAction(u8* self, u8* params) {
    callVoid(0x02c64378u, self, params);

    u8* actor = readPtr(self);
    writeU32(actor + 0x8dcu, readU32(actor + 0x8dcu) | 0x04000000u);
    callVoid(0x02d4ad40u, readPtr(self), guestPtr(0x101c959cu), 1u,
             static_cast<f64>(readGuestF32(0x101c9598u)));

    actor = readPtr(self);
    u8* holder = callPtr(0x0378af6cu, actor);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x101c9568u);
    }

    if (holder == nullptr || callU32(readGuestU32(readU32(holder + 0xe8u) + 0x0cu), holder,
                                     guestPtr(0x10485cdcu)) == 0u) {
        finishPlayerCaughtSetup(self, actor, nullptr);
    } else {
        finishPlayerCaughtSetup(self, actor, holder);
    }

    callVoid(0x03798804u, readPtr(self), self + 0x14u);
    callVoid(0x03799990u, readPtr(self), guestPtr(0x10549dd0u), guestPtr(0x10549dd0u));

    u8* extraObj = readPtr(readPtr(self) + 0x3a0u);
    if (extraObj != nullptr) {
        callVoid(0x034c4118u, extraObj);
    }
}

void openUiSelectionWindow(u8* screen, s32 mode) {
    u8* primaryCtrl = readPtr(screen + 0x1d58u);
    callVoid(readGuestU32(readU32(primaryCtrl + 0x14u) + 0xccu), primaryCtrl);

    u8* secondaryCtrl = readPtr(screen + 0x1d5cu);
    if (secondaryCtrl != nullptr) {
        callVoid(readGuestU32(readU32(secondaryCtrl + 0x14u) + 0xccu), secondaryCtrl);
    }

    u8* animA = readPtr(screen + 0x1d68u);
    callVoid(readGuestU32(readU32(animA + 0x10u) + 0x64u), animA, 0u);
    u8* animB = readPtr(screen + 0x1d6cu);
    callVoid(readGuestU32(readU32(animB + 0x10u) + 0x64u), animB, 0u);

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr());

    u8* mgr = readGuestPtr(0x1046cd60u);
    u32 msgNameAddr = 0x10237f54u;
    if ((readU32(mgr + 0x78u) >> 8u) < 3u) {
        msgNameAddr = ((readU32(mgr + 0x78u) >> 8u) < 2u) ? 0x10237f64u : 0x10237f5cu;
    }

    botw::GuestLocal<GuestSafeString> msgKey;
    msgKey->cstr = msgNameAddr;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, guestPtr(0x10540250u), msgKey.ptr(), textBuf.ptr());

    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = 0x10237f6cu;
    paneName->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x18u), paneName.ptr(), textBuf.ptr());

    callVoid(readGuestU32(readU32(screen + 0x0cu) + 0x2cu), screen, 1u);

    u8* rootPane = readPtr(screen + 0x18u);
    if (mode == 0) {
        writeU32(rootPane + 0x3cu, readU32(screen + 0x1d48u));
        writeU32(readPtr(screen + 0x18u) + 0x40u, readU32(screen + 0x1d4cu));
    } else {
        writeU32(rootPane + 0x3cu, readU32(screen + 0x1d50u));
        writeU32(readPtr(screen + 0x18u) + 0x40u, readU32(screen + 0x1d54u));
    }
}

void updateUiSelectionLabels(u8* self) {
    u8* parentScreen = callPtr(0x02e73e38u, self);
    if (readGuestU32(0x104916d0u) == 0u) {
        writeGuestU32(0x104916d0u, 1u);
        writeGuestU32(0x104916ccu, 0x10237e6cu);
    }
    if (parentScreen == nullptr || callU32(readGuestU32(readU32(parentScreen + 0x0cu) + 0x14u),
                                           parentScreen, guestPtr(0x104916ccu)) == 0u) {
        parentScreen = nullptr;
    }

    s32 baseSlot = 0;
    if (parentScreen != nullptr) {
        const s32 itemIdx = static_cast<s32>(callU32(0x02e73e54u, self));
        baseSlot = (readS32(parentScreen + 0x1d64u) - itemIdx) - 1;
    }

    botw::GuestLocal<GuestBufferedSafeString<8>> keyBuf;
#if BOTW_GUEST_LAYOUT
    keyBuf->cstr = botw::host_to_guest(keyBuf->buf.data());
#else
    keyBuf->cstr = 0u;
#endif
    keyBuf->vtable = 0x10263950u;
    keyBuf->bufferSize = 8u;
    callVoid(0x030b0fbcu, keyBuf.ptr());
    writeU8(guestPtr(static_cast<u32>(keyBuf->cstr)), readGuestU8(0x10263a00u));
    keyBuf->vtable = 0x10237d3cu;

    botw::GuestLocal<std::array<u8, 8>> textBuf0;
    botw::GuestLocal<std::array<u8, 8>> textBuf1;
    botw::GuestLocal<std::array<u8, 8>> textBuf2;
    callVoid(0x03a38bf4u, textBuf0.ptr());
    callVoid(0x03a38bf4u, textBuf1.ptr());
    callVoid(0x03a38bf4u, textBuf2.ptr());

    const std::array<u8*, 3> textBufs = {
        reinterpret_cast<u8*>(textBuf0.ptr()),
        reinterpret_cast<u8*>(textBuf1.ptr()),
        reinterpret_cast<u8*>(textBuf2.ptr()),
    };
    static constexpr std::array<u32, 3> kLabelNameAddrs = {
        0x102380c4u,
        0x102380d4u,
        0x102380e4u,
    };

    const s32 startIdx = baseSlot * 3;
    for (s32 i = 0; i < 3; ++i) {
        callVoid(0x030b0e10u, keyBuf.ptr(), guestPtr(0x102380bcu), startIdx + i);
        callVoid(0x03082c70u, guestPtr(0x10540250u), keyBuf.ptr(),
                 textBufs[static_cast<size_t>(i)]);
        callVoid(0x03a306a8u, readPtr(self + 0x30u),
                 guestPtr(kLabelNameAddrs[static_cast<size_t>(i)]),
                 textBufs[static_cast<size_t>(i)], 1u, 0u);
    }
}

void updateUiBoundsFromDistance(u8* self) {
    const f32 distMin = readF32(readPtr(self + 0x1b8u));
    const f32 distMax = readF32(readPtr(self + 0x1c4u));
    if (distMin == distMax) {
        writeBoundsFromBlend(self, readF32(readPtr(self + 0x1bcu)), readF32(readPtr(self + 0x1c8u)),
                             readF32(readPtr(self + 0x1c0u)), readF32(readPtr(self + 0x1ccu)),
                             readGuestF32(0x101ba844u));
        return;
    }

    botw::GuestLocal<GuestVector3f> targetPos;
    targetPos->x = readF32(self + 0x11cu);
    targetPos->y = readF32(self + 0x120u) + readF32(readPtr(self + 0x1d8u));
    targetPos->z = readF32(self + 0x124u);

    const f64 dist = callF64(0x03c6fd44u, targetPos.ptr(), self + 0x128u);
    const f32 curMin = readF32(readPtr(self + 0x1b8u));
    const f32 curMax = readF32(readPtr(self + 0x1c4u));
    const f32 num = static_cast<f32>(dist - static_cast<f64>(curMin));
    const f32 den = curMax - curMin;
    f32 ratio = num / den;

    const f32 minRatio = readGuestF32(0x101ba840u);
    if (!(ratio < minRatio)) {
        const f32 maxRatio = readGuestF32(0x101ba84cu);
        if (ratio > maxRatio) {
            ratio = maxRatio;
        }
    } else {
        ratio = minRatio;
    }

    writeBoundsFromBlend(self, readF32(readPtr(self + 0x1bcu)), readF32(readPtr(self + 0x1c8u)),
                         readF32(readPtr(self + 0x1c0u)), readF32(readPtr(self + 0x1ccu)), ratio);
}

BOTW_EXPORT(0x02c55428, &initUiLayoutPreset40);
BOTW_EXPORT(0x02c7ad98, &initUiLayoutPreset41);
BOTW_EXPORT(0x02c7afc0, &initUiLayoutPreset42);
BOTW_EXPORT(0x02c7b1e8, &initUiLayoutPreset43);
BOTW_EXPORT(0x02d45c40, &initUiLayoutPreset44);
BOTW_EXPORT(0x02d4a2a0, &initUiLayoutPreset45);
BOTW_EXPORT(0x02d8104c, &initUiLayoutPreset46);
BOTW_EXPORT(0x02d8cc8c, &initUiLayoutPreset47);
BOTW_EXPORT(0x02d8da80, &initUiLayoutPreset48);
BOTW_EXPORT(0x02d8e1e0, &initUiLayoutPreset49);
BOTW_EXPORT(0x02d9594c, &initUiLayoutPreset50);
BOTW_EXPORT(0x02d9f160, &initUiLayoutPreset51);
BOTW_EXPORT(0x02da20e4, &initUiLayoutPreset52);
BOTW_EXPORT(0x02da5664, &initUiLayoutPreset53);
BOTW_EXPORT(0x02da933c, &initUiLayoutPreset54);
BOTW_EXPORT(0x02ec8e38, &remapUiInputFlags);
BOTW_EXPORT(0x02d4694c, &initUiLayoutPreset55);
BOTW_EXPORT(0x02dbd764, &initUiLayoutPreset56);
BOTW_EXPORT(0x02f12fa4, &initUiScreenPanesAndList);
BOTW_EXPORT(0x02b2c530, &initUiLayoutStyleTable);
BOTW_EXPORT(0x02dbf524, &formatUiTimerDisplay);
BOTW_EXPORT(0x02b48760, &packUiStatParameters);
BOTW_EXPORT(0x02c5e5f4, &initUiSystemServices);
BOTW_EXPORT(0x02c67840, &enterPlayerCaughtAction);
BOTW_EXPORT(0x02f90fa8, &openUiSelectionWindow);
BOTW_EXPORT(0x02f920b4, &updateUiSelectionLabels);
BOTW_EXPORT(0x02bd7488, &updateUiBoundsFromDistance);

} // namespace uking::ui
