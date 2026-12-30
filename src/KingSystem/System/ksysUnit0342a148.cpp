#include "botw/abi.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_0342a148 {

constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnAllocHeap = 0x0308e5a0u;
constexpr u32 kFnGetStaticInitLock = 0x030ac77cu;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnMutexCtor = 0x030bb49cu;
constexpr u32 kFnMutexLock = 0x030bb668u;
constexpr u32 kFnMutexUnlock = 0x030bb69cu;
constexpr u32 kFnCreateThread = 0x030bbb3cu;
constexpr u32 kFnArrayElemCtor = 0x0342bb50u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSBlockSet = 0x04004fd8u;
constexpr u32 kFnNfpGetRomInfo = 0x040055a8u;
constexpr u32 kFnVecNew = 0x0420cbd8u;
constexpr u32 kFnSin = 0x0420f0d4u;
constexpr u32 kFnPow = 0x0420f114u;
constexpr u32 kFnZeroMemory = 0x04211384u;
constexpr u32 kFnDoubleToU64 = 0x04211718u;

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;
constexpr u32 kVtblFixedSafeStringBase = 0x102c3640u;
constexpr u32 kVtblFixedSafeString48 = 0x102c3670u;
constexpr u32 kAddrMd5PowExp = 0x102c3728u;
constexpr u32 kAddrMd5PowBase = 0x102c3730u;
constexpr u32 kAddrMd5IntBias = 0x102c3738u;
constexpr u32 kAddrThreadName = 0x102c3740u;
constexpr u32 kVtblNfpThreadMgr = 0x102c4620u;
constexpr u32 kAddrRomTableValuesInit = 0x1048685cu;
constexpr u32 kAddrRomTableHeaderInit = 0x10486860u;
constexpr u32 kAddrErrTableValuesInit = 0x10486864u;
constexpr u32 kAddrErrTableHeaderInit = 0x10486868u;
constexpr u32 kAddrRomTableHeader = 0x104896e0u;
constexpr u32 kAddrRomTableData = 0x104896f8u;
constexpr u32 kAddrErrTableHeader = 0x1048972cu;
constexpr u32 kAddrErrTableData = 0x10489734u;
constexpr u32 kAddrGlobalNfpFlag = 0x10554094u;

constexpr u32 kUnknownErrorCode = 99999u;
constexpr u32 kUnknownRomId = 0x00ffffffu;

constexpr std::array<u32, 23> kErrorCodeTable = {
    kUnknownErrorCode,
    4u,
    22u,
    14u,
    23u,
    27u,
    591u,
    851u,
    852u,
    854u,
    856u,
    859u,
    858u,
    857u,
    853u,
    860u,
    843u,
    844u,
    845u,
    846u,
    847u,
    848u,
    850u,
};

constexpr std::array<u32, 13> kRomIdTable = {
    kUnknownRomId, 0x00010000u, 0x00010001u, 0x00010100u, 0x00010101u, 0x00010201u, 0x00010300u,
    0x00010500u,   0x00010800u, 0x00010700u, 0x00010600u, 0x00014000u, 0x00014100u,
};

inline u8* offsetPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u16 readBeU16(const u8* ptr) {
    botw::be<u16> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readBeU32(const u8* ptr) {
    botw::be<u32> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline void writeBeU16(u8* ptr, u16 value) {
    botw::be<u16> val = value;
    std::memcpy(ptr, &val, sizeof(val));
}

inline void writeBeU32(u8* ptr, u32 value) {
    botw::be<u32> val = value;
    std::memcpy(ptr, &val, sizeof(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGlobalU32(u32 addr) { return readBeU32(botw::guest_to_host<const u8>(addr)); }

inline f64 readGlobalF64(u32 addr) {
    botw::be<f64> val;
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<f64>(val);
}

inline void writeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline void writeGlobalU32(u32 addr, u32 value) {
    writeBeU32(botw::guest_to_host<u8>(addr), value);
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 addr, Args&&... args) {
    return botw::abi::call<u64>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 addr, Args&&... args) {
    return botw::abi::call<f64>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

inline u8* placementOrAlloc(u8* base, u32 offset, u32 allocSize) {
    const u32 guestAddr = botw::host_to_guest(base) + offset;
    if (guestAddr != 0u)
        return botw::guest_to_host<u8>(guestAddr);
    return callPtr(kFnAllocDefault, allocSize);
}

inline void initFixedSafeString48(u8* target, u8 nullCh) {
    writeBeU32(target + 4, kVtblSafeString);
    writeBeU32(target + 0, botw::host_to_guest(target) + 12u);
    writeBeU32(target + 4, kVtblBufferedSafeString);
    writeBeU32(target + 8, 48u);
    callVoid(kFnAssureTermination, target);
    writeBeU32(target + 4, kVtblFixedSafeStringBase);
    *botw::guest_to_host<u8>(readBeU32(target + 0)) = nullCh;
    writeBeU32(target + 4, kVtblFixedSafeString48);
}

inline void initIntrusiveList(u8* base, u32 offset) {
    u8* const list = placementOrAlloc(base, offset, 16u);
    if (list == nullptr)
        return;
    const u32 listAddr = botw::host_to_guest(list);
    writeBeU32(list + 8, 0u);
    writeBeU32(list + 4, listAddr);
    writeBeU32(list + 0, listAddr);
    writeBeU32(list + 12, 0xffffffffu);
}

inline void ensureErrorCodeTableInit() {
    if (readGlobalU32(kAddrErrTableHeaderInit) != 0u)
        return;
    writeGlobalU32(kAddrErrTableHeaderInit, 1u);
    writeGlobalU32(kAddrErrTableHeader + 0u, 0u);
    writeGlobalU32(kAddrErrTableHeader + 4u, 0u);
    u8* const lockObj = callPtr(kFnGetStaticInitLock);
    callVoid(kFnMutexLock, lockObj);
    if (readGlobalU32(kAddrErrTableHeader + 4u) == 0u) {
        if (readGlobalU32(kAddrErrTableValuesInit) == 0u) {
            writeGlobalU32(kAddrErrTableValuesInit, 1u);
            for (u32 i = 0; i < kErrorCodeTable.size(); ++i)
                writeGlobalU32(kAddrErrTableData + i * 4u, kErrorCodeTable[i]);
        }
        writeGlobalU32(kAddrErrTableHeader + 0u, static_cast<u32>(kErrorCodeTable.size()));
        writeGlobalU32(kAddrErrTableHeader + 4u, kAddrErrTableData);
    }
    callVoid(kFnMutexUnlock, lockObj);
}

inline void ensureRomIdTableInit() {
    if (readGlobalU32(kAddrRomTableHeaderInit) != 0u)
        return;
    writeGlobalU32(kAddrRomTableHeaderInit, 1u);
    writeGlobalU32(kAddrRomTableHeader + 0u, 0u);
    writeGlobalU32(kAddrRomTableHeader + 4u, 0u);
    u8* const lockObj = callPtr(kFnGetStaticInitLock);
    callVoid(kFnMutexLock, lockObj);
    if (readGlobalU32(kAddrRomTableHeader + 4u) == 0u) {
        if (readGlobalU32(kAddrRomTableValuesInit) == 0u) {
            writeGlobalU32(kAddrRomTableValuesInit, 1u);
            for (u32 i = 0; i < kRomIdTable.size(); ++i)
                writeGlobalU32(kAddrRomTableData + i * 4u, kRomIdTable[i]);
        }
        writeGlobalU32(kAddrRomTableHeader + 0u, static_cast<u32>(kRomIdTable.size()));
        writeGlobalU32(kAddrRomTableHeader + 4u, kAddrRomTableData);
    }
    callVoid(kFnMutexUnlock, lockObj);
}

inline u32 searchStaticTable(u32 headerAddr, u32 target) {
    const s32 count = static_cast<s32>(readGlobalU32(headerAddr + 0u));
    if (count <= 0)
        return 0u;
    const u32 tableAddr = readGlobalU32(headerAddr + 4u);
    for (s32 i = 0; i < count; ++i) {
        if (readGlobalU32(tableAddr + static_cast<u32>(i) * 4u) == target)
            return static_cast<u32>(i);
    }
    return 0u;
}

inline bool isKnownErrorCode(u32 code) {
    if (code < 591u)
        return code == 4u || code == 14u || code == 22u || code == 23u || code == 27u;
    if (code == 591u)
        return true;
    if (code >= 843u && code <= 848u)
        return true;
    if (code >= 850u && code <= 854u)
        return true;
    return code >= 856u && code <= 860u;
}

inline bool isKnownRomId(u32 romId) {
    if (romId < 0x00010500u) {
        return romId == 0x00010000u || romId == 0x00010001u || romId == 0x00010100u ||
               romId == 0x00010101u || romId == 0x00010201u || romId == 0x00010300u;
    }
    if (romId < 0x00010800u)
        return romId == 0x00010500u || romId == 0x00010600u || romId == 0x00010700u;
    return romId == 0x00010800u || romId == 0x00014000u || romId == 0x00014100u;
}

} // namespace detail_0342a148

#endif

void mapNfpErrorCodeToIndex(u8* outIndex, u32 code) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0342a148;
    const u32 target = isKnownErrorCode(code) ? code : kUnknownErrorCode;
    if (outIndex == nullptr) {
        outIndex = callPtr(kFnAllocDefault, 4u);
        if (outIndex == nullptr)
            return;
    }
    ensureErrorCodeTableInit();
    const u32 index = searchStaticTable(kAddrErrTableHeader, target);
    writeBeU32(outIndex, index);
#else
    (void)outIndex;
    (void)code;
#endif
}

u32 readNfpRomInfo(u8* self, u8* outInfo) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0342a148;
    (void)self;
    botw::GuestLocal<std::array<u8, 56>> romInfo;
    const u32 result = callU32(kFnNfpGetRomInfo, romInfo.ptr()->data());
    callVoid(kFnOSBlockSet, offsetPtr(outInfo, 13u), 0u, 64u);
    callVoid(kFnOSBlockMove, offsetPtr(outInfo, 13u), romInfo.ptr()->data() + 7, 47u, 0u);

    const u8* const infoBytes = romInfo.ptr()->data();
    const u32 packedId = (static_cast<u32>(infoBytes[0]) << 16) |
                         (static_cast<u32>(infoBytes[1]) << 8) | static_cast<u32>(infoBytes[2]);
    const u32 targetId = isKnownRomId(packedId) ? packedId : kUnknownRomId;

    ensureRomIdTableInit();
    const u32 romIndex = searchStaticTable(kAddrRomTableHeader, targetId);

    outInfo[12] = infoBytes[6];
    writeBeU32(outInfo + 0, romIndex);

    botw::GuestLocal<botw::be<u32>> mappedCode;
    mapNfpErrorCodeToIndex(reinterpret_cast<u8*>(mappedCode.ptr()), readBeU16(infoBytes + 4));
    writeBeU32(outInfo + 8, static_cast<u32>(*mappedCode.ptr()));
    outInfo[4] = infoBytes[3];
    return result;
#else
    (void)self;
    (void)outInfo;
    return 0u;
#endif
}

u8* constructNfpThreadMgr(u8* self, u8* heap, u32 priority, u32 stackSize) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0342a148;
    if (self == nullptr) {
        self = callPtr(kFnAllocDefault, 540u);
        if (self == nullptr)
            return nullptr;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> threadName;
    (*threadName.ptr())[0] = kAddrThreadName;
    (*threadName.ptr())[1] = kVtblSafeString;
    callVoid(kFnCreateThread, self, threadName.ptr(), heap, stackSize, 1u, 0x7fffffffu, priority,
             32u);

    writeBeU32(self + 12, kVtblNfpThreadMgr);
    callVoid(kFnMutexCtor, offsetPtr(self, 152u));

    writeBeU32(self + 276, 0u);
    writeBeU32(self + 280, 0u);
    for (u32 i = 0; i < 16u; ++i)
        writeBeU32(self + 212u + i * 4u, 0u);

    if (u8* const field284 = placementOrAlloc(self, 284u, 4u))
        writeBeU32(field284, 0u);
    if (u8* const field288 = placementOrAlloc(self, 288u, 2u))
        writeBeU16(field288, 0u);

    const u8 nullCh = readGlobalU8(kAddrNullChar);
    if (u8* const nameBuf = placementOrAlloc(self, 308u, 60u))
        initFixedSafeString48(nameBuf, nullCh);

    initIntrusiveList(self, 368u);
    initIntrusiveList(self, 384u);

    callVoid(kFnMutexCtor, offsetPtr(self, 400u));
    callVoid(kFnVecNew, offsetPtr(self, 464u), 1u, 76u, kFnArrayElemCtor);

    writeBeU32(self + 284, 0u);
    writeBeU16(self + 288, 0u);

    u8* const tagInfoBuf = callPtr(kFnAllocHeap, 132u, heap, 4u);
    if (tagInfoBuf != nullptr) {
        callVoid(kFnZeroMemory, tagInfoBuf, 132u);
        initFixedSafeString48(tagInfoBuf, nullCh);
    }
    writeBeU32(self + 292, botw::host_to_guest(tagInfoBuf));

    u8* const romInfoBuf = callPtr(kFnAllocHeap, 80u, heap, 4u);
    if (romInfoBuf != nullptr) {
        callVoid(kFnZeroMemory, romInfoBuf, 80u);
        writeBeU32(romInfoBuf + 8, 0u);
        writeBeU32(romInfoBuf + 0, 0u);
    }
    writeBeU32(self + 296, botw::host_to_guest(romInfoBuf));

    u8* const appDataBuf = callPtr(kFnAllocHeap, 220u, heap, 4u);
    if (appDataBuf != nullptr) {
        for (u32 i = 0; i < 216u; ++i)
            appDataBuf[i] = 0u;
        writeBeU32(appDataBuf + 216, 0u);
    }
    writeBeU32(self + 300, botw::host_to_guest(appDataBuf));

    u8* const md5Table = callPtr(kFnAllocHeap, 256u, heap, 4u);
    if (md5Table != nullptr) {
        const f64 expVal = readGlobalF64(kAddrMd5PowExp);
        const f64 baseVal = readGlobalF64(kAddrMd5PowBase);
        const f64 intBias = readGlobalF64(kAddrMd5IntBias);
        for (u32 i = 0; i < 64u; ++i) {
            const f64 scale = callF64(kFnPow, baseVal, expVal);
            const f64 angle =
                std::bit_cast<f64>((0x43300000ull << 32) | static_cast<u64>(i + 1u)) - intBias;
            const f64 sinVal = callF64(kFnSin, angle);
            const u64 entry = callU64(kFnDoubleToU64, scale * std::fabs(sinVal));
            writeBeU32(md5Table + i * 4u, static_cast<u32>(entry));
        }
    }

    writeBeU32(self + 304, botw::host_to_guest(md5Table));
    *botw::guest_to_host<u8>(readBeU32(self + 308)) = nullCh;
    writeBeU32(self + 460, 0u);
    writeGlobalU8(kAddrGlobalNfpFlag, 0u);
    writeBeU32(self + 380, 8u);
    writeBeU32(self + 396, 0u);
    return self;
#else
    (void)heap;
    (void)priority;
    (void)stackSize;
    return self;
#endif
}

BOTW_EXPORT(0x03425570, &constructNfpThreadMgr);
BOTW_EXPORT(0x034280bc, &readNfpRomInfo);
BOTW_EXPORT(0x0342bc00, &mapNfpErrorCodeToIndex);

} // namespace ksys
