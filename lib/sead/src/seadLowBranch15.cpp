#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kArenaSysHolderFnAddr = 0x0434d168u;
[[maybe_unused]] constexpr u32 kArenaSysHolderArgAddr = 0x1045cc14u;
[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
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

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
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

[[maybe_unused]] inline u8* arenaAllocFromHolder(u8* sysHolder, u32 size) {
    u8* const allocator = readPtr(readPtr(sysHolder) + 0x2cu);
    return callPtr(readU32(readPtr(allocator) + 0x14u), allocator, size);
}

[[maybe_unused]] inline void guardPlacementOffset(u8* basePtr, u32 offset, u32 newSize) {
    if (toGuestAddr(basePtr) + offset == 0u) {
        callPtr(kOperatorNewAddr, newSize);
    }
}

[[maybe_unused]] inline u8* allocReferenced16Common(u32 vtblAddr, u32 ownerVal) {
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    u8* const obj = arenaAllocFromHolder(sysHolder, 0x10u);
    if (obj == nullptr) {
        return nullptr;
    }
    writeU32(obj + 0x04u, 0xffff0001u);
    writeU32(obj + 0x08u, ownerVal);
    writeU32(obj + 0x00u, vtblAddr);
    writeU16(obj + 0x0cu, 0xffffu);
    return obj;
}

[[maybe_unused]] inline void allocDualBufferPairCommon(u8* self, s32 count, u8* heap, u32 ptrOffA,
                                                       u32 countOffA, u32 ptrOffB, u32 countOffB) {
    if (count > 0) {
        u8* const targetHeap =
            (heap == nullptr) ? callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u)) : heap;
        u8* const bufA = callPtr(readU32(readPtr(targetHeap + 0x0cu) + 0x34u), targetHeap,
                                 static_cast<u32>(count) * 0x0cu, 4u);
        if (bufA != nullptr) {
            writePtr(self + ptrOffA, bufA);
            writeS32(self + countOffA, count);
        }
    }
    if (count > 0) {
        u8* const targetHeap =
            (heap == nullptr) ? callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u)) : heap;
        u8* const bufB = callPtr(readU32(readPtr(targetHeap + 0x0cu) + 0x34u), targetHeap,
                                 static_cast<u32>(count) * 0x0cu, 4u);
        if (bufB != nullptr) {
            writePtr(self + ptrOffB, bufB);
            writeS32(self + countOffB, count);
        }
    }
}

[[maybe_unused]] inline void destroyDualBufferPairCommon(u8* self, u32 deleteFlags, u32 vtblA,
                                                         u32 vtblB, u32 ptrOffA, u32 countOffA,
                                                         u32 ptrOffB, u32 countOffB) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x18u, vtblA);
    writeU32(self + 0x1cu, vtblB);
    if (readPtr(self + ptrOffA) != nullptr) {
        u8* const heapA = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readU32(readPtr(heapA + 0x0cu) + 0x3cu), heapA, readPtr(self + ptrOffA));
        writeU32(self + countOffA, 0u);
        writeU32(self + ptrOffA, 0u);
    }
    if (readPtr(self + ptrOffB) != nullptr) {
        u8* const heapB = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readU32(readPtr(heapB + 0x0cu) + 0x3cu), heapB, readPtr(self + ptrOffB));
        writeU32(self + countOffB, 0u);
        writeU32(self + ptrOffB, 0u);
    }
    callVoid(0x03a90c4cu, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

[[maybe_unused]] inline void initTrackArrayCommon(u8* self, u32 val, u32 vtbl, u32 elemCtor,
                                                  u32 countVal) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x103ee070u);
    botw::GuestLocal<std::array<u8, 4>> argBuf{};
    writeU32(argBuf.ptr()->data(), val);
    callVoid(0x03f9c1c4u, self + 0x08u, argBuf.ptr()->data());
    guardPlacementOffset(self, 0x0cu, 4u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x00u, vtbl);
    callVoid(0x0420cbd8u, self + 0x34u, 4u, 3u, elemCtor);
    writeU32(self + 0x0cu, countVal);
}

[[maybe_unused]] inline void initSimpleRefNodeCommon(u8* self, u32 vtbl, u32 placementOff,
                                                     u32 nodeVal) {
    if (self == nullptr) {
        return;
    }
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    guardPlacementOffset(self, 0x08u, 4u);
    writeU32(self + 0x00u, vtbl);
    if (toGuestAddr(self) + placementOff == 0u) {
        arenaAllocFromHolder(sysHolder, 0x0cu);
    }
    writeU32(self + 0x08u, nodeVal);
}

[[maybe_unused]] inline u8* initStateMachineNodeCommon(u8* self, u8* valPtr, u32 allocSize,
                                                       u32 vtbl, u8 stateTag) {
    const u32 val = readU32(valPtr);
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    if (self == nullptr) {
        self = arenaAllocFromHolder(sysHolder, allocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }
    botw::GuestLocal<std::array<u8, 4>> argBuf{};
    writeU32(argBuf.ptr()->data(), val);
    callVoid(0x04022194u, self, argBuf.ptr()->data());
    writeU32(self + 0x14u, 0x10405208u);
    writeU8(self + 0x08u, stateTag);
    writeU32(self + 0x00u, vtbl);
    return self;
}

[[maybe_unused]] inline u32 loadShaderResourceCommon(u8* outBasePtr, u32 index, u8* src,
                                                     u8* dstBase, u32 getCountFn, u32 getSizeAFn,
                                                     u32 getSizeBFn, u32 loadFn, u32 regOffA,
                                                     u32 regOffB) {
    if (src == nullptr || outBasePtr == nullptr || dstBase == nullptr) {
        return 0u;
    }
    const u32 count = callU32(getCountFn, src);
    if (index >= count) {
        return 0u;
    }
    const u32 sizeA = callU32(getSizeAFn, index, src);
    const u32 sizeB = callU32(getSizeBFn, index, src);
    if (sizeA == 0u || sizeB == 0u) {
        return 0u;
    }
    const u32 alignedBase = (toGuestAddr(dstBase) + 0x3fu) & 0xffffffc0u;
    const u32 alignedMid = (alignedBase + sizeA + 0xffu) & 0xffffff00u;
    if (callS32(loadFn, guestPtr(alignedBase), guestPtr(alignedMid), index, src) == 0) {
        return 0u;
    }
    u8* const basePtr = guestPtr(alignedBase);
    callVoid(0x043480c8u, 0x40u, readU32(basePtr + regOffA), readU32(basePtr + regOffB));
    writeU32(outBasePtr, alignedBase);
    return alignedMid + sizeB;
}

} // namespace

namespace sead {

void dispatchCollisionPair_040917bc(u8* self, u8* bodyA, u8* bodyB) {
    if (readU32(self + 0x8cu) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> msgBuf{};
        u8* const msg = msgBuf.ptr()->data();
        writeU8(msg + 0x00u, 0x14u);
        writePtr(msg + 0x04u, bodyA);
        writePtr(msg + 0x08u, bodyB);
        callVoid(0x040a61b0u, readPtr(self + 0x80u), msg);
        return;
    }

    u8* const filterObj = readPtr(self + 0x58u);
    if (callS32(readU32(readPtr(filterObj) + 0xbcu), filterObj, bodyA + 0x24u, bodyB + 0x24u) ==
        0) {
        return;
    }

    u8* const pairFilter = readPtr(self + 0x74u);
    const u32 status =
        callU32(readU32(readPtr(pairFilter) + 0x34u), pairFilter, bodyA + 0x10u, bodyB + 0x10u);
    if (((status >> 24u) & 0xffu) != 0u &&
        callS32(0x03ff4dfcu, bodyA + 0x10u, bodyB + 0x10u) == 0) {
        u8* const pairFilterAgain = readPtr(self + 0x74u);
        u8* const extraArg = (pairFilterAgain != nullptr) ? (pairFilterAgain + 0x08u) : nullptr;
        botw::GuestLocal<std::array<u8, 8>> pairBuf{};
        writePtr(pairBuf.ptr()->data() + 0x00u, bodyA + 0x24u);
        writePtr(pairBuf.ptr()->data() + 0x04u, bodyB + 0x24u);
        callVoid(0x042f2c34u, readPtr(self + 0x5cu), pairBuf.ptr()->data(), 1u, extraArg);
    }
}

void allocRenderMeshBuffersA_03a98f34(u8* self, s32 count, u8* heap) {
    allocDualBufferPairCommon(self, count, heap, 0x144u, 0x140u, 0x13cu, 0x138u);
}

void allocRenderMeshBuffersB_03a99d50(u8* self, s32 count, u8* heap) {
    allocDualBufferPairCommon(self, count, heap, 0x170u, 0x16cu, 0x168u, 0x164u);
}

void initTrackArrayNodeA_04223904(u8* self, u32 val) {
    initTrackArrayCommon(self, val, 0x103f1c60u, 0x04223ad8u, 0x0eu);
}

void initTrackArrayNodeB_04227444(u8* self, u32 val) {
    initTrackArrayCommon(self, val, 0x103eff60u, 0x04227618u, 0x0fu);
}

void initMeshShapeNode_04308198(u8* self, u32 val) {
    if (self == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 4>> argBuf{};
    writeU32(argBuf.ptr()->data(), val);
    callVoid(0x0405b640u, self, argBuf.ptr()->data());
    writeU32(self + 0x00u, 0x10449a44u);
    u8* sub = self + 0x10u;
    if (toGuestAddr(sub) == 0u) {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        sub = arenaAllocFromHolder(sysHolder, 0x150u);
        if (sub == nullptr) {
            return;
        }
    }
    guardPlacementOffset(sub, 0x00u, 2u);
    guardPlacementOffset(sub, 0x90u, 2u);
    guardPlacementOffset(sub, 0xa0u, 2u);
    guardPlacementOffset(sub, 0xb0u, 2u);
    guardPlacementOffset(sub, 0xc0u, 2u);
    guardPlacementOffset(sub, 0xd0u, 2u);
    guardPlacementOffset(sub, 0x140u, 2u);
}

void processStreamPacket_03c2b394(u8* self, s32 packetIdx, u32 packetArg) {
    if (packetIdx == -1) {
        return;
    }
    botw::GuestLocal<std::array<u8, 28>> metaBuf{};
    if (callS32(0x03c131e0u, readPtr(self + 0x00u), packetIdx, metaBuf.ptr()->data()) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> infoBuf{};
    u8* const info = infoBuf.ptr()->data();
    writeU8(info + 0x09u, 0u);
    writeU8(info + 0x08u, 0u);
    writeU32(info + 0x04u, 0u);
    if (callS32(0x03c13e2cu, readPtr(self + 0x00u), packetIdx, info) == 0) {
        return;
    }

    u8* const parsedObj =
        callPtr(readU32(readPtr(self + 0x208u) + 0x24u), self, readPtr(metaBuf.ptr()->data()));
    if (parsedObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> streamCtx{};
    callVoid(0x03c3445cu, streamCtx.ptr()->data());
    botw::GuestLocal<std::array<u8, 16>> decState{};
    u8* const dec = decState.ptr()->data();
    writeU8(dec + 0x0cu, 0u);
    writeU8(dec + 0x09u, 0u);
    writeU8(dec + 0x08u, 0u);
    writeU8(dec + 0x0bu, 0u);
    writeU8(dec + 0x0au, 0u);
    if (callS32(0x03c3a3ecu, streamCtx.ptr()->data(), dec, readU32(info), 0u) != 0) {
        callVoid(0x03c2b0d4u, self, readPtr(dec), packetArg);
    }
}

u8* initSolverItem_04084f14(u8* self, u32 val) {
    if (self == nullptr) {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        self = arenaAllocFromHolder(sysHolder, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0xffff0001u);
    writeU32(self + 0x0cu, val);
    writeU32(self + 0x00u, 0x1040a5b8u);
    guardPlacementOffset(self, 0x10u, 1u);
    const u32 defaultFloatBits = readGuestU32(0x1040a45cu);
    writeU32(self + 0x20u, readGuestU32(0x1040a470u));
    writeU32(self + 0x14u, defaultFloatBits);
    writeU32(self + 0x18u, defaultFloatBits);
    writeU8(self + 0x10u, 1u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x24u, readGuestU32(0x1040a474u));
    return self;
}

u8* reallocAlignedBuffer_03f8cd7c(u8* self, u8* oldBuf, u32 oldSize, u8* newSizePtr) {
    u32 alignedNew = (readU32(newSizePtr) + 0x0fu) & 0xfffffff0u;
    const u32 alignedOld = (oldSize + 0x0fu) & 0xfffffff0u;
    writeU32(newSizePtr, alignedNew);

    const u32 oldAddr = toGuestAddr(oldBuf);
    if (oldAddr + alignedOld == readU32(self + 0x0cu) &&
        oldAddr + alignedNew <= readU32(self + 0x10u)) {
        writeU32(self + 0x0cu, oldAddr + alignedNew);
        return oldBuf;
    }

    u8* const vtbl = readPtr(self);
    u8* const newBuf = callPtr(readU32(vtbl + 0x14u), self, alignedNew);
    u32 copyBytes = readU32(newSizePtr);
    if (static_cast<s32>(alignedOld) < static_cast<s32>(copyBytes)) {
        copyBytes = alignedOld;
    }
    callVoid(0x03f91d20u, newBuf, oldBuf, copyBytes);
    callVoid(readU32(readPtr(self) + 0x1cu), self, oldBuf, alignedOld);
    return newBuf;
}

f32 evaluateColliderDistance_042f3630(u8* self, u8* obj) {
    const s32 offset = static_cast<s32>(readS8(obj + 0x05u));
    u8* const subPtr = obj + offset;
    u8* const inner = readPtr(subPtr);
    if (inner != nullptr && readPtr(self + 0x14u) != subPtr) {
        u8* const validator = readPtr(self + 0x08u);
        const u32 status =
            callU32(readU32(readPtr(validator) + 0x14u), validator, readPtr(self + 0x14u), subPtr);
        if (((status >> 24u) & 0xffu) != 0u) {
            const u32 tableIdx = static_cast<u32>(readS32(self + 0x18u) * 0x23 +
                                                  static_cast<s32>(readU8(inner + 0x08u)));
            const u8 cbIdx = readU8(readPtr(self + 0x20u) + tableIdx + 0x1a0u);
            const u32 cbAddr =
                readU32(readPtr(self + 0x20u) + static_cast<u32>(cbIdx) * 0x14u + 0xb40u);
            callVoid(cbAddr, readPtr(self + 0x14u), subPtr, self + 0x20u, readPtr(self + 0x0cu),
                     readPtr(self + 0x10u));
        }
    }
    return readF32(readPtr(self + 0x0cu));
}

void destroyRenderMeshBuffersA_03a97f44(u8* self, u32 deleteFlags) {
    destroyDualBufferPairCommon(self, deleteFlags, 0x103657e4u, 0x103655ccu, 0x144u, 0x140u, 0x13cu,
                                0x138u);
}

void destroyRenderMeshBuffersB_03a980e4(u8* self, u32 deleteFlags) {
    destroyDualBufferPairCommon(self, deleteFlags, 0x10365954u, 0x1036563cu, 0x170u, 0x16cu, 0x168u,
                                0x164u);
}

void toggleLayoutRenderFlags_03b2cabc(u8* self) {
    writeS32(self + 0x9e4u, 1 - readS32(self + 0x9e4u));
    u8* nodeA = readPtr(self + 0xb8u);
    if (readGuestU32(0x10490bb0u) == 0u) {
        writeGuestU32(0x104974dcu, 0x10372e84u);
        writeGuestU32(0x10490bb0u, 1u);
    }
    if (nodeA == nullptr ||
        callPtr(readU32(readPtr(nodeA + 0x18u) + 0x4cu), nodeA, guestPtr(0x104974dcu)) == nullptr) {
        nodeA = nullptr;
    }
    writeU8(self + 0x413u, (readU32(nodeA + 0x1f0u) != 0u) ? 1u : 0u);

    u8* nodeB = readPtr(self + 0xb8u);
    if (readGuestU32(0x10490bb0u) == 0u) {
        writeGuestU32(0x104974dcu, 0x10372e84u);
        writeGuestU32(0x10490bb0u, 1u);
    }
    if (nodeB == nullptr ||
        callPtr(readU32(readPtr(nodeB + 0x18u) + 0x4cu), nodeB, guestPtr(0x104974dcu)) == nullptr) {
        nodeB = nullptr;
    }
    writeU8(self + 0x411u, (readU32(nodeB + 0x200u) == 0u) ? 1u : 0u);
}

void finalizeSceneGraphNode_03ba9838(u8* self) {
    if (readU8(self + 0x04u) == 0u) {
        return;
    }
    callVoid(0x03ba9784u, self);
    u8* const mgr = callPtr(0x03bb14f0u);
    callVoid(0x03ba8cf0u, mgr, self);
    callVoid(0x030bb668u, self + 0x48u);
    if (readPtr(self + 0x44u) != nullptr) {
        callVoid(0x0308e6d0u, readPtr(self + 0x44u));
        writeU32(self + 0x44u, 0u);
    }
    callVoid(0x030bb69cu, self + 0x48u);
    if (readPtr(self + 0x84u) != nullptr) {
        callVoid(0x0308e6d4u, readPtr(self + 0x84u));
        writeU32(self + 0x84u, 0u);
    }
    u8* const child = readPtr(self + 0x100u);
    if (child != nullptr) {
        callVoid(readU32(readPtr(child + 0x04u) + 0x1cu), child);
        u8* const childAgain = readPtr(self + 0x100u);
        u8* const inner = readPtr(child + 0x00u);
        if (childAgain != nullptr) {
            callVoid(readU32(readPtr(childAgain + 0x04u) + 0x0cu), childAgain, 3u);
        }
        writeU32(self + 0x100u, 0u);
        if (inner != nullptr) {
            callVoid(0x0308e6d4u, inner);
        }
    }
    writeU8(self + 0x04u, 0u);
}

void initDualTrackArrayNode_03cefd44(u8* self, u32 val) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x103ef840u);
    botw::GuestLocal<std::array<u8, 4>> argBuf{};
    writeU32(argBuf.ptr()->data(), val);
    callVoid(0x03f9c1c4u, self + 0x08u, argBuf.ptr()->data());
    u8* sub = self + 0x1cu;
    if (toGuestAddr(sub) == 0u) {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        sub = arenaAllocFromHolder(sysHolder, 0x1au);
        if (sub == nullptr) {
            return;
        }
    }
    callVoid(0x0420cbd8u, sub, 4u, 4u, 0x03ceff10u);
    callVoid(0x0420cbd8u, sub + 0x10u, 4u, 2u, 0x03ceff80u);
    guardPlacementOffset(sub, 0x19u, 1u);
}

void initIndexedStateNode_0406bb94(u8* self, u32 val) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x10407f98u);
    guardPlacementOffset(self, 0x1cu, 1u);
    guardPlacementOffset(self, 0x1eu, 1u);
    u8* sub = self + 0x20u;
    if (toGuestAddr(sub) != 0u) {
        writeU16(sub + 0x04u, 0u);
        writeU16(sub + 0x06u, 0x8000u);
        writeU32(sub + 0x00u, 0u);
    } else {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        sub = arenaAllocFromHolder(sysHolder, 0x08u);
        if (sub != nullptr) {
            writeU16(sub + 0x04u, 0u);
            writeU16(sub + 0x06u, 0x8000u);
            writeU32(sub + 0x00u, 0u);
        }
    }
    botw::GuestLocal<std::array<u8, 4>> argBuf{};
    writeU32(argBuf.ptr()->data(), val);
    callVoid(0x03f9c1c4u, self + 0x28u, argBuf.ptr()->data());
    writeU32(self + 0x34u, 0xfffffff0u);
}

u32 readNextStreamChunk_03c166f4(u8* self, u8* dstBuf, u32 maxBytes) {
    const s32 chunkIdx = callS32(0x03c16698u, self + 0x2d0u);
    const u32 chunkSize = callU32(0x03c166c0u, self + 0x2d0u);
    if (chunkIdx != -1 && chunkSize <= maxBytes) {
        callVoid(readU32(readPtr(self + 0x2ccu) + 0x24u), self);
        callVoid(0x03c163dcu, self + 0x314u, chunkIdx, 0u);
        const u32 bytesRead = callU32(0x03c15db8u, self + 0x314u, dstBuf, chunkSize);
        if (bytesRead == chunkSize) {
            callVoid(readU32(readPtr(self + 0x2ccu) + 0x2cu), self);
            callVoid(0x03c166e8u, self + 0x2d0u, dstBuf);
            return 1u;
        }
    }
    return 0u;
}

void prepareJpegDecompressPass_03c736e4(u8* self) {
    callVoid(0x03c75460u, self, 0u);
    if (readU32(self + 0xd0u) == 0u) {
        callVoid(0x03c82d54u, self);
        callVoid(0x03c76f1cu, self);
        callVoid(0x03c76604u, self, 0u);
    }
    callVoid(0x03c8347cu, self);
    if (readU32(self + 0xd4u) == 0u) {
        callVoid(0x03c860a8u, self);
    } else {
        callVoid(0x03c81f74u, self);
    }
    const s32 numComps = readS32(self + 0xc8u);
    u32 quantFlag = 1u;
    if (numComps < 2 && readU32(self + 0xd8u) == 0u) {
        quantFlag = 0u;
    }
    callVoid(0x03c827f8u, self, quantFlag);
    callVoid(0x03c73944u, self, 0u);
    callVoid(0x03c74850u, self);
    callVoid(readU32(readPtr(self + 0x04u) + 0x18u), self);
    callVoid(readU32(readPtr(self + 0x194u)), self);
}

u8* createGpuRingBuffer_03a53904(u32 size, u32 align, u32 minSize, u32 unused3, u32 floorSize,
                                 u32 maxSlots, u32 ringFlags, u8* allocatorWrap) {
    (void)unused3;
    if (size < floorSize) {
        size = floorSize;
    }
    u32 slotCount = 1u;
    if (0x1ffu < size - minSize) {
        slotCount = size >> 9u;
        if (maxSlots < slotCount) {
            slotCount = maxSlots;
        }
    }
    const u32 hdrSize = callU32(0x030aa888u, slotCount);
    u8* const allocObj = readPtr(allocatorWrap + 0x04u);
    const u32 allocFn = readU32(readPtr(allocObj + 0x0cu) + 0x34u);
    u8* const hdrBuf = callPtr(allocFn, allocObj, hdrSize + 0x1cu, 4u);
    if (hdrBuf == nullptr) {
        return nullptr;
    }
    u8* const allocObj2 = readPtr(allocatorWrap + 0x04u);
    u8* const dataBuf =
        callPtr(readU32(readPtr(allocObj2 + 0x0cu) + 0x34u), allocObj2, size, align);
    if (dataBuf == nullptr) {
        return nullptr;
    }
    return callPtr(0x03a53840u, hdrBuf, dataBuf, minSize, size, ringFlags, hdrBuf + 0x1cu, hdrSize,
                   allocatorWrap);
}

void setCaptureModeLabel_03b4b3ac(u8* self, u32 mode, u32 flagVal) {
    writeU32(self + 0x10u, flagVal);
    writeU32(self + 0x0cu, mode);

    u32 labelAddr = 0u;
    if (mode < 2u) {
        if (mode == 0u) {
            labelAddr = 0x103a401cu;
        } else if (mode == 1u) {
            labelAddr = 0x103a4028u;
        }
    } else if (mode < 3u) {
        labelAddr = 0x103a4038u;
    } else if (mode == 3u) {
        labelAddr = 0x103a4048u;
    } else if (mode == 4u) {
        labelAddr = 0x103a4054u;
    } else {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> safeStr{};
    writeU32(safeStr.ptr()->data() + 0x00u, labelAddr);
    writeU32(safeStr.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030b0cb8u, self, safeStr.ptr()->data());
}

void handleLayoutFocusChange_03a2e79c(u8* self, const u8* idxPtr) {
    botw::GuestLocal<std::array<u8, 8>> localState{};
    const u32 slotIdx = readU32(idxPtr);
    writeU32(localState.ptr()->data() + 0x00u, slotIdx);

    u8* const rootPanel = readPtr(self + 0x24u);
    u8* entryPtr = rootPanel + 0x10u;
    if (slotIdx < 4u) {
        entryPtr = entryPtr + slotIdx * 4u;
    }
    u8* target = readPtr(entryPtr);
    if (target == nullptr) {
        target = callPtr(0x03a2e3a8u, self, localState.ptr()->data());
        if (target != nullptr) {
            writeU8(readPtr(target + 0x0cu) + 0x9eu, 1u);
            callVoid(0x03a2de18u, self, target);
        }
    } else if (target != rootPanel) {
        u8* const vtbl = readPtr(target + 0x20u);
        const u32 focusToken = callU32(0x03a3e7f0u, readPtr(readPtr(self + 0x0cu) + 0x4cu));
        u8* const tokenBuf = localState.ptr()->data() + 0x04u;
        writeU32(tokenBuf, focusToken);
        if (callS32(readU32(vtbl + 0x2cu), target, tokenBuf) != 0) {
            writeU8(readPtr(target + 0x0cu) + 0x9eu, 1u);
            callVoid(0x03a2de18u, self, target);
        }
    }
}

u32 attachLayoutSubNode_03b2fdc4(u8* self, u32 nodeKey) {
    u8* node = readPtr(self + 0xb8u);
    if (readGuestU32(0x10490bb8u) == 0u) {
        writeGuestU32(0x10490bb8u, 1u);
        writeGuestU32(0x10497600u, 0x10372edcu);
    }
    if (node == nullptr || callPtr(readU32(readPtr(node + 0x18u) + 0x4cu), node) == nullptr) {
        node = nullptr;
    }
    const u32 groupId = callU32(0x03b29c9cu, self);
    u8* const found = callPtr(0x03b36988u, readPtr(self + 0x94cu), groupId, nodeKey);
    if (found == nullptr || node == nullptr) {
        return 0u;
    }
    callVoid(0x03b29d40u, node, found);
    return 1u;
}

u8* initNullCollidable_0401c2c0(u8* self) {
    if (self == nullptr) {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        self = arenaAllocFromHolder(sysHolder, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0xffff0001u);
    writeU32(self + 0x00u, 0x10402238u);
    writeU32(self + 0x0cu, 0x104022b0u);
    writeU32(self + 0x14u, 0x104022f0u);
    writeU32(self + 0x10u, 0x104022d8u);
    writeU32(self + 0x08u, 0x10402298u);
    guardPlacementOffset(self, 0x20u, 4u);
    writeU32(self + 0x20u, 0u);
    return self;
}

void resetPanePlayback_03b83fe8(u8* self) {
    callVoid(0x03b83e8cu, self);
    u8* const resObj = readPtr(self + 0x08u);
    if (((readU32(resObj) >> 2u) & 1u) == 0u) {
        botw::GuestLocal<std::array<u8, 4>> argBuf{};
        writeU32(argBuf.ptr()->data(), readU32(resObj + 0x138u));
        callVoid(0x03b82188u, self, resObj + 0x54u, argBuf.ptr()->data());
    }
    if (callS32(readU32(readPtr(self + 0x24u) + 0x1cu), self) != 0) {
        u8* const child = readPtr(self + 0x34u);
        if (callS32(readU32(readPtr(self + 0x24u) + 0x1cu), self) != 0 &&
            readU32(child + 0x110u) != 0u && readU8(child + 0x04u) != 0u) {
            writeU8(child + 0x01u, 0u);
            callVoid(0x03b59e38u, child, readU8(readGuestPtr(0x1047f018u) + 0x1e30u));
        }
        writeU32(self + 0x34u, 0u);
        writeU32(self + 0x38u, 0xffffffffu);
    }
    writeU32(self + 0x14u, 5u);
}

u32 queryVoiceInterface_03c97854(u8* self, u32 slotKind, s32 ifaceMode, u8* outPtr) {
    if (outPtr == nullptr) {
        return 0xff676984u;
    }
    if (slotKind != 0u) {
        u8* target = nullptr;
        if (slotKind == 1u) {
            target = readPtr(self + 0x00u);
        } else if (slotKind < 3u) {
            target = readPtr(self + 0x04u);
        } else if (slotKind == 3u) {
            target = readPtr(self + 0x08u);
        } else {
            return 0x40u;
        }
        if (target != nullptr) {
            const u32 vfn = (ifaceMode == 4) ? readU32(readPtr(target + 0x18u) + 0x44u)
                                             : readU32(readPtr(target + 0x18u) + 0x1cu);
            u8* const iface = callPtr(vfn, target);
            if (iface != nullptr) {
                writePtr(outPtr, iface);
                return 0u;
            }
        }
    }
    return 0x40u;
}

BOTW_EXPORT(0x040917bc, &sead::dispatchCollisionPair_040917bc);
BOTW_EXPORT(0x03a98f34, &sead::allocRenderMeshBuffersA_03a98f34);
BOTW_EXPORT(0x03a99d50, &sead::allocRenderMeshBuffersB_03a99d50);
BOTW_EXPORT(0x04223904, &sead::initTrackArrayNodeA_04223904);
BOTW_EXPORT(0x04227444, &sead::initTrackArrayNodeB_04227444);
BOTW_EXPORT(0x04308198, &sead::initMeshShapeNode_04308198);
BOTW_EXPORT(0x03c2b394, &sead::processStreamPacket_03c2b394);
BOTW_EXPORT(0x04084f14, &sead::initSolverItem_04084f14);
BOTW_EXPORT(0x03f8cd7c, &sead::reallocAlignedBuffer_03f8cd7c);
BOTW_EXPORT(0x042f3630, &sead::evaluateColliderDistance_042f3630);
BOTW_EXPORT(0x03a97f44, &sead::destroyRenderMeshBuffersA_03a97f44);
BOTW_EXPORT(0x03a980e4, &sead::destroyRenderMeshBuffersB_03a980e4);
BOTW_EXPORT(0x03b2cabc, &sead::toggleLayoutRenderFlags_03b2cabc);
BOTW_EXPORT(0x03ba9838, &sead::finalizeSceneGraphNode_03ba9838);
BOTW_EXPORT(0x03cefd44, &sead::initDualTrackArrayNode_03cefd44);
BOTW_EXPORT(0x0406bb94, &sead::initIndexedStateNode_0406bb94);
BOTW_EXPORT(0x03c166f4, &sead::readNextStreamChunk_03c166f4);
BOTW_EXPORT(0x03c736e4, &sead::prepareJpegDecompressPass_03c736e4);
BOTW_EXPORT(0x03a53904, &sead::createGpuRingBuffer_03a53904);
BOTW_EXPORT(0x03b4b3ac, &sead::setCaptureModeLabel_03b4b3ac);
BOTW_EXPORT(0x03a2e79c, &sead::handleLayoutFocusChange_03a2e79c);
BOTW_EXPORT(0x03b2fdc4, &sead::attachLayoutSubNode_03b2fdc4);
BOTW_EXPORT(0x0401c2c0, &sead::initNullCollidable_0401c2c0);
BOTW_EXPORT(0x03b83fe8, &sead::resetPanePlayback_03b83fe8);
BOTW_EXPORT(0x03c97854, &sead::queryVoiceInterface_03c97854);

} // namespace sead
