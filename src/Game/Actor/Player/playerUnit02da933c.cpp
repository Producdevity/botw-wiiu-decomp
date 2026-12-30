#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_playerUnit02da933c {

constexpr u32 kFnGetCurrentNameStr = 0x02c4fe90u;
constexpr u32 kFnGetDefaultAngle = 0x02e1ae2cu;
constexpr u32 kFnGetDefaultPos = 0x02e1ae4cu;
constexpr u32 kFnBufferedStrFormat = 0x030b0e10u;
constexpr u32 kFnBufferedStrInit = 0x030b0fbcu;
constexpr u32 kFnGetResourceHandle = 0x033217f4u;
constexpr u32 kFnIsResLoaded = 0x037e5f50u;
constexpr u32 kFnIsResReady = 0x037e6128u;
constexpr u32 kFnGetResData = 0x037e61a8u;
constexpr u32 kFnByamlIterCtor = 0x0396bd98u;
constexpr u32 kFnByamlIterFromData = 0x0396bdd8u;
constexpr u32 kFnByamlIsValid = 0x0396bf60u;
constexpr u32 kFnByamlTryGetIterByKey = 0x0396c2bcu;
constexpr u32 kFnByamlTryGetStrByKey = 0x0396c384u;
constexpr u32 kFnByamlTryGetIterByIdx = 0x0396c904u;
constexpr u32 kFnByamlGetSize = 0x0396ce3cu;
constexpr u32 kFnByamlTryGetVec3 = 0x0396d888u;
constexpr u32 kFnOsBlockMove = 0x04004fd0u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kRttiByamlResTag = 0x101e8c44u;
constexpr u32 kFixedStr255Vtable = 0x101e8cecu;

constexpr u32 kStrKeyNameA = 0x101e8d24u;
constexpr u32 kStrKeyValA = 0x101e8d2cu;
constexpr u32 kStrKeySectionA = 0x101e8d30u;
constexpr u32 kConstMaxDistAddr = 0x101e8d3cu;
constexpr u32 kConstZeroAddr = 0x101e8d40u;
constexpr u32 kConstHalfAddr = 0x101e8d44u;
constexpr u32 kConstThreeAddr = 0x101e8d48u;
constexpr u32 kStrKeyNameB = 0x101e8d4cu;
constexpr u32 kStrKeyValB = 0x101e8d54u;
constexpr u32 kStrKeyPosB = 0x101e8d58u;
constexpr u32 kStrKeySectionB = 0x101e8d64u;
constexpr u32 kStrCurrentPrefix = 0x101e8d70u;
constexpr u32 kStrOutPrefix = 0x101e8d78u;

constexpr u32 kStrKeyEntryName = 0x101e8d84u;
constexpr u32 kStrKeyEntrySub = 0x101e8d8cu;
constexpr u32 kStrKeyEntryRot = 0x101e8d90u;
constexpr u32 kStrFmtMissing = 0x101e8d98u;
constexpr u32 kStrKeyEntryPos = 0x101e8db8u;
constexpr u32 kStrKeySectionC = 0x101e8dc4u;
constexpr u32 kStrDefaultSubKey = 0x101e8dd0u;

constexpr u32 kRttiByamlInitFlagAddr = 0x10485eecu;
constexpr u32 kRttiByamlHolderAddr = 0x104868ecu;
constexpr u32 kEmptySafeStringPtrAddr = 0x10549fecu;

constexpr s32 kMaxSafeStrScan = 0x80000;

struct SafeStringView {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

struct FixedSafeString256 {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
    botw::be<s32> capacity;
    std::array<u8, 256> buffer;
};

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* base, u32 offset) {
    u8 val = 0;
    std::memcpy(&val, guestOffset(base, offset), sizeof(val));
    return val;
}

inline void writeU8(u8* base, u32 offset, u8 val) {
    std::memcpy(guestOffset(base, offset), &val, sizeof(val));
}

inline u32 readU32(const u8* base, u32 offset) {
    botw::be<u32> val{};
    std::memcpy(&val, guestOffset(base, offset), sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, u32 offset) { return static_cast<s32>(readU32(base, offset)); }

inline void writeU32(u8* base, u32 offset, u32 val) {
    botw::be<u32> beVal = val;
    std::memcpy(guestOffset(base, offset), &beVal, sizeof(beVal));
}

inline f32 readF32(const u8* base, u32 offset) {
    botw::be<f32> val{};
    std::memcpy(&val, guestOffset(base, offset), sizeof(val));
    return static_cast<f32>(val);
}

inline void writeF32(u8* base, u32 offset, f32 val) {
    botw::be<f32> beVal = val;
    std::memcpy(guestOffset(base, offset), &beVal, sizeof(beVal));
}

inline f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 corr = -std::fma(estSq, x, -three);
    return corr * halfEst;
}

inline void callSafeStrTerm(u8* strObj) {
    const u32 vtable = readU32(strObj, 4);
    const u32 fnAddr = readU32(guestPtr(vtable), 0x1c);
    botw::abi::call<void>(fnAddr, strObj);
}

inline u32 callRttiCheck(u8* obj, u32 rttiHolderAddr) {
    const u32 vtable = readU32(obj, 0);
    const u32 fnAddr = readU32(guestPtr(vtable), 0x0c);
    return botw::abi::call<u32>(fnAddr, obj, guestPtr(rttiHolderAddr));
}

inline s32 calcSafeStrLenAfterTerm(u8* strObj, u8 emptyChar) {
    const u8* cursor = guestPtr(readU32(strObj, 0));
    if (readU8(cursor, 0) == emptyChar)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        cursor = guestOffset(cursor, 1);
        if (len > kMaxSafeStrScan)
            return 0;
        if (readU8(cursor, 0) == emptyChar)
            return len;
    }
}

inline s32 calcSafeStrLen(u8* strObj, u8 emptyChar) {
    callSafeStrTerm(strObj);
    return calcSafeStrLenAfterTerm(strObj, emptyChar);
}

inline bool safeStrEquals(u8* lhs, u8* rhs, u8 emptyChar) {
    callSafeStrTerm(lhs);
    callSafeStrTerm(lhs);
    const u32 lhsPre = readU32(lhs, 0);
    callSafeStrTerm(rhs);
    const u32 rhsAddr = readU32(rhs, 0);
    if (lhsPre == rhsAddr)
        return true;

    const u8* lhsPtr = guestPtr(readU32(lhs, 0));
    const u8* rhsPtr = guestPtr(rhsAddr);
    for (s32 i = 0; i < kMaxSafeStrScan + 1; ++i) {
        const u8 lc = readU8(lhsPtr, static_cast<u32>(i));
        const u8 rc = readU8(rhsPtr, static_cast<u32>(i));
        if (lc != rc)
            return false;
        if (lc == emptyChar)
            return true;
    }
    return false;
}

inline bool safeStrEqualsLiteral(u8* lhs, u32 literalAddr, u8 emptyChar) {
    botw::GuestLocal<SafeStringView> litView;
    litView.ptr()->cstr = literalAddr;
    litView.ptr()->vtable = kSafeStringVtable;
    return safeStrEquals(lhs, reinterpret_cast<u8*>(litView.ptr()), emptyChar);
}

inline void copySafeStrToBuffered(u8* dstBuffered, u8* srcView, u32 termFn, u8 emptyChar) {
    const u32 dstAddr = readU32(dstBuffered, 0);
    botw::abi::call<void>(termFn, srcView);
    const u32 srcAddr = readU32(srcView, 0);
    if (dstAddr == srcAddr)
        return;

    s32 copyLen = calcSafeStrLen(srcView, emptyChar);
    const s32 cap = readS32(dstBuffered, 8);
    if (copyLen >= cap)
        copyLen = cap - 1;
    botw::abi::call<void>(kFnOsBlockMove, guestPtr(dstAddr), guestPtr(srcAddr),
                          static_cast<u32>(copyLen), 0u);
    writeU8(guestPtr(dstAddr), static_cast<u32>(copyLen), emptyChar);
}

inline void appendSafeStrToBuffered(u8* dstBuffered, u8* srcSafeStr, u8 emptyChar) {
    const u32 dstAddr = readU32(dstBuffered, 0);
    const s32 curLen = calcSafeStrLen(dstBuffered, emptyChar);
    const s32 appendPos = (curLen < 0) ? 0 : curLen;

    s32 srcLen = calcSafeStrLen(srcSafeStr, emptyChar);
    const s32 avail = readS32(dstBuffered, 8) - appendPos;
    if (srcLen >= avail)
        srcLen = avail - 1;

    if (srcLen > 0) {
        callSafeStrTerm(srcSafeStr);
        botw::abi::call<void>(kFnOsBlockMove, guestPtr(dstAddr + static_cast<u32>(appendPos)),
                              guestPtr(readU32(srcSafeStr, 0)), static_cast<u32>(srcLen), 0u);
        if (appendPos + srcLen > curLen)
            writeU8(guestPtr(dstAddr), static_cast<u32>(appendPos + srcLen), emptyChar);
    }
}

inline bool startsWithGuestStr(const u8* text, const u8* prefix, u8 emptyChar) {
    u8 p = readU8(prefix, 0);
    if (p == emptyChar)
        return true;
    u32 idx = 0;
    while (true) {
        if (readU8(text, idx) != p)
            return false;
        ++idx;
        p = readU8(prefix, idx);
        if (p == emptyChar)
            return true;
    }
}

inline bool tryOpenByamlRoot(u8* handlePtr, u8* rootIter) {
    u8* res = botw::abi::call<u8*>(kFnGetResourceHandle, handlePtr);
    if (!res)
        return false;
    if (botw::abi::call<u32>(kFnIsResLoaded, res) == 0)
        return false;
    if (botw::abi::call<u32>(kFnIsResReady, res) == 0)
        return false;

    u8* dataObj = botw::abi::call<u8*>(kFnGetResData, res);
    if (readU32(guestPtr(kRttiByamlInitFlagAddr), 0) == 0) {
        writeU32(guestPtr(kRttiByamlInitFlagAddr), 0, 1u);
        writeU32(guestPtr(kRttiByamlHolderAddr), 0, kRttiByamlResTag);
    }
    if (!dataObj)
        return false;
    if (callRttiCheck(dataObj, kRttiByamlHolderAddr) == 0)
        return false;

    botw::abi::call<void>(kFnByamlIterFromData, rootIter, guestPtr(readU32(dataObj, 4)));
    return botw::abi::call<u32>(kFnByamlIsValid, rootIter) != 0;
}

} // namespace detail_playerUnit02da933c
#endif

bool findByamlMatchingEntry(u8* self, u8* queryStr, u8* outValue, u8* outName) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02da933c;

    botw::GuestLocal<std::array<u8, 8>> rootIter;
    if (!tryOpenByamlRoot(guestOffset(self, 0x11c), rootIter.ptr()->data()))
        return false;

    botw::GuestLocal<std::array<u8, 8>> listIter;
    botw::abi::call<void>(kFnByamlIterCtor, listIter.ptr()->data());
    botw::abi::call<void>(kFnByamlTryGetIterByKey, rootIter.ptr()->data(), listIter.ptr()->data(),
                          guestPtr(kStrKeySectionA));
    if (botw::abi::call<u32>(kFnByamlIsValid, listIter.ptr()->data()) == 0)
        return false;

    const s32 count = botw::abi::call<s32>(kFnByamlGetSize, listIter.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> elemIter;
    botw::abi::call<void>(kFnByamlIterCtor, elemIter.ptr()->data());

    botw::GuestLocal<botw::be<u32>> entryNamePtr;
    botw::GuestLocal<botw::be<u32>> entryValPtr;
    *entryNamePtr.ptr() = 0u;
    *entryValPtr.ptr() = 0u;

    if (count <= 0)
        return false;

    const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
    botw::GuestLocal<SafeStringView> entryView;
    botw::GuestLocal<SafeStringView> copyView;

    for (s32 i = 0; i < count; ++i) {
        botw::abi::call<void>(kFnByamlTryGetIterByIdx, listIter.ptr()->data(),
                              elemIter.ptr()->data(), static_cast<u32>(i));
        if (botw::abi::call<u32>(kFnByamlIsValid, elemIter.ptr()->data()) == 0)
            continue;

        if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(), entryNamePtr.ptr(),
                                 guestPtr(kStrKeyNameA)) == 0) {
            continue;
        }

        const u32 termFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
        entryView.ptr()->cstr = static_cast<u32>(*entryNamePtr.ptr());
        entryView.ptr()->vtable = kSafeStringVtable;
        botw::abi::call<void>(termFn, reinterpret_cast<u8*>(entryView.ptr()));
        const s32 entryLen =
            calcSafeStrLenAfterTerm(reinterpret_cast<u8*>(entryView.ptr()), emptyChar);
        const s32 queryLen = calcSafeStrLen(queryStr, emptyChar);
        if (entryLen < queryLen)
            continue;

        auto checkCharAt = [&](s32 pos) -> bool {
            const s32 curLen = calcSafeStrLen(queryStr, emptyChar);
            const u8* queryBuf = guestPtr(readU32(queryStr, 0));
            const u8* entryBuf = guestPtr(static_cast<u32>(*entryNamePtr.ptr()));
            const u8 expected = (curLen < pos) ? readU8(guestPtr(kEmptyCharAddr), 0)
                                               : readU8(queryBuf, static_cast<u32>(pos));
            return readU8(entryBuf, static_cast<u32>(pos)) == expected;
        };

        if (!checkCharAt(8) || !checkCharAt(9) || !checkCharAt(10))
            continue;

        const u8* queryBuf = guestPtr(readU32(queryStr, 0));
        const u8* entryBuf = guestPtr(static_cast<u32>(entryView.ptr()->cstr));
        if (!startsWithGuestStr(entryBuf, queryBuf, emptyChar))
            continue;

        if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(), entryValPtr.ptr(),
                                 guestPtr(kStrKeyValA)) == 0) {
            continue;
        }

        const u32 copyTermFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
        copyView.ptr()->cstr = static_cast<u32>(*entryValPtr.ptr());
        copyView.ptr()->vtable = kSafeStringVtable;
        copySafeStrToBuffered(outValue, reinterpret_cast<u8*>(copyView.ptr()), copyTermFn,
                              emptyChar);

        copyView.ptr()->cstr = static_cast<u32>(*entryNamePtr.ptr());
        copyView.ptr()->vtable = kSafeStringVtable;
        copySafeStrToBuffered(outName, reinterpret_cast<u8*>(copyView.ptr()), copyTermFn,
                              emptyChar);
        return true;
    }

    return false;
#else
    (void)self;
    (void)queryStr;
    (void)outValue;
    (void)outName;
    return false;
#endif
}

bool findNearestByamlEntry(u8* self, u8* prefixStr, const u8* targetPos, u8* outValue,
                           u8* outName) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02da933c;

    botw::GuestLocal<std::array<u8, 8>> rootIter;
    if (!tryOpenByamlRoot(guestOffset(self, 0x11c), rootIter.ptr()->data()))
        return false;

    botw::GuestLocal<std::array<u8, 8>> listIter;
    botw::abi::call<void>(kFnByamlIterCtor, listIter.ptr()->data());
    botw::abi::call<void>(kFnByamlTryGetIterByKey, rootIter.ptr()->data(), listIter.ptr()->data(),
                          guestPtr(kStrKeySectionB));

    f32 bestDist = readF32(guestPtr(kConstMaxDistAddr), 0);
    bool found = false;
    if (botw::abi::call<u32>(kFnByamlIsValid, listIter.ptr()->data()) == 0)
        return false;

    const s32 count = botw::abi::call<s32>(kFnByamlGetSize, listIter.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> elemIter;
    botw::abi::call<void>(kFnByamlIterCtor, elemIter.ptr()->data());

    botw::GuestLocal<botw::be<u32>> entryNamePtr;
    botw::GuestLocal<botw::be<u32>> entryValPtr;
    *entryNamePtr.ptr() = 0u;
    *entryValPtr.ptr() = 0u;

    if (count <= 0)
        return false;

    const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
    const f32 fZero = readF32(guestPtr(kConstZeroAddr), 0);
    botw::GuestLocal<std::array<botw::be<f32>, 3>> posVec;
    botw::GuestLocal<SafeStringView> copyView;

    for (s32 i = 0; i < count; ++i) {
        botw::abi::call<void>(kFnByamlTryGetIterByIdx, listIter.ptr()->data(),
                              elemIter.ptr()->data(), static_cast<u32>(i));
        if (botw::abi::call<u32>(kFnByamlIsValid, elemIter.ptr()->data()) == 0)
            continue;

        if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(), entryNamePtr.ptr(),
                                 guestPtr(kStrKeyNameB)) == 0) {
            continue;
        }

        const u8* prefixBuf = guestPtr(readU32(prefixStr, 0));
        const u8* entryBuf = guestPtr(static_cast<u32>(*entryNamePtr.ptr()));
        if (!startsWithGuestStr(entryBuf, prefixBuf, emptyChar))
            continue;

        if (botw::abi::call<u32>(kFnByamlTryGetVec3, posVec.ptr()->data(), elemIter.ptr()->data(),
                                 guestPtr(kStrKeyPosB)) == 0) {
            continue;
        }

        const f32 dz = static_cast<f32>((*posVec.ptr())[2]) - readF32(targetPos, 8);
        const f32 dx = static_cast<f32>((*posVec.ptr())[0]) - readF32(targetPos, 0);
        const f32 dzSq = dz * dz;
        const f32 distSq = std::fma(dx, dx, dzSq);

        f32 dist = 0.0f;
        if (distSq > fZero) {
            const f32 cThree = readF32(guestPtr(kConstThreeAddr), 0);
            const f32 cHalf = readF32(guestPtr(kConstHalfAddr), 0);
            dist = invSqrt(distSq, cHalf, cThree) * distSq;
        } else {
            dist = fZero * distSq;
        }

        if (!(bestDist > dist))
            continue;

        bestDist = dist;
        if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(), entryValPtr.ptr(),
                                 guestPtr(kStrKeyValB)) == 0) {
            continue;
        }

        const u32 termFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
        copyView.ptr()->cstr = static_cast<u32>(*entryValPtr.ptr());
        copyView.ptr()->vtable = kSafeStringVtable;
        copySafeStrToBuffered(outValue, reinterpret_cast<u8*>(copyView.ptr()), termFn, emptyChar);

        copyView.ptr()->cstr = static_cast<u32>(*entryNamePtr.ptr());
        copyView.ptr()->vtable = kSafeStringVtable;
        copySafeStrToBuffered(outName, reinterpret_cast<u8*>(copyView.ptr()), termFn, emptyChar);
        found = true;
    }

    return found;
#else
    (void)self;
    (void)prefixStr;
    (void)targetPos;
    (void)outValue;
    (void)outName;
    return false;
#endif
}

bool buildPrefixedNameFromCurrent(u8* self, u8* outStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02da933c;

    u8* curName = botw::abi::call<u8*>(kFnGetCurrentNameStr, self);
    botw::GuestLocal<SafeStringView> prefixView;
    prefixView.ptr()->cstr = kStrCurrentPrefix;
    prefixView.ptr()->vtable = kSafeStringVtable;

    callSafeStrTerm(curName);
    const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
    const s32 hayLen = calcSafeStrLenAfterTerm(curName, emptyChar);
    const s32 needleLen = calcSafeStrLen(reinterpret_cast<u8*>(prefixView.ptr()), emptyChar);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0)
        return false;

    const u32 termFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
    botw::GuestLocal<SafeStringView> subView;
    s32 matchPos = -1;
    for (s32 pos = 0; pos <= maxStart; ++pos) {
        subView.ptr()->cstr = readU32(curName, 0) + static_cast<u32>(pos);
        subView.ptr()->vtable = kSafeStringVtable;
        botw::abi::call<void>(termFn, reinterpret_cast<u8*>(subView.ptr()));
        callSafeStrTerm(reinterpret_cast<u8*>(subView.ptr()));
        const u32 subAddr = static_cast<u32>(subView.ptr()->cstr);
        callSafeStrTerm(reinterpret_cast<u8*>(prefixView.ptr()));
        const u32 needleAddr = static_cast<u32>(prefixView.ptr()->cstr);

        if (subAddr == needleAddr || needleLen <= 0) {
            matchPos = pos;
            break;
        }

        const u8* subPtr = guestPtr(static_cast<u32>(subView.ptr()->cstr));
        const u8* needlePtr = guestPtr(needleAddr);
        bool matched = true;
        s32 remaining = needleLen;
        u32 idx = 0;
        while (true) {
            const u8 sc = readU8(subPtr, idx);
            const u8 nc = readU8(needlePtr, idx);
            if (sc != nc) {
                matched = false;
                break;
            }
            if (sc == emptyChar)
                break;
            --remaining;
            if (remaining == 0)
                break;
            ++idx;
        }
        if (matched) {
            matchPos = pos;
            break;
        }
    }

    if (matchPos != 0)
        return false;

    callSafeStrTerm(curName);
    const u32 curAddr = readU32(curName, 0);
    const s32 curLen = calcSafeStrLenAfterTerm(curName, emptyChar);
    const u32 tailAddr =
        (curLen < 7) ? readU32(guestPtr(kEmptySafeStringPtrAddr), 0) : (curAddr + 7u);

    botw::GuestLocal<SafeStringView> tailView;
    tailView.ptr()->cstr = tailAddr;
    tailView.ptr()->vtable = kSafeStringVtable;

    const u32 outTermFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
    prefixView.ptr()->cstr = kStrOutPrefix;
    prefixView.ptr()->vtable = kSafeStringVtable;
    copySafeStrToBuffered(outStr, reinterpret_cast<u8*>(prefixView.ptr()), outTermFn, emptyChar);
    appendSafeStrToBuffered(outStr, reinterpret_cast<u8*>(tailView.ptr()), emptyChar);
    return true;
#else
    (void)self;
    (void)outStr;
    return false;
#endif
}

bool findByamlEntryPosRot(u8* self, u8* keyStr, u8* outPosRot, u8* resHandle, u8* subKeyStr) {
    (void)self;
#if BOTW_GUEST_LAYOUT
    using namespace detail_playerUnit02da933c;

    botw::GuestLocal<std::array<u8, 8>> rootIter;
    if (!tryOpenByamlRoot(resHandle, rootIter.ptr()->data()))
        return false;

    botw::GuestLocal<std::array<u8, 8>> listIter;
    botw::abi::call<void>(kFnByamlIterCtor, listIter.ptr()->data());
    botw::abi::call<void>(kFnByamlTryGetIterByKey, rootIter.ptr()->data(), listIter.ptr()->data(),
                          guestPtr(kStrKeySectionC));

    if (botw::abi::call<u32>(kFnByamlIsValid, listIter.ptr()->data()) != 0) {
        const s32 count = botw::abi::call<s32>(kFnByamlGetSize, listIter.ptr()->data());
        botw::GuestLocal<std::array<u8, 8>> elemIter;
        botw::abi::call<void>(kFnByamlIterCtor, elemIter.ptr()->data());

        botw::GuestLocal<botw::be<u32>> entryNamePtr;
        botw::GuestLocal<botw::be<u32>> entrySubPtr;
        *entryNamePtr.ptr() = 0u;
        *entrySubPtr.ptr() = 0u;

        if (count > 0) {
            const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
            botw::GuestLocal<SafeStringView> cmpView;
            botw::GuestLocal<std::array<botw::be<u32>, 3>> posVec;
            botw::GuestLocal<std::array<botw::be<u32>, 3>> rotVec;

            for (s32 i = 0; i < count; ++i) {
                botw::abi::call<void>(kFnByamlTryGetIterByIdx, listIter.ptr()->data(),
                                      elemIter.ptr()->data(), static_cast<u32>(i));
                if (botw::abi::call<u32>(kFnByamlIsValid, elemIter.ptr()->data()) == 0)
                    continue;

                if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(),
                                         entryNamePtr.ptr(), guestPtr(kStrKeyEntryName)) == 0) {
                    continue;
                }

                cmpView.ptr()->cstr = static_cast<u32>(*entryNamePtr.ptr());
                cmpView.ptr()->vtable = kSafeStringVtable;
                if (!safeStrEquals(keyStr, reinterpret_cast<u8*>(cmpView.ptr()), emptyChar))
                    continue;

                if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(),
                                         entrySubPtr.ptr(), guestPtr(kStrKeyEntrySub)) == 0) {
                    continue;
                }

                if (subKeyStr) {
                    cmpView.ptr()->cstr = static_cast<u32>(*entrySubPtr.ptr());
                    cmpView.ptr()->vtable = kSafeStringVtable;
                    if (!safeStrEquals(subKeyStr, reinterpret_cast<u8*>(cmpView.ptr()), emptyChar))
                        continue;
                }

                if (botw::abi::call<u32>(kFnByamlTryGetVec3, posVec.ptr()->data(),
                                         elemIter.ptr()->data(), guestPtr(kStrKeyEntryPos)) == 0) {
                    continue;
                }

                if (botw::abi::call<u32>(kFnByamlTryGetVec3, rotVec.ptr()->data(),
                                         elemIter.ptr()->data(), guestPtr(kStrKeyEntryRot)) == 0) {
                    continue;
                }

                writeU32(outPosRot, 4, static_cast<u32>((*posVec.ptr())[1]));
                writeU32(outPosRot, 8, static_cast<u32>((*posVec.ptr())[2]));
                writeU32(outPosRot, 20, static_cast<u32>((*rotVec.ptr())[2]));
                writeU32(outPosRot, 16, static_cast<u32>((*rotVec.ptr())[1]));
                writeU32(outPosRot, 12, static_cast<u32>((*rotVec.ptr())[0]));
                writeU32(outPosRot, 0, static_cast<u32>((*posVec.ptr())[0]));
                return true;
            }
        }
    }

    if (subKeyStr) {
        const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
        if (safeStrEqualsLiteral(subKeyStr, kStrDefaultSubKey, emptyChar)) {
            botw::abi::call<void>(kFnGetDefaultPos, outPosRot, 0u);
            const u32 zeroBits = readU32(guestPtr(kConstZeroAddr), 0);
            writeU32(outPosRot, 20, zeroBits);
            writeU32(outPosRot, 16, zeroBits);
            writeU32(outPosRot, 12, zeroBits);
            const f64 angle = botw::abi::call<f64>(kFnGetDefaultAngle, 0u);
            writeF32(outPosRot, 16, static_cast<f32>(angle));
            return true;
        }

        botw::GuestLocal<FixedSafeString256> errStr;
        errStr.ptr()->cstr = botw::host_to_guest(errStr.ptr()->buffer.data());
        errStr.ptr()->vtable = kBufferedSafeStringVtable;
        errStr.ptr()->capacity = 255;
        botw::abi::call<void>(kFnBufferedStrInit, errStr.ptr());
        writeU8(guestPtr(static_cast<u32>(errStr.ptr()->cstr)), 0,
                readU8(guestPtr(kEmptyCharAddr), 0));
        errStr.ptr()->vtable = kFixedStr255Vtable;

        callSafeStrTerm(resHandle);
        const u32 resNameAddr = readU32(resHandle, 0);
        callSafeStrTerm(subKeyStr);
        const u32 subNameAddr1 = readU32(subKeyStr, 0);
        callSafeStrTerm(subKeyStr);
        const u32 subNameAddr2 = readU32(subKeyStr, 0);
        botw::abi::call<void>(kFnBufferedStrFormat, errStr.ptr(), guestPtr(kStrFmtMissing),
                              guestPtr(resNameAddr), guestPtr(subNameAddr1),
                              guestPtr(subNameAddr2));
    }

    return false;
#else
    (void)keyStr;
    (void)outPosRot;
    (void)resHandle;
    (void)subKeyStr;
    return false;
#endif
}

BOTW_EXPORT(0x02da7e84, &findByamlMatchingEntry);
BOTW_EXPORT(0x02da83f0, &findNearestByamlEntry);
BOTW_EXPORT(0x02da886c, &buildPrefixedNameFromCurrent);
BOTW_EXPORT(0x02da8d70, &findByamlEntryPosRot);

} // namespace uking
