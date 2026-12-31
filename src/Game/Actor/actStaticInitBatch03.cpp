#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actStaticInitBatch03 {

constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnOSGetTime = 0x040050a8u;
constexpr u32 kFnVecNew = 0x0420cbd8u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kDefaultFlagWord = 0x008004efu;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> val{};
    std::memcpy(&val, guestPtr(addr), sizeof(val));
    return static_cast<u32>(val);
}

inline void writeGuestU8(u32 addr, u8 val) { *guestPtr(addr) = val; }

inline void writeGuestU32(u32 addr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(guestPtr(addr), &encoded, sizeof(encoded));
}

inline void writeGuestU64(u32 addr, u64 val) {
    const botw::be<u64> encoded = val;
    std::memcpy(guestPtr(addr), &encoded, sizeof(encoded));
}

inline u32 rawCstrLen(u32 addr) {
    u32 len = 0u;
    const u8* cursor = guestPtr(addr);
    while (*cursor != 0u) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
    }
    return len;
}

inline void initColorAndMathBlock(u32 baseAddr, u32 aBits, u32 bBits, u32 cBits, u32 eBits) {
    const std::array<u32, 4> kVals = {aBits, bBits, cBits, eBits};
    constexpr std::array<u8, 79> kPattern = {
        0u, 0u, 0u, 1u, 0u, 0u, 0u, 2u, 2u, 2u, 2u, 1u, 2u, 2u, 2u, 2u, 1u, 1u, 1u, 1u,
        1u, 1u, 1u, 2u, 1u, 0u, 0u, 1u, 1u, 0u, 0u, 2u, 0u, 1u, 0u, 1u, 0u, 1u, 0u, 2u,
        0u, 0u, 1u, 1u, 0u, 0u, 1u, 2u, 1u, 1u, 0u, 1u, 1u, 1u, 0u, 2u, 1u, 0u, 1u, 1u,
        1u, 0u, 1u, 2u, 0u, 1u, 1u, 1u, 0u, 1u, 1u, 2u, 0u, 0u, 0u, 0u, 3u, 3u, 3u,
    };
    for (u32 i = 0u; i < kPattern.size(); ++i) {
        writeGuestU32(baseAddr + i * 4u, kVals[kPattern[i]]);
    }
}

inline void initEnumTable(u32 guardAddr, u32 tableAddr, u32 arrGuardAddr, u32 arrAddr, u32 count,
                          u32 ctorAddr, u32 namesAddr, u32 typeNameAddr) {
    if (readGuestU32(guardAddr) != 0u) {
        return;
    }
    writeGuestU32(guardAddr, 1u);
    writeGuestU32(tableAddr, 0u);
    writeGuestU32(tableAddr + 4u, 0u);
    writeGuestU32(tableAddr + 8u, 0u);
    writeGuestU32(tableAddr + 12u, 0u);
    if (readGuestU32(arrGuardAddr) == 0u) {
        writeGuestU32(arrGuardAddr, 1u);
        botw::abi::call<void>(kFnVecNew, guestPtr(arrAddr), count, 8u, ctorAddr);
    }
    const u32 arrEnd = arrAddr + count * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 4>> callBuf{};
    (*callBuf)[0] = arrAddr;
    (*callBuf)[1] = arrEnd;
    (*callBuf)[2] = namesAddr;
    (*callBuf)[3] = rawCstrLen(namesAddr);
    u8* base = reinterpret_cast<u8*>(callBuf.ptr());
    botw::abi::call<void>(kFnParseEnumNames, base, offsetGuestPtr(base, 8u));
    writeGuestU32(tableAddr, typeNameAddr);
    writeGuestU32(tableAddr + 4u, rawCstrLen(typeNameAddr));
    writeGuestU32(tableAddr + 8u, arrAddr);
    writeGuestU32(tableAddr + 12u, arrEnd);
}

inline void initMappedEnumTable(u32 ctorAddr, u32 namesAddr, u32 typeNameAddr) {
    if (readGuestU32(0x104869ccu) != 0u) {
        return;
    }
    writeGuestU32(0x104869ccu, 1u);
    for (u32 off = 0u; off < 0x18u; off += 4u) {
        writeGuestU32(0x10499d24u + off, 0u);
    }
    if (readGuestU32(0x104869d0u) == 0u) {
        writeGuestU32(0x104869d0u, 1u);
        constexpr std::array<u32, 7> kValues = {0u, 1u, 2u, 3u, 0u, 1u, 2u};
        for (u32 i = 0u; i < kValues.size(); ++i) {
            writeGuestU32(0x104869d4u + i * 4u, kValues[i]);
        }
    }
    if (readGuestU32(0x104869f0u) == 0u) {
        writeGuestU32(0x104869f0u, 1u);
        botw::abi::call<void>(kFnVecNew, guestPtr(0x104869f4u), 7u, 8u, ctorAddr);
    }
    botw::GuestLocal<std::array<botw::be<u32>, 4>> callBuf{};
    (*callBuf)[0] = 0x104869f4u;
    (*callBuf)[1] = 0x10486a2cu;
    (*callBuf)[2] = namesAddr;
    (*callBuf)[3] = rawCstrLen(namesAddr);
    u8* base = reinterpret_cast<u8*>(callBuf.ptr());
    botw::abi::call<void>(kFnParseEnumNames, base, offsetGuestPtr(base, 8u));
    writeGuestU32(0x10499d24u, typeNameAddr);
    writeGuestU32(0x10499d28u, rawCstrLen(typeNameAddr));
    writeGuestU32(0x10499d2cu, 0x104869f4u);
    writeGuestU32(0x10499d30u, 0x10486a2cu);
    writeGuestU32(0x10499d34u, 0x104869d4u);
    writeGuestU32(0x10499d38u, 0x104869f0u);
}

inline void initCommonSixEnums(u32 ctorAddr, u32 names0, u32 type0, u32 names1, u32 type1,
                               u32 names2, u32 type2, u32 names3, u32 type3, u32 names4, u32 type4,
                               u32 names5, u32 type5) {
    initEnumTable(0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, ctorAddr, names0, type0);
    initEnumTable(0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, ctorAddr, names1, type1);
    initEnumTable(0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, ctorAddr, names2, type2);
    initMappedEnumTable(ctorAddr, names3, type3);
    initEnumTable(0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, ctorAddr, names4, type4);
    initEnumTable(0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, ctorAddr, names5, type5);
}

} // namespace detail_actStaticInitBatch03
#endif

void initUnitGlobals_02490214() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch03;

    const u32 aBits = readGuestU32(0x100c2ba4u);
    const u32 bBits = readGuestU32(0x100c2ba8u);
    const u32 cBits = readGuestU32(0x100c2bb8u);
    const u32 dBits = readGuestU32(0x100c2c3cu);
    const u32 eBits = readGuestU32(0x100c2c40u);

    writeGuestU32(0x104c9ea8u, 0u);
    writeGuestU32(0x104c9eacu, dBits);
    writeGuestU32(0x104c9eb0u, eBits);
    writeGuestU32(0x104c9eb4u, kDefaultFlagWord);
    writeGuestU8(0x104c9ec8u, 0u);
    writeGuestU8(0x104c9ec9u, 0xfeu);
    initColorAndMathBlock(0x104c9eccu, aBits, bBits, cBits, eBits);

    writeGuestU64(0x104c9e98u, botw::abi::call<u64>(kFnOSGetTime));

    writeGuestU32(0x104c9e88u, 0x100c2c44u);
    writeGuestU32(0x104c9e8cu, kSafeStringVtblAddr);
    writeGuestU32(0x104c9e90u, 0x100c2c54u);
    writeGuestU32(0x104c9e94u, kSafeStringVtblAddr);
    writeGuestU32(0x104c9ea0u, 0u);
    writeGuestU32(0x104c9ea4u, 0u);
    writeGuestU32(0x104c9eb8u, 0u);
    writeGuestU32(0x104c9ebcu, 0u);
    writeGuestU32(0x104c9ec0u, 0u);
    writeGuestU32(0x104c9ec4u, 0u);

    initCommonSixEnums(0x024913a4u, 0x100c2a64u, 0x100c2a90u, 0x100c2b0cu, 0x100c2a9cu, 0x100c29ccu,
                       0x100c29f4u, 0x100c2aa8u, 0x100c29b4u, 0x100c2a04u, 0x100c2a2cu, 0x100c2a38u,
                       0x100c29c0u);
#endif
}

void initUnitGlobals_024b4bb4() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch03;

    const u32 aBits = readGuestU32(0x100c4f90u);
    const u32 bBits = readGuestU32(0x100c4f94u);
    const u32 cBits = readGuestU32(0x100c4ffcu);
    const u32 dBits = readGuestU32(0x100c5450u);
    const u32 eBits = readGuestU32(0x100c4ff4u);

    writeGuestU32(0x104cac80u, 0x100c5454u);
    writeGuestU32(0x104cac84u, kSafeStringVtblAddr);
    writeGuestU32(0x104cac88u, 0x100c5460u);
    writeGuestU32(0x104cac8cu, kSafeStringVtblAddr);
    for (u32 off = 0u; off < 0x14u; off += 4u) {
        writeGuestU32(0x104cac90u + off, 0u);
    }
    writeGuestU32(0x104caca4u, dBits);
    writeGuestU32(0x104caca8u, eBits);
    writeGuestU32(0x104cacacu, kDefaultFlagWord);
    writeGuestU8(0x104cacb0u, 0u);
    writeGuestU8(0x104cacb1u, 0xfeu);
    initColorAndMathBlock(0x104cacb4u, aBits, bBits, cBits, eBits);

    initCommonSixEnums(0x024b63f0u, 0x100c4e54u, 0x100c4e80u, 0x100c4efcu, 0x100c4e8cu, 0x100c4dbcu,
                       0x100c4de4u, 0x100c4e98u, 0x100c4d8cu, 0x100c4df4u, 0x100c4e1cu, 0x100c4e28u,
                       0x100c4db0u);
#endif
}

void initUnitGlobals_02556724() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch03;

    const u32 aBits = readGuestU32(0x100ddcf8u);
    const u32 bBits = readGuestU32(0x100ddd18u);
    const u32 cBits = readGuestU32(0x100ddd1cu);
    const u32 dBits = readGuestU32(0x100ddda0u);
    const u32 eBits = readGuestU32(0x100ddda4u);

    for (u32 off = 0u; off < 0x14u; off += 4u) {
        writeGuestU32(0x104d0730u + off, 0u);
    }
    writeGuestU32(0x104d0744u, dBits);
    writeGuestU32(0x104d0748u, eBits);
    writeGuestU32(0x104d074cu, kDefaultFlagWord);
    writeGuestU8(0x104d0750u, 0u);
    writeGuestU8(0x104d0751u, 0xfeu);
    initColorAndMathBlock(0x104d0754u, aBits, bBits, cBits, eBits);

    initCommonSixEnums(0x0255777cu, 0x100ddbbcu, 0x100ddbe8u, 0x100ddc64u, 0x100ddbf4u, 0x100ddb24u,
                       0x100ddb4cu, 0x100ddc00u, 0x100ddb0cu, 0x100ddb5cu, 0x100ddb84u, 0x100ddb90u,
                       0x100ddb18u);
#endif
}

void initUnitGlobals_0255dd34() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actStaticInitBatch03;

    const u32 aBits = readGuestU32(0x100df2ccu);
    const u32 bBits = readGuestU32(0x100df2ecu);
    const u32 cBits = readGuestU32(0x100df2f8u);
    const u32 dBits = readGuestU32(0x100df310u);
    const u32 eBits = readGuestU32(0x100df314u);

    writeGuestU32(0x104d0a94u, 0x100df318u);
    writeGuestU32(0x104d0a98u, kSafeStringVtblAddr);
    writeGuestU32(0x104d0a9cu, 0x100df324u);
    writeGuestU32(0x104d0aa0u, kSafeStringVtblAddr);
    writeGuestU32(0x104d0aa4u, 0x100df338u);
    writeGuestU32(0x104d0aa8u, kSafeStringVtblAddr);
    writeGuestU32(0x104d0aacu, 0x100df344u);
    writeGuestU32(0x104d0ab0u, kSafeStringVtblAddr);
    writeGuestU32(0x104d0ab4u, 0x100df358u);
    writeGuestU32(0x104d0ab8u, kSafeStringVtblAddr);
    writeGuestU32(0x104d0abcu, 0u);
    writeGuestU32(0x104d0ac0u, dBits);
    writeGuestU32(0x104d0ac4u, eBits);
    writeGuestU32(0x104d0ac8u, kDefaultFlagWord);
    writeGuestU8(0x104d0accu, 0u);
    writeGuestU8(0x104d0acdu, 0xfeu);
    initColorAndMathBlock(0x104d0ad0u, aBits, bBits, cBits, eBits);

    initCommonSixEnums(0x0255e908u, 0x100df190u, 0x100df1bcu, 0x100df238u, 0x100df1c8u, 0x100df0f8u,
                       0x100df120u, 0x100df1d4u, 0x100df0e0u, 0x100df130u, 0x100df158u, 0x100df164u,
                       0x100df0ecu);
#endif
}

} // namespace uking

BOTW_EXPORT(0x02490214, &uking::initUnitGlobals_02490214);
BOTW_EXPORT(0x024b4bb4, &uking::initUnitGlobals_024b4bb4);
BOTW_EXPORT(0x02556724, &uking::initUnitGlobals_02556724);
BOTW_EXPORT(0x0255dd34, &uking::initUnitGlobals_0255dd34);
