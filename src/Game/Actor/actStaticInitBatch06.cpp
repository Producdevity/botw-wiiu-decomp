#include <array>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch06 {

constexpr u32 kFnOSGetTime = 0x040050a8u;
constexpr u32 kFnInitSafeStringArray = 0x0420cbd8u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;

constexpr u32 kFnSafeStringElemCtor02a37944 = 0x02a38740u;
constexpr u32 kFnSafeStringElemCtor02a40a2c = 0x02a414e4u;
constexpr u32 kFnSafeStringElemCtor02a6fe70 = 0x02a70910u;
constexpr u32 kFnSafeStringElemCtor02b7bc00 = 0x02b7cec0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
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

constexpr std::array<EnumDescStrings, 6> kEnumStrings02a37944 = {{
    {0x10188a6cu, 0x10188a98u},
    {0x10188b5cu, 0x10188aa4u},
    {0x101889d4u, 0x101889fcu},
    {0x10188ab0u, 0x10188998u},
    {0x10188a0cu, 0x10188a34u},
    {0x10188a40u, 0x101889a4u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStrings02a40a2c = {{
    {0x101893d8u, 0x10189404u},
    {0x10189480u, 0x10189410u},
    {0x10189340u, 0x10189368u},
    {0x1018941cu, 0x10189328u},
    {0x10189378u, 0x101893a0u},
    {0x101893acu, 0x10189334u},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStrings02a6fe70 = {{
    {0x10193680u, 0x101936acu},
    {0x10193728u, 0x101936b8u},
    {0x101935e8u, 0x10193610u},
    {0x101936c4u, 0x101935d0u},
    {0x10193620u, 0x10193648u},
    {0x10193654u, 0x101935dcu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStrings02b7bc00 = {{
    {0x101b0050u, 0x101b007cu},
    {0x101b0128u, 0x101b0088u},
    {0x101affb8u, 0x101affe0u},
    {0x101b00c4u, 0x101aff8cu},
    {0x101afff0u, 0x101b0018u},
    {0x101b0024u, 0x101aff98u},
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

inline void writeGlobalU64(u32 guestAddr, u64 value) {
    writeGlobalU32(guestAddr, static_cast<u32>(value >> 32));
    writeGlobalU32(guestAddr + 4u, static_cast<u32>(value));
}

inline void writeGlobalU8(u32 guestAddr, u8 value) { *botw::guest_to_host<u8>(guestAddr) = value; }

inline void writeSafeString(u32 guestAddr, u32 strAddr) {
    writeGlobalU32(guestAddr, strAddr);
    writeGlobalU32(guestAddr + 4u, kSafeStringVtableAddr);
}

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

} // namespace detail_actStaticInitBatch06
#endif

void initStaticActorUnit02a37944() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch06;

    const u32 aux0Bits = readGlobalU32(0x10188c50u);
    const u32 aux1Bits = readGlobalU32(0x10188c08u);

    writeGlobalU32(0x10502fb0u, 0u);
    writeGlobalU32(0x10502fb4u, aux0Bits);
    writeGlobalU32(0x10502fb8u, aux1Bits);
    writeGlobalU32(0x10502fbcu, kDefaultFlagWord);
    writeGlobalU8(0x10502fc0u, 0u);
    writeGlobalU8(0x10502fc1u, kDefaultTagByte);

    const u64 now = botw::abi::call<u64>(kFnOSGetTime);

    const u32 zeroBits = readGlobalU32(0x10188bf0u);
    const u32 oneBits = readGlobalU32(0x10188bf4u);
    const u32 halfBits = readGlobalU32(0x10188c10u);

    writeGlobalU32(0x10502f98u, 3u);
    writeGlobalU32(0x10502f9cu, 0x104637e0u);
    writeGlobalU64(0x10502fa0u, now);
    writeGlobalU32(0x10502fa8u, 0u);
    writeGlobalU32(0x10502facu, 0u);

    writeColorTable(0x10502fc4u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x105030f4u, aux1Bits);
    writeGlobalU32(0x105030f8u, aux1Bits);
    writeGlobalU32(0x105030fcu, aux1Bits);

    initSharedEnumDescs(kEnumStrings02a37944, kFnSafeStringElemCtor02a37944);
#endif
}

void initStaticActorUnit02a40a2c() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch06;

    const u32 zeroBits = readGlobalU32(0x10189514u);
    const u32 oneBits = readGlobalU32(0x10189578u);
    const u32 halfBits = readGlobalU32(0x10189518u);
    const u32 aux0Bits = readGlobalU32(0x10189570u);
    const u32 aux1Bits = readGlobalU32(0x10189574u);

    writeGlobalU32(0x10503818u, 0u);
    writeGlobalU32(0x1050381cu, aux0Bits);
    writeGlobalU32(0x10503820u, aux1Bits);
    writeGlobalU32(0x10503824u, kDefaultFlagWord);
    writeGlobalU8(0x10503828u, 0u);
    writeGlobalU8(0x10503829u, kDefaultTagByte);

    writeColorTable(0x1050382cu, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1050395cu, aux1Bits);
    writeGlobalU32(0x10503960u, aux1Bits);
    writeGlobalU32(0x10503964u, aux1Bits);

    writeGlobalU32(0x105039a0u, 0xffffffffu);
    writeGlobalU32(0x105039a4u, 0xffffffffu);
    writeGlobalU32(0x105039a8u, 0u);
    writeGlobalU32(0x105039acu, 0u);

    callVoid(kFnRegisterAtExit, 0x10463824u);

    constexpr std::array<u32, 7> kLabelStrAddrs = {
        0x101895acu, 0x1018957cu, 0x101895c4u, 0x10189590u, 0x101895d8u, 0x101895f8u, 0x1018960cu,
    };
    for (u32 i = 0u; i < kLabelStrAddrs.size(); ++i)
        writeSafeString(0x10503968u + i * 8u, kLabelStrAddrs[i]);

    initSharedEnumDescs(kEnumStrings02a40a2c, kFnSafeStringElemCtor02a40a2c);
#endif
}

void initStaticActorUnit02a6fe70() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch06;

    const u32 aux0Bits = readGlobalU32(0x10193800u);
    const u32 aux1Bits = readGlobalU32(0x10193804u);
    const u32 zeroBits = readGlobalU32(0x10193808u);
    const u32 oneBits = readGlobalU32(0x1019380cu);
    const u32 halfBits = readGlobalU32(0x10193810u);

    writeGlobalU32(0x10506200u, 0u);
    writeGlobalU32(0x10506204u, aux0Bits);
    writeGlobalU32(0x10506208u, aux1Bits);
    writeGlobalU32(0x1050620cu, kDefaultFlagWord);
    writeGlobalU8(0x10506210u, 0u);
    writeGlobalU8(0x10506211u, kDefaultTagByte);

    constexpr std::array<u32, 3> kLabelStrAddrs = {
        0x10193814u,
        0x10193818u,
        0x10193830u,
    };
    for (u32 i = 0u; i < kLabelStrAddrs.size(); ++i)
        writeSafeString(0x10506214u + i * 8u, kLabelStrAddrs[i]);

    writeColorTable(0x1050622cu, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1050635cu, aux1Bits);
    writeGlobalU32(0x10506360u, aux1Bits);
    writeGlobalU32(0x10506364u, aux1Bits);

    callVoid(kFnRegisterAtExit, 0x10463874u);

    initSharedEnumDescs(kEnumStrings02a6fe70, kFnSafeStringElemCtor02a6fe70);
#endif
}

void initStaticActorUnit02b7bc00() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch06;

    const u32 zeroBits = readGlobalU32(0x101afd00u);
    const u32 oneBits = readGlobalU32(0x101afd08u);
    const u32 matDiagBits = readGlobalU32(0x101b01bcu);
    const u32 aux0Bits = readGlobalU32(0x101b08f8u);
    const u32 aux1Bits = readGlobalU32(0x101b08fcu);
    const u32 aux2Bits = readGlobalU32(0x101b0220u);
    const u32 aux3Bits = readGlobalU32(0x101b0200u);

    writeGlobalU32(0x1050c620u, 0u);
    writeGlobalU32(0x1050c624u, aux0Bits);
    writeGlobalU32(0x1050c628u, aux1Bits);
    writeGlobalU32(0x1050c62cu, aux2Bits);
    writeGlobalU32(0x1050c630u, aux3Bits);
    writeGlobalU32(0x1050c634u, kDefaultFlagWord);
    writeGlobalU8(0x1050c64cu, 0u);
    writeGlobalU8(0x1050c64du, kDefaultTagByte);

    constexpr u32 kMatrixBlockAddr = 0x1050c78cu;
    for (u32 i = 0u; i < 18u; ++i)
        writeGlobalU32(kMatrixBlockAddr + i * 4u, zeroBits);
    writeGlobalU32(kMatrixBlockAddr + 0u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 16u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 32u, oneBits);
    writeGlobalU32(kMatrixBlockAddr + 36u, matDiagBits);
    writeGlobalU32(kMatrixBlockAddr + 52u, matDiagBits);
    writeGlobalU32(kMatrixBlockAddr + 68u, matDiagBits);

    const u64 now = botw::abi::call<u64>(kFnOSGetTime);

    const u32 halfBits = readGlobalU32(0x101afd0cu);
    const u32 aux4Bits = readGlobalU32(0x101b0900u);

    writeGlobalU32(0x1050c600u, 2u);
    writeGlobalU32(0x1050c604u, 0x10463d24u);
    writeGlobalU32(0x1050c608u, 2u);
    writeGlobalU32(0x1050c60cu, 0x101afd10u);
    writeGlobalU64(0x1050c610u, now);
    writeGlobalU32(0x1050c618u, 0u);
    writeGlobalU32(0x1050c61cu, 0u);
    writeGlobalU32(0x1050c638u, 0u);
    writeGlobalU32(0x1050c63cu, 0u);
    writeGlobalU32(0x1050c640u, 0u);
    writeGlobalU32(0x1050c644u, 0u);
    writeGlobalU32(0x1050c648u, aux4Bits);

    writeColorTable(0x1050c650u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1050c780u, aux3Bits);
    writeGlobalU32(0x1050c784u, aux3Bits);
    writeGlobalU32(0x1050c788u, aux3Bits);

    initSharedEnumDescs(kEnumStrings02b7bc00, kFnSafeStringElemCtor02b7bc00);
#endif
}

BOTW_EXPORT(0x02a37944, &initStaticActorUnit02a37944);
BOTW_EXPORT(0x02a40a2c, &initStaticActorUnit02a40a2c);
BOTW_EXPORT(0x02a6fe70, &initStaticActorUnit02a6fe70);
BOTW_EXPORT(0x02b7bc00, &initStaticActorUnit02b7bc00);

} // namespace uking
