#pragma once

#include <array>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking::actor_init {
#if BOTW_GUEST_LAYOUT
constexpr u32 kFnInitSafeStringArrayCommon = 0x0200c00cu;
constexpr u32 kFnInitSafeStringArrayAlt = 0x0420cbd8u;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;

constexpr u32 kDefaultFlagWord = 0x008004efu;
constexpr u8 kDefaultTagByte = 0xfeu;

// 0 = zero, 1 = one, 2 = half across 19 RGBA sead::Color4f constants.
constexpr std::array<u8, 76> kColorTableChannelKinds = {
    0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u,
    1u, 1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u,
    0u, 2u, 0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u,
    0u, 1u, 1u, 1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u,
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
                               u32 arrayCtorAddr, u32 elemCtorAddr) {
    if (readGlobalU32(layout.guardAddr) != 0u)
        return;

    writeGlobalU32(layout.guardAddr, 1u);
    for (u32 off = 0u; off < 16u; off += 4u)
        writeGlobalU32(layout.descAddr + off, 0u);

    if (readGlobalU32(layout.arrayGuardAddr) == 0u) {
        writeGlobalU32(layout.arrayGuardAddr, 1u);
        callVoid(arrayCtorAddr, layout.arrayAddr, layout.count, 8u, elemCtorAddr);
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

inline void initSharedEnumDescs(const std::array<EnumDescStrings, 6>& strings, u32 arrayCtorAddr,
                                u32 elemCtorAddr, bool reverseLastPair = false) {
    for (u32 i = 0u; i < kEnumDescLayoutsA.size(); ++i)
        initSimpleEnumDesc(kEnumDescLayoutsA[i], strings[i], arrayCtorAddr, elemCtorAddr);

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
            callVoid(arrayCtorAddr, kStrArrayAddr, kStrCount, 8u, elemCtorAddr);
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
        initSimpleEnumDesc(kEnumDescLayoutsB[reverseLastPair ? 1u - i : i], strings[i + 4u],
                           arrayCtorAddr, elemCtorAddr);
}

#endif
} // namespace uking::actor_init
