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

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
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

[[maybe_unused]] inline void arenaFreeToHolder(u8* sysHolder, u8* ptr, u32 size) {
    u8* const allocator = readPtr(readPtr(sysHolder) + 0x2cu);
    callVoid(readU32(readPtr(allocator) + 0x1cu), allocator, ptr, size);
}

[[maybe_unused]] inline void guardPlacementOffset(u8* basePtr, u32 offset, u32 newSize) {
    if (toGuestAddr(basePtr) + offset == 0u) {
        callPtr(kOperatorNewAddr, newSize);
    }
}

[[maybe_unused]] inline u8* initArenaBufferCommon(u8* self, u32 count, u32 elemSize) {
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    if (self == nullptr) {
        self = arenaAllocFromHolder(sysHolder, 0x14u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* base = self;
    if (base != nullptr || (base = arenaAllocFromHolder(sysHolder, 0x0cu)) != nullptr) {
        writeU32(base + 0x04u, 0u);
        writeU32(base + 0x08u, 0x80000000u);
        writeU32(base + 0x00u, 0u);
    }

    writeU32(self + 0x10u, count);
    if (count == 0u) {
        writeU32(self + 0x0cu, 0u);
        writeU32(self + 0x08u, 0x80000000u);
        writeU32(self + 0x00u, 0u);
        return self;
    }

    u8* const sysState = readPtr(sysHolder);
    const u32 alignedBytes = (((count * elemSize + 0x7fu) & 0xffffff80u) + 0x0fu) & 0xfffffff0u;
    const u32 curAddr = readU32(sysState + 0x0cu);
    const u32 nextAddr = curAddr + alignedBytes;
    if (readS32(sysState + 0x08u) < static_cast<s32>(alignedBytes) ||
        readU32(sysState + 0x10u) < nextAddr) {
        u8* const buf = callPtr(0x03f8aca4u, sysState, alignedBytes);
        writePtr(self + 0x0cu, buf);
        writePtr(self + 0x00u, buf);
        writeU32(self + 0x08u, count | 0x80000000u);
    } else {
        writeU32(sysState + 0x0cu, nextAddr);
        writeU32(self + 0x00u, curAddr);
        writeU32(self + 0x08u, count | 0x80000000u);
        writeU32(self + 0x0cu, curAddr);
    }
    return self;
}

[[maybe_unused]] inline void destroyArenaBufferCommon(u8* self, u32 deleteFlags, u32 elemSize,
                                                      bool maskCapacity) {
    if (self == nullptr) {
        return;
    }

    u8* basePtr = readPtr(self + 0x0cu);
    if (basePtr == readPtr(self + 0x00u)) {
        basePtr = readPtr(self + 0x0cu);
        writeU32(self + 0x04u, 0u);
    }

    const s32 count = readS32(self + 0x10u);
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    u8* const sysState = readPtr(sysHolder);
    const u32 alignedBytes =
        (((static_cast<u32>(count) * elemSize + 0x7fu) & 0xffffff80u) + 0x0fu) & 0xfffffff0u;
    const u32 baseAddr = toGuestAddr(basePtr);
    if (readS32(sysState + 0x08u) < static_cast<s32>(alignedBytes) ||
        baseAddr + alignedBytes != readU32(sysState + 0x0cu) ||
        readU32(sysState + 0x14u) == baseAddr) {
        callVoid(0x03f8b108u, sysState, basePtr);
    } else {
        writeU32(sysState + 0x0cu, baseAddr);
    }

    writeU32(self + 0x04u, 0u);
    const u32 capWord = readU32(self + 0x08u);
    if ((capWord & 0x80000000u) == 0u) {
        u8* const heap = guestPtr(0x105baf54u);
        const u32 freeBytes = maskCapacity ? (capWord & 0x3fffffffu) : (capWord << 2u);
        callVoid(readU32(readPtr(heap) + 0x2cu), heap, readPtr(self + 0x00u), freeBytes);
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0x80000000u);

    if ((deleteFlags & 1u) != 0u && self != nullptr) {
        arenaFreeToHolder(sysHolder, self, 0x14u);
    }
}

[[maybe_unused]] inline void initTypedArenaNodeCommon(u8* self, u32 nameArg, u32 baseVtbl,
                                                      u32 derivedVtbl, u32 arenaGuardOffset,
                                                      u32 extraGuardOffset, u32 typeId) {
    if (self == nullptr) {
        return;
    }

    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    u8* baseObj = self;
    if (baseObj != nullptr || (baseObj = arenaAllocFromHolder(sysHolder, 0x10u)) != nullptr) {
        u8* refBase = baseObj;
        if (refBase != nullptr || (refBase = callPtr(0x03f922f0u, 8u)) != nullptr) {
            writeU32(refBase, 0x103fe8a4u);
        }
        writeU32(baseObj, baseVtbl);

        botw::GuestLocal<std::array<botw::be<u32>, 2>> nameBuf{};
        (*nameBuf)[0] = nameArg;
        callVoid(0x03f9c1c4u, baseObj + 0x08u, nameBuf.ptr()->data());
        guardPlacementOffset(baseObj, 0x0cu, 4u);
        writeU32(baseObj + 0x0cu, 0u);
    }

    writeU32(self, derivedVtbl);
    if (toGuestAddr(self) + arenaGuardOffset == 0u) {
        arenaAllocFromHolder(sysHolder, 0x0cu);
    }
    if (extraGuardOffset != 0u) {
        guardPlacementOffset(self, extraGuardOffset, 4u);
    }
    writeU32(self + 0x0cu, typeId);
}

[[maybe_unused]] inline u8* createBinderWrapperCommon(u8* self, u8* descPtr, u32 derivedVtbl) {
    const u32 descVal = readU32(descPtr);
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    if (self == nullptr) {
        self = arenaAllocFromHolder(sysHolder, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> argBuf{};
    (*argBuf)[0] = descVal;
    callVoid(0x04063d34u, self, argBuf.ptr()->data());

    u8* sub = self + 0x10u;
    writeU32(self, derivedVtbl);
    if (toGuestAddr(sub) == 0u) {
        sub = arenaAllocFromHolder(sysHolder, 0x10u);
    }
    if (sub != nullptr) {
        guardPlacementOffset(sub, 0u, 2u);
        if (toGuestAddr(sub) + 0x08u == 0u) {
            callPtr(0x03f922f0u, 4u);
        }
        if (descVal != 0u) {
            callVoid(0x040651fcu, sub, readU32(sub + 0x08u));
        }
    }
    if (descVal != 0u) {
        callVoid(0x040651fcu, self + 0x10u, self);
    }
    return self;
}

[[maybe_unused]] inline void lookupAttrColorCommon(u8* outColor, u8* tableA, u8* tableB, u8* keyObj,
                                                   u32 dictOff, u32 dataOff) {
    callVoid(readU32(readPtr(keyObj + 0x04u) + 0x1cu), keyObj);
    const s32 relDict = readS32(tableA + dictOff);
    u8* const dict = (relDict != 0) ? (tableA + dictOff + relDict) : nullptr;
    const s32 idx = callS32(0x03c071b4u, dict, readU32(keyObj));
    if (idx == -1) {
        writeU32(outColor, 0xffffffffu);
        return;
    }

    const s32 relData = readS32(tableB + dataOff);
    u8* const dataBase = (relData != 0) ? (tableB + dataOff + relData) : nullptr;
    const s32 offset = idx * 4;
    callVoid(0x03a64ac4u, outColor, static_cast<s32>(readS8(dataBase + offset)),
             static_cast<s32>(readS8(dataBase + offset + 1)),
             static_cast<s32>(readS8(dataBase + offset + 2)));
}

[[maybe_unused]] inline void setResLightColorsCommon(u8* target, u8* colorA, u8* colorB) {
    auto castLightObj = [](u8* obj) -> u8* {
        if (readGuestU32(0x10490ba8u) == 0u) {
            writeGuestU32(0x10493bd0u, 0x10354434u);
            writeGuestU32(0x10490ba8u, 1u);
        }
        if (obj == nullptr) {
            return nullptr;
        }
        if (callU32(readU32(readPtr(obj + 0x18u) + 0x4cu), obj, guestPtr(0x10493bd0u)) == 0u) {
            return nullptr;
        }
        return obj;
    };

    u8* const lightA = castLightObj(readPtr(readPtr(target + 0x04u) + 0xb8u));
    writeU32(lightA + 0xb8u, readU32(colorA + 0x00u));
    writeU32(lightA + 0xbcu, readU32(colorA + 0x04u));
    writeU32(lightA + 0xc0u, readU32(colorA + 0x08u));

    u8* const lightB = castLightObj(readPtr(readPtr(target + 0x04u) + 0xb8u));
    writeU32(lightB + 0x124u, readU32(colorB + 0x00u));
    writeU32(lightB + 0x128u, readU32(colorB + 0x04u));
    writeU32(lightB + 0x12cu, readU32(colorB + 0x08u));
}

} // namespace

namespace sead {

void submitRenderPair_03baaa88(u8* self) {
    u8* const mgr = readGuestPtr(0x1047f05cu);
    u8* const target = readPtr(mgr + 0x88u);
    if (target == nullptr) {
        u8* const fallback = readPtr(mgr + 0x44u);
        botw::GuestLocal<std::array<botw::be<u32>, 4>> pair{};
        (*pair)[0] = readU32(self + 0x04u);
        (*pair)[1] = 0u;
        callVoid(0x03be6978u, fallback, pair.ptr()->data(), pair.ptr()->data() + 1);
        (*pair)[2] = readU32(self + 0x08u);
        (*pair)[3] = 1u;
        callVoid(0x03be6978u, fallback, pair.ptr()->data() + 2, pair.ptr()->data() + 3);
        return;
    }

    u8* ctx = readPtr(target + 0x14u);
    if (readGuestU32(0x1048f658u) == 0u) {
        writeGuestU32(0x1048f658u, 1u);
        writeGuestU32(0x104924e8u, 0x103c8918u);
    }
    if (ctx == nullptr || callU32(readU32(readPtr(ctx) + 0x0cu), ctx) == 0u) {
        ctx = nullptr;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> args{};
    (*args)[0] = readU32(self + 0x04u);
    const u32 vfn = readU32(readPtr(ctx) + 0x34u);
    u8* const valA = callPtr(0x03baaa50u, args.ptr()->data());
    callVoid(vfn, ctx, valA);

    (*args)[1] = readU32(self + 0x08u);
    u8* const valB = callPtr(0x03baaa50u, args.ptr()->data() + 1);
    callVoid(0x030c9710u, ctx, valB);
}

void destroyModelResource_03b3a77c(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    if (readU32(self + 0x04u) != 0u) {
        u8* const alloc = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readU32(readPtr(alloc + 0x0cu) + 0x3cu), alloc, readPtr(self + 0x04u));
        writeU32(self + 0x00u, 0u);
        writeU32(self + 0x04u, 0u);
    }
    if (readU32(self + 0x1cu) != 0u) {
        u8* const alloc = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        callVoid(readU32(readPtr(alloc + 0x0cu) + 0x3cu), alloc, readPtr(self + 0x1cu));
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x1cu, 0u);
    }
    if (readU32(self + 0x20u) != 0u) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readPtr(self + 0x20u));
        writeU32(self + 0x20u, 0u);
    }
    if (readU32(self + 0x3e4u) != 0u) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readPtr(self + 0x3e4u));
        writeU32(self + 0x3e4u, 0u);
    }
    callVoid(0x03a774c4u, self + 0x110u, 2u);
    callVoid(0x03a75b14u, self + 0xd0u, 2u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void lookupAttrColorA_03a64b64(u8* outColor, u8* tableA, u8* tableB, u8* keyObj) {
    lookupAttrColorCommon(outColor, tableA, tableB, keyObj, 0x50u, 0x30u);
}

void lookupAttrColorB_03a64c78(u8* outColor, u8* tableA, u8* tableB, u8* keyObj) {
    lookupAttrColorCommon(outColor, tableA, tableB, keyObj, 0x48u, 0x2cu);
}

s32 validateStreamTrackState_03cb03f4(u8* self, u32 trackId) {
    const s32 slot = callS32(0x03c936dcu, trackId);
    if (slot >= 0) {
        const s32 byteOff = slot * 4;
        u8* const objA = readPtr(self + byteOff + 0x3cu);
        if (objA != nullptr && readU32(self + 0x48u + byteOff) != 0u &&
            readU32(self + 0x54u + byteOff) != 0u && readU32(self + byteOff + 0x60u) != 0u &&
            readU32(self + 0x84u + byteOff) != 0u &&
            callS32(readU32(readPtr(objA + 0x28u) + 0x7cu), objA) != 0 &&
            readU32(readPtr(self + 0x48u + byteOff) + 0x38u) != 0u &&
            readU32(readPtr(self + 0x54u + byteOff) + 0x38u) != 0u &&
            readU32(readPtr(self + 0x84u + byteOff) + 0x54u) != 0u) {
            return 0;
        }
    }
    return -1;
}

void destroyLayoutArchive_03b9bc58(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    u8* const subA = readPtr(self + 0x04u);
    writeU32(self, 0x103c6d38u);
    if (subA != nullptr) {
        callVoid(readU32(readPtr(subA + 0x98u) + 0x0cu), subA, 3u);
        writeU32(self + 0x04u, 0u);
    }

    u8* const subB = readPtr(self + 0x44u);
    if (subB != nullptr) {
        callVoid(0x030bb614u, subB + 0x4d3cu, 2u);
        callVoid(0x0420cd64u, subB + 0x04u, 0x20u, 0x264u, 0x03b9c1ccu, 0u, 0u);
        callVoid(0x0308e6d0u, subB);
        writeU32(self + 0x44u, 0u);
    }

    u8* const subC = readPtr(self + 0x48u);
    if (subC != nullptr) {
        callVoid(readU32(readPtr(subC) + 0x14u), subC, 3u);
        writeU32(self + 0x48u, 0u);
    }

    callVoid(0x0420cd64u, self + 0xb0u, 2u, 0x2fcu, 0x03b9c938u, 0u, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void setupLayoutFontAndShader_03ba1c74(u8* self, u8* fallbackObj) {
    u8* const curCfg = readPtr(self + 0x08u);
    if (curCfg == nullptr || readU8(curCfg + 0x5cu) == 0u) {
        u8* const res = callPtr(0x03b9e7e0u, readPtr(self));
        u8* fontObj = readPtr(res + 0x54u);
        if (fontObj == nullptr ||
            callU32(readU32(readPtr(fontObj + 0x0cu) + 0x7cu), fontObj) < 0x1400u) {
            fontObj = fallbackObj;
        }
        callVoid(0x03ba1a04u, self, fontObj);
    }

    u8* const layout = callPtr(readU32(readPtr(self + 0x10u) + 0x24u), self);
    if (readU32(layout + 0x88u) != 0u && callS32(0x03b9cb60u, layout) != 0) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> pair{};
        (*pair)[0] = readU32(readPtr(self) + 0x08u);
        (*pair)[1] = 0x10263910u;
        u8* const shader = callPtr(0x03ba74d8u, readPtr(layout + 0x88u), pair.ptr()->data());
        if (shader != nullptr) {
            callVoid(0x03ba1bb4u, self, shader, readU32(layout + 0x84u));
            writeU32(self + 0x04u, 1u);
        }
    }
}

u8* registerLayoutAnimNode_03bc0910(u8* self, u8* namePtr, u32 arg) {
    botw::GuestLocal<std::array<botw::be<u32>, 1>> nameBuf{};
    (*nameBuf)[0] = readU32(namePtr);
    if (self == nullptr) {
        return nullptr;
    }

    u8* const item = callPtr(0x03bc37d0u, nameBuf.ptr()->data(), arg);
    if (item == nullptr) {
        return nullptr;
    }

    u8* const listNode = callPtr(0x0308e5a0u, 0x10u, arg, 4u);
    if (listNode == nullptr) {
        callVoid(readU32(readPtr(item + 0x10u) + 0x0cu), item, 3u);
        return nullptr;
    }

    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x0cu, 0x16cu);
    callVoid(0x03bbfbecu, readPtr(self + 0xf4u), item, listNode);
    return item;
}

u8* initMemStreamObj_03fa4378(u8* self, u8* buffer, s32 size, u8* clearFlagPtr) {
    const u8 clearFlag = readU8(clearFlagPtr);
    if (self == nullptr) {
        u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
        self = arenaAllocFromHolder(sysHolder, 0x1cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* refBase = self;
    if (refBase != nullptr || (refBase = callPtr(0x03f922f0u, 8u)) != nullptr) {
        writeU32(refBase + 0x00u, 0x103fe8a4u);
        writeU32(refBase + 0x04u, 0xffff0001u);
    }

    writePtr(self + 0x0cu, buffer);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x00u, 0x103ff080u);
    if (clearFlag == 0u) {
        writeS32(self + 0x14u, size);
        writeU8(self + 0x18u, 0u);
    } else {
        writeU8(self + 0x18u, 0u);
        writeS32(self + 0x14u, size - 1);
        callVoid(0x03f9a308u, buffer, 0u, static_cast<u32>(size));
    }
    return self;
}

void updateLayoutPlaybackStep_03a8ef04(u8* self, u8* stepCtx) {
    u8* const animMgr = readPtr(readPtr(self + 0x138u) + 0x04u);
    u8* const listener = readPtr(readPtr(self + 0x170u) + 0x384u);
    if (listener != nullptr) {
        botw::GuestLocal<std::array<botw::be<u32>, 2>> argsBuf{};
        (*argsBuf)[0] = toGuestAddr(animMgr + 0x398u);
        (*argsBuf)[1] = readU32(self + 0x160u);
        callVoid(readU32(readPtr(listener) + 0x0cu), listener, stepCtx, argsBuf.ptr()->data());
    }

    callVoid(0x03a85dc4u, animMgr, stepCtx, 1u);
    callVoid(0x03a8585cu, animMgr, stepCtx);

    u8* const state = readPtr(self + 0x140u);
    if (readU32(state + 0x104u) == 0u && readU32(state + 0x100u) == 0u) {
        writeU8(self + 0x16du, 1u);
        return;
    }

    const u32 nextCount = readU32(self + 0x160u) + 1u;
    writeU32(self + 0x160u, nextCount);
    if (nextCount > 5u && readU8(self + 0x16cu) != 0u) {
        callVoid(0x03a8e7f4u, self, stepCtx);
    }
}

void setLayoutTextCallbacks_03b9f7f8(u8* self, u8* cfg) {
    const u32 fn0 = readU32(cfg + 0x00u);
    writeU32(self + 0x20u, (fn0 != 0u) ? fn0 : 0x10549864u);
    writeU32(self + 0x24u, readU32(cfg + 0x04u));
    const u32 fn2 = readU32(cfg + 0x08u);
    writeU32(self + 0x28u, (fn2 != 0u) ? fn2 : 0x10549e00u);

    if (readU32(self + 0x10u) != 0u) {
        const u32 cb = readU32(readPtr(self + 0x60u) + 0x54u);
        u8* const obj = callPtr(0x03b9e7e0u, readPtr(self + 0x18u));
        u8* const sub = callPtr(0x03b9b7c0u, obj, 0u);
        callVoid(cb, self, 0u, sub, 0u);
    }
    if (readU32(self + 0x14u) != 0u) {
        const u32 cb = readU32(readPtr(self + 0x60u) + 0x54u);
        u8* const obj = callPtr(0x03b9e7e0u, readPtr(self + 0x18u));
        u8* const sub = callPtr(0x03b9b7c0u, obj, 1u);
        callVoid(cb, self, 1u, sub, 0u);
    }
}

void setResLightColorsA_039f613c(u8* unused0, u8* target, u8* unused2, u8* colorA, u8* colorB) {
    (void)unused0;
    (void)unused2;
    setResLightColorsCommon(target, colorA, colorB);
}

void setResLightColorsB_039f62e0(u8* unused0, u8* target, u8* unused2, u8* colorA, u8* colorB) {
    (void)unused0;
    (void)unused2;
    setResLightColorsCommon(target, colorA, colorB);
}

void destroyShaderUnit_04213ca4(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x4cu, 0x10418518u);
    writeU32(self + 0x1cu, 0x10418530u);
    u8* const inner = self + 0x58u;
    callVoid(readU32(readPtr(self + 0x64u) + 0x54u), inner, 0u);
    if (toGuestAddr(inner) != 0u) {
        writeU32(self + 0x70u, 0x1041842cu);
        callVoid(0x030dea80u, self + 0x13cu, 2u);
        callVoid(0x030dea80u, self + 0x108u, 2u);
        callVoid(0x030bbd6cu, inner, 0u);
    }
    if (self != nullptr) {
        writeU32(self + 0x4cu, 0x1041839cu);
        writeU32(self + 0x1cu, 0x104183b4u);
        u8* const mgr = readGuestPtr(0x1046c8f4u);
        if (mgr != nullptr) {
            callVoid(0x030b777cu, mgr, self);
        }
        callVoid(0x030a5ab4u, self + 0x10u, 0u);
    }
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

BOTW_EXPORT(0x03baaa88, &sead::submitRenderPair_03baaa88);
BOTW_EXPORT(0x03b3a77c, &sead::destroyModelResource_03b3a77c);
BOTW_EXPORT(0x03a64b64, &sead::lookupAttrColorA_03a64b64);
BOTW_EXPORT(0x03a64c78, &sead::lookupAttrColorB_03a64c78);
BOTW_EXPORT(0x03cb03f4, &sead::validateStreamTrackState_03cb03f4);
BOTW_EXPORT(0x03b9bc58, &sead::destroyLayoutArchive_03b9bc58);
BOTW_EXPORT(0x03ba1c74, &sead::setupLayoutFontAndShader_03ba1c74);
BOTW_EXPORT(0x03bc0910, &sead::registerLayoutAnimNode_03bc0910);
BOTW_EXPORT(0x03fa4378, &sead::initMemStreamObj_03fa4378);
BOTW_EXPORT(0x03a8ef04, &sead::updateLayoutPlaybackStep_03a8ef04);
BOTW_EXPORT(0x03b9f7f8, &sead::setLayoutTextCallbacks_03b9f7f8);
BOTW_EXPORT(0x039f613c, &sead::setResLightColorsA_039f613c);
BOTW_EXPORT(0x039f62e0, &sead::setResLightColorsB_039f62e0);
BOTW_EXPORT(0x04213ca4, &sead::destroyShaderUnit_04213ca4);

} // namespace sead
