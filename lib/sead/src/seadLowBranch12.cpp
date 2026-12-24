#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return readU32(guestPtr(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const void* target) {
    writeU32(ptr, toGuestAddr(target));
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void triggerGuestTrap() {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return amt < 32u ? (val << amt) : 0u;
}

[[maybe_unused]] inline u32 ppcSrw(u32 val, u32 shift) {
    const u32 amt = shift & 0x3fu;
    return amt < 32u ? (val >> amt) : 0u;
}

[[maybe_unused]] inline s32 cross2D(const u8* ptA, const u8* ptB, const u8* ptC) {
    const s32 ax = readS32(ptA + 0x08u);
    const s32 ay = readS32(ptA + 0x0cu);
    const s32 bx = readS32(ptB + 0x08u);
    const s32 by = readS32(ptB + 0x0cu);
    const s32 cx = readS32(ptC + 0x08u);
    const s32 cy = readS32(ptC + 0x0cu);
    const u32 prod1 = static_cast<u32>(by - ay) * static_cast<u32>(cx - ax);
    const u32 prod2 = static_cast<u32>(bx - ax) * static_cast<u32>(cy - ay);
    return static_cast<s32>(prod2 - prod1);
}

[[maybe_unused]] inline u32 fixedMulHi(u32 lhs, u32 rhs) {
    const bool neg = (static_cast<s32>(lhs) < 0) != (static_cast<s32>(rhs) < 0);
    const u32 absLhs = static_cast<s32>(lhs) < 0 ? static_cast<u32>(0u - lhs) : lhs;
    const u32 absRhs = static_cast<s32>(rhs) < 0 ? static_cast<u32>(0u - rhs) : rhs;
    const u64 prod = static_cast<u64>(absLhs) * static_cast<u64>(absRhs);
    const u64 signedProd = neg ? (0ull - prod) : prod;
    return static_cast<u32>(signedProd >> 32u);
}

[[maybe_unused]] inline u32 scanCStringLenMax(const u8* str, u8 terminator) {
    u32 len = 0u;
    while (readU8(str + len) != terminator) {
        ++len;
        if (static_cast<s32>(len) > 0x80000) {
            return 0u;
        }
    }
    return len;
}

[[maybe_unused]] inline u32 updateUniformChannelStateCommon(u8* self, u32 channelIdx, u32 passArg,
                                                            u8 value, u32 stride, u32 divMul,
                                                            u32 divShift, u32 dataOff,
                                                            u32 subStride, u32 flagOff) {
    u8* const countArr = readPtr(self + 0x18u);
    u8* const countPtr =
        (channelIdx < readU32(self + 0x14u)) ? (countArr + channelIdx * 4u) : countArr;
    writeU32(countPtr, 0u);

    const u32 activeCount = readU32(self + 0x10u);
    if (activeCount == 0u) {
        return 0u;
    }

    const u32 capCount = readU32(self + 0x08u);
    const u32 limitCount = (activeCount <= capCount) ? activeCount : capCount;
    u8* const basePtr = readPtr(self + 0x0cu);
    u8* const endPtr = basePtr + limitCount * stride;
    if (basePtr != endPtr) {
        const u32 subOff = channelIdx * subStride;
        u8* curPtr = basePtr;
        do {
            const u32 diff = static_cast<u32>(curPtr - basePtr);
            const u32 itemIdx =
                static_cast<u32>((static_cast<u64>(divMul) * static_cast<u64>(diff)) >> divShift);
            if (callS32(readU32(readPtr(self) + 0xa4u), self, itemIdx) != 0) {
                const u32 enabled =
                    callU32(readU32(readPtr(self) + 0x114u), self, curPtr, channelIdx, passArg);
                u8* const elemPtr = (itemIdx < readU32(self + 0x08u))
                                        ? (readPtr(self + 0x0cu) + itemIdx * stride)
                                        : readPtr(self + 0x0cu);
                u8* const flagBase = readPtr(elemPtr + dataOff + 4u);
                u8* const flagPtr =
                    (channelIdx < readU32(elemPtr + dataOff)) ? (flagBase + subOff) : flagBase;
                const u32 prevFlags = readU32(flagPtr);
                if (((enabled ^ 1u) & 0xffu) == 0u) {
                    writeU32(flagPtr, prevFlags & 0xfffffffeu);
                } else {
                    writeU32(flagPtr, prevFlags | 1u);
                }
                if (enabled != 0u) {
                    u8* const curSubBase = readPtr(curPtr + dataOff + 4u);
                    u8* const curSubPtr = (channelIdx < readU32(curPtr + dataOff))
                                              ? (curSubBase + subOff)
                                              : curSubBase;
                    writeU8(curSubPtr + flagOff + 0x1du, value);
                    const u32 valA = readU32(curSubPtr + flagOff + 0x10u);
                    const u32 valB = readU32(curSubPtr + flagOff + 0x08u);
                    const u32 valC = readU32(curSubPtr + flagOff + 0x14u);
                    const u16 stride16 = readU16(curSubPtr + flagOff + 0x20u);
                    const u32 nextVal =
                        valA + valB * static_cast<u32>(value) * static_cast<u32>(stride16) + valC;
                    writeU32(curSubPtr + flagOff, nextVal);
                    writeU32(countPtr, readU32(countPtr) + 1u);
                }
            }
            curPtr += stride;
        } while (curPtr != endPtr);
    }
    return readU32(countPtr);
}

[[maybe_unused]] inline void applyGraphicsNodeBindingsCommon(u8* self, u32 unusedArg, u32 slotIdx,
                                                             const u8* stateBlock, s32 entryIdx,
                                                             u32 subArrayOff, u32 subElemStride,
                                                             u32 slotThreshold, u32 entryStepWords,
                                                             u32 globalArrOff) {
    (void)unusedArg;
    u8* const mgr = readGuestPtr(0x1047ed58u);
    u8* tableArr = nullptr;
    if (readU32(mgr + 0x14u) > 0x70u) {
        tableArr = readPtr(readPtr(mgr + 0x1cu) + 0x1c0u);
    }
    const s32 lodIdx = callS32(readU32(readPtr(self + 0x08u) + 0x1cu), self);
    u8* const tableRoot = readPtr(tableArr);
    u32 entryCount = 0u;
    u8* entryPtr = nullptr;
    if (lodIdx < 1) {
        u8* const defNode = readPtr(tableRoot + 0x08u);
        entryCount = readU32(defNode + 0x38u);
        entryPtr = readPtr(defNode + 0x3cu);
    } else {
        u8* lodArr = readPtr(tableRoot + 0x10u);
        if (static_cast<u32>(lodIdx - 1) < readU32(tableRoot + 0x0cu)) {
            lodArr += static_cast<u32>(lodIdx) * 0xacu - 0xacu;
        }
        entryCount = readU32(lodArr + 0x38u);
        entryPtr = readPtr(lodArr + 0x3cu);
    }
    if (entryCount > slotThreshold) {
        entryPtr += entryStepWords * 4u;
    }

    const u32 bindCtx = readU32(stateBlock + 0x08u);
    const std::ptrdiff_t entryByteOff = static_cast<std::ptrdiff_t>(static_cast<s32>(
        static_cast<u32>(readS32(stateBlock + 0x0cu)) * static_cast<u32>(entryIdx)));
    u8* const bindData = readPtr(stateBlock + 0x04u) + entryByteOff;
    if (readS32(entryPtr) != -1) {
        const s32 idx1 = static_cast<s32>(readS8(entryPtr + 0x01u));
        if (idx1 != -1) {
            callVoid(0x04348588u, idx1, bindCtx, bindData);
        }
        const s32 idx0 = static_cast<s32>(readS8(entryPtr + 0x00u));
        if (idx0 != -1) {
            callVoid(0x043486d0u, idx0, bindCtx, bindData);
        }
        const s32 idx2 = static_cast<s32>(readS8(entryPtr + 0x02u));
        if (idx2 != -1) {
            callVoid(0x04348528u, idx2, bindCtx, bindData);
        }
    }

    u8* subArr = readGuestPtr(0x1047ebc0u) + subArrayOff;
    if (slotIdx < 3u) {
        subArr += slotIdx * subElemStride;
    }
    if (readU32(subArr + globalArrOff + 0x14u) != 0u) {
        callVoid(0x04347d58u, readU32(subArr + globalArrOff + 0x04u),
                 readU32(subArr + globalArrOff + 0x14u), readU32(subArr + globalArrOff + 0x00u),
                 readU32(subArr + globalArrOff + 0x08u) + readU32(subArr + globalArrOff + 0x0cu),
                 0u, 1u, 0u);
    }
}

[[maybe_unused]] inline u8* initNamedStringNodeCommon(u8* self, u8* strArg, u32 midVtblAddr,
                                                      u32 finalVtblAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writePtr(self + 0x00u, self + 0x0cu);
    writeU32(self + 0x04u, 0x10263910u);
    writeU32(self + 0x08u, 0x20u);
    writeU32(self + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, midVtblAddr);

    u8* const dstBuf = readPtr(self + 0x00u);
    callVoid(readU32(readPtr(strArg + 0x04u) + 0x1cu), strArg);
    u8* const srcBuf = readPtr(strArg + 0x00u);
    if (dstBuf != srcBuf) {
        callVoid(readU32(readPtr(strArg + 0x04u) + 0x1cu), strArg);
        const u8 terminator = readGuestU8(0x10263a00u);
        u32 copyLen = scanCStringLenMax(readPtr(strArg + 0x00u), terminator);
        const s32 maxLen = readS32(self + 0x08u);
        if (maxLen <= static_cast<s32>(copyLen)) {
            copyLen = static_cast<u32>(maxLen - 1);
        }
        callVoid(0x0434bff8u, dstBuf, srcBuf, copyLen, 0u);
        writeU8(dstBuf + copyLen, terminator);
    }
    writeU32(self + 0x04u, finalVtblAddr);
    return self;
}

[[maybe_unused]] inline void collectNodeBindingsCommon(u8* outList, s32 count, u8* resMgr, u8* heap,
                                                       u32 tablePtrAddr, u32 initFlagAddr,
                                                       u32 rttiAddr) {
    callVoid(0x0308eaccu, outList, count, heap, 4u);
    callVoid(0x0308eaccu, outList + 0x0cu, count, heap, 4u);
    const u8* const tablePtr = readGuestPtr(tablePtrAddr);
    s32 idx = 0;
    if (count > 0) {
        s32 remaining = count;
        do {
            const u32 tableIdx = static_cast<u32>(static_cast<s32>(readS16(tablePtr)));
            const u8* const entryArr = readPtr(resMgr + 0x0cu);
            u8* item = nullptr;
            const u32 entryCount = readU32(resMgr + 0x08u);
            const u16 subCount = (tableIdx < entryCount) ? readU16(entryArr + tableIdx * 4u + 2u)
                                                         : readU16(entryArr + 2u);
            if (idx < static_cast<s32>(subCount)) {
                const u16 baseIdx =
                    (tableIdx < entryCount) ? readU16(entryArr + tableIdx * 4u) : readU16(entryArr);
                const u32 elemIdx = static_cast<u32>(baseIdx) + static_cast<u32>(idx);
                if (elemIdx < readU32(resMgr + 0x10u)) {
                    item = readPtr(readPtr(resMgr + 0x14u) + elemIdx * 4u);
                }
            }
            if (readU32(initFlagAddr) == 0u) {
                writeGuestU32(initFlagAddr, 1u);
                writeGuestU32(rttiAddr, 0x10352bb0u);
            }
            if (item == nullptr ||
                callS32(readU32(readPtr(item + 0x18u) + 0x4cu), item, guestPtr(rttiAddr)) == 0) {
                item = nullptr;
            }
            callVoid(0x03a9146cu, item, 0u);
            const s32 curSize = readS32(outList);
            if (curSize < readS32(outList + 0x04u)) {
                writePtr(readPtr(outList + 0x08u) + static_cast<u32>(curSize) * 4u, item);
                writeS32(outList, curSize + 1);
            }
            --remaining;
            ++idx;
        } while (remaining != 0);
    }
}

} // namespace

namespace sead {

u32 finalizeComputeStage_03a7aa3c(u8* self) {
    u8 flags = readU8(self + 0x04u);
    callVoid(0x03a7a648u, self);

    for (s32 i = 0; i < 4; ++i) {
        u8* const slotObj = callPtr(0x03a7a528u, self, i);
        const s32 state = callS32(readU32(readPtr(slotObj + 0x10u) + 0x1cu), slotObj);
        if (state != 4) {
            u8* const inner = readPtr(self);
            const s32 curState = readS32(inner + 0x24u);
            if (curState == 4 || curState == 0) {
                writeS32(inner + 0x24u, state);
            }
        }
    }

    if ((flags & 1u) == 0u) {
        if (readU32(readPtr(self) + 0x34u) != 0u) {
            callVoid(0x030c08e0u, readGuestPtr(0x1046c92cu));
            botw::GuestLocal<std::array<u8, 0x38>> stackBuf{};
            u8* const buf = stackBuf.ptr()->data();
            u8* const pathObj = buf + 0x18u;
            u8* const handleObj = buf + 0x00u;
            u8* const copyHandle = buf + 0x0cu;

            callVoid(0x03a4d518u, pathObj);
            callVoid(0x03a4d510u, pathObj, self + 0x08u);
            u8* const resDesc = readPtr(readPtr(self) + 0x34u);
            u8* const nodeMem = callPtr(0x0308e5a0u, 0x1cu, resDesc, 4u);
            if (nodeMem == nullptr) {
                callVoid(0x03a4db98u, nullptr, 0x400u, resDesc, 0x20u, 0u);
                callVoid(0x03a4d844u, handleObj, nullptr, 0u);
            } else {
                callVoid(0x03a4d9f4u, nodeMem);
                writeU32(nodeMem + 0x18u, 0x10362738u);
                callVoid(0x03a4db98u, nodeMem, 0x400u, resDesc, 0x20u, 0u);
                callVoid(0x03a4d844u, handleObj, nodeMem, 0u);
            }
            writeU32(copyHandle + 0x00u, readU32(handleObj + 0x00u));
            writeU32(copyHandle + 0x04u, readU32(handleObj + 0x04u));
            writeU32(copyHandle + 0x08u, readU32(handleObj + 0x08u));

            callVoid(0x03a7496cu, self + 0x08u, copyHandle, 0x400u, 1u);
            callVoid(0x03a7a704u, self, pathObj);
            callVoid(0x03a74b3cu, self + 0x08u, readPtr(readPtr(self) + 0x34u));
            callVoid(0x03a4d6dcu, handleObj);
            callVoid(0x03a4d5b0u, pathObj, 2u);
            callVoid(0x030c0900u, readGuestPtr(0x1046c92cu));
            flags = static_cast<u8>(readU8(self + 0x04u) | 1u);
        } else if (readU32(self + 0x08u) != 0u) {
            callVoid(0x030c08e0u, readGuestPtr(0x1046c92cu));
            botw::GuestLocal<std::array<u8, 0x10>> pathBuf{};
            u8* const pathObj = pathBuf.ptr()->data();
            callVoid(0x03a4d518u, pathObj);
            callVoid(0x03a4d510u, pathObj, self + 0x08u);
            callVoid(0x03a748a4u, self + 0x08u);
            callVoid(0x03a7a704u, self, pathObj);
            callVoid(0x03a748fcu, self + 0x08u);
            callVoid(0x03a4d5b0u, pathObj, 2u);
            callVoid(0x030c0900u, readGuestPtr(0x1046c92cu));
            flags = static_cast<u8>(readU8(self + 0x04u) | 1u);
        } else {
            flags = static_cast<u8>(readU8(self + 0x04u) | 1u);
        }
    } else {
        writeU8(self + 0x18u, static_cast<u8>(readU8(self + 0x18u) & 0xfcu));
        flags = static_cast<u8>(readU8(self + 0x04u) | 1u);
    }

    flags = static_cast<u8>(flags & 0xf5u);
    writeU8(self + 0x04u, flags);
    if ((flags & 1u) != 0u) {
        callVoid(0x03a7a9e8u, self);
    }
    u8* const listener = readPtr(readPtr(self) + 0x20u);
    if (listener != nullptr) {
        callVoid(readU32(readPtr(listener) + 0x0cu), listener, self);
    }
    return 0u;
}

void initRenderStageBuffer_03a65814(u8* self, const u8* cfg, u8* heap) {
    writeU8(self + 0xb0u, readU8(cfg + 0x04u));

    u8* allocHeap = heap;
    if (allocHeap == nullptr) {
        allocHeap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
    }
    u8* const pairBuf = callPtr(readU32(readPtr(allocHeap + 0x0cu) + 0x34u), allocHeap, 0x10u, 4u);
    const u32 defaultVal = readGuestU32(0x10360ec4u);
    if (pairBuf != nullptr) {
        for (u32 i = 0u; i < 2u; ++i) {
            u8* const elem = pairBuf + i * 8u;
            writeU8(elem + 0x01u, 0u);
            writeU8(elem + 0x00u, 0xffu);
            writeU32(elem + 0x04u, defaultVal);
        }
        writePtr(self + 0xa8u, pairBuf);
        writeU32(self + 0xa4u, 2u);
    }

    u8* stateHeap = heap;
    if (stateHeap == nullptr) {
        stateHeap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
    }
    u8* const stateBuf =
        callPtr(readU32(readPtr(stateHeap + 0x0cu) + 0x34u), stateHeap, 0x850u, 4u);
    if (stateBuf != nullptr) {
        callVoid(0x03a75964u, stateBuf);
        callVoid(0x0420cbd8u, stateBuf + 0x40u, 6u, 0x158u, guestPtr(0x03a7732cu));
        writePtr(self + 0x138u, stateBuf);
        writeU32(self + 0x134u, 1u);
    }

    callVoid(0x03a6541cu, self, readPtr(cfg), 1u, heap);
    callVoid(0x03a837f4u, self + 0x370u, 3u, heap);
    callVoid(0x03a83d34u, self + 0x370u, 3u, 2u, 0u, 1u);
    callVoid(0x03a83d34u, self + 0x370u, 3u, 2u, 0u, 1u);
    callVoid(0x03a83d34u, self + 0x370u, 3u, 1u, 0u, 1u);
    callVoid(0x03a83958u, self + 0x370u, heap, 2u, 1u);
    callVoid(0x03a837f4u, self + 0x39cu, 1u, heap);
    callVoid(0x03a83d34u, self + 0x39cu, 6u, 7u, 0u, 1u);
    callVoid(0x03a83958u, self + 0x39cu, heap, 2u, 1u);
}

u32 updateSamplerChannelState_03afcee4(u8* self, u32 channelIdx, u32 passArg, u8 value) {
    return updateUniformChannelStateCommon(self, channelIdx, passArg, value, 0x4cu, 0x1af286bdu,
                                           35u, 0x44u, 0x30u, 0x08u);
}

u32 updateUniformChannelStateA_03af83f0(u8* self, u32 channelIdx, u32 passArg, u8 value) {
    return updateUniformChannelStateCommon(self, channelIdx, passArg, value, 0x480u, 0x38e38e39u,
                                           40u, 0x224u, 0x78u, 0x50u);
}

s32 readBitStreamValue_03ca0ea4(u8* stream, u32 numBits, u8* byteCache, u8* outValue,
                                u8* bitOffsetPtr, u8* streamCtx) {
    u32 extraBytes = 0u;
    botw::GuestLocal<std::array<u8, 0x0c>> readBuf{};
    u8* const buf = readBuf.ptr()->data();
    callVoid(0x04211a94u, buf, 2u);

    if (bitOffsetPtr == nullptr || byteCache == nullptr || outValue == nullptr ||
        streamCtx == nullptr) {
        return -0x98967c;
    }

    s32 err = 0;
    if (readU32(bitOffsetPtr) == 0u) {
        err = callS32(0x03ca0d7cu, stream, byteCache, 1u, streamCtx);
        if (err != 0) {
            return err;
        }
    }

    const u32 curBitOff = readU32(bitOffsetPtr);
    const u32 totalBits = curBitOff + numBits;
    if (totalBits > 8u) {
        extraBytes = totalBits >> 3u;
        if ((totalBits & 7u) == 0u) {
            --extraBytes;
        }
    }

    u32 lo = static_cast<u32>(readU8(byteCache)) & (~ppcSlw(0xffu, 8u - curBitOff) & 0xffu);
    u32 hi = 0u;
    writeU8(byteCache, static_cast<u8>(lo));

    if (extraBytes != 0u) {
        err = callS32(0x03ca0d7cu, stream, buf, extraBytes, streamCtx);
        if (err != 0) {
            return err;
        }
        for (u32 i = 0u; i < extraBytes; ++i) {
            hi = (lo >> 24u) | (hi << 8u);
            lo = (lo << 8u) | static_cast<u32>(readU8(buf + i));
        }
    }

    const u32 remBits = (readU32(bitOffsetPtr) + numBits) & 7u;
    if (remBits != 0u) {
        const u32 shiftR = 8u - remBits;
        const u64 combined = (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
        const u32 shifted = static_cast<u32>(combined >> shiftR);
        const u32 clearMask = ppcSlw(0xffffffffu, 64u - numBits);
        lo = shifted & ~clearMask;
    }

    writeU32(outValue, lo);
    writeU32(bitOffsetPtr, (readU32(bitOffsetPtr) + numBits) & 7u);
    if (extraBytes != 0u) {
        writeU8(byteCache, readU8(buf + extraBytes - 1u));
    }
    return 0;
}

u64 computeSampleByteOffset_03cc2b40(u8* self, u32 sampleIdx, u8* outChunkIdx) {
    u32 hi = 0u;
    u32 lo = 0u;
    if (readU32(self + 0x90u) == sampleIdx) {
        return (static_cast<u64>(readU32(self + 0x80u)) << 32u) |
               static_cast<u64>(readU32(self + 0x84u));
    }
    writeU32(self + 0x90u, 0xffffffffu);

    const s32 mode = readS32(self + 0x38u);
    if (mode == 1) {
        const u32 stride = readU32(readPtr(self + 0x58u) + 0x04u);
        const u64 total = static_cast<u64>(stride) * static_cast<u64>(sampleIdx);
        hi = static_cast<u32>(total >> 32u);
        lo = static_cast<u32>(total);
        writeU32(self + 0x80u, hi);
        writeU32(self + 0x84u, lo);
        return (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
    }

    u8* const entryTable = readPtr(self + 0x58u);
    if (mode == 0 || entryTable == nullptr) {
        return 0ull;
    }

    const s32 entryCount = readS32(self + 0x3cu);
    if (readU8(self + 0x48u) != 0u) {
        const u64 seekPos = callU64(0x03cc2adcu, self);
        const s32 targetChunk = static_cast<s32>(seekPos >> 32u);
        const s32 curChunk = readS32(self + 0x40u);
        if (targetChunk != curChunk) {
            if (outChunkIdx != nullptr) {
                writeS32(outChunkIdx, targetChunk);
                writeS32(self + 0x44u, targetChunk);
            }
            return 0xffffffffffffffffull;
        }
        const u8* const chunkOffPtr = readPtr(self + 0x68u) + static_cast<u32>(curChunk) * 8u;
        hi = readU32(chunkOffPtr + 0x00u);
        lo = readU32(chunkOffPtr + 0x04u);
        sampleIdx = static_cast<u32>(seekPos & 0xffffffffu) -
                    readU32(readPtr(self + 0x6cu) + static_cast<u32>(curChunk) * 4u);
    }

    for (s32 i = 0; i < entryCount; ++i) {
        const u32 chunkSamples = readU32(entryTable + static_cast<u32>(i) * 8u);
        const u32 chunkStride = readU32(entryTable + static_cast<u32>(i) * 8u + 4u);
        if (sampleIdx <= chunkSamples) {
            const u64 prod = static_cast<u64>(sampleIdx) * static_cast<u64>(chunkStride);
            const u32 prodLo = static_cast<u32>(prod);
            const u32 newLo = lo + prodLo;
            const u32 carry = (newLo < lo) ? 1u : 0u;
            lo = newLo;
            hi = hi + static_cast<u32>(prod >> 32u) + carry;
            break;
        }
        const u64 prod = static_cast<u64>(chunkSamples) * static_cast<u64>(chunkStride);
        const u32 prodLo = static_cast<u32>(prod);
        const u32 newLo = lo + prodLo;
        const u32 carry = (newLo < lo) ? 1u : 0u;
        lo = newLo;
        hi = hi + static_cast<u32>(prod >> 32u) + carry;
        sampleIdx -= chunkSamples;
    }

    writeU32(self + 0x84u, lo);
    writeU32(self + 0x80u, hi);
    return (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
}

s32 fixedInvSqrt_03ccbf58(u32 val, s32 expIn, u8* expOut) {
    if (val == 0u) {
        writeS32(expOut, 0);
        return 0;
    }

    s32 clz = 0;
    u32 tmp = val;
    do {
        if ((tmp & 0x80000000u) != 0u) {
            break;
        }
        ++clz;
        tmp <<= 1u;
    } while (clz < 32);

    const u32 shift = static_cast<u32>(clz - 1);
    const u32 norm = ppcSlw(val, shift);
    const u32 tblOff = (norm >> 21u) & 0x1fcu;
    const u32 expAdj = static_cast<u32>(expIn) - shift;
    const u32 slope = readGuestU32(0x103e6de0u + tblOff);
    const u32 frac = norm & 0x7fffffu;

    const u32 term = fixedMulHi(slope, frac);
    const u32 approx = (term << 1u) + readGuestU32(0x103e6be0u + tblOff);
    const u32 scale = readGuestU32(0x103e6bd8u + (expAdj & 1u) * 4u);
    const u32 result = fixedMulHi(approx, scale);

    writeS32(expOut, (static_cast<s32>(expAdj) >> 1) + static_cast<s32>(expAdj & 1u));
    return static_cast<s32>(result << 1u);
}

u8* initAnimChannelSampler_03ba09c0(u8* self, const u8* cfgDesc, u32 unusedArg, u8* resObj,
                                    u8* heap) {
    (void)unusedArg;
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x68u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x60u, 0x103c711cu);
    writePtr(self + 0x04u, self);
    writeU32(self + 0x08u, 0u);
    writePtr(self + 0x00u, self);
    writeU32(self + 0x0cu, 0xffffffffu);

    writePtr(self + 0x18u, resObj);
    writeU32(self + 0x1cu, readU32(cfgDesc + 0x04u));
    writeU32(self + 0x20u, readU32(cfgDesc + 0x08u));
    writeU32(self + 0x24u, readU32(cfgDesc + 0x0cu));
    writeU32(self + 0x28u, readU32(cfgDesc + 0x10u));
    writeU32(self + 0x2cu, readGuestU32(0x10597ec8u));
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    callVoid(0x03b9cbc8u, self + 0x3cu);
    writeU32(self + 0x4cu, 0u);
    writeU8(self + 0x50u, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x0cu, 4u);
    writeU32(self + 0x5cu, 0u);

    if (readU32(cfgDesc + 0x08u) == 0u) {
        writeU32(self + 0x20u, 0x10549864u);
    }
    if (readU32(cfgDesc + 0x10u) == 0u) {
        writeU32(self + 0x28u, 0x10549e00u);
    }
    const u32 itemCount = static_cast<u32>(readU16(readPtr(self + 0x18u) + 0x28u));
    if (itemCount != 0u) {
        writePtr(self + 0x38u, callPtr(0x0308e5b4u, itemCount << 2u, heap, 4u));
    }
    callVoid(0x03b9e554u, self + 0x3cu, readPtr(cfgDesc + 0x14u), readPtr(cfgDesc + 0x18u), heap);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    return self;
}

void dispatchTrackEventsInWindow_03baa6f8(u8* self, u8* trackArr, u32 val_2, s32 pos, u32 val_4,
                                          u8 tailFlag) {
    const u32 count = readU32(trackArr);
    if (count == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30>> eventBuf{};
    u8* const buf = eventBuf.ptr()->data();
    u8* const hitFlagPtr = buf + 0x00u;
    u8* const msgPtr = buf + 0x04u;

    for (u32 i = 0u; i < count; ++i) {
        u8* const track = callPtr(0x03bdd5b0u, trackArr, i);
        if (track == nullptr) {
            continue;
        }
        s32 hitKind = 0;
        const s32 startPos = readS32(track + 0x08u);
        const s32 dur = readS32(track + 0x0cu);
        const s32 endPos = startPos + dur;
        if (dur == 0) {
            if (callS32(0x03baa68cu, self, startPos, val_2, pos, val_4) != 0) {
                hitKind = 1;
                writeS32(hitFlagPtr, 1);
            } else {
                writeS32(hitFlagPtr, 0);
            }
        } else {
            if (callS32(0x03baa68cu, self, startPos, val_2, pos, val_4) != 0) {
                hitKind = 2;
            }
            if (readS32(self + 0x18u) < endPos &&
                callS32(0x03baa68cu, self, endPos, val_2, pos, val_4) != 0) {
                hitKind = 3;
                writeS32(hitFlagPtr, 3);
            } else {
                writeS32(hitFlagPtr, hitKind);
            }
        }

        if (readS32(hitFlagPtr) != 0) {
            writeU32(msgPtr + 0x00u, readU32(self + 0x00u));
            writeS32(msgPtr + 0x04u, hitKind);
            writeU32(msgPtr + 0x08u, readU32(track + 0x00u));
            writeU32(msgPtr + 0x0cu, callU32(0x03bdd558u, trackArr, i));
            s32 frameVal = callS32(0x03bdd588u, trackArr, i);
            if (hitKind == 3) {
                frameVal += readS32(track + 0x0cu);
            }
            writeS32(msgPtr + 0x10u, frameVal);
            writeU32(msgPtr + 0x14u, readU32(track + 0x0cu));
            writeS32(msgPtr + 0x18u, pos - startPos);
            writeU8(msgPtr + 0x1cu, tailFlag);
            callVoid(readU32(self + 0x08u), msgPtr, readPtr(self + 0x10u));
        }
    }
}

u32 resolveStreamTrackEntry_03c95cd8(u8* self, u32 trackId, const u8* mediaInfo, const u8* idList,
                                     u8* outEntry) {
    u8* const dirInfo = readPtr(readPtr(readPtr(self + 0x34u)) + 0x48u);
    if (outEntry == nullptr || idList == nullptr) {
        return 0xff676984u;
    }
    if (mediaInfo == nullptr) {
        return 0xff67698bu;
    }

    writeU32(outEntry + 0x10u, trackId);
    writeU32(outEntry + 0x14u, 0u);

    const u32 targetCodecId = readU32(mediaInfo + 0x180u);
    for (u32 i = 0u;; ++i) {
        const u32 curId = readU32(idList + i * 4u);
        if (curId == 0u) {
            break;
        }
        if (curId == targetCodecId) {
            writeU32(outEntry + 0x14u, 1u);
            break;
        }
    }

    const u8* const dirEntry = callPtr(0x03cabca0u, dirInfo, trackId, readS32(dirInfo + 0x14u) - 1);
    if (dirEntry != nullptr) {
        const u32 loA = readU32(dirEntry + 0x04u);
        const u32 loB = readU32(dirEntry + 0x0cu);
        const u32 loSum = loA + loB;
        const u32 carry = (loSum < loA) ? 1u : 0u;
        const u32 hiSum = readU32(dirEntry + 0x00u) + readU32(dirEntry + 0x08u) + carry;
        writeU32(outEntry + 0x0cu, loSum);
        writeU32(outEntry + 0x08u, hiSum);
    }

    if (readU32(mediaInfo + 0x3c8u) == 0u) {
        writeU32(outEntry + 0x14u, 0u);
    }
    if (readU32(self + 0x34u) != 0u && callS32(0x03ca2374u, readPtr(self + 0x34u), trackId) == 0) {
        writeU32(outEntry + 0x14u, 0u);
    }
    return 0u;
}

BOTW_EXPORT(0x03a7aa3c, &sead::finalizeComputeStage_03a7aa3c);
BOTW_EXPORT(0x03a65814, &sead::initRenderStageBuffer_03a65814);
BOTW_EXPORT(0x03afcee4, &sead::updateSamplerChannelState_03afcee4);
BOTW_EXPORT(0x03af83f0, &sead::updateUniformChannelStateA_03af83f0);
BOTW_EXPORT(0x03ca0ea4, &sead::readBitStreamValue_03ca0ea4);
BOTW_EXPORT(0x03cc2b40, &sead::computeSampleByteOffset_03cc2b40);
BOTW_EXPORT(0x03ccbf58, &sead::fixedInvSqrt_03ccbf58);
BOTW_EXPORT(0x03ba09c0, &sead::initAnimChannelSampler_03ba09c0);
BOTW_EXPORT(0x03baa6f8, &sead::dispatchTrackEventsInWindow_03baa6f8);
BOTW_EXPORT(0x03c95cd8, &sead::resolveStreamTrackEntry_03c95cd8);

} // namespace sead
