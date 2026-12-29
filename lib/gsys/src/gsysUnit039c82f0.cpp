// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"
#include "codec/seadHashCRC32.h"
#include "container/seadListImpl.h"
#include "prim/seadSafeString.h"

#include <array>
#include <cstdint>

namespace gsys {

namespace detail_039c82f0 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kZeroInitAddr = 0x04211384u;

constexpr u32 kConstructDisposerAddr = 0x030a594cu;
constexpr u32 kSafeStringAppendCharAddr = 0x03a4fe90u;
constexpr u32 kDirIterInitAddr = 0x0309728cu;
constexpr u32 kDirIterNextAddr = 0x03097338u;
constexpr u32 kDirIterCloseAddr = 0x03096bb4u;
constexpr u32 kDirIterDestroyAddr = 0x03096a5cu;
constexpr u32 kAllocRenderListNodeAddr = 0x039c1b90u;
constexpr u32 kGetRenderListLinkOffsetAddr = 0x039c1b0cu;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kBufferedSafeStringAssureTermSlotAddr = 0x1026396cu;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;

constexpr u32 kArchiveRootNameAddr = 0x10350490u;
constexpr u32 kExtDotStrAddr = 0x103504ecu;
constexpr u32 kPathSepStrAddr = 0x103504eeu;
constexpr u32 kArchiveEntryDotStrAddr = 0x1035269cu;
constexpr u32 kArchiveTargetExtStrAddr = 0x103526a0u;
constexpr u32 kDirIterRootStrAddr = 0x103526a8u;
constexpr u32 kRefPrefixDelimStrAddr = 0x103526a9u;
constexpr u32 kRefSlashDelimStrAddr = 0x103526abu;
constexpr u32 kLookupSlashDelimStrAddr = 0x103526adu;

constexpr u32 kDirIterBaseVtable = 0x1025f6fcu;
constexpr u32 kDirIterOuterVtable = 0x1025f814u;
constexpr u32 kDirIterInitBaseVtable = 0x1025f928u;
constexpr u32 kDirIterInitOuterVtable = 0x1025fa20u;
constexpr u32 kDirEntryBufVtable = 0x10350614u;
constexpr u32 kDirIterNameBufVtable = 0x1035067cu;
constexpr u32 kDirIterCtorTailVtable = 0x103506b4u;
constexpr u32 kDirIterTailVtable = 0x103506d4u;
constexpr u32 kLookupBufInitVtable = 0x103507d4u;
constexpr u32 kPathBufVtable = 0x10350804u;

constexpr u32 kRefGroupKeyAddr = 0x1047dd84u;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxSafeStringCmpCount = 0x80001u;
constexpr u32 kResourceGroupStride = 0x0cu;
constexpr u32 kResourceEntryStride = 0x0cu;
constexpr u32 kResourceSubStride = 0x08u;
constexpr u32 kPathEntryStride = 0x3d4u;

u32 readGuestU32(u32 addr) { return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr)); }

s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

u16 readGuestU16(u32 addr) { return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr)); }

u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

void writeGuestU32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }

void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

u8* toHostPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u32 addGuestOffset(u32 baseAddr, u32 offset) { return static_cast<u32>(baseAddr + offset); }

void writeSafeString(u32 strObjAddr, u32 cstrAddr) {
    writeGuestU32(strObjAddr + 0x00u, cstrAddr);
    writeGuestU32(strObjAddr + 0x04u, kSafeStringVtable);
}

void initBufferedSafeString(u32 strObjAddr, u32 bufAddr, u32 bufSize) {
    writeGuestU32(strObjAddr + 0x00u, bufAddr);
    writeGuestU32(strObjAddr + 0x04u, kBufferedSafeStringVtable);
    writeGuestU32(strObjAddr + 0x08u, bufSize);
    botw::guest_to_host<sead::BufferedSafeString>(strObjAddr)->assureTerminationImpl_();
}

void callAssureTermination(u32 strObjAddr) {
    const u32 vtableAddr = readGuestU32(addGuestOffset(strObjAddr, 4u));
    const u32 fnAddr = readGuestU32(addGuestOffset(vtableAddr, 0x1cu));
    botw::abi::call<void>(fnAddr, toHostPtr(strObjAddr));
}

s32 calcStringLengthBounded(u32 cstrAddr, u8 nulByte) {
    if (readGuestU8(cstrAddr) == nulByte) {
        return 0;
    }
    s32 length = 0;
    u32 cursor = cstrAddr;
    while (true) {
        ++length;
        if (length > kMaxSafeStringLen) {
            return 0;
        }
        cursor = addGuestOffset(cursor, 1u);
        if (readGuestU8(cursor) == nulByte) {
            return length;
        }
    }
}

bool isEqualSafeStringBounded(u32 lhsObjAddr, u32 rhsObjAddr, u8 nulByte) {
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
    for (u32 remaining = kMaxSafeStringCmpCount; remaining != 0u; --remaining) {
        const u8 lhsCh = readGuestU8(lhsCursor);
        const u8 rhsCh = readGuestU8(rhsCursor);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nulByte) {
            return true;
        }
        lhsCursor = addGuestOffset(lhsCursor, 1u);
        rhsCursor = addGuestOffset(rhsCursor, 1u);
    }
    return false;
}

bool isEqualPrefixBounded(u32 lhsObjAddr, u32 rhsObjAddr, s32 prefixLen, u8 nulByte) {
    callAssureTermination(lhsObjAddr);
    const u32 lhsCStr = readGuestU32(lhsObjAddr);
    callAssureTermination(rhsObjAddr);
    const u32 rhsCStr = readGuestU32(rhsObjAddr);
    if (lhsCStr == rhsCStr || prefixLen <= 0) {
        return true;
    }
    u32 lhsCursor = lhsCStr;
    u32 rhsCursor = rhsCStr;
    s32 remaining = prefixLen;
    while (true) {
        const u8 lhsCh = readGuestU8(lhsCursor);
        const u8 rhsCh = readGuestU8(rhsCursor);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nulByte) {
            return true;
        }
        --remaining;
        if (remaining == 0) {
            return true;
        }
        lhsCursor = addGuestOffset(lhsCursor, 1u);
        rhsCursor = addGuestOffset(rhsCursor, 1u);
    }
}

s32 rfindSafeString(u32 haystackObjAddr, u32 needleCStrAddr, u8 nulByte) {
    botw::GuestLocal<std::array<u8, 8>> needleLocal{};
    botw::GuestLocal<std::array<u8, 8>> probeLocal{};
    const u32 needleObjAddr = toGuestAddr(needleLocal.ptr()->data());
    const u32 probeObjAddr = toGuestAddr(probeLocal.ptr()->data());
    writeSafeString(needleObjAddr, needleCStrAddr);

    callAssureTermination(haystackObjAddr);
    const u32 haystackCStr = readGuestU32(haystackObjAddr);
    const s32 haystackLen = calcStringLengthBounded(haystackCStr, nulByte);

    callAssureTermination(needleObjAddr);
    const s32 needleLen = calcStringLengthBounded(readGuestU32(needleObjAddr), nulByte);

    s32 pos = haystackLen - needleLen;
    if (pos < 0) {
        return -1;
    }
    for (; pos >= 0; --pos) {
        const u32 sliceCStr = addGuestOffset(readGuestU32(haystackObjAddr), static_cast<u32>(pos));
        writeSafeString(probeObjAddr, sliceCStr);
        callAssureTermination(probeObjAddr);
        if (isEqualPrefixBounded(probeObjAddr, needleObjAddr, needleLen, nulByte)) {
            return pos;
        }
    }
    return -1;
}

s32 copySafeStringSlice(u32 dstBufAddr, s32 dstCap, u32 srcObjAddr, s32 maxLen, u8 nulByte) {
    callAssureTermination(srcObjAddr);
    const u32 srcCStr = readGuestU32(srcObjAddr);
    if (dstBufAddr == srcCStr) {
        return 0;
    }
    s32 copyLen = maxLen;
    if (copyLen < 0) {
        callAssureTermination(srcObjAddr);
        copyLen = calcStringLengthBounded(readGuestU32(srcObjAddr), nulByte);
    }
    if (copyLen >= dstCap) {
        copyLen = dstCap - 1;
    }
    botw::abi::call<void>(kOSBlockMoveAddr, toHostPtr(dstBufAddr), toHostPtr(srcCStr),
                          static_cast<u32>(copyLen), 0u);
    writeGuestU8(addGuestOffset(dstBufAddr, static_cast<u32>(copyLen)), nulByte);
    return copyLen;
}

s32 copyBufferedSafeString(u32 dstObjAddr, u32 srcObjAddr, u8 nulByte) {
    const u32 dstBufAddr = readGuestU32(dstObjAddr);
    callAssureTermination(srcObjAddr);
    const u32 srcCStr = readGuestU32(srcObjAddr);
    if (dstBufAddr == srcCStr) {
        return 0;
    }
    callAssureTermination(srcObjAddr);
    s32 copyLen = calcStringLengthBounded(readGuestU32(srcObjAddr), nulByte);
    const s32 dstCap = readGuestS32(addGuestOffset(dstObjAddr, 8u));
    if (copyLen >= dstCap) {
        copyLen = dstCap - 1;
    }
    botw::abi::call<void>(kOSBlockMoveAddr, toHostPtr(dstBufAddr), toHostPtr(srcCStr),
                          static_cast<u32>(copyLen), 0u);
    writeGuestU8(addGuestOffset(dstBufAddr, static_cast<u32>(copyLen)), nulByte);
    return copyLen;
}

s32 appendLiteralSlice(u32 bufStartAddr, s32 bufCap, s32 cursor, u32 literalCStrAddr, u8 nulByte) {
    botw::GuestLocal<std::array<u8, 12>> sliceLocal{};
    botw::GuestLocal<std::array<u8, 8>> literalLocal{};
    const u32 sliceObjAddr = toGuestAddr(sliceLocal.ptr()->data());
    const u32 literalObjAddr = toGuestAddr(literalLocal.ptr()->data());

    const s32 remaining = bufCap - cursor;
    u32 sliceBufAddr = 0u;
    s32 sliceCap = 0;
    if (remaining > 0) {
        sliceBufAddr = addGuestOffset(bufStartAddr, static_cast<u32>(cursor));
        sliceCap = remaining;
        initBufferedSafeString(sliceObjAddr, sliceBufAddr, static_cast<u32>(sliceCap));
        writeSafeString(literalObjAddr, literalCStrAddr);
        callAssureTermination(sliceObjAddr);
    } else {
        writeGuestU32(sliceObjAddr + 0x00u, 0u);
        writeGuestU32(sliceObjAddr + 0x04u, kBufferedSafeStringVtable);
        writeGuestU32(sliceObjAddr + 0x08u, 0u);
        writeSafeString(literalObjAddr, literalCStrAddr);
        botw::abi::call<void>(readGuestU32(kBufferedSafeStringAssureTermSlotAddr),
                              toHostPtr(sliceObjAddr));
    }

    const s32 curLen = calcStringLengthBounded(readGuestU32(sliceObjAddr), nulByte);
    const s32 writePos = (curLen < 0) ? 0 : curLen;
    callAssureTermination(literalObjAddr);
    s32 appendLen = calcStringLengthBounded(readGuestU32(literalObjAddr), nulByte);
    const s32 avail = sliceCap - writePos;
    if (appendLen >= avail) {
        appendLen = avail - 1;
    }
    if (appendLen <= 0) {
        return cursor;
    }
    callAssureTermination(literalObjAddr);
    botw::abi::call<void>(kOSBlockMoveAddr,
                          toHostPtr(addGuestOffset(sliceBufAddr, static_cast<u32>(writePos))),
                          toHostPtr(readGuestU32(literalObjAddr)), static_cast<u32>(appendLen), 0u);
    const s32 newEnd = writePos + appendLen;
    if (newEnd > curLen) {
        writeGuestU8(addGuestOffset(sliceBufAddr, static_cast<u32>(newEnd)), nulByte);
    }
    return cursor + appendLen;
}

s32 copyIntoBufferSlice(u32 bufStartAddr, s32 bufCap, s32 cursor, u32 srcObjAddr, s32 maxLen,
                        u8 nulByte) {
    botw::GuestLocal<std::array<u8, 12>> sliceLocal{};
    const u32 sliceObjAddr = toGuestAddr(sliceLocal.ptr()->data());

    const s32 remaining = bufCap - cursor;
    u32 sliceBufAddr = 0u;
    s32 sliceCap = 0;
    if (remaining > 0) {
        sliceBufAddr = addGuestOffset(bufStartAddr, static_cast<u32>(cursor));
        sliceCap = remaining;
        initBufferedSafeString(sliceObjAddr, sliceBufAddr, static_cast<u32>(sliceCap));
    }
    return cursor + copySafeStringSlice(sliceBufAddr, sliceCap, srcObjAddr, maxLen, nulByte);
}

u32 findResourceGroup(u32 resHandlePtrAddr, u32 groupKey) {
    const u32 rootAddr = readGuestU32(resHandlePtrAddr);
    const u32 sectionAddr = addGuestOffset(rootAddr, readGuestU32(addGuestOffset(rootAddr, 0x14u)));
    const u32 tableHdrAddr = addGuestOffset(sectionAddr, 0x30u);
    const u32 groupCount = readGuestU32(addGuestOffset(tableHdrAddr, 4u)) >> 16;
    if (groupCount == 0u) {
        return 0u;
    }
    const u32 startOff = static_cast<u32>(readGuestU16(addGuestOffset(tableHdrAddr, 6u))) << 2;
    u32 cursor = addGuestOffset(tableHdrAddr, startOff);
    for (u32 idx = 0u; idx < groupCount; ++idx) {
        if (readGuestU32(cursor) == groupKey) {
            return cursor;
        }
        cursor = addGuestOffset(cursor, kResourceGroupStride);
    }
    return 0u;
}

u32 selectTailCStrAfter(u32 strObjAddr, s32 splitPos, u8 nulByte) {
    callAssureTermination(strObjAddr);
    const u32 baseCStr = readGuestU32(strObjAddr);
    const s32 strLen = calcStringLengthBounded(baseCStr, nulByte);
    const s32 nextPos = splitPos + 1;
    if (nextPos < 0 || nextPos > strLen) {
        return readGuestU32(kEmptySafeStringAddr);
    }
    return addGuestOffset(baseCStr, static_cast<u32>(nextPos));
}

void insertListNodeFront(u32 listNodeAddr, u32 targetNodeAddr) {
    botw::guest_to_host<sead::ListNode>(listNodeAddr)
        ->insertFront(botw::guest_to_host<sead::ListNode>(targetNodeAddr));
}

#endif // BOTW_GUEST_LAYOUT

} // namespace detail_039c82f0

bool findFirstArchiveFile_039c304c(u8* outHandle, u8* outInfo, u8* archive) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039c82f0;

    const u32 outHandleAddr = toGuestAddr(outHandle);
    const u32 outInfoAddr = toGuestAddr(outInfo);
    const u32 archiveAddr = toGuestAddr(archive);

    botw::GuestLocal<std::array<u8, 8>> rootNameLocal{};
    botw::GuestLocal<std::array<u8, 8>> initDirLocal{};
    botw::GuestLocal<std::array<u8, 8>> targetExtLocal{};
    botw::GuestLocal<std::array<u8, 8>> extLocal{};
    botw::GuestLocal<std::array<u8, 8>> queryOutLocal{};
    botw::GuestLocal<std::array<u8, 0x84>> iterLocal{};
    botw::GuestLocal<std::array<u8, 0x110>> entryLocal{};

    const u32 rootNameAddr = toGuestAddr(rootNameLocal.ptr()->data());
    const u32 initDirAddr = toGuestAddr(initDirLocal.ptr()->data());
    const u32 targetExtAddr = toGuestAddr(targetExtLocal.ptr()->data());
    const u32 extAddr = toGuestAddr(extLocal.ptr()->data());
    const u32 queryOutAddr = toGuestAddr(queryOutLocal.ptr()->data());
    const u32 iterAddr = toGuestAddr(iterLocal.ptr()->data());
    const u32 entryAddr = toGuestAddr(entryLocal.ptr()->data());

    writeSafeString(rootNameAddr, kArchiveRootNameAddr);
    writeGuestU32(iterAddr + 0x00u, 0u);
    writeGuestU32(iterAddr + 0x04u, 0u);
    writeGuestU32(iterAddr + 0x08u, iterAddr);
    writeGuestU32(iterAddr + 0x0cu, 0u);
    botw::abi::call<void>(kConstructDisposerAddr, toHostPtr(addGuestOffset(iterAddr, 0x10u)));

    writeGuestU32(iterAddr + 0x50u, kDirIterInitBaseVtable);
    writeGuestU32(iterAddr + 0x1cu, kDirIterInitOuterVtable);
    const u32 iterNameAddr = addGuestOffset(iterAddr, 0x20u);
    initBufferedSafeString(iterNameAddr, addGuestOffset(iterAddr, 0x2cu), 0x20u);

    const u8 nulByte = readGuestU8(kNullCharAddr);
    writeGuestU8(readGuestU32(iterNameAddr), nulByte);
    writeGuestU8(iterAddr + 0x4cu, 1u);
    writeGuestU32(iterAddr + 0x24u, kDirIterNameBufVtable);
    copyBufferedSafeString(iterNameAddr, rootNameAddr, nulByte);

    writeGuestU32(iterAddr + 0x50u, kDirIterBaseVtable);
    writeGuestU32(iterAddr + 0x1cu, kDirIterOuterVtable);
    writeGuestU32(iterAddr + 0x54u, archiveAddr);
    writeGuestU32(iterAddr + 0x58u, 0u);
    writeGuestU32(iterAddr + 0x5cu, 0u);
    writeGuestU32(iterAddr + 0x80u, kDirIterCtorTailVtable);
    botw::abi::call<void>(kZeroInitAddr, toHostPtr(addGuestOffset(iterAddr, 0x60u)), 0x20u);
    writeGuestU32(iterAddr + 0x80u, kDirIterTailVtable);

    writeSafeString(initDirAddr, kDirIterRootStrAddr);
    const u32 iterStateAddr = addGuestOffset(iterAddr, 0x58u);
    botw::abi::call<void>(kDirIterInitAddr, toHostPtr(iterAddr), toHostPtr(iterStateAddr),
                          toHostPtr(initDirAddr));

    bool found = false;
    while (true) {
        const u32 entryHandleAddr = addGuestOffset(entryAddr, 0x10cu);
        const u32 entryStrAddr = entryAddr;
        initBufferedSafeString(entryStrAddr, addGuestOffset(entryAddr, 0x0cu), 0x100u);
        writeGuestU8(readGuestU32(entryStrAddr), nulByte);
        writeGuestU32(entryStrAddr + 0x04u, kDirEntryBufVtable);
        writeGuestU8(entryHandleAddr, 0u);

        botw::GuestLocal<std::array<u8, 4>> outEntryTokenLocal{};
        const u32 outEntryTokenAddr = toGuestAddr(outEntryTokenLocal.ptr()->data());
        writeGuestU32(outEntryTokenAddr, 0u);

        const u32 ok = botw::abi::call<u32>(kDirIterNextAddr, toHostPtr(iterAddr),
                                            toHostPtr(outEntryTokenAddr), toHostPtr(iterStateAddr),
                                            toHostPtr(entryStrAddr), 1u);
        if (ok == 0u || readGuestU32(outEntryTokenAddr) == 0u) {
            botw::abi::call<void>(kDirIterCloseAddr, toHostPtr(iterAddr), toHostPtr(iterStateAddr));
            break;
        }
        if (readGuestU8(entryHandleAddr) != 0u) {
            continue;
        }

        const s32 dotPos = rfindSafeString(entryStrAddr, kArchiveEntryDotStrAddr, nulByte);
        const u32 extCStr = selectTailCStrAfter(entryStrAddr, dotPos, nulByte);
        writeSafeString(extAddr, extCStr);
        writeSafeString(targetExtAddr, kArchiveTargetExtStrAddr);
        callAssureTermination(extAddr);
        if (isEqualSafeStringBounded(extAddr, targetExtAddr, nulByte)) {
            writeGuestU32(queryOutAddr + 0x00u, 0u);
            writeGuestU32(queryOutAddr + 0x04u, 0u);
            const u32 archiveVtable = readGuestU32(archiveAddr);
            const u32 loadFnAddr = readGuestU32(addGuestOffset(archiveVtable, 0x34u));
            const u32 loadedHandle =
                botw::abi::call<u32>(loadFnAddr, toHostPtr(archiveAddr), toHostPtr(entryStrAddr),
                                     toHostPtr(queryOutAddr));
            writeGuestU32(outHandleAddr, loadedHandle);
            writeGuestU32(outInfoAddr, readGuestU32(queryOutAddr + 0x04u));
            found = true;
            botw::abi::call<void>(kDirIterCloseAddr, toHostPtr(iterAddr), toHostPtr(iterStateAddr));
            break;
        }
    }

    writeGuestU32(iterAddr + 0x80u, kDirIterTailVtable);
    const u32 activeIterAddr = readGuestU32(iterAddr + 0x5cu);
    if (activeIterAddr != 0u) {
        botw::abi::call<void>(kDirIterCloseAddr, toHostPtr(activeIterAddr),
                              toHostPtr(iterStateAddr));
    }
    writeGuestU32(iterAddr + 0x1cu, kDirIterOuterVtable);
    botw::abi::call<void>(kDirIterDestroyAddr, toHostPtr(iterAddr), 0u);
    return found;
#else
    (void)outHandle;
    (void)outInfo;
    (void)archive;
    return false;
#endif
}

void registerResourceRefs_039c3694(u8* mgr, u8* owner, const u8* resHandlePtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039c82f0;

    const u32 mgrAddr = toGuestAddr(mgr);
    const u32 ownerAddr = toGuestAddr(owner);
    const u32 groupAddr =
        findResourceGroup(toGuestAddr(resHandlePtr), readGuestU32(kRefGroupKeyAddr));
    if (groupAddr == 0u) {
        return;
    }

    const u32 entryWord = readGuestU32(addGuestOffset(groupAddr, 4u));
    const u32 entryCount = entryWord >> 16;
    if (entryCount == 0u) {
        return;
    }
    u32 entryAddr = addGuestOffset(groupAddr, (entryWord & 0xffffu) << 2);
    const u8 nulByte = readGuestU8(kNullCharAddr);

    botw::GuestLocal<std::array<u8, 8>> pathLocal{};
    botw::GuestLocal<std::array<u8, 8>> tailLocal{};
    const u32 pathObjAddr = toGuestAddr(pathLocal.ptr()->data());
    const u32 tailObjAddr = toGuestAddr(tailLocal.ptr()->data());

    for (u32 entryIdx = 0u; entryIdx < entryCount;
         ++entryIdx, entryAddr = addGuestOffset(entryAddr, kResourceEntryStride)) {
        const u32 subTableOff = static_cast<u32>(readGuestU16(addGuestOffset(entryAddr, 6u))) << 2;
        const u32 subTableAddr = addGuestOffset(entryAddr, subTableOff);
        const u32 subWord = readGuestU32(addGuestOffset(subTableAddr, 8u));
        const u32 subCount = subWord >> 16;
        if (subCount == 0u) {
            continue;
        }
        u32 subAddr = addGuestOffset(subTableAddr, (subWord & 0xffffu) << 2);

        for (u32 subIdx = 0u; subIdx < subCount;
             ++subIdx, subAddr = addGuestOffset(subAddr, kResourceSubStride)) {
            const u32 strTableOff = static_cast<u32>(readGuestU16(addGuestOffset(subAddr, 6u)))
                                    << 2;
            const u32 strTableAddr = addGuestOffset(subAddr, strTableOff);
            const u32 strOff = (readGuestU32(addGuestOffset(strTableAddr, 4u)) & 0xffffffu) << 2;
            const u32 pathCStr = addGuestOffset(strTableAddr, strOff);
            writeSafeString(pathObjAddr, pathCStr);
            if (readGuestU8(pathCStr) == nulByte) {
                continue;
            }

            s32 splitPos = rfindSafeString(pathObjAddr, kRefPrefixDelimStrAddr, nulByte);
            bool isPrefixed = false;
            if (splitPos >= 0) {
                callAssureTermination(pathObjAddr);
                const u32 assuredCStr = readGuestU32(pathObjAddr);
                const s32 pathLen = calcStringLengthBounded(assuredCStr, nulByte);
                const s32 nextPos = splitPos + 1;
                const u8 nextCh =
                    (nextPos < 0 || nextPos > pathLen)
                        ? readGuestU8(kNullCharAddr)
                        : readGuestU8(addGuestOffset(assuredCStr, static_cast<u32>(nextPos)));
                if (nextCh != '/') {
                    isPrefixed = true;
                }
            }
            if (!isPrefixed) {
                splitPos = rfindSafeString(pathObjAddr, kRefSlashDelimStrAddr, nulByte);
            }

            const u32 tailCStr = selectTailCStrAfter(pathObjAddr, splitPos, nulByte);
            writeSafeString(tailObjAddr, tailCStr);
            callAssureTermination(tailObjAddr);
            const u32 tailHash = sead::HashCRC32::calcStringHash(
                botw::guest_to_host<const char>(readGuestU32(tailObjAddr)));

            const u32 listCount = readGuestU32(addGuestOffset(ownerAddr, 0x8cu));
            const u32 listBegin = readGuestU32(addGuestOffset(ownerAddr, 0x94u));
            const u32 listEnd = addGuestOffset(listBegin, listCount << 2);

            u32 createdNodeAddr = 0u;
            for (u32 iterAddr = listBegin; iterAddr != listEnd;
                 iterAddr = addGuestOffset(iterAddr, 4u)) {
                const u32 candidateAddr = readGuestU32(iterAddr);
                const u32 vtable1 = readGuestU32(addGuestOffset(candidateAddr, 0x20u));
                if (botw::abi::call<u32>(readGuestU32(addGuestOffset(vtable1, 0x1cu)),
                                         toHostPtr(candidateAddr)) == 0u) {
                    continue;
                }
                const u32 vtable2 = readGuestU32(addGuestOffset(candidateAddr, 0x20u));
                const u32 candidateType = botw::abi::call<u32>(
                    readGuestU32(addGuestOffset(vtable2, 0x1cu)), toHostPtr(candidateAddr));
                const bool typeMatchesFlag = (candidateType != 4u);
                if (typeMatchesFlag != isPrefixed) {
                    continue;
                }
                const u32 vtable3 = readGuestU32(addGuestOffset(candidateAddr, 0x20u));
                const u32 matched = botw::abi::call<u32>(
                    readGuestU32(addGuestOffset(vtable3, 0x54u)), toHostPtr(candidateAddr),
                    toHostPtr(pathObjAddr), toHostPtr(tailObjAddr), tailHash);
                if (matched == 0u) {
                    continue;
                }

                if (createdNodeAddr == 0u) {
                    createdNodeAddr = botw::abi::call<u32>(
                        kAllocRenderListNodeAddr, toHostPtr(mgrAddr), toHostPtr(ownerAddr));
                    copyBufferedSafeString(addGuestOffset(createdNodeAddr, 0x04u), pathObjAddr,
                                           nulByte);
                    const u32 flagsAddr = addGuestOffset(createdNodeAddr, 0xdcu);
                    const u8 flagMask = isPrefixed ? 0x11u : 0x01u;
                    writeGuestU8(flagsAddr, static_cast<u8>(readGuestU8(flagsAddr) | flagMask));
                }

                const u32 listObjAddr = readGuestU32(iterAddr);
                const u32 linkOffset = botw::abi::call<u32>(
                    kGetRenderListLinkOffsetAddr, toHostPtr(mgrAddr), toHostPtr(createdNodeAddr));
                const u32 targetNodeAddr =
                    addGuestOffset(linkOffset, readGuestU32(addGuestOffset(listObjAddr, 0x18u)));
                insertListNodeFront(addGuestOffset(listObjAddr, 0x0cu), targetNodeAddr);
                const u32 countAddr = addGuestOffset(listObjAddr, 0x14u);
                writeGuestU32(countAddr, readGuestU32(countAddr) + 1u);
            }
        }
    }
#else
    (void)mgr;
    (void)owner;
    (void)resHandlePtr;
#endif
}

u32 findRenderNode_039c4184(u8* mgr, u8* outItem, u8* outNode, u8* owner, u8* pathStr,
                            u8* subNameStr, u8* tagStr, u32 minPriority) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039c82f0;
    (void)mgr;

    const u32 outItemAddr = toGuestAddr(outItem);
    const u32 outNodeAddr = toGuestAddr(outNode);
    const u32 ownerAddr = toGuestAddr(owner);
    const u32 pathStrAddr = toGuestAddr(pathStr);
    const u32 subNameStrAddr = toGuestAddr(subNameStr);
    const u32 tagStrAddr = toGuestAddr(tagStr);

    botw::GuestLocal<std::array<u8, 0x110>> bufLocal{};
    botw::GuestLocal<std::array<u8, 8>> tailLocal{};
    botw::GuestLocal<std::array<u8, 8>> itemTagLocal{};
    const u32 bufObjAddr = toGuestAddr(bufLocal.ptr()->data());
    const u32 tailObjAddr = toGuestAddr(tailLocal.ptr()->data());
    const u32 itemTagObjAddr = toGuestAddr(itemTagLocal.ptr()->data());

    initBufferedSafeString(bufObjAddr, addGuestOffset(bufObjAddr, 0x0cu), 0x104u);
    writeGuestU32(bufObjAddr + 0x04u, kLookupBufInitVtable);
    const u8 nulByte = readGuestU8(kNullCharAddr);
    copyBufferedSafeString(bufObjAddr, pathStrAddr, nulByte);
    writeGuestU32(bufObjAddr + 0x04u, kPathBufVtable);
    botw::abi::call<void>(kSafeStringAppendCharAddr, toHostPtr(bufObjAddr), 0x2fu, 1u);

    writeGuestU32(outItemAddr, 0u);
    writeGuestU32(outNodeAddr, 0u);

    const s32 splitPos = rfindSafeString(bufObjAddr, kLookupSlashDelimStrAddr, nulByte);
    if (splitPos < 0) {
        return 0u;
    }

    writeSafeString(tailObjAddr, kNullCharAddr);
    const u32 tailCStr = selectTailCStrAfter(bufObjAddr, splitPos, nulByte);
    writeGuestU32(tailObjAddr, tailCStr);
    callAssureTermination(tailObjAddr);
    const u32 tailHash =
        sead::HashCRC32::calcStringHash(botw::guest_to_host<const char>(readGuestU32(tailObjAddr)));

    const u32 listCount = readGuestU32(addGuestOffset(ownerAddr, 0x8cu));
    const u32 listBegin = readGuestU32(addGuestOffset(ownerAddr, 0x94u));
    const u32 listEnd = addGuestOffset(listBegin, listCount << 2);

    for (u32 iterAddr = listBegin; iterAddr != listEnd; iterAddr = addGuestOffset(iterAddr, 4u)) {
        const u32 itemAddr = readGuestU32(iterAddr);
        if (readGuestU32(addGuestOffset(itemAddr, 0x04u)) < minPriority) {
            continue;
        }
        const u32 itemVtable = readGuestU32(addGuestOffset(itemAddr, 0x20u));
        const u32 matchRes = botw::abi::call<u32>(readGuestU32(addGuestOffset(itemVtable, 0x5cu)),
                                                  toHostPtr(itemAddr), toHostPtr(bufObjAddr),
                                                  toHostPtr(tailObjAddr), tailHash);
        if (matchRes == 0u) {
            continue;
        }

        const u32 curItemAddr = readGuestU32(iterAddr);
        const u32 tagFnAddr =
            readGuestU32(addGuestOffset(readGuestU32(addGuestOffset(curItemAddr, 0x20u)), 0x24u));
        const u32 itemTagCStr = botw::abi::call<u32>(tagFnAddr, toHostPtr(curItemAddr));
        writeSafeString(itemTagObjAddr, itemTagCStr);
        callAssureTermination(itemTagObjAddr);
        if (!isEqualSafeStringBounded(itemTagObjAddr, tagStrAddr, nulByte)) {
            continue;
        }

        const u32 listObjAddr = readGuestU32(iterAddr);
        const u32 listOffset = readGuestU32(addGuestOffset(listObjAddr, 0x18u));
        const u32 sentinelAddr = static_cast<u32>(addGuestOffset(listObjAddr, 0x0cu) - listOffset);
        u32 linkAddr =
            static_cast<u32>(readGuestU32(addGuestOffset(listObjAddr, 0x10u)) - listOffset);
        while (linkAddr != sentinelAddr) {
            const u32 nodeAddr = readGuestU32(addGuestOffset(linkAddr, 8u));
            if ((readGuestU8(addGuestOffset(nodeAddr, 0xdcu)) & 2u) != 0u) {
                const u32 nodeNameObjAddr = addGuestOffset(nodeAddr, 0x04u);
                if (isEqualSafeStringBounded(nodeNameObjAddr, bufObjAddr, nulByte)) {
                    const u32 matchedNodeAddr = readGuestU32(addGuestOffset(linkAddr, 8u));
                    const u32 subObjAddr = addGuestOffset(matchedNodeAddr, 0x90u);
                    if (readGuestU8(readGuestU32(subObjAddr)) == nulByte ||
                        isEqualSafeStringBounded(subObjAddr, subNameStrAddr, nulByte)) {
                        writeGuestU32(outItemAddr, readGuestU32(iterAddr));
                        writeGuestU32(outNodeAddr, readGuestU32(addGuestOffset(linkAddr, 8u)));
                        return 1u;
                    }
                }
            }
            const u32 nextLinkPtrAddr = addGuestOffset(addGuestOffset(linkAddr, listOffset), 4u);
            linkAddr = static_cast<u32>(readGuestU32(nextLinkPtrAddr) - listOffset);
        }
    }
    return 0u;
#else
    (void)mgr;
    (void)outItem;
    (void)outNode;
    (void)owner;
    (void)pathStr;
    (void)subNameStr;
    (void)tagStr;
    (void)minPriority;
    return 0u;
#endif
}

u32 buildResourcePath_039c6324(u8* mgr, u8* outObj, u8* srcStr, u32 entryIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_039c82f0;

    const u32 mgrAddr = toGuestAddr(mgr);
    const u32 outObjAddr = toGuestAddr(outObj);
    const u32 srcStrAddr = toGuestAddr(srcStr);

    const u32 entryCount = readGuestU32(addGuestOffset(mgrAddr, 0x860u));
    u32 entryAddr = readGuestU32(addGuestOffset(mgrAddr, 0x864u));
    if (entryIdx < entryCount) {
        entryAddr = addGuestOffset(entryAddr, entryIdx * kPathEntryStride);
    }

    const u8 nulByte = readGuestU8(kNullCharAddr);
    if (readGuestU8(readGuestU32(addGuestOffset(entryAddr, 0x3bcu))) == nulByte ||
        readGuestU8(readGuestU32(srcStrAddr)) == nulByte) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x110>> dstBufLocal{};
    botw::GuestLocal<std::array<u8, 8>> extLocal{};
    botw::GuestLocal<std::array<u8, 8>> suffixLocal{};
    const u32 dstBufObjAddr = toGuestAddr(dstBufLocal.ptr()->data());
    const u32 extObjAddr = toGuestAddr(extLocal.ptr()->data());
    const u32 suffixObjAddr = toGuestAddr(suffixLocal.ptr()->data());

    initBufferedSafeString(dstBufObjAddr, addGuestOffset(dstBufObjAddr, 0x0cu), 0x104u);
    writeGuestU8(readGuestU32(dstBufObjAddr), nulByte);
    writeGuestU32(dstBufObjAddr + 0x04u, kPathBufVtable);

    const s32 dotPos = rfindSafeString(srcStrAddr, kExtDotStrAddr, nulByte);
    const u32 extCStr = selectTailCStrAfter(srcStrAddr, dotPos, nulByte);
    writeSafeString(extObjAddr, extCStr);

    callAssureTermination(dstBufObjAddr);
    const u32 bufStartAddr = readGuestU32(dstBufObjAddr);
    const s32 bufCap = readGuestS32(addGuestOffset(dstBufObjAddr, 8u));
    s32 cursor = 0;

    cursor = copyIntoBufferSlice(bufStartAddr, bufCap, cursor, addGuestOffset(entryAddr, 0x3bcu),
                                 -1, nulByte);
    cursor = appendLiteralSlice(bufStartAddr, bufCap, cursor, kPathSepStrAddr, nulByte);
    cursor = copyIntoBufferSlice(bufStartAddr, bufCap, cursor, srcStrAddr, dotPos, nulByte);
    cursor = appendLiteralSlice(bufStartAddr, bufCap, cursor, kExtDotStrAddr, nulByte);

    botw::GuestLocal<std::array<u8, 12>> tailSliceLocal{};
    const u32 tailSliceObjAddr = toGuestAddr(tailSliceLocal.ptr()->data());
    const s32 tailRem = bufCap - cursor;
    u32 tailSliceBufAddr = 0u;
    s32 tailSliceCap = 0;
    if (tailRem > 0) {
        tailSliceBufAddr = addGuestOffset(bufStartAddr, static_cast<u32>(cursor));
        tailSliceCap = tailRem;
        initBufferedSafeString(tailSliceObjAddr, tailSliceBufAddr, static_cast<u32>(tailSliceCap));
    }

    callAssureTermination(extObjAddr);
    const u32 assuredExtCStr = readGuestU32(extObjAddr);
    const s32 extLen = calcStringLengthBounded(assuredExtCStr, nulByte);
    const u32 suffixCStr =
        (extLen > 0) ? addGuestOffset(assuredExtCStr, 1u) : readGuestU32(kEmptySafeStringAddr);
    writeSafeString(suffixObjAddr, suffixCStr);
    callAssureTermination(suffixObjAddr);
    copySafeStringSlice(tailSliceBufAddr, tailSliceCap, suffixObjAddr, -1, nulByte);

    copyBufferedSafeString(addGuestOffset(outObjAddr, 0x78u), dstBufObjAddr, nulByte);
    return 1u;
#else
    (void)mgr;
    (void)outObj;
    (void)srcStr;
    (void)entryIdx;
    return 0u;
#endif
}

} // namespace gsys

BOTW_EXPORT(0x039c304c, &gsys::findFirstArchiveFile_039c304c);
BOTW_EXPORT(0x039c3694, &gsys::registerResourceRefs_039c3694);
BOTW_EXPORT(0x039c4184, &gsys::findRenderNode_039c4184);
BOTW_EXPORT(0x039c6324, &gsys::buildResourcePath_039c6324);
