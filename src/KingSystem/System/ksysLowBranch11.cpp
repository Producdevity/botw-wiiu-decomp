#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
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

template <typename... Args> [[maybe_unused]] inline u8 callU8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initPlacedSafeString(u8* slot, u32 cstrAddr) {
    if (toGuestAddr(slot) == 0u) {
        slot = callPtr(0x0308e578u, 8u);
    }
    if (slot != nullptr) {
        writeU32(slot + 0x04u, kSafeStringVtblAddr);
        writeU32(slot + 0x00u, cstrAddr);
    }
}

[[maybe_unused]] inline void initPlacedTripleZero(u8* slot) {
    if (toGuestAddr(slot) == 0u) {
        slot = callPtr(0x0308e578u, 0x0cu);
    }
    if (slot != nullptr) {
        if (toGuestAddr(slot) == 0u) {
            slot = callPtr(0x0308e578u, 0x0cu);
        }
        if (slot != nullptr) {
            writeU32(slot + 0x04u, 0u);
            writeU32(slot + 0x00u, 0u);
            writeU32(slot + 0x08u, 0u);
        }
    }
}

[[maybe_unused]] inline u8* resolveSlotDataEntry(const u8* actor) {
    if (actor == nullptr) {
        return nullptr;
    }
    const u8* const holder = readPtr(actor + 0x39cu);
    const u8* const mgr = readPtr(holder + 0x78u);
    if (mgr == nullptr) {
        return nullptr;
    }
    const u32 count = readU32(mgr + 0x240u);
    const u8* const slots = readPtr(mgr + 0x244u);
    const u8* const slotPtr = (0x27u < count) ? (slots + 0x9cu) : slots;
    return readPtr(slotPtr);
}

template <u32 Off0, u32 Off1, u32 Off2, u32 Off3>
[[maybe_unused]] inline u8* getSlotDataSubPtr(const u8* actor, u32 slotIdx) {
    u8* const entry = resolveSlotDataEntry(actor);
    if (entry != nullptr) {
        switch (slotIdx) {
        case 0u:
            return entry + Off0;
        case 1u:
            return entry + Off1;
        case 2u:
            return entry + Off2;
        case 3u:
            return entry + Off3;
        default:
            break;
        }
    }
    return guestPtr(0x10549dd0u);
}

[[maybe_unused]] inline void sortAndWriteGroup(const u8* src, u32 elemBaseOff, s32 count,
                                               u8* outPtr) {
    u16 v0 = readU16(src + elemBaseOff);
    if (1 < count) {
        const u16 raw1 = readU16(src + elemBaseOff + 0x10u);
        u32 swapCount = 0u;
        u16 v1 = raw1;
        if (v0 < raw1) {
            v1 = v0;
            v0 = raw1;
            swapCount = 1u;
        }
        if (2 < count) {
            u16 raw2 = readU16(src + elemBaseOff + 0x20u);
            u16 maxVal = v0;
            if (v0 < raw2) {
                swapCount += 1u;
                maxVal = raw2;
                raw2 = v0;
            }
            v0 = maxVal;
            u16 v2 = raw2;
            if (swapCount == 1u) {
                v2 = v1;
                v1 = raw2;
            }
            writeU16(outPtr + 0x04u, v2);
        }
        writeU16(outPtr + 0x02u, v1);
    }
    writeU16(outPtr + 0x00u, v0);
}

} // namespace

namespace ksys {

u8* constructSlotTable03350bc8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 400u)) == nullptr) {
        return nullptr;
    }

    writeU16(self + 0x16u, 0xffffu);
    writeU16(self + 0x0cu, 0xffffu);
    writeU16(self + 0x1au, 0xffffu);
    writeU16(self + 0x04u, 0xffffu);
    writeU16(self + 0x10u, 0xffffu);
    writeU16(self + 0x02u, 0xffffu);
    writeU16(self + 0x08u, 0xffffu);
    writeU16(self + 0x00u, 0xffffu);
    writeU16(self + 0x06u, 0xffffu);
    writeU16(self + 0x0au, 0xffffu);
    writeU16(self + 0x18u, 0xffffu);
    writeU16(self + 0x12u, 0xffffu);
    writeU16(self + 0x0eu, 0xffffu);
    writeU16(self + 0x14u, 0xffffu);

    if (toGuestAddr(self) + 0x1cu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0x4cu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0x7cu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0xacu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0xdcu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0x10cu == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0x144u == 0u) {
        callPtr(0x0308e578u, 0x30u);
    }
    if (toGuestAddr(self) + 0x174u == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }
    if (toGuestAddr(self) + 0x180u == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }
    return self;
}

u32 collectNonEmptyFlags0332cddc(const u8* self) {
    u32 mask = 0u;
    for (u32 i = 0u; i < 12u; ++i) {
        if (readU8(readPtr(self + 0x20u + i * 4u)) != 0u) {
            mask |= (1u << i);
        }
    }
    return mask;
}

u8* getSlotDataPtrA033b130c(u32 unusedArg, const u8* actor, u32 slotIdx) {
    (void)unusedArg;
    return getSlotDataSubPtr<0xa8u, 0x12cu, 0x1b0u, 0x234u>(actor, slotIdx);
}

u8* getSlotDataPtrB033b1f10(u32 unusedArg, const u8* actor, u32 slotIdx) {
    (void)unusedArg;
    return getSlotDataSubPtr<0x90u, 0x114u, 0x198u, 0x21cu>(actor, slotIdx);
}

u8* getSlotDataPtrC033b2e54(u32 unusedArg, const u8* actor, u32 slotIdx) {
    (void)unusedArg;
    return getSlotDataSubPtr<0x78u, 0xfcu, 0x180u, 0x204u>(actor, slotIdx);
}

u8* getSlotDataPtrD033b3c10(u32 unusedArg, const u8* actor, u32 slotIdx) {
    (void)unusedArg;
    return getSlotDataSubPtr<0x60u, 0xe4u, 0x168u, 0x1ecu>(actor, slotIdx);
}

f32 getSlotDataFloat033b9934(u32 unusedArg, const u8* actor, u32 slotIdx) {
    (void)unusedArg;
    const u8* const entry = resolveSlotDataEntry(actor);
    if (entry != nullptr) {
        switch (slotIdx) {
        case 0u:
            return readF32(entry + 0x50u);
        case 1u:
            return readF32(entry + 0xd4u);
        case 2u:
            return readF32(entry + 0x158u);
        case 3u:
            return readF32(entry + 0x1dcu);
        default:
            break;
        }
    }
    return readGuestF32(0x102ba918u);
}

u8* constructSoundParam0398f478(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x28u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x1034a508u);
    initPlacedTripleZero(self + 0x08u);
    initPlacedTripleZero(self + 0x14u);
    writeU32(self + 0x20u, readGuestU32(0x1034a4d8u));

    u8* flagByte = self + 0x24u;
    if (toGuestAddr(flagByte) == 0u) {
        flagByte = callPtr(0x0308e578u, 1u);
    }
    if (flagByte != nullptr) {
        writeU8(flagByte, 8u);
    }
    return self;
}

u8* constructSoundState038c37b4(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x54u)) == nullptr) {
        return nullptr;
    }

    u8* base = self;
    if (toGuestAddr(base) == 0u) {
        base = callPtr(0x0308e578u, 0x48u);
    }
    if (base != nullptr) {
        if (toGuestAddr(base) == 0u) {
            callPtr(0x0308e578u, 0x0cu);
        }
        if (toGuestAddr(base) + 0x20u == 0u) {
            callPtr(0x0308e578u, 8u);
        }
        u8* vec = base + 0x2cu;
        if (toGuestAddr(vec) == 0u) {
            vec = callPtr(0x0308e578u, 0x10u);
        }
        if (vec != nullptr) {
            const u32 fill = readGuestU32(0x1027b338u);
            writeU32(vec + 0x00u, fill);
            writeU32(vec + 0x04u, fill);
            writeU32(vec + 0x08u, fill);
            writeU32(vec + 0x0cu, readGuestU32(0x1027b334u));
        }
        if (toGuestAddr(base) + 0x3cu == 0u) {
            callPtr(0x0308e578u, 0x0cu);
        }
    }

    u8* tail = self + 0x4cu;
    if (toGuestAddr(tail) == 0u) {
        tail = callPtr(0x0308e578u, 8u);
    }
    if (tail != nullptr) {
        writeU32(tail + 0x04u, 0u);
        writeU32(tail + 0x00u, 0u);
    }
    return self;
}

u64 lookupActorBone031abc0c(const u8* handleSpec, u32 argB) {
    botw::GuestLocal<std::array<u8, 16>> handleBuf{};
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf.ptr()->data(), nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
        u8* actor =
            callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
        if (actor != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, 0x1028dd08u);
            }
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, handleBuf.ptr()->data(), actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }

    const u8* const resolved = callPtr(0x030e1328u, handleBuf.ptr()->data());
    if (resolved != nullptr && readPtr(resolved + 0x40u) != nullptr) {
        const u64 boneRes = callU64(0x03b88358u, readPtr(resolved + 0x40u), argB);
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        return boneRes;
    }

    u64 fallback = 0ull;
    if (readGuestU32(0x1054bc24u) == 0u) {
        writeGuestU32(0x1054bc24u, 1u);
        writeGuestU32(0x1054bc04u, 0u);
        writeGuestU32(0x1054bc00u, 0u);
    } else {
        const u32 hi = readGuestU32(0x1054bc00u);
        const u32 lo = readGuestU32(0x1054bc04u);
        fallback = (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return fallback;
}

void bindActorLink032f1e58(u8* actorA, u8* actorB, u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf.ptr()->data(), nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
        u8* actor =
            callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
        u32 hasHandle = 0u;
        if (actor != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, 0x102ab6b0u);
            }
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
                actor = nullptr;
            }
            hasHandle = callU32(0x031f9dc0u, handleBuf.ptr()->data(), actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        if (hasHandle != 0u) {
            callVoid(0x030e0984u, handleBuf.ptr()->data(), 0x1au);
        }
    }

    callVoid(0x0378dce8u, handleSpec, actorB, 0u);
    callVoid(0x0378dce8u, actorB + 0x53cu, actorA, 0u);
    callVoid(0x0379770cu, actorB, actorA);
    callVoid(0x037aaa70u, actorA, readPtr(actorB + 0x330u));

    const u8* const subA = readPtr(actorA + 0x330u);
    const u8* node = nullptr;
    if (readPtr(subA + 0x1cu) != nullptr) {
        node = readPtr(readPtr(subA + 0x24u));
    }
    const u16 val = readU16(readPtr(readPtr(node) + 0x44u) + 0x04u);
    callVoid(0x03986e68u, readPtr(actorB + 0x330u), static_cast<u32>(val));
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
}

u8* constructStringHolder03b3e144(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x30u)) == nullptr) {
        return nullptr;
    }

    const u32 defaultStr = readGuestU32(0x10549fecu);
    initPlacedSafeString(self + 0x00u, defaultStr);
    initPlacedSafeString(self + 0x08u, readGuestU32(0x10549fecu));
    initPlacedSafeString(self + 0x10u, 0x10374f64u);
    initPlacedSafeString(self + 0x18u, readGuestU32(0x10549fecu));

    writeU8(self + 0x28u, 0u);
    writeU32(self + 0x24u, 0x20u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x20u, 0u);
    return self;
}

u8* constructAglParam03af2068(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xd0u)) == nullptr) {
        return nullptr;
    }

    u8* partA = self;
    if (toGuestAddr(partA) == 0u) {
        partA = callPtr(0x0308e578u, 0x38u);
    }
    if (partA != nullptr) {
        callVoid(0x03acfe58u, partA);
        writeU32(partA + 0x08u, 0x1036e438u);
        u8* bufStr = partA + 0x0cu;
        if (toGuestAddr(bufStr) == 0u) {
            bufStr = callPtr(0x0308e578u, 0x2cu);
        }
        if (bufStr != nullptr) {
            u8* strObj = bufStr;
            if (toGuestAddr(strObj) == 0u) {
                strObj = callPtr(0x0308e578u, 0x0cu);
            }
            if (strObj != nullptr) {
                u8* baseStr = strObj;
                if (toGuestAddr(baseStr) == 0u) {
                    baseStr = callPtr(0x0308e578u, 8u);
                }
                if (baseStr != nullptr) {
                    writePtr(baseStr + 0x00u, bufStr + 0x0cu);
                    writeU32(baseStr + 0x04u, kSafeStringVtblAddr);
                }
                writeU32(strObj + 0x08u, 0x20u);
                writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
                callVoid(0x030b0fbcu, strObj);
            }
            writeU32(bufStr + 0x04u, 0x1036e1e8u);
            writeU8(readPtr(bufStr + 0x00u), readGuestU8(kNullCharAddr));
        }
        writeU32(partA + 0x10u, 0x1036e218u);
    }

    u8* partB = self + 0x38u;
    if (toGuestAddr(partB) == 0u) {
        partB = callPtr(0x0308e578u, 0x98u);
    }
    if (partB != nullptr) {
        callVoid(0x03acfe58u, partB);
        writeU32(partB + 0x08u, 0x1036c5a0u);
        callVoid(0x0420cbd8u, partB + 0x0cu, 1u, 0x0cu, 0x03af18b0u);
        callVoid(0x03ad26b8u, partB);
    }
    return self;
}

u8* constructAglObj03b2c334(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xcc8u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x03b29888u, self);
    writeU32(self + 0x18u, 0x1037405cu);
    writeU32(self + 0x1cu, 0x10373e8cu);
    initPlacedTripleZero(self + 0x9ccu);
    initPlacedTripleZero(self + 0x9d8u);

    writeU32(self + 0x9e4u, 0u);
    u8* vec = self + 0x9e8u;
    if (toGuestAddr(vec) == 0u) {
        vec = callPtr(0x0308e578u, 0x10u);
    }
    if (vec != nullptr) {
        const u32 fill = readGuestU32(0x10373544u);
        writeU32(vec + 0x0cu, fill);
        writeU32(vec + 0x00u, fill);
        writeU32(vec + 0x08u, fill);
        writeU32(vec + 0x04u, fill);
    }

    callVoid(0x03a840fcu, self + 0x9f8u);
    callVoid(0x03a840fcu, self + 0xaacu);
    callVoid(0x03a840fcu, self + 0xb60u);
    callVoid(0x03a840fcu, self + 0xc14u);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), 0x103736f0u);
    callVoid(0x03b3f408u, self + 0x1cu, nameStr.ptr()->data());
    return self;
}

u8* constructAglObj03b25380(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x54u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10372888u);
    u8* slot4 = self + 0x04u;
    if (toGuestAddr(slot4) == 0u) {
        slot4 = callPtr(0x0308e578u, 4u);
    }
    if (slot4 != nullptr) {
        writeU32(slot4, 0x0bu);
    }

    u8* listNode = self + 0x08u;
    if (toGuestAddr(listNode) == 0u) {
        listNode = callPtr(0x0308e578u, 0x0cu);
    }
    if (listNode != nullptr) {
        if (toGuestAddr(listNode) == 0u) {
            listNode = callPtr(0x0308e578u, 0x0cu);
        }
        if (listNode != nullptr) {
            u8* inner = listNode;
            if (toGuestAddr(inner) == 0u) {
                inner = callPtr(0x0308e578u, 4u);
            }
            if (inner != nullptr) {
                writeU32(inner, 0u);
            }
            writeU32(listNode + 0x08u, 0u);
            writeU32(listNode + 0x04u, 0u);
        }
    }

    callVoid(0x03a83618u, self + 0x14u);
    u8* pair = self + 0x40u;
    if (toGuestAddr(pair) == 0u) {
        pair = callPtr(0x0308e578u, 8u);
    }
    if (pair != nullptr) {
        writeU32(pair + 0x04u, 0u);
        writeU32(pair + 0x00u, 0u);
    }

    writeU8(self + 0x50u, 0u);
    writeU32(self + 0x4cu, 1u);
    writeU32(self + 0x48u, readGuestU32(0x10372898u));

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), 0x1037289cu);
    callVoid(0x03b3f408u, self, nameStr.ptr()->data());
    return self;
}

void emitShaderPass03b4f608(u8* self, u32 ctxArg, u8* targetObj, s32 depth) {
    u32 passKind = 6u;
    const u32 flags = readU32(self + 0x7e8u);
    s32 idxA = -1;
    const u32 useExtended = (flags >> 11u) & 1u;

    if (useExtended == 0u) {
        botw::GuestLocal<std::array<u8, 8>> strA{};
        initSafeString(strA.ptr()->data(), readGuestU32(0x10549fecu));
        idxA = callS32(0x03ae8194u, readPtr(self + 0x7b0u), ctxArg, strA.ptr()->data(), depth);
    }

    s32 idxB = -1;
    if (useExtended != 0u) {
        if (((flags >> 6u) & 1u) != 0u) {
            passKind = 2u;
        }
        botw::GuestLocal<std::array<u8, 8>> strB{};
        initSafeString(strB.ptr()->data(), readGuestU32(0x10549fecu));
        idxB = callS32(0x03ae8194u, readPtr(self + 0x7b0u), ctxArg, strB.ptr()->data(), depth);
    }

    callVoid(0x03b4eab0u, self, ctxArg, targetObj, 0u);
    if (idxB != -1) {
        const u32 val = callU32(0x03ae82f0u, readPtr(self + 0x7b0u), ctxArg, idxB);
        callVoid(0x03b4eb48u, self, ctxArg, val, targetObj);
    }

    callVoid(0x03b4ec40u, self, ctxArg, targetObj, passKind, 0u, useExtended, depth + 1);

    s32 idxC = -1;
    if (useExtended != 0u) {
        botw::GuestLocal<std::array<u8, 8>> strC{};
        initSafeString(strC.ptr()->data(), readGuestU32(0x10549fecu));
        const s32 delta = vcallAt<s32>(targetObj, 0x0cu, 0x24u);
        idxC = callS32(0x03ae8194u, readPtr(self + 0x7b0u), ctxArg, strC.ptr()->data(),
                       depth + 1 + delta);
    }

    callVoid(0x03b4ede0u, self, ctxArg, targetObj, 0u);
    if (idxC != -1) {
        const u32 val = callU32(0x03ae82f0u, readPtr(self + 0x7b0u), ctxArg, idxC);
        callVoid(0x03b4eb48u, self, ctxArg, val, targetObj);
    }
    if (idxA != -1) {
        const u32 val = callU32(0x03ae82f0u, readPtr(self + 0x7b0u), ctxArg, idxA);
        callVoid(0x03b4eb48u, self, ctxArg, val, targetObj);
    }
}

void updateNodeState040ab140(u8* mgr, u8* node, u32 notifyFlag) {
    u8* const header = readPtr(node + 0x08u);
    writeU32(header + 0x24u, (readU32(header + 0x24u) & 0xff3fffffu) | 0x400000u);

    if (readU32(mgr + 0x8cu) != 0u) {
        if (notifyFlag != 0u) {
            if (readU32(mgr + 0x148u) != 0u) {
                callVoid(0x0409ea68u, mgr, node);
            }
            if (readU16(node + 0x24u) != 0u) {
                callVoid(0x04069cf8u, node);
            }
        }
        callVoid(0x040a44bcu, node);
        return;
    }

    writeU32(mgr + 0x8cu, 1u);
    if (notifyFlag != 0u && readU32(mgr + 0x148u) != 0u) {
        callVoid(0x0409ea68u, mgr, node);
    }
    callVoid(0x040a44bcu, node);

    const s32 rem = readS32(mgr + 0x8cu) - 1;
    writeS32(mgr + 0x8cu, rem);
    if (rem == 0 && readU8(mgr + 0x94u) == 0u) {
        if (readU32(mgr + 0x84u) != 0u) {
            callVoid(0x0408a6d0u, mgr);
        }
        if (readU32(mgr + 0x9cu) == 1u && readU32(mgr + 0x88u) != 0u) {
            callVoid(0x0408a6e4u, mgr);
        }
    }
}

} // namespace ksys

BOTW_EXPORT(0x03350bc8, &ksys::constructSlotTable03350bc8);
BOTW_EXPORT(0x0332cddc, &ksys::collectNonEmptyFlags0332cddc);
BOTW_EXPORT(0x033b130c, &ksys::getSlotDataPtrA033b130c);
BOTW_EXPORT(0x033b1f10, &ksys::getSlotDataPtrB033b1f10);
BOTW_EXPORT(0x033b2e54, &ksys::getSlotDataPtrC033b2e54);
BOTW_EXPORT(0x033b3c10, &ksys::getSlotDataPtrD033b3c10);
BOTW_EXPORT(0x033b9934, &ksys::getSlotDataFloat033b9934);
BOTW_EXPORT(0x0398f478, &ksys::constructSoundParam0398f478);
BOTW_EXPORT(0x038c37b4, &ksys::constructSoundState038c37b4);
BOTW_EXPORT(0x031abc0c, &ksys::lookupActorBone031abc0c);
BOTW_EXPORT(0x032f1e58, &ksys::bindActorLink032f1e58);
BOTW_EXPORT(0x03b3e144, &ksys::constructStringHolder03b3e144);
BOTW_EXPORT(0x03af2068, &ksys::constructAglParam03af2068);
BOTW_EXPORT(0x03b2c334, &ksys::constructAglObj03b2c334);
BOTW_EXPORT(0x03b25380, &ksys::constructAglObj03b25380);
BOTW_EXPORT(0x03b4f608, &ksys::emitShaderPass03b4f608);
BOTW_EXPORT(0x040ab140, &ksys::updateNodeState040ab140);
