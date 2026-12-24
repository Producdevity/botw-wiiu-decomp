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

[[maybe_unused]] constexpr u32 kCafeOsMemcpyAddr = 0x04004fd0u;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<f32>>(addr) = val;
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

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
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

[[maybe_unused]] inline void arenaFreeToHolder(u8* sysHolder, u8* ptr, u32 size) {
    u8* const allocator = readPtr(readPtr(sysHolder) + 0x2cu);
    callVoid(readU32(readPtr(allocator) + 0x1cu), allocator, ptr, size);
}

[[maybe_unused]] inline void guardPlacementOffset(u8* basePtr, u32 offset, u32 newSize) {
    if (toGuestAddr(basePtr) + offset == 0u) {
        callPtr(kOperatorNewAddr, newSize);
    }
}

[[maybe_unused]] inline f32 u8ToNormFloat(u8 val, f64 bias, f32 denom) {
    const f64 packed = std::bit_cast<f64>((0x43300000ull << 32u) | static_cast<u64>(val));
    return static_cast<f32>(packed - bias) / denom;
}

[[maybe_unused]] inline void destroyDualArenaObjectCommon(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    if (toGuestAddr(self) + 0x58u != 0u) {
        writeU32(self + 0x5cu, 0u);
        const u32 capHi = readU32(self + 0x60u);
        if ((capHi & 0x80000000u) == 0u) {
            u8* const heapA = guestPtr(0x105baf50u);
            callVoid(readU32(readPtr(heapA) + 0x2cu), heapA, readPtr(self + 0x58u),
                     (capHi & 0x3fffffffu) * 0x30u);
        }
        writeU32(self + 0x58u, 0u);
        writeU32(self + 0x60u, 0x80000000u);
    }

    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    if (toGuestAddr(self) + 0x30u != 0u) {
        u8* basePtr = readPtr(self + 0x3cu);
        if (basePtr == readPtr(self + 0x30u)) {
            basePtr = readPtr(self + 0x3cu);
            writeU32(self + 0x34u, 0u);
        }

        u8* const sysState = readPtr(sysHolder);
        const s32 alignedBytes = readS32(self + 0x40u) * 0x80;
        const u32 baseAddr = toGuestAddr(basePtr);
        if (readS32(sysState + 0x08u) < alignedBytes ||
            baseAddr + static_cast<u32>(alignedBytes) != readU32(sysState + 0x0cu) ||
            readU32(sysState + 0x14u) == baseAddr) {
            callVoid(0x03f8b108u, sysState, basePtr);
        } else {
            writeU32(sysState + 0x0cu, baseAddr);
        }

        writeU32(self + 0x34u, 0u);
        const u32 capLo = readU32(self + 0x38u);
        if ((capLo & 0x80000000u) == 0u) {
            u8* const heapB = guestPtr(0x105baf54u);
            callVoid(readU32(readPtr(heapB) + 0x2cu), heapB, readPtr(self + 0x30u), capLo << 7u);
        }
        writeU32(self + 0x30u, 0u);
        writeU32(self + 0x38u, 0x80000000u);
    }

    if ((deleteFlags & 1u) != 0u) {
        const u32 hi = readU32(self + 0x04u) >> 16u;
        const u32 size = (hi != 0xffffu) ? hi : 0xf0u;
        arenaFreeToHolder(sysHolder, self, size);
    }
}

[[maybe_unused]] inline u8* initArenaMeshBufferCommon(u8* self, u8* desc, u32 allocSize,
                                                      u32 float0Addr, u32 float1Addr) {
    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    if (self == nullptr) {
        self = arenaAllocFromHolder(sysHolder, allocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }

    if (allocSize == 0x120u) {
        guardPlacementOffset(self, 0u, 4u);
    }

    u8* mesh = self + 0x10u;
    if (toGuestAddr(mesh) == 0u) {
        mesh = arenaAllocFromHolder(sysHolder, 0x60u);
    }
    if (mesh != nullptr) {
        writeU32(mesh + 0x00u, 0u);
        writeU32(mesh + 0x08u, 0u);
        writeU32(mesh + 0x04u, 0u);
        writeU32(mesh + 0x0cu, 0u);
        writeU32(mesh + 0x10u, 0u);
        guardPlacementOffset(mesh, 0x2eu, 2u);
        writeU32(mesh + 0x3cu, readGuestU32(float0Addr));
        if (toGuestAddr(mesh) + 0x4cu != 0u || callPtr(kOperatorNewAddr, 4u) != nullptr) {
            writeU32(mesh + 0x4cu, 0u);
        }
        if (toGuestAddr(mesh) + 0x50u != 0u || callPtr(kOperatorNewAddr, 4u) != nullptr) {
            writeU32(mesh + 0x50u, 0u);
        }
        const u32 f1 = readGuestU32(float1Addr);
        writeU32(mesh + 0x30u, 0xffffffffu);
        writeU32(mesh + 0x34u, f1);
        writeU32(mesh + 0x20u, f1);
        writeU32(mesh + 0x24u, f1);
        writeU32(mesh + 0x28u, 0xffffffffu);
        writeU16(mesh + 0x2eu, 0u);
        writeU16(mesh + 0x2cu, 0xffffu);
        writeU32(mesh + 0x38u, f1);
    }

    const u32 descWord0 = readU32(desc + 0x00u);
    u8* tail = self + 0x70u;
    const u32 descWord2 = readU32(desc + 0x08u);
    if (toGuestAddr(tail) == 0u) {
        tail = arenaAllocFromHolder(sysHolder, 0x0cu);
    }
    if (tail != nullptr) {
        writeU32(tail + 0x00u, descWord0);
        writeU32(tail + 0x04u, 0u);
        writeU32(tail + 0x08u, descWord2 >> 3u);
    }

    callVoid(0x03f0b650u, self + 0x10u, readU32(desc + 0x04u), readU32(desc + 0x0cu));
    return self;
}

[[maybe_unused]] inline void initArenaNamedArrayObjCommon(u8* self, u32 nameArg, u32 initFnA,
                                                          u32 initFnB, u32 finalVtbl) {
    if (self == nullptr) {
        return;
    }

    u8* const sysHolder = callPtr(kArenaSysHolderFnAddr, guestPtr(kArenaSysHolderArgAddr));
    u8* obj = self;
    if (obj != nullptr || (obj = arenaAllocFromHolder(sysHolder, 0x38u)) != nullptr) {
        u8* basePtr = obj;
        if (basePtr != nullptr || (basePtr = callPtr(0x03f922f0u, 8u)) != nullptr) {
            writeU32(basePtr, 0x103fe8a4u);
        }
        writeU32(obj, 0x103ef840u);

        botw::GuestLocal<std::array<be<u32>, 2>> argPair{};
        (*argPair)[0] = nameArg;
        callVoid(0x03f9c1c4u, obj + 0x08u, argPair.ptr()->data());

        u8* sub = obj + 0x1cu;
        if (toGuestAddr(sub) == 0u) {
            sub = arenaAllocFromHolder(sysHolder, 0x1au);
        }
        if (sub != nullptr) {
            callVoid(0x0420cbd8u, sub, 4u, 4u, initFnA);
            callVoid(0x0420cbd8u, sub + 0x10u, 4u, 2u, initFnB);
            guardPlacementOffset(sub, 0x19u, 1u);
        }
    }

    writeU32(self, finalVtbl);
    if (toGuestAddr(self) + 0x38u == 0u) {
        arenaAllocFromHolder(sysHolder, 0x0cu);
    }
}

[[maybe_unused]] inline void destroyArenaArrayCommon(u8* self, u32 deleteFlags, u32 elemSize,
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
    const u32 alignedBytes = (static_cast<u32>(count) * elemSize + 0x7fu) & 0xffffff80u;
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
        const u32 freeBytes =
            maskCapacity ? ((capWord & 0x3fffffffu) * elemSize) : (capWord * elemSize);
        callVoid(readU32(readPtr(heap) + 0x2cu), heap, readPtr(self + 0x00u), freeBytes);
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0x80000000u);

    if ((deleteFlags & 1u) != 0u) {
        arenaFreeToHolder(sysHolder, self, 0x14u);
    }
}

} // namespace

namespace sead {

void buildTextVertexColorData_03c4cb34(u8* self, u8* drawArg) {
    if (readS16(self + 0xceu) == 0 || readU32(self + 0xb4u) == 0u || readU32(self + 0xf4u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x8cu>> stackLocal{};
    u8* const pkt = stackLocal.ptr()->data();
    u8* const mtxOut = pkt + 0x5cu;
    callVoid(0x03c4c40cu, self, mtxOut);

    writeU32(pkt + 0x00u, readU32(self + 0xf8u));
    writePtr(pkt + 0x04u, drawArg);
    writePtr(pkt + 0x08u, mtxOut);

    if (readGuestU32(0x10485f44u) == 0u) {
        const f32 one = readGuestF32(0x103de294u);
        const f32 zero = readGuestF32(0x103de290u);
        writeGuestF32(0x104922d4u, one);
        writeGuestF32(0x104922d8u, zero);
        writeGuestU32(0x10485f44u, 1u);
        writeGuestF32(0x104922dcu, zero);
        writeGuestF32(0x104922e0u, zero);
        writeGuestF32(0x104922e4u, zero);
        writeGuestF32(0x104922e8u, one);
        writeGuestF32(0x104922ecu, zero);
        writeGuestF32(0x104922f0u, zero);
        writeGuestF32(0x104922f4u, zero);
        writeGuestF32(0x104922f8u, zero);
        writeGuestF32(0x104922fcu, one);
        writeGuestF32(0x10492300u, zero);
    }

    writeU32(pkt + 0x0cu, 0x104922d4u);
    const u8* const colorData = readPtr(self + 0xf4u);
    u32 flagsWord = ((readU8(self + 0xd0u) & 8u) != 0u) ? 1u : 0u;
    writeU32(pkt + 0x50u, flagsWord);

    const f64 bias = readGuestF64(0x103de2a8u);
    const f32 denom = readGuestF32(0x103de2b8u);
    const u8 alphaByte = readU8(self + 0x46u);
    const f32 alphaNorm = u8ToNormFloat(alphaByte, bias, denom);

    writeF32(pkt + 0x10u, u8ToNormFloat(readU8(colorData + 0x00u), bias, denom));
    writeF32(pkt + 0x14u, u8ToNormFloat(readU8(colorData + 0x01u), bias, denom));
    writeF32(pkt + 0x18u, u8ToNormFloat(readU8(colorData + 0x02u), bias, denom));
    writeF32(pkt + 0x1cu, alphaNorm);

    writeF32(pkt + 0x20u, u8ToNormFloat(readU8(colorData + 0x04u), bias, denom));
    writeF32(pkt + 0x24u, u8ToNormFloat(readU8(colorData + 0x05u), bias, denom));
    writeF32(pkt + 0x28u, u8ToNormFloat(readU8(colorData + 0x06u), bias, denom));
    writeF32(pkt + 0x2cu, u8ToNormFloat(readU8(colorData + 0x07u), bias, denom) * alphaNorm);

    const u16 attrFlags = readU16(colorData + 0x08u);
    if ((attrFlags & 1u) == 0u) {
        const f32 one = readGuestF32(0x103de294u);
        const f32 zero = readGuestF32(0x103de290u);
        writeF32(pkt + 0x30u, zero);
        writeF32(pkt + 0x34u, zero);
        writeF32(pkt + 0x38u, zero);
        writeF32(pkt + 0x3cu, alphaNorm);
        writeF32(pkt + 0x40u, one);
        writeF32(pkt + 0x44u, one);
        writeF32(pkt + 0x48u, one);
        writeF32(pkt + 0x4cu, alphaNorm);
        callVoid(0x03c589d8u);
    } else {
        const u32 off = (((static_cast<u32>(attrFlags) >> 10u) & 3u) +
                         ((static_cast<u32>(attrFlags) >> 6u) & 1u)) *
                            8u +
                        (static_cast<u32>(attrFlags) >> 14u) * 0x1cu +
                        ((static_cast<u32>(attrFlags) >> 12u) & 3u) * 0x14u +
                        ((static_cast<u32>(attrFlags) >> 4u) & 3u) * 4u +
                        ((static_cast<u32>(attrFlags) >> 3u) & 1u) * 0x0cu +
                        ((static_cast<u32>(attrFlags) >> 7u) & 7u) * 4u +
                        ((static_cast<u32>(attrFlags) >> 1u) & 3u) * 0x14u;
        const u8* const extra = readPtr(colorData + 0x0cu) + off;
        writeF32(pkt + 0x30u, u8ToNormFloat(readU8(extra + 0x00u), bias, denom));
        writeF32(pkt + 0x34u, u8ToNormFloat(readU8(extra + 0x01u), bias, denom));
        writeF32(pkt + 0x38u, u8ToNormFloat(readU8(extra + 0x02u), bias, denom));
        writeF32(pkt + 0x3cu, alphaNorm);
        writeF32(pkt + 0x40u, u8ToNormFloat(readU8(extra + 0x03u), bias, denom));
        writeF32(pkt + 0x44u, u8ToNormFloat(readU8(extra + 0x04u), bias, denom));
        writeF32(pkt + 0x48u, u8ToNormFloat(readU8(extra + 0x05u), bias, denom));
        writeF32(pkt + 0x4cu, u8ToNormFloat(readU8(extra + 0x06u), bias, denom) * alphaNorm);
        callVoid(0x03c589d8u);
    }

    u8* const drawTarget = readPtr(drawArg + 0xa8u) + 8u;
    if ((readU8(self + 0xd0u) & 4u) != 0u) {
        callVoid(0x03c4ca78u, self, drawTarget, pkt);
        flagsWord |= 1u;
        writeU32(pkt + 0x50u, flagsWord);
    }
    callVoid(0x0421a3a8u, drawTarget, pkt);
    writeU8(drawArg + 0xb7u, 1u);
}

void resetCodecState_03c772c4(u8* state) {
    const u32 mode = readU32(state + 0x28u);
    u32 outMode = 0u;
    if (mode == 1u) {
        writeU32(state + 0x2cu, 1u);
        outMode = 1u;
    } else if (mode == 3u) {
        if (readU32(state + 0x124u) == 0u) {
            if (readU32(state + 0x130u) == 0u) {
                const u8* const sub = readPtr(state + 0xe0u);
                const s32 a = readS32(sub + 0x00u);
                const s32 b = readS32(sub + 0x58u);
                const s32 c = readS32(sub + 0xb0u);
                if (a == 1) {
                    if (b == 2 && c == 3) {
                        writeU32(state + 0x2cu, 3u);
                        outMode = 2u;
                    } else {
                        u8* const errObj = readPtr(state + 0x00u);
                        writeS32(errObj + 0x20u, c);
                        writeS32(errObj + 0x1cu, b);
                        writeU32(errObj + 0x14u, 0x71u);
                        writeS32(errObj + 0x18u, a);
                        callVoid(readU32(errObj + 0x04u), state, 1);
                        writeU32(state + 0x2cu, 3u);
                        outMode = 2u;
                    }
                } else if (a == 0x52 && b == 0x47 && c == 0x42) {
                    writeU32(state + 0x2cu, 2u);
                    outMode = 2u;
                } else {
                    u8* const errObj = readPtr(state + 0x00u);
                    writeS32(errObj + 0x20u, c);
                    writeS32(errObj + 0x1cu, b);
                    writeU32(errObj + 0x14u, 0x71u);
                    writeS32(errObj + 0x18u, a);
                    callVoid(readU32(errObj + 0x04u), state, 1);
                    writeU32(state + 0x2cu, 3u);
                    outMode = 2u;
                }
            } else {
                const u8 tag = readU8(state + 0x134u);
                if (tag == 0u) {
                    writeU32(state + 0x2cu, 2u);
                    outMode = 2u;
                } else if (tag == 1u) {
                    writeU32(state + 0x2cu, 3u);
                    outMode = 2u;
                } else {
                    u8* const errObj = readPtr(state + 0x00u);
                    writeU32(errObj + 0x14u, 0x74u);
                    writeU32(errObj + 0x18u, static_cast<u32>(tag));
                    callVoid(readU32(errObj + 0x04u), state, 0xffffffffu);
                    writeU32(state + 0x2cu, 3u);
                    outMode = 2u;
                }
            }
        } else {
            writeU32(state + 0x2cu, 3u);
            outMode = 2u;
        }
    } else if (mode == 4u) {
        if (readU32(state + 0x130u) == 0u) {
            writeU32(state + 0x2cu, 4u);
            outMode = 4u;
        } else {
            const u8 tag = readU8(state + 0x134u);
            if (tag == 0u) {
                writeU32(state + 0x2cu, 4u);
                outMode = 4u;
            } else if (tag == 2u) {
                writeU32(state + 0x2cu, 5u);
                outMode = 4u;
            } else {
                u8* const errObj = readPtr(state + 0x00u);
                writeU32(errObj + 0x14u, 0x74u);
                writeU32(errObj + 0x18u, static_cast<u32>(tag));
                callVoid(readU32(errObj + 0x04u), state, 0xffffffffu);
                writeU32(state + 0x2cu, 5u);
                outMode = 4u;
            }
        }
    } else {
        writeU32(state + 0x2cu, 0u);
        outMode = 0u;
    }

    const u32 val1b0 = readU32(state + 0x1b0u);
    writeU32(state + 0x30u, outMode);
    writeU32(state + 0x34u, val1b0);
    writeU32(state + 0x38u, val1b0);
    writeU64(state + 0x40u, readGuestU64(0x103e2020u));
    writeU32(state + 0x48u, 0u);
    writeU32(state + 0x4cu, 0u);
    writeU32(state + 0x50u, 0u);
    writeU32(state + 0x54u, 1u);
    writeU32(state + 0x58u, 1u);
    writeU32(state + 0x5cu, 0u);
    writeU32(state + 0x60u, 2u);
    writeU32(state + 0x64u, 1u);
    writeU32(state + 0x68u, 0x100u);
    writeU32(state + 0x6cu, 0u);
    writeU32(state + 0x70u, 0u);
    writeU32(state + 0x74u, 0u);
    writeU32(state + 0x90u, 0u);
}

void encodeCodecFrame_03c7b874(u8* state) {
    u8* const stats = readPtr(state + 0x1c0u);
    callVoid(0x03c7b574u, state);
    callVoid(0x03c7b7c8u, state);
    writeU32(stats + 0x0cu, 0u);
    writeU32(stats + 0x10u, callU32(0x03c7b480u, state));
    const u32 active = readU32(state + 0x5cu);
    writeU32(stats + 0x14u, 0u);
    writeU32(stats + 0x18u, 0u);

    if (active == 0u || readU32(state + 0x48u) == 0u) {
        writeU32(state + 0x70u, 0u);
        writeU32(state + 0x74u, 0u);
        writeU32(state + 0x6cu, 0u);
    }

    if (active != 0u) {
        if (readU32(state + 0x4cu) != 0u) {
            u8* const errObj = readPtr(state + 0x00u);
            writeU32(errObj + 0x14u, 0x30u);
            callVoid(readU32(errObj + 0x00u), state);
        }

        if (readU32(state + 0x80u) == 3u) {
            bool runStage = false;
            if (readU32(state + 0x90u) == 0u) {
                if (readU32(state + 0x64u) != 0u) {
                    writeU32(state + 0x74u, 1u);
                    runStage = readU32(state + 0x6cu) != 0u;
                } else {
                    writeU32(state + 0x6cu, 1u);
                    runStage = true;
                }
            } else {
                writeU32(state + 0x70u, 1u);
                runStage = readU32(state + 0x6cu) != 0u;
            }
            if (runStage) {
                callVoid(0x03c7f294u, state);
                writeU32(stats + 0x14u, readU32(state + 0x1e8u));
            }
        } else {
            writeU32(state + 0x70u, 0u);
            writeU32(state + 0x74u, 0u);
            writeU32(state + 0x90u, 0u);
            writeU32(state + 0x6cu, 1u);
            callVoid(0x03c7f294u, state);
            writeU32(stats + 0x14u, readU32(state + 0x1e8u));
        }

        if (readU32(state + 0x74u) != 0u || readU32(state + 0x70u) != 0u) {
            callVoid(0x03c80810u, state);
            writeU32(stats + 0x18u, readU32(state + 0x1e8u));
        }
    }

    if (readU32(state + 0x4cu) == 0u) {
        if (readU32(stats + 0x10u) == 0u) {
            callVoid(0x03c880a0u, state);
            callVoid(0x03c7cea8u, state);
            callVoid(0x03c7ca3cu, state, readU32(state + 0x74u));
        } else {
            callVoid(0x03c7c538u, state);
            callVoid(0x03c7ca3cu, state, readU32(state + 0x74u));
        }
    }

    callVoid(0x03c88c04u, state);
    if (readU32(state + 0xecu) == 0u) {
        callVoid(0x03c8afccu, state);
    } else {
        callVoid(0x03c87384u, state);
    }

    const u32 hdrFlag = readU32(readPtr(state + 0x1d0u) + 0x10u);
    const u32 bitFlag = (hdrFlag != 0u || readU32(state + 0x48u) != 0u) ? 1u : 0u;
    callVoid(0x03c87b3cu, state, bitFlag);

    if (readU32(state + 0x4cu) == 0u) {
        callVoid(0x03c8b804u, state, 0u);
    }

    callVoid(readU32(readPtr(state + 0x04u) + 0x18u), state);
    callVoid(readU32(readPtr(state + 0x1d0u) + 0x08u), state);

    u8* const outDesc = readPtr(state + 0x08u);
    if (outDesc != nullptr && readU32(state + 0x48u) == 0u &&
        readU32(readPtr(state + 0x1d0u) + 0x10u) != 0u) {
        const s32 mode = readS32(state + 0x28u);
        const s32 mul = readS32(state + 0x150u);
        const u32 hasTail = readU32(state + 0x74u);
        writeU32(outDesc + 0x0cu, 0u);
        writeU32(outDesc + 0x04u, 0u);
        const s32 byteCount =
            (readU32(state + 0xe8u) == 0u) ? (mul * mode) : (mul * (mode * 3 + 2));
        writeS32(outDesc + 0x08u, byteCount);
        writeU32(outDesc + 0x10u, (hasTail != 0u) ? 3u : 2u);
        writeU32(stats + 0x0cu, readU32(stats + 0x0cu) + 1u);
    }
}

void bindNodeParamValue_0406fe00(u8* self, u8* context, u8* node) {
    if (readU32(self + 0x54u) != 0u) {
        callVoid(0x040151f4u, self + 0x30u);
    }
    if (context == nullptr || node == nullptr) {
        return;
    }

    const u8 tag = readU8(node + 0x08u);
    if (tag == 0x10u || tag == 0x11u) {
        return;
    }

    const u32 mask = readU32(readPtr(context + 0x78u) + static_cast<u32>(tag) * 4u + 0x110u);
    bool secondaryOnly = false;
    if ((mask & 0x40000u) == 0u) {
        if ((mask & 0x400000u) == 0u) {
            return;
        }
        secondaryOnly = true;
    }

    u8* const resolved = callPtr(readU32(readPtr(node) + 0x84u), node);
    const u8 state = readU8(self + 0xe8u);
    if (secondaryOnly && (state == 5u || state == 4u)) {
        return;
    }

    if (readU8(node + 0x08u) == 8u) {
        callVoid(0x04015294u, self + 0x30u, readU32(node + 0x1cu));
    } else {
        const u32 val = callU32(readU32(readPtr(resolved) + 0x14u), resolved);
        callVoid(0x04015294u, self + 0x30u, val);
    }
    const u8 nextState = readU8(self + 0xe8u);
    writeU32(self + 0x30u, 1u);
    writeU32(self + 0x40u, 0u);

    if (nextState == 5u && readU32(self + 0x08u) != 0u && readU32(self + 0x10u) != 0u) {
        botw::GuestLocal<be<u32>> selfPtr(toGuestAddr(self));
        callVoid(0x04071548u, readPtr(readPtr(self + 0x08u) + 0x70u), selfPtr.ptr(), 1u);
    }
}

u32 invokeNodeCallbackChain_03b5914c(u32 val_0, u8* node, s32 slotIdx, u32 val_3) {
    if (readU8(readPtr(node + 0x188u) + 0x120u) == 0u && readU8(node + 0x03u) == 0x3fu) {
        return 0u;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> ctx{};
    be<u32>* const ctxArr = ctx.ptr()->data();
    ctxArr[0] = toGuestAddr(node);
    ctxArr[1] = static_cast<u32>(slotIdx);
    ctxArr[2] = val_3;

    u8* cb = readPtr(node + 0x2b0u);
    if (cb != nullptr) {
        const u32 fn = readU32(cb + 0x14u);
        if (fn != 0u && callS32(fn, ctxArr) != 0) {
            return 1u;
        }
    }

    u8* const curNode = guestPtr(static_cast<u32>(ctxArr[0]));
    cb = readPtr(curNode + 0x2a8u);
    if (cb != nullptr) {
        const u32 fn = readU32(cb + 0x14u);
        if (fn != 0u && callS32(fn, ctxArr) != 0) {
            return 1u;
        }
    }

    cb = readPtr(curNode + 0x2acu);
    if (cb != nullptr) {
        const u32 fn = readU32(cb + 0x14u);
        if (fn != 0u && callS32(fn, ctxArr) != 0) {
            return 1u;
        }
    }

    u8* const slotVal = readPtr(node + slotIdx * 4 + 0x17cu);
    if (slotVal == nullptr) {
        callVoid(0x03b5b8e8u, node, 0x80u);
        return 0u;
    }

    callVoid(0x03b64f24u, slotVal);
    callVoid(0x03b58d34u, val_0, node, slotIdx, val_3);
    return 1u;
}

u32 initArchiveResourceReader_03c3c988(u8* self) {
    u8* reader = nullptr;
    if (readU32(self + 0x2c0u) == 0u) {
        const u8* const path = readPtr(self + 0x20u);
        if (path == nullptr) {
            reader = readPtr(self + 0x14u);
        } else if (readU8(path) == 0u) {
            reader = nullptr;
            writeU32(self + 0x14u, 0u);
        } else {
            reader = callPtr(readU32(readPtr(path + 0x04u) + 0x2cu), path, self + 0x18c4u, 0x200u,
                             readU32(self + 0x2c8u), readU32(self + 0x2ccu), readU32(self + 0x24u),
                             guestPtr(0x103dac20u));
            writePtr(self + 0x14u, reader);
        }

        if (reader == nullptr) {
            u8* const buf = self + 0x18c4u;
            reader = (toGuestAddr(buf) != 0u) ? callPtr(0x03c16a9cu, buf) : nullptr;
            writeU32(reader + 0x84u, readU32(self + 0x2d8u));
            if (callS32(0x03c15b9cu, reader, readU32(self + 0x2d0u), self + 0x40u,
                        guestPtr(0x103dc338u), readU32(self + 0x2d4u)) == 0) {
                return 0u;
            }
            if (callS32(readU32(readPtr(reader + 0x0cu) + 0x6cu), reader) != 0 &&
                readU32(self + 0x2c8u) != 0u && readU32(self + 0x2ccu) != 0u) {
                callVoid(0x03c16ba0u, reader);
            }
            writePtr(self + 0x14u, reader);
        }
    } else {
        u8* const buf = self + 0x18c4u;
        reader = (toGuestAddr(buf) != 0u)
                     ? callPtr(0x03c17020u, buf, readU32(self + 0x2c0u), readU32(self + 0x2c4u))
                     : nullptr;
        writePtr(self + 0x14u, reader);
    }

    writePtr(self + 0x00u, reader);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU16(self + 0x0cu, 0u);

    u8* const mgr = readGuestPtr(0x1047f26cu);
    if (mgr != nullptr && readU32(self + 0x1598u) == 0u) {
        writeU32(self + 0x1598u, callU32(readU32(readPtr(mgr) + 0x14u), mgr));
    }
    return 1u;
}

void configureSceneModeFlags_03a1147c(u8* self) {
    u8* const mgr = readGuestPtr(0x1047ec78u);
    const u32 modeBit = readU32(self + 0x318u) & 1u;
    writeU32(mgr + 0xf0u, (modeBit != 0u) ? 0x22u : 0x1du);
    writeU32(mgr + 0xf8u, readU32(mgr + 0xf8u) | 0x10u);

    u8* target = callPtr(0x030a0964u, self);
    if (readGuestU32(0x104863b0u) == 0u) {
        writeGuestU32(0x104863b0u, 1u);
        writeGuestU32(0x10490d48u, 0x10357ea4u);
    }
    if (target == nullptr ||
        callS32(readU32(readPtr(target) + 0x14u), target, guestPtr(0x10490d48u)) == 0) {
        target = nullptr;
    }

    const u32 subFlag = ((readU32(self + 0x318u) & 1u) != 0u) ? 0x41au : 0x1au;
    u8* sub0 = readPtr(target + 0x360u);
    if (readGuestU32(0x10485d84u) == 0u) {
        writeGuestU32(0x1049237cu, 0x10357dfcu);
        writeGuestU32(0x10485d84u, 1u);
    }
    if (sub0 == nullptr ||
        callS32(readU32(readPtr(sub0 + 0x08u) + 0x0cu), sub0, guestPtr(0x1049237cu)) == 0) {
        sub0 = nullptr;
    }
    callVoid(0x030a4a70u, sub0, subFlag);

    u8* sub1 = readPtr(target + 0x364u);
    if (readGuestU32(0x10485d84u) == 0u) {
        writeGuestU32(0x1049237cu, 0x10357dfcu);
        writeGuestU32(0x10485d84u, 1u);
    }
    if (sub1 == nullptr ||
        callS32(readU32(readPtr(sub1 + 0x08u) + 0x0cu), sub1, guestPtr(0x1049237cu)) == 0) {
        sub1 = nullptr;
    }
    callVoid(0x030a4a70u, sub1, subFlag);
}

u32 checkNodeBoundsOverlap_0413e0f0(u8* self, u8* nodeA, u8* nodeB) {
    u8* const delegate = readPtr(self + 0x130u);
    if (delegate != nullptr && readS32(nodeA) >= 0 && readS32(nodeB) >= 0) {
        return callU32(readU32(readPtr(delegate) + 0xbcu), delegate, nodeA, nodeB);
    }

    botw::GuestLocal<std::array<u8, 0x40u>> boxBuf{};
    u8* const boxA = boxBuf.ptr()->data();
    u8* const boxB = boxA + 0x20u;
    const u32 getBoundsFn = readU32(readPtr(self) + 0x94u);
    callVoid(getBoundsFn, self, nodeA, boxA);
    callVoid(getBoundsFn, self, nodeB, boxB);

    if (!(readF32(boxA + 0x00u) > readF32(boxB + 0x10u)) &&
        !(readF32(boxA + 0x04u) > readF32(boxB + 0x14u)) &&
        !(readF32(boxA + 0x08u) > readF32(boxB + 0x18u)) &&
        !(readF32(boxB + 0x00u) > readF32(boxA + 0x10u)) &&
        !(readF32(boxB + 0x04u) > readF32(boxA + 0x14u)) &&
        !(readF32(boxB + 0x08u) > readF32(boxA + 0x18u))) {
        return 1u;
    }
    return 0u;
}

BOTW_EXPORT(0x03c4cb34, &sead::buildTextVertexColorData_03c4cb34);
BOTW_EXPORT(0x03c772c4, &sead::resetCodecState_03c772c4);
BOTW_EXPORT(0x03c7b874, &sead::encodeCodecFrame_03c7b874);
BOTW_EXPORT(0x0406fe00, &sead::bindNodeParamValue_0406fe00);
BOTW_EXPORT(0x03b5914c, &sead::invokeNodeCallbackChain_03b5914c);
BOTW_EXPORT(0x03c3c988, &sead::initArchiveResourceReader_03c3c988);
BOTW_EXPORT(0x03a1147c, &sead::configureSceneModeFlags_03a1147c);
BOTW_EXPORT(0x0413e0f0, &sead::checkNodeBoundsOverlap_0413e0f0);

} // namespace sead
