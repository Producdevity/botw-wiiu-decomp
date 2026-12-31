#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02a011a4 {

constexpr u32 kFnParseFloatStr = 0x029fdaecu;
constexpr u32 kFnApplyDropEntry = 0x029fde9cu;
constexpr u32 kFnAssureFixedStringTerm = 0x030b0fbcu;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnParseEnumNames = 0x03c6d9acu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSGetTime = 0x040050a8u;
constexpr u32 kFnVecNew = 0x0420cbd8u;

constexpr u32 kFnCtorEnumEntry = 0x02a02864u;

constexpr u32 kConstZeroAddr = 0x10185ab8u;
constexpr u32 kConstOneAddr = 0x10186110u;
constexpr u32 kConstNegOneAddr = 0x10186124u;
constexpr u32 kConstInitAAddr = 0x1018623cu;
constexpr u32 kConstInitBAddr = 0x10186240u;

constexpr u32 kVtblFixedTokenStr = 0x10185b3cu;

constexpr u32 kStrDelimEntry = 0x1018611eu;
constexpr u32 kStrDelimWeight = 0x10186120u;
constexpr u32 kStrDefaultDropName = 0x10186122u;
constexpr u32 kStrStaticGlobalName = 0x10186244u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kSafeStringAssureTermAddr = 0x1026392cu;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kGlobalRandomAddr = 0x1046c948u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, botw::host_to_guest(val)); }

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }
inline u32 readGuestU32(u32 addr) { return readU32(guestPtr(addr)); }
inline f32 readGuestF32(u32 addr) { return readF32(guestPtr(addr)); }
inline u8* readGuestPtr(u32 addr) { return readPtr(guestPtr(addr)); }

inline void writeGuestU8(u32 addr, u8 val) { writeU8(guestPtr(addr), val); }
inline void writeGuestU32(u32 addr, u32 val) { writeU32(guestPtr(addr), val); }

inline void writeGuestU64(u32 addr, u64 val) {
    const botw::be<u64> encoded = val;
    std::memcpy(guestPtr(addr), &encoded, sizeof(encoded));
}

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtbl = readU32(offsetGuestPtr(safeStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x1cu)), safeStr);
}

inline s32 boundedStrlen(const u8* cstr, u8 nulChar) {
    s32 len = 0;
    const u8* cursor = cstr;
    while (readU8(cursor) != nulChar) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline void initFixedString64(u8* fixedStr, u8 nulChar) {
    writePtr(fixedStr, offsetGuestPtr(fixedStr, 0x0cu));
    writeU32(offsetGuestPtr(fixedStr, 4u), kFixedSafeStringVtblAddr);
    writeU32(offsetGuestPtr(fixedStr, 8u), 0x40u);
    botw::abi::call<void>(kFnAssureFixedStringTerm, fixedStr);
    writeU8(readPtr(fixedStr), nulChar);
    writeU32(offsetGuestPtr(fixedStr, 4u), kVtblFixedTokenStr);
}

inline void extractToken(u8* iterStr, s32& iterPos, u8* tokenBuf, u8* delimStr, u8 nulChar) {
    assureSafeStringTerm(iterStr);
    const s32 srcLen = boundedStrlen(readPtr(iterStr), nulChar);
    if (iterPos < 0 || iterPos > srcLen) {
        return;
    }
    assureSafeStringTerm(tokenBuf);
    const s32 maxOut = readS32(offsetGuestPtr(tokenBuf, 8u)) - 1;
    u8* dst = readPtr(tokenBuf);
    s32 srcPos = iterPos;
    for (s32 outIdx = 0; outIdx <= maxOut; ++outIdx) {
        const u8* srcCstr = readPtr(iterStr);
        u8 ch = readU8(offsetGuestPtr(srcCstr, static_cast<u32>(srcPos)));
        if (ch == nulChar) {
            writeU8(offsetGuestPtr(dst, static_cast<u32>(outIdx)), nulChar);
            iterPos = srcPos + 1;
            return;
        }
        assureSafeStringTerm(delimStr);
        const u8* delimCstr = readPtr(delimStr);
        ch = readU8(offsetGuestPtr(srcCstr, static_cast<u32>(srcPos)));
        for (u32 rem = 0x80001u; rem != 0u; --rem) {
            const u8 dc = readU8(delimCstr);
            if (dc == nulChar) {
                break;
            }
            if (dc == ch) {
                writeU8(offsetGuestPtr(dst, static_cast<u32>(outIdx)), nulChar);
                iterPos = srcPos + 1;
                return;
            }
            delimCstr = offsetGuestPtr(delimCstr, 1u);
        }
        writeU8(offsetGuestPtr(dst, static_cast<u32>(outIdx)), ch);
        ++srcPos;
    }
}

inline bool matchPrefixBounded(const u8* lhs, const u8* rhs, s32 count, u8 nulChar) {
    if (lhs == rhs || count <= 0) {
        return true;
    }
    const u8* pa = lhs;
    const u8* pb = rhs;
    s32 rem = count;
    for (;;) {
        const u8 ca = readU8(pa);
        const u8 cb = readU8(pb);
        if (ca != cb) {
            return false;
        }
        if (ca == nulChar) {
            return true;
        }
        --rem;
        if (rem == 0) {
            return true;
        }
        pa = offsetGuestPtr(pa, 1u);
        pb = offsetGuestPtr(pb, 1u);
    }
}

inline s32 rfindSafeStringLiteral(u8* hayStr, u32 needleAddr, u8 nulChar) {
    botw::GuestLocal<std::array<botw::be<u32>, 4>> scratch;
    u8* needleStr = reinterpret_cast<u8*>(scratch.ptr());
    u8* subStr = offsetGuestPtr(needleStr, 8u);
    writeU32(needleStr, needleAddr);
    writeU32(offsetGuestPtr(needleStr, 4u), kSafeStringVtblAddr);

    assureSafeStringTerm(hayStr);
    const s32 hayLen = boundedStrlen(readPtr(hayStr), nulChar);
    assureSafeStringTerm(needleStr);
    const s32 needleLen = boundedStrlen(readPtr(needleStr), nulChar);
    const s32 startPos = hayLen - needleLen;
    if (startPos < 0) {
        return -1;
    }

    const u32 assureFn = readGuestU32(kSafeStringAssureTermAddr);
    for (s32 pos = startPos; pos >= 0; --pos) {
        const u32 subAddr = botw::host_to_guest(readPtr(hayStr)) + static_cast<u32>(pos);
        writeU32(subStr, subAddr);
        writeU32(offsetGuestPtr(subStr, 4u), kSafeStringVtblAddr);
        botw::abi::call<void>(assureFn, subStr);
        assureSafeStringTerm(subStr);
        const u8* subCstr = readPtr(subStr);
        assureSafeStringTerm(needleStr);
        const u8* needleCstr = readPtr(needleStr);
        if (matchPrefixBounded(subCstr, needleCstr, needleLen, nulChar)) {
            return pos;
        }
    }
    return -1;
}

inline void copySafeStringIntoFixed(u8* fixedStr, u8* srcStr, u8 nulChar) {
    u8* dstCstr = readPtr(fixedStr);
    botw::abi::call<void>(readGuestU32(kSafeStringAssureTermAddr), srcStr);
    u8* srcCstr = readPtr(srcStr);
    if (dstCstr == srcCstr) {
        return;
    }
    assureSafeStringTerm(srcStr);
    s32 copyLen = boundedStrlen(readPtr(srcStr), nulChar);
    const s32 bufSize = readS32(offsetGuestPtr(fixedStr, 8u));
    if (copyLen >= bufSize) {
        copyLen = bufSize - 1;
    }
    botw::abi::call<void>(kFnOSBlockMove, dstCstr, srcCstr, static_cast<u32>(copyLen), 0u);
    writeU8(offsetGuestPtr(dstCstr, static_cast<u32>(copyLen)), nulChar);
}

inline u32 rawCstrLen(u32 cstrAddr) {
    u32 len = 0u;
    const u8* cursor = guestPtr(cstrAddr);
    while (readU8(cursor) != 0u) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
    }
    return len;
}

inline void initEnumTable(u32 outerGuardAddr, u32 tableAddr, u32 innerGuardAddr, u32 entriesAddr,
                          u32 entryCount, u32 csvStrAddr, u32 nameStrAddr) {
    if (readGuestU32(outerGuardAddr) != 0u) {
        return;
    }
    writeGuestU32(outerGuardAddr, 1u);
    writeGuestU32(tableAddr + 0x0cu, 0u);
    writeGuestU32(tableAddr + 0x04u, 0u);
    writeGuestU32(tableAddr + 0x08u, 0u);
    writeGuestU32(tableAddr + 0x00u, 0u);
    if (readGuestU32(innerGuardAddr) == 0u) {
        writeGuestU32(innerGuardAddr, 1u);
        botw::abi::call<void>(kFnVecNew, guestPtr(entriesAddr), entryCount, 8u, kFnCtorEnumEntry);
    }
    const u32 entriesEnd = entriesAddr + entryCount * 8u;
    botw::GuestLocal<std::array<botw::be<u32>, 4>> callBuf;
    (*callBuf)[0] = entriesAddr;
    (*callBuf)[1] = entriesEnd;
    (*callBuf)[2] = csvStrAddr;
    (*callBuf)[3] = rawCstrLen(csvStrAddr);
    u8* base = reinterpret_cast<u8*>(callBuf.ptr());
    botw::abi::call<void>(kFnParseEnumNames, base, offsetGuestPtr(base, 8u));
    writeGuestU32(tableAddr + 0x00u, nameStrAddr);
    writeGuestU32(tableAddr + 0x04u, rawCstrLen(nameStrAddr));
    writeGuestU32(tableAddr + 0x08u, entriesAddr);
    writeGuestU32(tableAddr + 0x0cu, entriesEnd);
}

constexpr std::array<u8, 76> kStaticFloatPattern = {
    0, 0, 0, 1, 0, 0, 0, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0,
    0, 1, 1, 0, 0, 2, 0, 1, 0, 1, 0, 1, 0, 2, 0, 0, 1, 1, 0, 0, 1, 2, 1, 1, 0, 1,
    1, 1, 0, 2, 1, 0, 1, 1, 1, 0, 1, 2, 0, 1, 1, 1, 0, 1, 1, 2, 0, 0, 0, 0,
};

} // namespace detail_02a011a4
#endif

void parseDropTableEntry_029fe280(u8* outArray, u8* inputSafeStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02a011a4;

    const u8 nulChar = readGuestU8(kEmptyCharAddr);
    if (readU8(readPtr(inputSafeStr)) == nulChar) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0xb8u>> localBuf;
    u8* localBase = localBuf.ptr()->data();
    u8* delimStr = localBase;
    u8* tempStr = offsetGuestPtr(localBase, 0x08u);
    u8* weightLocal = offsetGuestPtr(localBase, 0x10u);
    u8* tokenBuf = offsetGuestPtr(localBase, 0x14u);
    u8* secondaryBuf = offsetGuestPtr(localBase, 0x60u);

    initFixedString64(tokenBuf, nulChar);
    initFixedString64(secondaryBuf, nulChar);

    const u32 randBits = botw::abi::call<u32>(kFnRandomGetU32, readGuestPtr(kGlobalRandomAddr));
    const f32 oneVal = readGuestF32(kConstOneAddr);
    f32 roll = std::bit_cast<f32>((randBits >> 9) | 0x3f800000u) - oneVal;

    for (u32 i = 0u; i < 3u; ++i) {
        u8* elem = offsetGuestPtr(outArray, i * 0x4cu);
        writeU32(tempStr, kStrDefaultDropName);
        writeU32(offsetGuestPtr(tempStr, 4u), kSafeStringVtblAddr);
        copySafeStringIntoFixed(elem, tempStr, nulChar);
    }

    writeU32(delimStr, kStrDelimEntry);
    writeU32(offsetGuestPtr(delimStr, 4u), kSafeStringVtblAddr);
    assureSafeStringTerm(inputSafeStr);
    const s32 endPos = boundedStrlen(readPtr(inputSafeStr), nulChar) + 1;
    const u32 zeroBits = readGuestU32(kConstZeroAddr);

    s32 iterPos = 0;
    while (iterPos != endPos) {
        extractToken(inputSafeStr, iterPos, tokenBuf, delimStr, nulChar);
        if (readU8(readPtr(tokenBuf)) == nulChar) {
            break;
        }
        const s32 sepIdx = rfindSafeStringLiteral(tokenBuf, kStrDelimWeight, nulChar);
        f32 weight = oneVal;
        if (sepIdx >= 0) {
            writeU32(weightLocal, zeroBits);
            assureSafeStringTerm(tokenBuf);
            const s32 tokLen = boundedStrlen(readPtr(tokenBuf), nulChar);
            const s32 nextOff = sepIdx + 1;
            if (nextOff < 0 || nextOff > tokLen) {
                writeU32(tempStr, readGuestU32(kEmptySafeStringAddr));
            } else {
                writeU32(tempStr,
                         botw::host_to_guest(readPtr(tokenBuf)) + static_cast<u32>(nextOff));
            }
            writeU32(offsetGuestPtr(tempStr, 4u), kSafeStringVtblAddr);
            botw::abi::call<void>(kFnParseFloatStr, weightLocal, tempStr);
            weight = readF32(weightLocal);
        }
        if (roll < weight) {
            botw::abi::call<void>(kFnApplyDropEntry, outArray, tokenBuf, sepIdx);
            return;
        }
        roll = roll - weight;
    }

    s32 startIdx = 0;
    assureSafeStringTerm(inputSafeStr);
    const s32 inLen = boundedStrlen(readPtr(inputSafeStr), nulChar);
    for (s32 p = inLen - 2; p >= 0; --p) {
        assureSafeStringTerm(inputSafeStr);
        const u8* curCstr = readPtr(inputSafeStr);
        const s32 curLen = boundedStrlen(curCstr, nulChar);
        const u8 ch = (p <= curLen) ? readU8(offsetGuestPtr(curCstr, static_cast<u32>(p)))
                                    : readGuestU8(kEmptyCharAddr);
        if (ch == 0x2cu) {
            startIdx = p + 1;
            break;
        }
    }

    assureSafeStringTerm(inputSafeStr);
    const u8* finalCstr = readPtr(inputSafeStr);
    const s32 finalLen = boundedStrlen(finalCstr, nulChar);
    if (startIdx < 0 || startIdx > finalLen) {
        writeU32(tempStr, readGuestU32(kEmptySafeStringAddr));
    } else {
        writeU32(tempStr, botw::host_to_guest(finalCstr) + static_cast<u32>(startIdx));
    }
    writeU32(offsetGuestPtr(tempStr, 4u), kSafeStringVtblAddr);
    copySafeStringIntoFixed(tokenBuf, tempStr, nulChar);

    const s32 finalSep = rfindSafeStringLiteral(tokenBuf, kStrDelimWeight, nulChar);
    botw::abi::call<void>(kFnApplyDropEntry, outArray, tokenBuf, finalSep);
#else
    (void)outArray;
    (void)inputSafeStr;
#endif
}

void initUnitGlobals_02a011a4() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02a011a4;

    const u32 initB = readGuestU32(kConstInitBAddr);
    writeGuestU32(0x105018f0u, 0u);
    writeGuestU32(0x105018f4u, readGuestU32(kConstInitAAddr));
    writeGuestU8(0x10501901u, 0xfeu);
    writeGuestU32(0x105018fcu, 0x008004efu);
    writeGuestU8(0x10501900u, 0u);
    writeGuestU32(0x105018f8u, initB);

    const u64 sysTime = botw::abi::call<u64>(kFnOSGetTime);
    writeGuestU64(0x105018e0u, sysTime);
    writeGuestU32(0x105018e8u, 0u);
    writeGuestU32(0x105018ecu, 0u);

    const std::array<u32, 3> vals = {
        readGuestU32(kConstZeroAddr),
        readGuestU32(kConstOneAddr),
        readGuestU32(kConstNegOneAddr),
    };
    for (u32 i = 0u; i < kStaticFloatPattern.size(); ++i) {
        writeGuestU32(0x10501904u + i * 4u, vals[kStaticFloatPattern[i]]);
    }
    writeGuestU32(0x10501a34u, initB);
    writeGuestU32(0x10501a38u, initB);
    writeGuestU32(0x10501a3cu, initB);

    writeGuestU32(0x105018d0u, kStrStaticGlobalName);
    writeGuestU32(0x105018d4u, kSafeStringVtblAddr);
    writeGuestU32(0x105018d8u, 7u);
    writeGuestU32(0x105018dcu, 0x10463584u);

    initEnumTable(0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0x10185ee0u, 0x10185f0cu);
    initEnumTable(0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0x10185fd0u,
                  0x10185f18u);
    initEnumTable(0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0x10185e20u, 0x10185e48u);

    if (readGuestU32(0x104869ccu) == 0u) {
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
            botw::abi::call<void>(kFnVecNew, guestPtr(0x104869f4u), 7u, 8u, kFnCtorEnumEntry);
        }
        botw::GuestLocal<std::array<botw::be<u32>, 4>> callBuf;
        (*callBuf)[0] = 0x104869f4u;
        (*callBuf)[1] = 0x10486a2cu;
        (*callBuf)[2] = 0x10185f24u;
        (*callBuf)[3] = rawCstrLen(0x10185f24u);
        u8* base = reinterpret_cast<u8*>(callBuf.ptr());
        botw::abi::call<void>(kFnParseEnumNames, base, offsetGuestPtr(base, 8u));
        writeGuestU32(0x10499d24u, 0x10185d4cu);
        writeGuestU32(0x10499d28u, rawCstrLen(0x10185d4cu));
        writeGuestU32(0x10499d2cu, 0x104869f4u);
        writeGuestU32(0x10499d30u, 0x10486a2cu);
        writeGuestU32(0x10499d34u, 0x104869d4u);
        writeGuestU32(0x10499d38u, 0x104869f0u);
    }

    initEnumTable(0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0x10185e58u, 0x10185d70u);
    initEnumTable(0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0x10185e84u, 0x10185eacu);
    initEnumTable(0x1048f49cu, 0x1050169cu, 0x1048f4a0u, 0x1048f4a4u, 4u, 0x10185eb8u, 0x10185d7cu);
    initEnumTable(0x1048f4c4u, 0x1050167cu, 0x1048f4c8u, 0x1048f4ccu, 6u, 0x10185d04u, 0x10185abcu);
    initEnumTable(0x1048f4fcu, 0x1050168cu, 0x1048f500u, 0x1048f504u, 4u, 0x10185f88u, 0x10185d3cu);
#endif
}

} // namespace uking

BOTW_EXPORT(0x029fe280, &uking::parseDropTableEntry_029fe280);
BOTW_EXPORT(0x02a011a4, &uking::initUnitGlobals_02a011a4);
