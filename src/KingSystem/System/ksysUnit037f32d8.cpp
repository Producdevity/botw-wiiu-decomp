#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_037f32d8 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kOSGetCurrentThreadAddr = 0x040050c0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kEmptyStringAddr = 0x10263a00u;

constexpr u32 kFixedStr32InitVtableAddr = 0x1031f564u;
constexpr u32 kFixedStr32DoneVtableAddr = 0x1031f594u;
constexpr u32 kFixedStr256VtableAddr = 0x1031f60cu;
constexpr u32 kFixedStr128VtableAddr = 0x1031f704u;
constexpr u32 kFixedStr135VtableAddr = 0x1031f90cu;

constexpr u32 kRttiDeviceTypeInfoAddr = 0x1031f664u;
constexpr u32 kRttiArgTypeInfoAddr = 0x1031f674u;
constexpr u32 kRttiFactoryTypeInfoAddr = 0x1031f694u;
constexpr u32 kLoadReqVtableAddr = 0x1031f7ccu;

constexpr u32 kStrDotDotAddr = 0x1031fbf2u;
constexpr u32 kStrDotSepAddr = 0x1031fbf4u;
constexpr u32 kStrRequestLoadTagAddr = 0x1031fbfcu;
constexpr u32 kStrRequestFallbackFmtAddr = 0x1031fc04u;
constexpr u32 kStrSyncWarnFmtAddr = 0x1031fc30u;
constexpr u32 kStrSyncFilterAddr = 0x1031fc70u;
constexpr u32 kStrSyncFallbackFmtAddr = 0x1031fc7cu;
constexpr u32 kStrSyncLoadTagAddr = 0x1031fca8u;
constexpr u32 kStrDirectDotAddr = 0x1031fd94u;
constexpr u32 kStrDirectFallbackFmtAddr = 0x1031fd98u;
constexpr u32 kConstTwoPow31Addr = 0x1031fdd0u;
constexpr u32 kStrEmptyCalcTagAddr = 0x1031fdd4u;
constexpr u32 kStrSuffixAAddr = 0x1031fdd8u;
constexpr u32 kStrSuffixBAddr = 0x1031fde0u;
constexpr u32 kStrSpecialPathAddr = 0x1031fde8u;
constexpr u32 kStrExtCheckAddr = 0x1031fdfcu;

constexpr u32 kGlobalResourceMgrPtrAddr = 0x1046c8f4u;
constexpr u32 kGlobalThreadMgrPtrAddr = 0x1046c920u;
constexpr u32 kGlobalFlagsObjPtrAddr = 0x1047b3fcu;

constexpr u32 kRttiGuardArgAAddr = 0x10485ebcu;
constexpr u32 kRttiGuardArgBAddr = 0x10485ec0u;
constexpr u32 kRttiGuardFactoryAddr = 0x10485f00u;
constexpr u32 kRttiGuardDeviceAddr = 0x104867ccu;

constexpr u32 kRttiFactorySlotAddr = 0x10491374u;
constexpr u32 kRttiDeviceSlotAddr = 0x10492360u;
constexpr u32 kRttiArgSlotAAddr = 0x10496468u;
constexpr u32 kRttiArgSlotBAddr = 0x1049646cu;

constexpr u32 kMaxStrLen = 0x80000u;

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 loadU8(const u8* base, u32 offset) { return *addOffset(base, offset); }

inline void storeU8(u8* base, u32 offset, u8 value) { *addOffset(base, offset) = value; }

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline s32 loadS32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU32(u8* base, u32 offset, u32 value) {
    botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline u8* loadPtr(const u8* base, u32 offset) {
    const u32 addr = loadU32(base, offset);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8* loadGlobalPtr(u32 addr) {
    const u32 ptr = botw::guest_to_host<const botw::be<u32>>(addr)->get();
    return ptr != 0u ? botw::guest_to_host<u8>(ptr) : nullptr;
}

inline u8 loadGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 loadGlobalU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void storeGlobalU32(u32 addr, u32 value) {
    botw::guest_to_host<botw::be<u32>>(addr)->set(value);
}

inline f32 loadConstF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline u32 fctiwzToU32(f32 v) {
    if (std::isnan(v))
        return 0x80000000u;
    if (v >= 2147483647.0f)
        return 0x7fffffffu;
    if (v <= -2147483648.0f)
        return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(v));
}

inline void assureTermination(u8* safeStr) {
    const u32 vtableAddr = loadU32(safeStr, 4u);
    const u32 vfn = botw::guest_to_host<const botw::be<u32>>(vtableAddr + 28u)->get();
    botw::abi::call<void>(vfn, safeStr);
}

inline s32 scanLength(const u8* cstr, u8 nullCh) {
    s32 len = 0;
    const u8* cur = cstr;
    while (*cur != nullCh) {
        ++len;
        ++cur;
        if (static_cast<u32>(len) > kMaxStrLen)
            return 0;
    }
    return len;
}

inline s32 calcSafeStringLength(u8* safeStr, u8 nullCh) {
    assureTermination(safeStr);
    return scanLength(loadPtr(safeStr, 0u), nullCh);
}

inline void initBufferedString(u8* bufStr, u8* charBuf, u32 capacity, u32 finalVtable, u8 nullCh) {
    storeU32(bufStr, 0u, botw::host_to_guest(charBuf));
    storeU32(bufStr, 4u, kBufferedSafeStringVtableAddr);
    storeU32(bufStr, 8u, capacity);
    botw::abi::call<void>(0x030b0fbcu, bufStr);
    storeU8(loadPtr(bufStr, 0u), 0u, nullCh);
    storeU32(bufStr, 4u, finalVtable);
}

inline void copyIntoBufferedString(u8* dstBufStr, u8* srcStr, u8 nullCh) {
    u8* dst = loadPtr(dstBufStr, 0u);
    assureTermination(srcStr);
    u8* src = loadPtr(srcStr, 0u);
    if (dst == src)
        return;
    assureTermination(srcStr);
    s32 len = scanLength(loadPtr(srcStr, 0u), nullCh);
    const s32 cap = loadS32(dstBufStr, 8u);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(kOSBlockMoveAddr, dst, src, static_cast<u32>(len), 0u);
    storeU8(dst, static_cast<u32>(len), nullCh);
}

inline s32 findSubstring(u8* haystackStr, u8* needleStr, u8 nullCh) {
    const s32 hayLen = calcSafeStringLength(haystackStr, nullCh);
    const s32 needleLen = calcSafeStringLength(needleStr, nullCh);
    const s32 maxPos = hayLen - needleLen;
    if (maxPos < 0)
        return -1;

    const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
    botw::GuestLocal<std::array<u8, 8>> subStr;
    for (s32 pos = 0; pos <= maxPos; ++pos) {
        const u32 subPtr = loadU32(haystackStr, 0u) + static_cast<u32>(pos);
        storeU32(subStr.ptr()->data(), 0u, subPtr);
        storeU32(subStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(safeAssureFn, subStr.ptr()->data());
        assureTermination(subStr.ptr()->data());
        const u32 lhsAddr = loadU32(subStr.ptr()->data(), 0u);
        assureTermination(needleStr);
        const u32 rhsAddr = loadU32(needleStr, 0u);
        if (lhsAddr == rhsAddr || needleLen <= 0)
            return pos;

        const u8* lhs = loadPtr(subStr.ptr()->data(), 0u);
        const u8* rhs = loadPtr(needleStr, 0u);
        s32 rem = needleLen;
        if (*lhs == *rhs) {
            while (true) {
                if (*lhs == nullCh)
                    return pos;
                --rem;
                if (rem == 0)
                    return pos;
                ++lhs;
                ++rhs;
                if (*lhs != *rhs)
                    break;
            }
        }
    }
    return -1;
}

inline s32 rfindSubstring(u8* haystackStr, u8* needleStr, u8 nullCh) {
    const s32 hayLen = calcSafeStringLength(haystackStr, nullCh);
    const s32 needleLen = calcSafeStringLength(needleStr, nullCh);
    const s32 startPos = hayLen - needleLen;
    if (startPos < 0)
        return -1;

    const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
    botw::GuestLocal<std::array<u8, 8>> subStr;
    for (s32 pos = startPos; pos >= 0; --pos) {
        const u32 subPtr = loadU32(haystackStr, 0u) + static_cast<u32>(pos);
        storeU32(subStr.ptr()->data(), 0u, subPtr);
        storeU32(subStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(safeAssureFn, subStr.ptr()->data());
        assureTermination(subStr.ptr()->data());
        const u32 lhsAddr = loadU32(subStr.ptr()->data(), 0u);
        assureTermination(needleStr);
        const u32 rhsAddr = loadU32(needleStr, 0u);
        if (lhsAddr == rhsAddr || needleLen <= 0)
            return pos;

        const u8* lhs = loadPtr(subStr.ptr()->data(), 0u);
        const u8* rhs = loadPtr(needleStr, 0u);
        s32 rem = needleLen;
        if (*lhs == *rhs) {
            while (true) {
                if (*lhs == nullCh)
                    return pos;
                --rem;
                if (rem == 0)
                    return pos;
                ++lhs;
                ++rhs;
                if (*lhs != *rhs)
                    break;
            }
        }
    }
    return -1;
}

inline bool endsWithStr(u8* str, u32 suffixLiteralAddr, u8 nullCh) {
    botw::GuestLocal<std::array<u8, 8>> suffixStr;
    storeU32(suffixStr.ptr()->data(), 0u, suffixLiteralAddr);
    storeU32(suffixStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
    botw::abi::call<void>(safeAssureFn, suffixStr.ptr()->data());

    const u8* suffixPtr = loadPtr(suffixStr.ptr()->data(), 0u);
    const s32 suffixLen = scanLength(suffixPtr, nullCh);
    if (suffixLen == 0)
        return true;

    const u8* strBase = loadPtr(str, 0u);
    const s32 strLen = calcSafeStringLength(str, nullCh);
    if (strLen < suffixLen)
        return false;
    if (suffixLen <= 0)
        return true;

    const u8* cur = addOffset(strBase, static_cast<u32>(strLen - suffixLen));
    for (s32 i = 0; i < suffixLen; ++i) {
        if (cur[i] != suffixPtr[i])
            return false;
    }
    return true;
}

inline void copyLoadArgFields(u8* dstArg, u8* srcArg) {
    storeU8(dstArg, 0u, loadU8(srcArg, 0u));
    storeU32(dstArg, 4u, loadU32(srcArg, 4u));
    botw::abi::call<void>(0x030b0cb8u, addOffset(dstArg, 8u), addOffset(srcArg, 8u));
    for (u32 off = 20u; off <= 28u; ++off)
        storeU8(dstArg, off, loadU8(srcArg, off));
    for (u32 off = 32u; off <= 68u; off += 4u)
        storeU32(dstArg, off, loadU32(srcArg, off));
    botw::abi::call<void>(0x030b0cb8u, addOffset(dstArg, 72u), addOffset(srcArg, 72u));
}

inline bool checkArchiveEntryExists(u8* self, u8* loadArg, u8* queryStr, u8 nullCh) {
    botw::GuestLocal<std::array<u8, 12 + 129>> pathBuf;
    storeU32(queryStr, 0u, kEmptyStringAddr);
    storeU32(queryStr, 4u, kSafeStringVtableAddr);
    storeU32(pathBuf.ptr()->data(), 0u, botw::host_to_guest(addOffset(pathBuf.ptr()->data(), 12u)));
    storeU32(pathBuf.ptr()->data(), 4u, 0u);
    storeU32(pathBuf.ptr()->data(), 8u, 129u);
    storeU8(pathBuf.ptr()->data(), 12u, nullCh);

    u8* srcPathStr = addOffset(loadArg, 72u);
    if (loadU8(loadArg, 25u) != 0u) {
        assureTermination(srcPathStr);
        botw::abi::call<void>(0x030b19b4u, pathBuf.ptr()->data(), loadPtr(srcPathStr, 0u), -1);
        botw::abi::call<void>(0x037ed918u, self, pathBuf.ptr()->data());
        botw::GuestLocal<std::array<u8, 8>> tmpStr;
        storeU32(tmpStr.ptr()->data(), 0u, loadU32(pathBuf.ptr()->data(), 0u));
        storeU32(tmpStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(0x030b0cb8u, queryStr, tmpStr.ptr()->data());
    } else {
        botw::abi::call<void>(0x030b0cb8u, queryStr, srcPathStr);
    }

    u8* archiveDev = botw::abi::call<u8*>(0x037e61fcu, loadPtr(loadArg, 60u));
    const u32 checkFn = loadU32(loadPtr(archiveDev, 0u), 52u);
    if (botw::abi::call<u32>(checkFn, archiveDev, queryStr, 0u) != 0u)
        return true;

    const u32 checkFn2 = loadU32(loadPtr(archiveDev, 0u), 52u);
    return botw::abi::call<u32>(checkFn2, archiveDev, srcPathStr, 0u) != 0u;
}

inline void copyHandleDebugString(u8* handle, u8* tmpSafeStr, u8 nullCh) {
    botw::abi::call<void>(0x037e73b8u, handle, tmpSafeStr);
    botw::GuestLocal<std::array<u8, 12 + 32>> fixedStr;
    storeU32(fixedStr.ptr()->data(), 0u,
             botw::host_to_guest(addOffset(fixedStr.ptr()->data(), 12u)));
    storeU32(fixedStr.ptr()->data(), 4u, kBufferedSafeStringVtableAddr);
    storeU32(fixedStr.ptr()->data(), 8u, 32u);
    botw::abi::call<void>(0x030b0fbcu, fixedStr.ptr()->data());
    storeU32(fixedStr.ptr()->data(), 4u, kFixedStr32InitVtableAddr);
    copyIntoBufferedString(fixedStr.ptr()->data(), tmpSafeStr, nullCh);
    storeU32(fixedStr.ptr()->data(), 4u, kFixedStr32DoneVtableAddr);
}

} // namespace detail_037f32d8
#endif

u8* findResourceFactory(u8* self, u8* pathStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037f32d8;

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    botw::GuestLocal<std::array<u8, 12 + 256>> extBufStr;
    initBufferedString(extBufStr.ptr()->data(), addOffset(extBufStr.ptr()->data(), 12u), 256u,
                       kFixedStr256VtableAddr, nullCh);

    botw::GuestLocal<std::array<u8, 12 + 256>> copyBufStr;
    storeU32(copyBufStr.ptr()->data(), 0u,
             botw::host_to_guest(addOffset(copyBufStr.ptr()->data(), 12u)));
    storeU32(copyBufStr.ptr()->data(), 4u, 0u);
    storeU32(copyBufStr.ptr()->data(), 8u, 256u);
    storeU8(copyBufStr.ptr()->data(), 12u, nullCh);

    assureTermination(pathStr);
    botw::abi::call<void>(0x030b19b4u, copyBufStr.ptr()->data(), loadPtr(pathStr, 0u), -1);
    const u32 hasExt =
        botw::abi::call<u32>(0x037eccacu, extBufStr.ptr()->data(), copyBufStr.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> dotDotStr;
    storeU32(dotDotStr.ptr()->data(), 0u, kStrDotDotAddr);
    storeU32(dotDotStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    (void)findSubstring(extBufStr.ptr()->data(), dotDotStr.ptr()->data(), nullCh);

    if (hasExt == 0u) {
        botw::abi::call<void>(0x037fbff0u);
        return loadPtr(self, 268u);
    }

    u8* lockObj = addOffset(self, 400u);
    botw::abi::call<void>(0x030bb668u, lockObj);

    botw::GuestLocal<std::array<u8, 8>> sepStr;
    storeU32(sepStr.ptr()->data(), 0u, kStrDotSepAddr);
    storeU32(sepStr.ptr()->data(), 4u, kSafeStringVtableAddr);

    const s32 extLen = calcSafeStringLength(extBufStr.ptr()->data(), nullCh);
    const s32 endIdx = extLen + 1;

    u8* factory = nullptr;
    s32 curIdx = 0;
    botw::GuestLocal<std::array<u8, 8>> subExtStr;
    while (curIdx != endIdx) {
        const s32 curLen = calcSafeStringLength(extBufStr.ptr()->data(), nullCh);
        const u32 baseAddr = loadU32(extBufStr.ptr()->data(), 0u);
        storeU32(subExtStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        if (curIdx < 0 || curIdx > curLen)
            storeU32(subExtStr.ptr()->data(), 0u, kEmptyStringAddr);
        else
            storeU32(subExtStr.ptr()->data(), 0u, baseAddr + static_cast<u32>(curIdx));

        factory = botw::abi::call<u8*>(0x030b7cdcu, loadGlobalPtr(kGlobalResourceMgrPtrAddr),
                                       subExtStr.ptr()->data());
        if (factory != loadPtr(self, 272u)) {
            botw::abi::call<void>(0x030bb69cu, lockObj);
            return factory;
        }

        const s32 curLen2 = calcSafeStringLength(extBufStr.ptr()->data(), nullCh);
        if (curIdx < 0 || curIdx > curLen2)
            continue;

        bool matchedSep = false;
        while (true) {
            const u8 ch = loadU8(loadPtr(extBufStr.ptr()->data(), 0u), static_cast<u32>(curIdx));
            if (ch == nullCh)
                break;
            assureTermination(sepStr.ptr()->data());
            const u8* sepPtr = loadPtr(sepStr.ptr()->data(), 0u);
            for (u32 k = 0u; k <= kMaxStrLen; ++k) {
                if (sepPtr[k] == nullCh)
                    break;
                if (sepPtr[k] == ch) {
                    ++curIdx;
                    matchedSep = true;
                    break;
                }
            }
            if (matchedSep)
                break;
            ++curIdx;
        }
        if (!matchedSep)
            ++curIdx;
    }

    if (factory == loadPtr(self, 272u))
        factory = loadPtr(self, 268u);
    botw::abi::call<void>(0x030bb69cu, lockObj);
    return factory;
#else
    (void)self;
    (void)pathStr;
    return nullptr;
#endif
}

u32 requestResourceLoad(u8* self, u8* handle, u8* pathStr, u8* loadArgIn) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037f32d8;

    botw::GuestLocal<std::array<u8, 80>> loadArg;
    botw::abi::call<void>(0x037e5bfcu, loadArg.ptr()->data());
    botw::abi::call<void>(0x037ed494u, self, loadArg.ptr()->data(), pathStr, loadArgIn);

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    if (loadPtr(loadArg.ptr()->data(), 60u) != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> queryStr;
        if (!checkArchiveEntryExists(self, loadArg.ptr()->data(), queryStr.ptr()->data(), nullCh)) {
            if (loadU8(loadArg.ptr()->data(), 23u) == 0u) {
                botw::GuestLocal<botw::be<u32>> statusVal;
                statusVal.ptr()->set(1u);
                botw::abi::call<void>(0x037e5f5cu, handle, statusVal.ptr());
                botw::abi::call<void>(0x037e6bb0u, handle, loadPtr(loadArg.ptr()->data(), 68u));
                botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
                return 1u;
            }
            botw::abi::call<void>(0x037fbff0u);
            if (loadU32(self, 0x4885bcu) != 0u) {
                botw::abi::call<void>(0x037fbff0u);
                u8* argPathStr = addOffset(loadArg.ptr()->data(), 72u);
                assureTermination(argPathStr);
                botw::GuestLocal<std::array<u8, 268>> fmtStr;
                botw::abi::call<void>(0x037f3768u, fmtStr.ptr()->data(),
                                      botw::guest_to_host<const u8>(kStrRequestFallbackFmtAddr),
                                      loadPtr(argPathStr, 0u));
            }
            storeU32(loadArg.ptr()->data(), 60u, 0u);
        }
    }

    u8 hasCustomArg = 0u;
    if (loadGlobalU32(kRttiGuardArgAAddr) == 0u) {
        storeGlobalU32(kRttiGuardArgAAddr, 1u);
        storeGlobalU32(kRttiArgSlotAAddr, kRttiArgTypeInfoAddr);
    }
    if (loadArgIn != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(loadArgIn, 16u), 12u);
        if (botw::abi::call<u32>(rttiFn, loadArgIn, botw::guest_to_host<u8>(kRttiArgSlotAAddr)) !=
            0u)
            hasCustomArg = 1u;
    }

    u32 customParam = 0u;
    if (loadGlobalU32(kRttiGuardArgBAddr) == 0u) {
        storeGlobalU32(kRttiArgSlotBAddr, kRttiArgTypeInfoAddr);
        storeGlobalU32(kRttiGuardArgBAddr, 1u);
    }
    if (loadArgIn != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(loadArgIn, 16u), 12u);
        if (botw::abi::call<u32>(rttiFn, loadArgIn, botw::guest_to_host<u8>(kRttiArgSlotBAddr)) !=
            0u)
            customParam = loadU32(loadPtr(loadArgIn, 20u), 8u);
    }

    botw::GuestLocal<std::array<u8, 272>> reqData;
    u8* req = reqData.ptr()->data();
    storeU8(req, 0u, 0u);
    storeU8(req, 1u, 1u);
    storeU8(req, 2u, 0u);
    storeU32(req, 4u, 0u);
    storeU32(req, 8u, 0u);
    storeU32(req, 12u, 0u);
    storeU32(req, 16u, 0u);
    storeU32(req, 20u, 0u);
    storeU32(req, 24u, 0u);
    storeU32(req, 28u, kEmptyStringAddr);
    storeU32(req, 32u, kSafeStringVtableAddr);
    storeU32(req, 36u, kLoadReqVtableAddr);
    storeU8(req, 40u, 0u);
    storeU32(req, 44u, 0u);
    storeU32(req, 48u, 0u);
    initBufferedString(addOffset(req, 52u), addOffset(req, 64u), 128u, kFixedStr128VtableAddr,
                       nullCh);

    u8* copyArg = addOffset(req, 192u);
    botw::abi::call<void>(0x037e5bfcu, copyArg);

    storeU32(req, 4u, loadU32(self, 228u));
    storeU8(req, 0u, loadU8(loadArg.ptr()->data(), 0u));
    storeU8(req, 1u, 0u);
    storeU8(req, 2u, static_cast<u8>(loadU32(loadArg.ptr()->data(), 4u)));
    storeU32(req, 12u, botw::host_to_guest(addOffset(self, 604u)));
    storeU32(req, 20u, botw::host_to_guest(addOffset(self, 636u)));
    storeU32(req, 24u, botw::host_to_guest(addOffset(self, 620u)));
    storeU8(req, 40u, hasCustomArg);
    storeU32(req, 44u, customParam);
    storeU32(req, 48u, botw::host_to_guest(handle));

    copyIntoBufferedString(addOffset(req, 52u), addOffset(loadArg.ptr()->data(), 72u), nullCh);
    copyLoadArgFields(copyArg, loadArg.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> tagStr;
    storeU32(tagStr.ptr()->data(), 0u, kStrRequestLoadTagAddr);
    storeU32(tagStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0cb8u, addOffset(req, 28u), tagStr.ptr()->data());

    botw::GuestLocal<std::array<u8, 12>> submitArg;
    storeU32(submitArg.ptr()->data(), 0u, 0u);
    storeU32(submitArg.ptr()->data(), 4u, botw::host_to_guest(req));
    storeU32(submitArg.ptr()->data(), 8u, botw::host_to_guest(addOffset(handle, 12u)));
    botw::abi::call<void>(0x037d9294u, loadPtr(self, 244u), submitArg.ptr()->data());

    botw::abi::call<void>(0x037e5be8u, copyArg, 0u);
    if (botw::abi::call<u32>(0x037fbcf8u) != 0u)
        botw::abi::call<void>(0x037fbff0u);
    botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
    return 7u;
#else
    (void)self;
    (void)handle;
    (void)pathStr;
    (void)loadArgIn;
    return 0u;
#endif
}

u32 loadResourceSync(u8* self, u8* handle, u8* pathStr, u8* loadArgIn) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037f32d8;

    if (botw::abi::call<u32>(0x037fbcf8u) != 0u)
        botw::abi::call<void>(0x037fbff0u);

    botw::GuestLocal<std::array<u8, 80>> loadArg;
    botw::abi::call<void>(0x037e5bfcu, loadArg.ptr()->data());
    botw::abi::call<void>(0x037ed494u, self, loadArg.ptr()->data(), pathStr, loadArgIn);
    storeU8(loadArg.ptr()->data(), 0u, 1u);

    u8* curThread = botw::abi::call<u8*>(kOSGetCurrentThreadAddr,
                                         loadPtr(loadGlobalPtr(kGlobalThreadMgrPtrAddr), 96u));
    const u32 isOnTaskThread = botw::abi::call<u32>(0x037ee09cu, self, loadPtr(curThread, 128u));
    if (isOnTaskThread != 0u && botw::abi::call<u32>(0x037ee0e0u, self) != 0u) {
        botw::GuestLocal<botw::be<u32>> statusVal;
        statusVal.ptr()->set(8u);
        botw::abi::call<void>(0x037e5f5cu, handle, statusVal.ptr());
        botw::abi::call<void>(0x037e6bb0u, handle, loadPtr(loadArg.ptr()->data(), 68u));
        botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
        return 8u;
    }

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    botw::GuestLocal<std::array<u8, 8>> tmpSafeStr;
    storeU32(tmpSafeStr.ptr()->data(), 0u, 0u);
    storeU32(tmpSafeStr.ptr()->data(), 4u, 0u);
    if (loadPtr(loadArg.ptr()->data(), 60u) != nullptr) {
        if (!checkArchiveEntryExists(self, loadArg.ptr()->data(), tmpSafeStr.ptr()->data(),
                                     nullCh)) {
            if (loadU8(loadArg.ptr()->data(), 23u) == 0u) {
                botw::GuestLocal<botw::be<u32>> statusVal;
                statusVal.ptr()->set(1u);
                botw::abi::call<void>(0x037e5f5cu, handle, statusVal.ptr());
                botw::abi::call<void>(0x037e6bb0u, handle, loadPtr(loadArg.ptr()->data(), 68u));
                botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
                return 1u;
            }
            botw::abi::call<void>(0x037fbff0u);
            if (loadU32(self, 0x4885bcu) != 0u) {
                botw::abi::call<void>(0x037fbff0u);
                u8* argPathStr = addOffset(loadArg.ptr()->data(), 72u);
                assureTermination(argPathStr);
                botw::GuestLocal<std::array<u8, 268>> fmtStr;
                botw::abi::call<void>(0x037f3768u, fmtStr.ptr()->data(),
                                      botw::guest_to_host<const u8>(kStrSyncFallbackFmtAddr),
                                      loadPtr(argPathStr, 0u));
            }
            storeU32(loadArg.ptr()->data(), 60u, 0u);
        }
    }

    u32 priority = loadU8(loadArg.ptr()->data(), 7u);
    if (isOnTaskThread != 0u)
        priority = 2u;

    u8 hasCustomArg = 0u;
    if (loadGlobalU32(kRttiGuardArgAAddr) == 0u) {
        storeGlobalU32(kRttiGuardArgAAddr, 1u);
        storeGlobalU32(kRttiArgSlotAAddr, kRttiArgTypeInfoAddr);
    }
    if (loadArgIn != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(loadArgIn, 16u), 12u);
        if (botw::abi::call<u32>(rttiFn, loadArgIn, botw::guest_to_host<u8>(kRttiArgSlotAAddr)) !=
            0u)
            hasCustomArg = 1u;
    }

    u32 customParam = 0u;
    if (loadGlobalU32(kRttiGuardArgBAddr) == 0u) {
        storeGlobalU32(kRttiArgSlotBAddr, kRttiArgTypeInfoAddr);
        storeGlobalU32(kRttiGuardArgBAddr, 1u);
    }
    if (loadArgIn != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(loadArgIn, 16u), 12u);
        if (botw::abi::call<u32>(rttiFn, loadArgIn, botw::guest_to_host<u8>(kRttiArgSlotBAddr)) !=
            0u)
            customParam = loadU32(loadPtr(loadArgIn, 20u), 8u);
    }

    botw::GuestLocal<std::array<u8, 272>> reqData;
    u8* req = reqData.ptr()->data();
    storeU8(req, 0u, 0u);
    storeU8(req, 1u, 1u);
    storeU8(req, 2u, 0u);
    storeU32(req, 4u, 0u);
    storeU32(req, 8u, 0u);
    storeU32(req, 12u, 0u);
    storeU32(req, 16u, 0u);
    storeU32(req, 20u, 0u);
    storeU32(req, 24u, 0u);
    storeU32(req, 28u, kEmptyStringAddr);
    storeU32(req, 32u, kSafeStringVtableAddr);
    storeU32(req, 36u, kLoadReqVtableAddr);
    storeU8(req, 40u, 0u);
    storeU32(req, 44u, 0u);
    storeU32(req, 48u, 0u);
    initBufferedString(addOffset(req, 52u), addOffset(req, 64u), 128u, kFixedStr128VtableAddr,
                       nullCh);

    u8* copyArg = addOffset(req, 192u);
    botw::abi::call<void>(0x037e5bfcu, copyArg);

    storeU32(req, 4u, loadU32(self, 228u));
    storeU8(req, 0u, 1u);
    storeU8(req, 1u, 1u);
    storeU8(req, 2u, static_cast<u8>(priority));
    storeU32(req, 12u, botw::host_to_guest(addOffset(self, 604u)));
    storeU32(req, 20u, botw::host_to_guest(addOffset(self, 636u)));
    storeU32(req, 24u, botw::host_to_guest(addOffset(self, 620u)));
    storeU8(req, 40u, hasCustomArg);
    storeU32(req, 44u, customParam);
    storeU32(req, 48u, botw::host_to_guest(handle));

    copyIntoBufferedString(addOffset(req, 52u), addOffset(loadArg.ptr()->data(), 72u), nullCh);
    copyLoadArgFields(copyArg, loadArg.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> tagStr;
    storeU32(tagStr.ptr()->data(), 0u, kStrSyncLoadTagAddr);
    storeU32(tagStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0cb8u, addOffset(req, 28u), tagStr.ptr()->data());
    storeU32(copyArg, 4u, priority);

    u8* curThread2 = botw::abi::call<u8*>(kOSGetCurrentThreadAddr,
                                          loadPtr(loadGlobalPtr(kGlobalThreadMgrPtrAddr), 96u));
    u32 syncObjAddr = 0u;
    if (curThread2 == loadPtr(self, 228u))
        syncObjAddr = loadU32(self, 252u);

    botw::GuestLocal<std::array<u8, 12>> submitArg;
    storeU32(submitArg.ptr()->data(), 0u, syncObjAddr);
    storeU32(submitArg.ptr()->data(), 4u, botw::host_to_guest(req));
    storeU32(submitArg.ptr()->data(), 8u, botw::host_to_guest(addOffset(handle, 12u)));
    botw::abi::call<void>(0x037d9294u, loadPtr(self, 244u), submitArg.ptr()->data());
    botw::abi::call<void>(0x037e5be8u, copyArg, 0u);

    copyHandleDebugString(handle, tmpSafeStr.ptr()->data(), nullCh);
    botw::abi::call<void>(0x037e6ed4u, handle);
    copyHandleDebugString(handle, tmpSafeStr.ptr()->data(), nullCh);

    if (botw::abi::call<u32>(0x037e6bb0u, handle, loadPtr(loadArg.ptr()->data(), 68u)) == 0u) {
        const u32 st1 = botw::abi::call<u32>(0x037e6208u, handle);
        if (st1 == 5u || botw::abi::call<u32>(0x037e6208u, handle) == 6u) {
            botw::abi::call<void>(0x037fbff0u);
            botw::abi::call<void>(0x037e5f68u, handle);
            botw::GuestLocal<botw::be<u32>> statusVal;
            statusVal.ptr()->set(8u);
            botw::abi::call<void>(0x037e5f5cu, handle, statusVal.ptr());
        } else {
            (void)botw::abi::call<u32>(0x037e6208u, handle);
        }
    }

    if ((loadU32(self, 208u) & 0x400u) != 0u) {
        u8* unit = loadPtr(handle, 8u);
        const u32 unitDevice = (unit != nullptr) ? loadU32(unit, 628u) : 0u;
        if (isOnTaskThread != 0u && botw::abi::call<u32>(0x037e6208u, handle) == 4u &&
            unitDevice == loadU32(self, 0x4885b4u) &&
            botw::abi::call<u32>(0x037ed488u, self) == 0u) {
            botw::GuestLocal<std::array<u8, 8>> filterStr;
            storeU32(filterStr.ptr()->data(), 0u, kStrSyncFilterAddr);
            storeU32(filterStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            u8* argPathStr = addOffset(loadArg.ptr()->data(), 72u);
            if (findSubstring(argPathStr, filterStr.ptr()->data(), nullCh) == -1) {
                u8* argTypeStr = addOffset(loadArg.ptr()->data(), 8u);
                assureTermination(argTypeStr);
                u8* typePtr = loadPtr(argTypeStr, 0u);
                assureTermination(argPathStr);
                u8* pathPtr = loadPtr(argPathStr, 0u);
                botw::GuestLocal<std::array<u8, 268>> fmtStr;
                botw::abi::call<void>(0x037f3768u, fmtStr.ptr()->data(),
                                      botw::guest_to_host<const u8>(kStrSyncWarnFmtAddr), typePtr,
                                      pathPtr);
            }
        }
    }

    const u32 result = botw::abi::call<u32>(0x037e6208u, handle);
    botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
    return result;
#else
    (void)self;
    (void)handle;
    (void)pathStr;
    (void)loadArgIn;
    return 0u;
#endif
}

u8* loadResourceDirect(u8* self, u8* loadArgIn) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037f32d8;

    if (botw::abi::call<u32>(0x037fbcf8u) != 0u)
        botw::abi::call<void>(0x037fbff0u);

    botw::GuestLocal<std::array<u8, 80>> loadArg;
    botw::abi::call<void>(0x037e5bfcu, loadArg.ptr()->data());
    u8* argPathStr = addOffset(loadArg.ptr()->data(), 72u);
    botw::abi::call<void>(0x037ed494u, self, loadArg.ptr()->data(), argPathStr, loadArgIn);

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    u8* sharedArcDev = addOffset(self, 0x488670u);
    u8* sharedArcLock = addOffset(self, 0x4886c8u);

    if (loadPtr(loadArg.ptr()->data(), 60u) != nullptr) {
        if (loadPtr(loadArg.ptr()->data(), 52u) == nullptr) {
            botw::abi::call<void>(0x037fbff0u);
            storeU32(loadArg.ptr()->data(), 52u, botw::host_to_guest(sharedArcDev));
            botw::abi::call<void>(0x030bb668u, sharedArcLock);
        }
        if (loadPtr(loadArg.ptr()->data(), 60u) != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> queryStr;
            if (!checkArchiveEntryExists(self, loadArg.ptr()->data(), queryStr.ptr()->data(),
                                         nullCh)) {
                if (loadU8(loadArg.ptr()->data(), 23u) == 0u) {
                    if (loadPtr(loadArg.ptr()->data(), 52u) == sharedArcDev)
                        botw::abi::call<void>(0x030bb69cu, sharedArcLock);
                    botw::abi::call<void>(0x037fbff0u);
                    botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
                    return nullptr;
                }
                botw::abi::call<void>(0x037fbff0u);
                if (loadU32(self, 0x4885bcu) != 0u) {
                    botw::abi::call<void>(0x037fbff0u);
                    assureTermination(argPathStr);
                    botw::GuestLocal<std::array<u8, 268>> fmtStr;
                    botw::abi::call<void>(0x037f3768u, fmtStr.ptr()->data(),
                                          botw::guest_to_host<const u8>(kStrDirectFallbackFmtAddr),
                                          loadPtr(argPathStr, 0u));
                }
                if (loadPtr(loadArg.ptr()->data(), 52u) == sharedArcDev)
                    botw::abi::call<void>(0x030bb69cu, sharedArcLock);
                storeU32(loadArg.ptr()->data(), 52u, 0u);
                storeU32(loadArg.ptr()->data(), 60u, 0u);
            }
        }
    }

    botw::GuestLocal<std::array<u8, 12 + 135>> altPathBuf;
    initBufferedString(altPathBuf.ptr()->data(), addOffset(altPathBuf.ptr()->data(), 12u), 135u,
                       kFixedStr135VtableAddr, nullCh);

    botw::GuestLocal<std::array<u8, 8>> dotStr;
    storeU32(dotStr.ptr()->data(), 0u, kStrDirectDotAddr);
    storeU32(dotStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    const s32 dotPos = rfindSubstring(argPathStr, dotStr.ptr()->data(), nullCh);
    if (dotPos == -1) {
        if (loadPtr(loadArg.ptr()->data(), 52u) == sharedArcDev)
            botw::abi::call<void>(0x030bb69cu, sharedArcLock);
        botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 8>> extStr;
    storeU32(extStr.ptr()->data(), 0u, kEmptyStringAddr);
    storeU32(extStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    const s32 pathLen = calcSafeStringLength(argPathStr, nullCh);
    const s32 extStart = dotPos + 1;
    u32 extPtrAddr = kEmptyStringAddr;
    if (extStart >= 0 && extStart <= pathLen)
        extPtrAddr = loadU32(argPathStr, 0u) + static_cast<u32>(extStart);

    botw::GuestLocal<std::array<u8, 8>> tmpExtStr;
    storeU32(tmpExtStr.ptr()->data(), 0u, extPtrAddr);
    storeU32(tmpExtStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0cb8u, extStr.ptr()->data(), tmpExtStr.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> finalPathStr;
    storeU32(finalPathStr.ptr()->data(), 0u, loadU32(argPathStr, 0u));
    storeU32(finalPathStr.ptr()->data(), 4u, kSafeStringVtableAddr);

    u8 droppedS = 0u;
    if (loadU8(loadArg.ptr()->data(), 25u) != 0u) {
        droppedS = static_cast<u8>(botw::abi::call<u32>(
            0x037f050cu, self, argPathStr, altPathBuf.ptr()->data(), dotPos, extStr.ptr()->data()));
    }
    if (loadU8(loadPtr(altPathBuf.ptr()->data(), 0u), 0u) != nullCh)
        botw::abi::call<void>(0x030b0cb8u, finalPathStr.ptr()->data(), altPathBuf.ptr()->data());

    botw::GuestLocal<std::array<u8, 44>> unitDesc;
    u8* desc = unitDesc.ptr()->data();
    storeU8(desc, 0u, 0u);
    storeU8(desc, 1u, 0u);
    storeU8(desc, 2u, droppedS);
    storeU8(desc, 3u, loadU8(loadArg.ptr()->data(), 26u));
    storeU8(desc, 4u, loadU8(loadArg.ptr()->data(), 28u));
    storeU32(desc, 8u, 0u);
    storeU32(desc, 12u, 0u);
    storeU32(desc, 16u, 0u);
    storeU32(desc, 20u, loadU32(loadArgIn, 80u));
    storeU32(desc, 24u, botw::host_to_guest(loadArg.ptr()->data()));
    storeU32(desc, 28u, 0u);
    storeU32(desc, 32u, loadU32(loadArg.ptr()->data(), 36u));
    storeU32(desc, 36u, loadU32(finalPathStr.ptr()->data(), 0u));
    storeU32(desc, 40u, kSafeStringVtableAddr);

    botw::GuestLocal<std::array<u8, 788>> unitBuf;
    botw::abi::call<void>(0x037f4ef8u, unitBuf.ptr()->data(), desc);

    bool ok = false;
    if (botw::abi::call<u32>(0x037f9984u, unitBuf.ptr()->data(), 0u) != 0u) {
        if (botw::abi::call<u32>(0x037f573cu, unitBuf.ptr()->data()) == 0u ||
            botw::abi::call<u32>(0x037f8a5cu, unitBuf.ptr()->data(), 0u) != 0u) {
            if (botw::abi::call<u32>(0x037f5fb4u, unitBuf.ptr()->data(),
                                     loadPtr(loadArg.ptr()->data(), 68u)) != 0u) {
                ok = true;
            } else {
                botw::abi::call<void>(0x030b80f0u, loadGlobalPtr(kGlobalResourceMgrPtrAddr),
                                      loadPtr(unitBuf.ptr()->data(), 32u));
            }
        }
    }

    if (ok) {
        u8* loadedRes = loadPtr(unitBuf.ptr()->data(), 32u);
        if (loadPtr(loadArg.ptr()->data(), 52u) == sharedArcDev)
            botw::abi::call<void>(0x030bb69cu, sharedArcLock);
        if (botw::abi::call<u32>(0x037fbcf8u) != 0u)
            botw::abi::call<void>(0x037fbff0u);
        botw::abi::call<void>(0x037f5634u, unitBuf.ptr()->data(), 2u);
        botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
        return loadedRes;
    }

    if (loadPtr(loadArg.ptr()->data(), 52u) == sharedArcDev)
        botw::abi::call<void>(0x030bb69cu, sharedArcLock);
    botw::abi::call<void>(0x037fbff0u);
    botw::abi::call<void>(0x037f5634u, unitBuf.ptr()->data(), 2u);
    botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
    return nullptr;
#else
    (void)self;
    (void)loadArgIn;
    return nullptr;
#endif
}

void calcResourceHeapSize(u8* self, u8* outResult, u8* calcArg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037f32d8;

    if (outResult == nullptr || calcArg == nullptr)
        return;

    s32 align = loadS32(calcArg, 20u);
    if (loadU8(calcArg, 1u) != 0u) {
        if (align < 32)
            align = 32;
    } else {
        const s32 sign = (align < 0) ? -1 : 1;
        const u32 mask = static_cast<u32>(align >> 31);
        s32 absAlign = static_cast<s32>((static_cast<u32>(align) ^ mask) - mask);
        if (absAlign < 64)
            absAlign = 64;
        align = sign * absAlign;
    }

    u8* device = loadPtr(calcArg, 12u);
    u8* fallbackDevice = addOffset(self, 0x488618u);
    if (device == nullptr) {
        if (loadPtr(calcArg, 8u) != nullptr)
            device = fallbackDevice;
        else
            device = loadPtr(self, 0x4885b4u);
    }

    if (loadU8(calcArg, 0u) != 0u)
        return;

    if (loadGlobalU32(kRttiGuardDeviceAddr) == 0u) {
        storeGlobalU32(kRttiGuardDeviceAddr, 1u);
        storeGlobalU32(kRttiDeviceSlotAddr, kRttiDeviceTypeInfoAddr);
    }
    if (device != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(device, 80u), 12u);
        if (botw::abi::call<u32>(rttiFn, device, botw::guest_to_host<u8>(kRttiDeviceSlotAddr)) !=
                0u &&
            loadU32(calcArg, 8u) != 0u) {
            storeU32(device, 84u, loadU32(calcArg, 8u));
        }
    }

    if (loadGlobalU32(kRttiGuardDeviceAddr) == 0u) {
        storeGlobalU32(kRttiGuardDeviceAddr, 1u);
        storeGlobalU32(kRttiDeviceSlotAddr, kRttiDeviceTypeInfoAddr);
    }
    bool isArchiveDev = false;
    if (device != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(device, 80u), 12u);
        isArchiveDev = botw::abi::call<u32>(rttiFn, device,
                                            botw::guest_to_host<u8>(kRttiDeviceSlotAddr)) != 0u;
    }
    storeU32(outResult, 12u, botw::host_to_guest(device));
    if (isArchiveDev)
        storeU8(outResult, 0u, (device == fallbackDevice) ? 1u : 0u);
    else
        storeU8(outResult, 0u, (botw::host_to_guest(fallbackDevice) == 0u) ? 1u : 0u);

    const u8 isArchiveMode = loadU8(calcArg, 1u);
    const u32 fixedSize = loadU32(calcArg, 4u);
    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);

    botw::GuestLocal<std::array<u8, 8>> filePathStr;
    storeU32(filePathStr.ptr()->data(), 0u, loadU32(calcArg, 24u));
    storeU32(filePathStr.ptr()->data(), 4u, kSafeStringVtableAddr);

    if (fixedSize != 0u) {
        botw::GuestLocal<std::array<u8, 28>> reqArg;
        botw::GuestLocal<std::array<u8, 8>> emptyTag;
        storeU32(reqArg.ptr()->data(), 0u, 0u);
        storeU32(reqArg.ptr()->data(), 4u, fixedSize);
        storeU32(reqArg.ptr()->data(), 8u, 0u);
        storeU32(reqArg.ptr()->data(), 12u, loadU32(calcArg, 16u));
        storeU32(reqArg.ptr()->data(), 16u, 0u);
        storeU32(reqArg.ptr()->data(), 20u, kEmptyStringAddr);
        storeU32(reqArg.ptr()->data(), 24u, kSafeStringVtableAddr);
        storeU32(emptyTag.ptr()->data(), 0u, kStrEmptyCalcTagAddr);
        storeU32(emptyTag.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(0x030b0cb8u, addOffset(reqArg.ptr()->data(), 20u),
                              emptyTag.ptr()->data());
        storeU32(reqArg.ptr()->data(), 16u, static_cast<u32>(align));

        const u32 heapSize = botw::abi::call<u32>(0x037f1770u, self, reqArg.ptr()->data());
        storeU32(outResult, 8u, loadU32(calcArg, 4u));
        storeU32(outResult, 4u, heapSize);

        botw::GuestLocal<std::array<u8, 8>> specialStr;
        storeU32(specialStr.ptr()->data(), 0u, kStrSpecialPathAddr);
        storeU32(specialStr.ptr()->data(), 4u, kSafeStringVtableAddr);
        if (findSubstring(addOffset(calcArg, 32u), specialStr.ptr()->data(), nullCh) != -1) {
            storeU32(outResult, 8u, loadU32(calcArg, 4u));
            storeU32(outResult, 4u, loadU32(calcArg, 4u));
        }
        return;
    }

    u8* queryDev = loadPtr(calcArg, 12u);
    if (queryDev == nullptr)
        queryDev = loadPtr(calcArg, 8u);
    const u32 presetSize =
        botw::abi::call<u32>(0x037efcd8u, self, addOffset(calcArg, 32u), queryDev);
    if (presetSize == 0u) {
        botw::GuestLocal<std::array<u8, 12 + 256>> extBufStr;
        initBufferedString(extBufStr.ptr()->data(), addOffset(extBufStr.ptr()->data(), 12u), 256u,
                           kFixedStr256VtableAddr, nullCh);

        botw::GuestLocal<std::array<u8, 12 + 256>> copyBufStr;
        storeU32(copyBufStr.ptr()->data(), 0u,
                 botw::host_to_guest(addOffset(copyBufStr.ptr()->data(), 12u)));
        storeU32(copyBufStr.ptr()->data(), 4u, 0u);
        storeU32(copyBufStr.ptr()->data(), 8u, 256u);
        storeU8(copyBufStr.ptr()->data(), 12u, nullCh);

        u8* canonPathStr = addOffset(calcArg, 32u);
        assureTermination(canonPathStr);
        botw::abi::call<void>(0x030b19b4u, copyBufStr.ptr()->data(), loadPtr(canonPathStr, 0u), -1);
        botw::abi::call<void>(0x037eccacu, extBufStr.ptr()->data(), copyBufStr.ptr()->data());

        u32 fileSize = loadU32(calcArg, 4u);
        if (fileSize == 0u) {
            botw::GuestLocal<std::array<u8, 8>> extCheckStr;
            storeU32(extCheckStr.ptr()->data(), 0u, kStrExtCheckAddr);
            storeU32(extCheckStr.ptr()->data(), 4u, kSafeStringVtableAddr);
            assureTermination(extBufStr.ptr()->data());
            assureTermination(extBufStr.ptr()->data());
            const u32 lhsAddr = loadU32(extBufStr.ptr()->data(), 0u);
            assureTermination(extCheckStr.ptr()->data());
            const u32 rhsAddr = loadU32(extCheckStr.ptr()->data(), 0u);
            if (lhsAddr != rhsAddr) {
                const u8* lhs = loadPtr(extBufStr.ptr()->data(), 0u);
                const u8* rhs = loadPtr(extCheckStr.ptr()->data(), 0u);
                for (u32 k = 0u; k <= kMaxStrLen; ++k) {
                    if (lhs[k] != rhs[k] || lhs[k] == nullCh)
                        break;
                }
            }
            fileSize = loadU32(calcArg, 4u);
        }

        botw::GuestLocal<botw::be<u32>> outFileSize;
        outFileSize.ptr()->set(0u);
        botw::GuestLocal<std::array<u8, 28>> reqArg;
        storeU32(reqArg.ptr()->data(), 0u, botw::host_to_guest(outFileSize.ptr()));
        storeU32(reqArg.ptr()->data(), 4u, fileSize);
        storeU32(reqArg.ptr()->data(), 8u, botw::host_to_guest(device));
        storeU32(reqArg.ptr()->data(), 12u, loadU32(calcArg, 16u));
        storeU32(reqArg.ptr()->data(), 16u, 0u);
        storeU32(reqArg.ptr()->data(), 20u, kEmptyStringAddr);
        storeU32(reqArg.ptr()->data(), 24u, kSafeStringVtableAddr);
        botw::abi::call<void>(0x030b0cb8u, addOffset(reqArg.ptr()->data(), 20u),
                              filePathStr.ptr()->data());
        storeU32(reqArg.ptr()->data(), 16u, static_cast<u32>(align));

        if (isArchiveMode != 0u) {
            botw::GuestLocal<botw::be<u32>> arcSize;
            arcSize.ptr()->set(0u);
            botw::abi::call<void>(0x037f0950u, self, arcSize.ptr(), filePathStr.ptr()->data(),
                                  device);
            storeU32(reqArg.ptr()->data(), 4u, arcSize.ptr()->get());
        }

        const u32 heapSize = botw::abi::call<u32>(0x037f1770u, self, reqArg.ptr()->data());
        if (heapSize != 0u) {
            storeU32(outResult, 8u, outFileSize.ptr()->get());
            storeU32(outResult, 4u, heapSize);
        }
        return;
    }

    if (loadU32(calcArg, 4u) != 0u) {
        storeU32(outResult, 8u, loadU32(calcArg, 4u));
    } else if (loadU8(loadGlobalPtr(kGlobalFlagsObjPtrAddr), 789u) == 0u) {
        const bool match = endsWithStr(filePathStr.ptr()->data(), kStrSuffixAAddr, nullCh) ||
                           endsWithStr(filePathStr.ptr()->data(), kStrSuffixBAddr, nullCh);
        if (match) {
            botw::GuestLocal<botw::be<u32>> fileSizeOut;
            fileSizeOut.ptr()->set(0u);
            if (botw::abi::call<u32>(0x030971d4u, device, fileSizeOut.ptr(),
                                     filePathStr.ptr()->data()) == 0u) {
                storeU32(outResult, 8u, 0u);
                storeU32(outResult, 4u, 0u);
                return;
            }
        }
    }

    u8* factory = loadPtr(calcArg, 16u);
    if (loadGlobalU32(kRttiGuardFactoryAddr) == 0u) {
        storeGlobalU32(kRttiGuardFactoryAddr, 1u);
        storeGlobalU32(kRttiFactorySlotAddr, kRttiFactoryTypeInfoAddr);
    }
    u32 minSize = 0u;
    bool isCustomFactory = false;
    if (factory != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(factory, 76u), 12u);
        isCustomFactory = botw::abi::call<u32>(rttiFn, factory,
                                               botw::guest_to_host<u8>(kRttiFactorySlotAddr)) != 0u;
    }
    if (isCustomFactory) {
        u8* fact2 = loadPtr(calcArg, 16u);
        const u32 extraFn = loadU32(loadPtr(fact2, 76u), 68u);
        const u32 extra = botw::abi::call<u32>(extraFn, fact2);
        minSize = extra + loadU32(outResult, 8u) + 228u;
    } else {
        minSize = loadU32(outResult, 8u) + 248u;
    }

    u32 finalHeapSize = 0u;
    if (minSize > presetSize) {
        botw::abi::call<void>(0x037fbff0u);
        const u32 rawSum = minSize + static_cast<u32>(align) + 4u;
        const f32 sumF = static_cast<f32>(static_cast<f64>(rawSum));
        const f32 twoPow31 = loadConstF32(kConstTwoPow31Addr);
        if (sumF < twoPow31)
            finalHeapSize = fctiwzToU32(sumF);
        else
            finalHeapSize = fctiwzToU32(sumF - twoPow31) + 0x80000000u;
    } else {
        finalHeapSize = presetSize + static_cast<u32>(align) + 4u;
    }
    storeU32(outResult, 4u, finalHeapSize);
#else
    (void)self;
    (void)outResult;
    (void)calcArg;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037ecfc4, &ksys::findResourceFactory);
BOTW_EXPORT(0x037edb2c, &ksys::requestResourceLoad);
BOTW_EXPORT(0x037ee13c, &ksys::loadResourceSync);
BOTW_EXPORT(0x037f0eb8, &ksys::loadResourceDirect);
BOTW_EXPORT(0x037f19f0, &ksys::calcResourceHeapSize);
