// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace gsys {

#if BOTW_GUEST_LAYOUT
namespace detail_039c82f0_part2 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
constexpr u32 kZeroInitAddr = 0x04211384u;

constexpr u32 kFnAllocAligned = 0x0308e5a0u;
constexpr u32 kFnListPushBack = 0x0308e7e8u;
constexpr u32 kFnDirIterDestroy = 0x03096a5cu;
constexpr u32 kFnDirIterClose = 0x03096bb4u;
constexpr u32 kFnDirIterInit = 0x0309728cu;
constexpr u32 kFnDirIterNext = 0x03097338u;
constexpr u32 kFnConstructDisposer = 0x030a594cu;
constexpr u32 kFnSafeStringFormat = 0x030b0e10u;
constexpr u32 kFnBufferedSafeStringTerminate = 0x030b0fbcu;
constexpr u32 kFnHashCrc32 = 0x030c5d30u;

constexpr u32 kFnCreateTexHandle = 0x039a1e68u;
constexpr u32 kFnInitTexHandleBuilder = 0x039a1f64u;
constexpr u32 kFnResetArchiveState = 0x039be3c0u;
constexpr u32 kFnLookupHandlerTableIdx = 0x039becd4u;
constexpr u32 kFnGetRenderListLinkBase = 0x039c1b0cu;
constexpr u32 kFnAllocRenderListNode = 0x039c1b90u;
constexpr u32 kFnHandlerListPushBack = 0x039c9804u;
constexpr u32 kFnSlotBufferAt = 0x039c9948u;

constexpr u32 kFnAdjustHandlerPriority = 0x03a54870u;
constexpr u32 kFnGetTexCount = 0x03a646e0u;
constexpr u32 kFnGetTexName = 0x03a646e8u;
constexpr u32 kFnGetTexResource = 0x03a64758u;
constexpr u32 kFnInitTexData = 0x03a7e38cu;
constexpr u32 kFnBindTexSampler = 0x03a82dc8u;
constexpr u32 kFnLoadTexData = 0x03aee148u;
constexpr u32 kFnResolveResFile = 0x03c07520u;

constexpr u32 kVtableDirIterBase = 0x1025f6fcu;
constexpr u32 kVtableDirIterOuter = 0x1025f814u;
constexpr u32 kVtableDirIterInitBase = 0x1025f928u;
constexpr u32 kVtableDirIterInitOuter = 0x1025fa20u;
constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kAddrNullChar = 0x10263a00u;
constexpr u32 kAddrEmptySafeString = 0x10549fecu;

constexpr u32 kAddrArcDriveName = 0x10350490u;
constexpr u32 kVtableDirEntryBuf = 0x10350614u;
constexpr u32 kVtableDirIterNameBuf = 0x1035067cu;
constexpr u32 kVtableDirIterCtorTail = 0x103506b4u;
constexpr u32 kVtableDirIterTail = 0x103506d4u;
constexpr u32 kVtableHandlerSubBase = 0x10351078u;
constexpr u32 kVtableHandlerBase = 0x10351288u;

constexpr u32 kAddrBgenvExtStr = 0x10352684u;
constexpr u32 kAddrDotStr = 0x1035268cu;
constexpr u32 kAddrSlashStr = 0x1035268eu;
constexpr u32 kAddrRootPathStr = 0x10352690u;
constexpr u32 kAddrDefaultNodeFmt = 0x10352694u;
constexpr u32 kAddrHandlerInfoTable = 0x1047de18u;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxSafeStringCmpCount = 0x80001u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

inline u8* offsetGuest(u8* base, s32 offset) {
    return guestPtr(toGuestAddr(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8 readU8(const u8* base, s32 offset) { return base[offset]; }

inline void writeU8(u8* base, s32 offset, u8 value) { base[offset] = value; }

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

inline void writeS32(u8* base, s32 offset, s32 value) {
    writeU32(base, offset, static_cast<u32>(value));
}

struct InlinedHandlerSpec {
    u32 slotId;
    u32 vtblAddr;
    bool useCallPush;
};

struct CalledHandlerSpec {
    u32 slotId;
    u32 ctorAddr;
    u32 overrideVtblAddr;
};

inline void initInlinedHandler(u8* self, u8* resObj, u8* heap, const InlinedHandlerSpec& spec) {
    u8* node = botw::abi::call<u8*>(kFnAllocAligned, 0x30u, heap, 4u);
    if (node != nullptr) {
        u32 slotPtr = readU32(self, 0x86c);
        if (spec.slotId != 0u && readU32(self, 0x868) > spec.slotId) {
            slotPtr += spec.slotId * 8u;
        }
        const u32 nodeAddr = toGuestAddr(node);
        const u32 listAddr = nodeAddr + 0x0cu;
        writeU32(node, 0x00, toGuestAddr(self));
        writeU32(node, 0x04, spec.slotId);
        writeU32(node, 0x08, slotPtr);
        writeU32(node, 0x20, kVtableHandlerSubBase);
        writeU32(node, 0x0c, listAddr);
        writeU32(node, 0x10, listAddr);
        writeU32(node, 0x14, 0u);
        writeU32(node, 0x18, 0u);
        writeU32(node, 0x1c, 0u);
        writeU32(node, 0x20, kVtableHandlerBase);

        const s32 tableIdx = botw::abi::call<s32>(kFnLookupHandlerTableIdx, spec.slotId);
        writeS32(node, 0x24, tableIdx);
        const u32 entryA = kAddrHandlerInfoTable + (static_cast<u32>(tableIdx) << 5);
        const u32 hashA = botw::abi::call<u32>(kFnHashCrc32, guestPtr(readGuestU32(entryA + 8u)));
        writeU32(node, 0x28, hashA);

        const s32 tableIdx2 = readS32(node, 0x24);
        const u32 entryB = kAddrHandlerInfoTable + (static_cast<u32>(tableIdx2) << 5);
        const u32 hashB = botw::abi::call<u32>(kFnHashCrc32, guestPtr(readGuestU32(entryB + 12u)));
        writeU32(node, 0x2c, hashB);
        writeU32(node, 0x20, spec.vtblAddr);
    }

    if (spec.useCallPush) {
        botw::abi::call<void>(kFnHandlerListPushBack, offsetGuest(resObj, 0x8c), node);
    } else {
        const s32 count = readS32(resObj, 0x8c);
        const s32 cap = readS32(resObj, 0x90);
        if (count < cap) {
            const u32 bufAddr = readU32(resObj, 0x94);
            writeGuestU32(bufAddr + (static_cast<u32>(count) << 2),
                          node != nullptr ? toGuestAddr(node) : 0u);
            writeS32(resObj, 0x8c, readS32(resObj, 0x8c) + 1);
        }
    }
}

inline void initCalledHandler(u8* self, u8* resObj, u8* heap, const CalledHandlerSpec& spec) {
    u8* node = botw::abi::call<u8*>(kFnAllocAligned, 0x30u, heap, 4u);
    u8* outNode = node;
    if (node != nullptr) {
        u8* slotPtr = botw::abi::call<u8*>(kFnSlotBufferAt, offsetGuest(self, 0x868), spec.slotId);
        u8* constructed = botw::abi::call<u8*>(spec.ctorAddr, node, self, spec.slotId, slotPtr);
        if (spec.overrideVtblAddr != 0u) {
            writeU32(node, 0x20, spec.overrideVtblAddr);
            outNode = node;
        } else {
            outNode = constructed;
        }
    }
    botw::abi::call<void>(kFnHandlerListPushBack, offsetGuest(resObj, 0x8c), outNode);
}

inline void writeSafeString(u32 strObjAddr, u32 cstrAddr) {
    writeGuestU32(strObjAddr, cstrAddr);
    writeGuestU32(strObjAddr + 4u, kVtableSafeString);
}

inline void callAssureTermination(u32 strObjAddr) {
    const u32 vtblAddr = readGuestU32(strObjAddr + 4u);
    const u32 fnAddr = readGuestU32(vtblAddr + 0x1cu);
    botw::abi::call<void>(fnAddr, guestPtr(strObjAddr));
}

inline s32 calcStringLengthBounded(u32 cstrAddr, u8 nulByte) {
    if (readGuestU8(cstrAddr) == nulByte) {
        return 0;
    }
    s32 len = 0;
    u32 cursor = cstrAddr;
    while (true) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
        ++cursor;
        if (readGuestU8(cursor) == nulByte) {
            return len;
        }
    }
}

inline bool isEqualSafeStringBounded(u32 lhsObjAddr, u32 rhsObjAddr, u8 nulByte) {
    callAssureTermination(lhsObjAddr);
    callAssureTermination(lhsObjAddr);
    const u32 lhsCStr = readGuestU32(lhsObjAddr);
    callAssureTermination(rhsObjAddr);
    const u32 rhsCStr = readGuestU32(rhsObjAddr);
    if (lhsCStr == rhsCStr) {
        return true;
    }
    u32 lhsCursor = lhsCStr;
    u32 rhsCursor = rhsCStr;
    for (u32 rem = kMaxSafeStringCmpCount; rem != 0u; --rem) {
        const u8 lhsCh = readGuestU8(lhsCursor);
        const u8 rhsCh = readGuestU8(rhsCursor);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nulByte) {
            return true;
        }
        ++lhsCursor;
        ++rhsCursor;
    }
    return false;
}

inline bool isEqualPrefixBounded(u32 lhsObjAddr, u32 rhsObjAddr, s32 prefixLen, u8 nulByte) {
    callAssureTermination(lhsObjAddr);
    const u32 lhsCStr = readGuestU32(lhsObjAddr);
    callAssureTermination(rhsObjAddr);
    const u32 rhsCStr = readGuestU32(rhsObjAddr);
    if (lhsCStr == rhsCStr || prefixLen <= 0) {
        return true;
    }
    u32 lhsCursor = lhsCStr;
    u32 rhsCursor = rhsCStr;
    s32 rem = prefixLen;
    while (true) {
        const u8 lhsCh = readGuestU8(lhsCursor);
        const u8 rhsCh = readGuestU8(rhsCursor);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nulByte) {
            return true;
        }
        --rem;
        if (rem == 0) {
            return true;
        }
        ++lhsCursor;
        ++rhsCursor;
    }
}

inline s32 rfindSafeString(u32 haystackObjAddr, u32 needleCStrAddr, u8 nulByte) {
    botw::GuestLocal<std::array<u8, 8>> needleLocal{};
    botw::GuestLocal<std::array<u8, 8>> probeLocal{};
    const u32 needleObjAddr = toGuestAddr(needleLocal.ptr()->data());
    const u32 probeObjAddr = toGuestAddr(probeLocal.ptr()->data());
    writeSafeString(needleObjAddr, needleCStrAddr);

    callAssureTermination(haystackObjAddr);
    const s32 haystackLen = calcStringLengthBounded(readGuestU32(haystackObjAddr), nulByte);

    callAssureTermination(needleObjAddr);
    const s32 needleLen = calcStringLengthBounded(readGuestU32(needleObjAddr), nulByte);

    s32 pos = haystackLen - needleLen;
    if (pos < 0) {
        return -1;
    }
    const u32 safeTermFn = readGuestU32(kVtableSafeString + 0x1cu);
    for (; pos >= 0; --pos) {
        const u32 sliceCStr = readGuestU32(haystackObjAddr) + static_cast<u32>(pos);
        writeSafeString(probeObjAddr, sliceCStr);
        botw::abi::call<void>(safeTermFn, guestPtr(probeObjAddr));
        if (isEqualPrefixBounded(probeObjAddr, needleObjAddr, needleLen, nulByte)) {
            return pos;
        }
    }
    return -1;
}

inline void copyBufferedSafeString(u32 dstObjAddr, u32 srcObjAddr, u8 nulByte) {
    const u32 dstBufAddr = readGuestU32(dstObjAddr);
    callAssureTermination(srcObjAddr);
    const u32 srcCStr = readGuestU32(srcObjAddr);
    if (dstBufAddr == srcCStr) {
        return;
    }
    callAssureTermination(srcObjAddr);
    s32 copyLen = calcStringLengthBounded(readGuestU32(srcObjAddr), nulByte);
    const s32 dstCap = readGuestS32(dstObjAddr + 8u);
    if (copyLen >= dstCap) {
        copyLen = dstCap - 1;
    }
    botw::abi::call<void>(kOSBlockMoveAddr, guestPtr(dstBufAddr), guestPtr(srcCStr),
                          static_cast<u32>(copyLen), 0u);
    writeGuestU8(dstBufAddr + static_cast<u32>(copyLen), nulByte);
}

inline void initDirEntryBuffer(u32 readNumAddr, u32 dirEntryAddr, u32 dirEntryBufAddr,
                               u32 isDirAddr, u8 nulByte) {
    writeGuestU32(readNumAddr, 0u);
    writeGuestU32(dirEntryAddr + 0x00u, dirEntryBufAddr);
    writeGuestU32(dirEntryAddr + 0x04u, kVtableBufferedSafeString);
    writeGuestU32(dirEntryAddr + 0x08u, 256u);
    botw::abi::call<void>(kFnBufferedSafeStringTerminate, guestPtr(dirEntryAddr));
    writeGuestU8(readGuestU32(dirEntryAddr), nulByte);
    writeGuestU32(dirEntryAddr + 0x04u, kVtableDirEntryBuf);
    writeGuestU8(isDirAddr, 0u);
}

} // namespace detail_039c82f0_part2
#endif

void loadArchiveEntries(u8* self, u8* resObj, u8* archiveRes, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039c82f0_part2;

    botw::GuestLocal<std::array<u8, 8>> arcStrLocal{};
    const u32 arcStrAddr = toGuestAddr(arcStrLocal.ptr()->data());
    writeSafeString(arcStrAddr, kAddrArcDriveName);

    botw::GuestLocal<std::array<u8, 0x84>> devStorage{};
    const u32 devBase = toGuestAddr(devStorage.ptr()->data());
    writeGuestU32(devBase + 0x00u, 0u);
    writeGuestU32(devBase + 0x04u, 0u);
    writeGuestU32(devBase + 0x08u, devBase);
    writeGuestU32(devBase + 0x0cu, 0u);
    botw::abi::call<void>(kFnConstructDisposer, guestPtr(devBase + 0x10u));

    writeGuestU32(devBase + 0x50u, kVtableDirIterInitBase);
    writeGuestU32(devBase + 0x1cu, kVtableDirIterInitOuter);
    const u32 driveNameAddr = devBase + 0x20u;
    writeGuestU32(driveNameAddr + 0x00u, devBase + 0x2cu);
    writeGuestU32(driveNameAddr + 0x04u, kVtableBufferedSafeString);
    writeGuestU32(driveNameAddr + 0x08u, 32u);
    botw::abi::call<void>(kFnBufferedSafeStringTerminate, guestPtr(driveNameAddr));

    const u8 nulByte = readGuestU8(kAddrNullChar);
    writeGuestU8(readGuestU32(driveNameAddr), nulByte);
    writeGuestU8(devBase + 0x4cu, 1u);
    writeGuestU32(driveNameAddr + 0x04u, kVtableDirIterNameBuf);
    copyBufferedSafeString(driveNameAddr, arcStrAddr, nulByte);

    writeGuestU32(devBase + 0x1cu, kVtableDirIterOuter);
    writeGuestU32(devBase + 0x50u, kVtableDirIterBase);
    writeGuestU32(devBase + 0x54u, toGuestAddr(archiveRes));

    const u32 dirHandleAddr = devBase + 0x58u;
    writeGuestU32(dirHandleAddr + 0x00u, 0u);
    writeGuestU32(dirHandleAddr + 0x04u, 0u);
    writeGuestU32(dirHandleAddr + 0x28u, kVtableDirIterCtorTail);
    botw::abi::call<void>(kZeroInitAddr, guestPtr(dirHandleAddr + 0x08u), 32u);
    writeGuestU32(dirHandleAddr + 0x28u, kVtableDirIterTail);

    botw::GuestLocal<std::array<u8, 8>> rootStrLocal{};
    const u32 rootStrAddr = toGuestAddr(rootStrLocal.ptr()->data());
    writeSafeString(rootStrAddr, kAddrRootPathStr);
    botw::abi::call<void>(kFnDirIterInit, guestPtr(devBase), guestPtr(dirHandleAddr),
                          guestPtr(rootStrAddr));

    const u32 bgenvHash = botw::abi::call<u32>(kFnHashCrc32, guestPtr(kAddrBgenvExtStr));
    botw::abi::call<void>(kFnResetArchiveState, self, resObj);

    botw::GuestLocal<botw::be<u32>> readNumLocal{};
    const u32 readNumAddr = toGuestAddr(readNumLocal.ptr());
    botw::GuestLocal<std::array<u8, 0x10d>> dirEntryStorage{};
    const u32 dirEntryAddr = toGuestAddr(dirEntryStorage.ptr()->data());
    const u32 dirEntryBufAddr = dirEntryAddr + 0x0cu;
    const u32 isDirAddr = dirEntryAddr + 0x10cu;

    botw::GuestLocal<std::array<u8, 8>> extStrLocal{};
    const u32 extStrAddr = toGuestAddr(extStrLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> cmpStrLocal{};
    const u32 cmpStrAddr = toGuestAddr(cmpStrLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> fileNameStrLocal{};
    const u32 fileNameStrAddr = toGuestAddr(fileNameStrLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> fileInfoLocal{};
    const u32 fileInfoAddr = toGuestAddr(fileInfoLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 0x500>> fileNodesLocal{};
    const u32 fileNodesAddr = toGuestAddr(fileNodesLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 0xa0>> texDataLocal{};
    botw::GuestLocal<std::array<u8, 8>> texNameStrLocal{};
    const u32 texNameStrAddr = toGuestAddr(texNameStrLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 3072>> sharedNodesLocal{};
    const u32 sharedNodesAddr = toGuestAddr(sharedNodesLocal.ptr()->data());

    const u32 safeTermFn = readGuestU32(kVtableSafeString + 0x1cu);

    while (true) {
        initDirEntryBuffer(readNumAddr, dirEntryAddr, dirEntryBufAddr, isDirAddr, nulByte);
        const u32 readOk =
            botw::abi::call<u32>(kFnDirIterNext, guestPtr(devBase), guestPtr(readNumAddr),
                                 guestPtr(dirHandleAddr), guestPtr(dirEntryAddr), 1u);
        if (readOk == 0u || readGuestU32(readNumAddr) == 0u) {
            break;
        }
        if (readGuestU8(isDirAddr) != 0u) {
            continue;
        }

        const s32 dotPos = rfindSafeString(dirEntryAddr, kAddrDotStr, nulByte);
        callAssureTermination(dirEntryAddr);
        const u32 entryCStr = readGuestU32(dirEntryAddr);
        const s32 entryLen = calcStringLengthBounded(entryCStr, nulByte);
        const s32 extStart = dotPos + 1;
        if (extStart < 0 || extStart > entryLen) {
            writeSafeString(extStrAddr, readGuestU32(kAddrEmptySafeString));
        } else {
            writeSafeString(extStrAddr, entryCStr + static_cast<u32>(extStart));
        }
        botw::abi::call<void>(safeTermFn, guestPtr(extStrAddr));

        const u32 extHash = botw::abi::call<u32>(kFnHashCrc32, guestPtr(readGuestU32(extStrAddr)));
        if (extHash == bgenvHash) {
            writeSafeString(cmpStrAddr, kAddrBgenvExtStr);
            if (isEqualSafeStringBounded(extStrAddr, cmpStrAddr, nulByte)) {
                continue;
            }
        }

        writeGuestU32(fileInfoAddr + 0u, 0u);
        writeGuestU32(fileInfoAddr + 4u, 0u);

        const s32 slashPos = rfindSafeString(dirEntryAddr, kAddrSlashStr, nulByte);
        callAssureTermination(dirEntryAddr);
        const u32 entryCStr2 = readGuestU32(dirEntryAddr);
        const s32 entryLen2 = calcStringLengthBounded(entryCStr2, nulByte);
        const s32 baseStart = slashPos + 1;
        if (baseStart < 0 || baseStart > entryLen2) {
            writeSafeString(fileNameStrAddr, readGuestU32(kAddrEmptySafeString));
        } else {
            writeSafeString(fileNameStrAddr, entryCStr2 + static_cast<u32>(baseStart));
        }

        const u32 arcVtbl = readU32(archiveRes, 0);
        const u32 fnGetFile = readGuestU32(arcVtbl + 0x34u);
        const u32 fileData = botw::abi::call<u32>(fnGetFile, archiveRes, guestPtr(dirEntryAddr),
                                                  guestPtr(fileInfoAddr));
        botw::abi::call<void>(kOSBlockSetAddr, guestPtr(fileNodesAddr), 0u, 0x500u);

        const u32 handlerCount = readU32(resObj, 0x8c);
        u32 handlerIter = readU32(resObj, 0x94);
        const u32 handlerEnd = handlerIter + (handlerCount << 2);
        while (handlerIter != handlerEnd) {
            u8* handler = guestPtr(readGuestU32(handlerIter));
            const u32 kind =
                botw::abi::call<u32>(readGuestU32(readU32(handler, 0x20) + 0x1cu), handler);

            u8* handler2 = guestPtr(readGuestU32(handlerIter));
            const u32 matchSlot = (kind != 0u) ? 0x5cu : 0x54u;
            const u32 fnMatch = readGuestU32(readU32(handler2, 0x20) + matchSlot);
            const u32 matched = botw::abi::call<u32>(fnMatch, handler2, guestPtr(fileNameStrAddr),
                                                     guestPtr(extStrAddr), extHash);
            if (matched != 0u) {
                u8* hType = guestPtr(readGuestU32(handlerIter));
                const u32 typeId =
                    botw::abi::call<u32>(readGuestU32(readU32(hType, 0x20) + 0x1cu), hType);

                u8* hPrioA = guestPtr(readGuestU32(handlerIter));
                const s32 prioA =
                    botw::abi::call<s32>(readGuestU32(readU32(hPrioA, 0x20) + 0x2cu), hPrioA);
                u8* hPrioB = guestPtr(readGuestU32(handlerIter));
                const s32 prioB =
                    botw::abi::call<s32>(readGuestU32(readU32(hPrioB, 0x20) + 0x2cu), hPrioB);
                if (prioA < 0) {
                    botw::abi::call<void>(kFnAdjustHandlerPriority, static_cast<u32>(-prioB));
                }

                u8* hBind = guestPtr(readGuestU32(handlerIter));
                writeU32(hBind, 0x1c, readU32(self, 0x1f0));
                const u32 slotEntryAddr = readU32(hBind, 8);
                const u32 fileSize = readGuestU32(fileInfoAddr + 4u);
                if (readGuestU32(slotEntryAddr) != fileData ||
                    readGuestU32(slotEntryAddr + 4u) != fileSize) {
                    writeGuestU32(slotEntryAddr + 4u, fileSize);
                    writeGuestU32(slotEntryAddr, fileData);
                }
                botw::abi::call<void>(readGuestU32(readU32(hBind, 0x20) + 0x8cu), hBind);

                u8* hSub = guestPtr(readGuestU32(handlerIter));
                const u32 subCount =
                    botw::abi::call<u32>(readGuestU32(readU32(hSub, 0x20) + 0x64u), hSub);
                const u32 rowAddr = fileNodesAddr + (typeId << 8);
                bool createdNew = false;
                if (readGuestU32(rowAddr) == 0u) {
                    u8* hKind2 = guestPtr(readGuestU32(handlerIter));
                    const u32 kind2 =
                        botw::abi::call<u32>(readGuestU32(readU32(hKind2, 0x20) + 0x1cu), hKind2);
                    u8 nodeFlags = (kind2 == 0u) ? 3u : 2u;
                    for (u32 s = 0u; s < subCount; ++s) {
                        u8* node = botw::abi::call<u8*>(kFnAllocRenderListNode, self, resObj);
                        const u32 nodeAddr = toGuestAddr(node);
                        copyBufferedSafeString(nodeAddr + 4u, dirEntryAddr, nulByte);
                        writeU32(node, 0xe0, fileData);
                        writeU32(node, 0xe4, readGuestU32(fileInfoAddr + 4u));
                        writeU8(node, 0xdc, static_cast<u8>(readU8(node, 0xdc) | nodeFlags));
                        writeU32(node, 0xe8, s);

                        u8* hInit = guestPtr(readGuestU32(handlerIter));
                        botw::abi::call<void>(readGuestU32(readU32(hInit, 0x20) + 0x6cu), hInit,
                                              offsetGuest(node, 0x90), s);
                        writeGuestU32(rowAddr + (s << 2), nodeAddr);
                        nodeFlags = 2u;
                    }
                    createdNew = true;
                }

                for (u32 s = 0u; s < subCount; ++s) {
                    u8* hLink = guestPtr(readGuestU32(handlerIter));
                    const u32 nodeAddr = readGuestU32(rowAddr + (s << 2));
                    const u32 linkBase =
                        botw::abi::call<u32>(kFnGetRenderListLinkBase, self, guestPtr(nodeAddr));
                    const u32 linkOffset = readU32(hLink, 0x18);
                    botw::abi::call<void>(kFnListPushBack, offsetGuest(hLink, 0x0c),
                                          guestPtr(linkBase + linkOffset));
                    writeU32(hLink, 0x14, readU32(hLink, 0x14) + 1u);
                }

                if (createdNew) {
                    if (typeId == 2u) {
                        u8* texRes = botw::abi::call<u8*>(kFnResolveResFile, guestPtr(fileData));
                        if (readU32(resObj, 0x250) == 0u) {
                            u8* builder = botw::abi::call<u8*>(kFnInitTexHandleBuilder,
                                                               guestPtr(sharedNodesAddr), texRes);
                            const u64 pair =
                                botw::abi::call<u64>(kFnCreateTexHandle, builder, heap);
                            writeU32(resObj, 0x250, static_cast<u32>(pair >> 32));
                        }
                        s32 texIdx = 0;
                        while (texIdx < botw::abi::call<s32>(kFnGetTexCount, texRes)) {
                            u8* texObj = botw::abi::call<u8*>(kFnGetTexResource, texRes, texIdx);
                            botw::abi::call<void>(kFnInitTexData, texDataLocal.ptr());
                            botw::abi::call<void>(kFnLoadTexData, texDataLocal.ptr(), texObj);

                            const u32 nameCap = readU32(resObj, 0x254);
                            u32 nameElemAddr = readU32(resObj, 0x258);
                            if (static_cast<u32>(texIdx) < nameCap) {
                                nameElemAddr += static_cast<u32>(texIdx) * 8u;
                            }
                            const u32 nameElemVtbl = readGuestU32(nameElemAddr + 4u);
                            const u32 texNameCStr =
                                botw::abi::call<u32>(kFnGetTexName, texRes, texIdx);
                            writeSafeString(texNameStrAddr, texNameCStr);
                            botw::abi::call<void>(readGuestU32(nameElemVtbl + 0x14u),
                                                  guestPtr(nameElemAddr), guestPtr(texNameStrAddr));

                            const u32 sampCap = readU32(resObj, 0x25c);
                            u32 sampElemAddr = readU32(resObj, 0x260);
                            if (static_cast<u32>(texIdx) < sampCap) {
                                sampElemAddr += static_cast<u32>(texIdx) * 0x17cu;
                            }
                            botw::abi::call<void>(kFnBindTexSampler, guestPtr(sampElemAddr),
                                                  texDataLocal.ptr());
                            ++texIdx;
                        }
                        writeU32(resObj, 0x264, botw::abi::call<u32>(kFnGetTexCount, texRes));
                    } else if (typeId == 3u) {
                        u8* res3 = botw::abi::call<u8*>(kFnResolveResFile, guestPtr(fileData));
                        if (readU32(resObj, 0x250) == 0u) {
                            u8* builder = botw::abi::call<u8*>(kFnInitTexHandleBuilder,
                                                               guestPtr(sharedNodesAddr), res3);
                            const u64 pair =
                                botw::abi::call<u64>(kFnCreateTexHandle, builder, heap);
                            writeU32(resObj, 0x250, static_cast<u32>(pair >> 32));
                        }
                    }
                }
            }
            handlerIter += 4u;
        }
    }

    for (u32 i = 0u; i < 48u; ++i) {
        writeGuestU32(sharedNodesAddr + (i << 6), 0u);
    }

    const u32 totalHandlers = readU32(resObj, 0x8c);
    const u32 handlerBegin = readU32(resObj, 0x94);
    const u32 handlerEnd2 = handlerBegin + (totalHandlers << 2);
    botw::GuestLocal<std::array<u8, 8>> curExtLocal{};
    const u32 curExtAddr = toGuestAddr(curExtLocal.ptr()->data());
    botw::GuestLocal<std::array<u8, 8>> prevExtLocal{};
    const u32 prevExtAddr = toGuestAddr(prevExtLocal.ptr()->data());

    for (u32 curIter = handlerBegin; curIter != handlerEnd2; curIter += 4u) {
        u8* curHandler = guestPtr(readGuestU32(curIter));
        const u32 curSlotId = readU32(curHandler, 4);
        const u32 curRowAddr = sharedNodesAddr + (curSlotId << 6);

        for (u32 prevIter = readU32(resObj, 0x94); prevIter != curIter; prevIter += 4u) {
            u8* curH = guestPtr(readGuestU32(curIter));
            const u32 curExtCStr =
                botw::abi::call<u32>(readGuestU32(readU32(curH, 0x20) + 0x4cu), curH);
            writeSafeString(curExtAddr, curExtCStr);

            u8* prevH = guestPtr(readGuestU32(prevIter));
            const u32 prevExtCStr =
                botw::abi::call<u32>(readGuestU32(readU32(prevH, 0x20) + 0x4cu), prevH);
            writeSafeString(prevExtAddr, prevExtCStr);

            if (isEqualSafeStringBounded(curExtAddr, prevExtAddr, nulByte)) {
                u8* matchedPrev = guestPtr(readGuestU32(prevIter));
                const u32 prevRowAddr = sharedNodesAddr + (readU32(matchedPrev, 4) << 6);
                for (u32 w = 0u; w < 16u; ++w) {
                    writeGuestU32(curRowAddr + (w << 2), readGuestU32(prevRowAddr + (w << 2)));
                }
                break;
            }
        }

        u8* curHCheck = guestPtr(readGuestU32(curIter));
        const u32 hasDefaults =
            botw::abi::call<u32>(readGuestU32(readU32(curHCheck, 0x20) + 0x74u), curHCheck);
        if (hasDefaults != 0u && readGuestU32(curRowAddr) == 0u) {
            u8* curHCount = guestPtr(readGuestU32(curIter));
            const u32 defCount =
                botw::abi::call<u32>(readGuestU32(readU32(curHCount, 0x20) + 0x74u), curHCount);
            for (u32 d = 0u; d < defCount; ++d) {
                u8* node = botw::abi::call<u8*>(kFnAllocRenderListNode, self, resObj);
                u8* curHExt = guestPtr(readGuestU32(curIter));
                const u32 extCStr =
                    botw::abi::call<u32>(readGuestU32(readU32(curHExt, 0x20) + 0x4cu), curHExt);
                botw::abi::call<void>(kFnSafeStringFormat, offsetGuest(node, 4),
                                      guestPtr(kAddrDefaultNodeFmt), guestPtr(extCStr));
                writeU32(node, 0xe4, 0u);
                writeS32(node, 0xe8, -1 - static_cast<s32>(d));
                writeU32(node, 0xe0, 0u);
                writeU8(node, 0xdc, static_cast<u8>(readU8(node, 0xdc) | 6u));

                u8* curHDef = guestPtr(readGuestU32(curIter));
                botw::abi::call<void>(readGuestU32(readU32(curHDef, 0x20) + 0x7cu), curHDef,
                                      offsetGuest(node, 0x90), d);
                writeGuestU32(curRowAddr + (d << 2), toGuestAddr(node));
            }
            u8* curHTerm = guestPtr(readGuestU32(curIter));
            const u32 defCount2 =
                botw::abi::call<u32>(readGuestU32(readU32(curHTerm, 0x20) + 0x74u), curHTerm);
            writeGuestU32(curRowAddr + (defCount2 << 2), 0u);
        }

        for (u32 idx = 0u; readGuestU32(curRowAddr + (idx << 2)) != 0u; ++idx) {
            const u32 nodeAddr = readGuestU32(curRowAddr + (idx << 2));
            u8* curHLink = guestPtr(readGuestU32(curIter));
            const u32 linkBase =
                botw::abi::call<u32>(kFnGetRenderListLinkBase, self, guestPtr(nodeAddr));
            const u32 linkOffset = readU32(curHLink, 0x18);
            botw::abi::call<void>(kFnListPushBack, offsetGuest(curHLink, 0x0c),
                                  guestPtr(linkBase + linkOffset));
            writeU32(curHLink, 0x14, readU32(curHLink, 0x14) + 1u);
        }
    }

    botw::abi::call<void>(kFnDirIterClose, guestPtr(devBase), guestPtr(dirHandleAddr));
    writeGuestU32(dirHandleAddr + 0x28u, kVtableDirIterTail);
    const u32 handleDevAddr = readGuestU32(dirHandleAddr + 4u);
    if (handleDevAddr != 0u) {
        botw::abi::call<void>(kFnDirIterClose, guestPtr(handleDevAddr), guestPtr(dirHandleAddr));
    }
    writeGuestU32(devBase + 0x1cu, kVtableDirIterOuter);
    botw::abi::call<void>(kFnDirIterDestroy, guestPtr(devBase), 0u);
#else
    (void)self;
    (void)resObj;
    (void)archiveRes;
    (void)heap;
#endif
}
BOTW_EXPORT(0x039c1e50, &loadArchiveEntries);

} // namespace gsys
