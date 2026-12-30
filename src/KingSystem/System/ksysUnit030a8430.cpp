#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstring>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_030a8430 {

constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnTreeNodeCtor = 0x0308ed04u;
constexpr u32 kFnCheckDirExist = 0x03097260u;
constexpr u32 kFnMakeDirSingle = 0x03097400u;
constexpr u32 kFnGetParentDir = 0x0309af20u;
constexpr u32 kFnLockMethodTreeNode = 0x0309f8acu;
constexpr u32 kFnUnlockMethodTreeNode = 0x0309f8bcu;
constexpr u32 kFnPushBackMethodChild = 0x0309f92cu;
constexpr u32 kFnMethodTreeMgrBaseCtor = 0x0309faf0u;
constexpr u32 kFnDisposerCtor = 0x030a594cu;
constexpr u32 kFnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kVtblFixedSafeString512 = 0x1025f884u;
constexpr u32 kVtblFixedSafeString128 = 0x1025f8ecu;
constexpr u32 kAddrSlashDelimiter = 0x1025f924u;
constexpr u32 kAddrEmptyLiteral = 0x1025f926u;
constexpr u32 kAddrDriveSeparator = 0x1025fcacu;
constexpr u32 kAddrEmptyNodeName = 0x10260038u;
constexpr u32 kVtblDelegateBase = 0x1026004cu;
constexpr u32 kVtblMethodTreeNode = 0x10260064u;
constexpr u32 kVtblMethodTreeNodeDisposer = 0x10260084u;
constexpr u32 kVtblDelegateDerived = 0x10260094u;
constexpr u32 kVtblMethodTreeMgr = 0x10260194u;
constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;
constexpr u32 kAddrSafeStringEmpty = 0x10549fecu;

constexpr std::array<u32, 11> kMethodTreeNodeNameAddrs = {
    0x10260134u, 0x102600bcu, 0x102600ccu, 0x102600dcu, 0x10260144u, 0x10260158u,
    0x102600f0u, 0x10260108u, 0x1026016cu, 0x10260180u, 0x1026011cu,
};

constexpr std::array<std::pair<u32, u32>, 8> kMethodTreeChildLinks = {{
    {64u, 148u},
    {64u, 232u},
    {316u, 484u},
    {316u, 568u},
    {316u, 400u},
    {652u, 820u},
    {652u, 904u},
    {652u, 736u},
}};

constexpr std::array<std::pair<u32, u32>, 11> kMethodTreePauseInit = {{
    {148u, 0u},
    {232u, 0u},
    {400u, 0u},
    {484u, 0u},
    {568u, 0u},
    {736u, 0u},
    {820u, 0u},
    {904u, 0u},
    {64u, 3u},
    {316u, 3u},
    {652u, 3u},
}};

inline u8* offsetPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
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

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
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

inline void callSafeStrVtbl28(u8* strObj) {
    const u32 vtbl = readBeU32(strObj + 4);
    callVoid(readGlobalU32(vtbl + 28u), strObj);
}

inline s32 calcSafeStrLen(u8* strObj, u8 nullCh) {
    callSafeStrVtbl28(strObj);
    const u8* cursor = botw::guest_to_host<const u8>(readBeU32(strObj + 0));
    if (*cursor == nullCh)
        return 0;
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > 0x80000)
            return 0;
        ++cursor;
        if (*cursor == nullCh)
            return len;
    }
}

inline s32 advanceTokenIndex(u8* strObj, s32 idx, u8* delimStrObj, u8 nullCh) {
    const s32 strLen = calcSafeStrLen(strObj, nullCh);
    if (idx < 0 || idx > strLen)
        return idx;
    const u8* const chars = botw::guest_to_host<const u8>(readBeU32(strObj + 0));
    for (;;) {
        const u8 ch = chars[idx];
        if (ch == nullCh)
            return idx + 1;
        callSafeStrVtbl28(delimStrObj);
        const u8* delim = botw::guest_to_host<const u8>(readBeU32(delimStrObj + 0));
        for (u32 step = 0; step < 0x80001u; ++step) {
            const u8 d = delim[step];
            if (d == nullCh)
                break;
            if (d == ch)
                return idx + 1;
        }
        ++idx;
    }
}

inline void appendSafeStringToBuffered(u8* dstBufStr, u8* srcStr, u8 nullCh) {
    u8* const dstRaw = botw::guest_to_host<u8>(readBeU32(dstBufStr + 0));
    const s32 dstLen = calcSafeStrLen(dstBufStr, nullCh);
    const s32 pos = dstLen < 0 ? 0 : dstLen;
    s32 copyLen = calcSafeStrLen(srcStr, nullCh);
    const s32 remain = static_cast<s32>(readBeU32(dstBufStr + 8)) - pos;
    if (copyLen >= remain)
        copyLen = remain - 1;
    if (copyLen > 0) {
        callSafeStrVtbl28(srcStr);
        callVoid(kFnOSBlockMove, offsetPtr(dstRaw, static_cast<u32>(pos)), readBeU32(srcStr + 0),
                 static_cast<u32>(copyLen), 0u);
        if (pos + copyLen > dstLen)
            *offsetPtr(dstRaw, static_cast<u32>(pos + copyLen)) = nullCh;
    }
}

} // namespace detail_030a8430

#endif

u8* constructMethodTreeMgr(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030a8430;
    if (self == nullptr) {
        self = callPtr(kFnAllocDefault, 996u);
        if (self == nullptr)
            return nullptr;
    }

    callVoid(kFnMethodTreeMgrBaseCtor, self);
    writeBeU32(self + 60, kVtblMethodTreeMgr);

    for (u32 i = 0; i < 11u; ++i) {
        u8* const node = placementOrAlloc(self, 64u + i * 84u, 84u);
        if (node == nullptr)
            continue;
        if (u8* const treeNode = placementOrAlloc(node, 0u, 20u)) {
            callVoid(kFnTreeNodeCtor, treeNode);
            writeBeU32(treeNode + 16, botw::host_to_guest(node));
        }
        if (u8* const nameField = placementOrAlloc(node, 20u, 8u)) {
            writeBeU32(nameField + 4, kVtblSafeString);
            writeBeU32(nameField + 0, kAddrEmptyNodeName);
        }
        callVoid(kFnDisposerCtor, offsetPtr(node, 28u));
        writeBeU32(node + 40, kVtblMethodTreeNodeDisposer);
        writeBeU32(node + 60, botw::host_to_guest(self));
        writeBeU32(node + 80, kVtblMethodTreeNode);
        if (u8* const pauseField = placementOrAlloc(node, 68u, 4u))
            writeBeU32(pauseField, 0u);
        writeBeU32(node + 72, 0u);
        writeBeU32(node + 76, 0u);
        if (botw::host_to_guest(node) + 44u != 0u) {
            u8* const delegateObj = offsetPtr(node, 44u);
            writeBeU32(delegateObj + 12, 0u);
            writeBeU32(delegateObj + 0, kVtblDelegateBase);
            writeBeU16(delegateObj + 8, 0u);
            writeBeU16(delegateObj + 10, 0u);
            writeBeU32(delegateObj + 4, 0u);
            writeBeU32(delegateObj + 0, kVtblDelegateDerived);
        }
        writeBeU32(node + 68, 0u);
    }

    writeBeU32(self + 992, 0u);
    writeBeU32(self + 988, 1u);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> nameArg;
    for (u32 i = 0; i < 11u; ++i) {
        (*nameArg.ptr())[0] = kMethodTreeNodeNameAddrs[i];
        (*nameArg.ptr())[1] = kVtblSafeString;
        callVoid(kFnSafeStringAssign, offsetPtr(self, 84u + i * 84u), nameArg.ptr());
    }

    for (const auto& link : kMethodTreeChildLinks)
        callVoid(kFnPushBackMethodChild, offsetPtr(self, link.first), offsetPtr(self, link.second));

    for (const auto& entry : kMethodTreePauseInit) {
        u8* const node = offsetPtr(self, entry.first);
        callVoid(kFnLockMethodTreeNode, node);
        const u32 callbackObj = readBeU32(node + 72);
        if (callbackObj != 0u) {
            const u32 vtbl = readGlobalU32(callbackObj);
            callVoid(readGlobalU32(vtbl + 12u), callbackObj, node, entry.second);
        }
        writeBeU32(node + 68, entry.second);
        callVoid(kFnUnlockMethodTreeNode, node);
    }

    return self;
#else
    return self;
#endif
}

void removeDriveName(u8* outStr, u8* inStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030a8430;
    const u8 nullCh = readGlobalU8(kAddrNullChar);
    if (static_cast<s32>(readBeU32(outStr + 8)) > 0) {
        *botw::guest_to_host<u8>(readBeU32(outStr + 0)) = nullCh;
    } else {
        calcSafeStrLen(outStr, nullCh);
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> sepStr;
    (*sepStr.ptr())[0] = kAddrDriveSeparator;
    (*sepStr.ptr())[1] = kVtblSafeString;

    const s32 inLen = calcSafeStrLen(inStr, nullCh);
    const s32 sepLen = calcSafeStrLen(reinterpret_cast<u8*>(sepStr.ptr()), nullCh);
    const s32 searchLimit = inLen - sepLen;

    s32 foundPos = -1;
    if (searchLimit >= 0) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> subStr;
        for (s32 pos = 0; pos <= searchLimit; ++pos) {
            (*subStr.ptr())[0] = readBeU32(inStr + 0) + static_cast<u32>(pos);
            (*subStr.ptr())[1] = kVtblSafeString;
            callVoid(readGlobalU32(kVtblSafeString + 28u), subStr.ptr());
            callSafeStrVtbl28(reinterpret_cast<u8*>(subStr.ptr()));
            callSafeStrVtbl28(reinterpret_cast<u8*>(sepStr.ptr()));

            const u32 subAddr = static_cast<u32>((*subStr.ptr())[0]);
            const u32 sepAddr = static_cast<u32>((*sepStr.ptr())[0]);
            if (subAddr == sepAddr || sepLen <= 0) {
                foundPos = pos;
                break;
            }
            const u8* p1 = botw::guest_to_host<const u8>(subAddr);
            const u8* p2 = botw::guest_to_host<const u8>(sepAddr);
            bool matched = true;
            for (s32 k = 0; k < sepLen; ++k) {
                if (p1[k] != p2[k]) {
                    matched = false;
                    break;
                }
                if (p1[k] == nullCh)
                    break;
            }
            if (matched) {
                foundPos = pos;
                break;
            }
        }
    }

    if (foundPos == -1) {
        const u32 outBuf = readBeU32(outStr + 0);
        const s32 outLen = calcSafeStrLen(outStr, nullCh);
        s32 copyLen = calcSafeStrLen(inStr, nullCh);
        const s32 cap = static_cast<s32>(readBeU32(outStr + 8));
        if (copyLen >= cap)
            copyLen = cap - 1;
        if (copyLen > 0) {
            callSafeStrVtbl28(inStr);
            callVoid(kFnOSBlockMove, outBuf, readBeU32(inStr + 0), static_cast<u32>(copyLen), 0u);
            if (copyLen > outLen)
                *botw::guest_to_host<u8>(outBuf + static_cast<u32>(copyLen)) = nullCh;
        }
        return;
    }

    const s32 start = foundPos + 3;
    const s32 curLen = calcSafeStrLen(inStr, nullCh);
    const u32 partAddr = (start < 0 || start > curLen)
                             ? readGlobalU32(kAddrSafeStringEmpty)
                             : readBeU32(inStr + 0) + static_cast<u32>(start);
    (*sepStr.ptr())[0] = partAddr;
    (*sepStr.ptr())[1] = kVtblSafeString;

    const u32 outBuf = readBeU32(outStr + 0);
    const s32 outLen = calcSafeStrLen(outStr, nullCh);
    s32 copyLen = calcSafeStrLen(reinterpret_cast<u8*>(sepStr.ptr()), nullCh);
    const s32 cap = static_cast<s32>(readBeU32(outStr + 8));
    if (copyLen >= cap)
        copyLen = cap - 1;
    if (copyLen > 0) {
        callSafeStrVtbl28(reinterpret_cast<u8*>(sepStr.ptr()));
        callVoid(kFnOSBlockMove, outBuf, static_cast<u32>((*sepStr.ptr())[0]),
                 static_cast<u32>(copyLen), 0u);
        if (copyLen > outLen)
            *botw::guest_to_host<u8>(outBuf + static_cast<u32>(copyLen)) = nullCh;
    }
#else
    (void)outStr;
    (void)inStr;
#endif
}

bool makeDirectoryWithParent(u8* self, u8* pathStr, u32 permission) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030a8430;
    if (self[76] == 0u)
        return false;

    botw::GuestLocal<u8> isExist;
    *isExist.ptr() = 0u;
    if (callS32(kFnCheckDirExist, self, isExist.ptr(), pathStr) == 0)
        return false;
    if (*isExist.ptr() != 0u)
        return true;

    botw::GuestLocal<std::array<u8, 524>> dirPathBuf;
    u8* const dirPath = dirPathBuf.ptr()->data();
    writeBeU32(dirPath + 0, botw::host_to_guest(dirPath) + 12u);
    writeBeU32(dirPath + 4, kVtblBufferedSafeString);
    writeBeU32(dirPath + 8, 512u);
    callVoid(kFnAssureTermination, dirPath);
    const u8 nullCh = readGlobalU8(kAddrNullChar);
    *botw::guest_to_host<u8>(readBeU32(dirPath + 0)) = nullCh;
    writeBeU32(dirPath + 4, kVtblFixedSafeString512);

    s32 missingDepth = 1;
    bool foundExisting = false;
    if (callS32(kFnGetParentDir, dirPath, pathStr) != 0) {
        for (;;) {
            *isExist.ptr() = 0u;
            if (callS32(kFnCheckDirExist, self, isExist.ptr(), dirPath) == 0)
                return false;
            if (*isExist.ptr() != 0u) {
                foundExisting = true;
                break;
            }
            const s32 hasParent = callS32(kFnGetParentDir, dirPath, dirPath);
            ++missingDepth;
            if (hasParent == 0)
                break;
        }
    }

    if (!foundExisting) {
        if (static_cast<s32>(readBeU32(dirPath + 8)) > 0)
            *botw::guest_to_host<u8>(readBeU32(dirPath + 0)) = nullCh;
        else
            calcSafeStrLen(dirPath, nullCh);
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> delimStr;
    (*delimStr.ptr())[0] = kAddrSlashDelimiter;
    (*delimStr.ptr())[1] = kVtblSafeString;

    const s32 pathEnd = calcSafeStrLen(pathStr, nullCh) + 1;
    s32 totalTokens = 0;
    for (s32 idx = 0; idx != pathEnd;) {
        ++totalTokens;
        idx = advanceTokenIndex(pathStr, idx, reinterpret_cast<u8*>(delimStr.ptr()), nullCh);
    }

    s32 skipTokens = totalTokens - missingDepth;
    botw::GuestLocal<std::array<u8, 140>> tokenBuf;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> subStr;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> emptyStr;

    for (s32 idx = 0; idx != pathEnd;) {
        if (skipTokens > 0) {
            --skipTokens;
            idx = advanceTokenIndex(pathStr, idx, reinterpret_cast<u8*>(delimStr.ptr()), nullCh);
            continue;
        }

        u8* const tokenStr = tokenBuf.ptr()->data();
        writeBeU32(tokenStr + 0, botw::host_to_guest(tokenStr) + 12u);
        writeBeU32(tokenStr + 4, kVtblBufferedSafeString);
        writeBeU32(tokenStr + 8, 128u);
        callVoid(kFnAssureTermination, tokenStr);
        *botw::guest_to_host<u8>(readBeU32(tokenStr + 0)) = nullCh;
        writeBeU32(tokenStr + 4, kVtblFixedSafeString128);

        const s32 nextIdx =
            advanceTokenIndex(pathStr, idx, reinterpret_cast<u8*>(delimStr.ptr()), nullCh);
        s32 segLen = (nextIdx - idx) - 1;
        const s32 curPathLen = calcSafeStrLen(pathStr, nullCh);
        const u32 segAddr = (idx < 0 || idx > curPathLen)
                                ? readGlobalU32(kAddrSafeStringEmpty)
                                : readBeU32(pathStr + 0) + static_cast<u32>(idx);

        (*subStr.ptr())[0] = segAddr;
        (*subStr.ptr())[1] = kVtblSafeString;
        callVoid(readGlobalU32(kVtblSafeString + 28u), subStr.ptr());

        const u32 tokDst = readBeU32(tokenStr + 0);
        const u32 segSrc = static_cast<u32>((*subStr.ptr())[0]);
        if (tokDst != segSrc) {
            if (segLen < 0)
                segLen = calcSafeStrLen(reinterpret_cast<u8*>(subStr.ptr()), nullCh);
            const s32 tokCap = static_cast<s32>(readBeU32(tokenStr + 8));
            if (segLen >= tokCap)
                segLen = tokCap - 1;
            callVoid(kFnOSBlockMove, tokDst, segSrc, static_cast<u32>(segLen), 0u);
            *botw::guest_to_host<u8>(tokDst + static_cast<u32>(segLen)) = nullCh;
        }

        (*emptyStr.ptr())[0] = kAddrEmptyLiteral;
        (*emptyStr.ptr())[1] = kVtblSafeString;
        callSafeStrVtbl28(dirPath);
        callSafeStrVtbl28(dirPath);
        callSafeStrVtbl28(reinterpret_cast<u8*>(emptyStr.ptr()));

        const u32 dirAddr = readBeU32(dirPath + 0);
        const u32 emptyAddr = static_cast<u32>((*emptyStr.ptr())[0]);
        bool isDirEmpty = (dirAddr == emptyAddr);
        if (!isDirEmpty) {
            const u8* p1 = botw::guest_to_host<const u8>(dirAddr);
            const u8* p2 = botw::guest_to_host<const u8>(emptyAddr);
            for (u32 step = 0; step < 0x80001u; ++step) {
                if (p1[step] != p2[step])
                    break;
                if (p1[step] == nullCh) {
                    isDirEmpty = true;
                    break;
                }
            }
        }

        if (!isDirEmpty)
            appendSafeStringToBuffered(dirPath, reinterpret_cast<u8*>(delimStr.ptr()), nullCh);
        appendSafeStringToBuffered(dirPath, tokenStr, nullCh);

        if (callS32(kFnMakeDirSingle, self, dirPath, permission) == 0)
            return false;

        idx = advanceTokenIndex(pathStr, idx, reinterpret_cast<u8*>(delimStr.ptr()), nullCh);
    }

    return true;
#else
    (void)self;
    (void)pathStr;
    (void)permission;
    return false;
#endif
}

BOTW_EXPORT(0x03097424, &makeDirectoryWithParent);
BOTW_EXPORT(0x0309a1c0, &removeDriveName);
BOTW_EXPORT(0x0309d8ec, &constructMethodTreeMgr);

} // namespace ksys
