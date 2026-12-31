#include <array>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch07 {

constexpr u32 kFnOSGetTime = 0x040050a8u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnInitActorSlot = 0x0362291cu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnInitSafeStringArray = 0x0420cbd8u;
constexpr u32 kFnRecordDestruction = 0x0420ce6cu;

constexpr u32 kFnSafeStringElemCtorA = 0x02b9dfc4u;
constexpr u32 kFnSafeStringElemCtorB = 0x02c0db28u;
constexpr u32 kFnSafeStringElemCtorC = 0x02c33858u;
constexpr u32 kFnSafeStringElemCtorD = 0x02c360a8u;

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kDefaultFlagWord = 0x008004efu;
constexpr u8 kDefaultTagByte = 0xfeu;

constexpr std::array<u8, 76> kColorTableChannelKinds = {
    0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
    1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
    0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
    0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
};

constexpr std::array<u32, 7> kExtendedEnumValues = {0u, 1u, 2u, 3u, 0u, 1u, 2u};

struct EnumDescStrings {
    u32 parseStrAddr;
    u32 nameStrAddr;
};

struct SimpleEnumDescLayout {
    u32 guardAddr;
    u32 descAddr;
    u32 arrayGuardAddr;
    u32 arrayAddr;
    u32 count;
};

constexpr std::array<SimpleEnumDescLayout, 3> kEnumDescLayoutsA = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u},
}};

constexpr std::array<SimpleEnumDescLayout, 2> kEnumDescLayoutsB = {{
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u},
}};

constexpr std::array<SimpleEnumDescLayout, 3> kExtraEnumDescLayoutsC = {{
    {0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u},
    {0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u},
    {0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsA = {{
    {0x101b3110u, 0x101b313cu},
    {0x101b31b8u, 0x101b3148u},
    {0x101b3078u, 0x101b30a0u},
    {0x101b3154u, 0x101b3054u},
    {0x101b30b0u, 0x101b30d8u},
    {0x101b30e4u, 0x101b3060u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsB = {{
    {0x101bf7a0u, 0x101bf7ccu},
    {0x101bf848u, 0x101bf7d8u},
    {0x101bf708u, 0x101bf730u},
    {0x101bf7e4u, 0x101bf6f0u},
    {0x101bf740u, 0x101bf768u},
    {0x101bf774u, 0x101bf6fcu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsC = {{
    {0x101c1974u, 0x101c19a0u},
    {0x101c1d34u, 0x101c19acu},
    {0x101c18b4u, 0x101c18dcu},
    {0x101c1c88u, 0x101c185cu},
    {0x101c18ecu, 0x101c1914u},
    {0x101c1920u, 0x101c1880u},
}};

constexpr std::array<EnumDescStrings, 3> kExtraEnumStringsC = {{
    {0x101c1814u, 0x101c1360u},
    {0x101c1cecu, 0x101c184cu},
    {0x101c194cu, 0x101c188cu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsD = {{
    {0x101c3428u, 0x101c3454u},
    {0x101c3504u, 0x101c3460u},
    {0x101c346cu, 0x101c3494u},
    {0x101c3598u, 0x101c3410u},
    {0x101c34a4u, 0x101c34ccu},
    {0x101c34d8u, 0x101c341cu},
}};

constexpr std::array<u32, 6> kGroupEntryNameAddrsC = {
    0x101c2db8u, 0x101c2d70u, 0x101c2d88u, 0x101c2dccu, 0x101c2da4u, 0x101c2de4u,
};

template <typename... Args> inline void callVoid(u32 fnAddr, Args... args) {
    botw::abi::call<void>(fnAddr, args...);
}

inline u8 readGlobalU8(u32 guestAddr) { return *botw::guest_to_host<const u8>(guestAddr); }

inline u32 readGlobalU32(u32 guestAddr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(guestAddr));
}

inline void writeGlobalU8(u32 guestAddr, u8 value) { *botw::guest_to_host<u8>(guestAddr) = value; }

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(guestAddr) = value;
}

inline void writeGlobalU64(u32 guestAddr, u64 value) {
    writeGlobalU32(guestAddr, static_cast<u32>(value >> 32));
    writeGlobalU32(guestAddr + 4u, static_cast<u32>(value));
}

inline u32 calcCStringLen(u32 guestStrAddr) {
    const u8* p = botw::guest_to_host<const u8>(guestStrAddr);
    u32 len = 0u;
    while (p[len] != 0u) {
        ++len;
    }
    return len;
}

inline void writeColorTable(u32 tableAddr, u32 zeroBits, u32 oneBits, u32 halfBits) {
    const std::array<u32, 3> channelBits = {zeroBits, oneBits, halfBits};
    for (u32 i = 0u; i < kColorTableChannelKinds.size(); ++i) {
        writeGlobalU32(tableAddr + i * 4u, channelBits[kColorTableChannelKinds[i]]);
    }
}

inline void writeVec3Bits(u32 addr, u32 bits) {
    writeGlobalU32(addr, bits);
    writeGlobalU32(addr + 4u, bits);
    writeGlobalU32(addr + 8u, bits);
}

inline void initSimpleEnumDesc(const SimpleEnumDescLayout& layout, const EnumDescStrings& strings,
                               u32 elemCtorAddr) {
    if (readGlobalU32(layout.guardAddr) != 0u) {
        return;
    }

    writeGlobalU32(layout.guardAddr, 1u);
    for (u32 off = 0u; off < 16u; off += 4u) {
        writeGlobalU32(layout.descAddr + off, 0u);
    }

    if (readGlobalU32(layout.arrayGuardAddr) == 0u) {
        writeGlobalU32(layout.arrayGuardAddr, 1u);
        callVoid(kFnInitSafeStringArray, layout.arrayAddr, layout.count, 8u, elemCtorAddr);
    }

    const u32 arrayEnd = layout.arrayAddr + layout.count * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg;
    (*rangeArg.ptr())[0] = layout.arrayAddr;
    (*rangeArg.ptr())[1] = arrayEnd;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> sliceArg;
    (*sliceArg.ptr())[0] = strings.parseStrAddr;
    (*sliceArg.ptr())[1] = calcCStringLen(strings.parseStrAddr);

    callVoid(kFnParseEnumNames, rangeArg.ptr(), sliceArg.ptr());

    const u32 nameLen = calcCStringLen(strings.nameStrAddr);
    writeGlobalU32(layout.descAddr + 0u, strings.nameStrAddr);
    writeGlobalU32(layout.descAddr + 4u, nameLen);
    writeGlobalU32(layout.descAddr + 8u, layout.arrayAddr);
    writeGlobalU32(layout.descAddr + 12u, arrayEnd);
}

inline void initExtendedEnumDesc(const EnumDescStrings& strings, u32 elemCtorAddr) {
    constexpr u32 kGuardAddr = 0x104869ccu;
    constexpr u32 kDescAddr = 0x10499d24u;
    constexpr u32 kValueGuardAddr = 0x104869d0u;
    constexpr u32 kValueArrayAddr = 0x104869d4u;
    constexpr u32 kNameGuardAddr = 0x104869f0u;
    constexpr u32 kNameArrayAddr = 0x104869f4u;

    if (readGlobalU32(kGuardAddr) != 0u) {
        return;
    }

    writeGlobalU32(kGuardAddr, 1u);
    for (u32 off = 0u; off < 24u; off += 4u) {
        writeGlobalU32(kDescAddr + off, 0u);
    }

    if (readGlobalU32(kValueGuardAddr) == 0u) {
        writeGlobalU32(kValueGuardAddr, 1u);
        for (u32 i = 0u; i < kExtendedEnumValues.size(); ++i) {
            writeGlobalU32(kValueArrayAddr + i * 4u, kExtendedEnumValues[i]);
        }
    }

    if (readGlobalU32(kNameGuardAddr) == 0u) {
        writeGlobalU32(kNameGuardAddr, 1u);
        callVoid(kFnInitSafeStringArray, kNameArrayAddr, 7u, 8u, elemCtorAddr);
    }

    const u32 nameArrayEnd = kNameArrayAddr + 56u;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg;
    (*rangeArg.ptr())[0] = kNameArrayAddr;
    (*rangeArg.ptr())[1] = nameArrayEnd;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> sliceArg;
    (*sliceArg.ptr())[0] = strings.parseStrAddr;
    (*sliceArg.ptr())[1] = calcCStringLen(strings.parseStrAddr);

    callVoid(kFnParseEnumNames, rangeArg.ptr(), sliceArg.ptr());

    const u32 nameLen = calcCStringLen(strings.nameStrAddr);
    writeGlobalU32(kDescAddr + 0u, strings.nameStrAddr);
    writeGlobalU32(kDescAddr + 4u, nameLen);
    writeGlobalU32(kDescAddr + 8u, kNameArrayAddr);
    writeGlobalU32(kDescAddr + 12u, nameArrayEnd);
    writeGlobalU32(kDescAddr + 16u, kValueArrayAddr);
    writeGlobalU32(kDescAddr + 20u, kValueArrayAddr + 28u);
}

inline void initCommonEnumDescs(const std::array<EnumDescStrings, 6>& strings, u32 elemCtorAddr) {
    initSimpleEnumDesc(kEnumDescLayoutsA[0], strings[0], elemCtorAddr);
    initSimpleEnumDesc(kEnumDescLayoutsA[1], strings[1], elemCtorAddr);
    initSimpleEnumDesc(kEnumDescLayoutsA[2], strings[2], elemCtorAddr);
    initExtendedEnumDesc(strings[3], elemCtorAddr);
    initSimpleEnumDesc(kEnumDescLayoutsB[0], strings[4], elemCtorAddr);
    initSimpleEnumDesc(kEnumDescLayoutsB[1], strings[5], elemCtorAddr);
}

inline void initGlobalFixedSafeString(u32 strAddr, u32 capacity, u32 finalVtable, u32 dtorNodeAddr,
                                      u8& cachedNullChar, bool loadNullChar) {
    writeGlobalU32(strAddr + 0u, strAddr + 12u);
    writeGlobalU32(strAddr + 4u, kVtableBufferedSafeString);
    writeGlobalU32(strAddr + 8u, capacity);
    callVoid(kFnAssureTermination, strAddr);
    if (loadNullChar) {
        cachedNullChar = readGlobalU8(kAddrNullChar);
    }
    writeGlobalU8(readGlobalU32(strAddr), cachedNullChar);
    writeGlobalU32(strAddr + 4u, finalVtable);
    callVoid(kFnRecordDestruction, dtorNodeAddr);
}

} // namespace detail_actStaticInitBatch07
#endif

void initActStatic02b9d3c0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch07;
    const u32 zeroBits = readGlobalU32(0x101b3250u);
    const u32 oneBits = readGlobalU32(0x101b324cu);
    const u32 halfBits = readGlobalU32(0x101b3258u);
    const u32 defaultScalarA = readGlobalU32(0x101b34e0u);
    const u32 defaultScalarB = readGlobalU32(0x101b3260u);

    for (u32 addr = 0x1050df60u; addr <= 0x1050df70u; addr += 4u) {
        writeGlobalU32(addr, 0u);
    }
    writeGlobalU32(0x1050df74u, defaultScalarA);
    writeGlobalU32(0x1050df78u, defaultScalarB);
    writeGlobalU32(0x1050df7cu, kDefaultFlagWord);
    writeGlobalU8(0x1050df80u, 0u);
    writeGlobalU8(0x1050df81u, kDefaultTagByte);

    writeColorTable(0x1050df84u, zeroBits, oneBits, halfBits);
    writeVec3Bits(0x1050e0b4u, defaultScalarB);

    initCommonEnumDescs(kEnumStringsA, kFnSafeStringElemCtorA);
#endif
}
BOTW_EXPORT(0x02b9d3c0, &initActStatic02b9d3c0);

void initActStatic02c0c7b0() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch07;
    const u32 defaultScalarA = readGlobalU32(0x101bf9f4u);
    const u32 defaultScalarB = readGlobalU32(0x101bf9f8u);

    writeGlobalU32(0x1050fd68u, 0u);
    writeGlobalU32(0x1050fd6cu, defaultScalarA);
    writeGlobalU32(0x1050fd70u, defaultScalarB);
    writeGlobalU32(0x1050fd74u, kDefaultFlagWord);

    const u64 timeVal = botw::abi::call<u64>(kFnOSGetTime);
    writeGlobalU64(0x1050fd58u, timeVal);
    writeGlobalU32(0x1050fd60u, 0u);
    writeGlobalU32(0x1050fd64u, 0u);

    for (u32 addr = 0x1050fd78u; addr <= 0x1050fd84u; addr += 4u) {
        writeGlobalU32(addr, 0u);
    }
    writeGlobalU8(0x1050fd88u, 0u);
    writeGlobalU8(0x1050fd89u, kDefaultTagByte);

    const u32 zeroBits = readGlobalU32(0x101bf8e0u);
    const u32 oneBits = readGlobalU32(0x101bf8dcu);
    const u32 halfBits = readGlobalU32(0x101bf8f0u);
    writeColorTable(0x1050fd8cu, zeroBits, oneBits, halfBits);
    writeVec3Bits(0x1050febcu, defaultScalarB);

    constexpr std::array<u32, 4> kListA = {0u, 1u, 4u, 14u};
    for (u32 i = 0u; i < kListA.size(); ++i) {
        writeGlobalU32(0x1050fec8u + i * 4u, kListA[i]);
    }
    writeGlobalU32(0x1050fd48u, 4u);
    writeGlobalU32(0x1050fd4cu, 0x1050fec8u);

    constexpr std::array<u32, 5> kListB = {0u, 1u, 4u, 8u, 14u};
    for (u32 i = 0u; i < kListB.size(); ++i) {
        writeGlobalU32(0x1050fed8u + i * 4u, kListB[i]);
    }
    writeGlobalU32(0x1050fd50u, 5u);
    writeGlobalU32(0x1050fd54u, 0x1050fed8u);

    initCommonEnumDescs(kEnumStringsB, kFnSafeStringElemCtorB);
#endif
}
BOTW_EXPORT(0x02c0c7b0, &initActStatic02c0c7b0);

void initActStatic02c3173c() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch07;
    const u32 defaultScalarA = readGlobalU32(0x101c2d28u);
    const u32 defaultScalarB = readGlobalU32(0x101c2d2cu);

    writeGlobalU32(0x10512618u, 0u);
    writeGlobalU32(0x1051262cu, defaultScalarA);
    writeGlobalU32(0x10512630u, defaultScalarB);
    writeGlobalU32(0x10512634u, kDefaultFlagWord);
    writeGlobalU8(0x10512638u, 0u);
    writeGlobalU8(0x10512639u, kDefaultTagByte);

    const u64 timeVal = botw::abi::call<u64>(kFnOSGetTime);
    writeGlobalU64(0x10512608u, timeVal);
    writeGlobalU32(0x10512610u, 0u);
    writeGlobalU32(0x10512614u, 0u);
    for (u32 addr = 0x1051261cu; addr <= 0x10512628u; addr += 4u) {
        writeGlobalU32(addr, 0u);
    }

    const u32 zeroBits = readGlobalU32(0x101c1dc8u);
    const u32 oneBits = readGlobalU32(0x101c1e60u);
    const u32 halfBits = readGlobalU32(0x101c1e54u);
    writeColorTable(0x1051263cu, zeroBits, oneBits, halfBits);
    writeVec3Bits(0x1051276cu, defaultScalarB);

    u8 nullChar = 0u;
    initGlobalFixedSafeString(0x105129b0u, 256u, 0x101c14c4u, 0x10463e10u, nullChar, true);
    initGlobalFixedSafeString(0x10512abcu, 255u, 0x101c16d4u, 0x10463e1cu, nullChar, false);
    initGlobalFixedSafeString(0x10512bc8u, 255u, 0x101c16d4u, 0x10463e28u, nullChar, false);
    writeGlobalU8(0x10512cd4u, 0u);

    u32 counter = 0u;
    if (readGlobalU32(0x10486770u) != 0u) {
        counter = readGlobalU32(0x10490b54u);
    } else {
        writeGlobalU32(0x10486770u, 1u);
    }

    for (u32 idx = 0u; idx < kGroupEntryNameAddrsC.size(); ++idx) {
        counter += 1u;
        const u32 entryAddr = 0x10512794u + idx * 0x30u;
        writeGlobalU32(entryAddr + 0x00u, counter);
        writeGlobalU32(entryAddr + 0x04u, kGroupEntryNameAddrsC[idx]);
        writeGlobalU32(entryAddr + 0x08u, 0x101c1a08u);
        for (u32 sub = 0u; sub < 4u; ++sub) {
            writeGlobalU32(entryAddr + 0x0cu + sub * 8u, 12u + idx * 4u + sub);
            writeGlobalU32(entryAddr + 0x10u + sub * 8u, 0u);
        }
        writeGlobalU32(entryAddr + 0x2cu, 0x1055890cu);
    }
    writeGlobalU32(0x10490b54u, counter);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> slotName;
    (*slotName.ptr())[0] = 0x101c2d30u;
    (*slotName.ptr())[1] = kVtableSafeString;
    callVoid(kFnInitActorSlot, 0x105128b8u, slotName.ptr(), 0u);
    callVoid(kFnRecordDestruction, 0x10463e34u);

    initCommonEnumDescs(kEnumStringsC, kFnSafeStringElemCtorC);
    for (u32 i = 0u; i < kExtraEnumDescLayoutsC.size(); ++i) {
        initSimpleEnumDesc(kExtraEnumDescLayoutsC[i], kExtraEnumStringsC[i],
                           kFnSafeStringElemCtorC);
    }
#endif
}
BOTW_EXPORT(0x02c3173c, &initActStatic02c3173c);

void initActStatic02c356c8() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch07;
    const u32 defaultScalarA = readGlobalU32(0x101c3624u);
    const u32 defaultScalarB = readGlobalU32(0x101c3628u);

    writeGlobalU32(0x10512cfcu, defaultScalarA);
    writeGlobalU32(0x10512d00u, defaultScalarB);
    writeGlobalU32(0x10512d04u, kDefaultFlagWord);

    const u64 timeVal = botw::abi::call<u64>(kFnOSGetTime);
    writeGlobalU64(0x10512ce8u, timeVal);
    writeGlobalU32(0x10512cf0u, 0u);
    writeGlobalU32(0x10512cf4u, 0u);
    writeGlobalU32(0x10512cf8u, 0u);
    writeGlobalU8(0x10512d08u, 0u);
    writeGlobalU8(0x10512d09u, kDefaultTagByte);

    const u32 zeroBits = readGlobalU32(0x101c362cu);
    const u32 oneBits = readGlobalU32(0x101c3630u);
    const u32 halfBits = readGlobalU32(0x101c3634u);
    writeColorTable(0x10512d0cu, zeroBits, oneBits, halfBits);
    writeVec3Bits(0x10512e3cu, defaultScalarB);

    initCommonEnumDescs(kEnumStringsD, kFnSafeStringElemCtorD);
#endif
}
BOTW_EXPORT(0x02c356c8, &initActStatic02c356c8);

} // namespace uking
