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

[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool isOffsetGuestNull(const u8* base, u32 offset) {
    return static_cast<u32>(toGuestAddr(base) + offset) == 0u;
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 s32ToF64Sub(s32 val, f64 bias) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(flipped);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u32 floatToU32Ppc(f32 val, f32 twoPow31) {
    if (twoPow31 <= val) {
        return static_cast<u32>(ppcFctiwz(static_cast<f64>(val - twoPow31))) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(static_cast<f64>(val)));
}

[[maybe_unused]] inline u8* placementOrAlloc(u8* base, u32 offset, u32 size) {
    return isOffsetGuestNull(base, offset) ? callPtr(0x0308e578u, size) : (base + offset);
}

[[maybe_unused]] inline void initPairZero(u8* obj) {
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, 0u);
}

[[maybe_unused]] inline void initTripleZero(u8* obj) {
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x08u, 0u);
}

[[maybe_unused]] inline void initSafeStringPair(u8* buf, u32 strGuestAddr) {
    writeU32(buf + 0x00u, strGuestAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initFixedStringParam32(u8* base, u32 offset, u32 paramVtblAddr,
                                                    u32 strOuterVtblAddr, u32 paramInnerVtblAddr) {
    u8* const param = placementOrAlloc(base, offset, 0x38u);
    if (param == nullptr) {
        return;
    }
    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, paramVtblAddr);

    u8* const outer = placementOrAlloc(param, 0x0cu, 0x2cu);
    if (outer != nullptr) {
        u8* const inner = placementOrAlloc(outer, 0x00u, 0x0cu);
        if (inner != nullptr) {
            u8* const hdr = placementOrAlloc(inner, 0x00u, 0x08u);
            if (hdr != nullptr) {
                writeU32(hdr + 0x04u, 0x10263910u);
                writePtr(hdr + 0x00u, outer + 0x0cu);
            }
            writeU32(inner + 0x08u, 0x20u);
            writeU32(inner + 0x04u, 0x10263950u);
            callVoid(0x030b0fbcu, inner);
        }
        writeU32(outer + 0x04u, strOuterVtblAddr);
        writeU8(readPtr(outer + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(param + 0x10u, paramInnerVtblAddr);
}

[[maybe_unused]] inline void initFixedStringBuffer(u8* outer, u32 bufAllocSize, u32 strCap,
                                                   u32 subVtblAddr, u32 finalVtblAddr) {
    u8* const inner = placementOrAlloc(outer, 0x00u, bufAllocSize);
    if (inner == nullptr) {
        writeU32(outer + 0x04u, finalVtblAddr);
        return;
    }

    u8* const hdrParent = placementOrAlloc(inner, 0x00u, 0x0cu);
    if (hdrParent != nullptr) {
        u8* const hdr = placementOrAlloc(hdrParent, 0x00u, 0x08u);
        if (hdr != nullptr) {
            writeU32(hdr + 0x04u, 0x10263910u);
            writePtr(hdr + 0x00u, inner + 0x0cu);
        }
        writeU32(hdrParent + 0x08u, strCap);
        writeU32(hdrParent + 0x04u, 0x10263950u);
        callVoid(0x030b0fbcu, hdrParent);
    }
    writeU32(inner + 0x04u, subVtblAddr);
    writeU8(readPtr(inner + 0x00u), readGuestU8(0x10263a00u));
    writeU32(outer + 0x04u, finalVtblAddr);
}

[[maybe_unused]] inline void initFloatBounds4(u8* dst, u32 valAddr, u32 wAddr) {
    const u32 val = readGuestU32(valAddr);
    writeU32(dst + 0x00u, val);
    writeU32(dst + 0x04u, val);
    writeU32(dst + 0x08u, val);
    writeU32(dst + 0x0cu, readGuestU32(wAddr));
}

} // namespace

namespace sead {

u32 setupVideoStreamQueue03c9861c(u8* ctx, u8* track, u8* allocator) {
    if (track == nullptr) {
        return 0xff676984u;
    }

    u32 bitBudget = 0u;
    const u32 sampleRate = callU32(0x03c96578u, readPtr(ctx + 0x0cu));
    u32 bitrate = callU32(0x03c9adccu, track + 0x128u);

    u8* const inner = readPtr(readPtr(ctx + 0x18u));
    u8* const mgr = readPtr(inner + 0x4cu);
    const s32 tblIdx = callS32(0x03c936dcu, 1u);
    const u32 entryBase = readU32(readPtr(mgr + 0x50u) + static_cast<std::ptrdiff_t>(tblIdx) * 4);
    const u32 entryOff = entryBase + 0x128u;

    if (entryOff == 0u || readU32(guestPtr(entryBase + 0x180u)) != 0x61766331u) {
        if (bitrate == 0xffffffffu) {
            bitrate = 0x2ee00u;
        }
        const u32 width = callU32(0x03c9e2b0u, track);
        const u32 height = callU32(0x03c9e304u, track);
        const f64 bias = readGuestF64(0x103e4460u);
        const f64 mult = readGuestF64(0x103e4468u);
        const bool over =
            (mult * u32ToF64Sub(readU32(track + 0x2e8u), bias)) < u32ToF64Sub(sampleRate, bias);

        if ((width * height) < 0x6301u) {
            if (bitrate < 0xfa01u) {
                bitBudget = 0x28000u;
                if (over) {
                    bitBudget = (bitrate < 0x1f401u) ? 0x140000u : 0x500000u;
                }
            } else if (bitrate < 0x5dc01u) {
                bitBudget = 0xa0000u;
                if (over) {
                    bitBudget = (bitrate < 0x1f401u) ? 0x140000u : 0x500000u;
                }
            } else {
                bitBudget = 0x140000u;
                if (over) {
                    bitBudget = 0x500000u;
                }
            }
        } else {
            bitrate = 0x5dc00u;
            bitBudget = 0xa0000u;
            if (over) {
                bitBudget = 0x500000u;
            }
        }
    } else {
        u8* const subPtr = readPtr(readPtr(guestPtr(entryBase + 0x170u)));
        if (subPtr != nullptr) {
            bitBudget = callU32(0x03ca3b4cu, subPtr + 0x48u);
        }
    }

    u32 queueCap = 0u;
    if (readU8(readPtr(ctx + 0x18u) + 0x439u) == 0u) {
        const u64 scaled = callU64(0x04211b90u, static_cast<u64>(bitrate) * 11000ull, 1000ull);
        const u64 divided = callU64(0x04211b90u, scaled + static_cast<u64>(bitBudget), 8ull);
        queueCap = static_cast<u32>(divided);
        if ((divided >> 32u) == 0ull && queueCap < 1000u) {
            queueCap = 1000u;
        }
    }

    u8* queue = readPtr(ctx + 0x00u);
    if (queue == nullptr) {
        u8* const mem = callPtr(kCafeOsMemAllocFromAllocatorAddr, allocator, 0x30u);
        if (mem == nullptr) {
            return 0xff676981u;
        }
        u8* const ok = callPtr(0x03c9a80cu, 0x30u, mem);
        if (ok != nullptr) {
            queue = callPtr(0x03c9f4fcu, ok);
        }
        writePtr(ctx + 0x00u, queue);
        if (queue == nullptr) {
            callVoid(kCafeOsMemFreeToAllocatorAddr, allocator, mem);
            return 0xff676981u;
        }
    }

    return callU32(0x03c9f804u, queue, readU32(ctx + 0x28u) + 2u, queueCap, allocator);
}

u8* constructShaderScene03aee474(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2838u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> nameA{};
    initSafeStringPair(nameA.ptr()->data(), 0x1036e514u);
    callVoid(0x03ad3140u, self, nameA.ptr()->data(), 2u);

    writeU32(self + 0x20u, 0x1036e664u);
    writeU32(self + 0x18cu, 0x1036e654u);

    u8* const slot190 = placementOrAlloc(self, 0x190u, 0x08u);
    if (slot190 != nullptr) {
        initPairZero(slot190);
    }

    u8* const slot198 = placementOrAlloc(self, 0x198u, 0x0cu);
    if (slot198 != nullptr) {
        u8* const inner = placementOrAlloc(slot198, 0x00u, 0x0cu);
        if (inner != nullptr) {
            initTripleZero(inner);
        }
    }

    u8* const slot1a4 = placementOrAlloc(self, 0x1a4u, 0x10u);
    if (slot1a4 != nullptr) {
        u8* const inner = placementOrAlloc(slot1a4, 0x00u, 0x0cu);
        if (inner != nullptr) {
            writePtr(inner + 0x04u, inner);
            writeU32(inner + 0x08u, 0u);
            writePtr(inner + 0x00u, inner);
        }
        writeU32(slot1a4 + 0x0cu, 0xffffffffu);
    }

    callVoid(0x03aee3d8u, self + 0x1b4u);
    callVoid(0x03aee3d8u, self + 0x3e0u);
    callVoid(0x03aee3d8u, self + 0x60cu);
    callVoid(0x0420cbd8u, self + 0x838u, 0x20u, 0xd0u, 0x03af2068u);
    callVoid(0x0420cbd8u, self + 0x2238u, 3u, 0x130u, 0x03af21d8u);
    callVoid(0x03ad4ed0u, self + 0x25c8u);
    writeU32(self + 0x25e0u, 0x1036e4c8u);
    initFixedStringParam32(self, 0x25e4u, 0x1036e438u, 0x1036e1e8u, 0x1036e218u);

    callVoid(0x03ad4ed0u, self + 0x261cu);
    writeU32(self + 0x263cu, 0u);
    writeU32(self + 0x2634u, 0x1036e4c8u);
    writeU32(self + 0x2638u, readGuestU32(0x1036e510u));

    u8* const slot2640 = placementOrAlloc(self, 0x2640u, 0x0cu);
    if (slot2640 != nullptr) {
        u8* const inner = placementOrAlloc(slot2640, 0x00u, 0x0cu);
        if (inner != nullptr) {
            initTripleZero(inner);
        }
    }

    u8* const slot264c = placementOrAlloc(self, 0x264cu, 0x02u);
    if (slot264c != nullptr) {
        writeU16(slot264c, 0x2cu);
    }

    writeU8(self + 0x264eu, 0u);
    callVoid(0x03abd324u, self + 0x2650u);

    botw::GuestLocal<std::array<u8, 8>> nameB{};
    initSafeStringPair(nameB.ptr()->data(), 0x1036e51cu);
    callVoid(0x03b3f408u, self + 0x18cu, nameB.ptr()->data());
    writeU32(self + 0x1b0u, 0x648u);
    return self;
}

u8* constructLightObj03a64fa8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3c8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x10360ef8u);
    u8* const outer = placementOrAlloc(self, 0x04u, 0x8cu);
    if (outer != nullptr) {
        initFixedStringBuffer(outer, 0x8cu, 0x80u, 0x10360e38u, 0x10360e68u);
    }

    writeU32(self + 0x94u, 0u);
    writeU8(self + 0x90u, 1u);

    u8* const vec = placementOrAlloc(self, 0x98u, 0x0cu);
    if (vec != nullptr) {
        u8* const inner = placementOrAlloc(vec, 0x00u, 0x0cu);
        if (inner != nullptr) {
            const u32 val = readGuestU32(0x10360ec0u);
            writeU32(inner + 0x00u, val);
            writeU32(inner + 0x08u, val);
            writeU32(inner + 0x04u, val);
        }
    }

    u8* const pairA4 = placementOrAlloc(self, 0xa4u, 0x08u);
    if (pairA4 != nullptr) {
        initPairZero(pairA4);
    }

    writeU8(self + 0xb0u, 0u);
    writeU8(self + 0xb1u, 0xffu);
    writeU32(self + 0xb4u, readGuestU32(0x10360ec4u));
    writeU32(self + 0xacu, 0xffffffffu);
    writeU32(self + 0xb8u, readGuestU32(0x1054a51cu));
    writeU32(self + 0xbcu, readGuestU32(0x1054a520u));
    writeU32(self + 0xc0u, readGuestU32(0x1054a524u));
    writeU32(self + 0xc4u, readGuestU32(0x1054a528u));

    callVoid(0x03a73038u, self + 0xc8u);

    u8* const pair134 = placementOrAlloc(self, 0x134u, 0x08u);
    if (pair134 != nullptr) {
        initPairZero(pair134);
    }

    callVoid(0x03a82f34u, self + 0x13cu);
    callVoid(0x03a7e38cu, self + 0x2b8u);

    u8* const tri358 = placementOrAlloc(self, 0x358u, 0x0cu);
    if (tri358 != nullptr) {
        u8* const inner = placementOrAlloc(tri358, 0x00u, 0x0cu);
        if (inner != nullptr) {
            initTripleZero(inner);
        }
    }

    u8* const tri364 = placementOrAlloc(self, 0x364u, 0x0cu);
    if (tri364 != nullptr) {
        u8* const inner = placementOrAlloc(tri364, 0x00u, 0x0cu);
        if (inner != nullptr) {
            initTripleZero(inner);
        }
    }

    callVoid(0x03a83618u, self + 0x370u);
    callVoid(0x03a83618u, self + 0x39cu);
    callVoid(0x030b0e10u, self + 0x04u, guestPtr(0x10360ec8u), self);
    callVoid(readU32(readPtr(self + 0x08u) + 0x1cu), self + 0x04u);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeStringPair(nameStr.ptr()->data(), 0x10360edcu);
    callVoid(0x03b3f408u, self, nameStr.ptr()->data());
    return self;
}

s32 readMoofSampleChunk03caa26c(u8* self, u8* streamArg, u8* outSize, u8* outOffset,
                                const u8* outLimit) {
    botw::GuestLocal<std::array<u8, 8>> idxBuf{};
    writeU32(idxBuf.ptr()->data(), 0u);

    if (streamArg == nullptr || outSize == nullptr || outOffset == nullptr || outLimit == nullptr) {
        return -0x98967c;
    }

    if (readU32(self + 0x4cu) == 0u) {
        return -0x989678;
    }

    u8* curChunk = readPtr(self + 0x58u);
    if (curChunk != nullptr && readU32(self + 0x70u) == 0u) {
        const u32 releaseFn = readU32(readPtr(curChunk + 0x28u) + 0x1cu);
        callVoid(releaseFn, curChunk);
        callVoid(kCafeOsMemFreeToAllocatorAddr, readPtr(self + 0x04u), readPtr(self + 0x58u));
        writeU32(self + 0x58u, 0u);
        writeU32(readPtr(self + 0x30u) + 0x20u, 0u);
    }

    const s32 findRes = callS32(0x03cb616cu, self, 0x6d6f6f66u, 2u, idxBuf.ptr()->data());
    if (findRes < 0) {
        return -9999999;
    }

    const u32 slotIdx = readU32(idxBuf.ptr()->data());
    u8* const slotMeta = readPtr(self + 0x30u) + static_cast<std::ptrdiff_t>(slotIdx * 0xcu);
    u8* const nextChunk = readPtr(slotMeta + 0x08u);
    const u8 flag10 = readU8(nextChunk + 0x10u);
    writePtr(self + 0x58u, nextChunk);
    writeU32(slotMeta + 0x04u, 2u);

    u8* curArg = streamArg;
    if (flag10 == 0u) {
        const s32 initErr = callS32(0x03ca8ee8u, self, nextChunk, curArg);
        if (initErr != 0x1e8486) {
            return initErr;
        }
    } else {
        writeU32(outOffset + 0x00u, 0u);
        writeU32(outOffset + 0x04u, readU32(self + 0x80u));
    }

    u8* const parserCtx = readPtr(self + 0x4cu);
    if (readU32(parserCtx + 0x48u) != 0u && readU32(parserCtx + 0xa0u) == 0u) {
        return -0x989678;
    }

    u8* const activeChunk = readPtr(self + 0x58u);
    if (isOffsetGuestNull(activeChunk, 0x50u) || readU32(activeChunk + 0x58u) == 0u) {
        return -0x989678;
    }

    curArg = readPtr(activeChunk + 0x88u);
    const s32 trackIdx = callS32(0x03cac888u, readPtr(self + 0x48u), curArg, 0u);
    if (trackIdx != -1) {
        const u8* const trackInfo = callPtr(0x03ca90e4u, readPtr(self + 0x48u), trackIdx);
        if (readU32(outOffset + 0x00u) != 0u ||
            readU32(trackInfo + 0x00u) <= readU32(outOffset + 0x04u)) {
            return -0x989678;
        }
    }

    if (readPtr(self + 0x50u) != nullptr) {
        callVoid(0x03cb268cu, readPtr(self + 0x50u));
    }

    const s32 prepErr = callS32(0x03caccb0u, readPtr(self + 0x48u), curArg, readPtr(self + 0x04u));
    if (prepErr != 0) {
        return prepErr;
    }

    const s32 readErr = callS32(0x03cad2d8u, readPtr(self + 0x48u), self, curArg, outOffset,
                                outSize, readPtr(self + 0x04u));
    if (readErr < 0) {
        return readErr;
    }

    u8* const doneChunk = readPtr(self + 0x58u);
    const u32 chunkSize = readU32(doneChunk + 0x08u);
    writeU32(outSize, chunkSize - readU32(self + 0x70u));
    writeU32(self + 0x70u, 0u);

    const u64 prevOffset =
        (static_cast<u64>(readU32(outOffset + 0x00u)) << 32u) | readU32(outOffset + 0x04u);
    const u64 newOffset = prevOffset + static_cast<u64>(chunkSize);
    writeU32(outOffset + 0x00u, static_cast<u32>(newOffset >> 32u));
    writeU32(outOffset + 0x04u, static_cast<u32>(newOffset));

    if ((readS32(outLimit + 0x00u) == -1 && readS32(outLimit + 0x04u) == -1) ||
        readErr == 0x1e8486) {
        writeU32(outSize, 8u);
        return 0x1e8486;
    }
    return 0;
}

u8* constructEnvParamGroup039db97c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03ad4ed0u, self);

    u8* const slot1c = placementOrAlloc(self, 0x1cu, 0x08u);
    if (slot1c != nullptr) {
        initPairZero(slot1c);
    }

    u8* const slot24 = placementOrAlloc(self, 0x24u, 0x0cu);
    if (slot24 != nullptr) {
        initTripleZero(slot24);
    }

    u8* const slot30 = placementOrAlloc(self, 0x30u, 0x0cu);
    if (slot30 != nullptr) {
        initTripleZero(slot30);
    }

    initFixedStringParam32(self, 0x3cu, 0x103532dcu, 0x10353084u, 0x103530b4u);
    initFixedStringParam32(self, 0x74u, 0x103532dcu, 0x10353084u, 0x103530b4u);
    writeU32(self + 0xacu, 0u);
    return self;
}

u8* constructEnvScene039dbbb0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1454u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x039b329cu, self);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeStringPair(nameStr.ptr()->data(), 0x1035337cu);
    callVoid(0x03ad3140u, self + 0x1f0u, nameStr.ptr()->data(), 0u);

    writeU32(self + 0x380u, 0u);
    writeU32(self + 0x37cu, 0u);
    writeU32(self + 0x00u, 0x10353510u);
    writeU32(self + 0x388u, 0u);
    writeU32(self + 0x210u, 0x10353560u);
    writeU32(self + 0x384u, 0u);
    writeU32(self + 0x38cu, readGuestU32(0x10353370u));

    u8* const slot390 = placementOrAlloc(self, 0x390u, 0x02u);
    if (slot390 != nullptr) {
        writeU16(slot390, 0u);
    }

    writeU32(self + 0x394u, 0u);
    constructEnvParamGroup039db97c(self + 0x398u);

    u8* const slot448 = placementOrAlloc(self, 0x448u, 0x04u);
    if (slot448 != nullptr) {
        writeU32(slot448, 0u);
    }

    u8* const slot44c = placementOrAlloc(self, 0x44cu, 0x04u);
    if (slot44c != nullptr) {
        writeU32(slot44c, 0u);
    }

    u8* const slot450 = placementOrAlloc(self, 0x450u, 0x08u);
    if (slot450 != nullptr) {
        initPairZero(slot450);
    }

    callVoid(0x03b229c0u, self + 0x458u);

    u8* const slot11e4 = placementOrAlloc(self, 0x11e4u, 0x18u);
    if (slot11e4 != nullptr) {
        const u32 valA = readGuestU32(0x10353374u);
        const u32 valB = readGuestU32(0x10353378u);
        writeU32(slot11e4 + 0x04u, valA);
        writeU32(slot11e4 + 0x0cu, valB);
        writeU32(slot11e4 + 0x00u, valA);
        writeU32(slot11e4 + 0x10u, valB);
        writeU32(slot11e4 + 0x08u, valA);
        writeU32(slot11e4 + 0x14u, valB);
    }

    callVoid(0x03ad4ed0u, self + 0x11fcu);
    initFixedStringParam32(self, 0x1218u, 0x103532dcu, 0x10353084u, 0x103530b4u);
    writeU32(self + 0x1250u, 0u);
    callVoid(0x03abd324u, self + 0x1254u);

    u8* const slot143c = placementOrAlloc(self, 0x143cu, 0x08u);
    if (slot143c != nullptr) {
        initPairZero(slot143c);
    }

    u8* const slot1444 = placementOrAlloc(self, 0x1444u, 0x08u);
    if (slot1444 != nullptr) {
        initPairZero(slot1444);
    }

    u8* const slot144c = placementOrAlloc(self, 0x144cu, 0x08u);
    if (slot144c != nullptr) {
        initPairZero(slot144c);
    }

    return self;
}

u8* constructActorResObj03b88064(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x148u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03b952b4u, self);
    writeU32(self + 0x50u, 0x103c5464u);
    u8* const body = placementOrAlloc(self, 0x54u, 0xf0u);
    if (body == nullptr) {
        return self;
    }

    u8* const headBounds = placementOrAlloc(body, 0x00u, 0x10u);
    if (headBounds != nullptr) {
        initFloatBounds4(headBounds, 0x1027b338u, 0x1027b334u);
    }

    if (isOffsetGuestNull(body, 0x10u)) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (isOffsetGuestNull(body, 0x1cu)) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (isOffsetGuestNull(body, 0x28u)) {
        callVoid(0x0308e578u, 0x30u);
    }
    if (isOffsetGuestNull(body, 0x68u)) {
        callVoid(0x0308e578u, 0x08u);
    }
    if (isOffsetGuestNull(body, 0x70u)) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (isOffsetGuestNull(body, 0x84u)) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (isOffsetGuestNull(body, 0x94u)) {
        callVoid(0x0308e578u, 0x0cu);
    }
    if (isOffsetGuestNull(body, 0xa0u)) {
        callVoid(0x0308e578u, 0x0cu);
    }

    u8* const midBounds = placementOrAlloc(body, 0xacu, 0x10u);
    if (midBounds != nullptr) {
        initFloatBounds4(midBounds, 0x1027b338u, 0x1027b334u);
    }

    u8* const tailBounds = placementOrAlloc(body, 0xbcu, 0x10u);
    if (tailBounds != nullptr) {
        initFloatBounds4(tailBounds, 0x1027b338u, 0x1027b334u);
    }

    if (isOffsetGuestNull(body, 0xccu)) {
        callVoid(0x0308e578u, 0x0cu);
    }

    u8* const slotE4 = placementOrAlloc(body, 0xe4u, 0x04u);
    if (slotE4 != nullptr) {
        writeU32(slotE4, 0u);
    }

    u8* const slotE8 = placementOrAlloc(body, 0xe8u, 0x04u);
    if (slotE8 != nullptr) {
        writeU32(slotE8, 0u);
    }

    return self;
}

u32 mapAudioCodecId03c53d80(u8* outVal, u32 code, s32 altFlag) {
    u32 mapped = 0u;
    switch (code) {
    case 1u:
        mapped = static_cast<u32>(altFlag);
        break;
    case 2u:
        mapped = 2u;
        break;
    case 7u:
        mapped = 3u;
        break;
    case 8u:
        mapped = 5u;
        break;
    case 10u:
        mapped = 7u;
        break;
    case 0xbu:
        mapped = 8u;
        break;
    case 0x19u:
        mapped = 0x18u;
        break;
    case 0x1au:
        mapped = 9u;
        break;
    case 0x31u:
        mapped = 0x0cu;
        break;
    case 0x32u:
        mapped = 0x0du;
        break;
    case 0x33u:
        mapped = 0x0eu;
        break;
    case 0x34u:
        mapped = (altFlag != 0) ? 0x10u : 0x0fu;
        break;
    case 0x35u:
        mapped = 0x11u;
        break;
    case 0x41au:
        mapped = 0x14u;
        break;
    case 0x431u:
        mapped = 0x15u;
        break;
    case 0x432u:
        mapped = 0x16u;
        break;
    case 0x433u:
        mapped = 0x17u;
        break;
    default:
        return 0u;
    }

    writeU32(outVal, mapped);
    return 1u;
}

s32 resolveStreamTrack03c97940(u8* self, s32 mode, u32 fallbackTrack, u8* outType, u8* outTrack,
                               u8* outValid) {
    if (fallbackTrack == 0u || outType == nullptr || outTrack == nullptr || outValid == nullptr) {
        return -0x98967c;
    }

    s32 err = 0;
    u32 trackType = 0u;
    if (mode == 4) {
        trackType = callU32(0x03c97590u, self, readU32(self + 0x34u), readU32(self + 0x38u),
                            readU32(self + 0x3cu), outTrack);
    } else {
        trackType = callU32(0x03c97428u, self, readU32(self + 0x34u), readU32(self + 0x38u),
                            readU32(self + 0x3cu), outTrack);
    }
    writeU32(outType, trackType);

    u8* const selectedTrack = readPtr(outTrack);
    if (selectedTrack != nullptr && readU32(selectedTrack + 0x04u) != 0u) {
        return 0;
    }

    err = callS32(0x03c97854u, self, trackType, mode, outTrack);
    if (err == 0x40) {
        err = -1;
        writeU32(outValid, 0u);
    }

    const u32 curType = readU32(outType);
    if (curType == 1u) {
        writeU32(self + 0x34u, readU32(outTrack));
    } else if (curType == 2u) {
        writeU32(self + 0x38u, readU32(outTrack));
    } else if (curType == 3u) {
        writeU32(self + 0x3cu, readU32(outTrack));
    }

    if (mode == 4) {
        u8* const trk = readPtr(outTrack);
        if (trk == nullptr || readU32(trk + 0x04u) == 0u) {
            writeU32(outTrack, fallbackTrack);
        }
    } else {
        const u32 t1 = readU32(self + 0x34u);
        if (t1 == 0u || readU32(self + 0x38u) == 0u || readU32(self + 0x3cu) == 0u) {
            err = -1;
            writeU32(outValid, 0u);
        }
        if (mode == 0) {
            writeU32(outType, callU32(0x03c97428u, self, t1, readU32(self + 0x38u),
                                      readU32(self + 0x3cu), outTrack));
        }
    }

    return err;
}

void copyTileRegion03a83ac4(const u8* srcObj, u8* dstObj, s32 srcStartIdx, s32 srcEndIdx,
                            s32 dstIdx, u32 unusedArg, s32 layer, s32 row) {
    (void)unusedArg;

    const u8* const srcMetaBase = readPtr(readPtr(srcObj + 0x00u));
    const u8* const srcEndMeta = srcMetaBase + static_cast<std::ptrdiff_t>(srcEndIdx * 12);
    const u32 srcLayer =
        (layer == -1) ? static_cast<u32>(readU8(srcObj + 0x21u)) : static_cast<u32>(layer);
    const u32 srcBaseAddr =
        readU32(srcObj + 0x14u) +
        readU32(srcObj + 0x0cu) *
            (srcLayer * static_cast<u32>(readU16(srcObj + 0x24u)) + static_cast<u32>(row)) +
        readU32(srcObj + 0x18u);

    const u32 srcAddr =
        srcBaseAddr +
        static_cast<u32>(readU16(srcMetaBase + static_cast<std::ptrdiff_t>(srcStartIdx * 12) + 4));
    const u32 srcEndAddr =
        srcBaseAddr + static_cast<u32>(readU16(srcEndMeta + 0x04u)) +
        static_cast<u32>(readU16(srcEndMeta + 0x06u)) * 4u * readU32(srcEndMeta + 0x00u);
    const u32 copyBytes = srcEndAddr - srcAddr;

    const u32 dstStride = static_cast<u32>(readU16(dstObj + 0x24u));
    const u8* const dstMetaBase = readPtr(readPtr(dstObj + 0x00u));
    const u32 dstLayer =
        (layer == -1) ? static_cast<u32>(readU8(dstObj + 0x21u)) : static_cast<u32>(layer);
    const u32 dstAddr =
        readU32(dstObj + 0x14u) +
        readU32(dstObj + 0x0cu) * (dstLayer * dstStride + static_cast<u32>(row)) +
        readU32(dstObj + 0x18u) +
        static_cast<u32>(readU16(dstMetaBase + static_cast<std::ptrdiff_t>(dstIdx * 12) + 4));

    callVoid(kCafeOsBlockMoveAddr, guestPtr(dstAddr), guestPtr(srcAddr), copyBytes, 0u);
}

u8* allocPoolNode042561b8(u8* mgr, u32 field08, u32 field0c, u32 field10) {
    u8* block = readPtr(mgr + 0x20u);
    if (block == nullptr || readPtr(block + 0xc00u) == nullptr) {
        const u32 heapVtbl = readGuestU32(0x105baf54u);
        block = callPtr(readGuestU32(heapVtbl + 0x14u), guestPtr(0x105baf54u), 0xc10u);
        if (block == nullptr) {
            return nullptr;
        }

        u8* prevGroup = nullptr;
        u8* group = block + 0x900u;
        for (s32 i = 0; i < 4; ++i) {
            writePtr(group + 0x2a0u, prevGroup);
            writePtr(group + 0x120u, group + 0x180u);
            writePtr(group + 0x000u, group + 0x060u);
            writePtr(group + 0x1e0u, group + 0x240u);
            writePtr(group + 0x060u, group + 0x0c0u);
            writePtr(group + 0x0c0u, group + 0x120u);
            writePtr(group + 0x240u, group + 0x2a0u);
            writePtr(group + 0x180u, group + 0x1e0u);
            prevGroup = group;
            if (i < 3) {
                group -= 0x300u;
            }
        }

        writeU32(block + 0xc0cu, 0u);
        writePtr(block + 0xc00u, prevGroup);
        writeU32(block + 0xc04u, 0u);
        u8* const oldHead = readPtr(mgr + 0x20u);
        writePtr(block + 0xc08u, oldHead);
        writePtr(mgr + 0x20u, block);
        if (oldHead != nullptr) {
            writePtr(oldHead + 0xc04u, block);
        }
    }

    u8* const node = readPtr(block + 0xc00u);
    writePtr(block + 0xc00u, readPtr(node + 0x00u));
    writePtr(node + 0x50u, block);
    writeU32(block + 0xc0cu, readU32(block + 0xc0cu) + 1u);
    if (node == nullptr) {
        return nullptr;
    }

    callVoid(0x04211384u, node, 0x20u);
    callVoid(0x0420cbd8u, node + 0x20u, 3u, 0x0cu, 0x0425616cu);

    writeU32(node + 0x04u, 0u);
    u8* const prevActive = readPtr(mgr + 0x24u);
    writePtr(node + 0x00u, prevActive);
    if (prevActive != nullptr) {
        writePtr(prevActive + 0x04u, node);
    }
    writePtr(mgr + 0x24u, node);
    writeU32(mgr + 0x28u, readU32(mgr + 0x28u) + 1u);
    writeU16(node + 0x44u, 0u);
    writeU16(node + 0x46u, 0u);
    writeU32(node + 0x08u, field08);
    writeU32(node + 0x0cu, field0c);
    writeU32(node + 0x10u, field10);
    return node;
}

void destroyShaderGroup03b19ce0(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* items = readPtr(self + 0x194u);
    writeU32(self + 0x00u, 0x10371e98u);
    writeU32(self + 0x24u, 0x10371eb0u);

    if (items != nullptr) {
        s32 count = readS32(self + 0x190u);
        s32 idx = 0;
        u32 stride = 0u;
        while (idx < count) {
            u8* const item = items + stride;
            if (item != nullptr) {
                callVoid(0x03a77990u, item + 0x1400u, 2u);
                callVoid(0x03a774c4u, item + 0x12a8u, 2u);
                callVoid(0x03a75b14u, item + 0x1268u, 2u);
                callVoid(0x0420cd64u, item + 0xfb8u, 2u, 0x158u, 0x03a774c4u, 0u, 0u);
                callVoid(0x0420cd64u, item + 0xf38u, 2u, 0x40u, 0x03a75b14u, 0u, 0u);
                callVoid(0x03a77990u, item + 0xad0u, 2u);
                callVoid(0x03a774c4u, item + 0x978u, 2u);
                callVoid(0x03a75b14u, item + 0x938u, 2u);
                callVoid(0x03a774c4u, item + 0x660u, 2u);
                callVoid(0x03a75b14u, item + 0x620u, 2u);
                callVoid(0x03a83798u, item, 2u);
                count = readS32(self + 0x190u);
                items = readPtr(self + 0x194u);
            }
            ++idx;
            stride += 0x1708u;
        }

        u8* const heap = callPtr(0x030a9eb8u, readGuestU32(0x1046c8b0u));
        const u32 freeFn = readU32(readPtr(heap + 0x0cu) + 0x3cu);
        callVoid(freeFn, heap, readPtr(self + 0x194u));
        writeU32(self + 0x190u, 0u);
        writeU32(self + 0x194u, 0u);
    }

    u8* const inner = self + 0x19cu;
    callVoid(0x03abdcd4u, inner);
    if (!isOffsetGuestNull(self, 0x19cu)) {
        writeU32(self + 0x1a8u, 0x10371534u);
        writeU32(self + 0x1acu, 0x10371544u);
        callVoid(0x03abdcd4u, inner);
        callVoid(0x030a5ab4u, inner, 0u);
    }

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void updateCanvasBounds03b4dc0c(u8* self, const u8* sizeVec) {
    const f32 zero = readGuestF32(0x103a4cb0u);
    u8* bounds = readPtr(self + 0x7b4u);
    const f32 w = readF32(sizeVec + 0x00u);
    const f32 h = readF32(sizeVec + 0x04u);

    if (w != (readF32(bounds + 0x10u) - readF32(bounds + 0x08u)) ||
        h != (readF32(bounds + 0x14u) - readF32(bounds + 0x0cu))) {
        writeU32(self + 0x7e8u, readU32(self + 0x7e8u) | 0x100u);
        const f32 curW = readF32(sizeVec + 0x00u);
        const f32 curH = readF32(sizeVec + 0x04u);
        bounds = readPtr(self + 0x7b4u);

        f32 minX = zero;
        f32 maxX = curW;
        if (curW <= zero) {
            minX = curW;
            maxX = zero;
        }
        if (zero < curH) {
            writeF32(bounds + 0x08u, minX);
            writeF32(bounds + 0x0cu, zero);
            writeF32(bounds + 0x10u, maxX);
            writeF32(bounds + 0x14u, curH);
        } else {
            writeF32(bounds + 0x08u, minX);
            writeF32(bounds + 0x0cu, curH);
            writeF32(bounds + 0x10u, maxX);
            writeF32(bounds + 0x14u, zero);
        }
        writeF32(self + 0x7a8u, readF32(sizeVec + 0x00u));
        bounds = readPtr(self + 0x7b4u);
        writeF32(self + 0x7acu, readF32(sizeVec + 0x04u));
    }

    callVoid(0x030c40dcu, self + 0x7b8u, bounds);
    writeU32(self + 0x7dcu, readU32(self + 0x7c4u));
    writeU32(self + 0x7d8u, readU32(self + 0x7c0u));
    writeU32(self + 0x7d4u, readU32(self + 0x7bcu));
    writeU32(self + 0x7d0u, readU32(self + 0x7b8u));
    writeU32(self + 0x7e0u, readU32(self + 0x7c8u));

    u8* const mirror = readPtr(self + 0x08u);
    if (mirror != nullptr) {
        u8* const srcBounds = readPtr(self + 0x7b4u);
        writeU32(mirror + 0x00u, readU32(srcBounds + 0x00u));
        writeU32(mirror + 0x04u, readU32(srcBounds + 0x04u));
        u8* const srcBounds2 = readPtr(self + 0x7b4u);
        u8* const dstMirror = readPtr(self + 0x08u);
        writeU32(dstMirror + 0x08u, readU32(srcBounds2 + 0x08u));
        writeU32(dstMirror + 0x0cu, readU32(srcBounds2 + 0x0cu));
        writeU32(dstMirror + 0x10u, readU32(srcBounds2 + 0x10u));
        writeU32(dstMirror + 0x14u, readU32(srcBounds2 + 0x14u));
        writeU8(self + 0x81cu, 1u);
    }
}

void updateTextureRect03a9c5e0(u8* self, u8* ctx) {
    u8* const subTex = self + 0x184u;
    callVoid(0x02f4c3c0u, subTex, self + 0x31cu, static_cast<u32>(readU8(self + 0x22au)),
             static_cast<u32>(readU16(self + 0x228u)));

    const f64 bias = readGuestF64(0x10365fd8u);
    const f32 w = static_cast<f32>(s32ToF64Sub(readS32(self + 0x00u), bias));
    const f32 h = static_cast<f32>(s32ToF64Sub(readS32(self + 0x04u), bias));
    const f32 zero = readGuestF32(0x10365fe4u);

    writeF32(self + 0x2e0u, h);
    writeF32(self + 0x2dcu, w);
    writePtr(self + 0x2f8u, subTex);
    writeU32(self + 0x318u, 0u);

    f32 minX = zero;
    f32 maxX = w;
    if (w <= zero) {
        minX = w;
        maxX = zero;
    }

    if (zero < h) {
        writeF32(self + 0x2e4u, minX);
        writeF32(self + 0x2e8u, zero);
        writeF32(self + 0x2ecu, maxX);
        writeF32(self + 0x2f0u, h);
    } else {
        writeF32(self + 0x2e4u, minX);
        writeF32(self + 0x2e8u, h);
        writeF32(self + 0x2ecu, maxX);
        writeF32(self + 0x2f0u, zero);
    }

    botw::GuestLocal<std::array<u8, 28>> mtxBuf{};
    callVoid(0x030c078cu, self + 0x2dcu, ctx);
    callVoid(0x030c4190u, mtxBuf.ptr()->data(), self + 0x2dcu);
    callVoid(0x030c44ccu, mtxBuf.ptr()->data(), ctx, self + 0x2dcu);
    callVoid(0x03a775ecu, subTex, ctx);
}

void destroyRenderGroup03b280a4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* items = readPtr(self + 0x198u);
    writeU32(self + 0x00u, 0x10372c54u);
    writeU32(self + 0x04u, 0x10372c6cu);
    writeU32(self + 0x28u, 0x10372c7cu);

    if (items != nullptr) {
        s32 count = readS32(self + 0x194u);
        s32 idx = 0;
        u32 stride = 0u;
        while (idx < count) {
            u8* const item = items + stride;
            if (item != nullptr) {
                callVoid(0x03a83798u, item, 2u);
                count = readS32(self + 0x194u);
                items = readPtr(self + 0x198u);
            }
            ++idx;
            stride += 0x2cu;
        }

        u8* const heap = callPtr(0x030a9eb8u, readGuestU32(0x1046c8b0u));
        const u32 freeFn = readU32(readPtr(heap + 0x0cu) + 0x3cu);
        callVoid(freeFn, heap, readPtr(self + 0x198u));
        writeU32(self + 0x194u, 0u);
        writeU32(self + 0x198u, 0u);
    }

    u8* const inner = self + 0x1a0u;
    callVoid(0x03abdcd4u, inner);
    callVoid(0x0420cd64u, self + 0x6a4u, 2u, 0xb4u, 0x03a842bcu, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x3ecu, 2u, 0x15cu, 0x03a84994u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x3b4u, 2u, 0x1cu, 0x03b292dcu, 0u, 0u);

    if (!isOffsetGuestNull(self, 0x1a0u)) {
        writeU32(self + 0x1acu, 0x10372bd8u);
        writeU32(self + 0x1b0u, 0x10372be8u);
        callVoid(0x03abdcd4u, inner);
        callVoid(0x030a5ab4u, inner, 0u);
    }

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

s32 subdivideColorBoxes03c7f92c(u8* heapCtx, u8* boxes, s32 curCount, s32 maxCount) {
    while (curCount < maxCount) {
        u8* const srcBox = (maxCount < (curCount << 1)) ? callPtr(0x03c7f474u, boxes, curCount)
                                                        : callPtr(0x03c7f428u, boxes, curCount);
        if (srcBox == nullptr) {
            break;
        }

        u8* const dstBox = boxes + static_cast<std::ptrdiff_t>(curCount * 0x20);
        writeU32(dstBox + 0x04u, readU32(srcBox + 0x04u));
        writeU32(dstBox + 0x0cu, readU32(srcBox + 0x0cu));
        writeU32(dstBox + 0x14u, readU32(srcBox + 0x14u));
        writeU32(dstBox + 0x00u, readU32(srcBox + 0x00u));
        writeU32(dstBox + 0x08u, readU32(srcBox + 0x08u));
        writeU32(dstBox + 0x10u, readU32(srcBox + 0x10u));

        const s32 gSpan = (readS32(srcBox + 0x0cu) - readS32(srcBox + 0x08u)) * 12;
        const s32 rSpan = (readS32(srcBox + 0x04u) - readS32(srcBox + 0x00u)) * 16;
        const s32 bSpan = (readS32(srcBox + 0x14u) - readS32(srcBox + 0x10u)) * 8;

        s32 axis = 1;
        s32 bestSpan = gSpan;
        if (gSpan < rSpan) {
            bestSpan = rSpan;
            axis = 0;
        }
        if (bestSpan < bSpan) {
            axis = 2;
        }

        if (axis == 0) {
            const s32 mid = (readS32(srcBox + 0x00u) + readS32(srcBox + 0x04u)) / 2;
            writeS32(srcBox + 0x04u, mid);
            writeS32(dstBox + 0x00u, mid + 1);
        } else if (axis == 1) {
            const s32 mid = (readS32(srcBox + 0x08u) + readS32(srcBox + 0x0cu)) / 2;
            writeS32(srcBox + 0x0cu, mid);
            writeS32(dstBox + 0x08u, mid + 1);
        } else {
            const s32 mid = (readS32(srcBox + 0x10u) + readS32(srcBox + 0x14u)) / 2;
            writeS32(srcBox + 0x14u, mid);
            writeS32(dstBox + 0x10u, mid + 1);
        }

        callVoid(0x03c7f4b4u, heapCtx, srcBox);
        callVoid(0x03c7f4b4u, heapCtx, dstBox);
        ++curCount;
    }
    return curCount;
}

} // namespace sead

BOTW_EXPORT(0x03c9861c, &sead::setupVideoStreamQueue03c9861c);
BOTW_EXPORT(0x03aee474, &sead::constructShaderScene03aee474);
BOTW_EXPORT(0x03a64fa8, &sead::constructLightObj03a64fa8);
BOTW_EXPORT(0x03caa26c, &sead::readMoofSampleChunk03caa26c);
BOTW_EXPORT(0x039dbbb0, &sead::constructEnvScene039dbbb0);
BOTW_EXPORT(0x039db97c, &sead::constructEnvParamGroup039db97c);
BOTW_EXPORT(0x03b88064, &sead::constructActorResObj03b88064);
BOTW_EXPORT(0x03c53d80, &sead::mapAudioCodecId03c53d80);
BOTW_EXPORT(0x03c97940, &sead::resolveStreamTrack03c97940);
BOTW_EXPORT(0x03a83ac4, &sead::copyTileRegion03a83ac4);
BOTW_EXPORT(0x042561b8, &sead::allocPoolNode042561b8);
BOTW_EXPORT(0x03b19ce0, &sead::destroyShaderGroup03b19ce0);
BOTW_EXPORT(0x03b4dc0c, &sead::updateCanvasBounds03b4dc0c);
BOTW_EXPORT(0x03a9c5e0, &sead::updateTextureRect03a9c5e0);
BOTW_EXPORT(0x03b280a4, &sead::destroyRenderGroup03b280a4);
BOTW_EXPORT(0x03c7f92c, &sead::subdivideColorBoxes03c7f92c);
