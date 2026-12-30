#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cmath>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit03168874 {

constexpr u32 kFnAlloc = 0x0308e578u;
constexpr u32 kFnListNodeCtor = 0x030a594cu;
constexpr u32 kFnBufferedStrInit = 0x030b0fbcu;
constexpr u32 kFnCalcStrHash = 0x030c5d30u;
constexpr u32 kFnGetDungeonFlagName = 0x03164ed0u;
constexpr u32 kFnParseDungeonIndex = 0x03165b24u;
constexpr u32 kFnIsValidDungeonSuffix = 0x03165c2cu;
constexpr u32 kFnStartPosEntryCtor = 0x03168dd8u;
constexpr u32 kFnEventCallback = 0x03168f28u;
constexpr u32 kFnGdtGetBoolFlag = 0x0320f994u;
constexpr u32 kFnGdtFindBoolIdx = 0x0322de10u;
constexpr u32 kFnSubObjInit = 0x037e5ec0u;
constexpr u32 kFnByamlIterCtor = 0x0396bd98u;
constexpr u32 kFnByamlTryGetIterByKey = 0x0396c2bcu;
constexpr u32 kFnByamlTryGetStrByKey = 0x0396c384u;
constexpr u32 kFnByamlTryGetIterByIdx = 0x0396c824u;
constexpr u32 kFnByamlGetSize = 0x0396ce3cu;
constexpr u32 kFnByamlTryGetVec3 = 0x0396d888u;
constexpr u32 kFnCalcDistSq = 0x03c6fcc8u;
constexpr u32 kFnMakeRotMat33 = 0x020344ecu;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnZeroMemory = 0x04211384u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kFixedStr96BaseVtable = 0x10289144u;
constexpr u32 kFixedStr96FinalVtable = 0x10289174u;
constexpr u32 kFixedStr16BaseVtable = 0x102891acu;
constexpr u32 kFixedStr16FinalVtable = 0x102891dcu;
constexpr u32 kEventNodeVtable = 0x1028927cu;
constexpr u32 kDelegateBaseVtable = 0x102892f4u;
constexpr u32 kDelegateFinalVtable = 0x1028930cu;

constexpr u32 kStrExcludeSuffix0 = 0x1028945cu;
constexpr u32 kStrExcludeSuffix1 = 0x1028946cu;
constexpr u32 kStrExcludeSuffix2 = 0x10289484u;
constexpr u32 kStrExcludeSuffix3 = 0x10289478u;

constexpr u32 kConstZeroAddr = 0x10289710u;
constexpr u32 kConstDegToRadAddr = 0x10289714u;
constexpr u32 kStrKeyPosName = 0x10289718u;
constexpr u32 kStrKeyScale = 0x10289720u;
constexpr u32 kStrSuffixOne = 0x10289728u;
constexpr u32 kStrKeyRotate = 0x1028972cu;
constexpr u32 kInitCountsTableAddr = 0x10289734u;
constexpr u32 kStrPrefixStartPosCDungeon = 0x10289774u;
constexpr u32 kStrKeyTranslate = 0x10289788u;
constexpr u32 kStrKeyDlcRestartPos = 0x10289794u;
constexpr u32 kStrKeyStartPos = 0x102897a4u;
constexpr u32 kStrPrefixCDungeon = 0x102897b0u;
constexpr u32 kStrKeyUniqueName = 0x102897bcu;

constexpr u32 kConstBoxMinXAddr = 0x102897c8u;
constexpr u32 kConstBoxMinYAddr = 0x102897ccu;
constexpr u32 kConstBoxMinZAddr = 0x102897d0u;
constexpr u32 kConstBoxMaxXAddr = 0x102897d4u;
constexpr u32 kConstBoxMaxYAddr = 0x102897d8u;
constexpr u32 kConstBoxMaxZAddr = 0x102897dcu;
constexpr u32 kConstRadiusTermAAddr = 0x102897e0u;
constexpr u32 kConstRadiusTermBAddr = 0x102897e4u;
constexpr u32 kConstOffsetZAddr = 0x102897e8u;
constexpr u32 kConstOffsetYAddr = 0x102897ecu;
constexpr u32 kConstOffsetXAddr = 0x102897f0u;
constexpr u32 kConstHalfAddr = 0x102897f4u;

constexpr u32 kGdtManagerPtrAddr = 0x1046d5b0u;
constexpr u32 kEmptySafeStringPtrAddr = 0x10549fecu;

constexpr u32 kMaxSafeStrScan = 0x80000u;
constexpr u32 kStartPosArrayOffset = 0xe0u;
constexpr u32 kStartPosStride = 0x2cu;
constexpr u32 kStartPosCount = 20u;
constexpr u32 kMainDungeonCount = 16u;
constexpr s32 kDungeonIdBase = 120;

struct SafeStringView {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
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

inline f32 mulUnfused(f32 lhs, f32 rhs) {
    const volatile f32 prod = lhs * rhs;
    return prod;
}

inline void callSafeStrAssureTermination(u8* strObj) {
    const u32 vtable = readU32(strObj, 4);
    const u32 fnAddr = readU32(guestPtr(vtable), 0x1c);
    botw::abi::call<void>(fnAddr, strObj);
}

inline void callSafeStrAssureTerminationWithFn(u32 fnAddr, u8* strObj) {
    botw::abi::call<void>(fnAddr, strObj);
}

inline s32 calcSafeStrLength(u8* strObj, u8 emptyChar) {
    callSafeStrAssureTermination(strObj);
    const u8* cursor = guestPtr(readU32(strObj, 0));
    if (readU8(cursor, 0) == emptyChar)
        return 0;
    u32 len = 0;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > static_cast<s32>(kMaxSafeStrScan))
            return 0;
        cursor = guestOffset(cursor, 1);
        if (readU8(cursor, 0) == emptyChar)
            return static_cast<s32>(len);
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

inline void initSlotState24(u8* sub) {
    if (!sub)
        sub = botw::abi::call<u8*>(kFnAlloc, 0x18u);
    if (!sub)
        return;
    writeU32(sub, 4, 0);
    writeU32(sub, 8, 0);
    writeU32(sub, 0, 0);
    u8* strObj = guestOffset(sub, 0xc);
    if (!strObj)
        strObj = botw::abi::call<u8*>(kFnAlloc, 8u);
    if (strObj) {
        writeU32(strObj, 0, kEmptyCharAddr);
        writeU32(strObj, 4, kSafeStringVtable);
    }
    writeU8(sub, 0x14, 0);
}

inline void initFixedString(u8* strObj, u32 allocSize, u32 bufSize, u32 baseVtable,
                            u32 finalVtable) {
    if (!strObj)
        strObj = botw::abi::call<u8*>(kFnAlloc, allocSize);
    if (!strObj)
        return;
    writeU32(strObj, 4, kSafeStringVtable);
    writeU32(strObj, 0, botw::host_to_guest(guestOffset(strObj, 0xc)));
    writeU32(strObj, 4, kBufferedSafeStringVtable);
    writeU32(strObj, 8, bufSize);
    botw::abi::call<void>(kFnBufferedStrInit, strObj);
    writeU32(strObj, 4, baseVtable);
    const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
    u8* buf = guestPtr(readU32(strObj, 0));
    writeU8(buf, 0, emptyChar);
    writeU32(strObj, 4, finalVtable);
}

inline u32 resolveGdtHandle(u8* gdtMgr, u32 lookupFn, u32 cstrAddr) {
    const u32 hash = botw::abi::call<u32>(kFnCalcStrHash, guestPtr(cstrAddr));
    const u8* tableHolder = guestPtr(readU32(gdtMgr, 0x70c));
    const u32 idx = botw::abi::call<u32>(lookupFn, guestPtr(readU32(tableHolder, 0)), hash);
    const u32 gen = readU32(gdtMgr, 0x740);
    return (gen << 24) | idx;
}

} // namespace detail_ksysUnit03168874
#endif

u8* constructDungeonState(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03168874;

    if (!self) {
        self = botw::abi::call<u8*>(kFnAlloc, 0x688u);
        if (!self)
            return nullptr;
    }

    writeU32(self, 0x10, 0);
    initSlotState24(guestOffset(self, 0x14));

    botw::abi::call<void>(kFnZeroMemory, guestOffset(self, 0x2c), 0x4cu);
    botw::abi::call<void>(kFnSubObjInit, guestOffset(self, 0x2c));
    initFixedString(guestOffset(self, 0x5c), 0x1cu, 0x10u, kFixedStr16BaseVtable,
                    kFixedStr16FinalVtable);

    writeU32(self, 0x78, 0);
    botw::abi::call<void>(kFnSubObjInit, guestOffset(self, 0x7c));

    initSlotState24(guestOffset(self, 0xac));
    writeU32(self, 0xc4, 0);
    initSlotState24(guestOffset(self, 0xc8));

    botw::abi::call<void>(kFnConstructArray, guestOffset(self, kStartPosArrayOffset),
                          kStartPosCount, kStartPosStride, kFnStartPosEntryCtor);
    botw::abi::call<void>(kFnZeroMemory, guestOffset(self, 0x450), 0x14u);

    u8* eventNode = guestOffset(self, 0x464);
    if (!eventNode)
        eventNode = botw::abi::call<u8*>(kFnAlloc, 0x3cu);
    if (eventNode) {
        botw::abi::call<void>(kFnListNodeCtor, eventNode);
        writeU32(eventNode, 0xc, kEventNodeVtable);

        u8* listObj = guestOffset(eventNode, 0x10);
        if (!listObj)
            listObj = botw::abi::call<u8*>(kFnAlloc, 0x10u);
        if (listObj) {
            writeU32(listObj, 4, 0);
            writeU32(listObj, 8, botw::host_to_guest(eventNode));
            writeU32(listObj, 0, 0);
            writeU32(listObj, 0xc, 0);
        }

        writeU32(eventNode, 0x20, 0);
        writeU8(eventNode, 0x38, 0);

        u8* delegateObj = guestOffset(eventNode, 0x24);
        if (delegateObj) {
            writeU32(delegateObj, 4, botw::host_to_guest(self));
            writeU32(delegateObj, 0, kDelegateBaseVtable);
            writeU32(delegateObj, 8, 0x0000ffffu);
            writeU32(delegateObj, 0xc, kFnEventCallback);
            writeU32(delegateObj, 0, kDelegateFinalVtable);
        }
        writeU32(eventNode, 0x20, botw::host_to_guest(delegateObj));
    }

    u8* flagByte = guestOffset(self, 0x4a0);
    if (!flagByte)
        flagByte = botw::abi::call<u8*>(kFnAlloc, 1u);
    if (flagByte)
        writeU8(flagByte, 0, 0);

    writeU32(self, 0x4a4, 0);
    botw::abi::call<void>(kFnZeroMemory, guestOffset(self, 0x4a8), 0x4cu);
    botw::abi::call<void>(kFnSubObjInit, guestOffset(self, 0x4a8));
    initFixedString(guestOffset(self, 0x4d8), 0x1cu, 0x10u, kFixedStr16BaseVtable,
                    kFixedStr16FinalVtable);

    botw::abi::call<void>(kFnZeroMemory, guestOffset(self, 0x4f4), 0x4cu);
    botw::abi::call<void>(kFnSubObjInit, guestOffset(self, 0x4f4));
    initFixedString(guestOffset(self, 0x524), 0x1cu, 0x10u, kFixedStr16BaseVtable,
                    kFixedStr16FinalVtable);

    botw::abi::call<void>(kFnZeroMemory, guestOffset(self, 0x540), 0x68u);
    initFixedString(guestOffset(self, 0x5a8), 0x6cu, 0x60u, kFixedStr96BaseVtable,
                    kFixedStr96FinalVtable);
    initFixedString(guestOffset(self, 0x614), 0x6cu, 0x60u, kFixedStr96BaseVtable,
                    kFixedStr96FinalVtable);

    writeU32(self, 0x680, 0);
    for (u32 i = 0; i < 5u; ++i)
        writeU32(self, 0x450u + i * 4u, 0xffffffffu);

    return self;
#else
    return self;
#endif
}

bool matchDungeonName(u8* self, u8* nameStr, u8* prefixA, u8* prefixB, u8* prefixC, u8* prefixD) {
    (void)self;
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03168874;

    const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);
    const u8* nameBuf = guestPtr(readU32(nameStr, 0));

    if (!startsWithGuestStr(nameBuf, guestPtr(readU32(prefixA, 0)), emptyChar))
        return false;

    if (startsWithGuestStr(nameBuf, guestPtr(readU32(prefixB, 0)), emptyChar))
        return true;

    if (startsWithGuestStr(nameBuf, guestPtr(readU32(prefixC, 0)), emptyChar)) {
        const s32 prefixLen = calcSafeStrLength(prefixC, emptyChar);
        const s32 nameLen = calcSafeStrLength(nameStr, emptyChar);
        const u32 refreshedNameAddr = readU32(nameStr, 0);
        const u8* suffix = (prefixLen < 0 || prefixLen > nameLen)
                               ? guestPtr(readU32(guestPtr(kEmptySafeStringPtrAddr), 0))
                               : guestPtr(refreshedNameAddr + static_cast<u32>(prefixLen));

        if (startsWithGuestStr(suffix, guestPtr(kStrExcludeSuffix0), emptyChar))
            return false;
        if (startsWithGuestStr(suffix, guestPtr(kStrExcludeSuffix1), emptyChar))
            return false;
        if (startsWithGuestStr(suffix, guestPtr(kStrExcludeSuffix2), emptyChar))
            return false;
        if (startsWithGuestStr(suffix, guestPtr(kStrExcludeSuffix3), emptyChar))
            return false;
        return true;
    }

    if (!startsWithGuestStr(nameBuf, guestPtr(readU32(prefixD, 0)), emptyChar))
        return false;

    const s32 prefixLen = calcSafeStrLength(prefixD, emptyChar);
    const s32 nameLen = calcSafeStrLength(nameStr, emptyChar);
    const u32 refreshedNameAddr = readU32(nameStr, 0);
    const u32 tailAddr = (prefixLen < 0 || prefixLen > nameLen)
                             ? readU32(guestPtr(kEmptySafeStringPtrAddr), 0)
                             : (refreshedNameAddr + static_cast<u32>(prefixLen));

    botw::GuestLocal<SafeStringView> tailStr;
    tailStr.ptr()->cstr = tailAddr;
    tailStr.ptr()->vtable = kSafeStringVtable;
    return botw::abi::call<u32>(kFnIsValidDungeonSuffix, tailStr.ptr()) != 0;
#else
    (void)nameStr;
    (void)prefixA;
    (void)prefixB;
    (void)prefixC;
    (void)prefixD;
    return false;
#endif
}

void loadDungeonStartPos(u8* self, u8* byamlIter) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03168874;

    u8* entries = guestOffset(self, kStartPosArrayOffset);
    if (!byamlIter) {
        for (u32 i = 0; i < kStartPosCount; ++i)
            writeU32(entries, i * kStartPosStride + 40u, 0xffffffffu);
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> startPosIter;
    botw::abi::call<void>(kFnByamlIterCtor, startPosIter.ptr()->data());
    const u32 hasStartPos = botw::abi::call<u32>(
        kFnByamlTryGetIterByKey, byamlIter, startPosIter.ptr()->data(), guestPtr(kStrKeyStartPos));
    const f32 fZero = readF32(guestPtr(kConstZeroAddr), 0);

    if (hasStartPos != 0) {
        const u8 emptyChar = readU8(guestPtr(kEmptyCharAddr), 0);

        botw::GuestLocal<SafeStringView> prefixStartPos;
        prefixStartPos.ptr()->cstr = kStrPrefixStartPosCDungeon;
        prefixStartPos.ptr()->vtable = kSafeStringVtable;
        botw::GuestLocal<SafeStringView> prefixCDungeon;
        prefixCDungeon.ptr()->cstr = kStrPrefixCDungeon;
        prefixCDungeon.ptr()->vtable = kSafeStringVtable;
        botw::GuestLocal<SafeStringView> suffixOne;
        suffixOne.ptr()->cstr = kStrSuffixOne;
        suffixOne.ptr()->vtable = kSafeStringVtable;

        (void)calcSafeStrLength(reinterpret_cast<u8*>(prefixStartPos.ptr()), emptyChar);
        (void)calcSafeStrLength(reinterpret_cast<u8*>(prefixCDungeon.ptr()), emptyChar);
        (void)calcSafeStrLength(reinterpret_cast<u8*>(suffixOne.ptr()), emptyChar);

        std::array<u32, kMainDungeonCount> fieldCounts{};
        for (u32 i = 0; i < kMainDungeonCount; ++i)
            fieldCounts[i] = readU32(guestPtr(kInitCountsTableAddr), i * 4u);

        const s32 itemCount = botw::abi::call<s32>(kFnByamlGetSize, startPosIter.ptr()->data());
        if (itemCount > 0) {
            const f32 degToRad = readF32(guestPtr(kConstDegToRadAddr), 0);

            botw::GuestLocal<std::array<u8, 8>> elemIter;
            botw::GuestLocal<botw::be<u32>> posNamePtr;
            botw::GuestLocal<SafeStringView> posNameStr;
            botw::GuestLocal<SafeStringView> tailStr;
            botw::GuestLocal<botw::be<s32>> parsedId;

            for (s32 i = 0; i < itemCount; ++i) {
                botw::abi::call<void>(kFnByamlTryGetIterByIdx, startPosIter.ptr()->data(),
                                      elemIter.ptr()->data(), static_cast<u32>(i));
                *posNamePtr.ptr() = 0u;
                if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(),
                                         posNamePtr.ptr(), guestPtr(kStrKeyPosName)) == 0) {
                    continue;
                }

                const u32 rawPosName = static_cast<u32>(*posNamePtr.ptr());
                posNameStr.ptr()->cstr = rawPosName;
                posNameStr.ptr()->vtable = kSafeStringVtable;

                const u8* posNameBuf = guestPtr(rawPosName);
                const u8* startPosPrefixBuf =
                    guestPtr(static_cast<u32>(prefixStartPos.ptr()->cstr));
                if (startsWithGuestStr(posNameBuf, startPosPrefixBuf, emptyChar)) {
                    const s32 prefixLen =
                        calcSafeStrLength(reinterpret_cast<u8*>(prefixStartPos.ptr()), emptyChar);
                    const s32 posLen =
                        calcSafeStrLength(reinterpret_cast<u8*>(posNameStr.ptr()), emptyChar);
                    const u32 refreshedPosAddr = static_cast<u32>(posNameStr.ptr()->cstr);
                    const u32 tailAddr = (prefixLen < 0 || prefixLen > posLen)
                                             ? readU32(guestPtr(kEmptySafeStringPtrAddr), 0)
                                             : (refreshedPosAddr + static_cast<u32>(prefixLen));

                    tailStr.ptr()->cstr = tailAddr;
                    tailStr.ptr()->vtable = kSafeStringVtable;
                    if (botw::abi::call<u32>(kFnParseDungeonIndex, parsedId.ptr(), tailStr.ptr()) ==
                        0) {
                        continue;
                    }

                    s32 id = static_cast<s32>(*parsedId.ptr());
                    if (id >= kDungeonIdBase + static_cast<s32>(kMainDungeonCount))
                        continue;

                    const u32 slot = static_cast<u32>(id - kDungeonIdBase);
                    u8* dstVec = (slot < kStartPosCount)
                                     ? guestOffset(entries, slot * kStartPosStride + 24u)
                                     : guestOffset(entries, 24u);
                    if (botw::abi::call<u32>(kFnByamlTryGetVec3, dstVec, elemIter.ptr()->data(),
                                             guestPtr(kStrKeyTranslate)) == 0) {
                        continue;
                    }

                    id = static_cast<s32>(*parsedId.ptr());
                    const u32 countSlot = static_cast<u32>(id - kDungeonIdBase);
                    if (countSlot < kMainDungeonCount)
                        ++fieldCounts[countSlot];
                    else
                        ++fieldCounts[0];
                    continue;
                }

                const u8* cdungeonPrefixBuf =
                    guestPtr(static_cast<u32>(prefixCDungeon.ptr()->cstr));
                if (!startsWithGuestStr(posNameBuf, cdungeonPrefixBuf, emptyChar))
                    continue;

                const s32 suffixLen =
                    calcSafeStrLength(reinterpret_cast<u8*>(suffixOne.ptr()), emptyChar);
                if (suffixLen > 0) {
                    const u32 preTermPosAddr = static_cast<u32>(posNameStr.ptr()->cstr);
                    const s32 posLen =
                        calcSafeStrLength(reinterpret_cast<u8*>(posNameStr.ptr()), emptyChar);
                    if (posLen < suffixLen)
                        continue;
                    const u32 suffixStart = static_cast<u32>(posLen - suffixLen);
                    const u8* suffixBuf = guestPtr(static_cast<u32>(suffixOne.ptr()->cstr));
                    bool suffixMatches = true;
                    for (u32 k = 0; k < static_cast<u32>(suffixLen); ++k) {
                        if (readU8(guestPtr(preTermPosAddr), suffixStart + k) !=
                            readU8(suffixBuf, k)) {
                            suffixMatches = false;
                            break;
                        }
                    }
                    if (!suffixMatches)
                        continue;
                }

                const s32 prefixLen =
                    calcSafeStrLength(reinterpret_cast<u8*>(prefixCDungeon.ptr()), emptyChar);
                const s32 posLen =
                    calcSafeStrLength(reinterpret_cast<u8*>(posNameStr.ptr()), emptyChar);
                const u32 refreshedPosAddr = static_cast<u32>(posNameStr.ptr()->cstr);
                const u32 tailAddr = (prefixLen < 0 || prefixLen > posLen)
                                         ? readU32(guestPtr(kEmptySafeStringPtrAddr), 0)
                                         : (refreshedPosAddr + static_cast<u32>(prefixLen));

                tailStr.ptr()->cstr = tailAddr;
                tailStr.ptr()->vtable = kSafeStringVtable;
                if (botw::abi::call<u32>(kFnParseDungeonIndex, parsedId.ptr(), tailStr.ptr()) ==
                    0) {
                    continue;
                }

                s32 id = static_cast<s32>(*parsedId.ptr());
                if (id >= kDungeonIdBase + static_cast<s32>(kMainDungeonCount))
                    continue;

                u32 slot = static_cast<u32>(id - kDungeonIdBase);
                u8* dstTrans = (slot < kStartPosCount)
                                   ? guestOffset(entries, slot * kStartPosStride)
                                   : entries;
                const u32 gotTrans =
                    botw::abi::call<u32>(kFnByamlTryGetVec3, dstTrans, elemIter.ptr()->data(),
                                         guestPtr(kStrKeyTranslate));

                id = static_cast<s32>(*parsedId.ptr());
                slot = static_cast<u32>(id - kDungeonIdBase);
                if (gotTrans != 0) {
                    if (slot < kMainDungeonCount)
                        ++fieldCounts[slot];
                    else
                        ++fieldCounts[0];
                }

                u8* dstRot = (slot < kStartPosCount)
                                 ? guestOffset(entries, slot * kStartPosStride + 12u)
                                 : guestOffset(entries, 12u);
                if (botw::abi::call<u32>(kFnByamlTryGetVec3, dstRot, elemIter.ptr()->data(),
                                         guestPtr(kStrKeyRotate)) == 0) {
                    continue;
                }

                id = static_cast<s32>(*parsedId.ptr());
                slot = static_cast<u32>(id - kDungeonIdBase);
                u8* rotEntry = (slot < kStartPosCount)
                                   ? guestOffset(entries, slot * kStartPosStride)
                                   : entries;
                const f32 rotX = readF32(rotEntry, 12) * degToRad;
                const f32 rotY = readF32(rotEntry, 16) * degToRad;
                const f32 rotZ = readF32(rotEntry, 20) * degToRad;
                writeF32(rotEntry, 12, rotX);
                writeF32(rotEntry, 16, rotY);
                writeF32(rotEntry, 20, rotZ);

                id = static_cast<s32>(*parsedId.ptr());
                slot = static_cast<u32>(id - kDungeonIdBase);
                if (slot < kMainDungeonCount)
                    ++fieldCounts[slot];
                else
                    ++fieldCounts[0];
            }
        }

        for (u32 i = 0; i < kMainDungeonCount; ++i) {
            u8* entry = guestOffset(entries, i * kStartPosStride);
            if (fieldCounts[i] == 3u) {
                writeF32(entry, 36, fZero);
                u8* gdtMgr = guestPtr(readU32(guestPtr(kGdtManagerPtrAddr), 0));
                u8* flagNameStr = botw::abi::call<u8*>(kFnGetDungeonFlagName,
                                                       static_cast<u32>(i + kDungeonIdBase));
                callSafeStrAssureTermination(flagNameStr);
                writeU32(entry, 40,
                         resolveGdtHandle(gdtMgr, kFnGdtFindBoolIdx, readU32(flagNameStr, 0)));
            } else {
                writeU32(entry, 40, 0xffffffffu);
            }
        }
    }

    for (u32 i = kMainDungeonCount; i < kStartPosCount; ++i)
        writeU32(entries, i * kStartPosStride + 40u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 8>> dlcIter;
    botw::abi::call<void>(kFnByamlIterCtor, dlcIter.ptr()->data());
    if (botw::abi::call<u32>(kFnByamlTryGetIterByKey, byamlIter, dlcIter.ptr()->data(),
                             guestPtr(kStrKeyDlcRestartPos)) == 0) {
        return;
    }

    const s32 dlcCount = botw::abi::call<s32>(kFnByamlGetSize, dlcIter.ptr()->data());
    if (dlcCount <= 0)
        return;

    u32 dstSlot = kMainDungeonCount;
    botw::GuestLocal<std::array<u8, 8>> elemIter;
    botw::GuestLocal<std::array<botw::be<u32>, 3>> transVec;
    botw::GuestLocal<std::array<botw::be<u32>, 3>> scaleVec;
    botw::GuestLocal<botw::be<u32>> uniqueNamePtr;
    botw::GuestLocal<SafeStringView> uniqueNameStr;

    for (s32 i = 0; i < dlcCount; ++i) {
        botw::abi::call<void>(kFnByamlTryGetIterByIdx, dlcIter.ptr()->data(),
                              elemIter.ptr()->data(), static_cast<u32>(i));
        *uniqueNamePtr.ptr() = 0u;
        if (botw::abi::call<u32>(kFnByamlTryGetVec3, transVec.ptr()->data(), elemIter.ptr()->data(),
                                 guestPtr(kStrKeyTranslate)) == 0) {
            continue;
        }
        if (botw::abi::call<u32>(kFnByamlTryGetVec3, scaleVec.ptr()->data(), elemIter.ptr()->data(),
                                 guestPtr(kStrKeyScale)) == 0) {
            continue;
        }
        if (botw::abi::call<u32>(kFnByamlTryGetStrByKey, elemIter.ptr()->data(),
                                 uniqueNamePtr.ptr(), guestPtr(kStrKeyUniqueName)) == 0) {
            continue;
        }
        if (dstSlot >= kStartPosCount)
            break;

        const f32 radius = readF32(reinterpret_cast<const u8*>(scaleVec.ptr()->data()), 0);
        if (radius == fZero)
            continue;

        u8* entry = guestOffset(entries, dstSlot * kStartPosStride);
        const u32 tx = static_cast<u32>((*transVec.ptr())[0]);
        const u32 ty = static_cast<u32>((*transVec.ptr())[1]);
        const u32 tz = static_cast<u32>((*transVec.ptr())[2]);
        writeU32(entry, 0, tx);
        writeU32(entry, 4, ty);
        writeU32(entry, 8, tz);
        writeF32(entry, 12, fZero);
        writeF32(entry, 16, fZero);
        writeF32(entry, 20, fZero);
        writeU32(entry, 24, tx);
        writeU32(entry, 28, ty);
        writeU32(entry, 32, tz);
        writeU32(entry, 36, static_cast<u32>((*scaleVec.ptr())[0]));

        const u32 termFn = readU32(guestPtr(kSafeStringVtable), 0x1c);
        u8* gdtMgr = guestPtr(readU32(guestPtr(kGdtManagerPtrAddr), 0));
        uniqueNameStr.ptr()->cstr = static_cast<u32>(*uniqueNamePtr.ptr());
        uniqueNameStr.ptr()->vtable = kSafeStringVtable;
        callSafeStrAssureTerminationWithFn(termFn, reinterpret_cast<u8*>(uniqueNameStr.ptr()));
        writeU32(entry, 40,
                 resolveGdtHandle(gdtMgr, kFnGdtFindBoolIdx,
                                  static_cast<u32>(uniqueNameStr.ptr()->cstr)));
        ++dstSlot;
    }
#else
    (void)self;
    (void)byamlIter;
#endif
}

bool checkDungeonRestartZone(u8* self, u8* posInOut, u8* outMask, const u8* prevMask) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit03168874;

    if ((readU32(self, 0x78) >> 8) < 3u)
        return false;

    const f32 boxMinX = readF32(guestPtr(kConstBoxMinXAddr), 0);
    const f32 boxMinY = readF32(guestPtr(kConstBoxMinYAddr), 0);
    const f32 boxMinZ = readF32(guestPtr(kConstBoxMinZAddr), 0);
    const f32 boxMaxX = readF32(guestPtr(kConstBoxMaxXAddr), 0);
    const f32 boxMaxY = readF32(guestPtr(kConstBoxMaxYAddr), 0);
    const f32 boxMaxZ = readF32(guestPtr(kConstBoxMaxZAddr), 0);
    const f32 radiusTermA = readF32(guestPtr(kConstRadiusTermAAddr), 0);
    const f32 radiusTermB = readF32(guestPtr(kConstRadiusTermBAddr), 0);
    const f32 maxDistSq = std::fma(boxMinX, boxMinX, radiusTermA) + radiusTermB;

    const f32 offZ = readF32(guestPtr(kConstOffsetZAddr), 0);
    const f32 offY = readF32(guestPtr(kConstOffsetYAddr), 0);
    const f32 offX = readF32(guestPtr(kConstOffsetXAddr), 0);
    const f32 half = readF32(guestPtr(kConstHalfAddr), 0);
    const f32 fZero = readF32(guestPtr(kConstZeroAddr), 0);

    botw::GuestLocal<u8> flagValue;
    botw::GuestLocal<std::array<botw::be<f32>, 9>> rotMat;
    botw::GuestLocal<std::array<botw::be<f32>, 9>> invMat;

    u8* entries = guestOffset(self, kStartPosArrayOffset);
    for (u32 i = 0; i < kStartPosCount; ++i) {
        u8* entry = guestOffset(entries, i * kStartPosStride);
        if (readS32(entry, 40) == -1)
            continue;

        u8* gdtMgr = guestPtr(readU32(guestPtr(kGdtManagerPtrAddr), 0));
        const u32 mgrFlags = readU32(gdtMgr, 0x730);
        const u32 bit15 = (mgrFlags >> 15) & 1u;
        const u32 handle = readU32(entry, 40);

        if ((bit15 ^ 1u) != 0 && handle != 0xffffffffu) {
            const u8* tableHolder = guestPtr(readU32(gdtMgr, 0x710));
            const u8 extraArg = readU8(gdtMgr, 0x714);
            if (botw::abi::call<u32>(kFnGdtGetBoolFlag, guestPtr(readU32(tableHolder, 0)),
                                     flagValue.ptr(), handle, static_cast<u32>(extraArg)) == 0) {
                continue;
            }
        } else {
            if ((handle >> 24) != readU32(gdtMgr, 0x740))
                continue;
            const u8* tableHolder = guestPtr(readU32(gdtMgr, 0x710));
            const u8 extraArg = readU8(gdtMgr, 0x714);
            if (botw::abi::call<u32>(kFnGdtGetBoolFlag, guestPtr(readU32(tableHolder, 0)),
                                     flagValue.ptr(), handle & 0x00ffffffu,
                                     static_cast<u32>(extraArg)) == 0) {
                continue;
            }
        }

        const u8 isFlagSet = *flagValue.ptr();
        if (prevMask) {
            const u32 bit = 1u << i;
            if ((readU32(prevMask, 0) & bit) == 0 && isFlagSet != 0) {
                if (outMask)
                    writeU32(outMask, 0, readU32(outMask, 0) | bit);
            } else {
                if (outMask) {
                    const u32 prevOut = readU32(outMask, 0);
                    writeU32(outMask, 0, isFlagSet != 0 ? (prevOut | bit) : (prevOut & ~bit));
                }
                continue;
            }
        } else if (isFlagSet == 0) {
            continue;
        }

        const f32 radius = readF32(entry, 36);
        if (radius != fZero) {
            const f32 sphereRadius = readF32(entry, 36);
            const f64 distSq = botw::abi::call<f64>(kFnCalcDistSq, entry, posInOut);
            const f32 radiusSq = sphereRadius * sphereRadius;
            if (distSq > static_cast<f64>(radiusSq))
                continue;
        } else {
            u8* rotPtr = guestOffset(entry, 12);
            botw::abi::call<void>(kFnMakeRotMat33, rotMat.ptr()->data(), rotPtr);

            const auto& m = *rotMat.ptr();
            const f32 t0 = static_cast<f32>(m[1]) * offY;
            const f32 t1 = static_cast<f32>(m[4]) * offY;
            const f32 t2 = static_cast<f32>(m[7]) * offY;
            const f32 u1 = std::fma(static_cast<f32>(m[3]), offX, t1);
            const f32 u0 = std::fma(static_cast<f32>(m[0]), offX, t0);
            const f32 u2 = std::fma(static_cast<f32>(m[6]), offX, t2);
            const f32 ox = std::fma(static_cast<f32>(m[2]), offZ, u0);
            const f32 oy = std::fma(static_cast<f32>(m[5]), offZ, u1);
            const f32 oz = std::fma(static_cast<f32>(m[8]), offZ, u2);

            const f32 cx = readF32(entry, 0) + ox;
            const f32 cy = readF32(entry, 4) + oy;
            const f32 cz = readF32(entry, 8) + oz;

            const f32 dx = readF32(posInOut, 0) - cx;
            const f32 dy = readF32(posInOut, 4) - cy;
            const f32 dz = readF32(posInOut, 8) - cz;

            const f32 dySq = dy * dy;
            const f32 distSq = std::fma(dz, dz, std::fma(dx, dx, dySq));
            if (distSq > maxDistSq)
                continue;

            botw::abi::call<void>(kFnMakeRotMat33, invMat.ptr()->data(), rotPtr);
            const auto& n = *invMat.ptr();
            const f32 lx0 = static_cast<f32>(n[0]) * dx;
            const f32 ly0 = static_cast<f32>(n[1]) * dx;
            const f32 lx1 = std::fma(static_cast<f32>(n[3]), dy, lx0);
            const f32 ly1 = std::fma(static_cast<f32>(n[4]), dy, ly0);
            const f32 lx = std::fma(static_cast<f32>(n[6]), dz, lx1);
            const f32 ly = std::fma(static_cast<f32>(n[7]), dz, ly1);

            const f32 lz0 = dy * static_cast<f32>(n[5]);
            const f32 lz1 = std::fma(dx, static_cast<f32>(n[2]), lz0);
            const f32 lz = std::fma(dz, static_cast<f32>(n[8]), lz1);

            const f32 midX = mulUnfused(boxMinX + boxMaxX, half);
            const f32 midY = mulUnfused(boxMinY + boxMaxY, half);
            const f32 midZ = mulUnfused(boxMinZ + boxMaxZ, half);

            const f32 px = lx + midX;
            const f32 py = ly + midY;
            const f32 pz = lz + midZ;

            if (boxMinX > px || px > boxMaxX || boxMinY > py || py > boxMaxY || boxMinZ > pz ||
                pz > boxMaxZ) {
                continue;
            }
        }

        writeU32(posInOut, 0, readU32(entry, 24));
        writeU32(posInOut, 4, readU32(entry, 28));
        writeU32(posInOut, 8, readU32(entry, 32));
        return true;
    }

    return false;
#else
    (void)self;
    (void)posInOut;
    (void)outMask;
    (void)prevMask;
    return false;
#endif
}

BOTW_EXPORT(0x031638b0, &constructDungeonState);
BOTW_EXPORT(0x03165e0c, &matchDungeonName);
BOTW_EXPORT(0x03167650, &loadDungeonStartPos);
BOTW_EXPORT(0x03168280, &checkDungeonRestartZone);

} // namespace ksys
