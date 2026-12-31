#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actUnit02a131ec {

constexpr u32 kVtableDerivedA = 0x10187198u;
constexpr u32 kVtableDerivedB = 0x101871b0u;
constexpr u32 kVtableDerivedC = 0x101871c8u;

constexpr u32 kAddrIdentityPair00 = 0x10186d80u;
constexpr u32 kAddrIdentityPair10 = 0x10186d88u;
constexpr u32 kAddrIdentityPair01 = 0x10186d90u;

constexpr u32 kAddrEnum4NameStr = 0x10186eb8u;
constexpr u32 kAddrEnum6NameStr = 0x10186ec4u;
constexpr u32 kAddrEnum3ParseStr = 0x10186ed0u;
constexpr u32 kAddrEnum3NameStr = 0x10186ef8u;
constexpr u32 kAddrEnum5ParseStr = 0x10186f08u;
constexpr u32 kAddrEnum5NameStr = 0x10186f30u;
constexpr u32 kAddrEnum6ParseStr = 0x10186f3cu;
constexpr u32 kAddrEnum1ParseStr = 0x10186f68u;
constexpr u32 kAddrEnum1NameStr = 0x10186f94u;
constexpr u32 kAddrEnum2NameStr = 0x10186fa0u;
constexpr u32 kAddrEnum4ParseStr = 0x10186facu;
constexpr u32 kAddrEnum2ParseStr = 0x10187010u;

constexpr u32 kAddrOneF32 = 0x101870a4u;
constexpr u32 kAddrZeroF32 = 0x101870a8u;
constexpr u32 kAddrConst70ac = 0x101870acu;
constexpr u32 kAddrConst70b0 = 0x101870b0u;
constexpr u32 kAddrConst70b4 = 0x101870b4u;
constexpr u32 kAddrConst70b8 = 0x101870b8u;
constexpr u32 kAddrConst70bc = 0x101870bcu;
constexpr u32 kAddrConst70c0 = 0x101870c0u;
constexpr u32 kAddrConst70c4 = 0x101870c4u;
constexpr u32 kAddrConst70c8 = 0x101870c8u;
constexpr u32 kAddrConst70cc = 0x101870ccu;
constexpr u32 kAddrConst70d0 = 0x101870d0u;
constexpr u32 kAddrConst70d4 = 0x101870d4u;
constexpr u32 kAddrConst70d8 = 0x101870d8u;
constexpr u32 kAddrConst70dc = 0x101870dcu;
constexpr u32 kAddrConst70e0 = 0x101870e0u;
constexpr u32 kAddrConst70e4 = 0x101870e4u;
constexpr u32 kAddrConst70e8 = 0x101870e8u;
constexpr u32 kAddrConst70ec = 0x101870ecu;
constexpr u32 kAddrConst70f0 = 0x101870f0u;
constexpr u32 kAddrConst70f4 = 0x101870f4u;
constexpr u32 kAddrConst70f8 = 0x101870f8u;
constexpr u32 kAddrNegOneF32 = 0x10187100u;
constexpr u32 kAddrHalfF32 = 0x10187108u;
constexpr u32 kAddrConst7178 = 0x10187178u;
constexpr u32 kAddrConst717c = 0x1018717cu;
constexpr u32 kAddrConst7180 = 0x10187180u;
constexpr u32 kAddrConst7184 = 0x10187184u;

constexpr u32 kAddrDistMinF32 = 0x104636c4u;
constexpr u32 kAddrGlobalRandom = 0x1046c948u;
constexpr u32 kAddrUnitYVec3 = 0x10549de8u;
constexpr u32 kAddrUnitZVec3 = 0x10549df4u;

constexpr u32 kFnInitSubPool = 0x02a07750u;
constexpr u32 kFnSlotVec3Ctor = 0x02a13bf0u;
constexpr u32 kFnSlotMtxCtor = 0x02a13c1cu;
constexpr u32 kFnEnumEntryCtor = 0x02a13e30u;
constexpr u32 kFnSlotRowCtor = 0x02a13e70u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnInitMutex = 0x030bb49cu;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnInitOwnerComponent = 0x03626654u;
constexpr u32 kFnInitActorLink = 0x0378dca0u;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnArrayCtor = 0x0420cbd8u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = val;
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline void writeGuestPtr(u8* base, u32 offset, u8* val) {
    writeGuestU32(base, offset, botw::host_to_guest(val));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline u8* readGlobalPtr(u32 addr) { return guestPtr(readGlobalU32(addr)); }

inline void writeGlobalU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void writeGlobalU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline void copyGlobalVec3Bits(u8* dst, u32 dstOff, u32 srcAddr) {
    writeGuestU32(dst, dstOff + 0u, readGlobalU32(srcAddr + 0u));
    writeGuestU32(dst, dstOff + 4u, readGlobalU32(srcAddr + 4u));
    writeGuestU32(dst, dstOff + 8u, readGlobalU32(srcAddr + 8u));
}

inline void copyGlobalPairBits(u8* dst, u32 dstOff, u32 srcAddr) {
    writeGuestU32(dst, dstOff + 0u, readGlobalU32(srcAddr + 0u));
    writeGuestU32(dst, dstOff + 4u, readGlobalU32(srcAddr + 4u));
}

inline void setIdentityMtx34(u8* dst, u32 offset) {
    copyGlobalPairBits(dst, offset + 0x00u, kAddrIdentityPair10);
    copyGlobalPairBits(dst, offset + 0x08u, kAddrIdentityPair00);
    copyGlobalPairBits(dst, offset + 0x10u, kAddrIdentityPair01);
    copyGlobalPairBits(dst, offset + 0x18u, kAddrIdentityPair00);
    copyGlobalPairBits(dst, offset + 0x20u, kAddrIdentityPair00);
    copyGlobalPairBits(dst, offset + 0x28u, kAddrIdentityPair10);
}

inline f32 addF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a + b);
    return res;
}

inline f32 subF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a - b);
    return res;
}

inline f32 nextRandomSignedUnit(f32 one, f32 negOne) {
    const u32 rnd = botw::abi::call<u32>(kFnRandomGetU32, readGlobalPtr(kAddrGlobalRandom));
    const f32 sample = std::bit_cast<f32>((rnd >> 9) | 0x3f800000u);
    const f32 zeroToOne = subF32(sample, one);
    return addF32(addF32(zeroToOne, zeroToOne), negOne);
}

inline void randomizeOffsetTable(u8* tableBase) {
    const f32 one = readGlobalF32(kAddrOneF32);
    const f32 negOne = readGlobalF32(kAddrNegOneF32);
    for (u32 i = 0u; i < 5u; ++i) {
        const f32 x = nextRandomSignedUnit(one, negOne);
        const f32 y = nextRandomSignedUnit(one, negOne);
        const f32 z = nextRandomSignedUnit(one, negOne);
        const u32 off = i * 12u;
        writeGuestF32(tableBase, off + 0u, x);
        writeGuestF32(tableBase, off + 4u, y);
        writeGuestF32(tableBase, off + 8u, z);
    }
}

inline u32 guestStrlen(u32 addr) {
    const u8* p = botw::guest_to_host<const u8>(addr);
    u32 len = 0u;
    while (p[len] != 0u) {
        ++len;
    }
    return len;
}

inline void initEnumDescriptor(u32 guardAddr, u32 arrGuardAddr, u32 arrAddr, u32 count,
                               u32 descAddr, u32 parseStrAddr, u32 nameStrAddr) {
    if (readGlobalU32(guardAddr) != 0u) {
        return;
    }
    writeGlobalU32(guardAddr, 1u);
    writeGlobalU32(descAddr + 0x00u, 0u);
    writeGlobalU32(descAddr + 0x04u, 0u);
    writeGlobalU32(descAddr + 0x08u, 0u);
    writeGlobalU32(descAddr + 0x0cu, 0u);
    if (readGlobalU32(arrGuardAddr) == 0u) {
        writeGlobalU32(arrGuardAddr, 1u);
        botw::abi::call<void>(kFnArrayCtor, guestPtr(arrAddr), count, 8u, kFnEnumEntryCtor);
    }
    const u32 arrEndAddr = arrAddr + count * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> arrSpan{};
    (*arrSpan)[0] = arrAddr;
    (*arrSpan)[1] = arrEndAddr;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> parseView{};
    (*parseView)[0] = parseStrAddr;
    (*parseView)[1] = guestStrlen(parseStrAddr);
    botw::abi::call<void>(kFnParseEnumNames, arrSpan->data(), parseView->data());
    writeGlobalU32(descAddr + 0x00u, nameStrAddr);
    writeGlobalU32(descAddr + 0x04u, guestStrlen(nameStrAddr));
    writeGlobalU32(descAddr + 0x08u, arrAddr);
    writeGlobalU32(descAddr + 0x0cu, arrEndAddr);
}

} // namespace detail_actUnit02a131ec
#endif

u8* constructActUnit02a131ecObj(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02a131ec;
    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnOperatorNew, 0x95cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeGuestU32(self, 0x00u, kVtableDerivedA);
    writeGuestU32(self, 0x08u, kVtableDerivedC);
    writeGuestU32(self, 0x04u, kVtableDerivedB);

    botw::abi::call<void>(kFnInitMutex, offsetGuest(self, 0x1cu));
    botw::abi::call<void>(kFnInitOwnerComponent, offsetGuest(self, 0x58u), self);

    const u32 zeroBits = readGlobalU32(kAddrZeroF32);
    writeGuestU32(self, 0x88u, zeroBits);
    writeGuestU32(self, 0x8cu, 0u);

    botw::abi::call<void>(kFnArrayCtor, offsetGuest(self, 0x120u), 5u, 0x30u, kFnSlotMtxCtor);

    const u32 oneBits = readGlobalU32(kAddrOneF32);
    const u32 const70ac = readGlobalU32(kAddrConst70ac);
    const u32 const70b0 = readGlobalU32(kAddrConst70b0);
    const u32 distMinBits = readGlobalU32(kAddrDistMinF32);

    writeGuestU32(self, 0x218u, const70ac);
    writeGuestU32(self, 0x21cu, oneBits);
    writeGuestU32(self, 0x220u, const70ac);
    writeGuestU32(self, 0x224u, const70b0);
    writeGuestU32(self, 0x228u, zeroBits);

    writeGuestU32(self, 0x22cu, zeroBits);
    writeGuestU32(self, 0x230u, zeroBits);
    writeGuestU32(self, 0x234u, distMinBits);

    for (u32 base = 0x238u; base <= 0x258u; base += 0x10u) {
        writeGuestU32(self, base + 0x00u, 0u);
        writeGuestU32(self, base + 0x04u, 0u);
        writeGuestU32(self, base + 0x08u, 0u);
        writeGuestU32(self, base + 0x0cu, 0u);
    }

    copyGlobalVec3Bits(self, 0x268u, kAddrUnitYVec3);
    writeGuestU32(self, 0x274u, zeroBits);
    copyGlobalVec3Bits(self, 0x278u, kAddrUnitZVec3);

    botw::abi::call<void>(kFnInitActorLink, offsetGuest(self, 0x284u));
    writeGuestU32(self, 0x290u, 0u);
    botw::abi::call<void>(kFnInitSubPool, offsetGuest(self, 0x294u), 0u);

    writeGuestU32(self, 0x7e4u, 0u);
    u8* idleList = offsetGuest(self, 0x7e8u);
    writeGuestPtr(idleList, 0x00u, idleList);
    writeGuestPtr(idleList, 0x04u, idleList);
    writeGuestU32(idleList, 0x08u, 0u);

    u8* formationTable = offsetGuest(self, 0x7f4u);
    u8* randomTable = offsetGuest(self, 0x920u);
    botw::abi::call<void>(kFnArrayCtor, formationTable, 5u, 0x3cu, kFnSlotRowCtor);
    botw::abi::call<void>(kFnArrayCtor, randomTable, 5u, 0x0cu, kFnSlotVec3Ctor);

    setIdentityMtx34(self, 0x90u);
    setIdentityMtx34(self, 0xc0u);
    setIdentityMtx34(self, 0xf0u);

    for (u32 i = 0u; i < 5u; ++i) {
        setIdentityMtx34(self, 0x120u + i * 0x30u);
        for (u32 j = 0u; j < 5u; ++j) {
            const u32 cellOff = i * 0x3cu + j * 0x0cu;
            writeGuestU32(formationTable, cellOff + 0u, zeroBits);
            writeGuestU32(formationTable, cellOff + 4u, zeroBits);
            writeGuestU32(formationTable, cellOff + 8u, zeroBits);
        }
    }

    const u32 c70b4 = readGlobalU32(kAddrConst70b4);
    const u32 c70b8 = readGlobalU32(kAddrConst70b8);
    const u32 c70bc = readGlobalU32(kAddrConst70bc);
    const u32 c70c0 = readGlobalU32(kAddrConst70c0);
    const u32 c70c4 = readGlobalU32(kAddrConst70c4);
    const u32 c70c8 = readGlobalU32(kAddrConst70c8);
    const u32 c70cc = readGlobalU32(kAddrConst70cc);
    const u32 c70d0 = readGlobalU32(kAddrConst70d0);
    const u32 c70d4 = readGlobalU32(kAddrConst70d4);
    const u32 c70d8 = readGlobalU32(kAddrConst70d8);
    const u32 c70dc = readGlobalU32(kAddrConst70dc);
    const u32 c70e0 = readGlobalU32(kAddrConst70e0);
    const u32 c70e4 = readGlobalU32(kAddrConst70e4);
    const u32 c70e8 = readGlobalU32(kAddrConst70e8);
    const u32 c70ec = readGlobalU32(kAddrConst70ec);
    const u32 c70f0 = readGlobalU32(kAddrConst70f0);
    const u32 c70f4 = readGlobalU32(kAddrConst70f4);
    const u32 c70f8 = readGlobalU32(kAddrConst70f8);

    writeGuestU32(formationTable, 0x00u, zeroBits);
    writeGuestU32(formationTable, 0x04u, c70b4);
    writeGuestU32(formationTable, 0x08u, c70b8);

    writeGuestU32(formationTable, 0x3cu, c70bc);
    writeGuestU32(formationTable, 0x40u, c70c0);
    writeGuestU32(formationTable, 0x44u, const70b0);
    writeGuestU32(formationTable, 0x48u, const70ac);
    writeGuestU32(formationTable, 0x4cu, c70c0);
    writeGuestU32(formationTable, 0x50u, c70c4);

    writeGuestU32(formationTable, 0x78u, c70bc);
    writeGuestU32(formationTable, 0x7cu, c70c8);
    writeGuestU32(formationTable, 0x80u, c70cc);
    writeGuestU32(formationTable, 0x84u, const70ac);
    writeGuestU32(formationTable, 0x88u, c70c8);
    writeGuestU32(formationTable, 0x8cu, c70cc);
    writeGuestU32(formationTable, 0x90u, zeroBits);
    writeGuestU32(formationTable, 0x94u, const70ac);
    writeGuestU32(formationTable, 0x98u, c70d0);

    writeGuestU32(formationTable, 0xb4u, c70bc);
    writeGuestU32(formationTable, 0xb8u, c70d4);
    writeGuestU32(formationTable, 0xbcu, c70cc);
    writeGuestU32(formationTable, 0xc0u, const70ac);
    writeGuestU32(formationTable, 0xc4u, c70d4);
    writeGuestU32(formationTable, 0xc8u, c70cc);
    writeGuestU32(formationTable, 0xccu, c70d8);
    writeGuestU32(formationTable, 0xd0u, const70ac);
    writeGuestU32(formationTable, 0xd4u, c70d0);
    writeGuestU32(formationTable, 0xd8u, c70dc);
    writeGuestU32(formationTable, 0xdcu, const70ac);
    writeGuestU32(formationTable, 0xe0u, c70e0);

    writeGuestU32(formationTable, 0xf0u, c70bc);
    writeGuestU32(formationTable, 0xf4u, zeroBits);
    writeGuestU32(formationTable, 0xf8u, c70e4);
    writeGuestU32(formationTable, 0xfcu, const70ac);
    writeGuestU32(formationTable, 0x100u, c70e8);
    writeGuestU32(formationTable, 0x104u, c70c4);
    writeGuestU32(formationTable, 0x108u, c70d8);
    writeGuestU32(formationTable, 0x10cu, const70ac);
    writeGuestU32(formationTable, 0x110u, c70ec);
    writeGuestU32(formationTable, 0x114u, zeroBits);
    writeGuestU32(formationTable, 0x118u, c70f0);
    writeGuestU32(formationTable, 0x11cu, c70e0);
    writeGuestU32(formationTable, 0x120u, c70f4);
    writeGuestU32(formationTable, 0x124u, c70f8);
    writeGuestU32(formationTable, 0x128u, c70b8);

    randomizeOffsetTable(randomTable);
    return self;
#else
    return self;
#endif
}
BOTW_EXPORT(0x02a0ed40, &constructActUnit02a131ecObj);

void initActUnit02a131ecStatics() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02a131ec;
    const u32 cOne = readGlobalU32(kAddrOneF32);
    const u32 cZero = readGlobalU32(kAddrZeroF32);
    const u32 cHalf = readGlobalU32(kAddrHalfF32);
    const u32 c7178 = readGlobalU32(kAddrConst7178);
    const u32 c717c = readGlobalU32(kAddrConst717c);
    const u32 c7180 = readGlobalU32(kAddrConst7180);
    const u32 c7184 = readGlobalU32(kAddrConst7184);
    const u32 c70e0 = readGlobalU32(kAddrConst70e0);
    const u32 c70d0 = readGlobalU32(kAddrConst70d0);

    writeGlobalU32(0x10501fd0u, 0u);
    writeGlobalU32(0x10501fd4u, c7178);
    writeGlobalU32(0x10501fd8u, c717c);
    writeGlobalU32(0x10501fdcu, 0x008004efu);
    writeGlobalU8(0x10501fe0u, 0u);
    writeGlobalU8(0x10501fe1u, 0xfeu);

    const std::array<u32, 85> kGlobalTable = {
        cZero, cZero, cZero, cOne,  cZero, cZero, cZero, cHalf, cHalf, cHalf, cHalf, cOne,  cHalf,
        cHalf, cHalf, cHalf, cOne,  cOne,  cOne,  cOne,  cOne,  cOne,  cOne,  cHalf, cOne,  cZero,
        cZero, cOne,  cOne,  cZero, cZero, cHalf, cZero, cOne,  cZero, cOne,  cZero, cOne,  cZero,
        cHalf, cZero, cZero, cOne,  cOne,  cZero, cZero, cOne,  cHalf, cOne,  cOne,  cZero, cOne,
        cOne,  cOne,  cZero, cHalf, cOne,  cZero, cOne,  cOne,  cOne,  cZero, cOne,  cHalf, cZero,
        cOne,  cOne,  cOne,  cZero, cOne,  cOne,  cHalf, cZero, cZero, cZero, cZero, c717c, c717c,
        c717c, cZero, c7180, c70d0, cZero, c7184, c70e0,
    };
    for (u32 i = 0u; i < kGlobalTable.size(); ++i) {
        writeGlobalU32(0x10501fe4u + i * 4u, kGlobalTable[i]);
    }

    initEnumDescriptor(0x104868fcu, 0x10486900u, 0x10486904u, 5u, 0x10499cf4u, kAddrEnum1ParseStr,
                       kAddrEnum1NameStr);
    initEnumDescriptor(0x1048692cu, 0x10486930u, 0x10486934u, 13u, 0x10499d04u, kAddrEnum2ParseStr,
                       kAddrEnum2NameStr);
    initEnumDescriptor(0x1048699cu, 0x104869a0u, 0x104869a4u, 5u, 0x10499d14u, kAddrEnum3ParseStr,
                       kAddrEnum3NameStr);

    if (readGlobalU32(0x104869ccu) == 0u) {
        writeGlobalU32(0x104869ccu, 1u);
        for (u32 off = 0u; off <= 0x14u; off += 4u) {
            writeGlobalU32(0x10499d24u + off, 0u);
        }
        if (readGlobalU32(0x104869d0u) == 0u) {
            writeGlobalU32(0x104869d0u, 1u);
            constexpr std::array<u32, 7> kEnum4Values = {0u, 1u, 2u, 3u, 0u, 1u, 2u};
            for (u32 i = 0u; i < kEnum4Values.size(); ++i) {
                writeGlobalU32(0x104869d4u + i * 4u, kEnum4Values[i]);
            }
        }
        if (readGlobalU32(0x104869f0u) == 0u) {
            writeGlobalU32(0x104869f0u, 1u);
            botw::abi::call<void>(kFnArrayCtor, guestPtr(0x104869f4u), 7u, 8u, kFnEnumEntryCtor);
        }
        botw::GuestLocal<std::array<botw::be<u32>, 2>> arrSpan{};
        (*arrSpan)[0] = 0x104869f4u;
        (*arrSpan)[1] = 0x10486a2cu;
        botw::GuestLocal<std::array<botw::be<u32>, 2>> parseView{};
        (*parseView)[0] = kAddrEnum4ParseStr;
        (*parseView)[1] = guestStrlen(kAddrEnum4ParseStr);
        botw::abi::call<void>(kFnParseEnumNames, arrSpan->data(), parseView->data());
        writeGlobalU32(0x10499d24u, kAddrEnum4NameStr);
        writeGlobalU32(0x10499d28u, guestStrlen(kAddrEnum4NameStr));
        writeGlobalU32(0x10499d2cu, 0x104869f4u);
        writeGlobalU32(0x10499d30u, 0x10486a2cu);
        writeGlobalU32(0x10499d34u, 0x104869d4u);
        writeGlobalU32(0x10499d38u, 0x104869f0u);
    }

    initEnumDescriptor(0x10486a2cu, 0x10486a30u, 0x10486a34u, 5u, 0x10499cd4u, kAddrEnum5ParseStr,
                       kAddrEnum5NameStr);
    initEnumDescriptor(0x10486a5cu, 0x10486a60u, 0x10486a64u, 5u, 0x10499ce4u, kAddrEnum6ParseStr,
                       kAddrEnum6NameStr);
#endif
}
BOTW_EXPORT(0x02a131ec, &initActUnit02a131ecStatics);

} // namespace uking
