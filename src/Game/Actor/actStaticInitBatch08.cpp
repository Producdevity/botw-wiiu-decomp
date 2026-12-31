#include <array>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch08 {

constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnInitSafeStringArray = 0x0420cbd8u;
constexpr u32 kFnRegisterDestruction = 0x0420ce6cu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;

constexpr u32 kFnSafeStringElemCtorA = 0x02c59f4cu;
constexpr u32 kFnSafeStringElemCtorB = 0x02c5cac4u;
constexpr u32 kFnSafeStringElemCtorC = 0x02cbe330u;
constexpr u32 kFnSafeStringElemCtorD = 0x02ced568u;

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kDefaultFlagWord = 0x008004efu;
constexpr u8 kDefaultTagByte = 0xfeu;

// 0 = zero, 1 = one, 2 = half across 19 RGBA sead::Color4f constants.
constexpr std::array<u8, 76> kColorTableChannelKinds = {
    0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
    1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
    0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
    0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
};

struct SafeStringLayout {
    botw::be<u32> stringTop;
    botw::be<u32> vtbl;
};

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

constexpr std::array<SimpleEnumDescLayout, 2> kEnumDescLayoutsExtraB = {{
    {0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u},
    {0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsA = {{
    {0x101c721cu, 0x101c7248u},
    {0x101c72c4u, 0x101c7254u},
    {0x101c7184u, 0x101c71acu},
    {0x101c7260u, 0x101c7058u},
    {0x101c71bcu, 0x101c71e4u},
    {0x101c71f0u, 0x101c70acu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsB = {{
    {0x101c76d0u, 0x101c76fcu},
    {0x101c77acu, 0x101c7708u},
    {0x101c7714u, 0x101c773cu},
    {0x101c7840u, 0x101c76b8u},
    {0x101c774cu, 0x101c7774u},
    {0x101c7780u, 0x101c76c4u},
}};

constexpr std::array<EnumDescStrings, 2> kEnumStringsExtraB = {{
    {0x101c7670u, 0x101c7580u},
    {0x101c78a4u, 0x101c76a8u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsC = {{
    {0x101d5608u, 0x101d5634u},
    {0x101d56b0u, 0x101d5640u},
    {0x101d5570u, 0x101d5598u},
    {0x101d564cu, 0x101d5558u},
    {0x101d55a8u, 0x101d55d0u},
    {0x101d55dcu, 0x101d5564u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStringsD = {{
    {0x101db860u, 0x101db88cu},
    {0x101db908u, 0x101db898u},
    {0x101db7c8u, 0x101db7f0u},
    {0x101db8a4u, 0x101db7b0u},
    {0x101db800u, 0x101db828u},
    {0x101db834u, 0x101db7bcu},
}};

template <typename... Args> inline void callVoid(u32 fnAddr, Args... args) {
    botw::abi::call<void>(fnAddr, args...);
}

inline u32 readGlobalU32(u32 guestAddr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(guestAddr));
}

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(guestAddr) = value;
}

inline void writeGlobalU8(u32 guestAddr, u8 value) { *botw::guest_to_host<u8>(guestAddr) = value; }

inline u32 calcCStringLen(u32 guestStrAddr) {
    const u8* p = botw::guest_to_host<u8>(guestStrAddr);
    u32 len = 0u;
    while (p[len] != 0u)
        ++len;
    return len;
}

inline void writeColorTable(u32 tableAddr, u32 zeroBits, u32 oneBits, u32 halfBits) {
    const std::array<u32, 3> channelBits = {zeroBits, oneBits, halfBits};
    for (u32 i = 0u; i < kColorTableChannelKinds.size(); ++i)
        writeGlobalU32(tableAddr + i * 4u, channelBits[kColorTableChannelKinds[i]]);
}

inline void initSimpleEnumDesc(const SimpleEnumDescLayout& layout, const EnumDescStrings& strings,
                               u32 elemCtorAddr) {
    if (readGlobalU32(layout.guardAddr) != 0u)
        return;

    writeGlobalU32(layout.guardAddr, 1u);
    for (u32 off = 0u; off < 16u; off += 4u)
        writeGlobalU32(layout.descAddr + off, 0u);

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

inline void initSharedEnumDescs(const std::array<EnumDescStrings, 6>& strings, u32 elemCtorAddr) {
    for (u32 i = 0u; i < kEnumDescLayoutsA.size(); ++i)
        initSimpleEnumDesc(kEnumDescLayoutsA[i], strings[i], elemCtorAddr);

    if (readGlobalU32(0x104869ccu) == 0u) {
        constexpr u32 kDescAddr = 0x10499d24u;
        constexpr u32 kValArrayAddr = 0x104869d4u;
        constexpr u32 kStrArrayAddr = 0x104869f4u;
        constexpr u32 kStrCount = 7u;

        writeGlobalU32(0x104869ccu, 1u);
        for (u32 off = 0u; off < 24u; off += 4u)
            writeGlobalU32(kDescAddr + off, 0u);

        if (readGlobalU32(0x104869d0u) == 0u) {
            writeGlobalU32(0x104869d0u, 1u);
            constexpr std::array<u32, 7> kEnumValues = {0u, 1u, 2u, 3u, 0u, 1u, 2u};
            for (u32 i = 0u; i < kEnumValues.size(); ++i)
                writeGlobalU32(kValArrayAddr + i * 4u, kEnumValues[i]);
        }

        if (readGlobalU32(0x104869f0u) == 0u) {
            writeGlobalU32(0x104869f0u, 1u);
            callVoid(kFnInitSafeStringArray, kStrArrayAddr, kStrCount, 8u, elemCtorAddr);
        }

        const u32 strArrayEnd = kStrArrayAddr + kStrCount * 8u;
        botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg;
        (*rangeArg.ptr())[0] = kStrArrayAddr;
        (*rangeArg.ptr())[1] = strArrayEnd;

        botw::GuestLocal<std::array<botw::be<u32>, 2>> sliceArg;
        (*sliceArg.ptr())[0] = strings[3].parseStrAddr;
        (*sliceArg.ptr())[1] = calcCStringLen(strings[3].parseStrAddr);

        callVoid(kFnParseEnumNames, rangeArg.ptr(), sliceArg.ptr());

        const u32 nameLen = calcCStringLen(strings[3].nameStrAddr);
        writeGlobalU32(kDescAddr + 0u, strings[3].nameStrAddr);
        writeGlobalU32(kDescAddr + 4u, nameLen);
        writeGlobalU32(kDescAddr + 8u, kStrArrayAddr);
        writeGlobalU32(kDescAddr + 12u, strArrayEnd);
        writeGlobalU32(kDescAddr + 16u, kValArrayAddr);
        writeGlobalU32(kDescAddr + 20u, kValArrayAddr + 28u);
    }

    for (u32 i = 0u; i < kEnumDescLayoutsB.size(); ++i)
        initSimpleEnumDesc(kEnumDescLayoutsB[i], strings[i + 4u], elemCtorAddr);
}

} // namespace detail_actStaticInitBatch08
#endif

void initStaticActorBatch08UnitA() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch08;

    const u32 zeroBits = readGlobalU32(0x101c7358u);
    const u32 oneBits = readGlobalU32(0x101c738cu);
    const u32 halfBits = readGlobalU32(0x101c7390u);
    const u32 aux0Bits = readGlobalU32(0x101c7384u);
    const u32 aux1Bits = readGlobalU32(0x101c7388u);

    writeGlobalU32(0x10513880u, 0u);
    writeGlobalU32(0x10513884u, aux0Bits);
    writeGlobalU32(0x10513888u, aux1Bits);
    writeGlobalU32(0x1051388cu, kDefaultFlagWord);
    writeGlobalU8(0x10513890u, 0u);
    writeGlobalU8(0x10513891u, kDefaultTagByte);

    writeColorTable(0x10513894u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x105139c4u, aux1Bits);
    writeGlobalU32(0x105139c8u, aux1Bits);
    writeGlobalU32(0x105139ccu, aux1Bits);

    initSharedEnumDescs(kEnumStringsA, kFnSafeStringElemCtorA);
#endif
}

void initStaticActorBatch08UnitB() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch08;

    const u32 aux0Bits = readGlobalU32(0x101c7914u);
    const u32 aux1Bits = readGlobalU32(0x101c7918u);
    const u32 zeroBits = readGlobalU32(0x101c791cu);
    const u32 oneBits = readGlobalU32(0x101c7920u);
    const u32 halfBits = readGlobalU32(0x101c7924u);

    writeGlobalU32(0x105139d4u, 0u);
    writeGlobalU32(0x105139d8u, aux0Bits);
    writeGlobalU32(0x105139dcu, aux1Bits);
    writeGlobalU32(0x105139e0u, kDefaultFlagWord);

    writeColorTable(0x105139e4u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10513b40u, aux1Bits);
    writeGlobalU32(0x10513b44u, aux1Bits);
    writeGlobalU32(0x10513b48u, aux1Bits);

    constexpr u32 kAddrFixedStr = 0x10513b14u;
    botw::GuestLocal<SafeStringLayout> srcStr;
    srcStr->stringTop = 0x101c7928u;
    srcStr->vtbl = kVtblSafeString;

    writeGlobalU32(kAddrFixedStr + 0u, kAddrFixedStr + 12u);
    writeGlobalU32(kAddrFixedStr + 4u, kVtblBufferedSafeString);
    writeGlobalU32(kAddrFixedStr + 8u, 32u);
    callVoid(kFnAssureTermination, kAddrFixedStr);

    writeGlobalU32(kAddrFixedStr + 4u, 0x101c7598u);
    const u32 dstBuf = readGlobalU32(kAddrFixedStr + 0u);
    callVoid(readGlobalU32(static_cast<u32>(srcStr->vtbl) + 28u), srcStr.ptr());
    const u32 srcPtr = static_cast<u32>(srcStr->stringTop);

    if (dstBuf != srcPtr) {
        callVoid(readGlobalU32(static_cast<u32>(srcStr->vtbl) + 28u), srcStr.ptr());
        const u32 scanPtr = static_cast<u32>(srcStr->stringTop);
        const u8 termChar = *botw::guest_to_host<u8>(kAddrNullChar);
        const u8* scan = botw::guest_to_host<u8>(scanPtr);

        s32 copyLen = 0;
        while (scan[copyLen] != termChar) {
            ++copyLen;
            if (copyLen > 0x80000) {
                copyLen = 0;
                break;
            }
        }

        const s32 bufSize = static_cast<s32>(readGlobalU32(kAddrFixedStr + 8u));
        if (copyLen >= bufSize)
            copyLen = static_cast<s32>(static_cast<u32>(bufSize) - 1u);

        callVoid(kFnOSBlockMove, dstBuf, srcPtr, static_cast<u32>(copyLen), 0u);
        writeGlobalU8(dstBuf + static_cast<u32>(copyLen), termChar);
    }

    writeGlobalU32(kAddrFixedStr + 4u, 0x101c75c8u);
    callVoid(kFnRegisterDestruction, 0x10463ef8u);

    initSharedEnumDescs(kEnumStringsB, kFnSafeStringElemCtorB);
    for (u32 i = 0u; i < kEnumDescLayoutsExtraB.size(); ++i)
        initSimpleEnumDesc(kEnumDescLayoutsExtraB[i], kEnumStringsExtraB[i],
                           kFnSafeStringElemCtorB);
#endif
}

void initStaticActorBatch08UnitC() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch08;

    const u32 zeroBits = readGlobalU32(0x101d5754u);
    const u32 aux0Bits = readGlobalU32(0x101d5814u);
    const u32 aux1Bits = readGlobalU32(0x101d5818u);
    const u32 oneBits = readGlobalU32(0x101d581cu);
    const u32 halfBits = readGlobalU32(0x101d5820u);

    writeGlobalU32(0x1051c494u, 0x101d5824u);
    writeGlobalU32(0x1051c498u, kVtblSafeString);
    writeGlobalU32(0x1051c49cu, 0u);
    writeGlobalU32(0x1051c4a0u, aux0Bits);
    writeGlobalU32(0x1051c4a4u, aux1Bits);
    writeGlobalU32(0x1051c4a8u, kDefaultFlagWord);
    writeGlobalU8(0x1051c4acu, 0u);
    writeGlobalU8(0x1051c4adu, kDefaultTagByte);

    writeColorTable(0x1051c4b0u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1051c5e0u, aux1Bits);
    writeGlobalU32(0x1051c5e4u, aux1Bits);
    writeGlobalU32(0x1051c5e8u, aux1Bits);

    initSharedEnumDescs(kEnumStringsC, kFnSafeStringElemCtorC);
#endif
}

void initStaticActorBatch08UnitD() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch08;

    const u32 oneBits = readGlobalU32(0x101db99cu);
    const u32 zeroBits = readGlobalU32(0x101db9a0u);
    const u32 halfBits = readGlobalU32(0x101db9a4u);
    const u32 aux0Bits = readGlobalU32(0x101db9d0u);
    const u32 aux1Bits = readGlobalU32(0x101db9d4u);
    const u32 aux2Bits = readGlobalU32(0x101db9d8u);
    const u32 aux3Bits = readGlobalU32(0x101db9dcu);

    writeGlobalU32(0x105204bcu, 0u);
    writeGlobalU32(0x105204c0u, aux0Bits);
    writeGlobalU32(0x105204c4u, aux1Bits);
    writeGlobalU32(0x105204c8u, kDefaultFlagWord);
    writeGlobalU8(0x105204ccu, 0u);
    writeGlobalU8(0x105204cdu, kDefaultTagByte);

    writeColorTable(0x105204d0u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10520600u, zeroBits);
    writeGlobalU32(0x10520604u, aux2Bits);
    writeGlobalU32(0x10520608u, aux3Bits);
    writeGlobalU32(0x1052060cu, aux1Bits);
    writeGlobalU32(0x10520610u, aux1Bits);
    writeGlobalU32(0x10520614u, aux1Bits);

    initSharedEnumDescs(kEnumStringsD, kFnSafeStringElemCtorD);
#endif
}

BOTW_EXPORT(0x02c591f4, &initStaticActorBatch08UnitA);
BOTW_EXPORT(0x02c5bb88, &initStaticActorBatch08UnitB);
BOTW_EXPORT(0x02cbd3c0, &initStaticActorBatch08UnitC);
BOTW_EXPORT(0x02cec9c4, &initStaticActorBatch08UnitD);

} // namespace uking
