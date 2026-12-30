#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit037136cc {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString32Vtable = 0x1030ada0u;
constexpr u32 kFixedSafeString64MidVtable = 0x1030add8u;
constexpr u32 kFixedSafeString64FinalVtable = 0x1030ae08u;

constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kHeapMgrPtrAddr = 0x1046c8b0u;
constexpr u32 kEventFilterStrAddr = 0x1030ad10u;
constexpr u32 kOneF32Addr = 0x1030af70u;
constexpr u32 kZeroF32Addr = 0x1030af74u;
constexpr u32 kNegOneF32Addr = 0x1030af88u;

constexpr u32 kRttiBaseNodeAf50 = 0x1030af50u;
constexpr u32 kRttiBaseNodeAf60 = 0x1030af60u;
constexpr u32 kRttiBaseParamAf10 = 0x1030af10u;

constexpr u32 kRttiFlagType4 = 0x104873fcu;
constexpr u32 kRttiInfoType4 = 0x10495dd8u;
constexpr u32 kRttiFlagType1 = 0x104873ecu;
constexpr u32 kRttiInfoType1 = 0x10495dccu;
constexpr u32 kRttiFlagType2 = 0x104873f0u;
constexpr u32 kRttiInfoType2 = 0x10495dd0u;
constexpr u32 kRttiFlagParam1 = 0x10489e50u;
constexpr u32 kRttiInfoParam1 = 0x10495db4u;
constexpr u32 kRttiFlagParam2 = 0x10489e54u;
constexpr u32 kRttiInfoParam2 = 0x10495db8u;

constexpr u32 kFnGetDefaultHeap = 0x030aa1acu;
constexpr u32 kFnHeapAllocAligned = 0x0308e5a0u;
constexpr u32 kFnPopcountU32 = 0x030ac2ecu;
constexpr u32 kFnSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFnBufferedAssureTerm = 0x030b0fbcu;
constexpr u32 kFnASListCtor = 0x0370bfd4u;
constexpr u32 kFnASListInit = 0x0370c6f0u;
constexpr u32 kFnGetAnimGroupCount = 0x0370d854u;
constexpr u32 kFnGetAnimSlot = 0x0370d85cu;
constexpr u32 kFnStartAnimSlot = 0x0370dcf8u;
constexpr u32 kFnApplyASName = 0x0370e85cu;
constexpr u32 kFnCollectActiveEvents = 0x0370f62cu;
constexpr u32 kFnEventItemCtor = 0x03713cacu;
constexpr u32 kFnEventItemDtor = 0x03713d1cu;
constexpr u32 kFnGetAnimSlotName = 0x037143ecu;
constexpr u32 kFnCopyAnimSlot = 0x03716b7cu;
constexpr u32 kFnCreateASNode = 0x03719e0cu;
constexpr u32 kFnGetFirstASResNode = 0x03775ee4u;
constexpr u32 kFnGetASNodeParamType = 0x0392c018u;
constexpr u32 kFnFindASResParamObj = 0x03932b08u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnOSBlockSet = 0x04004fd8u;
constexpr u32 kFnVecCtor = 0x0420cbd8u;
constexpr u32 kFnVecDtor = 0x0420cd64u;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline void writeGlobalU32(u32 addr, u32 value) { writeU32(botw::guest_to_host<u8>(addr), value); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

inline void callAssureTermination(u8* safeStr) {
    const u32 vtbl = readU32(offsetPtr(safeStr, 4));
    botw::abi::call<void>(readGlobalU32(vtbl + 0x1cu), safeStr);
}

inline void initSafeString(u8* storage, u32 strGuestAddr) {
    writeU32(storage, strGuestAddr);
    writeU32(offsetPtr(storage, 4), kSafeStringVtable);
}

inline u8* allocFromHeap(u8* heap, u32 byteSize) {
    if (heap == nullptr) {
        heap = botw::abi::call<u8*>(kFnGetDefaultHeap, readGlobalPtr(kHeapMgrPtrAddr));
    }
    const u32 vtbl = readU32(offsetPtr(heap, 12));
    return botw::abi::call<u8*>(readGlobalU32(vtbl + 0x34u), heap, byteSize, 4u);
}

inline bool testBitsetBit(const u8* bitset, s32 bitIndex) {
    const u32 word = readU32(offsetPtr(bitset, (bitIndex >> 5) * 4));
    return ((word >> (static_cast<u32>(bitIndex) & 31u)) & 1u) != 0u;
}

inline void setBitsetBit(u8* bitset, s32 bitIndex) {
    const s32 wordOff = (bitIndex >> 5) * 4;
    const u32 mask = 1u << (static_cast<u32>(bitIndex) & 31u);
    writeU32(offsetPtr(bitset, wordOff), readU32(offsetPtr(bitset, wordOff)) | mask);
}

inline void ensureRttiFlagFirst(u32 flagAddr, u32 infoAddr, u32 baseValue) {
    if (readGlobalU32(flagAddr) == 0u) {
        writeGlobalU32(flagAddr, 1u);
        writeGlobalU32(infoAddr, baseValue);
    }
}

inline void ensureRttiInfoFirst(u32 flagAddr, u32 infoAddr, u32 baseValue) {
    if (readGlobalU32(flagAddr) == 0u) {
        writeGlobalU32(infoAddr, baseValue);
        writeGlobalU32(flagAddr, 1u);
    }
}

inline bool checkRttiAtOffset(u8* obj, s32 vtblOffset, u32 infoAddr) {
    const u32 vtbl = readU32(offsetPtr(obj, vtblOffset));
    return botw::abi::call<u32>(readGlobalU32(vtbl + 0x0cu), obj,
                                botw::guest_to_host<u8>(infoAddr)) != 0u;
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
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 a = readU8(botw::guest_to_host<const u8>(scanLhs));
        const u8 b = readU8(botw::guest_to_host<const u8>(scanRhs));
        ++scanLhs;
        ++scanRhs;
        if (a != b)
            return false;
        if (a == nullChar)
            return true;
    }
    return false;
}

inline void copyBufferedSafeString(u8* dstStr, u8* srcStr, u8 nullChar) {
    const u32 dstBufAddr = readU32(dstStr);
    callAssureTermination(srcStr);
    const u32 srcBufAddr = readU32(srcStr);
    if (dstBufAddr == srcBufAddr)
        return;

    callAssureTermination(srcStr);
    u32 scanAddr = readU32(srcStr);

    s32 len = 0;
    u8 ch = readU8(botw::guest_to_host<const u8>(scanAddr));
    if (ch != nullChar) {
        for (;;) {
            ++len;
            ++scanAddr;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ch = readU8(botw::guest_to_host<const u8>(scanAddr));
            if (ch == nullChar)
                break;
        }
    }

    const s32 bufSize = readS32(offsetPtr(dstStr, 8));
    if (len >= bufSize)
        len = bufSize - 1;

    botw::abi::call<void>(kFnOSBlockMove, dstBufAddr, srcBufAddr, static_cast<u32>(len), 0u);
    writeU8(botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(len)), nullChar);
}

inline void copyEmptySafeStringToBuffered(u8* dstStr, u8 nullChar) {
    u8* emptyStr = botw::guest_to_host<u8>(kEmptySafeStringAddr);
    const u32 vtbl = readU32(offsetPtr(emptyStr, 4));
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    const u32 dstBufAddr = readU32(dstStr);

    botw::abi::call<void>(fnAddr, emptyStr);
    const u32 srcBufAddr = readU32(emptyStr);
    if (dstBufAddr == srcBufAddr)
        return;

    botw::abi::call<void>(readGlobalU32(vtbl + 0x1cu), emptyStr);
    u32 scanAddr = srcBufAddr;

    s32 len = 0;
    u8 ch = readU8(botw::guest_to_host<const u8>(scanAddr));
    if (ch != nullChar) {
        for (;;) {
            ++len;
            ++scanAddr;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ch = readU8(botw::guest_to_host<const u8>(scanAddr));
            if (ch == nullChar)
                break;
        }
    }

    const s32 bufSize = readS32(offsetPtr(dstStr, 8));
    if (len >= bufSize)
        len = bufSize - 1;

    botw::abi::call<void>(kFnOSBlockMove, dstBufAddr, srcBufAddr, static_cast<u32>(len), 0u);
    writeU8(botw::guest_to_host<u8>(dstBufAddr + static_cast<u32>(len)), nullChar);
}

inline u8* indexedPtrSlot(u8* bufferObj, u32 index) {
    const u32 cap = readU32(bufferObj);
    u8* base = readGuestPtr(offsetPtr(bufferObj, 4));
    return (index < cap) ? offsetPtr(base, static_cast<s32>(index * 4u)) : base;
}

} // namespace detail_ksysUnit037136cc
#endif

u32 initASListNodes_0370c1b4(u8* self, u8* paramBitset, const u8* nodeBitset, s32 totalCount,
                             s32 activeCount, u8* ctx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit037136cc;

    u8* heap = readGuestPtr(offsetPtr(ctx, 4));
    if (activeCount <= 0)
        return 0u;

    u8* nodeArray = allocFromHeap(heap, static_cast<u32>(activeCount) << 2u);
    if (nodeArray == nullptr)
        return 0u;

    writeU32(self, static_cast<u32>(activeCount));
    writeGuestPtr(offsetPtr(self, 4), nodeArray);

    for (s32 i = 0; i < activeCount; ++i) {
        writeU32(offsetPtr(readGuestPtr(offsetPtr(self, 4)), i * 4), 0u);
    }

    writeU8(offsetPtr(self, 8), 0u);
    writeU8(offsetPtr(self, 9), readU8(offsetPtr(readGuestPtr(offsetPtr(ctx, 8)), 712)));
    writeU8(offsetPtr(self, 10), readU8(offsetPtr(readGuestPtr(offsetPtr(ctx, 8)), 713)));

    botw::GuestLocal<std::array<u8, 16>> initArgBuf;
    botw::GuestLocal<std::array<u8, 1024>> nodeIdxMapBuf;
    u8* initArg = initArgBuf.ptr()->data();
    u8* nodeIdxMap = nodeIdxMapBuf.ptr()->data();

    u32 outIdx = 0u;
    for (s32 idx = 0; idx < totalCount; ++idx) {
        u8* res = readGuestPtr(offsetPtr(ctx, 8));
        const u32 resCount = readU32(offsetPtr(res, 576));
        u8* resArr = readGuestPtr(offsetPtr(res, 580));
        u8* resSlot = (static_cast<u32>(idx) < resCount) ? offsetPtr(resArr, idx * 4) : resArr;
        const bool enabled = testBitsetBit(nodeBitset, idx);
        const u32 resNode = readU32(resSlot);

        u8* mapSlot = (static_cast<u32>(idx) < 512u) ? offsetPtr(nodeIdxMap, idx * 2) : nodeIdxMap;
        if (enabled) {
            u8* dstSlot = indexedPtrSlot(self, outIdx);
            u8* node = botw::abi::call<u8*>(kFnCreateASNode, ctx, static_cast<u32>(idx), resNode);
            writeGuestPtr(dstSlot, node);
            writeU16(mapSlot, static_cast<u16>(outIdx));

            if (readU32(indexedPtrSlot(self, outIdx)) == 0u)
                return 0u;
            ++outIdx;
        } else {
            writeU16(mapSlot, 0xffffu);
        }
    }

    writeGuestPtr(offsetPtr(initArg, 0), ctx);
    writeGuestPtr(offsetPtr(initArg, 8), self);
    writeGuestPtr(offsetPtr(initArg, 12), nodeIdxMap);

    for (s32 idx = 0; idx < totalCount; ++idx) {
        u8* mapSlot = (static_cast<u32>(idx) < 512u) ? offsetPtr(nodeIdxMap, idx * 2) : nodeIdxMap;
        const s16 mapped = readS16(mapSlot);
        if (mapped < 0)
            continue;

        const u32 mappedIdx = static_cast<u32>(static_cast<s32>(readS16(mapSlot)));
        u8* node = readGuestPtr(indexedPtrSlot(self, mappedIdx));

        u8* res = readGuestPtr(offsetPtr(ctx, 8));
        const u32 resCount = readU32(offsetPtr(res, 576));
        u8* resArr = readGuestPtr(offsetPtr(res, 580));
        u8* resNode =
            readGuestPtr((static_cast<u32>(idx) < resCount) ? offsetPtr(resArr, idx * 4) : resArr);
        writeGuestPtr(offsetPtr(initArg, 4), resNode);

        const u32 nodeVtbl = readU32(node);
        if (botw::abi::call<u32>(readGlobalU32(nodeVtbl + 0x44u), node, initArg) == 0u)
            return 0u;

        const s32 paramType = static_cast<s32>(
            botw::abi::call<u32>(kFnGetASNodeParamType, readGuestPtr(offsetPtr(initArg, 4))));
        if (paramType == 22) {
            writeU32(paramBitset, readU32(paramBitset) | 0x00200000u);
            setBitsetBit(paramBitset, paramType);
        } else if (static_cast<u32>(paramType) < 63u) {
            if (paramType != 30 && paramType != 52 && paramType != 53 && paramType != 51) {
                setBitsetBit(paramBitset, paramType);
            }
        } else if (paramType == 66 || paramType == 64) {
            setBitsetBit(paramBitset, paramType);
        }

        ensureRttiFlagFirst(kRttiFlagType4, kRttiInfoType4, kRttiBaseNodeAf60);
        if (checkRttiAtOffset(node, 0, kRttiInfoType4)) {
            writeU8(offsetPtr(self, 8), readU8(offsetPtr(self, 8)) | 0x4u);
        } else {
            ensureRttiInfoFirst(kRttiFlagType1, kRttiInfoType1, kRttiBaseNodeAf50);
            if (checkRttiAtOffset(node, 0, kRttiInfoType1)) {
                writeU8(offsetPtr(self, 8), readU8(offsetPtr(self, 8)) | 0x1u);
            } else {
                ensureRttiInfoFirst(kRttiFlagType2, kRttiInfoType2, kRttiBaseNodeAf50);
                if (checkRttiAtOffset(node, 0, kRttiInfoType2)) {
                    writeU8(offsetPtr(self, 8), readU8(offsetPtr(self, 8)) | 0x2u);
                }
            }
        }

        if (((readU8(offsetPtr(self, 8)) >> 3u) & 1u) == 0u) {
            u8* curResNode = readGuestPtr(offsetPtr(initArg, 4));
            u8* paramObj =
                botw::abi::call<u8*>(kFnFindASResParamObj, offsetPtr(curResNode, 40), 1u);
            ensureRttiFlagFirst(kRttiFlagParam1, kRttiInfoParam1, kRttiBaseParamAf10);
            if (paramObj != nullptr && !checkRttiAtOffset(paramObj, 40, kRttiInfoParam1)) {
                paramObj = nullptr;
            }
            if (paramObj != nullptr) {
                const u32 entryCount = readU32(offsetPtr(paramObj, 44));
                if (entryCount != 0u) {
                    u8* entryArr = readGuestPtr(offsetPtr(paramObj, 48));
                    for (u32 j = 0u; j < entryCount; ++j) {
                        const u32 entryId =
                            readU32(offsetPtr(entryArr, static_cast<s32>(j * 68u) + 28));
                        if (entryId == 54u) {
                            writeU8(offsetPtr(self, 8), readU8(offsetPtr(self, 8)) | 0x8u);
                            break;
                        }
                    }
                }
            }
        }
    }

    return 1u;
#else
    (void)self;
    (void)paramBitset;
    (void)nodeBitset;
    (void)totalCount;
    (void)activeCount;
    (void)ctx;
    return 0u;
#endif
}

u32 initASLists_0370c7d0(u8* self, u8* statsOut, u8* asRes, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit037136cc;

    u8* listRes = readGuestPtr(offsetPtr(asRes, 112));
    const s32 listCount = readS32(offsetPtr(listRes, 580));
    if (listCount == 0)
        return 1u;
    if (listCount < 0)
        return 0u;

    u8* listBuf = allocFromHeap(heap, static_cast<u32>(listCount * 12));
    if (listBuf == nullptr)
        return 0u;

    for (s32 i = 0; i < listCount; ++i) {
        u8* elem = offsetPtr(listBuf, i * 12);
        if (elem != nullptr) {
            botw::abi::call<void>(kFnASListCtor, elem);
        }
    }

    const u32 selfField4 = readU32(offsetPtr(self, 4));
    const u32 selfFieldA4 = readU32(offsetPtr(self, 164));
    writeGuestPtr(offsetPtr(self, 248), listBuf);
    writeU32(offsetPtr(self, 244), static_cast<u32>(listCount));

    botw::GuestLocal<std::array<u8, 8>> nameStrBuf;
    botw::GuestLocal<std::array<u8, 4>> outWordBuf;
    botw::GuestLocal<std::array<u8, 24>> initCtxBuf;
    botw::GuestLocal<std::array<u8, 12>> paramBitsetBuf;

    u8* nameStr = nameStrBuf.ptr()->data();
    u8* outWord = outWordBuf.ptr()->data();
    u8* initCtx = initCtxBuf.ptr()->data();
    u8* paramBitset = paramBitsetBuf.ptr()->data();

    writeU32(offsetPtr(initCtx, 0), selfField4);
    writeGuestPtr(offsetPtr(initCtx, 4), heap);
    writeU32(offsetPtr(initCtx, 12), selfFieldA4);
    writeGuestPtr(offsetPtr(initCtx, 16), offsetPtr(self, 268));
    writeU8(offsetPtr(initCtx, 20), 0u);
    botw::abi::call<void>(kFnOSBlockSet, paramBitset, 0u, 12u);

    const u32 totalLists = readU32(offsetPtr(self, 244));
    u32 curListAddr = readU32(offsetPtr(self, 248));
    const u32 endListAddr = curListAddr + totalLists * 12u;
    u32 listIdx = 0u;

    while (curListAddr != endListAddr) {
        const u32 resCount1 = readU32(offsetPtr(listRes, 580));
        u8* resArr1 = readGuestPtr(offsetPtr(listRes, 584));
        u8* resEntry1 =
            (listIdx < resCount1) ? offsetPtr(resArr1, static_cast<s32>(listIdx * 72u)) : resArr1;
        writeU32(outWord, 0u);
        writeU32(offsetPtr(initCtx, 8), readU32(offsetPtr(resEntry1, 68)));

        const u32 resCount2 = readU32(offsetPtr(listRes, 580));
        u8* resArr2 = readGuestPtr(offsetPtr(listRes, 584));
        u8* resEntry2 =
            (listIdx < resCount2) ? offsetPtr(resArr2, static_cast<s32>(listIdx * 72u)) : resArr2;
        callAssureTermination(offsetPtr(resEntry2, 12));
        initSafeString(nameStr, readU32(offsetPtr(resEntry2, 12)));

        const u32 initOk =
            botw::abi::call<u32>(kFnASListInit, self, botw::guest_to_host<u8>(curListAddr), initCtx,
                                 nameStr, paramBitset, outWord);
        if ((initOk ^ 1u) != 0u)
            return 0u;

        u8* firstNode =
            botw::abi::call<u8*>(kFnGetFirstASResNode, readGuestPtr(offsetPtr(initCtx, 8)));
        if (firstNode != nullptr) {
            const u32 vtbl1 = readU32(offsetPtr(firstNode, 84));
            s32 maxVal8 = readS32(offsetPtr(statsOut, 8));
            const s32 val8 =
                static_cast<s32>(botw::abi::call<u32>(readGlobalU32(vtbl1 + 0x34u), firstNode));
            if (val8 > maxVal8)
                maxVal8 = val8;
            writeU32(offsetPtr(statsOut, 8), static_cast<u32>(maxVal8));

            const u32 vtbl2 = readU32(offsetPtr(firstNode, 84));
            const u32 partA = botw::abi::call<u32>(readGlobalU32(vtbl2 + 0x24u), firstNode);
            const u32 partB = botw::abi::call<u32>(readGlobalU32(vtbl2 + 0x2cu), firstNode);
            const s32 sum = static_cast<s32>(partA + partB);
            s32 maxVal16 = readS32(offsetPtr(statsOut, 16));
            if (sum > maxVal16)
                maxVal16 = sum;
            writeU32(offsetPtr(statsOut, 16), static_cast<u32>(maxVal16));
        }

        u8* curRes = readGuestPtr(offsetPtr(initCtx, 8));
        s32 maxVal12 = readS32(offsetPtr(statsOut, 12));
        const s32 nodeCnt = readS32(offsetPtr(curRes, 576));
        if (nodeCnt > maxVal12)
            maxVal12 = nodeCnt;
        writeU32(offsetPtr(statsOut, 12), static_cast<u32>(maxVal12));

        curListAddr += 12u;
        ++listIdx;
    }

    s32 totalParams = 0;
    for (s32 w = 0; w < 3; ++w) {
        totalParams = static_cast<s32>(
            static_cast<u32>(totalParams) +
            botw::abi::call<u32>(kFnPopcountU32, readU32(offsetPtr(paramBitset, w * 4))));
    }
    if (totalParams <= 0)
        return 1u;

    u8* paramBuf = allocFromHeap(heap, static_cast<u32>(totalParams) << 2u);
    if (paramBuf == nullptr)
        return 0u;

    writeU32(offsetPtr(self, 168), static_cast<u32>(totalParams));
    writeGuestPtr(offsetPtr(self, 172), paramBuf);

    for (u32 i = 0u; i < static_cast<u32>(totalParams); ++i) {
        writeU32(indexedPtrSlot(offsetPtr(self, 168), i), 0u);
    }

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const f32 oneF = readGlobalF32(kOneF32Addr);
    const f32 zeroF = readGlobalF32(kZeroF32Addr);

    u32 slotIdx = 0u;
    for (s32 paramId = 0; paramId < 67 && static_cast<s32>(slotIdx) < totalParams; ++paramId) {
        if (!testBitsetBit(paramBitset, paramId))
            continue;

        writeU8(offsetPtr(self, 176 + paramId), static_cast<u8>(slotIdx));
        writeU32(indexedPtrSlot(offsetPtr(self, 168), slotIdx), 0u);

        if (paramId < 30) {
            writeU32(offsetPtr(statsOut, 20), readU32(offsetPtr(statsOut, 20)) + 1u);
            if (paramId == 21) {
                u8* slot = indexedPtrSlot(offsetPtr(self, 168), slotIdx);
                u8* vec = botw::abi::call<u8*>(kFnHeapAllocAligned, 12u, heap, 4u);
                if (vec != nullptr) {
                    writeF32(offsetPtr(vec, 4), oneF);
                    writeF32(offsetPtr(vec, 0), zeroF);
                    writeF32(offsetPtr(vec, 8), zeroF);
                }
                writeGuestPtr(slot, vec);
                if (readU32(indexedPtrSlot(offsetPtr(self, 168), slotIdx)) == 0u)
                    return 0u;
            } else if (paramId == 28) {
                writeF32(indexedPtrSlot(offsetPtr(self, 168), slotIdx), oneF);
            }
        } else if (static_cast<u32>(paramId - 44) < 19u || paramId == 64) {
            u8* slot = indexedPtrSlot(offsetPtr(self, 168), slotIdx);
            u8* strObj = botw::abi::call<u8*>(kFnHeapAllocAligned, 76u, heap, 4u);
            if (strObj != nullptr) {
                writeU32(offsetPtr(strObj, 4), kSafeStringVtable);
                writeU32(strObj, botw::host_to_guest(strObj) + 12u);
                writeU32(offsetPtr(strObj, 4), kBufferedSafeStringVtable);
                writeU32(offsetPtr(strObj, 8), 64u);
                botw::abi::call<void>(kFnBufferedAssureTerm, strObj);
                writeU32(offsetPtr(strObj, 4), kFixedSafeString64MidVtable);
                writeU8(readGuestPtr(strObj), nullChar);
                writeU32(offsetPtr(strObj, 4), kFixedSafeString64FinalVtable);
            }
            writeGuestPtr(slot, strObj);
            if (readU32(indexedPtrSlot(offsetPtr(self, 168), slotIdx)) == 0u)
                return 0u;
        } else if (paramId == 66) {
            u8* slot = indexedPtrSlot(offsetPtr(self, 168), slotIdx);
            u8* pair = botw::abi::call<u8*>(kFnHeapAllocAligned, 8u, heap, 4u);
            if (pair != nullptr) {
                writeU32(offsetPtr(pair, 4), 0u);
                writeU32(offsetPtr(pair, 0), 0u);
            }
            writeGuestPtr(slot, pair);
            if (readU32(indexedPtrSlot(offsetPtr(self, 168), slotIdx)) == 0u)
                return 0u;
        }

        ++slotIdx;
    }

    return 1u;
#else
    (void)self;
    (void)statsOut;
    (void)asRes;
    (void)heap;
    return 0u;
#endif
}

u32 updateASActiveEvents_0370f9bc(u8* self, u32 targetId, u8* addedEventsOut,
                                  u8* removedEventsOut) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit037136cc;

    writeU32(offsetPtr(addedEventsOut, 256), 0u);
    writeU32(offsetPtr(removedEventsOut, 256), 0u);

    botw::GuestLocal<std::array<u8, 260>> curEventsBuf;
    botw::GuestLocal<std::array<u8, 8>> filterKeyBuf;
    u8* curEvents = curEventsBuf.ptr()->data();
    u8* filterKey = filterKeyBuf.ptr()->data();

    botw::abi::call<void>(kFnVecCtor, curEvents, 16u, 16u, kFnEventItemCtor);
    writeU32(offsetPtr(filterKey, 0), readGlobalU32(kEventFilterStrAddr));
    writeU32(offsetPtr(filterKey, 4), readGlobalU32(kEventFilterStrAddr + 4u));
    botw::abi::call<void>(kFnCollectActiveEvents, self, curEvents, targetId, filterKey, 1u);

    u32 changed = 0u;
    s32 activeCount = static_cast<s32>(readS8(offsetPtr(self, 10)));
    u8* activeArr = offsetPtr(self, 284);

    if (activeCount > 0) {
        const u8 nullChar = readGlobalU8(kNullCharAddr);
        const f32 zeroF = readGlobalF32(kZeroF32Addr);

        for (s32 i = 0; i < activeCount; ++i) {
            u8* activeEntry = (static_cast<u32>(i) < 8u) ? offsetPtr(activeArr, i * 48) : activeArr;
            if (readU32(activeEntry) != targetId)
                continue;

            bool found = false;
            for (s32 j = 0; j < readS32(offsetPtr(curEvents, 256)); ++j) {
                u8* curItem =
                    (static_cast<u32>(j) < 16u) ? offsetPtr(curEvents, j * 16) : curEvents;
                if (safeStringsEqual(offsetPtr(activeEntry, 4), curItem, nullChar)) {
                    found = true;
                    break;
                }
            }
            if (found) {
                activeCount = static_cast<s32>(readS8(offsetPtr(self, 10)));
                continue;
            }

            const u32 remIdx = readU32(offsetPtr(removedEventsOut, 256));
            u8* remSlot = (remIdx < 16u)
                              ? offsetPtr(removedEventsOut, static_cast<s32>(remIdx * 16u))
                              : removedEventsOut;
            writeF32(offsetPtr(remSlot, 8), zeroF);
            writeF32(offsetPtr(remSlot, 12), zeroF);
            botw::abi::call<void>(kFnSafeStringAssign, remSlot, offsetPtr(activeEntry, 4));
            writeU32(offsetPtr(removedEventsOut, 256),
                     readU32(offsetPtr(removedEventsOut, 256)) + 1u);

            const s32 lastIdx = static_cast<s32>(readS8(offsetPtr(self, 10))) - 1;
            const u8 flags = readU8(offsetPtr(self, 267));
            u8* lastEntry =
                (static_cast<u32>(lastIdx) < 8u) ? offsetPtr(activeArr, lastIdx * 48) : activeArr;
            writeU32(activeEntry, readU32(lastEntry));

            if (((flags >> 3u) & 1u) != 0u) {
                writeU32(lastEntry, 0xffffffffu);

                botw::GuestLocal<std::array<u8, 44>> tmpStrBuf;
                u8* tmpStr = tmpStrBuf.ptr()->data();
                writeU32(tmpStr, botw::host_to_guest(tmpStr) + 12u);
                writeU32(offsetPtr(tmpStr, 4), kBufferedSafeStringVtable);
                writeU32(offsetPtr(tmpStr, 8), 32u);
                botw::abi::call<void>(kFnBufferedAssureTerm, tmpStr);
                writeU8(readGuestPtr(tmpStr), nullChar);
                writeU32(offsetPtr(tmpStr, 4), kFixedSafeString32Vtable);

                copyBufferedSafeString(tmpStr, offsetPtr(activeEntry, 4), nullChar);
                copyBufferedSafeString(offsetPtr(activeEntry, 4), offsetPtr(lastEntry, 4),
                                       nullChar);
                copyBufferedSafeString(offsetPtr(lastEntry, 4), tmpStr, nullChar);
                botw::abi::call<void>(kFnSafeStringAssign, remSlot, offsetPtr(lastEntry, 4));
            } else {
                copyBufferedSafeString(offsetPtr(activeEntry, 4), offsetPtr(lastEntry, 4),
                                       nullChar);
                writeU32(lastEntry, 0xffffffffu);
                copyEmptySafeStringToBuffered(offsetPtr(lastEntry, 4), nullChar);
            }

            const u8 decCount = static_cast<u8>(readU8(offsetPtr(self, 10)) - 1u);
            writeU8(offsetPtr(self, 10), decCount);
            activeCount = static_cast<s32>(static_cast<s8>(decCount));
            --i;
            changed = 1u;
        }
    }

    const s32 initActiveCount = activeCount;
    const s32 initialCurCount = readS32(offsetPtr(curEvents, 256));
    if (initialCurCount > 0) {
        const u8 nullChar = readGlobalU8(kNullCharAddr);

        for (s32 j = 0; j < readS32(offsetPtr(curEvents, 256)); ++j) {
            u8* curItem = (static_cast<u32>(j) < 16u) ? offsetPtr(curEvents, j * 16) : curEvents;

            bool exists = false;
            for (s32 k = 0; k < initActiveCount; ++k) {
                u8* activeEntry =
                    (static_cast<u32>(k) < 8u) ? offsetPtr(activeArr, k * 48) : activeArr;
                if (readU32(activeEntry) == targetId &&
                    safeStringsEqual(offsetPtr(activeEntry, 4), curItem, nullChar)) {
                    exists = true;
                    break;
                }
            }
            if (exists)
                continue;

            if (static_cast<s32>(readS8(offsetPtr(self, 10))) >= 8)
                continue;

            const u32 addIdx = readU32(offsetPtr(addedEventsOut, 256));
            u8* addSlot = (addIdx < 16u) ? offsetPtr(addedEventsOut, static_cast<s32>(addIdx * 16u))
                                         : addedEventsOut;
            botw::abi::call<void>(kFnSafeStringAssign, addSlot, curItem);
            writeU32(offsetPtr(addSlot, 8), readU32(offsetPtr(curItem, 8)));
            writeU32(offsetPtr(addSlot, 12), readU32(offsetPtr(curItem, 12)));
            writeU32(offsetPtr(addedEventsOut, 256), readU32(offsetPtr(addedEventsOut, 256)) + 1u);

            const s32 insIdx = static_cast<s32>(readS8(offsetPtr(self, 10)));
            u8* dstEntry =
                (static_cast<u32>(insIdx) < 8u) ? offsetPtr(activeArr, insIdx * 48) : activeArr;
            writeU32(dstEntry, targetId);
            copyBufferedSafeString(offsetPtr(dstEntry, 4), curItem, nullChar);
            writeU8(offsetPtr(self, 10), static_cast<u8>(readU8(offsetPtr(self, 10)) + 1u));
            changed = 1u;
        }
    }

    botw::abi::call<void>(kFnVecDtor, curEvents, 16u, 16u, kFnEventItemDtor, 0u, 0u);
    return changed;
#else
    (void)self;
    (void)targetId;
    (void)addedEventsOut;
    (void)removedEventsOut;
    return 0u;
#endif
}

u32 collectASNodesByParam_03711f78(u8* self, u8* resOutArr, u8* nodeOutArr, s32 paramId) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit037136cc;

    const s32 maxOut = readS32(nodeOutArr);
    u32 foundCount = 0u;
    for (s32 i = 0; i < maxOut; ++i) {
        writeU32(offsetPtr(readGuestPtr(offsetPtr(nodeOutArr, 4)), i * 4), 0u);
    }

    u8* listRes = readGuestPtr(
        offsetPtr(readGuestPtr(offsetPtr(readGuestPtr(offsetPtr(self, 164)), 924)), 112));
    const u32 listCount = readU32(offsetPtr(self, 244));
    u32 curListAddr = readU32(offsetPtr(self, 248));
    const u32 endListAddr = curListAddr + listCount * 12u;
    u32 listIdx = 0u;

    while (curListAddr != endListAddr) {
        u8* listObj = botw::guest_to_host<u8>(curListAddr);
        const u32 nodeCount = readU32(listObj);
        u32 curNodeAddr = readU32(offsetPtr(listObj, 4));
        const u32 endNodeAddr = curNodeAddr + (nodeCount << 2u);

        while (curNodeAddr != endNodeAddr) {
            u8* node = readGuestPtr(botw::guest_to_host<const u8>(curNodeAddr));
            curNodeAddr += 4u;

            ensureRttiFlagFirst(kRttiFlagType1, kRttiInfoType1, kRttiBaseNodeAf50);
            if (node == nullptr)
                continue;
            if (!checkRttiAtOffset(node, 0, kRttiInfoType1))
                continue;

            const s32 nodeIdx =
                static_cast<s32>(botw::abi::call<u32>(readGlobalU32(readU32(node) + 0x34u), node));
            if (nodeIdx < 0)
                continue;

            const u32 listResCount = readU32(offsetPtr(listRes, 580));
            u8* listResArr = readGuestPtr(offsetPtr(listRes, 584));
            const u32 getIdxFn = readGlobalU32(readU32(node) + 0x34u);
            u8* resEntry = (listIdx < listResCount)
                               ? offsetPtr(listResArr, static_cast<s32>(listIdx * 72u))
                               : listResArr;
            u8* asRes = readGuestPtr(offsetPtr(resEntry, 68));

            const u32 nodeIdx2 = botw::abi::call<u32>(getIdxFn, node);
            const u32 resNodeCount = readU32(offsetPtr(asRes, 576));
            u8* resNodeArr = readGuestPtr(offsetPtr(asRes, 580));
            u8* resNode = readGuestPtr((nodeIdx2 < resNodeCount)
                                           ? offsetPtr(resNodeArr, static_cast<s32>(nodeIdx2 * 4u))
                                           : resNodeArr);
            if (resNode == nullptr)
                continue;

            u8* paramObj1 = botw::abi::call<u8*>(kFnFindASResParamObj, offsetPtr(resNode, 40), 2u);
            ensureRttiInfoFirst(kRttiFlagParam2, kRttiInfoParam2, kRttiBaseParamAf10);
            if (paramObj1 == nullptr || !checkRttiAtOffset(paramObj1, 40, kRttiInfoParam2))
                continue;

            bool matched = false;
            if (paramId < 54) {
                u8* paramObj2 =
                    botw::abi::call<u8*>(kFnFindASResParamObj, offsetPtr(resNode, 40), 2u);
                ensureRttiInfoFirst(kRttiFlagParam2, kRttiInfoParam2, kRttiBaseParamAf10);
                if (paramObj2 != nullptr && !checkRttiAtOffset(paramObj2, 40, kRttiInfoParam2)) {
                    paramObj2 = nullptr;
                }
                if (paramObj2 == nullptr)
                    continue;

                const s32 entryCount = readS32(offsetPtr(paramObj2, 44));
                if (entryCount <= 0)
                    continue;
                u8* entryArr = readGuestPtr(offsetPtr(paramObj2, 48));
                for (s32 k = 0; k < entryCount; ++k) {
                    if (readU32(offsetPtr(entryArr, k * 84 + 28)) == static_cast<u32>(paramId)) {
                        matched = true;
                        break;
                    }
                }
            } else {
                u8* paramObj2 =
                    botw::abi::call<u8*>(kFnFindASResParamObj, offsetPtr(resNode, 40), 1u);
                ensureRttiInfoFirst(kRttiFlagParam1, kRttiInfoParam1, kRttiBaseParamAf10);
                if (paramObj2 != nullptr && !checkRttiAtOffset(paramObj2, 40, kRttiInfoParam1)) {
                    paramObj2 = nullptr;
                }
                if (paramObj2 == nullptr)
                    continue;

                const s32 entryCount = readS32(offsetPtr(paramObj2, 44));
                if (entryCount <= 0)
                    continue;
                u8* entryArr = readGuestPtr(offsetPtr(paramObj2, 48));
                for (s32 k = 0; k < entryCount; ++k) {
                    if (readU32(offsetPtr(entryArr, k * 68 + 28)) == static_cast<u32>(paramId)) {
                        matched = true;
                        break;
                    }
                }
            }

            if (!matched)
                continue;

            if (static_cast<s32>(foundCount) >= maxOut)
                return foundCount;

            writeGuestPtr(indexedPtrSlot(resOutArr, foundCount), asRes);
            writeGuestPtr(indexedPtrSlot(nodeOutArr, foundCount), node);
            ++foundCount;
        }

        curListAddr += 12u;
        ++listIdx;
    }

    return foundCount;
#else
    (void)self;
    (void)resOutArr;
    (void)nodeOutArr;
    (void)paramId;
    return 0u;
#endif
}

u32 copyASState_037123a4(u8* self, u8* src) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit037136cc;

    u32 allMatched = 1u;

    const u32 dstBuf1 = readU32(offsetPtr(self, 16));
    callAssureTermination(offsetPtr(src, 16));
    const u32 srcBuf1 = readU32(offsetPtr(src, 16));
    const u8 nullChar = readGlobalU8(kNullCharAddr);
    if (dstBuf1 != srcBuf1) {
        callAssureTermination(offsetPtr(src, 16));
        u32 scanAddr = readU32(offsetPtr(src, 16));
        s32 len = 0;
        u8 ch = readU8(botw::guest_to_host<const u8>(scanAddr));
        if (ch != nullChar) {
            for (;;) {
                ++len;
                ++scanAddr;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ch = readU8(botw::guest_to_host<const u8>(scanAddr));
                if (ch == nullChar)
                    break;
            }
        }
        const s32 bufSize = readS32(offsetPtr(self, 24));
        if (len >= bufSize)
            len = bufSize - 1;
        botw::abi::call<void>(kFnOSBlockMove, dstBuf1, srcBuf1, static_cast<u32>(len), 0u);
        writeU8(botw::guest_to_host<u8>(dstBuf1 + static_cast<u32>(len)), nullChar);
    }

    copyBufferedSafeString(offsetPtr(self, 44), offsetPtr(src, 44), nullChar);

    writeU8(offsetPtr(self, 11), readU8(offsetPtr(src, 11)));
    botw::abi::call<void>(kFnApplyASName, self, offsetPtr(self, 16));

    for (s32 paramId = 0; paramId < 67; ++paramId) {
        const s8 dstSlotS8 = readS8(offsetPtr(self, 176 + paramId));
        const s8 srcSlotS8 = readS8(offsetPtr(src, 176 + paramId));
        if (dstSlotS8 != srcSlotS8) {
            allMatched = 0u;
            continue;
        }
        if (dstSlotS8 < 0)
            continue;

        const u32 slot = static_cast<u32>(static_cast<s32>(dstSlotS8));
        if (paramId == 21) {
            u8* dstVec = readGuestPtr(indexedPtrSlot(offsetPtr(self, 168), slot));
            if (dstVec == nullptr) {
                allMatched = 0u;
                continue;
            }
            u8* srcVec = readGuestPtr(indexedPtrSlot(offsetPtr(src, 168), slot));
            if (srcVec == nullptr) {
                allMatched = 0u;
                continue;
            }
            writeU32(offsetPtr(dstVec, 0), readU32(offsetPtr(srcVec, 0)));
            writeU32(offsetPtr(dstVec, 4), readU32(offsetPtr(srcVec, 4)));
            writeU32(offsetPtr(dstVec, 8), readU32(offsetPtr(srcVec, 8)));
        } else if (static_cast<u32>(paramId - 44) < 19u || paramId == 64) {
            u8* dstStrObj = readGuestPtr(indexedPtrSlot(offsetPtr(self, 168), slot));
            u8* srcStrObj = readGuestPtr(indexedPtrSlot(offsetPtr(src, 168), slot));
            copyBufferedSafeString(dstStrObj, srcStrObj, nullChar);
        } else if (paramId == 66) {
            u8* dstPair = readGuestPtr(indexedPtrSlot(offsetPtr(self, 168), slot));
            if (dstPair == nullptr) {
                allMatched = 0u;
                continue;
            }
            u8* srcPair = readGuestPtr(indexedPtrSlot(offsetPtr(src, 168), slot));
            if (srcPair == nullptr) {
                allMatched = 0u;
                continue;
            }
            writeU32(offsetPtr(dstPair, 0), readU32(offsetPtr(srcPair, 0)));
            writeU32(offsetPtr(dstPair, 4), readU32(offsetPtr(srcPair, 4)));
        } else {
            u8* dstSlot = indexedPtrSlot(offsetPtr(self, 168), slot);
            u8* srcSlot = indexedPtrSlot(offsetPtr(src, 168), slot);
            writeU32(dstSlot, readU32(srcSlot));
        }
    }

    const s32 dstCount =
        static_cast<s32>(botw::abi::call<u32>(kFnGetAnimGroupCount, offsetPtr(self, 148)));
    const s32 srcCount =
        static_cast<s32>(botw::abi::call<u32>(kFnGetAnimGroupCount, offsetPtr(src, 148)));
    s32 outerCount = dstCount;
    if (dstCount != srcCount) {
        allMatched = 0u;
        if (srcCount < dstCount)
            outerCount = srcCount;
    }

    if (outerCount > 0) {
        const f32 negOne = readGlobalF32(kNegOneF32Addr);
        for (s32 i = 0; i < outerCount; ++i) {
            const u32 srcArrCap = readU32(offsetPtr(src, 148));
            u8* srcArrBase = readGuestPtr(offsetPtr(src, 152));
            u8* srcGroup =
                (static_cast<u32>(i) < srcArrCap) ? offsetPtr(srcArrBase, i * 52) : srcArrBase;

            const u32 dstArrCap = readU32(offsetPtr(self, 148));
            u8* dstArrBase = readGuestPtr(offsetPtr(self, 152));
            u8* dstGroup =
                (static_cast<u32>(i) < dstArrCap) ? offsetPtr(dstArrBase, i * 52) : dstArrBase;

            const s32 srcInner = readS32(offsetPtr(srcGroup, 24));
            const s32 dstInner = readS32(offsetPtr(dstGroup, 24));
            s32 innerCount = dstInner;
            if (dstInner != srcInner) {
                allMatched = 0u;
                if (srcInner < dstInner)
                    innerCount = srcInner;
            }

            if (innerCount > 0) {
                u32 curSrcCap = static_cast<u32>(srcInner);
                for (s32 j = 0; j < innerCount; ++j) {
                    if (j > 0)
                        curSrcCap = readU32(offsetPtr(srcGroup, 24));
                    u8* srcElemBase = readGuestPtr(offsetPtr(srcGroup, 28));
                    u8* srcElem = (static_cast<u32>(j) < curSrcCap)
                                      ? offsetPtr(srcElemBase, j * 104)
                                      : srcElemBase;
                    u8* nameSafeStr = botw::abi::call<u8*>(kFnGetAnimSlotName, srcElem);
                    if (readU8(readGuestPtr(nameSafeStr)) != nullChar) {
                        botw::abi::call<void>(kFnStartAnimSlot, self, nameSafeStr,
                                              static_cast<u32>(i), static_cast<u32>(j), 1u, negOne,
                                              negOne);
                        u8* dstSlot = botw::abi::call<u8*>(
                            kFnGetAnimSlot, self, static_cast<u32>(i), static_cast<u32>(j));
                        botw::abi::call<void>(kFnCopyAnimSlot, dstSlot, srcElem);
                    }
                }
            }
        }
    }

    if (u8* sub = readGuestPtr(offsetPtr(self, 144)); sub != nullptr) {
        writeU8(offsetPtr(sub, 13), 0u);
    }

    return allMatched;
#else
    (void)self;
    (void)src;
    return 0u;
#endif
}

BOTW_EXPORT(0x0370c1b4, &initASListNodes_0370c1b4);
BOTW_EXPORT(0x0370c7d0, &initASLists_0370c7d0);
BOTW_EXPORT(0x0370f9bc, &updateASActiveEvents_0370f9bc);
BOTW_EXPORT(0x03711f78, &collectASNodesByParam_03711f78);
BOTW_EXPORT(0x037123a4, &copyASState_037123a4);

} // namespace ksys
