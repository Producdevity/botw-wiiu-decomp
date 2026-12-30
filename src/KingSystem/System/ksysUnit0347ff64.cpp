// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

namespace {

constexpr u32 kAddrZeroF32 = 0x102c982cu;
constexpr u32 kAddrHalfF32 = 0x102c9830u;
constexpr u32 kAddrMinNormalF32 = 0x102c983cu;
constexpr u32 kAddrOneF32 = 0x102c9840u;
constexpr u32 kAddrEpsilonF32 = 0x102c9844u;
constexpr u32 kAddrPathMarginF32 = 0x102c9848u;

constexpr u32 kAddrNanInitFlag = 0x10485d38u;
constexpr u32 kAddrCachedNan = 0x10486b1cu;
constexpr u32 kAddrDefaultCostModifier = 0x10554f04u;
constexpr u32 kAddrMemoryRouter = 0x105baf54u;

constexpr u32 kFnResolvePathEndpoint = 0x0347b1d8u;
constexpr u32 kFnRunAStarPathSearch = 0x03e8d864u;
constexpr u32 kFnInitFindPathInput = 0x03e93af4u;
constexpr u32 kFnInitFindPathOutput = 0x03e93fc0u;
constexpr u32 kFnGetMediatorB = 0x03ef389cu;

constexpr u32 kInvalidKey = 0xffffffffu;
constexpr u32 kQuietNanBits = 0x7fc00000u;

template <u32 N> struct alignas(16) LocalStorage0347ff64 {
    std::array<u8, N> data{};
    u8* ptr() { return data.data(); }
};

inline u8 readU8(const u8* base, u32 offset) { return base[offset]; }

inline u32 readU32(const u8* base, u32 offset) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + offset));
}

inline f32 readF32(const u8* base, u32 offset) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(base + offset));
}

inline u8* readPtr(const u8* base, u32 offset) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(base + offset));
}

inline void writeU8(u8* base, u32 offset, u8 val) { base[offset] = val; }

inline void writeU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<be<u32>*>(base + offset) = val;
}

inline void writeF32(u8* base, u32 offset, f32 val) {
    *reinterpret_cast<be<f32>*>(base + offset) = val;
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(ptr));
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline f32 readGuestF32(u32 addr, f32 nativeFallback) {
#if BOTW_GUEST_LAYOUT
    (void)nativeFallback;
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return nativeFallback;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

inline void copyVec3Bits(u8* dst, u32 dstOff, const u8* src, u32 srcOff) {
    const u32 x = readU32(src, srcOff);
    const u32 y = readU32(src, srcOff + 4u);
    writeU32(dst, dstOff, x);
    writeU32(dst, dstOff + 4u, y);
    writeU32(dst, dstOff + 8u, readU32(src, srcOff + 8u));
}

inline void copyVec4Bits(u8* dst, u32 dstOff, const u8* src, u32 srcOff) {
    const u32 x = readU32(src, srcOff);
    const u32 y = readU32(src, srcOff + 4u);
    const u32 z = readU32(src, srcOff + 8u);
    const u32 w = readU32(src, srcOff + 12u);
    writeU32(dst, dstOff, x);
    writeU32(dst, dstOff + 4u, y);
    writeU32(dst, dstOff + 8u, z);
    writeU32(dst, dstOff + 12u, w);
}

inline u32 readLazyNanBits() {
    if (readGuestU32(kAddrNanInitFlag) == 0u) {
        writeGuestU32(kAddrCachedNan, kQuietNanBits);
        writeGuestU32(kAddrNanInitFlag, 1u);
    }
    return readGuestU32(kAddrCachedNan);
}

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 psRsqrtSafe(f32 sqLen, f32 minNormal, f32 one, f32 half) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sqLen)));
    const f32 cmp = static_cast<f32>(static_cast<f64>(sqLen) - static_cast<f64>(minNormal));
    const f32 estSq = static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(est));
    const f32 zero = static_cast<f32>(static_cast<f64>(minNormal) - static_cast<f64>(minNormal));
    const f32 err = static_cast<f32>(
        -std::fma(static_cast<f64>(sqLen), static_cast<f64>(estSq), -static_cast<f64>(one)));
    const f32 halfEst = static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(half));
    const f32 refined = fmadds(err, halfEst, est);
    return static_cast<f64>(cmp) >= 0.0 ? refined : zero;
}

inline u32 queryClosestFaceVec3(u8* navMeshMgr, u32 fnGetMediator, u32 xBits, u32 yBits, u32 zBits,
                                u32 zeroBits, u32 radiusBits, u8* outPos) {
    u8* mediator = callPtr(fnGetMediator, navMeshMgr);
    botw::GuestLocal<LocalStorage0347ff64<60u>> queryInput;
    u8* q = queryInput->ptr();
    writeU32(q, 0u, 0u);
    writeU32(q, 4u, kInvalidKey);
    writeU32(q, 8u, 0u);
    writeU32(q, 12u, 0u);
    writeU32(q, 16u, 0u);
    writeU32(q, 20u, 0u);
    writeU32(q, 32u, xBits);
    writeU32(q, 36u, yBits);
    writeU32(q, 40u, zBits);
    writeU32(q, 44u, zeroBits);
    writeU32(q, 48u, radiusBits);
    writeU32(q, 52u, radiusBits);
    writeU32(q, 56u, 0u);
    const u32 vfn = readU32(readPtr(mediator, 0u), 44u);
    return callU32(vfn, mediator, q, outPos);
}

} // namespace

u32 findNavMeshPath0347bd3c(u8* self, u8* navMeshMgr, const u8* startPos, u32 startFaceKey,
                            const u8* goalPos, u8* outResult, u8* outGoalFaceKey, u8* costModifier,
                            u32 userData, f32 searchRadius, f32 characterRadius) {
    (void)self;

    botw::GuestLocal<LocalStorage0347ff64<112u>> input;
    u8* in = input->ptr();
    callVoid(kFnInitFindPathInput, in);
    copyVec4Bits(in, 0u, startPos, 0u);
    writeU32(in, 32u, startFaceKey);

    if (startFaceKey == kInvalidKey) {
        if (outResult != nullptr) {
            const u32 nanBits = readLazyNanBits();
            writeU8(outResult, 48u, 0u);
            writeU32(outResult, 0u, nanBits);
            writeU32(outResult, 8u, nanBits);
            writeU32(outResult, 4u, nanBits);
        }
        return 0u;
    }

    const f32 zero = readGuestF32(kAddrZeroF32, 0.0f);
    const u32 zeroBits = std::bit_cast<u32>(zero);
    const u32 goalXBits = readU32(goalPos, 0u);
    const u32 goalYBits = readU32(goalPos, 4u);
    const u32 goalZBits = readU32(goalPos, 8u);
    const u32 searchRadBits = std::bit_cast<u32>(searchRadius);

    const u32 goalFaceKey = queryClosestFaceVec3(navMeshMgr, kFnGetMediatorB, goalXBits, goalYBits,
                                                 goalZBits, zeroBits, searchRadBits, in + 80u);
    writeU32(in, 96u, goalFaceKey);

    if (goalFaceKey == kInvalidKey) {
        if (outResult != nullptr) {
            copyVec3Bits(outResult, 0u, in, 0u);
            const u32 nanBits = readLazyNanBits();
            writeU8(outResult, 48u, 0u);
            writeU32(outResult, 16u, nanBits);
            writeU32(outResult, 20u, nanBits);
            writeU32(outResult, 12u, nanBits);
        }
        return 0u;
    }

    const f32 sx = readF32(in, 0u);
    const f32 sy = readF32(in, 4u);
    const f32 sz = readF32(in, 8u);
    const f32 sw = readF32(in, 12u);
    const f32 gx = readF32(in, 80u);
    const f32 gy = readF32(in, 84u);
    const f32 gz = readF32(in, 88u);
    const f32 gw = readF32(in, 92u);

    const f32 dx = static_cast<f32>(static_cast<f64>(gx) - static_cast<f64>(sx));
    const f32 dy = static_cast<f32>(static_cast<f64>(gy) - static_cast<f64>(sy));
    const f32 dz = static_cast<f32>(static_cast<f64>(gz) - static_cast<f64>(sz));
    const f32 dw = static_cast<f32>(static_cast<f64>(gw) - static_cast<f64>(sw));

    const f32 dxSq = static_cast<f32>(static_cast<f64>(dx) * static_cast<f64>(dx));
    const f32 dySq = static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(dy));
    const f32 dxzSq = fmadds(dz, dz, dxSq);
    const f32 lenSq = static_cast<f32>(static_cast<f64>(dxzSq) + static_cast<f64>(dySq));

    const f32 minNormal = readGuestF32(kAddrMinNormalF32, 1.1754943508222875e-38f);
    const f32 one = readGuestF32(kAddrOneF32, 1.0f);
    const f32 half = readGuestF32(kAddrHalfF32, 0.5f);
    const f32 eps = readGuestF32(kAddrEpsilonF32, 1.1920928955078125e-07f);

    const f32 invLen = psRsqrtSafe(lenSq, minNormal, one, half);
    const f32 dist = static_cast<f32>(static_cast<f64>(lenSq) * static_cast<f64>(invLen));

    botw::GuestLocal<LocalStorage0347ff64<16u>> dirVec;
    writeF32(dirVec->ptr(), 0u, static_cast<f32>(static_cast<f64>(dx) * static_cast<f64>(invLen)));
    writeF32(dirVec->ptr(), 4u, static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(invLen)));
    writeF32(dirVec->ptr(), 8u, static_cast<f32>(static_cast<f64>(dz) * static_cast<f64>(invLen)));
    writeF32(dirVec->ptr(), 12u, static_cast<f32>(static_cast<f64>(dw) * static_cast<f64>(invLen)));

    if (!(dist > eps)) {
        if (outResult != nullptr) {
            const u32 sxBits = readU32(in, 0u);
            const u32 syBits = readU32(in, 4u);
            const u32 szBits = readU32(in, 8u);
            writeU32(outResult, 0u, sxBits);
            writeU32(outResult, 4u, syBits);
            writeU32(outResult, 8u, szBits);
            writeU32(outResult, 12u, sxBits);
            writeU32(outResult, 16u, syBits);
            writeU32(outResult, 20u, szBits);
            writeU32(outResult, 24u, sxBits);
            writeU32(outResult, 28u, syBits);
            writeU32(outResult, 32u, szBits);
            writeU32(outResult, 36u, sxBits);
            writeU32(outResult, 40u, syBits);
            writeU32(outResult, 44u, szBits);
            writeU8(outResult, 48u, 1u);
        }
        return 1u;
    }

    const f32 margin = readGuestF32(kAddrPathMarginF32, 0.10000000149011612f);
    const f32 maxPathCost = static_cast<f32>(static_cast<f64>(fmadds(characterRadius, half, dist)) +
                                             static_cast<f64>(margin));
    writeF32(in, 48u, maxPathCost);
    copyVec4Bits(in, 16u, navMeshMgr, 16u);
    writeU8(in, 64u, 1u);
    writeU32(in, 40u, std::bit_cast<u32>(characterRadius));
    writeU32(in, 44u, userData);
    writeU32(in, 60u,
             costModifier != nullptr ? toGuestAddr(costModifier) : kAddrDefaultCostModifier);

    botw::GuestLocal<LocalStorage0347ff64<80u>> output;
    u8* out = output->ptr();
    callVoid(kFnInitFindPathOutput, out);

    const u32 findResult = callU32(kFnRunAStarPathSearch, dirVec->ptr(), in + 80u, readU32(in, 96u),
                                   readPtr(navMeshMgr, 32u), in, out);
    u8 found = (findResult == 9u) ? 1u : 0u;
    botw::GuestLocal<LocalStorage0347ff64<4u>> foundFlag;
    writeU8(foundFlag->ptr(), 0u, found);

    if (findResult == 6u) {
        const u32 nanBits = readLazyNanBits();
        if (outResult != nullptr) {
            copyVec3Bits(outResult, 0u, in, 0u);
            copyVec3Bits(outResult, 12u, in, 80u);
            copyVec3Bits(outResult, 24u, out, 64u);
            writeU32(outResult, 36u, nanBits);
            writeU32(outResult, 40u, nanBits);
            writeU32(outResult, 44u, nanBits);
            writeU8(outResult, 48u, found);
        }
    } else if (outResult != nullptr) {
        const f32 dirX = readF32(dirVec->ptr(), 0u);
        const f32 dirZ = readF32(dirVec->ptr(), 8u);
        const f32 dirW = readF32(dirVec->ptr(), 12u);

        const f32 xSq = static_cast<f32>(static_cast<f64>(dirX) * static_cast<f64>(dirX));
        const f32 zeroSq = static_cast<f32>(static_cast<f64>(zero) * static_cast<f64>(zero));
        const f32 xzSum = fmadds(dirZ, dirZ, xSq);
        const f32 xzSq = static_cast<f32>(static_cast<f64>(xzSum) + static_cast<f64>(zeroSq));

        botw::GuestLocal<LocalStorage0347ff64<16u>> normDir;
        u8* searchDirArg = nullptr;
        if (-xzSq < zero) {
            const f32 invXz = psRsqrtSafe(xzSq, minNormal, one, half);
            writeF32(normDir->ptr(), 0u,
                     static_cast<f32>(static_cast<f64>(dirX) * static_cast<f64>(invXz)));
            writeF32(normDir->ptr(), 4u,
                     static_cast<f32>(static_cast<f64>(zero) * static_cast<f64>(invXz)));
            writeF32(normDir->ptr(), 8u,
                     static_cast<f32>(static_cast<f64>(dirZ) * static_cast<f64>(invXz)));
            writeF32(normDir->ptr(), 12u,
                     static_cast<f32>(static_cast<f64>(dirW) * static_cast<f64>(invXz)));
            searchDirArg = normDir->ptr();
        }

        botw::GuestLocal<LocalStorage0347ff64<12u>> resolvedPos;
        callVoid(kFnResolvePathEndpoint, resolvedPos->ptr(), foundFlag->ptr(), navMeshMgr, in, out,
                 searchDirArg);
        found = readU8(foundFlag->ptr(), 0u);

        copyVec3Bits(outResult, 0u, in, 0u);
        copyVec3Bits(outResult, 12u, in, 80u);
        copyVec3Bits(outResult, 24u, out, 64u);
        copyVec3Bits(outResult, 36u, resolvedPos->ptr(), 0u);
        writeU8(outResult, 48u, found);
    } else {
        callVoid(kFnResolvePathEndpoint, static_cast<u8*>(nullptr), foundFlag->ptr(), navMeshMgr,
                 in, out, static_cast<u8*>(nullptr));
        found = readU8(foundFlag->ptr(), 0u);
    }

    if (outGoalFaceKey != nullptr) {
        writeU32(outGoalFaceKey, 0u, readU32(out, 44u));
    }

    u8* router = guestPtr(kAddrMemoryRouter);

    const u32 capFlags2 = readU32(out, 32u);
    writeU32(out, 28u, 0u);
    if ((capFlags2 & 0x80000000u) == 0u) {
        const u32 vfn = readU32(readPtr(router, 0u), 44u);
        callVoid(vfn, router, readPtr(out, 24u), capFlags2 << 4);
    }
    writeU32(out, 32u, 0x80000000u);
    writeU32(out, 24u, 0u);

    const u32 capFlags1 = readU32(out, 20u);
    writeU32(out, 16u, 0u);
    if ((capFlags1 & 0x80000000u) == 0u) {
        const u32 vfn = readU32(readPtr(router, 0u), 44u);
        callVoid(vfn, router, readPtr(out, 12u), capFlags1 << 2);
    }
    writeU32(out, 20u, 0x80000000u);
    writeU32(out, 12u, 0u);

    const u32 capFlags0 = readU32(out, 8u);
    writeU32(out, 4u, 0u);
    if ((capFlags0 & 0x80000000u) == 0u) {
        const u32 vfn = readU32(readPtr(router, 0u), 44u);
        callVoid(vfn, router, readPtr(out, 0u), capFlags0 << 2);
    }

    return static_cast<u32>(found);
}
BOTW_EXPORT(0x0347bd3c, &findNavMeshPath0347bd3c);

} // namespace ksys
