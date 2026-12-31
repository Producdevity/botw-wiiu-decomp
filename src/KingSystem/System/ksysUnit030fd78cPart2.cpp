#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit030fd78cPart2 {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kVtableFixedSafeString32Init = 0x1027e214u;
constexpr u32 kVtableFixedSafeString32Final = 0x1027e244u;

constexpr u32 kAddrZeroF32 = 0x1027e200u;
constexpr u32 kAddrOneF32 = 0x1027e60cu;
constexpr u32 kAddrHalfF32 = 0x1027e630u;
constexpr u32 kAddrCullingStateBits = 0x1054b028u;

constexpr u32 kFnEnumEntryCtor = 0x030ff660u;
constexpr u32 kFnBufferedSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnRegisterAtexit = 0x0420ce6cu;
constexpr u32 kFnApproxCos = 0x04210d48u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline void writeGuestF32(u32 addr, f32 value) { writeGuestU32(addr, std::bit_cast<u32>(value)); }

inline u32 readU32(const u8* base, s32 offset) {
    botw::be<u32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, s32 offset) { return static_cast<s32>(readU32(base, offset)); }

inline void writeU32(u8* base, s32 offset, u32 value) {
    botw::be<u32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(safeStr, 4);
    botw::abi::call<void>(readGuestU32(vtbl + 28u), safeStr);
}

inline void initGlobalFixedString32(u32 strObjAddr, u32 srcCstrAddr, u32 atexitNodeAddr) {
    u8* dstStr = guestPtr(strObjAddr);
    writeU32(dstStr, 0, strObjAddr + 12u);
    writeU32(dstStr, 4, kVtableBufferedSafeString);
    writeU32(dstStr, 8, 32u);
    botw::abi::call<void>(kFnBufferedSafeStringAssureTerm, dstStr);

    writeU32(dstStr, 4, kVtableFixedSafeString32Init);

    botw::GuestLocal<std::array<u8, 8>> srcStrBuf;
    u8* srcStr = srcStrBuf.ptr()->data();
    writeU32(srcStr, 0, srcCstrAddr);
    writeU32(srcStr, 4, kVtableSafeString);

    const u32 dstBufAddr = readU32(dstStr, 0);
    callAssureTermination(srcStr);
    const u32 srcBufAddr = readU32(srcStr, 0);
    if (dstBufAddr != srcBufAddr) {
        callAssureTermination(srcStr);
        const u8 nullChar = readGuestU8(kAddrNullChar);
        u32 scanAddr = readU32(srcStr, 0);
        s32 len = 0;
        while (readGuestU8(scanAddr) != nullChar) {
            ++len;
            ++scanAddr;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 cap = readS32(dstStr, 8);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(kFnOSBlockMove, guestPtr(dstBufAddr), guestPtr(srcBufAddr),
                              static_cast<u32>(len), 0u);
        writeGuestU8(dstBufAddr + static_cast<u32>(len), nullChar);
    }

    writeU32(dstStr, 4, kVtableFixedSafeString32Final);
    botw::abi::call<void>(kFnRegisterAtexit, guestPtr(atexitNodeAddr));
}

inline u32 guestStrLen(u32 strAddr) {
    u32 len = 0u;
    u32 cur = strAddr;
    while (readGuestU8(cur) != 0u) {
        ++cur;
        ++len;
    }
    return len;
}

inline void initEnumDescriptor(u32 guardAddr, u32 descAddr, u32 arrGuardAddr, u32 arrAddr,
                               u32 count, u32 namesStrAddr, u32 typeNameAddr) {
    if (readGuestU32(guardAddr) != 0u)
        return;

    writeGuestU32(guardAddr, 1u);
    writeGuestU32(descAddr + 0u, 0u);
    writeGuestU32(descAddr + 4u, 0u);
    writeGuestU32(descAddr + 8u, 0u);
    writeGuestU32(descAddr + 12u, 0u);

    if (readGuestU32(arrGuardAddr) == 0u) {
        writeGuestU32(arrGuardAddr, 1u);
        botw::abi::call<void>(kFnConstructArray, guestPtr(arrAddr), count, 8u,
                              guestPtr(kFnEnumEntryCtor));
    }

    const u32 arrEnd = arrAddr + count * 8u;
    botw::GuestLocal<std::array<u8, 8>> rangeBuf;
    u8* range = rangeBuf.ptr()->data();
    writeU32(range, 0, arrAddr);
    writeU32(range, 4, arrEnd);

    botw::GuestLocal<std::array<u8, 8>> namesSliceBuf;
    u8* namesSlice = namesSliceBuf.ptr()->data();
    writeU32(namesSlice, 0, namesStrAddr);
    writeU32(namesSlice, 4, guestStrLen(namesStrAddr));

    botw::abi::call<void>(kFnParseEnumNames, range, namesSlice);

    writeGuestU32(descAddr + 0u, typeNameAddr);
    writeGuestU32(descAddr + 4u, guestStrLen(typeNameAddr));
    writeGuestU32(descAddr + 8u, arrAddr);
    writeGuestU32(descAddr + 12u, arrEnd);
}

} // namespace detail_ksysUnit030fd78cPart2
#endif

void initCullingMgrStatics() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit030fd78cPart2;

    const u32 zeroBits = readGuestU32(kAddrZeroF32);
    const u32 oneBits = readGuestU32(kAddrOneF32);
    const u32 halfBits = readGuestU32(kAddrHalfF32);
    const u32 c9cc = readGuestU32(0x1027e9ccu);
    const u32 c9d0 = readGuestU32(0x1027e9d0u);
    const u32 c9d4 = readGuestU32(0x1027e9d4u);
    const u32 c9d8 = readGuestU32(0x1027e9d8u);
    const u32 c9dc = readGuestU32(0x1027e9dcu);

    writeGuestU32(0x1054af44u, 0u);
    writeGuestU32(0x1054af48u, c9cc);
    writeGuestU32(0x1054af4cu, c9d0);
    writeGuestU32(0x1054af50u, 0x008004efu);
    writeGuestU32(0x1054af54u, oneBits);
    writeGuestU32(0x1054af58u, oneBits);
    writeGuestU32(0x1054af5cu, oneBits);
    writeGuestU32(0x1054af60u, c9d4);
    writeGuestU32(0x1054af64u, zeroBits);
    writeGuestU32(0x1054af68u, zeroBits);
    writeGuestU32(0x1054af6cu, zeroBits);
    writeGuestU32(0x1054af70u, c9d4);
    writeGuestU32(0x1054af74u, zeroBits);
    writeGuestU32(0x1054af78u, oneBits);
    writeGuestU32(0x1054af7cu, zeroBits);
    writeGuestU32(0x1054af80u, c9d8);
    writeGuestU32(0x1054af84u, oneBits);
    writeGuestU32(0x1054af88u, halfBits);
    writeGuestU32(0x1054af8cu, halfBits);
    writeGuestU32(0x1054af90u, c9d8);
    writeGuestU32(0x1054af94u, zeroBits);
    writeGuestU32(0x1054af98u, oneBits);
    writeGuestU32(0x1054af9cu, zeroBits);
    writeGuestU32(0x1054afa0u, c9dc);
    writeGuestU32(0x1054afa4u, oneBits);
    writeGuestU32(0x1054afa8u, halfBits);
    writeGuestU32(0x1054afacu, halfBits);
    writeGuestU32(0x1054afb0u, c9dc);
    writeGuestU8(kAddrCullingStateBits, 0u);

    const f32 cosAngle = botw::abi::call<f32>(kFnApproxCos, readGuestF32(0x1027e9e0u));
    writeGuestF32(0x1054af40u, cosAngle);

    writeGuestU32(0x1054afb4u, readGuestU32(0x1027e9e4u));
    writeGuestU32(0x1054afb8u, zeroBits);
    writeGuestU32(0x1054afbcu, readGuestU32(0x1027e9e8u));

    initGlobalFixedString32(0x1054afc0u, 0x1027ea38u, 0x1046ca48u);
    initGlobalFixedString32(0x1054afecu, 0x1027ea48u, 0x1046ca54u);

    writeGuestU32(0x1054af10u, 0x1027ea08u);
    writeGuestU32(0x1054af14u, kVtableSafeString);
    writeGuestU32(0x1054af18u, 0x1027ea20u);
    writeGuestU32(0x1054af1cu, kVtableSafeString);
    writeGuestU32(0x1054af20u, 0x1027ea70u);
    writeGuestU32(0x1054af24u, kVtableSafeString);
    writeGuestU32(0x1054af28u, 0x1027ea84u);
    writeGuestU32(0x1054af2cu, kVtableSafeString);
    writeGuestU32(0x1054af30u, 0x1027ea98u);
    writeGuestU32(0x1054af34u, kVtableSafeString);
    writeGuestU32(0x1054af38u, 0x1027eaacu);
    writeGuestU32(0x1054af3cu, kVtableSafeString);
    writeGuestU32(0x1054b018u, 0x1027e9ecu);
    writeGuestU32(0x1054b01cu, kVtableSafeString);
    writeGuestU32(0x1054b020u, 0x1027ea5cu);
    writeGuestU32(0x1054b024u, kVtableSafeString);

    initEnumDescriptor(0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x1027e3fcu,
                       0x1027e428u);
    initEnumDescriptor(0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x1027e574u,
                       0x1027e434u);
    initEnumDescriptor(0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x1027e364u,
                       0x1027e38cu);

    if (readGuestU32(0x104869ccu) == 0u) {
        writeGuestU32(0x104869ccu, 1u);
        for (u32 off = 0u; off < 24u; off += 4u)
            writeGuestU32(0x10499d24u + off, 0u);

        if (readGuestU32(0x104869d0u) == 0u) {
            writeGuestU32(0x104869d0u, 1u);
            writeGuestU32(0x104869d4u, 0u);
            writeGuestU32(0x104869d8u, 1u);
            writeGuestU32(0x104869dcu, 2u);
            writeGuestU32(0x104869e0u, 3u);
            writeGuestU32(0x104869e4u, 0u);
            writeGuestU32(0x104869e8u, 1u);
            writeGuestU32(0x104869ecu, 2u);
        }

        if (readGuestU32(0x104869f0u) == 0u) {
            writeGuestU32(0x104869f0u, 1u);
            botw::abi::call<void>(kFnConstructArray, guestPtr(0x104869f4u), 7u, 8u,
                                  guestPtr(kFnEnumEntryCtor));
        }

        botw::GuestLocal<std::array<u8, 8>> rangeBuf;
        u8* range = rangeBuf.ptr()->data();
        writeU32(range, 0, 0x104869f4u);
        writeU32(range, 4, 0x10486a2cu);

        botw::GuestLocal<std::array<u8, 8>> namesSliceBuf;
        u8* namesSlice = namesSliceBuf.ptr()->data();
        writeU32(namesSlice, 0, 0x1027e510u);
        writeU32(namesSlice, 4, guestStrLen(0x1027e510u));

        botw::abi::call<void>(kFnParseEnumNames, range, namesSlice);

        writeGuestU32(0x10499d24u, 0x1027e34cu);
        writeGuestU32(0x10499d28u, guestStrLen(0x1027e34cu));
        writeGuestU32(0x10499d2cu, 0x104869f4u);
        writeGuestU32(0x10499d30u, 0x10486a2cu);
        writeGuestU32(0x10499d34u, 0x104869d4u);
        writeGuestU32(0x10499d38u, 0x104869f0u);
    }

    initEnumDescriptor(0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x1027e39cu,
                       0x1027e3c4u);
    initEnumDescriptor(0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x1027e3d0u,
                       0x1027e358u);
#endif
}

BOTW_EXPORT(0x030fd78c, &initCullingMgrStatics);

} // namespace ksys
