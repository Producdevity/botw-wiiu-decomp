#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_playerUnit02e521b0 {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kTipsCategoryEnumTextVtableInit = 0x10215898u;
constexpr u32 kTipsCategoryEnumTextVtableFinal = 0x102158c8u;

constexpr u32 kTipsCategoryEnumGuard = 0x10490c2cu;
constexpr u32 kTipsCategoryEnumTextGuard = 0x10490c30u;
constexpr u32 kTipsCategoryEnumTextAddr = 0x10491628u;
constexpr u32 kTipsCategoryEnumTextBufAddr = 0x10491634u;
constexpr u32 kTipsCategoryEnumTableAddr = 0x10491698u;
constexpr u32 kTipsCategoryEnumPtrAddr = 0x104916bcu;
constexpr u32 kTipsCategoryEnumAtexitNode = 0x10467ca0u;
constexpr u32 kTipsCategoryEnumRawNames = 0x10215c64u;
constexpr u32 kTipsCategoryCount = 9u;

constexpr u32 kWorldMgrGlobal = 0x1047be88u;

constexpr u32 kFnBufferedSafeStringAssureTerm = 0x030b0fbcu;
constexpr u32 kFnSplitEnumText = 0x030ac648u;
constexpr u32 kFnGetEnumMutex = 0x030ac724u;
constexpr u32 kFnLockMutex = 0x030bb668u;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnRegisterAtexit = 0x0420ce6cu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnUdiv64 = 0x04211b90u;

constexpr u32 kFnCalendarTimeInit = 0x030cae08u;
constexpr u32 kFnQueryCalendarTime = 0x030cad14u;
constexpr u32 kFnQueryWorldTime = 0x0365e214u;
constexpr u32 kFnCheckTipMessage = 0x02e4fcfcu;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline void writeGlobalU32(u32 addr, u32 value) { writeU32(botw::guest_to_host<u8>(addr), value); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 28u), safeStr);
}

inline bool safeStringsEqual(u8* lhsStr, u8* rhsStr, u8 nullChar) {
    callAssureTermination(lhsStr);
    callAssureTermination(lhsStr);
    const u32 lhsFirst = readU32(lhsStr);
    callAssureTermination(rhsStr);
    const u32 rhsFirst = readU32(rhsStr);
    if (lhsFirst == rhsFirst)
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

    botw::abi::call<void>(kFnOSBlockMove, botw::guest_to_host<u8>(dstAddr),
                          botw::guest_to_host<u8>(srcAddr), static_cast<u32>(length), 0u);
    writeU8(botw::guest_to_host<u8>(dstAddr + static_cast<u32>(length)), nullChar);
}

inline u32 getTipsCategoryNameAddr(u32 index, u8 nullChar) {
    if (readGlobalU32(kTipsCategoryEnumGuard) == 0u) {
        writeGlobalU32(kTipsCategoryEnumGuard, 1u);
        writeGlobalU32(kTipsCategoryEnumPtrAddr, 0u);
    }
    if (index >= kTipsCategoryCount)
        return 0u;

    if (readGlobalU32(kTipsCategoryEnumPtrAddr) == 0u) {
        u8* lock = botw::abi::call<u8*>(kFnGetEnumMutex);
        botw::abi::call<void>(kFnLockMutex, lock);
        if (readGlobalU32(kTipsCategoryEnumPtrAddr) == 0u) {
            u8* enumStr = botw::guest_to_host<u8>(kTipsCategoryEnumTextAddr);
            if (readGlobalU32(kTipsCategoryEnumTextGuard) == 0u) {
                writeGlobalU32(kTipsCategoryEnumTextGuard, 1u);
                writeU32(enumStr, kTipsCategoryEnumTextBufAddr);
                writeU32(offsetPtr(enumStr, 4), kBufferedSafeStringVtable);
                writeU32(offsetPtr(enumStr, 8), 100u);
                botw::abi::call<void>(kFnBufferedSafeStringAssureTerm, enumStr);
                writeU32(offsetPtr(enumStr, 4), kTipsCategoryEnumTextVtableInit);

                botw::GuestLocal<std::array<u8, 8>> srcStrBuf;
                u8* srcStr = srcStrBuf.ptr()->data();
                writeU32(srcStr, kTipsCategoryEnumRawNames);
                writeU32(offsetPtr(srcStr, 4), kSafeStringVtable);
                copySafeStringToBuffered(enumStr, srcStr, nullChar);

                writeU32(offsetPtr(enumStr, 4), kTipsCategoryEnumTextVtableFinal);
                botw::abi::call<void>(kFnRegisterAtexit,
                                      botw::guest_to_host<u8>(kTipsCategoryEnumAtexitNode));
            }

            callAssureTermination(enumStr);
            u32 scanAddr = readU32(enumStr);
            s32 length = 0;
            while (readGlobalU8(scanAddr) != nullChar) {
                ++length;
                ++scanAddr;
                if (length > 0x80000)
                    break;
            }
            if (length == 99) {
                callAssureTermination(enumStr);
                botw::abi::call<void>(kFnSplitEnumText,
                                      botw::guest_to_host<u8>(kTipsCategoryEnumTableAddr),
                                      readGuestPtr(enumStr), kTipsCategoryCount);
            }
            writeGlobalU32(kTipsCategoryEnumPtrAddr, kTipsCategoryEnumTableAddr);
        }
        botw::abi::call<void>(kFnUnlockMutex, lock);
    }

    const u32 tableAddr = readGlobalU32(kTipsCategoryEnumPtrAddr);
    return readGlobalU32(tableAddr + index * 4u);
}

} // namespace detail_playerUnit02e521b0
#endif

u8 canShowTip(u8* self, u8* entry) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02e521b0;

    if (static_cast<s32>(readU32(offsetPtr(entry, 24))) == 0 &&
        static_cast<s32>(readU32(offsetPtr(entry, 40))) >= 0) {
        return 0u;
    }

    if (static_cast<s32>(readU32(offsetPtr(entry, 24))) == 2 &&
        static_cast<s32>(readU32(offsetPtr(entry, 40))) >= 0) {
        u8* worldMgr = readGlobalPtr(kWorldMgrGlobal);
        u8* subMgr = nullptr;
        if (readU32(offsetPtr(worldMgr, 1116)) != 0u) {
            subMgr = readGuestPtr(readGuestPtr(offsetPtr(worldMgr, 1124)));
        }
        const u32 curTime = botw::abi::call<u32>(kFnQueryWorldTime, subMgr);
        const u32 lastTime = readU32(offsetPtr(entry, 44));
        const s32 interval = static_cast<s32>(readU32(offsetPtr(entry, 28)));
        if (static_cast<s32>(lastTime - curTime) < interval)
            return 0u;
    }

    if (static_cast<s32>(readU32(offsetPtr(entry, 24))) == 3 &&
        static_cast<s32>(readU32(offsetPtr(entry, 40))) >= 0) {
        botw::GuestLocal<std::array<u8, 8>> calTimeBuf;
        u8* calTime = calTimeBuf.ptr()->data();
        botw::abi::call<void>(kFnCalendarTimeInit, calTime, static_cast<u64>(0ull));
        botw::abi::call<void>(kFnQueryCalendarTime, calTime);

        const u64 curTicks = (static_cast<u64>(readU32(calTime)) << 32) |
                             static_cast<u64>(readU32(offsetPtr(calTime, 4)));
        const u64 entryVal = (static_cast<u64>(readU32(offsetPtr(entry, 56))) << 32) |
                             static_cast<u64>(readU32(offsetPtr(entry, 60)));
        const u64 scaled = botw::abi::call<u64>(kFnUdiv64, entryVal, static_cast<u64>(3600ull));
        const u64 diff = curTicks - scaled;
        const u64 threshold =
            static_cast<u64>(static_cast<s64>(static_cast<s32>(readU32(offsetPtr(entry, 28)))));
        if (diff < threshold)
            return 0u;
    }

    if (static_cast<s32>(readU32(offsetPtr(entry, 24))) == 4 &&
        static_cast<s32>(readU32(offsetPtr(entry, 40))) >= 0) {
        const u32 countDiff = readU32(offsetPtr(self, 4216)) - readU32(offsetPtr(entry, 40));
        if (static_cast<s32>(countDiff) < static_cast<s32>(readU32(offsetPtr(entry, 28))))
            return 0u;
    }

    botw::GuestLocal<std::array<u8, 4>> outBoolBuf;
    u8* outBool = outBoolBuf.ptr()->data();
    writeU8(outBool, 0u);

    u8* holder = offsetPtr(self, 4220);

    botw::GuestLocal<std::array<u8, 8>> targetStrBuf;
    u8* targetStr = targetStrBuf.ptr()->data();
    writeU32(targetStr, 0x10215e4cu);
    writeU32(offsetPtr(targetStr, 4), kSafeStringVtable);

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    if (!safeStringsEqual(offsetPtr(entry, 8), targetStr, nullChar)) {
        const u8 loopNullChar = readGlobalU8(kNullCharAddr);
        for (u32 i = 0u; i < kTipsCategoryCount; ++i) {
            const u32 catNameAddr = getTipsCategoryNameAddr(i, loopNullChar);
            writeU32(targetStr, catNameAddr);
            writeU32(offsetPtr(targetStr, 4), kSafeStringVtable);
            if (safeStringsEqual(offsetPtr(entry, 8), targetStr, loopNullChar)) {
                holder = offsetPtr(self, 4268 + static_cast<s32>(i * 48u));
                break;
            }
        }
    }

    callAssureTermination(entry);
    const u32 nameAddr = readU32(entry);
    u32 nameLen = 0u;
    if (nameAddr != 0u) {
        u32 scan = nameAddr;
        while (readGlobalU8(scan) != 0u) {
            ++scan;
            ++nameLen;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> nameSliceBuf;
    u8* nameSlice = nameSliceBuf.ptr()->data();
    writeU32(nameSlice, nameAddr);
    writeU32(offsetPtr(nameSlice, 4), nameLen);
    botw::abi::call<void>(kFnCheckTipMessage, outBool, nameSlice, holder,
                          readGuestPtr(offsetPtr(self, 16)));
    return readU8(outBool);
#else
    (void)self;
    (void)entry;
    return 0u;
#endif
}

BOTW_EXPORT(0x02e50dbc, &canShowTip);

} // namespace uking
