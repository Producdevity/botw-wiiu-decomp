#include <array>
#include <bit>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch13 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCStrAddr = 0x10263a00u;

constexpr u32 kFnBufferedSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnInitFixedSafeString128Helper = 0x0302f90cu;

constexpr u32 kDefaultFlagWord = 0x008004efu;
constexpr u8 kDefaultTagByte = 0xfeu;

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

struct ParamTableEntry {
    u32 addr;
    u32 strAddr;
    bool inlineInit;
    u32 f0Addr;
    u32 f1Addr;
    u32 f2Addr;
    u32 f3Addr;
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

constexpr std::array<EnumDescStrings, 6> kEnumStrings02fb6410 = {{
    {0x102410d0u, 0x102410fcu},
    {0x10241220u, 0x10241108u},
    {0x10241038u, 0x10241060u},
    {0x102411bcu, 0x10241010u},
    {0x10241070u, 0x10241098u},
    {0x102410a4u, 0x1024101cu},
}};

constexpr std::array<EnumDescStrings, 6> kEnumStrings02ffbe24 = {{
    {0x1024bfe0u, 0x1024c00cu},
    {0x1024c130u, 0x1024c018u},
    {0x1024bf48u, 0x1024bf70u},
    {0x1024c0ccu, 0x1024bf20u},
    {0x1024bf80u, 0x1024bfa8u},
    {0x1024bfb4u, 0x1024bf2cu},
}};

constexpr std::array<ParamTableEntry, 9> kParamEntries03027248 = {{
    {0x1046b718u, 0x10254b38u, true, 0x10254a38u, 0x10254a3cu, 0x10254a40u, 0x10254a44u},
    {0x1046b7b8u, 0x10254b60u, true, 0x10254a48u, 0x10254a4cu, 0x10254a48u, 0x10254a50u},
    {0x1046b858u, 0x10254b88u, true, 0x10254860u, 0x10254a50u, 0x10254860u, 0x10254a54u},
    {0x1046b8f8u, 0x10254bb0u, true, 0x10254860u, 0x102549fcu, 0x10254860u, 0x10254a58u},
    {0x1046b998u, 0x10254bd8u, true, 0x10254a5cu, 0x10254a50u, 0x10254a60u, 0x10254a58u},
    {0x1046ba38u, 0x10254c00u, true, 0x10254a64u, 0x10254a50u, 0x10254a38u, 0x10254a68u},
    {0x1046bad8u, 0x10254c28u, true, 0x10254a6cu, 0x10254a50u, 0x10254a6cu, 0x10254a70u},
    {0x1046bb78u, 0x10254c50u, true, 0x10254a6cu, 0x10254a50u, 0x10254860u, 0x10254a70u},
    {0x1046bc18u, 0x10254c78u, true, 0x10254860u, 0x10254860u, 0x10254a50u, 0x10254860u},
}};

constexpr std::array<ParamTableEntry, 27> kParamEntries0302d3fc = {{
    {0x10546744u, 0x1025596cu, true, 0x10255820u, 0x10255824u, 0x10255828u, 0x1025582cu},
    {0x105467e0u, 0x10255990u, true, 0x10255830u, 0x10255834u, 0x10255830u, 0x10255838u},
    {0x1054687cu, 0x102559b4u, true, 0x102556d0u, 0x1025583cu, 0x102556d0u, 0x10255840u},
    {0x10546918u, 0x102559d8u, true, 0x10255828u, 0x10255844u, 0x10255848u, 0x1025584cu},
    {0x105469b4u, 0x102559fcu, true, 0x10255850u, 0x10255854u, 0x10255850u, 0x10255858u},
    {0x10546a50u, 0x10255a20u, true, 0x1025585cu, 0x10255860u, 0x1025585cu, 0x1025585cu},
    {0x10546aecu, 0x10255a44u, true, 0x10255864u, 0x10255868u, 0x1025586cu, 0x10255834u},
    {0x10546b88u, 0x10255a68u, true, 0x10255848u, 0x10255864u, 0x10255834u, 0x10255864u},
    {0x10546c24u, 0x10255a8cu, true, 0x10255834u, 0x10255870u, 0x10255848u, 0x10255874u},
    {0x10546cc0u, 0x10255ab0u, true, 0x10255834u, 0x10255834u, 0x1025583cu, 0x10255848u},
    {0x10546d5cu, 0x10255ad4u, true, 0x10255878u, 0x10255874u, 0x1025583cu, 0x10255834u},
    {0x10546df8u, 0x10255af8u, true, 0x1025587cu, 0x10255848u, 0x1025587cu, 0x10255860u},
    {0x10546e94u, 0x10255b1cu, false, 0x1025583cu, 0x10255860u, 0x1025583cu, 0x10255874u},
    {0x10546f30u, 0x10255b40u, false, 0x10255880u, 0x1025582cu, 0x10255880u, 0x10255884u},
    {0x10546fccu, 0x10255b64u, false, 0x1025583cu, 0x10255874u, 0x10255834u, 0x1025582cu},
    {0x10547068u, 0x10255b88u, false, 0x10255888u, 0x10255838u, 0x10255888u, 0x1025582cu},
    {0x10547104u, 0x10255bacu, false, 0x1025583cu, 0x10255838u, 0x1025583cu, 0x1025588cu},
    {0x105471a0u, 0x10255bd0u, false, 0x1025583cu, 0x1025582cu, 0x1025583cu, 0x10255868u},
    {0x1054723cu, 0x10255bf4u, false, 0x1025585cu, 0x10255870u, 0x10255878u, 0x1025587cu},
    {0x105472d8u, 0x10255c18u, false, 0x10255890u, 0x10255868u, 0x10255890u, 0x10255860u},
    {0x10547374u, 0x10255c3cu, false, 0x10255894u, 0x102556d0u, 0x10255894u, 0x10255860u},
    {0x10547410u, 0x10255c60u, true, 0x10255890u, 0x1025583cu, 0x10255898u, 0x1025589cu},
    {0x105474acu, 0x10255c84u, false, 0x102558a0u, 0x10255838u, 0x1025583cu, 0x10255864u},
    {0x10547548u, 0x10255ca8u, true, 0x10255888u, 0x10255868u, 0x10255888u, 0x10255860u},
    {0x105475e4u, 0x10255cccu, true, 0x10255864u, 0x102558a4u, 0x1025587cu, 0x102558a4u},
    {0x10547680u, 0x10255cf0u, false, 0x10255894u, 0x10255874u, 0x10255894u, 0x10255864u},
    {0x1054771cu, 0x10255d14u, true, 0x102556d0u, 0x102558a8u, 0x102556d0u, 0x102558acu},
}};

template <typename... Args> inline void callVoid(u32 fnAddr, Args... args) {
    botw::abi::call<void>(fnAddr, args...);
}

inline u8 readGlobalU8(u32 guestAddr) { return *botw::guest_to_host<const u8>(guestAddr); }

inline u32 readGlobalU32(u32 guestAddr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(guestAddr));
}

inline f32 readGlobalF32(u32 guestAddr) { return std::bit_cast<f32>(readGlobalU32(guestAddr)); }

inline void writeGlobalU8(u32 guestAddr, u8 value) { *botw::guest_to_host<u8>(guestAddr) = value; }

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(guestAddr) = value;
}

inline void writeGlobalF32(u32 guestAddr, f32 value) {
    writeGlobalU32(guestAddr, std::bit_cast<u32>(value));
}

inline void writeSafeString(u32 guestAddr, u32 strAddr) {
    writeGlobalU32(guestAddr, strAddr);
    writeGlobalU32(guestAddr + 4u, kSafeStringVtblAddr);
}

inline u32 calcCStringLen(u32 guestStrAddr) {
    const u8* p = botw::guest_to_host<const u8>(guestStrAddr);
    u32 len = 0u;
    while (p[len] != 0u)
        ++len;
    return len;
}

inline s32 calcSafeStrLen(u32 guestStrAddr, u8 nul) {
    const u8* p = botw::guest_to_host<const u8>(guestStrAddr);
    if (p[0] == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        if (p[len] == nul)
            return len;
    }
}

inline void writeColorTable(u32 tableAddr, u32 zeroBits, u32 oneBits, u32 halfBits) {
    const std::array<u32, 3> channelBits = {zeroBits, oneBits, halfBits};
    for (u32 i = 0u; i < kColorTableChannelKinds.size(); ++i)
        writeGlobalU32(tableAddr + i * 4u, channelBits[kColorTableChannelKinds[i]]);
}

inline void initFixedSafeString128Inline(u32 dstAddr, u32 srcStrAddr, u32 vtblInit, u32 vtblFinal) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> srcStr;
    (*srcStr.ptr())[0] = srcStrAddr;
    (*srcStr.ptr())[1] = kSafeStringVtblAddr;

    writeGlobalU32(dstAddr + 0u, dstAddr + 12u);
    writeGlobalU32(dstAddr + 4u, kBufferedSafeStringVtblAddr);
    writeGlobalU32(dstAddr + 8u, 0x80u);
    callVoid(kFnBufferedSafeStringAssureTerm, dstAddr);

    const u32 dstTop = readGlobalU32(dstAddr);
    writeGlobalU32(dstAddr + 4u, vtblInit);

    const u32 assureFn1 = readGlobalU32(static_cast<u32>((*srcStr.ptr())[1]) + 0x1cu);
    callVoid(assureFn1, srcStr.ptr());
    const u32 srcTop = static_cast<u32>((*srcStr.ptr())[0]);
    if (dstTop != srcTop) {
        const u32 assureFn2 = readGlobalU32(static_cast<u32>((*srcStr.ptr())[1]) + 0x1cu);
        callVoid(assureFn2, srcStr.ptr());
        const u8 nul = readGlobalU8(kEmptyCStrAddr);
        s32 copyLen = calcSafeStrLen(static_cast<u32>((*srcStr.ptr())[0]), nul);
        const s32 bufSize = static_cast<s32>(readGlobalU32(dstAddr + 8u));
        if (copyLen >= bufSize)
            copyLen = bufSize - 1;
        callVoid(kFnOSBlockMove, dstTop, srcTop, static_cast<u32>(copyLen), 0u);
        writeGlobalU8(dstTop + static_cast<u32>(copyLen), nul);
    }

    writeGlobalU32(dstAddr + 4u, vtblFinal);
}

inline void initFixedSafeString128ViaHelper(u32 dstAddr, u32 srcStrAddr, u32 vtblFinal) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> srcStr;
    (*srcStr.ptr())[0] = srcStrAddr;
    (*srcStr.ptr())[1] = kSafeStringVtblAddr;
    callVoid(kFnInitFixedSafeString128Helper, dstAddr, srcStr.ptr());
    writeGlobalU32(dstAddr + 4u, vtblFinal);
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
        callVoid(kFnConstructArray, layout.arrayAddr, layout.count, 8u, elemCtorAddr);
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
            callVoid(kFnConstructArray, kStrArrayAddr, kStrCount, 8u, elemCtorAddr);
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

} // namespace detail_actStaticInitBatch13
#endif

void initStaticActorUnit02fb6410() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch13;

    const u32 zeroBits = readGlobalU32(0x102412b4u);
    const u32 oneBits = readGlobalU32(0x102412b8u);
    const u32 halfBits = readGlobalU32(0x102412c0u);
    const u32 auxBits = readGlobalU32(0x102412c4u);

    writeSafeString(0x10541d38u, 0x1024151cu);
    writeGlobalU32(0x10541d40u, readGlobalU32(0x10241508u));
    writeGlobalU32(0x10541d44u, readGlobalU32(0x1024150cu));
    writeGlobalU32(0x10541d48u, readGlobalU32(0x10241508u));
    writeGlobalU32(0x10541d4cu, readGlobalU32(0x10241510u));
    writeSafeString(0x10541d50u, 0x10241558u);
    writeSafeString(0x10541d58u, 0x1024152cu);
    writeSafeString(0x10541d60u, 0x10241568u);
    writeSafeString(0x10541d68u, 0x10241578u);
    writeSafeString(0x10541d70u, 0x1024153cu);
    writeGlobalU32(0x10541d78u, auxBits);

    writeGlobalU32(0x10541d7cu, 0u);
    writeGlobalU32(0x10541d80u, readGlobalU32(0x10241504u));
    writeGlobalU32(0x10541d84u, auxBits);
    writeGlobalU32(0x10541d88u, kDefaultFlagWord);
    writeGlobalU8(0x10541d8cu, 0u);
    writeGlobalU8(0x10541d8du, kDefaultTagByte);

    writeColorTable(0x10541d90u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10541ec0u, readGlobalU32(0x10241514u));
    writeGlobalU32(0x10541ec4u, zeroBits);
    writeGlobalU32(0x10541ec8u, readGlobalU32(0x10241518u));
    writeGlobalU32(0x10541eccu, auxBits);
    writeGlobalU32(0x10541ed0u, auxBits);
    writeGlobalU32(0x10541ed4u, auxBits);
    writeGlobalF32(0x10541ed8u, readGlobalF32(0x1046acd0u) - readGlobalF32(0x1046acd4u));

    initSharedEnumDescs(kEnumStrings02fb6410, 0x02fb83acu);
#endif
}

void initStaticActorUnit02ffbe24() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch13;

    const u32 zeroBits = readGlobalU32(0x1024c1c4u);
    const u32 oneBits = readGlobalU32(0x1024c1ccu);
    const u32 halfBits = readGlobalU32(0x1024c2f8u);
    const u32 auxBits = readGlobalU32(0x1024c2f4u);

    writeSafeString(0x105443c8u, 0x1024c2fcu);
    writeGlobalU32(0x105443d0u, 0u);
    writeGlobalU32(0x105443d4u, readGlobalU32(0x1024c2f0u));
    writeGlobalU32(0x105443d8u, auxBits);
    writeGlobalU32(0x105443dcu, kDefaultFlagWord);
    writeGlobalU8(0x105443e0u, 0u);
    writeGlobalU8(0x105443e1u, kDefaultTagByte);

    writeColorTable(0x105443e4u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10544514u, auxBits);
    writeGlobalU32(0x10544518u, auxBits);
    writeGlobalU32(0x1054451cu, auxBits);

    initFixedSafeString128Inline(0x10544520u, 0x1024c30cu, 0x1024bde0u, 0x1024be10u);
    callVoid(kFnRegisterAtExit, 0x1046b488u);

    initSharedEnumDescs(kEnumStrings02ffbe24, 0x02ffda5cu);
#endif
}

void initStaticActorUnit03027248() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch13;

    const u32 zeroBits = readGlobalU32(0x10254860u);
    const u32 oneBits = readGlobalU32(0x102548ecu);
    const u32 halfBits = readGlobalU32(0x102549b4u);
    const u32 auxBits = readGlobalU32(0x102548d4u);

    writeSafeString(0x105463ccu, 0x10254a74u);
    writeSafeString(0x105463d4u, 0x10254a94u);
    writeSafeString(0x105463dcu, 0x10254ab0u);

    writeGlobalU32(0x105463f4u, 0u);
    writeGlobalU32(0x105463f8u, readGlobalU32(0x10254a30u));
    writeGlobalU32(0x105463fcu, auxBits);
    writeGlobalU32(0x10546400u, kDefaultFlagWord);
    writeGlobalU32(0x10546404u, readGlobalU32(0x10254a34u));
    writeGlobalU32(0x10546408u, 0u);
    writeGlobalU32(0x1054640cu, 0u);
    writeGlobalU32(0x10546410u, 0u);
    writeGlobalU32(0x10546414u, 0u);
    writeGlobalU8(0x10546418u, 0u);
    writeGlobalU8(0x10546419u, kDefaultTagByte);

    writeColorTable(0x1054641cu, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x1054654cu, auxBits);
    writeGlobalU32(0x10546550u, auxBits);
    writeGlobalU32(0x10546554u, auxBits);
    writeGlobalF32(0x10546584u, readGlobalF32(0x1046b6d0u) / readGlobalF32(0x10254a34u));

    writeSafeString(0x1046b6e0u, 0x10254ac8u);
    writeSafeString(0x1046b6ecu, 0x10254ad8u);
    writeSafeString(0x1046b6f8u, 0x10254ae8u);
    writeSafeString(0x1046b704u, 0x10254a84u);
    writeSafeString(0x1046b710u, 0x10254af8u);

    callVoid(kFnRegisterAtExit, 0x1046b6b0u);

    writeGlobalU32(0x105463e4u, 5u);
    writeGlobalU32(0x105463e8u, 0x1046b6dcu);
    writeGlobalU32(0x105463ecu, 3u);
    writeGlobalU32(0x105463f0u, 0x10546558u);

    writeSafeString(0x10546558u, 0x10254b08u);
    writeSafeString(0x10546560u, 0x10254b18u);
    writeSafeString(0x10546568u, 0x10254b28u);

    for (const auto& entry : kParamEntries03027248) {
        initFixedSafeString128Inline(entry.addr, entry.strAddr, 0x102545c8u, 0x102545f8u);
        writeGlobalU32(entry.addr + 0x8cu, readGlobalU32(entry.f0Addr));
        writeGlobalU32(entry.addr + 0x90u, readGlobalU32(entry.f1Addr));
        writeGlobalU32(entry.addr + 0x94u, readGlobalU32(entry.f2Addr));
        writeGlobalU32(entry.addr + 0x98u, readGlobalU32(entry.f3Addr));
    }

    callVoid(kFnRegisterAtExit, 0x1046b6bcu);

    writeGlobalU32(0x10546570u, 9u);
    writeGlobalU32(0x10546574u, 0x1046b718u);
    writeGlobalU32(0x10546578u, 0u);
    writeGlobalU32(0x1054657cu, 9999u);
    writeGlobalU8(0x10546580u, 1u);
    writeGlobalU8(0x10546581u, 1u);
#endif
}

void initStaticActorUnit0302d3fc() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch13;

    const u32 zeroBits = readGlobalU32(0x102556d0u);
    const u32 oneBits = readGlobalU32(0x1025575cu);
    const u32 halfBits = readGlobalU32(0x102557fcu);
    const u32 auxBits = readGlobalU32(0x10255744u);

    writeSafeString(0x10546588u, 0x102558d4u);
    writeSafeString(0x10546590u, 0x102558e4u);
    writeSafeString(0x10546598u, 0x102558c0u);

    writeGlobalU32(0x105465b0u, 0u);
    writeGlobalU32(0x105465b4u, readGlobalU32(0x10255818u));
    writeGlobalU32(0x105465b8u, auxBits);
    writeGlobalU32(0x105465bcu, kDefaultFlagWord);
    writeGlobalU32(0x105465c0u, readGlobalU32(0x1025581cu));
    writeGlobalU32(0x105465c4u, 0u);
    writeGlobalU32(0x105465c8u, 0u);
    writeGlobalU32(0x105465ccu, 0u);
    writeGlobalU32(0x105465d0u, 0u);
    writeGlobalU8(0x105465d4u, 0u);
    writeGlobalU8(0x105465d5u, kDefaultTagByte);

    writeColorTable(0x105465d8u, zeroBits, oneBits, halfBits);

    writeGlobalU32(0x10546708u, auxBits);
    writeGlobalU32(0x1054670cu, auxBits);
    writeGlobalU32(0x10546710u, auxBits);
    writeGlobalF32(0x10546740u, readGlobalF32(0x1046bcd8u) / readGlobalF32(0x1025581cu));

    writeSafeString(0x1046bce4u, 0x102558fcu);
    writeSafeString(0x1046bcf0u, 0x1025590cu);
    writeSafeString(0x1046bcfcu, 0x1025591cu);
    writeSafeString(0x1046bd08u, 0x102558b0u);
    writeSafeString(0x1046bd14u, 0x1025592cu);

    callVoid(kFnRegisterAtExit, 0x1046bcb8u);

    writeGlobalU32(0x105465a0u, 5u);
    writeGlobalU32(0x105465a4u, 0x1046bce0u);
    writeGlobalU32(0x105465a8u, 3u);
    writeGlobalU32(0x105465acu, 0x10546714u);

    writeSafeString(0x10546714u, 0x1025593cu);
    writeSafeString(0x1054671cu, 0x1025594cu);
    writeSafeString(0x10546724u, 0x1025595cu);

    for (const auto& entry : kParamEntries0302d3fc) {
        if (entry.inlineInit)
            initFixedSafeString128Inline(entry.addr, entry.strAddr, 0x10255448u, 0x10255478u);
        else
            initFixedSafeString128ViaHelper(entry.addr, entry.strAddr, 0x10255478u);
        writeGlobalU32(entry.addr + 0x8cu, readGlobalU32(entry.f0Addr));
        writeGlobalU32(entry.addr + 0x90u, readGlobalU32(entry.f1Addr));
        writeGlobalU32(entry.addr + 0x94u, readGlobalU32(entry.f2Addr));
        writeGlobalU32(entry.addr + 0x98u, readGlobalU32(entry.f3Addr));
    }

    callVoid(kFnRegisterAtExit, 0x1046bcc4u);

    writeGlobalU32(0x1054672cu, 0x1bu);
    writeGlobalU32(0x10546730u, 0x10546744u);
    writeGlobalU32(0x10546734u, 0u);
    writeGlobalU32(0x10546738u, 9999u);
    writeGlobalU8(0x1054673cu, 1u);
    writeGlobalU8(0x1054673du, 1u);
#endif
}

} // namespace uking

BOTW_EXPORT(0x02fb6410, &uking::initStaticActorUnit02fb6410);
BOTW_EXPORT(0x02ffbe24, &uking::initStaticActorUnit02ffbe24);
BOTW_EXPORT(0x03027248, &uking::initStaticActorUnit03027248);
BOTW_EXPORT(0x0302d3fc, &uking::initStaticActorUnit0302d3fc);
