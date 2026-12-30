#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_playerUnit02dbb3fc {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString64BaseVtable = 0x101ea2b4u;
constexpr u32 kFixedSafeString64Vtable = 0x101ea2e4u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline u64 readU64(const u8* ptr) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(ptr));
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline f64 readGlobalF64(u32 addr) {
    return std::bit_cast<f64>(readU64(botw::guest_to_host<const u8>(addr)));
}

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline f32 s32ToF32ViaBias(s32 value, f64 bias) {
    const u32 flipped = static_cast<u32>(value) ^ 0x80000000u;
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(flipped);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 28u), safeStr);
}

inline bool safeStringsEqual(u8* lhsStr, u8* rhsStr, u8 nullChar) {
    callAssureTermination(lhsStr);
    callAssureTermination(lhsStr);
    const u32 lhsAddrFirst = readU32(lhsStr);
    callAssureTermination(rhsStr);
    const u32 rhsAddrFirst = readU32(rhsStr);
    if (lhsAddrFirst == rhsAddrFirst)
        return true;

    u32 scanLhs = readU32(lhsStr);
    u32 scanRhs = readU32(rhsStr);
    for (u32 step = 0u; step < 0x80001u; ++step) {
        const u8 chLhs = readGlobalU8(scanLhs);
        const u8 chRhs = readGlobalU8(scanRhs);
        if (chLhs != chRhs)
            return false;
        if (chLhs == nullChar)
            return true;
        ++scanLhs;
        ++scanRhs;
    }
    return false;
}

inline void copySafeStringToBuffered(u8* dstBufStr, u8* srcStr, u8 nullChar) {
    const u32 dstAddr = readU32(dstBufStr);
    callAssureTermination(srcStr);
    const u32 srcAddr = readU32(srcStr);
    if (dstAddr == srcAddr)
        return;

    callAssureTermination(srcStr);
    u32 scanAddr = readU32(srcStr);
    s32 length = 0;
    if (readGlobalU8(scanAddr) != nullChar) {
        do {
            ++length;
            ++scanAddr;
            if (length > 0x80000) {
                length = 0;
                break;
            }
        } while (readGlobalU8(scanAddr) != nullChar);
    }

    const s32 dstCap = static_cast<s32>(readU32(offsetPtr(dstBufStr, 8)));
    if (length >= dstCap)
        length = static_cast<s32>(static_cast<u32>(dstCap) - 1u);

    botw::abi::call<void>(kOsBlockMoveAddr, botw::guest_to_host<u8>(dstAddr),
                          botw::guest_to_host<u8>(srcAddr), static_cast<u32>(length), 0u);
    writeU8(botw::guest_to_host<u8>(dstAddr + static_cast<u32>(length)), nullChar);
}

inline void copyLiteralToBuffered(u8* dstBufStr, u32 literalAddr, u32 cachedAssureFn, u8 nullChar) {
    botw::GuestLocal<std::array<u8, 8>> litStrBuf;
    u8* litStr = litStrBuf.ptr()->data();
    writeU32(litStr, literalAddr);
    writeU32(offsetPtr(litStr, 4), kSafeStringVtable);

    const u32 dstAddr = readU32(dstBufStr);
    botw::abi::call<void>(cachedAssureFn, litStr);
    const u32 srcAddr = readU32(litStr);
    if (dstAddr == srcAddr)
        return;

    callAssureTermination(litStr);
    u32 scanAddr = readU32(litStr);
    s32 length = 0;
    if (readGlobalU8(scanAddr) != nullChar) {
        do {
            ++length;
            ++scanAddr;
            if (length > 0x80000) {
                length = 0;
                break;
            }
        } while (readGlobalU8(scanAddr) != nullChar);
    }

    const s32 dstCap = static_cast<s32>(readU32(offsetPtr(dstBufStr, 8)));
    if (length >= dstCap)
        length = static_cast<s32>(static_cast<u32>(dstCap) - 1u);

    botw::abi::call<void>(kOsBlockMoveAddr, botw::guest_to_host<u8>(dstAddr),
                          botw::guest_to_host<u8>(srcAddr), static_cast<u32>(length), 0u);
    writeU8(botw::guest_to_host<u8>(dstAddr + static_cast<u32>(length)), nullChar);
}

inline void initEmptyFixedString64(u8* dst) {
    writeU32(dst, botw::host_to_guest(dst) + 12u);
    writeU32(offsetPtr(dst, 4), kBufferedSafeStringVtable);
    writeU32(offsetPtr(dst, 8), 64u);
    botw::abi::call<void>(0x030b0fbcu, dst);
    writeU32(offsetPtr(dst, 4), kFixedSafeString64BaseVtable);
    writeU8(readGuestPtr(dst), readGlobalU8(kNullCharAddr));
    writeU32(offsetPtr(dst, 4), kFixedSafeString64Vtable);
}

} // namespace detail_playerUnit02dbb3fc
#endif

void buildCookArgFromFixedArray(u8* mgr, u8* outCookArgs, u8* srcNames, s32 itemCount,
                                u8* outCookItem) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02dbb3fc;
    (void)mgr;

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const u32 cachedAssureFn = readGlobalU32(kSafeStringVtable + 28u);

    for (u32 i = 0u; i < 5u; ++i) {
        u8* dstSlot = offsetPtr(outCookArgs, static_cast<s32>(i * 80u));
        copyLiteralToBuffered(dstSlot, 0x101ea675u, cachedAssureFn, nullChar);
        writeU32(offsetPtr(dstSlot, 76), 0u);
    }

    writeU32(offsetPtr(outCookArgs, 76), 1u);
    copySafeStringToBuffered(outCookArgs, srcNames, nullChar);

    if (itemCount > 1) {
        for (u32 srcIdx = 1u; srcIdx < static_cast<u32>(itemCount); ++srcIdx) {
            u8* srcItem =
                (srcIdx < 5u) ? offsetPtr(srcNames, static_cast<s32>(srcIdx * 76u)) : srcNames;
            for (u32 slot = 0u; slot < 5u; ++slot) {
                u8* dstSlot = offsetPtr(outCookArgs, static_cast<s32>(slot * 80u));
                if (safeStringsEqual(dstSlot, srcItem, nullChar)) {
                    writeU32(offsetPtr(dstSlot, 76), readU32(offsetPtr(dstSlot, 76)) + 1u);
                    break;
                }
                if (readGlobalU8(readU32(dstSlot)) == nullChar) {
                    writeU32(offsetPtr(dstSlot, 76), 1u);
                    copySafeStringToBuffered(dstSlot, srcItem, nullChar);
                    break;
                }
            }
        }
    }

    botw::abi::call<void>(0x02db9f78u, outCookItem);
    for (s32 i = 0; i < 5 && i < itemCount; ++i) {
        u8* dstName = offsetPtr(outCookItem, 76 + i * 76);
        u8* srcName = offsetPtr(srcNames, i * 76);
        copySafeStringToBuffered(dstName, srcName, nullChar);
    }
#else
    (void)mgr;
    (void)outCookArgs;
    (void)srcNames;
    (void)itemCount;
    (void)outCookItem;
#endif
}

bool cookFromFiveNames(u8* mgr, u8* name0, u8* name1, u8* name2, u8* name3, u8* name4,
                       u8* outCookItem, u8* cookExtraArg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02dbb3fc;

    botw::GuestLocal<std::array<u8, 400>> cookArgsBuf;
    botw::GuestLocal<std::array<u8, 380>> nameArrBuf;
    u8* cookArgs = cookArgsBuf.ptr()->data();
    u8* nameArr = nameArrBuf.ptr()->data();

    botw::abi::call<void>(0x0420cbd8u, cookArgs, 5u, 80u, botw::guest_to_host<u8>(0x02dbbe0cu));
    botw::abi::call<void>(0x0420cbd8u, nameArr, 5u, 76u, botw::guest_to_host<u8>(0x02dbbac4u));

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    std::array<u8*, 5> inputs = {name0, name1, name2, name3, name4};
    s32 count = 0;
    for (u8* srcName : inputs) {
        if (readGlobalU8(readU32(srcName)) != nullChar) {
            u8* dstSlot = offsetPtr(nameArr, count * 76);
            copySafeStringToBuffered(dstSlot, srcName, nullChar);
            ++count;
        }
    }

    bool succeeded = false;
    if (count > 0) {
        botw::abi::call<void>(0x02dba5d0u, mgr, cookArgs, nameArr, static_cast<u32>(count),
                              outCookItem);
        succeeded =
            botw::abi::call<u32>(0x02db94ecu, mgr, cookArgs, outCookItem, cookExtraArg) != 0u;
    }

    botw::abi::call<void>(0x0420cd64u, nameArr, 5u, 76u, botw::guest_to_host<u8>(0x02dbb898u), 0u,
                          0u);
    botw::abi::call<void>(0x0420cd64u, cookArgs, 5u, 80u, botw::guest_to_host<u8>(0x02dbbfb0u), 0u,
                          0u);
    return succeeded;
#else
    (void)mgr;
    (void)name0;
    (void)name1;
    (void)name2;
    (void)name3;
    (void)name4;
    (void)outCookItem;
    (void)cookExtraArg;
    return false;
#endif
}

u8* constructCookingMgr(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02dbb3fc;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 1572u);
        if (self == nullptr)
            return nullptr;
    }

    writeU32(offsetPtr(self, 16), 0u);
    botw::abi::call<void>(0x037e5ec0u, offsetPtr(self, 20));

    initEmptyFixedString64(offsetPtr(self, 68));
    initEmptyFixedString64(offsetPtr(self, 144));
    initEmptyFixedString64(offsetPtr(self, 220));

    const f32 c3f4 = readGlobalF32(0x101ea3f4u);
    writeU32(offsetPtr(self, 296), 0u);
    writeU32(offsetPtr(self, 300), 0u);
    writeU32(offsetPtr(self, 304), 0u);
    writeF32(offsetPtr(self, 308), c3f4);
    writeF32(offsetPtr(self, 312), c3f4);
    writeU32(offsetPtr(self, 316), 4u);
    writeU32(offsetPtr(self, 320), 1u);
    writeU32(offsetPtr(self, 324), 300u);
    botw::abi::call<void>(0x0420cbd8u, offsetPtr(self, 328), 17u, 20u,
                          botw::guest_to_host<u8>(0x02dbbd5cu));

    u8* cookItem = offsetPtr(self, 708);
    writeU32(cookItem, botw::host_to_guest(cookItem) + 12u);
    writeU32(offsetPtr(cookItem, 4), kBufferedSafeStringVtable);
    writeU32(offsetPtr(cookItem, 8), 64u);
    botw::abi::call<void>(0x030b0fbcu, cookItem);
    writeU32(offsetPtr(cookItem, 4), kFixedSafeString64BaseVtable);

    botw::GuestLocal<std::array<u8, 8>> defaultNameBuf;
    u8* defaultName = defaultNameBuf.ptr()->data();
    writeU32(defaultName, 0x101ea2a0u);
    writeU32(offsetPtr(defaultName, 4), kSafeStringVtable);
    copySafeStringToBuffered(cookItem, defaultName, readGlobalU8(kNullCharAddr));
    writeU32(offsetPtr(cookItem, 4), kFixedSafeString64Vtable);

    botw::abi::call<void>(0x0420cbd8u, offsetPtr(cookItem, 76), 5u, 76u,
                          botw::guest_to_host<u8>(0x02dbbac4u));
    writeF32(offsetPtr(cookItem, 456), readGlobalF32(0x101ea3f8u));
    writeU32(offsetPtr(cookItem, 460), 0u);
    writeU32(offsetPtr(cookItem, 464), 0u);
    botw::abi::call<void>(0x0420cbd8u, offsetPtr(cookItem, 468), 1u, 8u,
                          botw::guest_to_host<u8>(0x02dbba7cu));
    writeU8(offsetPtr(cookItem, 476), 0u);

    u8* pool = offsetPtr(self, 1188);
    writeU32(pool, 0u);
    writeU32(offsetPtr(pool, 12), 0u);
    writeU32(offsetPtr(pool, 16), 13u);
    const u32 nodesBase = botw::host_to_guest(pool) + 20u;
    writeU32(offsetPtr(pool, 4), nodesBase);
    writeU32(offsetPtr(pool, 8), nodesBase);
    for (u32 i = 0u; i < 12u; ++i)
        writeU32(offsetPtr(pool, static_cast<s32>(20u + i * 28u)), nodesBase + (i + 1u) * 28u);
    writeU32(offsetPtr(pool, 356), 0u);

    return self;
#else
    (void)self;
    return nullptr;
#endif
}

BOTW_EXPORT(0x02dba5d0, &buildCookArgFromFixedArray);
BOTW_EXPORT(0x02dbabe8, &cookFromFiveNames);
BOTW_EXPORT(0x02db5c10, &constructCookingMgr);

} // namespace uking
