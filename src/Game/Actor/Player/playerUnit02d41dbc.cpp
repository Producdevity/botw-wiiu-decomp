// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace detail_02d41dbc {

constexpr u32 kFixedSafeStr32MidVtable = 0x101e27f4u;
constexpr u32 kFixedSafeStr32Vtable = 0x101e2824u;
constexpr u32 kFixedSafeStr64MidVtable = 0x101e285cu;
constexpr u32 kFixedSafeStr64Vtable = 0x101e288cu;

constexpr u32 kZeroF32Addr = 0x101e2bdcu;
constexpr u32 kOneF32Addr = 0x101e2be0u;
constexpr u32 kZAxisF32Addr = 0x101e2be4u;
constexpr u32 kEmptyStrLiteralAddr = 0x101e2be8u;

constexpr u32 kVtableMainAddr = 0x101e2f50u;
constexpr u32 kVtableSub2Addr = 0x101e2f60u;
constexpr u32 kVtableSub1Addr = 0x101e2f78u;
constexpr u32 kVtableSub0Addr = 0x101e2f90u;
constexpr u32 kVtableSub3Addr = 0x101e3ad0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufSafeStringVtableAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kDefaultEquipStrAddr = 0x10523770u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;

constexpr u32 kFnConstructActorBehaviorA = 0x020078f0u;
constexpr u32 kFnConstructSubObj4a7 = 0x02de224cu;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnCriticalSectionCtor = 0x030bb49cu;
constexpr u32 kFnActorLinkCtor = 0x0378dca0u;
constexpr u32 kFnMemCopy = 0x04004fd0u;
constexpr u32 kFnMemSet = 0x04004fd8u;

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnParseEnumEntries = 0x03c6d9acu;
constexpr u32 kFnVecNew = 0x0420cbd8u;
constexpr u32 kEntryCtor02d41dbc = 0x02d430a4u;
#endif

struct GuestSafeString02d41dbc {
    botw::be<u32> str;
    botw::be<u32> vtable;
};
BOTW_CHECK_SIZE(GuestSafeString02d41dbc, 0x08);

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<botw::gptr<u8>*>(ptr) = val; }

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* offsetPtr(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline bool hasSubObj(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(base) + offset) != 0u;
#else
    return (base + offset) != nullptr;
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

inline u8* placementOrAlloc(u8* base, u32 offset, u32 size) {
    return hasSubObj(base, offset) ? offsetPtr(base, offset) : callPtr(kFnOperatorNew, size);
}

inline void assureSafeString(u8* safeStr) {
    const u32 fnAddr = readU32(readPtr(safeStr + 0x04u) + 0x1cu);
    callVoid(fnAddr, safeStr);
}

inline void copySafeString(u8* dstSafeStr, u8* srcSafeStr) {
    u8* dstBuf = readPtr(dstSafeStr + 0x00u);
    assureSafeString(srcSafeStr);
    u8* srcBuf = readPtr(srcSafeStr + 0x00u);
    if (dstBuf == srcBuf) {
        return;
    }
    assureSafeString(srcSafeStr);
    const u8 nullChar = readGuestU8(kNullCharAddr);
    const u8* scan = readPtr(srcSafeStr + 0x00u);
    s32 len = 0;
    while (*scan != nullChar) {
        len += 1;
        scan += 1;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 cap = readS32(dstSafeStr + 0x08u);
    if (len >= cap) {
        len = cap - 1;
    }
    callVoid(kFnMemCopy, dstBuf, srcBuf, static_cast<u32>(len), 0u);
    writeU8(dstBuf + len, nullChar);
}

inline void initFixedSafeStringWithCopy(u8* base, u32 offset, u32 size, u32 cap, u32 midVtable,
                                        u32 outerVtable, u8* srcSafeStr) {
    u8* obj = placementOrAlloc(base, offset, size);
    if (obj == nullptr) {
        return;
    }
    writePtr(obj + 0x00u, obj + 0x0cu);
    writeU32(obj + 0x04u, kBufSafeStringVtableAddr);
    writeU32(obj + 0x08u, cap);
    callVoid(kFnAssureTermination, obj);
    writeU32(obj + 0x04u, midVtable);
    copySafeString(obj, srcSafeStr);
    writeU32(obj + 0x04u, outerVtable);
}

inline void initFixedSafeStringEmpty(u8* base, u32 offset, u32 size, u32 cap, u32 midVtable,
                                     u32 outerVtable) {
    u8* obj = placementOrAlloc(base, offset, size);
    if (obj == nullptr) {
        return;
    }
    writePtr(obj + 0x00u, obj + 0x0cu);
    writeU32(obj + 0x04u, kBufSafeStringVtableAddr);
    writeU32(obj + 0x08u, cap);
    callVoid(kFnAssureTermination, obj);
    writeU32(obj + 0x04u, midVtable);
    writeU8(readPtr(obj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(obj + 0x04u, outerVtable);
}

inline void initVec3Zero(u8* base, u32 offset, f32 zeroF) {
    u8* vec = placementOrAlloc(base, offset, 0x0cu);
    if (vec != nullptr) {
        writeF32(vec + 0x00u, zeroF);
        writeF32(vec + 0x04u, zeroF);
        writeF32(vec + 0x08u, zeroF);
    }
}

inline void initLockedByte(u8* base, u32 offset) {
    u8* slot = placementOrAlloc(base, offset, 0x40u);
    if (slot != nullptr) {
        callVoid(kFnCriticalSectionCtor, slot);
        writeU8(slot + 0x3cu, 0u);
    }
}

inline void copyGuestVec3Raw(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

#if BOTW_GUEST_LAYOUT
struct StaticCopy02d41dbc {
    u32 dst;
    u32 src;
};

struct StaticWord02d41dbc {
    u32 dst;
    u32 value;
};

struct StaticByte02d41dbc {
    u32 dst;
    u32 value;
};

struct StaticEnumTable02d41dbc {
    u32 outerGuard;
    u32 table;
    u32 innerGuard;
    u32 entries;
    u32 entryCount;
    u32 valuesStr;
    u32 typeName;
    u32 valueGuard;
    u32 valueArray;
    u32 valueCount;
};

struct GuestSpan02d41dbc {
    be<u32> begin;
    be<u32> end;
};
BOTW_CHECK_SIZE(GuestSpan02d41dbc, 0x08);

struct GuestStringView02d41dbc {
    be<u32> data;
    be<u32> length;
};
BOTW_CHECK_SIZE(GuestStringView02d41dbc, 0x08);

constexpr std::array<StaticCopy02d41dbc, 81> kStaticCopies02d41dbc = {{
    {0x105237bcu, 0x101e2be0u}, {0x10523764u, 0x101e2ef8u}, {0x10523760u, 0x101e2ef4u},
    {0x105237f0u, 0x101e2be0u}, {0x105237dcu, 0x101e2be0u}, {0x105237ccu, 0x101e2c30u},
    {0x105237f4u, 0x101e2be0u}, {0x105237b0u, 0x101e2bdcu}, {0x105237d0u, 0x101e2c30u},
    {0x105237b4u, 0x101e2bdcu}, {0x105237d4u, 0x101e2c30u}, {0x10523830u, 0x101e2bdcu},
    {0x1052382cu, 0x101e2c30u}, {0x105237e8u, 0x101e2c30u}, {0x105237ecu, 0x101e2c30u},
    {0x10523834u, 0x101e2be0u}, {0x10523828u, 0x101e2bdcu}, {0x105237c8u, 0x101e2bdcu},
    {0x105237f8u, 0x101e2be0u}, {0x10523838u, 0x101e2bdcu}, {0x10523824u, 0x101e2bdcu},
    {0x105237e4u, 0x101e2c30u}, {0x105237fcu, 0x101e2be0u}, {0x1052383cu, 0x101e2be0u},
    {0x10523820u, 0x101e2be0u}, {0x105237c4u, 0x101e2bdcu}, {0x10523800u, 0x101e2be0u},
    {0x10523840u, 0x101e2bdcu}, {0x1052381cu, 0x101e2be0u}, {0x105237e0u, 0x101e2c30u},
    {0x10523804u, 0x101e2be0u}, {0x10523844u, 0x101e2be0u}, {0x10523818u, 0x101e2bdcu},
    {0x105237c0u, 0x101e2bdcu}, {0x10523808u, 0x101e2be0u}, {0x10523848u, 0x101e2bdcu},
    {0x10523814u, 0x101e2bdcu}, {0x105237d8u, 0x101e2c30u}, {0x1052380cu, 0x101e2c30u},
    {0x1052384cu, 0x101e2c30u}, {0x10523810u, 0x101e2be0u}, {0x105237b8u, 0x101e2bdcu},
    {0x10523850u, 0x101e2bdcu}, {0x10523854u, 0x101e2bdcu}, {0x10523858u, 0x101e2be0u},
    {0x1052385cu, 0x101e2be0u}, {0x10523860u, 0x101e2bdcu}, {0x10523864u, 0x101e2bdcu},
    {0x10523868u, 0x101e2be0u}, {0x1052386cu, 0x101e2c30u}, {0x10523870u, 0x101e2be0u},
    {0x10523874u, 0x101e2be0u}, {0x10523878u, 0x101e2bdcu}, {0x1052387cu, 0x101e2be0u},
    {0x10523880u, 0x101e2be0u}, {0x10523884u, 0x101e2be0u}, {0x10523888u, 0x101e2bdcu},
    {0x1052388cu, 0x101e2c30u}, {0x10523898u, 0x101e2be0u}, {0x105238a4u, 0x101e2bdcu},
    {0x105238a8u, 0x101e2be0u}, {0x105238ccu, 0x101e2c30u}, {0x105238c8u, 0x101e2be0u},
    {0x105238d0u, 0x101e2bdcu}, {0x105238acu, 0x101e2c30u}, {0x105238c4u, 0x101e2be0u},
    {0x105238dcu, 0x101e2bdcu}, {0x105238c0u, 0x101e2bdcu}, {0x10523894u, 0x101e2bdcu},
    {0x1052389cu, 0x101e2be0u}, {0x105238e4u, 0x101e2ef8u}, {0x105238d8u, 0x101e2bdcu},
    {0x105238d4u, 0x101e2bdcu}, {0x105238a0u, 0x101e2be0u}, {0x105238bcu, 0x101e2be0u},
    {0x105238b8u, 0x101e2be0u}, {0x105238e8u, 0x101e2ef8u}, {0x105238b4u, 0x101e2be0u},
    {0x10523890u, 0x101e2be0u}, {0x105238b0u, 0x101e2bdcu}, {0x105238e0u, 0x101e2ef8u},
}};

constexpr std::array<StaticWord02d41dbc, 18> kStaticWords02d41dbc = {{
    {0x10523768u, 0x008004efu},
    {0x1052375cu, 0x00000000u},
    {0x10523774u, 0x10263910u},
    {0x10523770u, 0x101e2f10u},
    {0x1052377cu, 0x10263910u},
    {0x10523778u, 0x101e2f08u},
    {0x10523784u, 0x10263910u},
    {0x10523780u, 0x101e2f18u},
    {0x1052378cu, 0x10263910u},
    {0x10523788u, 0x101e2f04u},
    {0x10523794u, 0x10263910u},
    {0x10523790u, 0x101e2f20u},
    {0x1052379cu, 0x10263910u},
    {0x10523798u, 0x101e2f28u},
    {0x105237a4u, 0x10263910u},
    {0x105237a0u, 0x101e2f3cu},
    {0x105237acu, 0x10263910u},
    {0x105237a8u, 0x101e2efcu},
}};

constexpr std::array<StaticByte02d41dbc, 2> kStaticBytes02d41dbc = {{
    {0x1052376cu, 0x00u},
    {0x1052376du, 0xfeu},
}};

constexpr std::array<u32, 7> kStaticModeValues02d41dbc = {0u, 1u, 2u, 3u, 0u, 1u, 2u};

constexpr std::array<StaticEnumTable02d41dbc, 6> kStaticEnumTables02d41dbc = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x101e2aa0u, 0x101e2accu, 0u, 0u, 0u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x101e2b48u, 0x101e2ad8u, 0u, 0u, 0u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x101e29b0u, 0x101e29d8u, 0u, 0u, 0u},
    {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x101e2ae4u, 0x101e2974u, 0x104869d0u,
     0x104869d4u, 7u},
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x101e29e8u, 0x101e2a10u, 0u, 0u, 0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x101e2a1cu, 0x101e2980u, 0u, 0u, 0u},
}};

inline void initEnumTable02d41dbc(const StaticEnumTable02d41dbc& spec) {
    auto* outer = botw::guest_to_host<be<u32>>(spec.outerGuard);
    if (static_cast<u32>(*outer) != 0u)
        return;
    *outer = 1u;

    auto* table = botw::guest_to_host<be<u32>>(spec.table);
    table[0] = 0u;
    table[1] = 0u;
    table[2] = 0u;
    table[3] = 0u;

    if (spec.valueGuard != 0u) {
        table[4] = 0u;
        table[5] = 0u;
        auto* valueGuard = botw::guest_to_host<be<u32>>(spec.valueGuard);
        if (static_cast<u32>(*valueGuard) == 0u) {
            *valueGuard = 1u;
            auto* values = botw::guest_to_host<be<u32>>(spec.valueArray);
            for (u32 i = 0u; i < spec.valueCount; ++i)
                values[i] = kStaticModeValues02d41dbc[i];
        }
    }

    auto* inner = botw::guest_to_host<be<u32>>(spec.innerGuard);
    if (static_cast<u32>(*inner) == 0u) {
        *inner = 1u;
        botw::abi::call<void>(kFnVecNew, botw::guest_to_host<void>(spec.entries), spec.entryCount,
                              8u, kEntryCtor02d41dbc);
    }

    const u32 entriesEnd = spec.entries + spec.entryCount * 8u;
    botw::GuestLocal<GuestSpan02d41dbc> range;
    range->begin = spec.entries;
    range->end = entriesEnd;
    botw::GuestLocal<GuestStringView02d41dbc> values;
    values->data = spec.valuesStr;
    values->length = static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.valuesStr)));
    botw::abi::call<void>(kFnParseEnumEntries, range.ptr(), values.ptr());

    table[0] = spec.typeName;
    table[1] = static_cast<u32>(std::strlen(botw::guest_to_host<const char>(spec.typeName)));
    table[2] = spec.entries;
    table[3] = entriesEnd;
    if (spec.valueGuard != 0u) {
        table[4] = spec.valueArray;
        table[5] = spec.valueArray + spec.valueCount * 4u;
    }
}
#endif

} // namespace detail_02d41dbc

namespace uking {

u8* constructPlayerDemoCtrl02d31920(u8* self, u32 actorArg) {
    using namespace detail_02d41dbc;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0x12a8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnConstructActorBehaviorA, self, actorArg);
    writeU32(self + 0x0e8u, kVtableSub0Addr);
    writeU32(self + 0x000u, kVtableMainAddr);
    writeU32(self + 0x0f0u, kVtableSub2Addr);
    writeU32(self + 0x0ecu, kVtableSub1Addr);
    writeU32(self + 0x838u, kVtableSub3Addr);

    if (u8* sub = placementOrAlloc(self, 0x83cu, 0x10u); sub != nullptr) {
        callVoid(kFnMemSet, sub, 0u, 0x10u);
    }
    if (u8* sub = placementOrAlloc(self, 0x850u, 0x08u); sub != nullptr) {
        writeU32(sub + 0x00u, 0u);
        writeU32(sub + 0x04u, 0u);
    }
    if (u8* blk = placementOrAlloc(self, 0x858u, 0x40u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* val = placementOrAlloc(blk, 0x3cu, 0x04u); val != nullptr) {
            writeU32(val, 0u);
        }
    }
    if (u8* blk = placementOrAlloc(self, 0x898u, 0x40u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* val = placementOrAlloc(blk, 0x3cu, 0x04u); val != nullptr) {
            writeU32(val, 0u);
        }
    }
    if (u8* val = placementOrAlloc(self, 0x8d8u, 0x04u); val != nullptr) {
        writeU32(val, 0u);
    }
    if (u8* sub = placementOrAlloc(self, 0x8dcu, 0x10u); sub != nullptr) {
        callVoid(kFnMemSet, sub, 0u, 0x10u);
    }
    if (u8* val = placementOrAlloc(self, 0x8ecu, 0x04u); val != nullptr) {
        writeU32(val, 0u);
    }
    if (u8* val = placementOrAlloc(self, 0x8f0u, 0x04u); val != nullptr) {
        writeU32(val, 0u);
    }

    const f32 zeroF = readGuestF32(kZeroF32Addr);
    initVec3Zero(self, 0x8f4u, zeroF);

    writeU8(self + 0x900u, 0u);
    writeU8(self + 0x902u, 0u);
    writeU32(self + 0x908u, 0xffffffffu);
    writeU8(self + 0x903u, 0u);
    writeU8(self + 0x918u, 3u);
    writeU32(self + 0x910u, 0xffffffffu);
    writeU8(self + 0x904u, 0u);
    writeU8(self + 0x901u, 0u);
    writeU8(self + 0x90cu, 0u);
    writeU8(self + 0x90du, 0u);
    writeU32(self + 0x914u, 0u);

    initFixedSafeStringWithCopy(self, 0x91cu, 0x2cu, 0x20u, kFixedSafeStr32MidVtable,
                                kFixedSafeStr32Vtable, guestPtr(kDefaultEquipStrAddr));
    initFixedSafeStringWithCopy(self, 0x948u, 0x2cu, 0x20u, kFixedSafeStr32MidVtable,
                                kFixedSafeStr32Vtable, guestPtr(kDefaultEquipStrAddr));

    {
        botw::GuestLocal<GuestSafeString02d41dbc> emptyStr;
        emptyStr->str = kEmptyStrLiteralAddr;
        emptyStr->vtable = kSafeStringVtableAddr;
        initFixedSafeStringWithCopy(self, 0x974u, 0x4cu, 0x40u, kFixedSafeStr64MidVtable,
                                    kFixedSafeStr64Vtable, reinterpret_cast<u8*>(emptyStr.ptr()));
    }
    {
        botw::GuestLocal<GuestSafeString02d41dbc> emptyStr;
        emptyStr->str = kEmptyStrLiteralAddr;
        emptyStr->vtable = kSafeStringVtableAddr;
        initFixedSafeStringWithCopy(self, 0x9c0u, 0x4cu, 0x40u, kFixedSafeStr64MidVtable,
                                    kFixedSafeStr64Vtable, reinterpret_cast<u8*>(emptyStr.ptr()));
    }

    writeU32(self + 0xa18u, 0u);
    writeF32(self + 0xa10u, zeroF);
    writeF32(self + 0xa14u, zeroF);
    writeF32(self + 0xa0cu, zeroF);
    if (u8* vec4 = placementOrAlloc(self, 0xa1cu, 0x10u); vec4 != nullptr) {
        writeF32(vec4 + 0x04u, zeroF);
        writeF32(vec4 + 0x08u, zeroF);
        writeF32(vec4 + 0x00u, zeroF);
        writeF32(vec4 + 0x0cu, zeroF);
    }

    if (u8* link = placementOrAlloc(self, 0xa44u, 0x0cu); link != nullptr) {
        callVoid(kFnActorLinkCtor, link);
    }
    if (u8* link = placementOrAlloc(self, 0xa50u, 0x0cu); link != nullptr) {
        callVoid(kFnActorLinkCtor, link);
    }
    if (u8* link = placementOrAlloc(self, 0xa5cu, 0x0cu); link != nullptr) {
        callVoid(kFnActorLinkCtor, link);
    }

    if (u8* blk = placementOrAlloc(self, 0xa68u, 0x238u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* sub = placementOrAlloc(blk, 0x3cu, 0x1fcu); sub != nullptr) {
            for (u32 i = 0u; i < 6u; ++i) {
                initFixedSafeStringEmpty(sub, i * 0x4cu, 0x4cu, 0x40u, kFixedSafeStr64MidVtable,
                                         kFixedSafeStr64Vtable);
            }
            writeU32(sub + 0x1c8u, 0u);
            writeU8(sub + 0x1e1u, 0u);
            writeU32(sub + 0x1d4u, 0xffffffffu);
            writeU32(sub + 0x1d0u, 0u);
            writeU32(sub + 0x1d8u, 0xffffffffu);
            writeU8(sub + 0x1e2u, 0u);
            writeU32(sub + 0x1dcu, 0xffffffffu);
            writeU32(sub + 0x1ccu, 0u);
            writeU8(sub + 0x1e0u, 0u);
            if (u8* p = placementOrAlloc(sub, 0x1e4u, 0x04u); p != nullptr) {
                writeU32(p, 0u);
            }
            writeU32(sub + 0x1e8u, 0u);
            if (u8* p = placementOrAlloc(sub, 0x1ecu, 0x04u); p != nullptr) {
                writeU32(p, 0u);
            }
            writeU32(sub + 0x1f0u, 0u);
            if (u8* p = placementOrAlloc(sub, 0x1f4u, 0x04u); p != nullptr) {
                writeU32(p, 0u);
            }
            writeU32(sub + 0x1f8u, 0u);
        }
    }

    const f32 oneF = readGuestF32(kOneF32Addr);
    if (u8* blk = placementOrAlloc(self, 0xca0u, 0xacu); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* sub = placementOrAlloc(blk, 0x3cu, 0x70u); sub != nullptr) {
            writeF32(sub + 0x00u, oneF);
            writeF32(sub + 0x04u, zeroF);
            writeF32(sub + 0x08u, oneF);
            writeF32(sub + 0x0cu, zeroF);
            writeF32(sub + 0x10u, oneF);
            writeF32(sub + 0x14u, zeroF);
            writeU32(sub + 0x18u, 0u);
            writeF32(sub + 0x1cu, zeroF);
            writeF32(sub + 0x20u, zeroF);
            writeF32(sub + 0x24u, zeroF);
            writeU32(sub + 0x28u, 0u);
            writeF32(sub + 0x2cu, zeroF);
            writeU32(sub + 0x30u, 0u);
            writeF32(sub + 0x34u, zeroF);
            writeU32(sub + 0x38u, 0u);
            writeF32(sub + 0x3cu, zeroF);
            writeU32(sub + 0x40u, 0u);
            writeF32(sub + 0x44u, zeroF);
            writeU32(sub + 0x48u, 0u);
            writeF32(sub + 0x4cu, zeroF);
            writeU32(sub + 0x50u, 0u);
            writeF32(sub + 0x54u, zeroF);
            writeU32(sub + 0x58u, 0u);
            writeF32(sub + 0x5cu, zeroF);
            writeU32(sub + 0x60u, 0u);
            writeF32(sub + 0x64u, zeroF);
            writeU32(sub + 0x68u, 0u);
            writeF32(sub + 0x6cu, zeroF);
        }
    }

    initLockedByte(self, 0xd4cu);

    if (u8* blk = placementOrAlloc(self, 0xd8cu, 0x78u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* sub = placementOrAlloc(blk, 0x3cu, 0x3cu); sub != nullptr) {
            writeU8(sub + 0x00u, 0u);
            if (u8* link = placementOrAlloc(sub, 0x04u, 0x0cu); link != nullptr) {
                callVoid(kFnActorLinkCtor, link);
            }
            initFixedSafeStringEmpty(sub, 0x10u, 0x2cu, 0x20u, kFixedSafeStr32MidVtable,
                                     kFixedSafeStr32Vtable);
        }
    }

    initLockedByte(self, 0xe04u);
    initLockedByte(self, 0xe44u);
    initLockedByte(self, 0xe84u);
    initLockedByte(self, 0xec4u);
    initLockedByte(self, 0xf04u);
    initLockedByte(self, 0xf44u);
    initLockedByte(self, 0xf84u);

    writeU8(self + 0xfc4u, 0u);
    initVec3Zero(self, 0xfc8u, zeroF);
    initVec3Zero(self, 0xfd4u, zeroF);

    if (u8* blk = placementOrAlloc(self, 0xfe0u, 0x48u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        callVoid(kFnActorLinkCtor, blk + 0x3cu);
    }
    if (u8* blk = placementOrAlloc(self, 0x1028u, 0x48u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        callVoid(kFnActorLinkCtor, blk + 0x3cu);
    }
    if (u8* blk = placementOrAlloc(self, 0x1070u, 0x40u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        writeF32(blk + 0x3cu, zeroF);
    }
    if (u8* blk = placementOrAlloc(self, 0x10b0u, 0x40u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        writeF32(blk + 0x3cu, zeroF);
    }
    if (u8* blk = placementOrAlloc(self, 0x10f0u, 0x44u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        writeF32(blk + 0x40u, zeroF);
        writeU8(blk + 0x3cu, 0u);
    }
    if (u8* blk = placementOrAlloc(self, 0x1134u, 0x50u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* sub = placementOrAlloc(blk, 0x3cu, 0x14u); sub != nullptr) {
            writeU8(sub + 0x00u, 0u);
            copyGuestVec3Raw(sub + 0x04u, kZeroVec3Addr);
            writeF32(sub + 0x10u, zeroF);
        }
    }
    if (u8* blk = placementOrAlloc(self, 0x1184u, 0x48u); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
        if (u8* sub = placementOrAlloc(blk, 0x3cu, 0x0cu); sub != nullptr) {
            writeF32(sub + 0x04u, oneF);
            writeU8(sub + 0x00u, 0u);
            writeF32(sub + 0x08u, zeroF);
        }
    }
    if (u8* blk = placementOrAlloc(self, 0x11ccu, 0x6cu); blk != nullptr) {
        callVoid(kFnCriticalSectionCtor, blk);
    }

    initVec3Zero(self, 0x1238u, zeroF);
    initVec3Zero(self, 0x1244u, zeroF);
    initVec3Zero(self, 0x1250u, zeroF);
    initVec3Zero(self, 0x125cu, zeroF);
    initVec3Zero(self, 0x1268u, zeroF);

    if (!hasSubObj(self, 0x1274u)) {
        callPtr(kFnOperatorNew, 0x24u);
    }
    writeU32(self + 0x1298u, 0u);
    callVoid(kFnConstructSubObj4a7, self + 0x129cu);

    for (u32 i = 0u; i < 3u; ++i) {
        writeU32(self + 0xa2cu + i * 4u, 0u);
    }
    for (u32 i = 0u; i < 3u; ++i) {
        writeF32(self + 0xa38u + i * 4u, zeroF);
    }

    const f32 zAxisF = readGuestF32(kZAxisF32Addr);
    writeF32(self + 0xfc8u, zeroF);
    writeF32(self + 0xfccu, zeroF);
    writeF32(self + 0xfd0u, zAxisF);
    writeF32(self + 0xfd4u, zeroF);
    writeF32(self + 0xfd8u, zeroF);
    writeF32(self + 0xfdcu, zAxisF);
    writeF32(self + 0x10acu, oneF);
    writeF32(self + 0x10ecu, oneF);

    return self;
}

void initPlayerDemoStatics02d41dbc() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d41dbc;
    for (const StaticCopy02d41dbc& copy : kStaticCopies02d41dbc) {
        *botw::guest_to_host<be<u32>>(copy.dst) = *botw::guest_to_host<be<u32>>(copy.src);
    }
    for (const StaticWord02d41dbc& word : kStaticWords02d41dbc) {
        *botw::guest_to_host<be<u32>>(word.dst) = word.value;
    }
    for (const StaticByte02d41dbc& byte : kStaticBytes02d41dbc) {
        *botw::guest_to_host<u8>(byte.dst) = static_cast<u8>(byte.value);
    }
    for (const StaticEnumTable02d41dbc& table : kStaticEnumTables02d41dbc) {
        initEnumTable02d41dbc(table);
    }
#endif
}

} // namespace uking

BOTW_EXPORT(0x02d31920, &uking::constructPlayerDemoCtrl02d31920);
BOTW_EXPORT(0x02d41dbc, &uking::initPlayerDemoStatics02d41dbc);
