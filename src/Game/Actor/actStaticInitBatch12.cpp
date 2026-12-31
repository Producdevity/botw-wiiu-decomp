#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace uking::act {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch12 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kStateArgCounterGuard = 0x10486770u;
constexpr u32 kStateArgCounter = 0x10490b54u;
constexpr u32 kStateArgTailAddr = 0x1055890cu;

constexpr u32 kFnGhsVecCtor = 0x0420cbd8u;
constexpr u32 kFnRegisterDtor = 0x0420ce6cu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnPtrArraySetBuffer = 0x0308ea24u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSGetTime = 0x040050a8u;

constexpr u32 kFnEnumEntryCtor02f143d0 = 0x02f1635cu;
constexpr u32 kFnEnumEntryCtor02f190b8 = 0x02f1a9f4u;

constexpr u32 kFnInitParamEntry02f59a3c = 0x02f50ae8u;
constexpr u32 kFnInitStringBuf02f59a3c = 0x02f5b868u;
constexpr u32 kFnInitStringList02f59a3c = 0x02f5afecu;
constexpr u32 kFnInitFixedStr02f59a3c = 0x02f5b558u;
constexpr u32 kFnCreateStateArgDesc = 0x02f5bcb4u;

constexpr std::array<u8, 79> kPalettePattern = {{
    0, 0, 0, 1, 0, 0, 0, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0, 0,
    1, 1, 0, 0, 2, 0, 1, 0, 1, 0, 1, 0, 2, 0, 0, 1, 1, 0, 0, 1, 2, 1, 1, 0, 1, 1, 1,
    0, 2, 1, 0, 1, 1, 1, 0, 1, 2, 0, 1, 1, 1, 0, 1, 1, 2, 0, 0, 0, 0, 3, 3, 3,
}};

struct EnumDescInit {
    u32 outerGuardAddr;
    u32 innerGuardAddr;
    u32 entriesAddr;
    u32 entryCount;
    u32 entryCtorAddr;
    u32 descAddr;
    u32 listStrAddr;
    u32 nameStrAddr;
};

struct FloatCopyInit {
    u32 dstAddr;
    u32 srcAddr;
};

struct ParamEntryInit {
    u32 dstAddr;
    u32 count;
    u32 nameStrAddr;
    u32 limit;
};

struct StateArgDescCallInit {
    u32 dstAddr;
    u32 nameStrAddr;
    std::array<u32, 4> fieldSrcAddrs;
};

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline void writeGlobalU16(u32 addr, u16 value) {
    const botw::be<u16> encoded = value;
    std::memcpy(botw::guest_to_host<u8>(addr), &encoded, sizeof(encoded));
}

inline u32 readGlobalU32(u32 addr) {
    botw::be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<u32>(val);
}

inline void writeGlobalU32(u32 addr, u32 value) {
    const botw::be<u32> encoded = value;
    std::memcpy(botw::guest_to_host<u8>(addr), &encoded, sizeof(encoded));
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline u32 calcCStrLength(u32 cstrAddr) {
    u32 len = 0u;
    while (readGlobalU8(cstrAddr + len) != 0u) {
        ++len;
    }
    return len;
}

inline void initColorPalette(u32 baseAddr, u32 cZero, u32 cOne, u32 cHalf, u32 cValB) {
    const std::array<u32, 4> vals = {{cZero, cOne, cHalf, cValB}};
    for (u32 i = 0u; i < kPalettePattern.size(); ++i) {
        writeGlobalU32(baseAddr + i * 4u, vals[kPalettePattern[i]]);
    }
}

template <std::size_t N>
inline void initSafeStringArray(u32 baseAddr, const std::array<u32, N>& cstrs) {
    for (u32 i = 0u; i < N; ++i) {
        writeGlobalU32(baseAddr + i * 8u + 0u, cstrs[i]);
        writeGlobalU32(baseAddr + i * 8u + 4u, kSafeStringVtable);
    }
}

template <std::size_t N>
inline void initStateArgDescriptors(u32 baseAddr, u32 catStrAddr, u32 firstCode, u32 slotSize,
                                    const std::array<u32, N>& nameStrs) {
    u32 counter = 0u;
    if (readGlobalU32(kStateArgCounterGuard) == 0u) {
        writeGlobalU32(kStateArgCounterGuard, 1u);
    } else {
        counter = readGlobalU32(kStateArgCounter);
    }

    u32 code = firstCode;
    for (u32 i = 0u; i < N; ++i) {
        ++counter;
        const u32 desc = baseAddr + i * 0x30u;
        writeGlobalU32(desc + 0x00u, counter);
        writeGlobalU32(desc + 0x04u, nameStrs[i]);
        writeGlobalU32(desc + 0x08u, catStrAddr);
        for (u32 j = 0u; j < 4u; ++j) {
            writeGlobalU32(desc + 0x0cu + j * 8u, code++);
            writeGlobalU32(desc + 0x10u + j * 8u, slotSize);
        }
        writeGlobalU32(desc + 0x2cu, kStateArgTailAddr);
    }
    writeGlobalU32(kStateArgCounter, counter);
}

inline void initSimpleEnumDesc(const EnumDescInit& cfg) {
    if (readGlobalU32(cfg.outerGuardAddr) != 0u)
        return;

    writeGlobalU32(cfg.outerGuardAddr, 1u);
    writeGlobalU32(cfg.descAddr + 0x0cu, 0u);
    writeGlobalU32(cfg.descAddr + 0x04u, 0u);
    writeGlobalU32(cfg.descAddr + 0x08u, 0u);
    writeGlobalU32(cfg.descAddr + 0x00u, 0u);

    if (readGlobalU32(cfg.innerGuardAddr) == 0u) {
        writeGlobalU32(cfg.innerGuardAddr, 1u);
        callVoid(kFnGhsVecCtor, guestPtr(cfg.entriesAddr), cfg.entryCount, 8u, cfg.entryCtorAddr);
    }

    const u32 entriesEnd = cfg.entriesAddr + cfg.entryCount * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg{};
    (*rangeArg)[0] = cfg.entriesAddr;
    (*rangeArg)[1] = entriesEnd;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> listStrArg{};
    (*listStrArg)[0] = cfg.listStrAddr;
    (*listStrArg)[1] = calcCStrLength(cfg.listStrAddr);

    callVoid(kFnParseEnumNames, rangeArg.ptr(), listStrArg.ptr());

    writeGlobalU32(cfg.descAddr + 0x00u, cfg.nameStrAddr);
    writeGlobalU32(cfg.descAddr + 0x04u, calcCStrLength(cfg.nameStrAddr));
    writeGlobalU32(cfg.descAddr + 0x08u, cfg.entriesAddr);
    writeGlobalU32(cfg.descAddr + 0x0cu, entriesEnd);
}

inline void initSevenEntryEnumDesc(u32 entryCtorAddr, u32 listStrAddr, u32 nameStrAddr) {
    if (readGlobalU32(0x104869ccu) != 0u)
        return;

    writeGlobalU32(0x104869ccu, 1u);
    writeGlobalU32(0x10499d34u, 0u);
    writeGlobalU32(0x10499d28u, 0u);
    writeGlobalU32(0x10499d24u, 0u);
    writeGlobalU32(0x10499d30u, 0u);
    writeGlobalU32(0x10499d38u, 0u);
    writeGlobalU32(0x10499d2cu, 0u);

    if (readGlobalU32(0x104869d0u) == 0u) {
        writeGlobalU32(0x104869d0u, 1u);
        writeGlobalU32(0x104869d4u, 0u);
        writeGlobalU32(0x104869d8u, 1u);
        writeGlobalU32(0x104869dcu, 2u);
        writeGlobalU32(0x104869e0u, 3u);
        writeGlobalU32(0x104869e4u, 0u);
        writeGlobalU32(0x104869e8u, 1u);
        writeGlobalU32(0x104869ecu, 2u);
    }

    if (readGlobalU32(0x104869f0u) == 0u) {
        writeGlobalU32(0x104869f0u, 1u);
        callVoid(kFnGhsVecCtor, guestPtr(0x104869f4u), 7u, 8u, entryCtorAddr);
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg{};
    (*rangeArg)[0] = 0x104869f4u;
    (*rangeArg)[1] = 0x10486a2cu;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> listStrArg{};
    (*listStrArg)[0] = listStrAddr;
    (*listStrArg)[1] = calcCStrLength(listStrAddr);

    callVoid(kFnParseEnumNames, rangeArg.ptr(), listStrArg.ptr());

    writeGlobalU32(0x10499d24u, nameStrAddr);
    writeGlobalU32(0x10499d28u, calcCStrLength(nameStrAddr));
    writeGlobalU32(0x10499d2cu, 0x104869f4u);
    writeGlobalU32(0x10499d30u, 0x10486a2cu);
    writeGlobalU32(0x10499d34u, 0x104869d4u);
    writeGlobalU32(0x10499d38u, 0x104869f0u);
}

inline void initFixedSafeStringCopy(u32 strObjAddr, u32 bufSize, u32 srcCStrAddr, u32 midVtableAddr,
                                    u32 finalVtableAddr) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> srcStr{};
    (*srcStr)[0] = srcCStrAddr;
    (*srcStr)[1] = kSafeStringVtable;

    writeGlobalU32(strObjAddr + 0x00u, strObjAddr + 0x0cu);
    writeGlobalU32(strObjAddr + 0x04u, kBufferedSafeStringVtable);
    writeGlobalU32(strObjAddr + 0x08u, bufSize);
    callVoid(kFnAssureTermination, guestPtr(strObjAddr));

    writeGlobalU32(strObjAddr + 0x04u, midVtableAddr);
    const u32 dstAddr = readGlobalU32(strObjAddr + 0x00u);
    const u32 vfn1 = readGlobalU32(static_cast<u32>((*srcStr)[1]) + 0x1cu);
    callVoid(vfn1, srcStr.ptr());

    const u32 srcPtr = static_cast<u32>((*srcStr)[0]);
    if (dstAddr != srcPtr) {
        const u32 vfn2 = readGlobalU32(static_cast<u32>((*srcStr)[1]) + 0x1cu);
        callVoid(vfn2, srcStr.ptr());

        const u32 scanStart = static_cast<u32>((*srcStr)[0]);
        const u8 termChar = readGlobalU8(kNullCharAddr);
        s32 len = 0;
        u32 cur = scanStart;
        while (readGlobalU8(cur) != termChar) {
            ++len;
            ++cur;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 capacity = static_cast<s32>(readGlobalU32(strObjAddr + 0x08u));
        if (len >= capacity) {
            len = capacity - 1;
        }
        callVoid(kFnOSBlockMove, dstAddr, srcPtr, static_cast<u32>(len), 0u);
        writeGlobalU8(dstAddr + static_cast<u32>(len), termChar);
    }
    writeGlobalU32(strObjAddr + 0x04u, finalVtableAddr);
}

inline void callWithLocalSafeString(u32 fnAddr, u32 objAddr, u32 cstrAddr) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> strArg{};
    (*strArg)[0] = cstrAddr;
    (*strArg)[1] = kSafeStringVtable;
    callVoid(fnAddr, guestPtr(objAddr), strArg.ptr());
}

} // namespace detail_actStaticInitBatch12
#endif

void initActorStatics_02f143d0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch12;

    const u32 cZero = readGlobalU32(0x10224000u);
    const u32 cOne = readGlobalU32(0x10224004u);
    const u32 cValA = readGlobalU32(0x1022427cu);
    const u32 cValB = readGlobalU32(0x10224280u);
    const u32 cHalf = readGlobalU32(0x10224284u);

    writeGlobalU32(0x1052e80cu, cValB);
    writeGlobalU32(0x1052e810u, cValB);
    writeGlobalU32(0x1052e814u, 2u);
    writeGlobalU32(0x1052e818u, 0x1052eb60u);
    writeGlobalU32(0x1052e81cu, 7u);
    writeGlobalU32(0x1052e820u, 0x1052eb70u);
    writeGlobalU32(0x1052e824u, 3u);
    writeGlobalU32(0x1052e828u, 0x1052eba8u);

    constexpr std::array<u32, 8> kStringsA = {{
        0x10224290u,
        0x10224298u,
        0x102242a0u,
        0x102242a8u,
        0x102242b0u,
        0x10224320u,
        0x102242b8u,
        0x102243acu,
    }};
    initSafeStringArray(0x1052e82cu, kStringsA);

    writeGlobalU32(0x1052e86cu, 0u);
    writeGlobalU32(0x1052e870u, cValA);
    writeGlobalU32(0x1052e874u, cValB);
    writeGlobalU32(0x1052e878u, 0x008004efu);
    writeGlobalU32(0x1052e87cu, cValB);
    writeGlobalU8(0x1052e880u, 0u);
    writeGlobalU8(0x1052e881u, 0xfeu);

    initColorPalette(0x1052e884u, cZero, cOne, cHalf, cValB);

    constexpr std::array<u32, 12> kStringsB = {{
        0x10224288u,
        0x10224350u,
        0x1022435cu,
        0x102242dcu,
        0x10224370u,
        0x10224380u,
        0x102242ecu,
        0x10224300u,
        0x102242d0u,
        0x10224314u,
        0x10224390u,
        0x1022439cu,
    }};
    initSafeStringArray(0x1052eb60u, kStringsB);

    constexpr std::array<u32, 3> kDescNames = {{
        0x102243c4u,
        0x10224330u,
        0x102242c0u,
    }};
    initStateArgDescriptors(0x1052ead0u, 0x10223808u, 0x69u, 0x10u, kDescNames);

    initSimpleEnumDesc({0x104868fcu, 0x10486900u, 0x10486904u, 5u, kFnEnumEntryCtor02f143d0,
                        0x10499cf4u, 0x1022371cu, 0x10223748u});
    initSimpleEnumDesc({0x1048692cu, 0x10486930u, 0x10486934u, 13u, kFnEnumEntryCtor02f143d0,
                        0x10499d04u, 0x10223f08u, 0x10223754u});
    initSimpleEnumDesc({0x1048699cu, 0x104869a0u, 0x104869a4u, 5u, kFnEnumEntryCtor02f143d0,
                        0x10499d14u, 0x10223684u, 0x102236acu});
    initSevenEntryEnumDesc(kFnEnumEntryCtor02f143d0, 0x10223ea4u, 0x1022366cu);
    initSimpleEnumDesc({0x10486a2cu, 0x10486a30u, 0x10486a34u, 5u, kFnEnumEntryCtor02f143d0,
                        0x10499cd4u, 0x102236bcu, 0x102236e4u});
    initSimpleEnumDesc({0x10486a5cu, 0x10486a60u, 0x10486a64u, 5u, kFnEnumEntryCtor02f143d0,
                        0x10499ce4u, 0x102236f0u, 0x10223678u});
#endif
}

void initActorStatics_02f190b8() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch12;

    const u32 cOne = readGlobalU32(0x10224d14u);
    const u32 cZero = readGlobalU32(0x10224d1cu);
    const u32 cValA = readGlobalU32(0x10224e94u);
    const u32 cValB = readGlobalU32(0x10224e98u);
    const u32 cHalf = readGlobalU32(0x10224e9cu);

    writeGlobalU32(0x1052ebc0u, cValB);
    writeGlobalU32(0x1052ebc4u, cValB);
    writeGlobalU32(0x1052ebd8u, 0u);
    writeGlobalU32(0x1052ebdcu, cValA);
    writeGlobalU32(0x1052ebe0u, cValB);
    writeGlobalU32(0x1052ebe4u, 0x008004efu);
    writeGlobalU32(0x1052ebe8u, cValB);
    writeGlobalU8(0x1052ebecu, 0u);
    writeGlobalU8(0x1052ebedu, 0xfeu);

    initColorPalette(0x1052ebf0u, cZero, cOne, cHalf, cValB);

    writeGlobalU32(0x10469b84u, 0x10224ea0u);
    writeGlobalU32(0x10469b88u, kSafeStringVtable);
    writeGlobalU32(0x10469b90u, 0x10224ea8u);
    writeGlobalU32(0x10469b94u, kSafeStringVtable);
    callVoid(kFnRegisterDtor, guestPtr(0x10469b68u));

    writeGlobalU32(0x1052ebc8u, 2u);
    writeGlobalU32(0x1052ebccu, 0x10469b80u);

    writeGlobalU32(0x10469b9cu, 0x10224eb0u);
    writeGlobalU32(0x10469ba0u, kSafeStringVtable);
    writeGlobalU32(0x10469ba8u, 0x10224eb8u);
    writeGlobalU32(0x10469bacu, kSafeStringVtable);
    writeGlobalU32(0x10469bb4u, 0x10224ec0u);
    writeGlobalU32(0x10469bb8u, kSafeStringVtable);
    callVoid(kFnRegisterDtor, guestPtr(0x10469b74u));

    writeGlobalU32(0x1052ebd0u, 3u);
    writeGlobalU32(0x1052ebd4u, 0x10469b98u);

    constexpr std::array<u32, 12> kDescNames = {{
        0x10224f74u,
        0x10224ec8u,
        0x10224f84u,
        0x10224ef4u,
        0x10224f9cu,
        0x10224f14u,
        0x10224fbcu,
        0x10224fe0u,
        0x10224f38u,
        0x10224ee0u,
        0x10224ffcu,
        0x10224f54u,
    }};
    initStateArgDescriptors(0x1052ed2cu, 0x10224b44u, 0x69u, 0x10u, kDescNames);

    initSimpleEnumDesc({0x104868fcu, 0x10486900u, 0x10486904u, 5u, kFnEnumEntryCtor02f190b8,
                        0x10499cf4u, 0x10224ab0u, 0x10224adcu});
    initSimpleEnumDesc({0x1048692cu, 0x10486930u, 0x10486934u, 13u, kFnEnumEntryCtor02f190b8,
                        0x10499d04u, 0x10224bf8u, 0x10224ae8u});
    initSimpleEnumDesc({0x1048699cu, 0x104869a0u, 0x104869a4u, 5u, kFnEnumEntryCtor02f190b8,
                        0x10499d14u, 0x10224a18u, 0x10224a40u});
    initSevenEntryEnumDesc(kFnEnumEntryCtor02f190b8, 0x10224b94u, 0x10224a00u);
    initSimpleEnumDesc({0x10486a2cu, 0x10486a30u, 0x10486a34u, 5u, kFnEnumEntryCtor02f190b8,
                        0x10499cd4u, 0x10224a50u, 0x10224a78u});
    initSimpleEnumDesc({0x10486a5cu, 0x10486a60u, 0x10486a64u, 5u, kFnEnumEntryCtor02f190b8,
                        0x10499ce4u, 0x10224a84u, 0x10224a0cu});
#endif
}

void initActorStatics_02f42a90() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch12;

    const u64 bootTime = botw::abi::call<u64>(kFnOSGetTime);
    writeGlobalU32(0x105315f0u, static_cast<u32>(bootTime >> 32));
    writeGlobalU32(0x105315f4u, static_cast<u32>(bootTime & 0xffffffffu));
    writeGlobalU32(0x105315f8u, 0u);
    writeGlobalU32(0x105315fcu, 0u);

    const u32 cZero = readGlobalU32(0x1022bea4u);
    const u32 cOne = readGlobalU32(0x1022bea8u);
    const u32 cValA = readGlobalU32(0x1022c244u);
    const u32 cValB = readGlobalU32(0x1022c248u);
    const u32 cHalf = readGlobalU32(0x1022c24cu);

    writeGlobalU32(0x10531600u, cValB);
    writeGlobalU32(0x10531604u, cValB);

    constexpr std::array<u32, 3> kHeaderStrings = {{
        0x1022c340u,
        0x1022c354u,
        0x1022c360u,
    }};
    initSafeStringArray(0x10531608u, kHeaderStrings);

    writeGlobalU32(0x10531628u, 0u);
    writeGlobalU32(0x1053162cu, cValB);
    writeGlobalU32(0x10531630u, cValA);
    writeGlobalU32(0x10531634u, cValB);
    writeGlobalU32(0x10531638u, 0x008004efu);
    writeGlobalU8(0x1053163cu, 0u);
    writeGlobalU8(0x1053163du, 0xfeu);

    initColorPalette(0x10531640u, cZero, cOne, cHalf, cValB);

    writeGlobalU32(0x105318a0u, 0u);
    writeGlobalU16(0x105318a4u, 0u);
    writeGlobalU16(0x105318a6u, 0u);

    writeGlobalU32(0x10531978u, cZero);
    writeGlobalU32(0x1053197cu, cZero);
    writeGlobalU32(0x10531980u, cZero);
    writeGlobalU32(0x10531984u, cZero);
    writeGlobalU32(0x10531988u, cOne);
    writeGlobalU8(0x1053198cu, 0u);

    constexpr std::array<u32, 36> kTableStrings = {{
        0x1022c36cu, 0x1022c2bcu, 0x1022c25cu, 0x1022c36cu, 0x1022c3a4u, 0x1022c264u,
        0x1022c2ccu, 0x1022c3b4u, 0x1022c26cu, 0x1022c3c4u, 0x1022c250u, 0x1022c274u,
        0x1022c30cu, 0x1022c258u, 0x1022c27cu, 0x1022c36cu, 0x1022c3d4u, 0x1022c284u,
        0x1022c3e4u, 0x1022c3f0u, 0x1022c28cu, 0x1022c3fcu, 0x1022c258u, 0x1022c294u,
        0x1022c36cu, 0x1022c408u, 0x1022c29cu, 0x1022c418u, 0x1022c37cu, 0x1022c2a4u,
        0x1022c318u, 0x1022c32cu, 0x1022c2acu, 0x1022c36cu, 0x1022c258u, 0x1022c2b4u,
    }};
    initSafeStringArray(0x10531990u, kTableStrings);

    callVoid(kFnRegisterDtor, guestPtr(0x10469d2cu));

    writeGlobalU32(0x10531620u, 12u);
    writeGlobalU32(0x10531624u, 0x10531990u);

    constexpr std::array<u32, 6> kDescNames = {{
        0x1022c38cu,
        0x1022c2dcu,
        0x1022c428u,
        0x1022c2f4u,
        0x1022c440u,
        0x1022c458u,
    }};
    initStateArgDescriptors(0x10531780u, 0x1022bddcu, 0x9au, 0x0cu, kDescNames);

    writeGlobalU32(0x10531ab0u, 0x10531abcu);
    writeGlobalU32(0x10531ab4u, kBufferedSafeStringVtable);
    writeGlobalU32(0x10531ab8u, 0x40u);
    callVoid(kFnAssureTermination, guestPtr(0x10531ab0u));
    writeGlobalU8(readGlobalU32(0x10531ab0u), readGlobalU8(kNullCharAddr));
    writeGlobalU32(0x10531ab4u, 0x1022bad8u);
    callVoid(kFnRegisterDtor, guestPtr(0x10469d38u));

    writeGlobalU32(0x10531afcu, 0u);
    writeGlobalU32(0x10531b00u, 0u);
    writeGlobalU32(0x10531b04u, 0u);
    writeGlobalU32(0x10531b08u, 0x10531b10u);
    for (u32 i = 0u; i < 38u; ++i) {
        writeGlobalU32(0x10531b10u + i * 4u, 0x10531b14u + i * 4u);
    }
    writeGlobalU32(0x10531ba8u, 0u);
    writeGlobalU32(0x10531b0cu, 0x10531b10u);
    callVoid(kFnPtrArraySetBuffer, guestPtr(0x10531afcu), 39u, guestPtr(0x10531bacu));
#endif
}

void initActorStatics_02f59a3c() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch12;

    const u32 cHalf = readGlobalU32(0x1022e770u);
    const u32 cZero = readGlobalU32(0x1022e774u);
    const u32 cOne = readGlobalU32(0x1022e77cu);
    const u32 cValC = readGlobalU32(0x1022e794u);
    const u32 cValA = readGlobalU32(0x1022e9c4u);
    const u32 cValB = readGlobalU32(0x1022e9c8u);

    writeGlobalU32(0x105324b0u, 0u);
    writeGlobalU32(0x105324b4u, cValA);
    writeGlobalU32(0x105324b8u, cValB);
    writeGlobalU32(0x105324bcu, 0x008004efu);
    writeGlobalU32(0x105324c0u, cValC);
    writeGlobalU32(0x105324c4u, 0u);
    writeGlobalU32(0x105324c8u, 0u);
    writeGlobalU32(0x105324ccu, 0u);
    writeGlobalU32(0x105324d0u, 0u);
    writeGlobalU8(0x105324d4u, 0u);
    writeGlobalU8(0x105324d5u, 0xfeu);

    initColorPalette(0x105324d8u, cZero, cOne, cHalf, cValB);

    constexpr std::array<FloatCopyInit, 33> kParamFloats = {{
        {0x10469f44u, 0x1022e774u}, {0x10469f48u, 0x1022e774u}, {0x10469f4cu, 0x1022e774u},
        {0x10469f60u, 0x1022e774u}, {0x10469f64u, 0x1022e9ccu}, {0x10469f68u, 0x1022e774u},
        {0x10469f6cu, 0x1022e9d0u}, {0x10469f70u, 0x1022e9d4u}, {0x10469f7cu, 0x1022e774u},
        {0x10469f80u, 0x1022e774u}, {0x10469f84u, 0x1022e774u}, {0x10469f88u, 0x1022e9d8u},
        {0x10469f8cu, 0x1022e9dcu}, {0x10469f98u, 0x1022e774u}, {0x10469f9cu, 0x1022e774u},
        {0x10469fa0u, 0x1022e774u}, {0x10469fa4u, 0x1022e9e0u}, {0x10469fa8u, 0x1022e9e4u},
        {0x10469fb4u, 0x1022e774u}, {0x10469fb8u, 0x1022e9e8u}, {0x10469fbcu, 0x1022e774u},
        {0x10469fc0u, 0x1022e9ecu}, {0x10469fc4u, 0x1022e9d4u}, {0x10469fd0u, 0x1022e9f0u},
        {0x10469fd4u, 0x1022e9f4u}, {0x10469fd8u, 0x1022e9f8u}, {0x10469fdcu, 0x1022e9ecu},
        {0x10469fe0u, 0x1022e9fcu}, {0x10469fecu, 0x1022e774u}, {0x10469ff0u, 0x1022ea00u},
        {0x10469ff4u, 0x1022e774u}, {0x10469ff8u, 0x1022ea04u}, {0x10469ffcu, 0x1022ea08u},
    }};
    for (const FloatCopyInit& fc : kParamFloats) {
        writeGlobalU32(fc.dstAddr, readGlobalU32(fc.srcAddr));
    }

    constexpr std::array<u32, 6> kShortStrSources = {{
        0x1022ea14u,
        0x1022ea18u,
        0x1022ea1cu,
        0x1022ea20u,
        0x1022ea70u,
        0x1022eaacu,
    }};
    for (u32 i = 0u; i < kShortStrSources.size(); ++i) {
        initFixedSafeStringCopy(0x1046a070u + i * 0x3cu, 0x20u, kShortStrSources[i], 0x1022e30cu,
                                0x1022e33cu);
    }
    callVoid(kFnRegisterDtor, guestPtr(0x1046a014u));

    writeGlobalU32(0x10532450u, 6u);
    writeGlobalU32(0x10532454u, 0x1053284cu);
    writeGlobalU32(0x10532458u, 2u);
    writeGlobalU32(0x1053245cu, 0x1053287cu);
    writeGlobalU32(0x10532460u, 3u);
    writeGlobalU32(0x10532464u, 0x1053288cu);
    writeGlobalU32(0x10532468u, 2u);
    writeGlobalU32(0x1053246cu, 0x105328a4u);
    writeGlobalU32(0x10532470u, 3u);
    writeGlobalU32(0x10532474u, 0x105328b4u);
    writeGlobalU32(0x10532478u, 4u);
    writeGlobalU32(0x1053247cu, 0x105328ccu);
    writeGlobalU32(0x10532480u, 4u);
    writeGlobalU32(0x10532484u, 0x105328ecu);
    writeGlobalU32(0x10532488u, 2u);
    writeGlobalU32(0x1053248cu, 0x1053290cu);
    writeGlobalU32(0x10532490u, cValB);
    writeGlobalU32(0x10532494u, cValB);
    writeGlobalU32(0x10532498u, 0x1022ebf0u);
    writeGlobalU32(0x1053249cu, kSafeStringVtable);
    writeGlobalU32(0x105324a0u, 0x1022ec00u);
    writeGlobalU32(0x105324a4u, kSafeStringVtable);

    constexpr std::array<u32, 26> kActionStrings = {{
        0x1022ea0cu, 0x1022eb2cu, 0x1022ea30u, 0x1022eb3cu, 0x1022eb4cu, 0x1022eb58u, 0x1022eb64u,
        0x1022eb70u, 0x1022ea38u, 0x1022ea40u, 0x1022eb7cu, 0x1022eb88u, 0x1022eb98u, 0x1022ea80u,
        0x1022eba8u, 0x1022ebc0u, 0x1022ea38u, 0x1022ebd4u, 0x1022ea40u, 0x1022eb2cu, 0x1022ea38u,
        0x1022ea40u, 0x1022ebe0u, 0x1022ea24u, 0x1022eac4u, 0x1022eadcu,
    }};
    initSafeStringArray(0x1053284cu, kActionStrings);

    constexpr std::array<ParamEntryInit, 6> kParamEntries = {{
        {0x1053291cu, 3u, 0x1022ea2cu, 0xffffffffu},
        {0x10532978u, 2u, 0x1022eaf4u, 2u},
        {0x105329d4u, 3u, 0x1022eb08u, 3u},
        {0x10532a30u, 10u, 0x1022ec10u, 10u},
        {0x10532a8cu, 0xffffffffu, 0x1022ea2cu, 0xffffffffu},
        {0x10532ae8u, 2u, 0x1022ec24u, 2u},
    }};
    for (const ParamEntryInit& pe : kParamEntries) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> nameArg{};
        (*nameArg)[0] = pe.nameStrAddr;
        (*nameArg)[1] = kSafeStringVtable;
        callVoid(kFnInitParamEntry02f59a3c, guestPtr(pe.dstAddr), pe.count, nameArg.ptr(),
                 pe.limit);
    }
    callVoid(kFnRegisterDtor, guestPtr(0x1046a020u));

    writeGlobalU32(0x10532b44u, 6u);
    writeGlobalU32(0x10532b48u, 0x1053291cu);

    initFixedSafeStringCopy(0x10532614u, 0x100u, 0x1022ec38u, 0x1022e3dcu, 0x1022e40cu);
    callVoid(kFnRegisterDtor, guestPtr(0x1046a02cu));

    initFixedSafeStringCopy(0x10532b4cu, 0x100u, 0x1022ea48u, 0x1022e3dcu, 0x1022e40cu);

    constexpr std::array<u32, 4> kListStrSources = {{
        0x1022ea50u,
        0x1022ea58u,
        0x1022ea60u,
        0x1022ea68u,
    }};
    for (u32 i = 0u; i < kListStrSources.size(); ++i) {
        const u32 objAddr = 0x10532c58u + i * 0x10cu;
        callWithLocalSafeString(kFnInitStringBuf02f59a3c, objAddr, kListStrSources[i]);
        writeGlobalU32(objAddr + 4u, 0x1022e40cu);
    }
    callVoid(kFnRegisterDtor, guestPtr(0x1046a038u));
    callVoid(kFnInitStringList02f59a3c, guestPtr(0x105324a8u), 5u, guestPtr(0x10532b4cu));

    callWithLocalSafeString(kFnInitFixedStr02f59a3c, 0x10532720u, 0x1022ea94u);
    writeGlobalU32(0x10532724u, 0x1022e3a4u);
    callVoid(kFnRegisterDtor, guestPtr(0x1046a044u));

    callWithLocalSafeString(kFnInitFixedStr02f59a3c, 0x1053276cu, 0x1022eaa0u);
    writeGlobalU32(0x10532770u, 0x1022e3a4u);
    callVoid(kFnRegisterDtor, guestPtr(0x1046a050u));

    constexpr std::array<StateArgDescCallInit, 3> kStateArgCalls = {{
        {0x105327bcu, 0x1022ec54u, {{0x1022e228u, 0x1022e230u, 0x1022e238u, 0x1022e240u}}},
        {0x105327ecu, 0x1022eb1cu, {{0x1022e248u, 0x1022e250u, 0x1022e258u, 0x1022e260u}}},
        {0x1053281cu, 0x1022ec64u, {{0x1022e268u, 0x1022e270u, 0x1022e278u, 0x1022e280u}}},
    }};
    for (const StateArgDescCallInit& cfg : kStateArgCalls) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> f0{};
        botw::GuestLocal<std::array<botw::be<u32>, 2>> f1{};
        botw::GuestLocal<std::array<botw::be<u32>, 2>> f2{};
        botw::GuestLocal<std::array<botw::be<u32>, 2>> f3{};
        (*f0)[0] = readGlobalU32(cfg.fieldSrcAddrs[0]);
        (*f0)[1] = 0x0cu;
        (*f1)[0] = readGlobalU32(cfg.fieldSrcAddrs[1]);
        (*f1)[1] = 0x0cu;
        (*f2)[0] = readGlobalU32(cfg.fieldSrcAddrs[2]);
        (*f2)[1] = 0x0cu;
        (*f3)[0] = readGlobalU32(cfg.fieldSrcAddrs[3]);
        (*f3)[1] = 0x0cu;
        callVoid(kFnCreateStateArgDesc, guestPtr(cfg.dstAddr), guestPtr(kStateArgTailAddr),
                 guestPtr(cfg.nameStrAddr), f0.ptr(), f1.ptr(), f2.ptr(), f3.ptr());
    }

    writeGlobalU16(0x10533088u, 0u);
#endif
}

BOTW_EXPORT(0x02f143d0, &initActorStatics_02f143d0);
BOTW_EXPORT(0x02f190b8, &initActorStatics_02f190b8);
BOTW_EXPORT(0x02f42a90, &initActorStatics_02f42a90);
BOTW_EXPORT(0x02f59a3c, &initActorStatics_02f59a3c);

} // namespace uking::act
