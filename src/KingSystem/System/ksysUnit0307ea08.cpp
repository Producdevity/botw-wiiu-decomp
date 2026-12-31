#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstring>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_ksysUnit0307ea08 {

constexpr u32 kFnResolveFormatMode = 0x0307a970u;
constexpr u32 kFnGetClockHour = 0x0307bfa0u;
constexpr u32 kFnGetClockMinute = 0x0307bfdcu;
constexpr u32 kFnFormatStr128 = 0x0307f8e4u;
constexpr u32 kFnSafeStringElemCtor = 0x03080184u;
constexpr u32 kFnGetClockFormatMode = 0x030adcf0u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSGetTime = 0x040050a8u;
constexpr u32 kFnInitSafeStringArray = 0x0420cbd8u;
constexpr u32 kFnRegisterDestruction = 0x0420ce6cu;

constexpr u32 kVtblFixedSafeString32Base = 0x1025cac8u;
constexpr u32 kVtblFixedSafeString32 = 0x1025caf8u;

constexpr u32 kAddrLabelCase2 = 0x1025d138u;
constexpr u32 kAddrLabelCase0Alt = 0x1025d148u;
constexpr u32 kAddrLabelCase1Alt = 0x1025d15cu;
constexpr u32 kAddrLabelCase3 = 0x1025d170u;
constexpr u32 kAddrLabelCase0 = 0x1025d180u;
constexpr u32 kAddrLabelCase1 = 0x1025d194u;
constexpr u32 kAddrLabelCase3Alt = 0x1025d1a8u;
constexpr u32 kAddrLabelCase4 = 0x1025d1bcu;
constexpr u32 kAddrLabelCase5 = 0x1025d1ccu;
constexpr u32 kAddrLabelCase7 = 0x1025d1d8u;
constexpr u32 kAddrLabelCase6 = 0x1025d1e8u;

constexpr u32 kAddrMeridiemAm = 0x1025d238u;
constexpr u32 kAddrMeridiemPm = 0x1025d23bu;
constexpr u32 kAddrFmtClock24 = 0x1025d240u;
constexpr u32 kAddrFmtClockSuffix = 0x1025d24cu;
constexpr u32 kAddrFmtClockPrefix = 0x1025d25cu;

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kAddrFormatCapMgr = 0x1046cd60u;

constexpr u32 kAddrConstZeroF = 0x1025cf84u;
constexpr u32 kAddrConstOneF = 0x1025d394u;
constexpr u32 kAddrConstHalfF = 0x1025d398u;
constexpr u32 kAddrConstAuxA = 0x1025d3b4u;
constexpr u32 kAddrConstAuxB = 0x1025d3b8u;

constexpr u32 kAddrStaticTableADtor = 0x1046c3e0u;
constexpr u32 kAddrStaticTableBDtor = 0x1046c3ecu;
constexpr u32 kAddrStaticTableB = 0x1046c3f8u;
constexpr u32 kAddrStaticTableA = 0x105490d4u;

struct SafeStringLayout {
    botw::be<u32> stringTop;
    botw::be<u32> vtbl;
};

template <u32 N> struct FixedSafeStringLayout {
    botw::be<u32> stringTop;
    botw::be<u32> vtbl;
    botw::be<s32> bufferSize;
    u8 buffer[N];
};

struct SimpleEnumDescInit {
    u32 guardAddr;
    u32 descAddr;
    u32 subGuardAddr;
    u32 arrayAddr;
    u32 count;
    u32 parseStrAddr;
    u32 nameStrAddr;
};

constexpr std::array<u32, 28> kStaticTableAStrings = {
    0x1025d468u, 0x1025d3c0u, 0x1025d418u, 0x1025d480u, 0x1025d4fcu, 0x1025d510u, 0x1025d520u,
    0x1025d534u, 0x1025d3d0u, 0x1025d490u, 0x1025d49cu, 0x1025d3e0u, 0x1025d4b4u, 0x1025d3f0u,
    0x1025d4ccu, 0x1025d42cu, 0x1025d540u, 0x1025d558u, 0x1025d3bcu, 0x1025d3bcu, 0x1025d540u,
    0x1025d568u, 0x1025d540u, 0x1025d57cu, 0x1025d590u, 0x1025d5a8u, 0x1025d5b8u, 0x1025d5d0u,
};

constexpr std::array<std::pair<u32, u32>, 5> kStaticTableBStrings = {{
    {0x1025d400u, 0x1025d4e8u},
    {0x1025d400u, 0x1025d440u},
    {0x1025d400u, 0x1025d454u},
    {0x1025d5e0u, 0x1025d5f8u},
    {0x1025d60cu, 0x1025d628u},
}};

// Channel index per color component: 0 = zero, 1 = one, 2 = half.
constexpr std::array<u8, 76> kColorTableChannelKinds = {
    0, 0, 0, 1, 0, 0, 0, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0,
    0, 1, 1, 0, 0, 2, 0, 1, 0, 1, 0, 1, 0, 2, 0, 0, 1, 1, 0, 0, 1, 2, 1, 1, 0, 1,
    1, 1, 0, 2, 1, 0, 1, 1, 1, 0, 1, 2, 0, 1, 1, 1, 0, 1, 1, 2, 0, 0, 0, 0,
};

constexpr std::array<SimpleEnumDescInit, 3> kEnumDescBatchA = {{
    {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x1025ce08u, 0x1025ce34u},
    {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x1025ceb0u, 0x1025ce40u},
    {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x1025cd70u, 0x1025cd98u},
}};

constexpr std::array<SimpleEnumDescInit, 2> kEnumDescBatchB = {{
    {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x1025cda8u, 0x1025cdd0u},
    {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x1025cddcu, 0x1025cd34u},
}};

inline u32 readBeU32(const u8* ptr) {
    botw::be<u32> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline void writeBeU32(u8* ptr, u32 value) {
    botw::be<u32> val = value;
    std::memcpy(ptr, &val, sizeof(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 readGlobalU32(u32 addr) { return readBeU32(botw::guest_to_host<const u8>(addr)); }

inline void writeGlobalU32(u32 addr, u32 value) {
    writeBeU32(botw::guest_to_host<u8>(addr), value);
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

inline void callSafeStrVtbl28(u8* strObj) {
    const u32 vtbl = readBeU32(strObj + 4);
    callVoid(readGlobalU32(vtbl + 28u), strObj);
}

inline void copySafeStrToBuffered(u8* dstBufStr, u8* srcStr) {
    const u32 dstAddr = readBeU32(dstBufStr + 0);
    callSafeStrVtbl28(srcStr);
    const u32 srcAddr = readBeU32(srcStr + 0);
    if (dstAddr == srcAddr)
        return;
    callSafeStrVtbl28(srcStr);
    const u8 nullCh = readGlobalU8(kAddrNullChar);
    const u8* cursor = botw::guest_to_host<const u8>(readBeU32(srcStr + 0));
    s32 len = 0;
    if (*cursor != nullCh) {
        for (;;) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++cursor;
            if (*cursor == nullCh)
                break;
        }
    }
    const s32 cap = static_cast<s32>(readBeU32(dstBufStr + 8));
    u32 copyLen = static_cast<u32>(len);
    if (len >= cap)
        copyLen = static_cast<u32>(cap) - 1u;
    callVoid(kFnOSBlockMove, dstAddr, srcAddr, copyLen, 0u);
    writeGlobalU8(dstAddr + copyLen, nullCh);
}

inline void copyLiteralToBuffered(u8* dstBufStr, u32 literalAddr) {
    botw::GuestLocal<SafeStringLayout> literalStr;
    literalStr->stringTop = literalAddr;
    literalStr->vtbl = kVtblSafeString;
    copySafeStrToBuffered(dstBufStr, reinterpret_cast<u8*>(literalStr.ptr()));
}

inline u32 calcCStringLen(u32 strAddr) {
    const u8* cursor = botw::guest_to_host<const u8>(strAddr);
    u32 len = 0u;
    while (cursor[len] != 0u)
        ++len;
    return len;
}

inline void initSimpleEnumDesc(const SimpleEnumDescInit& init) {
    if (readGlobalU32(init.guardAddr) != 0u)
        return;
    writeGlobalU32(init.descAddr + 0u, 0u);
    writeGlobalU32(init.descAddr + 4u, 0u);
    writeGlobalU32(init.descAddr + 8u, 0u);
    writeGlobalU32(init.descAddr + 12u, 0u);
    writeGlobalU32(init.guardAddr, 1u);

    if (readGlobalU32(init.subGuardAddr) == 0u) {
        writeGlobalU32(init.subGuardAddr, 1u);
        callVoid(kFnInitSafeStringArray, init.arrayAddr, init.count, 8u, kFnSafeStringElemCtor);
    }

    const u32 arrayEnd = init.arrayAddr + init.count * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg;
    (*rangeArg.ptr())[0] = init.arrayAddr;
    (*rangeArg.ptr())[1] = arrayEnd;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> sliceArg;
    (*sliceArg.ptr())[0] = init.parseStrAddr;
    (*sliceArg.ptr())[1] = calcCStringLen(init.parseStrAddr);

    callVoid(kFnParseEnumNames, rangeArg.ptr(), sliceArg.ptr());

    const u32 nameLen = calcCStringLen(init.nameStrAddr);
    writeGlobalU32(init.descAddr + 0u, init.nameStrAddr);
    writeGlobalU32(init.descAddr + 4u, nameLen);
    writeGlobalU32(init.descAddr + 8u, init.arrayAddr);
    writeGlobalU32(init.descAddr + 12u, arrayEnd);
}

} // namespace detail_ksysUnit0307ea08

#endif

bool getFormatLabel(s32 type, s32 subType, u8* outBufStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0307ea08;

    s32 mode = subType;
    if (subType == -1)
        mode = callS32(kFnResolveFormatMode, type);
    if (static_cast<u32>(type) > 7u)
        return false;

    u32 labelAddr = 0u;
    switch (type) {
    case 0:
        labelAddr = (mode == 0) ? kAddrLabelCase0 : kAddrLabelCase0Alt;
        break;
    case 1:
        labelAddr = (mode == 0) ? kAddrLabelCase1 : kAddrLabelCase1Alt;
        break;
    case 2:
        if (mode == 1)
            return false;
        labelAddr = kAddrLabelCase2;
        break;
    case 3:
        labelAddr = (mode == 0) ? kAddrLabelCase3 : kAddrLabelCase3Alt;
        break;
    case 4:
        if (mode == 1)
            return false;
        labelAddr = kAddrLabelCase4;
        break;
    case 5:
        if (mode == 1)
            return false;
        labelAddr = kAddrLabelCase5;
        break;
    case 6: {
        if (mode == 1)
            return false;
        const u32 capMgr = readGlobalU32(kAddrFormatCapMgr);
        if ((readGlobalU32(capMgr + 120u) >> 8u) < 3u)
            return false;
        labelAddr = kAddrLabelCase6;
        break;
    }
    case 7:
        if (mode == 1)
            return false;
        labelAddr = kAddrLabelCase7;
        break;
    default:
        return false;
    }

    copyLiteralToBuffered(outBufStr, labelAddr);
    return true;
#else
    (void)type;
    (void)subType;
    (void)outBufStr;
    return false;
#endif
}

void formatGameClock(u8* outBufStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0307ea08;

    s32 hour = callS32(kFnGetClockHour);
    const s32 minute = callS32(kFnGetClockMinute);
    const s32 rem = minute % 10;
    s32 roundedMinute = minute - rem;
    if (rem >= 5)
        roundedMinute += 5;

    const s32 formatMode = callS32(kFnGetClockFormatMode);
    if (formatMode != 0 && formatMode != 1) {
        botw::GuestLocal<FixedSafeStringLayout<128>> formatted;
        callVoid(kFnFormatStr128, formatted.ptr(), kAddrFmtClock24, hour, roundedMinute);
        copySafeStrToBuffered(outBufStr, reinterpret_cast<u8*>(formatted.ptr()));
        return;
    }

    botw::GuestLocal<FixedSafeStringLayout<32>> meridiem;
    meridiem->stringTop = botw::host_to_guest(meridiem->buffer);
    meridiem->vtbl = kVtblBufferedSafeString;
    meridiem->bufferSize = 32;
    callVoid(kFnAssureTermination, meridiem.ptr());
    meridiem->vtbl = kVtblFixedSafeString32Base;
    copyLiteralToBuffered(reinterpret_cast<u8*>(meridiem.ptr()), kAddrMeridiemAm);
    meridiem->vtbl = kVtblFixedSafeString32;

    if (hour == 0) {
        copyLiteralToBuffered(reinterpret_cast<u8*>(meridiem.ptr()), kAddrMeridiemAm);
        hour = 12;
    } else if (hour < 12) {
        copyLiteralToBuffered(reinterpret_cast<u8*>(meridiem.ptr()), kAddrMeridiemAm);
    } else if (hour > 12) {
        copyLiteralToBuffered(reinterpret_cast<u8*>(meridiem.ptr()), kAddrMeridiemPm);
        hour -= 12;
    } else {
        copyLiteralToBuffered(reinterpret_cast<u8*>(meridiem.ptr()), kAddrMeridiemPm);
        hour = 12;
    }
    callSafeStrVtbl28(reinterpret_cast<u8*>(meridiem.ptr()));

    botw::GuestLocal<FixedSafeStringLayout<128>> formatted;
    if (formatMode == 1) {
        callVoid(kFnFormatStr128, formatted.ptr(), kAddrFmtClockSuffix, hour, roundedMinute,
                 static_cast<u32>(meridiem->stringTop));
    } else {
        callVoid(kFnFormatStr128, formatted.ptr(), kAddrFmtClockPrefix,
                 static_cast<u32>(meridiem->stringTop), hour, roundedMinute);
    }
    copySafeStrToBuffered(outBufStr, reinterpret_cast<u8*>(formatted.ptr()));
#else
    (void)outBufStr;
#endif
}

void initStaticSystemData() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0307ea08;

    const u32 zeroBits = readGlobalU32(kAddrConstZeroF);
    const u32 oneBits = readGlobalU32(kAddrConstOneF);
    const u32 halfBits = readGlobalU32(kAddrConstHalfF);
    const u32 auxABits = readGlobalU32(kAddrConstAuxA);
    const u32 auxBBits = readGlobalU32(kAddrConstAuxB);
    const std::array<u32, 3> channelBits = {zeroBits, oneBits, halfBits};

    writeGlobalU32(0x10548f80u, 0u);
    writeGlobalU32(0x10548f88u, auxABits);
    writeGlobalU32(0x10548f8cu, auxBBits);
    writeGlobalU32(0x10548f90u, 0x008004efu);

    for (u32 i = 0u; i < kColorTableChannelKinds.size(); ++i)
        writeGlobalU32(0x10548f98u + i * 4u, channelBits[kColorTableChannelKinds[i]]);

    writeGlobalU32(0x105490c8u, auxBBits);
    writeGlobalU32(0x105490ccu, auxBBits);
    writeGlobalU32(0x105490d0u, auxBBits);

    const u64 timeTicks = botw::abi::call<u64>(kFnOSGetTime);
    writeGlobalU32(0x10548f70u, static_cast<u32>(timeTicks >> 32));
    writeGlobalU32(0x10548f74u, static_cast<u32>(timeTicks & 0xffffffffu));
    writeGlobalU32(0x10548f78u, 0u);
    writeGlobalU32(0x10548f7cu, 0u);
    writeGlobalU32(0x10548f68u, auxBBits);
    writeGlobalU32(0x10548f6cu, auxBBits);
    writeGlobalU32(0x10548f84u, auxBBits);
    writeGlobalU8(0x10548f94u, 0u);
    writeGlobalU8(0x10548f95u, 0xfeu);

    for (u32 i = 0u; i < kStaticTableAStrings.size(); ++i) {
        writeGlobalU32(kAddrStaticTableA + i * 8u, kStaticTableAStrings[i]);
        writeGlobalU32(kAddrStaticTableA + i * 8u + 4u, kVtblSafeString);
    }
    callVoid(kFnRegisterDestruction, kAddrStaticTableADtor);

    writeGlobalU32(0x10548f58u, 14u);
    writeGlobalU32(0x10548f5cu, kAddrStaticTableA);

    for (u32 i = 0u; i < kStaticTableBStrings.size(); ++i) {
        const u32 entryBase = kAddrStaticTableB + i * 24u;
        writeGlobalU32(entryBase + 8u, kStaticTableBStrings[i].first);
        writeGlobalU32(entryBase + 12u, kVtblSafeString);
        writeGlobalU32(entryBase + 16u, kStaticTableBStrings[i].second);
        writeGlobalU32(entryBase + 20u, kVtblSafeString);
    }
    callVoid(kFnRegisterDestruction, kAddrStaticTableBDtor);

    writeGlobalU32(0x105491b4u, 0u);
    writeGlobalU32(0x105491b8u, 0u);
    writeGlobalU32(0x10548f60u, 5u);
    writeGlobalU32(0x10548f64u, kAddrStaticTableB);

    for (const auto& init : kEnumDescBatchA)
        initSimpleEnumDesc(init);

    if (readGlobalU32(0x104869ccu) == 0u) {
        constexpr u32 kDescAddr = 0x10499d24u;
        constexpr u32 kValArrayAddr = 0x104869d4u;
        constexpr u32 kStrArrayAddr = 0x104869f4u;
        constexpr u32 kStrCount = 7u;
        constexpr u32 kParseStrAddr = 0x1025ce4cu;
        constexpr u32 kNameStrAddr = 0x1025cd28u;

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
            callVoid(kFnInitSafeStringArray, kStrArrayAddr, kStrCount, 8u, kFnSafeStringElemCtor);
        }

        const u32 strArrayEnd = kStrArrayAddr + kStrCount * 8u;
        botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg;
        (*rangeArg.ptr())[0] = kStrArrayAddr;
        (*rangeArg.ptr())[1] = strArrayEnd;

        botw::GuestLocal<std::array<botw::be<u32>, 2>> sliceArg;
        (*sliceArg.ptr())[0] = kParseStrAddr;
        (*sliceArg.ptr())[1] = calcCStringLen(kParseStrAddr);

        callVoid(kFnParseEnumNames, rangeArg.ptr(), sliceArg.ptr());

        const u32 nameLen = calcCStringLen(kNameStrAddr);
        writeGlobalU32(kDescAddr + 0u, kNameStrAddr);
        writeGlobalU32(kDescAddr + 4u, nameLen);
        writeGlobalU32(kDescAddr + 8u, kStrArrayAddr);
        writeGlobalU32(kDescAddr + 12u, strArrayEnd);
        writeGlobalU32(kDescAddr + 16u, kValArrayAddr);
        writeGlobalU32(kDescAddr + 20u, kValArrayAddr + 28u);
    }

    for (const auto& init : kEnumDescBatchB)
        initSimpleEnumDesc(init);
#endif
}

BOTW_EXPORT(0x0307a9bc, &getFormatLabel);
BOTW_EXPORT(0x0307c0f4, &formatGameClock);
BOTW_EXPORT(0x0307ea08, &initStaticSystemData);

} // namespace ksys
