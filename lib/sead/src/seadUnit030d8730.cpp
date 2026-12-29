// Reconstructed from Wii U USA v208 unit_030d8730.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadListImpl.h"
#include "container/seadPtrArray.h"
#include "prim/seadSafeString.h"

#include <array>
#include <cstdint>
#include <utility>

namespace sead {

#if BOTW_GUEST_LAYOUT
namespace detail_030d8730 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewArrayHeapAddr = 0x0308e5b4u;
constexpr u32 kAllocBufferAddr = 0x0308e60cu;
constexpr u32 kOperatorDeleteArrayAddr = 0x0308e6d4u;
constexpr u32 kListNodeInsertFrontAddr = 0x0308e7e8u;
constexpr u32 kZeroInitBufferAddr = 0x04211384u;
constexpr u32 kStreamReadCharAddr = 0x030b93e4u;
constexpr u32 kStreamReadBytesAddr = 0x030b9448u;
constexpr u32 kXmlSkipUntilAddr = 0x030cc334u;
constexpr u32 kXmlMatchStringAddr = 0x030cc3c8u;
constexpr u32 kXmlReadUntilAddr = 0x030cc4d0u;
constexpr u32 kXmlDecodeEntityAAddr = 0x030cc554u;
constexpr u32 kXmlDecodeEntityBAddr = 0x030cc99cu;
constexpr u32 kXmlFindChildAddr = 0x030d4008u;

constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptyStringPtrAddr = 0x10549fecu;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kHeapSafeStringVtable = 0x102639a0u;

constexpr u32 kXmlEntityPoolTagAddr = 0x1027c24eu;
constexpr u32 kXmlAttrPushTempInnerVtable = 0x1027c268u;
constexpr u32 kXmlAttrPushTempVtable = 0x1027c298u;
constexpr u32 kXmlEntityNameInnerVtable = 0x1027c338u;
constexpr u32 kXmlEntityNameVtable = 0x1027c368u;
constexpr u32 kXmlEntityValueInnerVtable = 0x1027c3a0u;
constexpr u32 kXmlEntityValueVtable = 0x1027c3d0u;
constexpr u32 kDoctypeStrAddr = 0x1027c440u;
constexpr u32 kEntityStrAddr = 0x1027c448u;
constexpr u32 kXmlAttrPoolTagAddr = 0x1027c504u;
constexpr u32 kXmlAttrPairTempInnerVtable = 0x1027c508u;
constexpr u32 kXmlAttrPairTempVtable = 0x1027c538u;
constexpr u32 kXmlPathTempInnerVtable = 0x1027c5d8u;
constexpr u32 kXmlPathTempVtable = 0x1027c608u;
constexpr u32 kDotDotStrAddr = 0x1027c641u;

constexpr s32 kMaxStringLength = 0x80000;

constexpr u32 kAttrListOffset = 0x6cu;
constexpr u32 kAttrHeapOffset = 0x84u;
constexpr u32 kAttrNodeSize = 0x20u;
constexpr u32 kAttrListNodeOffset = 0x18u;
constexpr u32 kAttrSecondStringOffset = 0x0cu;
constexpr u32 kAttrFixedStringSize = 0x40cu;
constexpr s32 kAttrFixedStringCap = 0x400;
constexpr u32 kAttrTmpElemSize = 0x818u;
constexpr u32 kAttrTmpAllocStride = 0x81cu;

constexpr u32 kEntityListOffset = 0x14u;
constexpr u32 kEntityHeapOffset = 0x2cu;
constexpr u32 kEntityNodeSize = 0xa8u;
constexpr u32 kEntityListNodeOffset = 0xa0u;
constexpr u32 kEntityValueOffset = 0x14u;
constexpr u32 kEntityNameStrSize = 0x14u;
constexpr s32 kEntityNameStrCap = 8;
constexpr u32 kEntityValueStrSize = 0x8cu;
constexpr s32 kEntityValueStrCap = 128;

constexpr u32 kPathFixedStringSize = 0x10cu;
constexpr s32 kPathFixedStringCap = 0x100;

constexpr u32 kObjListCountOffset = 0x08u;
constexpr u32 kObjListFreeHeadOffset = 0x0cu;
constexpr u32 kObjListWorkOffset = 0x10u;
constexpr u32 kObjListMaxOffset = 0x14u;

constexpr u32 kStrPtrOffset = 0x00u;
constexpr u32 kStrVtableOffset = 0x04u;
constexpr u32 kStrBufSizeOffset = 0x08u;
constexpr u32 kStrInlineBufOffset = 0x0cu;
constexpr u32 kStrAssureTermVtblOffset = 0x1cu;

inline u32 toGuestAddr(const void* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(toGuestAddr(base) + offset);
}

inline u8* offsetPtrSigned(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(toGuestAddr(base) + static_cast<u32>(offset));
}

inline u8 readGuestNullChar() { return *botw::guest_to_host<u8>(kNullCharAddr); }

inline u8* readGuestEmptyString() {
    const u32 addr = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(kEmptyStringPtrAddr));
    return guestPtr(addr);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<botw::be<s32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const void* target) { writeU32(ptr, toGuestAddr(target)); }

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline void callAssureTerminationDirect(u8* bufferedStr) {
    reinterpret_cast<const BufferedSafeString*>(bufferedStr)->assureTerminationImpl_();
}

inline void callStrAssureTermination(u8* strObj) {
    u8* const vtable = readPtr(strObj + kStrVtableOffset);
    callVoid(readU32(vtable + kStrAssureTermVtblOffset), strObj);
}

inline void listInsertFrontNode(u8* listStartEnd, u8* elemBase, u32 nodeOffset) {
    if (elemBase != nullptr) {
        reinterpret_cast<ListNode*>(listStartEnd)
            ->insertFront(reinterpret_cast<ListNode*>(offsetPtr(elemBase, nodeOffset)));
    } else {
        // Original Wii U code adds nodeOffset to a null placement-new pointer.
        callVoid(kListNodeInsertFrontAddr, toGuestAddr(listStartEnd), nodeOffset);
    }
}

inline void linkFreeList(u8* buffer, s32 count, u32 stride) {
    for (s32 i = 0; i < count - 1; ++i) {
        u8* const slot = offsetPtr(buffer, static_cast<u32>(i) * stride);
        u8* const nextSlot = offsetPtr(buffer, static_cast<u32>(i + 1) * stride);
        writePtr(slot, nextSlot);
    }
    writeU32(offsetPtr(buffer, static_cast<u32>(count - 1) * stride), 0u);
}

inline u8* allocFreeListPool(u8* objList, s32 count, u8* heap, u32 stride, s32 align, u32 tagAddr) {
    if (count <= 0) {
        return nullptr;
    }
    u8* const buffer =
        callPtr(kAllocBufferAddr, static_cast<u32>(count) * stride, heap, align, tagAddr);
    if (buffer == nullptr) {
        return nullptr;
    }
    writePtr(objList + kObjListFreeHeadOffset, buffer);
    linkFreeList(buffer, count, stride);
    writePtr(objList + kObjListWorkOffset, buffer);
    writeS32(objList + kObjListMaxOffset, count);
    return buffer;
}

inline s32 boundedStrLen(const u8* str, u8 nul) {
    if (readU8(str) == nul) {
        return 0;
    }
    s32 length = 0;
    const u8* scan = str;
    while (true) {
        ++length;
        if (length > kMaxStringLength) {
            return 0;
        }
        ++scan;
        if (readU8(scan) == nul) {
            return length;
        }
    }
}

inline void copySafeStringToBuffered(u8* dstStr, u8* srcStr) {
    u8* const dstTarget = dstStr != nullptr ? dstStr : botw::guest_to_host<u8>(0u);
    const u32 dstRaw = readU32(dstTarget + kStrPtrOffset);
    callStrAssureTermination(srcStr);
    const u32 srcRaw = readU32(srcStr + kStrPtrOffset);
    if (dstRaw == srcRaw) {
        return;
    }
    callStrAssureTermination(srcStr);
    const u8 nul = readGuestNullChar();
    s32 length = boundedStrLen(readPtr(srcStr + kStrPtrOffset), nul);
    const s32 bufSize = readS32(dstTarget + kStrBufSizeOffset);
    if (length >= bufSize) {
        length = static_cast<s32>(static_cast<u32>(bufSize) - 1u);
    }
    callVoid(kOSBlockMoveAddr, dstRaw, srcRaw, static_cast<u32>(length), 0u);
    writeU8(botw::guest_to_host<u8>(dstRaw + static_cast<u32>(length)), nul);
}

inline void initFixedSafeStringRaw(u8* dst, s32 capacity, u32 finalVtable, bool clearFirstByte) {
    writePtr(dst + kStrPtrOffset, offsetPtr(dst, kStrInlineBufOffset));
    writeU32(dst + kStrVtableOffset, kBufferedSafeStringVtable);
    writeS32(dst + kStrBufSizeOffset, capacity);
    callAssureTerminationDirect(dst);
    if (clearFirstByte) {
        writeU8(readPtr(dst + kStrPtrOffset), readGuestNullChar());
    }
    writeU32(dst + kStrVtableOffset, finalVtable);
}

inline u8* constructFixedSafeStringInPlace(u8* slot, u32 allocSize, s32 capacity, u32 innerVtable,
                                           u32 outerVtable) {
    u8* outerObj = slot;
    if (outerObj == nullptr) {
        outerObj = callPtr(kOperatorNewAddr, allocSize);
        if (outerObj == nullptr) {
            return nullptr;
        }
    }
    writePtr(outerObj + kStrPtrOffset, offsetPtr(outerObj, kStrInlineBufOffset));
    writeU32(outerObj + kStrVtableOffset, kSafeStringVtable);
    writeU32(outerObj + kStrVtableOffset, kBufferedSafeStringVtable);
    writeS32(outerObj + kStrBufSizeOffset, capacity);
    callAssureTerminationDirect(outerObj);
    writeU32(outerObj + kStrVtableOffset, innerVtable);
    writeU8(readPtr(outerObj + kStrPtrOffset), readGuestNullChar());
    writeU32(outerObj + kStrVtableOffset, outerVtable);
    return outerObj;
}

inline void initHeapSafeStringFromBuffered(u8* dstStr, u8* srcStr, u8* heap) {
    u8* field = dstStr;
    if (field == nullptr) {
        field = callPtr(kOperatorNewAddr, 0x0cu);
        if (field == nullptr) {
            return;
        }
    }
    callStrAssureTermination(srcStr);
    const u8 nul = readGuestNullChar();
    const s32 allocLen = boundedStrLen(readPtr(srcStr + kStrPtrOffset), nul);
    const u32 allocSize = static_cast<u32>(allocLen) + 1u;
    u8* const heapBuf = callPtr(kOperatorNewArrayHeapAddr, allocSize, heap, 4);
    if (heapBuf != nullptr) {
        callVoid(kZeroInitBufferAddr, heapBuf, allocSize);
    }
    callStrAssureTermination(srcStr);
    const s32 copyCapLen = boundedStrLen(readPtr(srcStr + kStrPtrOffset), nul);
    writePtr(field + kStrPtrOffset, heapBuf);
    writeU32(field + kStrVtableOffset, kSafeStringVtable);
    writeU32(field + kStrVtableOffset, kBufferedSafeStringVtable);
    const s32 capacity = static_cast<s32>(static_cast<u32>(copyCapLen) + 1u);
    writeS32(field + kStrBufSizeOffset, capacity);
    if (capacity > 0) {
        callAssureTerminationDirect(field);
    } else {
        writeS32(field + kStrBufSizeOffset, 0);
        writeU32(field + kStrPtrOffset, 0u);
    }
    writeU32(field + kStrVtableOffset, kHeapSafeStringVtable);
    copySafeStringToBuffered(field, srcStr);
}

inline void constructAttrNodeFromPair(u8* node, u8* nameSrc, u8* valueSrc, u8* heap,
                                      u32 tempInnerVtable, u32 tempOuterVtable) {
    botw::GuestLocal<std::array<u8, kAttrFixedStringSize>> localName{};
    botw::GuestLocal<std::array<u8, kAttrFixedStringSize>> localValue{};
    u8* const nameBuf = localName.ptr()->data();
    u8* const valueBuf = localValue.ptr()->data();

    initFixedSafeStringRaw(nameBuf, kAttrFixedStringCap, tempInnerVtable, false);
    copySafeStringToBuffered(nameBuf, nameSrc);
    writeU32(nameBuf + kStrVtableOffset, tempOuterVtable);

    initFixedSafeStringRaw(valueBuf, kAttrFixedStringCap, tempInnerVtable, false);
    copySafeStringToBuffered(valueBuf, valueSrc);
    writeU32(valueBuf + kStrVtableOffset, tempOuterVtable);

    u8* elem = node;
    if (elem == nullptr) {
        elem = callPtr(kOperatorNewAddr, kAttrListNodeOffset);
    }
    if (elem != nullptr) {
        initHeapSafeStringFromBuffered(elem, nameBuf, heap);
        u8* const secondField = (toGuestAddr(elem) + kAttrSecondStringOffset) != 0u
                                    ? offsetPtr(elem, kAttrSecondStringOffset)
                                    : nullptr;
        initHeapSafeStringFromBuffered(secondField, valueBuf, heap);
    }
}

inline u8* pushBackAttrNode(u8* objList, u8* nameSrc, u8* valueSrc, u8* heap, u32 tempInnerVtable,
                            u32 tempOuterVtable) {
    const s32 count = readS32(objList + kObjListCountOffset);
    const s32 maxCount = readS32(objList + kObjListMaxOffset);
    if (count >= maxCount) {
        return nullptr;
    }
    u8* const node = readPtr(objList + kObjListFreeHeadOffset);
    if (node == nullptr) {
        listInsertFrontNode(objList, nullptr, kAttrListNodeOffset);
        writeS32(objList + kObjListCountOffset, count + 1);
        return nullptr;
    }
    writeU32(objList + kObjListFreeHeadOffset, readU32(node));
    constructAttrNodeFromPair(node, nameSrc, valueSrc, heap, tempInnerVtable, tempOuterVtable);
    writeU32(offsetPtr(node, kAttrListNodeOffset), 0u);
    writeU32(offsetPtr(node, kAttrListNodeOffset + 4u), 0u);
    listInsertFrontNode(objList, node, kAttrListNodeOffset);
    writeS32(objList + kObjListCountOffset, count + 1);
    return node;
}

inline void freeAttrPool(u8* objList) {
    if (readPtr(objList + kObjListWorkOffset) == nullptr) {
        return;
    }
    u8* listNode = readPtr(objList + 4u);
    while (listNode != objList) {
        u8* const nextNode = readPtr(listNode + 4u);
        reinterpret_cast<ListNode*>(listNode)->erase();
        writeS32(objList + kObjListCountOffset, readS32(objList + kObjListCountOffset) - 1);

        u8* const elem = offsetPtrSigned(listNode, -static_cast<s32>(kAttrListNodeOffset));
        if (toGuestAddr(elem) != 0u) {
            u8* const secondField = offsetPtr(elem, kAttrSecondStringOffset);
            if (toGuestAddr(secondField) != 0u) {
                writeU32(secondField + kStrVtableOffset, kHeapSafeStringVtable);
                u8* const secondBuf = readPtr(secondField + kStrPtrOffset);
                if (secondBuf != nullptr) {
                    callVoid(kOperatorDeleteArrayAddr, secondBuf);
                }
            }
            writeU32(elem + kStrVtableOffset, kHeapSafeStringVtable);
            u8* const firstBuf = readPtr(elem + kStrPtrOffset);
            if (firstBuf != nullptr) {
                callVoid(kOperatorDeleteArrayAddr, firstBuf);
            }
        }
        writeU32(elem, readU32(objList + kObjListFreeHeadOffset));
        writePtr(objList + kObjListFreeHeadOffset, elem);
        listNode = nextNode;
    }
    callVoid(kOperatorDeleteArrayAddr, readPtr(objList + kObjListWorkOffset));
    writeU32(objList + kObjListFreeHeadOffset, 0u);
    writeU32(objList + kObjListMaxOffset, 0u);
    writeU32(objList + kObjListWorkOffset, 0u);
}

inline void emplaceBackEntity(u8* objList, u8* srcName, u8* srcValue) {
    const s32 count = readS32(objList + kObjListCountOffset);
    const s32 maxCount = readS32(objList + kObjListMaxOffset);
    u8* dstElem = nullptr;
    if (count < maxCount) {
        u8* const node = readPtr(objList + kObjListFreeHeadOffset);
        if (node != nullptr) {
            writeU32(objList + kObjListFreeHeadOffset, readU32(node));
            constructFixedSafeStringInPlace(node, kEntityNameStrSize, kEntityNameStrCap,
                                            kXmlEntityNameInnerVtable, kXmlEntityNameVtable);
            u8* const valSlot = (toGuestAddr(node) + kEntityValueOffset) != 0u
                                    ? offsetPtr(node, kEntityValueOffset)
                                    : nullptr;
            constructFixedSafeStringInPlace(valSlot, kEntityValueStrSize, kEntityValueStrCap,
                                            kXmlEntityValueInnerVtable, kXmlEntityValueVtable);
            writeU32(offsetPtr(node, kEntityListNodeOffset), 0u);
            writeU32(offsetPtr(node, kEntityListNodeOffset + 4u), 0u);
            listInsertFrontNode(objList, node, kEntityListNodeOffset);
            dstElem = node;
        } else {
            listInsertFrontNode(objList, nullptr, kEntityListNodeOffset);
        }
        writeS32(objList + kObjListCountOffset, count + 1);
    }
    copySafeStringToBuffered(dstElem, srcName);
    u8* const dstValue = offsetPtr(dstElem, kEntityValueOffset);
    copySafeStringToBuffered(dstValue, srcValue);
}

inline void freeEntityPool(u8* objList, bool clearHeader) {
    if (readPtr(objList + kObjListWorkOffset) == nullptr) {
        return;
    }
    u8* listNode = readPtr(objList + 4u);
    while (listNode != objList) {
        u8* const nextNode = readPtr(listNode + 4u);
        reinterpret_cast<ListNode*>(listNode)->erase();
        writeS32(objList + kObjListCountOffset, readS32(objList + kObjListCountOffset) - 1);
        u8* const elem = offsetPtrSigned(listNode, -static_cast<s32>(kEntityListNodeOffset));
        writeU32(elem, readU32(objList + kObjListFreeHeadOffset));
        writePtr(objList + kObjListFreeHeadOffset, elem);
        listNode = nextNode;
    }
    callVoid(kOperatorDeleteArrayAddr, readPtr(objList + kObjListWorkOffset));
    if (clearHeader) {
        writeU32(objList + kObjListFreeHeadOffset, 0u);
        writeU32(objList + kObjListMaxOffset, 0u);
        writeU32(objList + kObjListWorkOffset, 0u);
    }
}

inline void assignSuffixPart(u8* dstStr, u8* srcStr, s32 startIndex, u8* tmpRefBuf) {
    callStrAssureTermination(srcStr);
    const u8 nul = readGuestNullChar();
    const u8* const srcChars = readPtr(srcStr + kStrPtrOffset);
    const s32 srcLen = boundedStrLen(srcChars, nul);
    if (startIndex < 0 || startIndex > srcLen) {
        writePtr(tmpRefBuf + kStrPtrOffset, readGuestEmptyString());
    } else {
        writePtr(tmpRefBuf + kStrPtrOffset,
                 offsetPtr(readPtr(srcStr + kStrPtrOffset), static_cast<u32>(startIndex)));
    }
    writeU32(tmpRefBuf + kStrVtableOffset, kSafeStringVtable);
    copySafeStringToBuffered(dstStr, tmpRefBuf);
}

inline bool isPrefixEqual(u8* lhsStr, u8* rhsStr, s32 maxLen) {
    callStrAssureTermination(lhsStr);
    callStrAssureTermination(lhsStr);
    const u32 lhsRaw = readU32(lhsStr + kStrPtrOffset);
    callStrAssureTermination(rhsStr);
    const u32 rhsRaw = readU32(rhsStr + kStrPtrOffset);
    if (lhsRaw == rhsRaw) {
        return true;
    }
    const u8 nul = readGuestNullChar();
    const u8* lhs = botw::guest_to_host<const u8>(lhsRaw);
    const u8* rhs = botw::guest_to_host<const u8>(rhsRaw);
    for (s32 i = 0; i < maxLen; ++i) {
        const u8 chA = readU8(lhs + i);
        const u8 chB = readU8(rhs + i);
        if (chA != chB) {
            return false;
        }
        if (chA == nul) {
            return true;
        }
    }
    return true;
}

inline s32 readSingleByte(u8* stream, u8* outByte) {
    return callS32(kStreamReadBytesAddr, stream, outByte, 1);
}

} // namespace detail_030d8730
#endif

u8* pushBackXmlAttr_030d2f30(u8* self, u8* attrPair, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030d8730;
    return pushBackAttrNode(self, attrPair, offsetPtr(attrPair, kAttrFixedStringSize), heap,
                            kXmlAttrPushTempInnerVtable, kXmlAttrPushTempVtable);
#else
    (void)self;
    (void)attrPair;
    (void)heap;
    return nullptr;
#endif
}

u8* allocXmlAttrList_030d53c4(u8* self, s32 maxCount, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030d8730;
    if (heap == nullptr) {
        heap = readPtr(self + kAttrHeapOffset);
    }
    u8* const objList = offsetPtr(self, kAttrListOffset);
    if (readPtr(objList + kObjListWorkOffset) == nullptr) {
        allocFreeListPool(objList, maxCount, heap, kAttrNodeSize, 4, kXmlAttrPoolTagAddr);
        return objList;
    }

    const s32 curCount = readS32(objList + kObjListCountOffset);
    if (curCount >= maxCount) {
        return objList;
    }

    botw::GuestLocal<std::array<u8, 0x14u>> tmpArrayBuf{};
    u8* const tmpArray = tmpArrayBuf.ptr()->data();
    writeS32(tmpArray + 0x00u, 0);
    writeS32(tmpArray + 0x04u, 0);
    writeU32(tmpArray + 0x08u, 0u);
    writeU32(tmpArray + 0x0cu, 0u);
    writeU32(tmpArray + 0x10u, 0u);

    if (curCount > 0) {
        u8* const tmpBuf =
            callPtr(kAllocBufferAddr, static_cast<u32>(curCount) * kAttrTmpAllocStride, heap, -4,
                    kXmlAttrPoolTagAddr);
        if (tmpBuf != nullptr) {
            linkFreeList(tmpBuf, curCount, kAttrTmpElemSize);
            writePtr(tmpArray + 0x0cu, tmpBuf);
            writePtr(tmpArray + 0x10u, tmpBuf);
            u8* const ptrBuf = offsetPtr(tmpBuf, static_cast<u32>(curCount) * kAttrTmpElemSize);
            reinterpret_cast<PtrArrayImpl*>(tmpArray)->setBuffer(curCount, ptrBuf);
        }
    }

    u8* srcNode = readPtr(objList + 4u);
    while (srcNode != objList) {
        u8* const srcElem = offsetPtrSigned(srcNode, -static_cast<s32>(kAttrListNodeOffset));
        const s32 tmpCount = readS32(tmpArray + 0x00u);
        const s32 tmpMax = readS32(tmpArray + 0x04u);
        u8* dstElem = nullptr;
        if (tmpCount < tmpMax) {
            u8* const freeNode = readPtr(tmpArray + 0x0cu);
            if (freeNode != nullptr) {
                writeU32(tmpArray + 0x0cu, readU32(freeNode));
                constructFixedSafeStringInPlace(freeNode, kAttrFixedStringSize, kAttrFixedStringCap,
                                                kXmlAttrPairTempInnerVtable,
                                                kXmlAttrPairTempVtable);
                u8* const secondSlot = (toGuestAddr(freeNode) + kAttrFixedStringSize) != 0u
                                           ? offsetPtr(freeNode, kAttrFixedStringSize)
                                           : nullptr;
                constructFixedSafeStringInPlace(secondSlot, kAttrFixedStringSize,
                                                kAttrFixedStringCap, kXmlAttrPairTempInnerVtable,
                                                kXmlAttrPairTempVtable);
                writeU32(offsetPtr(freeNode, kAttrFixedStringSize + kStrVtableOffset),
                         kXmlAttrPairTempVtable);
                dstElem = freeNode;
            }
            const s32 curTmpCount = readS32(tmpArray + 0x00u);
            if (curTmpCount < readS32(tmpArray + 0x04u)) {
                u8* const tmpPtrs = readPtr(tmpArray + 0x08u);
                writePtr(offsetPtr(tmpPtrs, static_cast<u32>(curTmpCount) * 4u), dstElem);
                writeS32(tmpArray + 0x00u, curTmpCount + 1);
            }
        }
        copySafeStringToBuffered(dstElem, srcElem);
        copySafeStringToBuffered(offsetPtr(dstElem, kAttrFixedStringSize),
                                 offsetPtr(srcElem, kAttrSecondStringOffset));
        srcNode = readPtr(srcNode + 4u);
    }

    freeAttrPool(objList);
    allocFreeListPool(objList, maxCount, heap, kAttrNodeSize, 4, kXmlAttrPoolTagAddr);

    const s32 savedCount = readS32(tmpArray + 0x00u);
    u8* const savedPtrs = readPtr(tmpArray + 0x08u);
    if (savedCount > 0) {
        botw::GuestLocal<std::array<u8, kAttrFixedStringSize>> pairName{};
        botw::GuestLocal<std::array<u8, kAttrFixedStringSize>> pairValue{};
        u8* const nameBuf = pairName.ptr()->data();
        u8* const valueBuf = pairValue.ptr()->data();

        for (s32 i = 0; i < savedCount; ++i) {
            u8* const savedElem = readPtr(offsetPtr(savedPtrs, static_cast<u32>(i) * 4u));
            initFixedSafeStringRaw(nameBuf, kAttrFixedStringCap, kXmlAttrPairTempInnerVtable,
                                   false);
            copySafeStringToBuffered(nameBuf, savedElem);
            writeU32(nameBuf + kStrVtableOffset, kXmlAttrPairTempVtable);

            initFixedSafeStringRaw(valueBuf, kAttrFixedStringCap, kXmlAttrPairTempInnerVtable,
                                   false);
            copySafeStringToBuffered(valueBuf, offsetPtr(savedElem, kAttrFixedStringSize));
            writeU32(valueBuf + kStrVtableOffset, kXmlAttrPairTempVtable);

            pushBackAttrNode(objList, nameBuf, valueBuf, heap, kXmlAttrPairTempInnerVtable,
                             kXmlAttrPairTempVtable);
        }
    }

    if (readPtr(tmpArray + 0x08u) != nullptr) {
        const s32 tmpCount = readS32(tmpArray + 0x00u);
        for (s32 i = 0; i < tmpCount; ++i) {
            u8* const tmpPtrs = readPtr(tmpArray + 0x08u);
            u8* const elem = readPtr(offsetPtr(tmpPtrs, static_cast<u32>(i) * 4u));
            writeU32(elem, readU32(tmpArray + 0x0cu));
            writePtr(tmpArray + 0x0cu, elem);
        }
        writeS32(tmpArray + 0x00u, 0);
        callVoid(kOperatorDeleteArrayAddr, readPtr(tmpArray + 0x10u));
    }
    return objList;
#else
    (void)self;
    (void)maxCount;
    (void)heap;
    return nullptr;
#endif
}

u8* allocXmlEntityList_030ccc60(u8* self, s32 maxCount, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030d8730;
    if (heap == nullptr) {
        heap = readPtr(self + kEntityHeapOffset);
    }
    u8* const objList = offsetPtr(self, kEntityListOffset);
    if (readPtr(objList + kObjListWorkOffset) == nullptr) {
        allocFreeListPool(objList, maxCount, heap, kEntityNodeSize, 4, kXmlEntityPoolTagAddr);
        return objList;
    }

    const s32 curCount = readS32(objList + kObjListCountOffset);
    if (curCount >= maxCount) {
        return objList;
    }

    botw::GuestLocal<std::array<u8, 0x18u>> tmpListBuf{};
    u8* const tmpList = tmpListBuf.ptr()->data();
    writePtr(tmpList + 0x00u, tmpList);
    writePtr(tmpList + 0x04u, tmpList);
    writeS32(tmpList + kObjListCountOffset, 0);
    writeU32(tmpList + kObjListFreeHeadOffset, 0u);
    writeU32(tmpList + kObjListWorkOffset, 0u);
    writeS32(tmpList + kObjListMaxOffset, 0);

    allocFreeListPool(tmpList, curCount, heap, kEntityNodeSize, -4, kXmlEntityPoolTagAddr);

    u8* srcNode = readPtr(objList + 4u);
    while (srcNode != objList) {
        u8* const srcElem = offsetPtrSigned(srcNode, -static_cast<s32>(kEntityListNodeOffset));
        emplaceBackEntity(tmpList, srcElem, offsetPtr(srcElem, kEntityValueOffset));
        srcNode = readPtr(srcNode + 4u);
    }

    freeEntityPool(objList, true);
    allocFreeListPool(objList, maxCount, heap, kEntityNodeSize, 4, kXmlEntityPoolTagAddr);

    u8* tmpNode = readPtr(tmpList + 4u);
    while (tmpNode != tmpList) {
        u8* const tmpElem = offsetPtrSigned(tmpNode, -static_cast<s32>(kEntityListNodeOffset));
        emplaceBackEntity(objList, tmpElem, offsetPtr(tmpElem, kEntityValueOffset));
        tmpNode = readPtr(tmpNode + 4u);
    }

    freeEntityPool(tmpList, false);
    return objList;
#else
    (void)self;
    (void)maxCount;
    (void)heap;
    return nullptr;
#endif
}

s32 skipXmlProlog_030cd590(u8* self, u8* stream, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030d8730;
    botw::GuestLocal<std::array<u8, 4>> chLocal{};
    botw::GuestLocal<std::array<u8, 8>> keywordBuf{};
    botw::GuestLocal<std::array<u8, kEntityNameStrSize>> entityNameBuf{};
    botw::GuestLocal<std::array<u8, kEntityValueStrSize>> entityValueBuf{};

    u8* const chPtr = chLocal.ptr()->data();
    u8* const keyword = keywordBuf.ptr()->data();
    u8* const entityName = entityNameBuf.ptr()->data();
    u8* const entityValue = entityValueBuf.ptr()->data();

    writeU8(chPtr, 0u);
    u32 state = 0u;
    s32 consumed = 0;

    if (readSingleByte(stream, chPtr) == 0) {
        return -1;
    }

    while (true) {
        const u8 ch = readU8(chPtr);
        const s32 nextConsumed = consumed + 1;

        switch (state) {
        case 0u:
            if (ch == static_cast<u8>('<')) {
                state = 1u;
            }
            consumed = nextConsumed;
            break;

        case 1u:
            if (ch == static_cast<u8>('!')) {
                state = 2u;
                consumed = nextConsumed;
            } else if (ch == static_cast<u8>('?')) {
                const s32 skipLen = callS32(kXmlSkipUntilAddr, stream, static_cast<u32>('?'));
                if (skipLen == 0) {
                    return -1;
                }
                if (callS32(kStreamReadCharAddr, stream) != static_cast<s32>('>')) {
                    return -1;
                }
                consumed = nextConsumed + skipLen + 1;
                state = 0u;
            } else {
                return nextConsumed - 2;
            }
            break;

        case 2u:
            if (ch == static_cast<u8>('-')) {
                if (callS32(kStreamReadCharAddr, stream) != static_cast<s32>('-')) {
                    return -1;
                }
                state = 3u;
                consumed = nextConsumed + 1;
            } else if (ch == static_cast<u8>('D')) {
                writeU32(keyword + kStrPtrOffset, kDoctypeStrAddr);
                writeU32(keyword + kStrVtableOffset, kSafeStringVtable);
                if (callS32(kXmlMatchStringAddr, stream, keyword) != 1) {
                    return -1;
                }
                const s32 skipLen = callS32(kXmlSkipUntilAddr, stream, static_cast<u32>('['));
                if (skipLen == 0) {
                    return -1;
                }
                consumed = nextConsumed + 6 + skipLen;
                state = 0u;
            } else if (ch == static_cast<u8>('E')) {
                writeU32(keyword + kStrPtrOffset, kEntityStrAddr);
                writeU32(keyword + kStrVtableOffset, kSafeStringVtable);
                if (callS32(kXmlMatchStringAddr, stream, keyword) != 1) {
                    return -1;
                }
                consumed = nextConsumed + 6;

                initFixedSafeStringRaw(entityName, kEntityNameStrCap, kXmlEntityNameVtable, true);
                callAssureTerminationDirect(entityName);
                if (callS32(kXmlReadUntilAddr, readPtr(entityName + kStrPtrOffset),
                            readS32(entityName + kStrBufSizeOffset), stream,
                            static_cast<u32>(' ')) == 0) {
                    return -1;
                }
                callStrAssureTermination(entityName);
                const s32 nameLen =
                    boundedStrLen(readPtr(entityName + kStrPtrOffset), readGuestNullChar());
                consumed += nameLen + 1;

                if (readSingleByte(stream, chPtr) == 0) {
                    return -1;
                }
                const u8 quote = readU8(chPtr);
                if (quote != static_cast<u8>('"') && quote != static_cast<u8>('\'')) {
                    return -1;
                }

                initFixedSafeStringRaw(entityValue, kEntityValueStrCap, kXmlEntityValueVtable,
                                       true);
                callAssureTerminationDirect(entityValue);
                u8* const valueTop = readPtr(entityValue + kStrPtrOffset);
                if (callS32(kXmlReadUntilAddr, valueTop, readS32(entityValue + kStrBufSizeOffset),
                            stream, static_cast<u32>(quote)) == 0) {
                    return -1;
                }
                callStrAssureTermination(entityValue);
                const s32 valueLen =
                    boundedStrLen(readPtr(entityValue + kStrPtrOffset), readGuestNullChar());
                consumed += valueLen + 1;

                if (callS32(kXmlDecodeEntityAAddr, self, valueTop,
                            readS32(entityValue + kStrBufSizeOffset), 0u) == 0) {
                    return -1;
                }
                if (callS32(kXmlDecodeEntityBAddr, self, valueTop,
                            readS32(entityValue + kStrBufSizeOffset), 0u) == 0) {
                    return -1;
                }
                allocXmlEntityList_030ccc60(
                    self, readS32(self + kEntityListOffset + kObjListCountOffset) + 1, heap);
                emplaceBackEntity(offsetPtr(self, kEntityListOffset), entityName, entityValue);
                state = 0u;
            } else {
                consumed = nextConsumed;
            }
            break;

        case 3u:
            if (ch == static_cast<u8>('-')) {
                state = 4u;
            }
            consumed = nextConsumed;
            break;

        case 4u:
            if (ch == static_cast<u8>('-')) {
                if (readSingleByte(stream, chPtr) == 0) {
                    return -1;
                }
                if (readU8(chPtr) != static_cast<u8>('>')) {
                    return -1;
                }
                state = 0u;
                consumed = nextConsumed + 1;
            } else {
                state = 3u;
                consumed = nextConsumed;
            }
            break;

        default:
            consumed = nextConsumed;
            break;
        }

        if (readSingleByte(stream, chPtr) == 0) {
            return -1;
        }
    }
#else
    (void)self;
    (void)stream;
    (void)heap;
    return -1;
#endif
}

u8* searchXmlElementByPath_030d46cc(u8* self, u8* path) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030d8730;
    botw::GuestLocal<std::array<u8, 4>> curElemSlotBuf{};
    botw::GuestLocal<std::array<u8, 8>> dotDotBuf{};
    botw::GuestLocal<std::array<u8, 8>> subRefBuf{};
    botw::GuestLocal<std::array<u8, kPathFixedStringSize>> partStrBuf{};
    botw::GuestLocal<std::array<u8, kPathFixedStringSize>> remainStrBuf{};

    u8* const curElemSlot = curElemSlotBuf.ptr()->data();
    u8* const dotDotStr = dotDotBuf.ptr()->data();
    u8* const subRef = subRefBuf.ptr()->data();
    u8* const partStr = partStrBuf.ptr()->data();
    u8* const remainStr = remainStrBuf.ptr()->data();

    initFixedSafeStringRaw(partStr, kPathFixedStringCap, kXmlPathTempVtable, true);
    initFixedSafeStringRaw(remainStr, kPathFixedStringCap, kXmlPathTempInnerVtable, false);
    copySafeStringToBuffered(remainStr, path);
    writeU32(remainStr + kStrVtableOffset, kXmlPathTempVtable);

    writePtr(curElemSlot, self);

    while (true) {
        writeU32(dotDotStr + kStrPtrOffset, kDotDotStrAddr);
        writeU32(dotDotStr + kStrVtableOffset, kSafeStringVtable);
        callStrAssureTermination(remainStr);
        if (isPrefixEqual(remainStr, dotDotStr, 2)) {
            u8* const parentElem = readPtr(readPtr(curElemSlot) + 0x00u);
            writePtr(curElemSlot, parentElem);
            if (parentElem == nullptr) {
                return nullptr;
            }
            assignSuffixPart(partStr, remainStr, 2, subRef);
            assignSuffixPart(remainStr, partStr, 1, subRef);
            continue;
        }

        const u8 nul = readGuestNullChar();
        if (readU8(readPtr(remainStr + kStrPtrOffset)) == nul) {
            return readPtr(curElemSlot);
        }

        u8* const childElem = readPtr(readPtr(curElemSlot) + 0x04u);
        writePtr(curElemSlot, childElem);
        writeU32(subRef + kStrPtrOffset, readU32(remainStr + kStrPtrOffset));
        writeU32(subRef + kStrVtableOffset, kSafeStringVtable);
        if (callS32(kXmlFindChildAddr, self, curElemSlot, subRef) != 1) {
            return nullptr;
        }

        u8* const foundElem = readPtr(curElemSlot);
        u8* const elemName = offsetPtr(foundElem, 0x10u);
        callStrAssureTermination(elemName);
        const s32 nameLen = boundedStrLen(readPtr(elemName + kStrPtrOffset), nul);
        assignSuffixPart(partStr, remainStr, nameLen, subRef);
        if (readU8(readPtr(partStr + kStrPtrOffset)) == nul) {
            return readPtr(curElemSlot);
        }
        assignSuffixPart(remainStr, partStr, 1, subRef);
    }
#else
    (void)self;
    (void)path;
    return nullptr;
#endif
}

BOTW_EXPORT(0x030d53c4, &sead::allocXmlAttrList_030d53c4);
BOTW_EXPORT(0x030ccc60, &sead::allocXmlEntityList_030ccc60);
BOTW_EXPORT(0x030d46cc, &sead::searchXmlElementByPath_030d46cc);
BOTW_EXPORT(0x030cd590, &sead::skipXmlProlog_030cd590);
BOTW_EXPORT(0x030d2f30, &sead::pushBackXmlAttr_030d2f30);

} // namespace sead
