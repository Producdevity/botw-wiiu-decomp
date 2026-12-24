#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s8 readGuestS8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<s8>(addr);
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<s32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s8 readS8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const s8*>(ptr);
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(ptr));
#else
    (void)ptr;
    return 0ull;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, guestAddrOf(val)); }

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

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline u8* memberSlotOrAlloc(u8* base, u32 offset, u32 size) {
    if (guestAddrOf(base) + offset != 0u) {
        return base + offset;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline void initNullSafeString(u8* base, u32 offset) {
    u8* const slot = memberSlotOrAlloc(base, offset, 8u);
    if (slot != nullptr) {
        writeU32(slot + 0x00u, kNullCharAddr);
        writeU32(slot + 0x04u, kSafeStringVtblAddr);
    }
}

[[maybe_unused]] inline void initBufferedSafeStringSlot(u8* base, u32 offset, u32 allocSize,
                                                        u32 capacity, u32 innerVtbl,
                                                        u32 outerVtbl) {
    u8* const outer = memberSlotOrAlloc(base, offset, allocSize);
    if (outer != nullptr) {
        u8* const inner = memberSlotOrAlloc(outer, 0u, allocSize);
        if (inner != nullptr) {
            u8* const strBase = memberSlotOrAlloc(inner, 0u, 0x0cu);
            if (strBase != nullptr) {
                u8* const safeStr = memberSlotOrAlloc(strBase, 0u, 8u);
                if (safeStr != nullptr) {
                    writePtr(safeStr + 0x00u, inner + 0x0cu);
                    writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
                }
                writeU32(strBase + 0x08u, capacity);
                writeU32(strBase + 0x04u, kBufferedSafeStringVtblAddr);
                callVoid(0x030b0fbcu, strBase);
            }
            writeU32(inner + 0x04u, innerVtbl);
            writeU8(readPtr(inner + 0x00u), readGuestU8(kNullCharAddr));
        }
        writeU32(outer + 0x04u, outerVtbl);
    }
}

[[maybe_unused]] inline u8* resolveActorHandle(u8* actorHandle, const u8* actorLink, u32 rttiAddr,
                                               u8** outLock) {
    u8* result = nullptr;
    if (readS32(actorLink + 0x04u) == -1) {
        result = callPtr(0x031f9dc0u, actorHandle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readU32(actorLink + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readU32(actorLink + 0x00u), readU32(actorLink + 0x04u),
                            readU8(actorLink + 0x08u));
        if (actor != nullptr) {
            if (readGuestS32(0x10485cd8u) == 0) {
                writeGuestS32(0x10485cd8u, 1);
                writeGuestU32(0x10485cdcu, rttiAddr);
            }
            if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
            result = callPtr(0x031f9dc0u, actorHandle, actor);
        }
        if (lock != nullptr) {
            *outLock = lock;
        }
    }
    return result;
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

} // namespace

namespace uking::ui {

u8* initScreenControl_02c47244(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x230u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x101c577cu);
    writeU32(self + 0x04u, 0x101c587cu);

    u8* const subCtrl = memberSlotOrAlloc(self, 0x08u, 0x6cu);
    if (subCtrl != nullptr) {
        callVoid(0x037d6bf8u, subCtrl);
        writeU32(subCtrl + 0x08u, 0x101c4e40u);
        u8* const holder = memberSlotOrAlloc(subCtrl, 0x0cu, 0x40u);
        if (holder != nullptr) {
            u8* const outerTask = memberSlotOrAlloc(holder, 0u, 0x40u);
            if (outerTask != nullptr) {
                u8* const innerTask = memberSlotOrAlloc(outerTask, 0u, 0x2cu);
                if (innerTask != nullptr) {
                    writeU32(innerTask + 0x00u, 0x101c5074u);
                    u8* const cbNode = memberSlotOrAlloc(innerTask, 0x04u, 0x14u);
                    if (cbNode != nullptr) {
                        writeU32(cbNode + 0x00u, 0x101c4ee0u);
                        u8* const delegate = memberSlotOrAlloc(cbNode, 0x04u, 0x10u);
                        if (delegate != nullptr) {
                            writePtr(delegate + 0x04u, self);
                            writeU32(delegate + 0x0cu, 0u);
                            writeU32(delegate + 0x00u, 0x101c5024u);
                            writeU32(delegate + 0x08u, 0u);
                        }
                    }
                    callVoid(0x03625d84u, innerTask + 0x18u, innerTask + 0x04u,
                             guestPtr(0x1055890cu));
                }
                writeU32(outerTask + 0x00u, 0x101c50e4u);
                callVoid(0x03625ca4u, outerTask + 0x2cu);
                writeU32(outerTask + 0x00u, 0x101c5154u);
                writeU32(outerTask + 0x2cu, 0x101c4f00u);
            }
            writeU32(holder + 0x00u, 0x101c51d4u);
            writeU32(holder + 0x2cu, 0x101c4f30u);
        }
        callVoid(0x03626504u, subCtrl + 0x4cu, subCtrl + 0x38u);
        u8* const targetObj = callPtr(0x037d6cd4u, subCtrl);
        vcallAt<void>(targetObj, 0x00u, 0x24u, subCtrl + 0x4cu);
        writeU32(subCtrl + 0x04u, callU32(0x03625d64u, subCtrl + 0x4cu));
    }

    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x78u, 0u);
    u8* const animCtrl = memberSlotOrAlloc(self, 0x7cu, 0x60u);
    if (animCtrl != nullptr) {
        callVoid(0x037d3c28u, animCtrl);
        writeU32(animCtrl + 0x14u, 0x101c4ed0u);
        callVoid(0x037d3d78u, animCtrl, 1u, animCtrl + 0x18u);
    }

    writeU32(self + 0xdcu, 0u);
    u8* const pairSlot = memberSlotOrAlloc(self, 0xe0u, 0x08u);
    if (pairSlot != nullptr) {
        writeU32(pairSlot + 0x04u, 0u);
        writeU32(pairSlot + 0x00u, 0u);
    }

    writeU32(self + 0xecu, 0u);
    writeU32(self + 0xe8u, 0u);
    initBufferedSafeStringSlot(self, 0xf0u, 0x2cu, 0x20u, 0x101c4d40u, 0x101c4d70u);

    writeU8(self + 0x121u, 0u);
    writeU32(self + 0x11cu, 0u);
    writeU8(self + 0x120u, 0xffu);

    botw::GuestLocal<GuestSafeString> str;
    str.ptr()->cstr = 0x101c5740u;
    str.ptr()->vtable = kSafeStringVtblAddr;
    callVoid(0x0362291cu, self + 0x128u, str.ptr(), 2u);

    writeU32(self + 0x220u, 0x101c4da8u);
    callVoid(0x02db0318u, self + 0x224u);
    return self;
}

void recordMapTrailPoint_03065878(f32 posX, f32 posZ, u8* tracker, u32 flags) {
    u8* const mgr = readGuestPtr(0x1046cd60u);
    if ((readU32(mgr + 0x78u) >> 8u) <= 1u) {
        return;
    }

    const u32 count = readU32(tracker + 0x18u);
    const f32 zero = readGuestF32(0x1025b5c8u);
    if (static_cast<s32>(count) > 0) {
        const s32 prevIdx = static_cast<s32>(count) - 1;
        f32 prevX = zero;
        f32 prevZ = zero;
        if (prevIdx >= 0) {
            const s32 limit = (readU8(tracker + 0xa1u) != 0u) ? static_cast<s32>(count + 1u)
                                                              : static_cast<s32>(count);
            if (prevIdx < limit) {
                u8* pointsPtr = readPtr(tracker + 0x0cu);
                if (static_cast<u32>(prevIdx) < readU32(tracker + 0x08u)) {
                    pointsPtr += static_cast<u32>(prevIdx) * 4u;
                }
                const u32 packed = readU32(pointsPtr);
                s32 rawX = static_cast<s32>((packed >> 13u) & 0x1fffu);
                s32 rawZ = static_cast<s32>(packed & 0xfffu);
                if ((packed & 0x04000000u) != 0u) {
                    rawX = -rawX;
                }
                if ((packed & 0x1000u) != 0u) {
                    rawZ = -rawZ;
                }
                prevX = static_cast<f32>(rawX);
                prevZ = static_cast<f32>(rawZ);
            }
        }
        if (ppcFctiwz(posX) == ppcFctiwz(prevX) && ppcFctiwz(posZ) == ppcFctiwz(prevZ)) {
            return;
        }
    }

    const s32 ix = ppcFctiwz(posX);
    const s32 iz = ppcFctiwz(posZ);
    if ((ix == 0 && iz == 0) || (ix == -96 && iz == 320)) {
        return;
    }

    const u32 ux = static_cast<u32>(ix);
    const u32 uz = static_cast<u32>(iz);
    const u32 sx = static_cast<u32>(ix >> 31);
    const u32 sz = static_cast<u32>(iz >> 31);
    u32 absX = ((ux ^ sx) - sx) & 0x1fffu;
    u32 absZ = ((uz ^ sz) - sz) & 0xfffu;
    if (static_cast<f64>(posX) < static_cast<f64>(zero)) {
        absX |= 0x2000u;
    }
    if (static_cast<f64>(posZ) < static_cast<f64>(zero)) {
        absZ |= 0x1000u;
    }

    const u32 cell = static_cast<u32>(((ix + 5000) / 150) * 54 + ((iz + 4000) / 150));
    u32 encoded = (absX << 13u) | absZ;
    if ((flags & 0xdfffffffu) != 0u) {
        encoded |= 0x08000000u;
    }

    if ((cell & 0xf000u) == 0u) {
        const u32 cellMask = cell & 0xffffu;
        encoded |= (cell << 28u);
        const u8 cellHi = static_cast<u8>(static_cast<s32>(cellMask) >> 4);
        if (count < 0x38400u) {
            u8* cellBytes = readPtr(tracker + 0x14u);
            if (count < readU32(tracker + 0x10u)) {
                cellBytes += count;
            }
            writeU8(cellBytes, cellHi);

            const u32 curCount = readU32(tracker + 0x18u);
            u8* pointSlots = readPtr(tracker + 0x0cu);
            if (curCount < readU32(tracker + 0x08u)) {
                pointSlots += curCount * 4u;
            }
            writeU32(pointSlots, encoded);
            if (readU8(tracker + 0xa1u) == 0u) {
                writeU8(tracker + 0xa1u, 1u);
            }
        } else {
            u8* const nextTracker = callPtr(0x03065460u, tracker);
            const u32 nextCount = readU32(nextTracker + 0x18u);
            u8* nextCellBytes = readPtr(nextTracker + 0x14u);
            if (nextCount < readU32(nextTracker + 0x10u)) {
                nextCellBytes += nextCount;
            }
            writeU8(nextCellBytes, cellHi);

            const u32 curNextCount = readU32(nextTracker + 0x18u);
            writeU32(nextTracker + 0x18u, curNextCount + 1u);
            u8* nextPointSlots = readPtr(nextTracker + 0x0cu);
            if (curNextCount < readU32(nextTracker + 0x08u)) {
                nextPointSlots += curNextCount * 4u;
            }
            writeU32(nextPointSlots, encoded);
            if (readU8(nextTracker + 0xa1u) != 0u) {
                writeU8(nextTracker + 0xa1u, 0u);
            }
        }
    }
}

u8* initUiLoggerContext_030b78ec(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const listA = memberSlotOrAlloc(self, 0x10u, 0x0cu);
    if (listA != nullptr) {
        writePtr(listA + 0x04u, listA);
        writeU32(listA + 0x08u, 0u);
        writePtr(listA + 0x00u, listA);
    }
    u8* const listB = memberSlotOrAlloc(self, 0x1cu, 0x0cu);
    if (listB != nullptr) {
        writePtr(listB + 0x04u, listB);
        writeU32(listB + 0x08u, 0u);
        writePtr(listB + 0x00u, listB);
    }
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x28u, 0u);

    if (readGuestU32(0x1046c8b0u) == 0u) {
        return self;
    }

    const u32 heapPtr = callU32(0x030a9eb8u, readGuestPtr(0x1046c8b0u), self);
    u8* const buf = callPtr(0x0308e5a0u, 0x50u, heapPtr, 4u);
    if (buf == nullptr) {
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x2cu, 0u);
    } else {
        u8* const inner = memberSlotOrAlloc(buf, 0u, 0x50u);
        if (inner != nullptr) {
            u8* const node = memberSlotOrAlloc(inner, 0u, 0x10u);
            if (node != nullptr) {
                writeU32(node + 0x04u, 0u);
                writePtr(node + 0x08u, inner);
                writeU32(node + 0x00u, 0u);
                writeU32(node + 0x0cu, 0u);
            }
            callVoid(0x030a594cu, inner + 0x10u);
            writeU32(inner + 0x4cu, 0x1027a5dcu);
            writeU32(inner + 0x1cu, 0x1027a614u);

            u8* const strSlot = memberSlotOrAlloc(inner, 0x20u, 0x2cu);
            if (strSlot != nullptr) {
                initBufferedSafeStringSlot(strSlot, 0u, 0x2cu, 0x20u, 0x1027a684u, 0x1027a6b4u);
            }
            writeU32(buf + 0x4cu, 0x1027a624u);
            writeU32(buf + 0x1cu, 0x1027a664u);
        }
        writeU32(buf + 0x4cu, 0x1027a6fcu);
        writeU32(buf + 0x1cu, 0x1027a73cu);
        writePtr(self + 0x2cu, buf);
        writePtr(self + 0x28u, buf);
    }

    botw::GuestLocal<GuestSafeString> label;
    label.ptr()->cstr = 0x1027a75cu;
    label.ptr()->vtable = kSafeStringVtblAddr;
    callVoid(0x030b77d4u, self, readPtr(self + 0x2cu), label.ptr());
    return self;
}

void switchSubScreenTabState_02ff409c(u8* self, u32 prevTab, u32 nextTab) {
    if (prevTab == nextTab) {
        return;
    }

    u8* const root = readGuestPtr(0x1047e650u);
    u8* tabPtrSlot = readPtr(root + 0x18u);
    if (readU32(root + 0x14u) > 0x2fu) {
        tabPtrSlot += 0x2fu * 4u;
    }
    u8* tabCtrl = readPtr(tabPtrSlot);
    if (readGuestS32(0x1049175cu) == 0) {
        writeGuestS32(0x1049175cu, 1);
        writeGuestU32(0x10491760u, 0x1024ac64u);
    }
    if (tabCtrl == nullptr || vcallAt<s32>(tabCtrl, 0x0cu, 0x14u, guestPtr(0x10491760u)) == 0) {
        tabCtrl = nullptr;
    }

    if (prevTab == 1u) {
        callVoid(0x02fed884u, self, 1u, 0u);
        if (nextTab == 1u) {
            callVoid(0x02fed884u, self, 1u, 1u);
            if (tabCtrl != nullptr) {
                callVoid(0x02fe4170u, tabCtrl, 1u);
            }
            if (readU32(self + 0x1eccu) != 0u) {
                callVoid(0x02f16fb8u, readPtr(self + 0x1eccu));
            }
        } else if (nextTab == 2u) {
            callVoid(0x02fed884u, self, 0u, 1u);
            if (tabCtrl != nullptr) {
                if (readU32(self + 0x1ed0u) == 0u) {
                    writeU32(self + 0x1ed4u, 3u);
                    callVoid(0x02fe40f8u, tabCtrl, 3u, 1u);
                } else {
                    const u32 subState = readU32(readPtr(self + 0x1ed0u) + 0xc8u);
                    writeU32(self + 0x1ed4u, subState);
                    callVoid(0x02fe40f8u, tabCtrl, subState, 1u);
                }
            }
            if (readU32(self + 0x1ed0u) != 0u) {
                callVoid(0x02f16724u, readPtr(self + 0x1ed0u));
            }
        } else {
            if (tabCtrl != nullptr) {
                callVoid(0x02fe3ea4u, tabCtrl, readU32(self + 0x1db8u), 1u);
            }
            if (callS32(0x030806a4u) != 0) {
                callVoid(0x02fed884u, self, 0u, 1u);
            }
        }
    } else {
        if (prevTab == 2u) {
            callVoid(0x02fed884u, self, 0u, 0u);
            if (readU32(self + 0x1ed0u) != 0u) {
                callVoid(0x02f143b8u, readPtr(self + 0x1ed0u));
            }
        } else if (callS32(0x030806a4u) != 0) {
            callVoid(0x02fed884u, self, 0u, 0u);
        }

        if (nextTab == 1u) {
            callVoid(0x02fed884u, self, 1u, 1u);
            if (tabCtrl != nullptr) {
                callVoid(0x02fe4170u, tabCtrl, 1u);
            }
            if (readU32(self + 0x1eccu) != 0u) {
                callVoid(0x02f16fb8u, readPtr(self + 0x1eccu));
            }
        } else if (nextTab == 2u) {
            callVoid(0x02fed884u, self, 0u, 1u);
            if (tabCtrl != nullptr) {
                if (readU32(self + 0x1ed0u) == 0u) {
                    writeU32(self + 0x1ed4u, 3u);
                    callVoid(0x02fe40f8u, tabCtrl, 3u, 1u);
                } else {
                    const u32 subState = readU32(readPtr(self + 0x1ed0u) + 0xc8u);
                    writeU32(self + 0x1ed4u, subState);
                    callVoid(0x02fe40f8u, tabCtrl, subState, 1u);
                }
            }
            if (readU32(self + 0x1ed0u) != 0u) {
                callVoid(0x02f16724u, readPtr(self + 0x1ed0u));
            }
        } else {
            if (tabCtrl != nullptr) {
                callVoid(0x02fe3ea4u, tabCtrl, readU32(self + 0x1db8u), 1u);
            }
            if (callS32(0x030806a4u) != 0) {
                callVoid(0x02fed884u, self, 0u, 1u);
            }
        }
    }

    writeU32(self + 0x1dd8u, nextTab);
    if (tabCtrl != nullptr) {
        callVoid(0x02fe3c4cu, tabCtrl, prevTab, nextTab);
    }

    u8* focusTarget = self + 0x1e48u;
    if (nextTab < 3u) {
        focusTarget += nextTab * 0x28u;
    }
    callVoid(0x02e72d70u, focusTarget, 0u);
}

void setupUiSceneActors_02e2c5f0(u8* self, u8* heap) {
    botw::GuestLocal<std::array<u8, 0x154>> locals;
    u8* const flagBuf = locals.ptr()->data();
    u8* const nameA = locals.ptr()->data() + 0x10u;
    u8* const nameB = locals.ptr()->data() + 0x18u;
    u8* const rotVec = locals.ptr()->data() + 0x04u;
    u8* const mtx43 = locals.ptr()->data() + 0x20u;
    u8* const mtx33 = locals.ptr()->data() + 0x50u;
    u8* const infoStruct = locals.ptr()->data() + 0x80u;
    u8* const infoEntries = infoStruct + 0x04u;

    callVoid(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x102131fcu), heap, nullptr, 1u, 0u);

    u8* const primaryActor = readPtr(self + 0x28u);
    if (primaryActor != nullptr) {
        callVoid(0x03985468u, readPtr(primaryActor + 0x330u), readPtr(self + 0x54u));
        writeF32(rotVec + 0x04u, readGuestF32(0x105293fcu) * readGuestF32(0x102131f0u));
        writeU32(rotVec + 0x08u, readGuestU32(0x102131d4u));
        writeU32(rotVec + 0x00u, readGuestU32(0x102131d4u));
        callVoid(0x020225b4u, mtx33, rotVec);
        for (u32 i = 0u; i < 12u; ++i) {
            writeU32(mtx43 + i * 4u, readGuestU32(0x10549864u + i * 4u));
        }
        callVoid(0x03c6fe90u, mtx33, mtx43, mtx43);
        vcallAt<void>(primaryActor, 0xe8u, 0x2acu, mtx43, 1u, 1u);
        callVoid(0x037b4ddcu, primaryActor);
        writeU32(primaryActor + 0x364u, readU32(primaryActor + 0x364u) | 0x20u);
    }

    writeU32(infoStruct + 0xc8u, 0x1021311cu);
    writeU32(infoStruct + 0x00u, 0u);
    callVoid(0x031f9818u, infoEntries);

    auto* safeA = reinterpret_cast<GuestSafeString*>(nameA);
    safeA->cstr = 0x102131f4u;
    safeA->vtable = kSafeStringVtblAddr;
    writeU8(flagBuf, 1u);
    callVoid(0x031f9870u, infoEntries, flagBuf, nameA, 1u, 3u);

    auto* safeB = reinterpret_cast<GuestSafeString*>(nameB);
    safeB->cstr = 0x102131f8u;
    safeB->vtable = kSafeStringVtblAddr;
    callVoid(0x031f9870u, infoEntries, guestPtr(0x10549864u), nameB, 0x30u, 7u);

    u8* const secActor = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x1021320cu),
                                 heap, infoStruct, 1u, 0u);
    if (secActor != nullptr) {
        callVoid(0x0378dce8u, self + 0x2cu, secActor, 0u);
        if (readPtr(secActor + 0x330u) != nullptr) {
            callVoid(0x03985468u, readPtr(secActor + 0x330u), readPtr(self + 0x54u));
        }
        writeU32(secActor + 0x364u, readU32(secActor + 0x364u) | 0x2000u);
    }

    u8* const rawSub = callPtr(0x0308e5a0u, 0xe8u, heap, 4u);
    u8* const subObj = (rawSub != nullptr) ? callPtr(0x0328d9ecu, rawSub, 1u) : nullptr;
    writePtr(self + 0x50u, subObj);
    if (subObj != nullptr && readPtr(self + 0x28u) != nullptr) {
        callVoid(0x0328dcf8u, subObj, readPtr(self + 0x28u), heap);
    }
    callVoid(0x02e2bad4u, self, 1u);
}

s32 collectBymlTextEntries_02e4e9b8(u8* outArrayPtr, u8* resObj, u8* heap) {
    botw::GuestLocal<std::array<u8, 0x24>> locals;
    u8* const tmpStr = locals.ptr()->data();
    u8* const keySafeStr = locals.ptr()->data() + 0x04u;
    u8* const childIter = locals.ptr()->data() + 0x0cu;
    u8* const rootIter = locals.ptr()->data() + 0x14u;

    u8* res = callPtr(0x037e61a8u, resObj);
    if (readGuestS32(0x10485eecu) == 0) {
        writeGuestS32(0x10485eecu, 1);
        writeGuestU32(0x104868ecu, 0x10215888u);
    }
    if (res == nullptr || vcallAt<s32>(res, 0x00u, 0x0cu, guestPtr(0x104868ecu)) == 0) {
        res = nullptr;
    }

    callVoid(0x0396bdd8u, rootIter, readPtr(res + 0x04u));
    const s32 count = callS32(0x0396ce3cu, rootIter);
    const u32 hdrPad = readGuestU32(0x104809b8u);
    const u32 allocAddr = callU32(0x0308e5b4u, static_cast<u32>(count) * 0x18u + hdrPad, heap, 4u);
    if (allocAddr == 0u) {
        writeU32(outArrayPtr, 0u);
    } else {
        u8* const arr = callPtr(0x0420cb94u, guestPtr(allocAddr + hdrPad), count, 0x18u,
                                guestPtr(0x02e530e8u), 0u);
        writePtr(outArrayPtr, arr);
    }

    for (s32 i = 0; i < count; ++i) {
        callVoid(0x0396bd98u, childIter);
        if (callS32(0x0396c904u, rootIter, childIter, i) != 0) {
            u8* const entry = readPtr(outArrayPtr) + i * 0x18;
            auto assignField = [&](u32 entryOff, u32 keyAddr) {
                writeU32(tmpStr, 0x10215d44u);
                callVoid(0x0396c384u, childIter, tmpStr, guestPtr(keyAddr));
                auto* ss = reinterpret_cast<GuestSafeString*>(keySafeStr);
                ss->cstr = readU32(tmpStr);
                ss->vtable = kSafeStringVtblAddr;
                callVoid(0x030b0cb8u, entry + entryOff, ss);
            };
            assignField(0x00u, 0x10215d34u);
            assignField(0x08u, 0x10215d3cu);
            assignField(0x10u, 0x10215d48u);
        }
    }
    return count;
}

void bindPauseLayoutPanes_03037f04(u8* self) {
    u8* const paneA = readPtr(self + 0x18u);
    writePtr(self + 0x1b68u, callPtr(0x03a2f710u, paneA, guestPtr(0x10256fc0u), 0u));
    u8* const paneARefresh = readPtr(self + 0x18u);
    writeU32(self + 0x1b6cu, readU32(paneARefresh + 0x3cu));
    writeU32(self + 0x1b70u, readU32(paneARefresh + 0x40u));
    writePtr(self + 0x1b74u, callPtr(0x03a2f710u, paneARefresh, guestPtr(0x10256fc8u), 0u));
    writePtr(self + 0x1b78u,
             callPtr(0x03a2f710u, readPtr(self + 0x18u), guestPtr(0x10256fb8u), 0u));
    writePtr(self + 0x1b7cu, readPtr(self + 0x18u));

    writePtr(self + 0x1b80u, callPtr(0x03a3fd94u, self, guestPtr(0x10257000u)));
    writePtr(self + 0x1b84u, callPtr(0x03a3fd94u, self, guestPtr(0x1025700cu)));
    writePtr(self + 0x1b88u, callPtr(0x03a3fd94u, self, guestPtr(0x10257018u)));
    writePtr(self + 0x1b8cu, callPtr(0x03a3fd94u, self, guestPtr(0x10256fd0u)));
    writePtr(self + 0x1b90u, callPtr(0x03a3fd94u, self, guestPtr(0x10256fdcu)));
    writePtr(self + 0x1b94u, callPtr(0x03a3fd94u, self, guestPtr(0x10256fe8u)));
    writePtr(self + 0x1b98u, callPtr(0x03a3fd94u, self, guestPtr(0x10256ff4u)));

    u8* const paneC = readPtr(self + 0x1cu);
    writePtr(self + 0x1ba0u, callPtr(0x03a28580u, paneC, guestPtr(0x1025700cu)));
    writePtr(self + 0x1ba4u, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10257018u)));
    writePtr(self + 0x1b9cu, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10257000u)));
    writePtr(self + 0x1ba8u, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10256fd0u)));
    writePtr(self + 0x1bacu, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10256fdcu)));
    writePtr(self + 0x1bb0u, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10256fe8u)));
    writePtr(self + 0x1bb4u, callPtr(0x03a28580u, readPtr(self + 0x1cu), guestPtr(0x10256ff4u)));

    u8* const head = readPtr(self + 0x1cu) + 0x04u;
    for (u8* node = readPtr(head); node != head; node = readPtr(node)) {
        writeU16(node + 0x1eu, static_cast<u16>(readU16(node + 0x1eu) | 0x20u));
    }
}

u32 getActorLinkMapIconIndex_02b79fd4(u8* self, u8* actorLink) {
    if (callS32(0x0378da88u, actorLink) == 0) {
        return 0xffffffffu;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u8* const actorInfo = callPtr(0x030e15b8u, actorHandle.ptr()->data());
    const u32 count = readU32(actorInfo + 0x240u);
    u8* slotPtr = readPtr(actorInfo + 0x244u);
    if (count > 1u) {
        slotPtr += 4u;
    }
    u8* const entry = readPtr(slotPtr);
    if (readU8(readPtr(entry + 0xa0u)) == readGuestU8(kNullCharAddr)) {
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return 0xffffffffu;
    }

    const u32 iconIdx =
        callU32(0x035e777cu, readPtr(readPtr(self + 0x39cu) + 0xacu), entry + 0xa0u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return iconIdx;
}

u32 canAddMapPin_02b58160(u8* self) {
    u8* const pinRef = readGuestPtr(0x10463f38u);
    if (pinRef == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), pinRef + 0x34u, 0x101af784u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    const s32 activePins = callS32(0x030e7854u, actorHandle.ptr()->data());
    const s32 maxPins = readS32(self + 0x230u);
    if (readGuestU8(0x10463d05u) == 0u) {
        const s32 reservedPins = readS32(self + 0x22cu);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return (activePins <= maxPins - reservedPins) ? 1u : 0u;
    }
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return (activePins <= maxPins - 1) ? 1u : 0u;
}

u8* initActorViewPanel_02ba1d74(u8* self, u32 param2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02ba8bf0u, self, param2);
    writeU32(self + 0x0cu, 0x101b43dcu);
    writeU32(self + 0x14u, 0x101b45c4u);
    if (guestAddrOf(self) + 0x28u != 0u || callPtr(0x0308e578u, 0x0cu) != nullptr) {
        callVoid(0x0378dca0u, self + 0x28u);
    }

    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(self + 0x34u + i * 4u, readGuestU32(0x10549864u + i * 4u));
    }
    writeU32(self + 0x64u, 0u);
    if (guestAddrOf(self) + 0x68u == 0u) {
        callVoid(0x0308e578u, 0x0cu);
    }

    const u32 initVal = readGuestU32(0x101b42ccu);
    writeU32(self + 0x74u, initVal);
    writeU32(self + 0x8cu, initVal);
    writeU32(self + 0x80u, initVal);
    writeU32(self + 0x84u, initVal);
    writeU32(self + 0x78u, initVal);
    writeU32(self + 0x7cu, initVal);
    writeU32(self + 0x88u, initVal);

    callVoid(0x02c11290u, self + 0x90u);
    initNullSafeString(self, 0xa8u);
    initNullSafeString(self, 0xb0u);

    writeU16(self + 0xf4u, 0u);
    writeU32(self + 0xd4u, 0u);
    writeU32(self + 0xecu, 0u);
    writeU32(self + 0xb8u, 0u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xd0u, 0u);
    writeU32(self + 0xe8u, 0u);
    writeU32(self + 0xd8u, 0u);
    writeU32(self + 0xc0u, 0u);
    writeU32(self + 0xccu, 0u);
    writeU32(self + 0xe4u, 0u);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0xc4u, 0u);
    writeU32(self + 0xc8u, 0u);
    writeU32(self + 0xf0u, 0u);
    writeU32(self + 0xe0u, 0u);
    callVoid(0x02ba1d14u, self + 0xf6u);
    return self;
}

void resetUiScreenController_02e31c48(u8* self) {
    callVoid(0x02e314fcu, self);
    callVoid(0x02e3163cu, self);
    callVoid(0x02e31744u, self);
    callVoid(0x02e31a98u, self);
    if (readU32(self + 0x50u) != 0u) {
        callVoid(0x03293810u, readPtr(self + 0x50u));
    }

    writeU8(self + 0x148u, static_cast<u8>(readU8(self + 0x148u) | 0x10u));
    writeU32(self + 0x144u, readGuestU32(0x102131e4u));
    const u32 defaultTimer = readGuestU32(0x10467c2cu);
    writeU32(self + 0x13cu, defaultTimer);
    writeU32(self + 0x140u, defaultTimer);

    u8* const actor = readPtr(self + 0x28u);
    if (actor != nullptr) {
        botw::GuestLocal<std::array<u8, 0x74>> locals;
        u8* const rotVec = locals.ptr()->data();
        u8* const mtx43 = locals.ptr()->data() + 0x0cu;
        u8* const mtx33 = locals.ptr()->data() + 0x3cu;

        const f32 rotBase =
            (readU8(actor + 0x838u) != 0u) ? readGuestF32(0x10529400u) : readGuestF32(0x105293fcu);
        writeF32(rotVec + 0x04u, rotBase * readGuestF32(0x102131f0u));
        writeU32(rotVec + 0x08u, readGuestU32(0x102131d4u));
        writeU32(rotVec + 0x00u, readGuestU32(0x102131d4u));
        callVoid(0x020225b4u, mtx33, rotVec);

        for (u32 i = 0u; i < 12u; ++i) {
            writeU32(mtx43 + i * 4u, readGuestU32(0x10549864u + i * 4u));
        }
        callVoid(0x03c6fe90u, mtx33, mtx43, mtx43);
        u8* const targetActor = readPtr(self + 0x28u);
        vcallAt<void>(targetActor, 0xe8u, 0x2acu, mtx43, 1u, 1u);
        callVoid(0x037b4ddcu, targetActor);
    }

    if (((readU8(self + 0x148u) >> 3u) & 1u) != 1u) {
        writeU32(self + 0xb4u, readGuestU32(0x10529388u));
        writeU32(self + 0xb8u, readGuestU32(0x1052938cu));
        writeU32(self + 0xbcu, readGuestU32(0x10529390u));
        writeU32(self + 0xc0u, readGuestU32(0x10529394u));
        writeU32(self + 0xc4u, readGuestU32(0x10529398u));
        writeU32(self + 0xc8u, readGuestU32(0x1052939cu));
        writeU32(self + 0xccu, readGuestU32(0x105293a0u));
    }
}

void destroyPauseMenuScreen_02f4546c(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x1022d33cu);
    writeU32(self + 0x10u, 0x1022d874u);
    writeU32(self + 0xa8u, 0x1022d884u);
    writeU32(self + 0xa4u, 0x1022d89cu);
    callVoid(0x02e19484u, 0, 0);

    if (readU32(self + 0x2368u) != 0u) {
        callVoid(0x03a4d6dcu, self + 0x2368u);
        callVoid(0x03a4d6c8u, self + 0x2368u);
    }

    u8* itemsArr = readPtr(self + 0x1bc0u);
    if (itemsArr != nullptr) {
        const s32 count = readS32(self + 0x1bb8u);
        u8* freeHead = readPtr(self + 0x1bc4u);
        for (s32 i = 0; i < count; ++i) {
            u8* const node = readPtr(itemsArr + i * 4);
            writePtr(node, freeHead);
            writePtr(self + 0x1bc4u, node);
            freeHead = node;
            itemsArr = readPtr(self + 0x1bc0u);
        }
        writeS32(self + 0x1bb8u, 0);
        callVoid(0x0308e6d4u, readPtr(self + 0x1bc8u));
        writeU32(self + 0x1bc0u, 0u);
        writeU32(self + 0x1bc8u, 0u);
        writeU32(self + 0x1bbcu, 0u);
        writeU32(self + 0x1bc4u, 0u);
    }

    callVoid(0x02e6cc74u, self + 0x25d4u, 2u);
    callVoid(0x03a75b14u, self + 0x21acu, 2u);
    callVoid(0x03a774c4u, self + 0x2054u, 2u);
    callVoid(0x03a75b14u, self + 0x1decu, 2u);
    callVoid(0x03a774c4u, self + 0x1c94u, 2u);

    if (guestAddrOf(self) + 0x1ba0u != 0u) {
        writeU32(self + 0x1ba8u, 0u);
        writeU32(self + 0x1bacu, 0u);
        writeU32(self + 0x1ba4u, 0xffffffffu);
        writeU32(self + 0x1ba0u, 0xffffffffu);
    }
    if (guestAddrOf(self) + 0x1b90u != 0u) {
        writeU32(self + 0x1b98u, 0u);
        writeU32(self + 0x1b9cu, 0u);
        writeU32(self + 0x1b94u, 0xffffffffu);
        writeU32(self + 0x1b90u, 0xffffffffu);
    }

    callVoid(0x03008534u, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void syncActorPreviewTransform_02c0f6b0(u8* self) {
    callVoid(0x0378da14u, self + 0x1e8u);
    u8* const mgr = readGuestPtr(0x1046ce48u);
    if (mgr != nullptr && callS32(0x031724f4u, mgr) != 0) {
        callVoid(0x0317251cu, mgr, self + 0x1e8u);
        if (callS32(0x0378da88u, self + 0x1e8u) != 0) {
            botw::GuestLocal<std::array<u8, 0x54>> locals;
            u8* const vecA = locals.ptr()->data();
            u8* const vecB = locals.ptr()->data() + 0x0cu;
            u8* const vecC = locals.ptr()->data() + 0x18u;
            u8* const mtx = locals.ptr()->data() + 0x24u;

            for (u32 i = 0u; i < 12u; ++i) {
                writeU32(mtx + i * 4u, readGuestU32(0x10549864u + i * 4u));
            }
            if (callS32(0x02e5a0a4u, self + 0x1e8u, mtx) != 0) {
                callVoid(0x03c6fe5cu, mtx, self + 0x29cu);
            }

            writeU32(vecA + 0x00u, readGuestU32(0x10549dd0u));
            writeU32(vecA + 0x08u, readGuestU32(0x10549dd8u));
            writeU32(vecA + 0x04u, readGuestU32(0x10549dd4u));
            if (callS32(0x02e5a3acu, self + 0x1e8u, vecA) != 0) {
                writeU32(self + 0x2d4u, readU32(vecA + 0x08u));
                writeU32(self + 0x2d0u, readU32(vecA + 0x04u));
                writeU32(self + 0x2ccu, readU32(vecA + 0x00u));
            }

            writeU32(vecB + 0x08u, readGuestU32(0x10549dd8u));
            writeU32(vecB + 0x04u, readGuestU32(0x10549dd4u));
            writeU32(vecB + 0x00u, readGuestU32(0x10549dd0u));
            if (callS32(0x02e5a6b8u, self + 0x1e8u, vecB) != 0) {
                writeU32(self + 0x2e0u, readU32(vecB + 0x08u));
                writeU32(self + 0x2dcu, readU32(vecB + 0x04u));
                writeU32(self + 0x2d8u, readU32(vecB + 0x00u));
            }

            writeU32(vecC + 0x08u, readGuestU32(0x10549dd8u));
            writeU32(vecC + 0x04u, readGuestU32(0x10549dd4u));
            writeU32(vecC + 0x00u, readGuestU32(0x10549dd0u));
            if (callS32(0x02e5a99cu, self + 0x1e8u, vecC) != 0) {
                writeU32(self + 0x2ecu, readU32(vecC + 0x08u));
                writeU32(self + 0x2e8u, readU32(vecC + 0x04u));
                writeU32(self + 0x2e4u, readU32(vecC + 0x00u));
            }
        }
    }
}

u32 queryActorLinkItemCount_02b75f78(u8* self, u8* actorLink) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);

    if (readS32(actorLink + 0x04u) == -1) {
        callVoid(0x031f9dc0u, actorHandle.ptr()->data(), nullptr);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return 0u;
    }

    u8* lock = nullptr;
    u8* const resolved =
        resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (resolved == nullptr) {
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return 0u;
    }

    const u32 result = callU32(0x02b75f08u, self, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 bindDualBonePositions_02b27c54(u8* self, u8* nameA, u8* nameB, u8* offsetVec) {
    writeU8(self + 0x126u, 0u);
    writeU8(self + 0x124u, 0u);
    writeU32(self + 0x118u, readU32(offsetVec + 0x00u));
    writeU32(self + 0x11cu, readU32(offsetVec + 0x04u));
    writeU32(self + 0x120u, readU32(offsetVec + 0x08u));

    u8* const names[2] = {nameA, nameB};
    for (u32 i = 0u; i < 2u; ++i) {
        u8* const model = readPtr(readPtr(self) + 0x330u);
        const u32 boneIdx = callU32(0x03985f28u, model, names[i]);
        u8* const idxSlot = self + 0xecu + i * 4u;
        writeU32(idxSlot, boneIdx);
        if (readS16(idxSlot) == -1 || readS16(idxSlot + 2u) == -1) {
            return 0u;
        }
        callVoid(0x03124a4cu, self + 0x04u + i * 0x74u, names[i]);
        u8* const posSlot = self + 0xf4u + i * 0x0cu;
        writeU32(posSlot + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(posSlot + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(posSlot + 0x08u, readGuestU32(0x10549dd8u));
    }

    writeU8(self + 0x125u, 1u);
    return 1u;
}

void updateEquipSlotIcon_02f06394(u8* self, u32 slotIdx, u32 itemKey) {
    u8* const pouchMgr = readGuestPtr(0x10469978u);
    if (pouchMgr == nullptr) {
        return;
    }

    u8* const itemEntry = callPtr(0x02ebb180u, pouchMgr, readU32(self + 0xa4u), itemKey);
    if (itemEntry == nullptr || readU8(itemEntry + 0x15u) == 0u) {
        callVoid(0x02f062e4u, self, slotIdx);
        return;
    }

    u8* keySlot = self + 0x64cu;
    if (slotIdx < 0x14u) {
        keySlot += slotIdx * 4u;
    }
    writeU32(keySlot, itemKey);

    u8* widgetSlot = self + 0xacu;
    if (slotIdx < 0x14u) {
        widgetSlot += slotIdx * 0x48u;
    }
    callVoid(0x02ed0414u, widgetSlot, itemEntry);
    callVoid(0x02ed07acu, widgetSlot, 0u, 0u);

    if (callS32(0x03084fb4u, itemEntry + 0x18u) != 0) {
        callVoid(0x0305d818u, self + 0x69cu, slotIdx);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x8c>> strBuf;
    u8* const strObj = strBuf.ptr()->data();
    u8* const charBuf = strObj + 0x0cu;
    writePtr(strObj + 0x00u, charBuf);
    writeU32(strObj + 0x08u, 0x80u);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU8(readPtr(strObj), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, 0x10221c04u);
    callVoid(0x03084b64u, itemEntry, strObj);
    callVoid(0x0305e58cu, self + 0x69cu, strObj, slotIdx);
}

u8* initShopSubScreen_02f88590(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1e58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03008710u, self);
    writeU32(self + 0x0cu, 0x102356fcu);
    writeU32(self + 0x10u, 0x10235bccu);
    writeU32(self + 0x1b68u, 0u);
    writeU32(self + 0x1b6cu, 0u);
    writeU32(self + 0xa4u, 0x10235bf4u);
    writeU32(self + 0x1b70u, 0u);
    writeU32(self + 0xa8u, 0x10235bdcu);

    callVoid(0x04211384u, self + 0x1b74u, 0x1d4u);
    callVoid(0x0420cbd8u, self + 0x1b74u, 3u, 0x9cu, guestPtr(0x02f8aec4u));
    writeU8(self + 0x1d48u, 0u);
    writeU8(self + 0x1d49u, 0u);

    u8* const ringList = memberSlotOrAlloc(self, 0x1d4cu, 0xfcu);
    if (ringList != nullptr) {
        u8* const hdr = memberSlotOrAlloc(ringList, 0u, 0x14u);
        if (hdr != nullptr) {
            u8* const node = memberSlotOrAlloc(hdr, 0u, 0x0cu);
            if (node != nullptr) {
                writeU32(node + 0x04u, 0u);
                writeU32(node + 0x00u, 0u);
                writeU32(node + 0x08u, 0u);
            }
            writeU32(hdr + 0x10u, 0u);
            writeU32(hdr + 0x0cu, 0u);
        }
        writePtr(ringList + 0x0cu, ringList + 0x14u);
        for (u32 i = 0u; i < 0x1cu; ++i) {
            writePtr(ringList + 0x14u + i * 4u, ringList + 0x18u + i * 4u);
        }
        writeU32(ringList + 0x84u, 0u);
        writePtr(ringList + 0x10u, ringList + 0x14u);
        callVoid(0x0308ea24u, ringList, 0x1du, ringList + 0x88u);
    }

    writeU32(self + 0x1e4cu, 0u);
    writeU32(self + 0x1e54u, 0u);
    writeU32(self + 0x1e48u, 0xffffffffu);
    writeU32(self + 0x1e50u, 0u);
    return self;
}

void updateWorldMapBounds_02ea3f7c(u8* self) {
    if (readGuestU32(0x10469908u) == 0u) {
        return;
    }

    const f32 baseW = readGuestF32(0x10219a74u);
    const f32 baseH = readGuestF32(0x10219a78u);
    u8* const dims = callPtr(0x02e90c7cu, self + 0x648u);
    const f32 dimX = readF32(dims + 0x00u);
    const f32 dimY = readF32(dims + 0x04u);
    const f32 zoom = callF32(0x02e90bfcu, self + 0x648u);

    const f32 halfW = (baseW / dimX) / zoom;
    const f32 halfH = (baseH / dimY) / zoom;
    if (-halfW < halfW) {
        writeF32(self + 0x4d4u, -halfW);
        writeF32(self + 0x4dcu, halfW);
    } else {
        writeF32(self + 0x4d4u, halfW);
        writeF32(self + 0x4dcu, -halfW);
    }
    if (-halfH < halfH) {
        writeF32(self + 0x4d8u, -halfH);
        writeF32(self + 0x4e0u, halfH);
    } else {
        writeF32(self + 0x4d8u, halfH);
        writeF32(self + 0x4e0u, -halfH);
    }

    botw::GuestLocal<std::array<u8, 0x10>> vecs;
    u8* const vecA = vecs.ptr()->data();
    u8* const vecB = vecs.ptr()->data() + 0x08u;
    const f32 initVal = readGuestF32(0x1021952cu);
    writeF32(vecB + 0x00u, initVal);
    writeF32(vecB + 0x04u, initVal);
    writeF32(vecA + 0x00u, initVal);
    writeF32(vecA + 0x04u, initVal);
    callVoid(0x02f03b00u, readGuestPtr(0x10469908u), vecB, vecA);

    const f32 scaleHalf = readGuestF32(0x1021953cu);
    const f32 extW = (readF32(self + 0x4dcu) - readF32(self + 0x4d4u)) * scaleHalf;
    const f32 extH = (readF32(self + 0x4e0u) - readF32(self + 0x4d8u)) * scaleHalf;
    const f32 centerX = readF32(vecA + 0x00u);
    const f32 centerY = readF32(vecA + 0x04u);
    writeF32(self + 0x4d4u, centerX - extW);
    writeF32(self + 0x4d8u, centerY - extH);
    writeF32(self + 0x4dcu, centerX + extW);
    writeF32(self + 0x4e0u, centerY + extH);
}

void dispatchActorLinkEvents_02b0fd0c(u8* self, u32 val_1, u32 val_2) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    for (u8* slot = self + 0x20u; slot != self + 0x220u; slot += 0x10u) {
        if (callS32(0x0378db34u, slot) == 0) {
            continue;
        }
        writeU8(actorHandle.ptr()->data() + 0x08u, 0u);
        writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
        writeU8(actorHandle.ptr()->data() + 0x00u, 0u);

        u8* lock = nullptr;
        resolveActorHandle(actorHandle.ptr()->data(), slot, 0x101ab2c8u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        u8* const target = callPtr(0x030e0414u, actorHandle.ptr()->data());
        callVoid(0x03799f44u, readPtr(self + 0x220u), target, val_1, val_2, 0u);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    }
}

} // namespace uking::ui

BOTW_EXPORT(0x02c47244, &uking::ui::initScreenControl_02c47244);
BOTW_EXPORT(0x03065878, &uking::ui::recordMapTrailPoint_03065878);
BOTW_EXPORT(0x030b78ec, &uking::ui::initUiLoggerContext_030b78ec);
BOTW_EXPORT(0x02ff409c, &uking::ui::switchSubScreenTabState_02ff409c);
BOTW_EXPORT(0x02e2c5f0, &uking::ui::setupUiSceneActors_02e2c5f0);
BOTW_EXPORT(0x02e4e9b8, &uking::ui::collectBymlTextEntries_02e4e9b8);
BOTW_EXPORT(0x03037f04, &uking::ui::bindPauseLayoutPanes_03037f04);
BOTW_EXPORT(0x02b79fd4, &uking::ui::getActorLinkMapIconIndex_02b79fd4);
BOTW_EXPORT(0x02b58160, &uking::ui::canAddMapPin_02b58160);
BOTW_EXPORT(0x02ba1d74, &uking::ui::initActorViewPanel_02ba1d74);
BOTW_EXPORT(0x02e31c48, &uking::ui::resetUiScreenController_02e31c48);
BOTW_EXPORT(0x02f4546c, &uking::ui::destroyPauseMenuScreen_02f4546c);
BOTW_EXPORT(0x02c0f6b0, &uking::ui::syncActorPreviewTransform_02c0f6b0);
BOTW_EXPORT(0x02b75f78, &uking::ui::queryActorLinkItemCount_02b75f78);
BOTW_EXPORT(0x02b27c54, &uking::ui::bindDualBonePositions_02b27c54);
BOTW_EXPORT(0x02f06394, &uking::ui::updateEquipSlotIcon_02f06394);
BOTW_EXPORT(0x02f88590, &uking::ui::initShopSubScreen_02f88590);
BOTW_EXPORT(0x02ea3f7c, &uking::ui::updateWorldMapBounds_02ea3f7c);
BOTW_EXPORT(0x02b0fd0c, &uking::ui::dispatchActorLinkEvents_02b0fd0c);
