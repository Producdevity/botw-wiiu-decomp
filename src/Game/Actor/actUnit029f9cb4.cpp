#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace uking::act {

#if BOTW_GUEST_LAYOUT
namespace detail_actUnit029f9cb4 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kFnGhsVecCtor = 0x0420cbd8u;
constexpr u32 kFnEnumEntryCtor = 0x029fb050u;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;

struct StaticStringViewInit {
    u32 targetAddr;
    u32 cstrAddr;
};

constexpr std::array<StaticStringViewInit, 22> kStaticStringViewInits = {{
    {0x105016bcu, 0x10185a0cu}, {0x105016c4u, 0x10185988u}, {0x105016ccu, 0x10185a18u},
    {0x105016d4u, 0x10185994u}, {0x105016dcu, 0x10185a24u}, {0x105016e4u, 0x101859a0u},
    {0x105016ecu, 0x10185950u}, {0x105016f4u, 0x10185a30u}, {0x105016fcu, 0x10185940u},
    {0x10501704u, 0x10185a40u}, {0x1050170cu, 0x1018595cu}, {0x10501714u, 0x101859b0u},
    {0x1050171cu, 0x10185968u}, {0x10501724u, 0x10185a54u}, {0x1050172cu, 0x10185a74u},
    {0x10501734u, 0x10185a80u}, {0x1050173cu, 0x101859c0u}, {0x10501744u, 0x1018597cu},
    {0x1050174cu, 0x10185a90u}, {0x10501754u, 0x10185a9cu}, {0x1050175cu, 0x101859d0u},
    {0x10501764u, 0x101859e4u},
}};

struct EnumDescInit {
    u32 outerGuardAddr;
    u32 innerGuardAddr;
    u32 entriesAddr;
    u32 entryCount;
    u32 descAddr;
    u32 listStrAddr;
    u32 nameStrAddr;
};

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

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
        callVoid(kFnGhsVecCtor, guestPtr(cfg.entriesAddr), cfg.entryCount, 8u, kFnEnumEntryCtor);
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

} // namespace detail_actUnit029f9cb4
#endif

void initNodeResourceStatics_029f9cb4() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit029f9cb4;

    const u32 cZero = readGlobalU32(0x101857d0u);
    const u32 cOne = readGlobalU32(0x10185834u);
    const u32 cHalf = readGlobalU32(0x101858e4u);
    const u32 cValA = readGlobalU32(0x10185938u);
    const u32 cValB = readGlobalU32(0x1018593cu);

    writeGlobalU32(0x105016acu, 10u);
    writeGlobalU32(0x105016b0u, 0x104634e8u);
    writeGlobalU32(0x105016b4u, 7u);
    writeGlobalU32(0x105016b8u, 0x10463520u);

    writeGlobalU32(0x1050177cu, 0u);
    writeGlobalU32(0x10501780u, cValA);
    writeGlobalU32(0x10501784u, cValB);
    writeGlobalU32(0x10501788u, 0x008004efu);
    writeGlobalU8(0x1050178cu, 0u);
    writeGlobalU8(0x1050178du, 0xfeu);

    const std::array<u32, 79> kFloatTable = {{
        cZero, cZero, cZero, cOne,  cZero, cZero, cZero, cHalf, cHalf, cHalf, cHalf, cOne,
        cHalf, cHalf, cHalf, cHalf, cOne,  cOne,  cOne,  cOne,  cOne,  cOne,  cOne,  cHalf,
        cOne,  cZero, cZero, cOne,  cOne,  cZero, cZero, cHalf, cZero, cOne,  cZero, cOne,
        cZero, cOne,  cZero, cHalf, cZero, cZero, cOne,  cOne,  cZero, cZero, cOne,  cHalf,
        cOne,  cOne,  cZero, cOne,  cOne,  cOne,  cZero, cHalf, cOne,  cZero, cOne,  cOne,
        cOne,  cZero, cOne,  cHalf, cZero, cOne,  cOne,  cOne,  cZero, cOne,  cOne,  cHalf,
        cZero, cZero, cZero, cZero, cValB, cValB, cValB,
    }};
    for (u32 i = 0u; i < kFloatTable.size(); ++i) {
        writeGlobalU32(0x10501790u + i * 4u, kFloatTable[i]);
    }

    for (const StaticStringViewInit& sv : kStaticStringViewInits) {
        writeGlobalU32(sv.targetAddr + 0u, sv.cstrAddr);
        writeGlobalU32(sv.targetAddr + 4u, calcCStrLength(sv.cstrAddr));
    }

    writeGlobalU32(0x1050176cu, 0x101859f4u);
    writeGlobalU32(0x10501770u, kSafeStringVtable);
    writeGlobalU32(0x10501774u, 0x10185a00u);
    writeGlobalU32(0x10501778u, kSafeStringVtable);

    initSimpleEnumDesc(
        {0x104868fcu, 0x10486900u, 0x10486904u, 5u, 0x10499cf4u, 0x10185568u, 0x10185594u});
    initSimpleEnumDesc(
        {0x1048692cu, 0x10486930u, 0x10486934u, 13u, 0x10499d04u, 0x1018566cu, 0x101855a0u});
    initSimpleEnumDesc(
        {0x1048699cu, 0x104869a0u, 0x104869a4u, 5u, 0x10499d14u, 0x101855acu, 0x101855d4u});

    if (readGlobalU32(0x104869ccu) == 0u) {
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
            callVoid(kFnGhsVecCtor, guestPtr(0x104869f4u), 7u, 8u, kFnEnumEntryCtor);
        }

        botw::GuestLocal<std::array<botw::be<u32>, 2>> rangeArg{};
        (*rangeArg)[0] = 0x104869f4u;
        (*rangeArg)[1] = 0x10486a2cu;

        botw::GuestLocal<std::array<botw::be<u32>, 2>> listStrArg{};
        (*listStrArg)[0] = 0x10185700u;
        (*listStrArg)[1] = calcCStrLength(0x10185700u);

        callVoid(kFnParseEnumNames, rangeArg.ptr(), listStrArg.ptr());

        writeGlobalU32(0x10499d24u, 0x101853ccu);
        writeGlobalU32(0x10499d28u, calcCStrLength(0x101853ccu));
        writeGlobalU32(0x10499d2cu, 0x104869f4u);
        writeGlobalU32(0x10499d30u, 0x10486a2cu);
        writeGlobalU32(0x10499d34u, 0x104869d4u);
        writeGlobalU32(0x10499d38u, 0x104869f0u);
    }

    initSimpleEnumDesc(
        {0x10486a5cu, 0x10486a60u, 0x10486a64u, 5u, 0x10499ce4u, 0x101855e4u, 0x101854b0u});
    initSimpleEnumDesc(
        {0x10486a2cu, 0x10486a30u, 0x10486a34u, 5u, 0x10499cd4u, 0x10185610u, 0x10185638u});
    initSimpleEnumDesc(
        {0x1048f49cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x1050169cu, 0x10185644u, 0x101854bcu});
    initSimpleEnumDesc(
        {0x1048f4c4u, 0x1048f4c8u, 0x1048f4ccu, 6u, 0x1050167cu, 0x101852bcu, 0x10185184u});
    initSimpleEnumDesc(
        {0x1048f4fcu, 0x1048f500u, 0x1048f504u, 4u, 0x1050168cu, 0x10185764u, 0x101852f4u});
#endif
}

BOTW_EXPORT(0x029f9cb4, &initNodeResourceStatics_029f9cb4);

} // namespace uking::act
