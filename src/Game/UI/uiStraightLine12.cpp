#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline s64 readS64(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s64>(*reinterpret_cast<const be<s64>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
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

template <typename... Args> [[maybe_unused]] inline void tailCallVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline f64 packedUintToDouble(u32 lowWord) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(lowWord);
    return std::bit_cast<f64>(bits);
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

[[maybe_unused]] inline f32 ppcFsel(f32 cond, f32 posOrZero, f32 negOrNan) {
    return cond >= 0.0f ? posOrZero : negOrNan;
}

[[maybe_unused]] inline void copyWords(u8* dst, const u8* src, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

[[maybe_unused]] inline void writeGuestSafeString(u8* dst, u32 cstrAddr) {
    writeU32(dst + 0x00u, cstrAddr);
    writeU32(dst + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initStackStringSlot(u8* dst) {
    writeU8(dst + 0x00u, 0u);
    writeU32(dst + 0x04u, 0u);
    writeU8(dst + 0x08u, 0u);
}

[[maybe_unused]] inline u32 runBasicRaycastQuery(u32 initFnAddr, const u8* posA, const u8* posB,
                                                 u8* outHitPos, u8* outNormal, u8* outExtra) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* vecA = base + 0x04u;
    u8* vecB = base + 0x10u;
    u8* query = base + 0x1cu;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(initFnAddr, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

[[maybe_unused]] inline u32 runMaskedRaycastQuery(u32 initFnAddr, const u8* posA, const u8* posB,
                                                  u32 mask, u8* outHitPos, u8* outNormal,
                                                  u8* outExtra) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* vecA = base + 0x04u;
    u8* vecB = base + 0x10u;
    u8* query = base + 0x1cu;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(initFnAddr, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    writeU32(query + 0x54u, mask);
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

[[maybe_unused]] inline void transformVecByProjMtx(const u8* mtx, u8* outVec, const u8* inVec) {
    const f32 vx = readF32(inVec + 0x00u);
    const f32 vy = readF32(inVec + 0x04u);
    const f32 vz = readF32(inVec + 0x08u);

    const f32 w0 = readF32(mtx + 0x34u) * vy;
    const f32 w1 = std::fmaf(readF32(mtx + 0x30u), vx, w0);
    const f32 w2 = std::fmaf(readF32(mtx + 0x38u), vz, w1);
    const f32 w = w2 + readF32(mtx + 0x3cu);

    const f32 x0 = readF32(mtx + 0x04u) * vy;
    const f32 x1 = std::fmaf(readF32(mtx + 0x00u), vx, x0);
    const f32 x2 = std::fmaf(readF32(mtx + 0x08u), vz, x1);
    const f32 xSum = x2 + readF32(mtx + 0x0cu);

    const f32 y0 = readF32(mtx + 0x14u) * vy;
    const f32 y1 = std::fmaf(readF32(mtx + 0x10u), vx, y0);
    const f32 y2 = std::fmaf(readF32(mtx + 0x18u), vz, y1);
    const f32 ySum = y2 + readF32(mtx + 0x1cu);

    const f32 z0 = readF32(mtx + 0x24u) * vy;
    const f32 z1 = std::fmaf(readF32(mtx + 0x20u), vx, z0);
    const f32 z2 = std::fmaf(readF32(mtx + 0x28u), vz, z1);
    const f32 zSum = z2 + readF32(mtx + 0x2cu);

    const f32 invW = readGuestF32(0x1027b494u) / w;
    writeF32(outVec + 0x00u, xSum * invW);
    writeF32(outVec + 0x04u, ySum * invW);
    writeF32(outVec + 0x08u, zSum * invW);
}

[[maybe_unused]] inline void applyMtxTranslationOffset(u8* outMtx, const u8* inMtx, const u8* vec) {
    const f32 vx = readF32(vec + 0x00u);
    const f32 vy = readF32(vec + 0x04u);
    const f32 vz = readF32(vec + 0x08u);

    for (u32 row = 0; row < 3u; ++row) {
        const u32 off = row * 16u;
        const f32 m0 = readF32(inMtx + off + 0x00u);
        const f32 m1 = readF32(inMtx + off + 0x04u);
        const f32 m2 = readF32(inMtx + off + 0x08u);
        const f32 m3 = readF32(inMtx + off + 0x0cu);
        writeF32(outMtx + off + 0x00u, m0);
        writeF32(outMtx + off + 0x04u, m1);
        writeF32(outMtx + off + 0x08u, m2);
        const f32 t0 = m1 * vy;
        const f32 t1 = std::fmaf(m0, vx, t0);
        const f32 t2 = std::fmaf(m2, vz, t1);
        writeF32(outMtx + off + 0x0cu, t2 + m3);
    }
}

} // namespace

namespace uking::ui {

u32 queryActorNamedSlot_02b3ff34(u8* actor, u8* acc, u8* key) {
    if (actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU8(str + 0x00u, 0u);
    writeU32(str + 0x04u, 0u);
    callVoid(0x031f9dc0u, str, actor);
    writeU8(str + 0x08u, 0u);

    const s32 found = callS32(0x0339c0e0u, readGuestF32(0x101ae080u), str, acc, 1u);
    if (found == 0) {
        callVoid(0x031f9d70u, str, 2u);
        return 0u;
    }
    const u32 result = callU32(0x02b3fb5cu, actor, key);
    callVoid(0x031f9d70u, str, 2u);
    return result;
}

u8 checkSegmentNoWorldHit_02b6227c(const u8* startPos, const u8* endPos) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* vals = base + 0x00u;
    u8* query = base + 0x1cu;

    writeU32(vals + 0x00u, 15u);
    callVoid(0x034cc1f8u, query, 0u, vals + 0x00u);
    writeU32(vals + 0x04u, 0u);
    callVoid(0x034c9b4cu, query, vals + 0x04u);
    writeU32(vals + 0x08u, 8u);
    callVoid(0x034c9b4cu, query, vals + 0x08u);
    writeU32(vals + 0x0cu, 10u);
    callVoid(0x034c9b4cu, query, vals + 0x0cu);
    writeU32(vals + 0x10u, 2u);
    callVoid(0x034c9b4cu, query, vals + 0x10u);
    writeU32(vals + 0x14u, 12u);
    callVoid(0x034c9b4cu, query, vals + 0x14u);
    writeU32(vals + 0x18u, 4u);
    callVoid(0x034c9b4cu, query, vals + 0x18u);

    callVoid(0x034c9df4u, query, startPos, endPos);
    const u32 hit = callU32(0x034cc2ccu, query, 0u);
    callVoid(0x034cc278u, query, 2u);
    return static_cast<u8>((hit ^ 1u) & 0xffu);
}

u32 raycastActorFilteredA_02b676c4(const u8* posA, const u8* posB, u32 mask, u8* actor,
                                   u8* outHitPos, u8* outNormal, u8* outExtra) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* vecA = base + 0x04u;
    u8* vecB = base + 0x10u;
    u8* query = base + 0x1cu;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(0x033a57e4u, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    writeU32(query + 0x54u, mask);
    if (actor != nullptr) {
        const u32 filter = callU32(0x02b6768cu, actor, 0u);
        if (filter != 0u) {
            writeU32(query + 0x18u, filter);
        }
    }
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

void initUiDrawStaticConfig_0309170c() {
    const u32 c798 = readGuestU32(0x1025e798u);
    const u32 c83c = readGuestU32(0x1025e83cu);
    const u32 c858 = readGuestU32(0x1025e858u);
    const u32 c85c = readGuestU32(0x1025e85cu);
    const u32 c860 = readGuestU32(0x1025e860u);
    const u32 c864 = readGuestU32(0x1025e864u);
    const u32 c868 = readGuestU32(0x1025e868u);
    const u32 c86c = readGuestU32(0x1025e86cu);
    const u32 c870 = readGuestU32(0x1025e870u);
    const u32 c874 = readGuestU32(0x1025e874u);

    writeGuestU32(0x105495f0u, c798);
    writeGuestU32(0x105495f4u, c868);
    writeGuestU32(0x105495c0u, c85c);
    writeGuestU32(0x105495c4u, c860);
    writeGuestU32(0x105495c8u, c85c);
    writeGuestU32(0x105495f8u, c798);
    writeGuestU32(0x105495fcu, c858);
    writeGuestU32(0x105495d0u, c798);
    writeGuestU32(0x105495e0u, c798);
    writeGuestU32(0x105495d4u, c83c);
    writeGuestU32(0x105495d8u, c798);
    writeGuestU32(0x10549610u, c858);
    writeGuestU32(0x10549614u, c858);
    writeGuestU32(0x10549618u, c858);
    writeGuestU32(0x105495ccu, c858);
    writeGuestU32(0x105495dcu, c858);
    writeGuestU32(0x105495e4u, c864);
    writeGuestU32(0x105495e8u, c798);
    writeGuestU32(0x10549624u, 0x10263910u);
    writeGuestU32(0x105495ecu, c858);
    writeGuestU32(0x10549620u, 0x1025e878u);
    writeGuestU32(0x10549600u, c86c);
    writeGuestU32(0x10549604u, c870);
    writeGuestU32(0x10549608u, c86c);
    writeGuestU32(0x1054961cu, c874);
    writeGuestU32(0x1054960cu, c858);

    tailCallVoid(0x0308f754u, guestPtr(0x10549628u));
}

u32 raycastWorldLayer13_02b66684(const u8* posA, const u8* posB, u8* outHitPos, u8* outNormal,
                                 u8* outExtra) {
    botw::GuestLocal<std::array<u8, 188>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* layerPtr = base + 0x04u;
    u8* vecA = base + 0x08u;
    u8* vecB = base + 0x14u;
    u8* query = base + 0x20u;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(0x033a5600u, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    writeU32(layerPtr, 13u);
    callVoid(0x034c9d94u, query, layerPtr);
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

u32 raycastActorFilteredB_02b67a70(const u8* posA, const u8* posB, u32 mask, u8* actor,
                                   u8* outHitPos, u8* outNormal, u8* outExtra) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* vecA = base + 0x04u;
    u8* vecB = base + 0x10u;
    u8* query = base + 0x1cu;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(0x033a5600u, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    writeU32(query + 0x54u, mask);
    const u32 filter = callU32(0x02b6768cu, actor, 0u);
    if (filter != 0u) {
        writeU32(query + 0x18u, filter);
    }
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

void updateActorMotionParams_02b96a38(u8* self) {
    callVoid(0x02b96860u);
    callVoid(0x02b969b0u, self);
    callVoid(0x02b969d4u);
    callVoid(0x02b96a1cu, self);

    callVoid(0x02e58b94u, readF32(readPtr(self + 0x198u)), readF32(readPtr(self + 0x19cu)),
             self + 0xb4u, self + 0xb8u);
    writeF32(self + 0x1c8u, callF32(0x02e58aacu, readF32(readPtr(self + 0x14cu))));
    writeF32(self + 0x1ccu, callF32(0x02e58b64u, readF32(readPtr(self + 0x150u))));
    writeF32(self + 0x1d0u, callF32(0x02e58b1cu, readF32(readPtr(self + 0x178u))));
    writeF32(self + 0x1d4u, callF32(0x02e58b34u, readF32(readPtr(self + 0x1a8u))));
    callVoid(0x02e58b94u, readF32(readPtr(self + 0x1a0u)), readF32(readPtr(self + 0x1a4u)),
             self + 0x1d8u, self + 0x1dcu);

    const f32 defVal = readGuestF32(0x101b3250u);
    const f32 a = readF32(readPtr(self + 0x1acu));
    writeF32(self + 0xe4u, ppcFsel(a, a, defVal));
    const f32 b = readF32(readPtr(self + 0x1b0u));
    writeF32(self + 0xe8u, ppcFsel(b, b, defVal));
    const f32 c = readF32(readPtr(self + 0x1b4u));
    writeF32(self + 0xecu, ppcFsel(c, c, defVal));
}

u8* constructActorActionBase_02bac440(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02ba8bf0u, self, param);
    writeU32(self + 0x0cu, 0x101b61b0u);
    writeU32(self + 0x14u, 0x101b61a0u);
    callVoid(0x02e53680u, self + 0x28u);

    const u32 defBits = readGuestU32(0x101b6100u);
    writeU8(self + 0xbdu, 2u);
    writeU32(self + 0x80u, defBits);
    writeU32(self + 0x6cu, defBits);
    writeU32(self + 0xb8u, 0u);
    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0x9cu, 0u);
    writeU32(self + 0x88u, 0u);
    writeU32(self + 0x64u, defBits);
    writeU32(self + 0x8cu, 0u);
    writeU32(self + 0x74u, defBits);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0x90u, 0u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x70u, defBits);
    writeU32(self + 0xa4u, 0u);
    writeU8(self + 0xbcu, 0u);
    writeU32(self + 0xb4u, 0u);
    writeU32(self + 0x60u, defBits);
    writeU32(self + 0x84u, 0u);
    writeU8(self + 0xbeu, 2u);
    writeU32(self + 0x7cu, defBits);
    writeU32(self + 0x78u, defBits);
    writeU32(self + 0xb0u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0x94u, 0u);
    writeU32(self + 0x68u, defBits);
    return self;
}

void updateActorCurveParams_02bd01a8(u8* self) {
    writeF32(self + 0x180u, callF32(0x02e58b64u, readF32(readPtr(self + 0x11cu))));
    writeF32(self + 0x184u, callF32(0x02e58b64u, readF32(readPtr(self + 0x120u))));
    writeF32(self + 0x188u, callF32(0x02e58b64u, readF32(readPtr(self + 0x124u))));
    writeF32(self + 0x18cu, callF32(0x02e58b64u, readF32(readPtr(self + 0x128u))));
    writeF32(self + 0x190u, callF32(0x02e58b64u, readF32(readPtr(self + 0x14cu))));
    writeF32(self + 0x194u, callF32(0x02e58b64u, readF32(readPtr(self + 0x150u))));
    writeF32(self + 0x198u, callF32(0x02e58b64u, readF32(readPtr(self + 0x154u))));
    writeF32(self + 0x19cu, callF32(0x02e58b64u, readF32(readPtr(self + 0x158u))));

    const f32 minVal = readGuestF32(0x101b9db0u);
    const f32 valA = readF32(readPtr(self + 0x174u));
    writeF32(self + 0x1a0u, ppcFsel(valA, valA, minVal));

    f32 valB = readF32(readPtr(self + 0x178u));
    if (valB < minVal) {
        writeF32(self + 0x1a4u, minVal);
        return;
    }
    const f32 maxVal = readGuestF32(0x101b9db8u);
    if (valB > maxVal) {
        valB = maxVal;
    }
    writeF32(self + 0x1a4u, valB);
}

void resetPlayerControlState_02d8ae1c(u8* self) {
    const u32 c59c = readGuestU32(0x101e759cu);
    const u32 c598 = readGuestU32(0x101e7598u);

    writeU32(self + 0x19b4u, 0u);
    writeU32(self + 0x840u, readU32(self + 0x840u) & 0xfffffdffu);
    writeU32(self + 0x854u, readU32(self + 0x854u) & 0xffff7fffu);
    writeU32(self + 0x850u, readU32(self + 0x850u));
    writeU32(self + 0x1778u, c598);
    writeU32(self + 0x83cu, readU32(self + 0x83cu) | 0x40000000u);
    writeU32(self + 0x177cu, c598);
    writeU32(self + 0x1780u, c59c);

    botw::GuestLocal<std::array<u8, 64>> argBuf;
    u8* buf = argBuf.ptr()->data();
    writeU32(buf + 0x00u, 0xffffffffu);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, c598);
    writeU32(buf + 0x0cu, c598);
    writeU32(buf + 0x10u, c598);
    writeU32(buf + 0x14u, c598);
    writeU32(buf + 0x18u, c598);
    writeU32(buf + 0x1cu, c598);

    callVoid(0x0378dca0u, buf + 0x20u);
    const u32 c594 = readGuestU32(0x101e7594u);
    writeU32(buf + 0x2cu, c594);
    writeU32(buf + 0x30u, c594);
    writeU32(buf + 0x34u, 0xffffffffu);
    writeU8(buf + 0x38u, 0u);
    writeU32(buf + 0x3cu, 0u);
    writeU32(buf + 0x00u, 3u);

    callVoid(0x0294caa0u, self, 2u, buf);
    callVoid(0x0378da14u, buf + 0x20u);
}

void buildPerspectiveMatrix_030c2104(const u8* self, u8* outMtx) {
    const f32 one = readGuestF32(0x1027b494u);
    const f32 zero = readGuestF32(0x1027b490u);
    const f32 nearVal = readF32(self + 0x94u);
    const f32 invW = one / (readF32(self + 0xa8u) - readF32(self + 0xa4u));

    writeF32(outMtx + 0x04u, zero);
    writeF32(outMtx + 0x00u, (nearVal + nearVal) * invW);
    writeF32(outMtx + 0x0cu, zero);
    writeF32(outMtx + 0x08u, (readF32(self + 0xa4u) + readF32(self + 0xa8u)) * invW);

    const f32 top = readF32(self + 0x9cu);
    const f32 bot = readF32(self + 0xa0u);
    writeF32(outMtx + 0x10u, zero);
    const f32 invH = one / (top - bot);
    const f32 nearY = readF32(self + 0x94u);
    writeF32(outMtx + 0x14u, (nearY + nearY) * invH);
    writeF32(outMtx + 0x1cu, zero);
    writeF32(outMtx + 0x18u, (readF32(self + 0x9cu) + readF32(self + 0xa0u)) * invH);

    const f32 zNear = readF32(self + 0x94u);
    const f32 zFar = readF32(self + 0x98u);
    writeF32(outMtx + 0x20u, zero);
    writeF32(outMtx + 0x24u, zero);
    const f32 invD = one / (zFar - zNear);
    const f32 negOne = readGuestF32(0x1027b4ccu);
    writeF32(outMtx + 0x28u, -((readF32(self + 0x98u) + readF32(self + 0x94u)) * invD));

    const f32 zf = readF32(self + 0x98u);
    const f32 zn = readF32(self + 0x94u);
    writeF32(outMtx + 0x38u, negOne);
    writeF32(outMtx + 0x34u, zero);
    writeF32(outMtx + 0x30u, zero);
    writeF32(outMtx + 0x3cu, zero);
    writeF32(outMtx + 0x2cu, -(((zf + zf) * zn) * invD));
}

void projectVectorLocal_030c2c78(const u8* self, u8* outVec, const u8* inVec) {
    botw::GuestLocal<std::array<u8, 64>> mtxBuf;
    u8* mtx = mtxBuf.ptr()->data();
    callVoid(0x030c2fdcu, mtx, self + 0x94u);
    transformVecByProjMtx(mtx, outVec, inVec);
}

u32 raycastWorldLayerA_02b675a0(const u8* posA, const u8* posB, u32 mask, u8* outHitPos,
                                u8* outNormal, u8* outExtra) {
    return runMaskedRaycastQuery(0x033a57e4u, posA, posB, mask, outHitPos, outNormal, outExtra);
}

u32 raycastWorldLayerB_02b677bc(const u8* posA, const u8* posB, u32 mask, u8* outHitPos,
                                u8* outNormal, u8* outExtra) {
    return runMaskedRaycastQuery(0x033a5818u, posA, posB, mask, outHitPos, outNormal, outExtra);
}

u32 raycastWorldLayerC_02b67984(const u8* posA, const u8* posB, u32 mask, u8* outHitPos,
                                u8* outNormal, u8* outExtra) {
    return runMaskedRaycastQuery(0x033a5600u, posA, posB, mask, outHitPos, outNormal, outExtra);
}

void updateUiGaugeCounts_02f0e3f8(u8* self, u32 p1, u32 p2) {
    callVoid(0x02f0de34u);
    callVoid(0x02f0dfa4u, self, p1, p2);

    const f64 bias = readGuestF64(0x10223ff8u);
    const u32 countA = callU32(0x02f0da10u, self, p1, p2);
    if (countA != 0xffffffffu) {
        writeF32(self + 0x2e4u, static_cast<f32>(packedUintToDouble(countA ^ 0x80000000u) - bias));
    }

    const u32 countB = callU32(0x02f0daf0u, self, p1, p2);
    if (countB != 0xffffffffu) {
        writeF32(self + 0x2e8u, static_cast<f32>(packedUintToDouble(countB ^ 0x80000000u) - bias));
    }

    callVoid(0x02f0e350u, self, p1, p2);
    writeU8(self + 0x2c0u, 1u);
}

void setActorSensorBoundsA_02d4b8bc(u8* self, u8* str) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* strObj = base + 0x00u;
    u8* vecA = base + 0x08u;
    u8* vecB = base + 0x10u;

    writeGuestSafeString(strObj, guestAddrOf(str));
    const f32 range = readGuestF32(0x101e4b64u);
    callVoid(0x0370dcf8u, range, range, readPtr(self + 0x394u), strObj, 3u, 0u, 1u);

    writeU32(vecA + 0x00u, readGuestU32(0x101e48acu));
    writeU32(vecA + 0x04u, readGuestU32(0x101e48b0u));
    if (callS32(0x03712d8cu, readPtr(self + 0x394u), 3u, 2u, vecA) == 0) {
        callVoid(0x0370e78cu, readGuestF32(0x101e4b54u), readPtr(self + 0x394u), 3u, 0u);
        callVoid(0x0370e78cu, readGuestF32(0x101e4b5cu), readPtr(self + 0x394u), 3u, 1u);
        writeU32(vecB + 0x00u, readGuestU32(0x101e48e4u));
        writeU32(vecB + 0x04u, readGuestU32(0x101e48e8u));
        callVoid(0x03710444u, readPtr(self + 0x394u), 0u, 3u, 1u, vecB);
    }
}

void setActorSensorBoundsB_02d4bd18(u8* self, u8* str) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* strObj = base + 0x00u;
    u8* vecA = base + 0x08u;
    u8* vecB = base + 0x10u;

    writeGuestSafeString(strObj, guestAddrOf(str));
    const f32 range = readGuestF32(0x101e4b64u);
    callVoid(0x0370dcf8u, range, range, readPtr(self + 0x394u), strObj, 3u, 1u, 1u);

    writeU32(vecA + 0x00u, readGuestU32(0x101e48acu));
    writeU32(vecA + 0x04u, readGuestU32(0x101e48b0u));
    if (callS32(0x03712d8cu, readPtr(self + 0x394u), 3u, 2u, vecA) == 0) {
        callVoid(0x0370e78cu, readGuestF32(0x101e4b5cu), readPtr(self + 0x394u), 3u, 0u);
        callVoid(0x0370e78cu, readGuestF32(0x101e4b54u), readPtr(self + 0x394u), 3u, 1u);
        writeU32(vecB + 0x00u, readGuestU32(0x101e48e4u));
        writeU32(vecB + 0x04u, readGuestU32(0x101e48e8u));
        callVoid(0x03710444u, readPtr(self + 0x394u), 0u, 3u, 0u, vecB);
    }
}

u8* constructShopDataEntry_02e6e0e8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5c4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 c668 = readGuestU32(0x10217668u);
    const u32 c66c = readGuestU32(0x1021766cu);
    const u32 c670 = readGuestU32(0x10217670u);
    const u32 c674 = readGuestU32(0x10217674u);
    const u32 c678 = readGuestU32(0x10217678u);

    writeU32(self + 0x59cu, c668);
    writeU32(self + 0x5acu, c674);
    writeU32(self + 0x57cu, 0u);
    writeU32(self + 0x5a4u, c66c);
    writeU32(self + 0x588u, 0u);
    writeU32(self + 0x568u, 0u);
    writeU32(self + 0x000u, 0u);
    writeU32(self + 0x560u, 0u);
    writeU32(self + 0x5a8u, c670);
    writeU8(self + 0x5b7u, 0u);
    writeU32(self + 0x598u, 0u);
    writeU32(self + 0x574u, 0u);
    writeU32(self + 0x5b8u, 30u);
    writeU32(self + 0x594u, c668);
    writeU32(self + 0x5b0u, c678);
    writeU32(self + 0x5a0u, c668);
    writeU32(self + 0x590u, 30u);
    writeU32(self + 0x56cu, 0u);
    writeU32(self + 0x580u, 30u);
    writeU8(self + 0x5b5u, 0u);
    writeU32(self + 0x584u, c668);
    writeU32(self + 0x5c0u, 0x10217758u);
    writeU32(self + 0x55cu, 0u);
    writeU32(self + 0x58cu, c668);
    writeU32(self + 0x5bcu, 0u);
    writeU32(self + 0x570u, 0u);
    writeU32(self + 0x578u, 0u);
    writeU8(self + 0x5b4u, 1u);
    writeU32(self + 0x564u, 0u);
    writeU8(self + 0x5b6u, 0u);
    return self;
}

void setUiTwoStateText_02f08184(u8* self, u8* src, s32 swap) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* safeA = base + 0x00u;
    u8* safeB = base + 0x08u;
    u8* strObj = base + 0x10u;

    callVoid(0x03a38bf4u, strObj);
    callVoid(0x030833c0u, src, strObj);

    if (swap == 0) {
        writeGuestSafeString(safeB, 0x10222588u);
        callVoid(0x03082d88u, readPtr(self + 0x0cu), safeB, strObj);
        writeGuestSafeString(safeB, 0x10222578u);
        callVoid(0x03082e18u, readPtr(self + 0x0cu), safeB, guestPtr(0x10549fecu));
    } else {
        writeGuestSafeString(safeA, 0x10222578u);
        callVoid(0x03082d88u, readPtr(self + 0x0cu), safeA, strObj);
        writeGuestSafeString(safeA, 0x10222588u);
        callVoid(0x03082e18u, readPtr(self + 0x0cu), safeA, guestPtr(0x10549fecu));
    }
}

void projectVectorActive_030c1068(u8* self, u8* outVec, const u8* inVec) {
    const u8* mtx = callPtr(0x030c1008u, self);
    transformVecByProjMtx(mtx, outVec, inVec);
}

u32 raycastWorldDefault_02b674bc(const u8* posA, const u8* posB, u8* outHitPos, u8* outNormal,
                                 u8* outExtra) {
    botw::GuestLocal<std::array<u8, 184>> buf;
    u8* base = buf.ptr()->data();
    u8* maskPtr = base + 0x00u;
    u8* vecA = base + 0x04u;
    u8* vecB = base + 0x10u;
    u8* query = base + 0x1cu;

    copyWords(vecA, posA, 3u);
    copyWords(vecB, posB, 3u);
    callVoid(0x02b63a20u, vecA, vecB);
    writeU32(maskPtr, 15u);
    callVoid(0x034cc1f8u, query, 0u, maskPtr);
    callVoid(0x033a5600u, query);
    callVoid(0x033a5858u, query);
    callVoid(0x034c9df4u, query, vecA, vecB);
    const u32 hit = callU32(0x02b63a3cu, query, outHitPos, outNormal, outExtra);
    callVoid(0x034cc278u, query, 2u);
    return hit;
}

void registerImpactEffectA_02c13f60(u8* self, u32 a1, const u8* vec, u32 a3, u32 a4, u32 unused5,
                                    u8* a6, u8* a7, u8* a8) {
    (void)unused5;
    botw::GuestLocal<std::array<u8, 44>> buf;
    u8* base = buf.ptr()->data();
    u8* strObj = base + 0x00u;
    u8* tmpStr = base + 0x0cu;
    u8* vecArg = base + 0x14u;

    writeF32(vecArg + 0x00u, -readF32(vec + 0x00u));
    writeF32(vecArg + 0x04u, -readF32(vec + 0x04u));
    writeF32(vecArg + 0x08u, -readF32(vec + 0x08u));

    callVoid(0x02c167ecu, self, a1, vecArg, a3, a4, a7, a8);
    writeU32(self + 0x40u, callU32(0x03487148u, a6));
    callVoid(0x03485b3cu, a6, tmpStr);
    callVoid(0x030b0cb8u, self + 0x44u, tmpStr);

    initStackStringSlot(strObj);
    callVoid(0x0312a6e4u, a7, strObj);
    callVoid(0x030e0120u, strObj, self + 0x34u);
    callVoid(0x031f9d70u, strObj, 2u);
}

u32 computeModelBoundingRadius_02b2c924(u32 unused0, u32 unused1, u8* outRadius, u8* modelObj) {
    (void)unused0;
    (void)unused1;
    if (modelObj == nullptr) {
        return 0u;
    }

    callVoid(0x034898ecu, modelObj);

    botw::GuestLocal<std::array<u8, 24>> aabbBuf;
    u8* aabb = aabbBuf.ptr()->data();
    const f32 minInit = readGuestF32(0x101ac7e4u);
    const f32 maxInit = readGuestF32(0x101ac7e8u);
    writeF32(aabb + 0x00u, minInit);
    writeF32(aabb + 0x04u, minInit);
    writeF32(aabb + 0x08u, minInit);
    writeF32(aabb + 0x0cu, maxInit);
    writeF32(aabb + 0x10u, maxInit);
    writeF32(aabb + 0x14u, maxInit);

    callVoid(0x0348c6c4u, modelObj, aabb);

    const f32 half = readGuestF32(0x101ac7ecu);
    const f32 dx = (readF32(aabb + 0x0cu) - readF32(aabb + 0x00u)) * half;
    const f32 dy = (readF32(aabb + 0x10u) - readF32(aabb + 0x04u)) * half;
    const f32 dz = (readF32(aabb + 0x14u) - readF32(aabb + 0x08u)) * half;

    const f32 maxXY = ppcFsel(dy - dx, dy, dx);
    writeF32(outRadius, ppcFsel(dz - maxXY, dz, maxXY));
    return 1u;
}

void triggerScreenAnimationSet_02f46278(u8* self, u32 mode, u32 arg) {
    writeU8(self + 0x26e4u, 1u);
    u8* animCtrl = self + 0x25d4u;
    if (mode == 0u) {
        callVoid(0x02f46204u, animCtrl, 0u);
        callVoid(0x02f46204u, animCtrl, 1u);
        callVoid(0x02f46204u, animCtrl, 2u);
        callVoid(0x02f46204u, animCtrl, 3u);
        callVoid(0x02f46204u, animCtrl, 4u);
    } else if (mode == 1u) {
        callVoid(0x02f46204u, animCtrl, 0u);
        callVoid(0x02f46204u, animCtrl, 1u);
        callVoid(0x02f46204u, animCtrl, 2u);
        callVoid(0x02f46204u, animCtrl, 3u);
        callVoid(0x02f46204u, animCtrl, 5u);
    }
    callVoid(0x02e6d924u, animCtrl, arg);
}

void applyThreeLabelTexts_03001288(u8* self, u32 keyA, u32 keyB, u32 keyC) {
    botw::GuestLocal<std::array<u8, 32>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strA = base + 0x08u;
    u8* strB = base + 0x10u;
    u8* strC = base + 0x18u;

    callVoid(0x03a38bf4u, strA);
    callVoid(0x03a38bf4u, strB);
    callVoid(0x03a38bf4u, strC);

    u8* msgMgr = guestPtr(0x1054496cu);
    callVoid(0x03082c70u, msgMgr, keyA, strA);
    callVoid(0x03082c70u, msgMgr, keyB, strB);
    callVoid(0x03082c70u, msgMgr, keyC, strC);

    writeGuestSafeString(safe, 0x1024ddacu);
    callVoid(0x03082d88u, readPtr(self + 0x1b84u), safe, strA);
    writeGuestSafeString(safe, 0x1024ddb8u);
    callVoid(0x03082d88u, readPtr(self + 0x1b90u), safe, strB);
    writeGuestSafeString(safe, 0x1024ddb8u);
    callVoid(0x03082d88u, readPtr(self + 0x1b8cu), safe, strC);
}

u32 dispatchResourceAction_0306da5c(u8* self, u32 a1, s32 flag, s32 cond) {
    if (flag != 1 && cond == 0) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 248>> buf;
    u8* base = buf.ptr()->data();
    writeU32(base + 0x00u, 0xffffffffu);
    callVoid(0x0420cbd8u, base + 0x04u, 3u, 0x50u, guestPtr(0x0306ec04u));
    writeU32(base + 0xf4u, 0u);
    callVoid(0x0306da0cu, base, self, a1, flag);
    const u32 result = callU32(0x0306d72cu, self, base);
    callVoid(0x0420cd64u, base + 0x04u, 3u, 0x50u, guestPtr(0x0306ed1cu), 0u, 0u);
    return result;
}

void formatTagSigned8_030b4e18(u8* src, u8* dst, u8* outNegFlag, s32 allowNeg, u32 p4, u32 p5) {
    if (allowNeg == 0) {
        const u8* ptr = callPtr(0x04211eecu, src, 1u);
        callVoid(0x030b4c60u, dst, p4, p5, static_cast<u32>(readU8(ptr + 0x03u)));
        return;
    }

    const u8* ptr = callPtr(0x04211eecu, src, 1u);
    const s32 val = static_cast<s32>(static_cast<s8>(readU8(ptr + 0x03u)));
    if (val < 0) {
        callVoid(0x030b4c60u, dst, p4, p5, static_cast<u32>(-val));
        writeU8(outNegFlag, 1u);
        return;
    }
    callVoid(0x030b4c60u, dst, p4, p5, static_cast<u32>(val));
}

s32 evalNamedBlackboardRounded_02b61020(const u8* self, u32 key) {
    const u8* mgr = readPtr(readPtr(self + 0x39cu) + 0x90u);
    if (mgr == nullptr) {
        return 0;
    }

    botw::GuestLocal<std::array<u8, 12>> buf;
    u8* base = buf.ptr()->data();
    writeU32(base + 0x04u, 0x10263a00u);
    writeU32(base + 0x08u, 0x10263910u);
    writeU32(base + 0x00u, callU32(0x02b60fb8u, key));
    callVoid(0x02b7272cu, base + 0x00u, base + 0x04u);

    const f32 val = callF32(0x035e54acu, mgr, base + 0x04u);
    const f32 thresh = readGuestF32(0x101afbc4u);
    const f32 bias = readGuestF32(0x101afc64u);
    if (val < thresh) {
        return ppcFctiwz(static_cast<f64>(val - bias));
    }
    return ppcFctiwz(static_cast<f64>(val + bias));
}

u32 raycastWorldLayerD_02b63b00(const u8* posA, const u8* posB, u8* outHitPos, u8* outNormal,
                                u8* outExtra) {
    return runBasicRaycastQuery(0x033a575cu, posA, posB, outHitPos, outNormal, outExtra);
}

u32 raycastWorldLayerE_02b678a8(const u8* posA, const u8* posB, u8* outHitPos, u8* outNormal,
                                u8* outExtra) {
    return runBasicRaycastQuery(0x033a5600u, posA, posB, outHitPos, outNormal, outExtra);
}

void initChallengeTimerLayout_02fd687c(u8* self) {
    u8* layout = readPtr(self + 0x1b80u);
    if (layout == nullptr) {
        return;
    }

    writeU32(self + 0x1bdcu, callU32(0x03a2fe80u, layout, guestPtr(0x10246b38u), 0u));

    botw::GuestLocal<std::array<u8, 16>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strObj = base + 0x08u;

    callVoid(0x03a38bf4u, strObj);
    callVoid(0x03082c70u, guestPtr(0x1054327cu), guestPtr(0x10543114u), strObj);
    writeGuestSafeString(safe, 0x10246b4cu);
    callVoid(0x03082d88u, readPtr(self + 0x1b80u), safe, strObj);
    callVoid(0x03082c70u, guestPtr(0x1054327cu), guestPtr(0x1054311cu), strObj);
    writeGuestSafeString(safe, 0x10246b40u);
    callVoid(0x03082d88u, readPtr(self + 0x1b80u), safe, strObj);
}

void updateChallengeTimerText_02fd6d4c(const u8* self) {
    const f32 timer = readF32(self + 0x1bbcu);
    const u32 wholeSec = static_cast<u32>(ppcFctiwz(static_cast<f64>(timer)));
    const f32 wholeSecF =
        static_cast<f32>(packedUintToDouble(wholeSec ^ 0x80000000u) - readGuestF64(0x10246b88u));
    const s32 subsec = ppcFctiwz(static_cast<f64>((timer - wholeSecF) * readGuestF32(0x10246b70u)));
    const u32 val_0 = callU32(0x0308405cu, 0u);

    botw::GuestLocal<std::array<u8, 52>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strBuf = base + 0x08u;

    callVoid(0x02fd7cdcu, strBuf, guestPtr(0x10246b90u), wholeSec, val_0, static_cast<u32>(subsec));
    writeGuestSafeString(safe, 0x10246b98u);
    callVoid(0x03082e18u, readPtr(self + 0x1b74u), safe, strBuf);
}

void buildOrthoMatrix_030c1eac(const u8* self, u8* outMtx) {
    const f32 half = readGuestF32(0x1027b4b8u);
    const f32 one = readGuestF32(0x1027b494u);
    const f32 zero = readGuestF32(0x1027b490u);

    const f32 left = readF32(self + 0xa4u);
    const f32 right = readF32(self + 0xa8u);
    const f32 top = readF32(self + 0x9cu);
    const f32 bot = readF32(self + 0xa0u);

    const f32 sumX = (left + right) * half;
    const f32 halfW = (right - left) * half;
    const f32 sumY = (top + bot) * half;

    writeF32(outMtx + 0x04u, zero);
    writeF32(outMtx + 0x0cu, -(sumX / halfW));
    writeF32(outMtx + 0x08u, zero);
    writeF32(outMtx + 0x00u, one / halfW);

    const f32 halfH = (readF32(self + 0x9cu) - readF32(self + 0xa0u)) * half;
    writeF32(outMtx + 0x18u, zero);
    writeF32(outMtx + 0x1cu, -(sumY / halfH));
    writeF32(outMtx + 0x10u, zero);
    writeF32(outMtx + 0x14u, one / halfH);

    const f32 invD = one / (readF32(self + 0x98u) - readF32(self + 0x94u));
    const f32 cD4 = readGuestF32(0x1027b4d4u);
    writeF32(outMtx + 0x24u, zero);
    writeF32(outMtx + 0x20u, zero);
    writeF32(outMtx + 0x28u, cD4 * invD);

    const f32 sumZ = readF32(self + 0x94u) + readF32(self + 0x98u);
    writeF32(outMtx + 0x38u, zero);
    writeF32(outMtx + 0x34u, zero);
    writeF32(outMtx + 0x3cu, one);
    writeF32(outMtx + 0x30u, zero);
    writeF32(outMtx + 0x2cu, -(sumZ * invD));
}

void resetUiSoundContext_030ee678(u8* self) {
    const u32 flags = readU32(self + 0x1c0u);
    writeU32(self + 0x1c0u, ((flags >> 1u) & 1u) != 0u ? 2u : 0u);
    callVoid(0x030ee170u, self, 0u, guestPtr(0x10263a00u), 0u);

    u8* mgr = readGuestPtr(0x1046ff38u);
    if (mgr != nullptr) {
        callVoid(0x034e3294u, mgr, readPtr(self + 0x00u));
    }

    callVoid(0x0339bf38u, readPtr(self + 0x00u));
    writeU32(self + 0x1b0u, readGuestU32(0x1027d948u));
    callVoid(0x030b0cb8u, self + 0x50u, guestPtr(0x10549fecu));
    writeU32(self + 0x58u, 0x10263a00u);
    callVoid(0x030b0cb8u, self + 0x60u, guestPtr(0x10549fecu));
    callVoid(0x030b0cb8u, self + 0x68u, guestPtr(0x10549fecu));
    callVoid(0x030b0cb8u, self + 0x70u, guestPtr(0x10549fecu));
    callVoid(0x030b0cb8u, self + 0x78u, guestPtr(0x10549fecu));
}

void registerImpactEffectB_02c155ec(u8* self, u32 a1, const u8* vec, u32 a3, u32 a4, u8* obj,
                                    u32 unused6, u8* a7) {
    (void)unused6;
    callVoid(0x034aaa48u, obj + 0x70u, self + 0x40u);

    botw::GuestLocal<std::array<u8, 12>> vecBuf;
    u8* vecArg = vecBuf.ptr()->data();
    writeF32(vecArg + 0x00u, -readF32(vec + 0x00u));
    writeF32(vecArg + 0x04u, -readF32(vec + 0x04u));
    writeF32(vecArg + 0x08u, -readF32(vec + 0x08u));

    callVoid(0x02c167ecu, self, a1, vecArg, a3, a4, 0u, 0u);
    callVoid(0x034aaad0u, obj + 0x70u, self + 0x70u);
    writeF32(self + 0x88u, callF32(0x0348cd20u, obj));
    callVoid(0x030e0120u, a7, self + 0x34u);
    callVoid(0x02c15388u, self, obj);
}

void emitRigidBodyContact_02c16000(u8* self, u8* colParam) {
    u8* body = callPtr(0x037966a8u, colParam);
    if (body == nullptr || callS32(0x0344a570u, body) == 0) {
        return;
    }

    writeS32(self + 0x1e0u, readS32(self + 0x1e0u) + 1);

    botw::GuestLocal<std::array<u8, 60>> buf;
    u8* base = buf.ptr()->data();
    u8* matA = base + 0x00u;
    u8* matB = base + 0x0cu;
    u8* vecA = base + 0x18u;
    u8* vecB = base + 0x24u;
    u8* vecC = base + 0x30u;

    callVoid(0x0344a538u, body, vecC);
    callVoid(0x0333b900u, matA, 0x12u);
    callVoid(0x0333b900u, matB, 1u);
    callVoid(0x0344c0b8u, body, vecB);
    copyWords(vecA, vecB, 3u);
    callVoid(0x02c15168u, self, vecA, vecC, 0u, matB, matA);
    callVoid(0x0333bcecu, matB, 2u);
    callVoid(0x0333bcecu, matA, 2u);
}

u32 matchTwoTaggedActorNames_02d76fec(u32 unused0, u32 unused1, u32 unused2, u32 unused3,
                                      u32 unused4, u32 unused5, u32 unused6, u8* srcA, u8* srcB) {
    (void)unused0;
    (void)unused1;
    (void)unused2;
    (void)unused3;
    (void)unused4;
    (void)unused5;
    (void)unused6;

    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* strA = base + 0x00u;
    u8* strB = base + 0x0cu;

    initStackStringSlot(strA);
    callVoid(0x0312a6e4u, srcA, strA);
    if (callS32(0x030e0790u, strA, 0x42b3ee7eu) != 0) {
        initStackStringSlot(strB);
        callVoid(0x0312a6e4u, srcB, strB);
        if (callS32(0x02d4058cu, strB) != 0) {
            callVoid(0x031f9d70u, strB, 2u);
            callVoid(0x031f9d70u, strA, 2u);
            return 1u;
        }
        callVoid(0x031f9d70u, strB, 2u);
    }
    callVoid(0x031f9d70u, strA, 2u);
    return 0u;
}

BOTW_EXPORT(0x02b3ff34, &uking::ui::queryActorNamedSlot_02b3ff34);
BOTW_EXPORT(0x02b6227c, &uking::ui::checkSegmentNoWorldHit_02b6227c);
BOTW_EXPORT(0x02b676c4, &uking::ui::raycastActorFilteredA_02b676c4);
BOTW_EXPORT(0x0309170c, &uking::ui::initUiDrawStaticConfig_0309170c);
BOTW_EXPORT(0x02b66684, &uking::ui::raycastWorldLayer13_02b66684);
BOTW_EXPORT(0x02b67a70, &uking::ui::raycastActorFilteredB_02b67a70);
BOTW_EXPORT(0x02b96a38, &uking::ui::updateActorMotionParams_02b96a38);
BOTW_EXPORT(0x02bac440, &uking::ui::constructActorActionBase_02bac440);
BOTW_EXPORT(0x02bd01a8, &uking::ui::updateActorCurveParams_02bd01a8);
BOTW_EXPORT(0x02d8ae1c, &uking::ui::resetPlayerControlState_02d8ae1c);
BOTW_EXPORT(0x030c2104, &uking::ui::buildPerspectiveMatrix_030c2104);
BOTW_EXPORT(0x030c2c78, &uking::ui::projectVectorLocal_030c2c78);
BOTW_EXPORT(0x02b675a0, &uking::ui::raycastWorldLayerA_02b675a0);
BOTW_EXPORT(0x02b677bc, &uking::ui::raycastWorldLayerB_02b677bc);
BOTW_EXPORT(0x02b67984, &uking::ui::raycastWorldLayerC_02b67984);
BOTW_EXPORT(0x02f0e3f8, &uking::ui::updateUiGaugeCounts_02f0e3f8);
BOTW_EXPORT(0x02d4b8bc, &uking::ui::setActorSensorBoundsA_02d4b8bc);
BOTW_EXPORT(0x02d4bd18, &uking::ui::setActorSensorBoundsB_02d4bd18);
BOTW_EXPORT(0x02e6e0e8, &uking::ui::constructShopDataEntry_02e6e0e8);
BOTW_EXPORT(0x02f08184, &uking::ui::setUiTwoStateText_02f08184);
BOTW_EXPORT(0x030c1068, &uking::ui::projectVectorActive_030c1068);
BOTW_EXPORT(0x02b674bc, &uking::ui::raycastWorldDefault_02b674bc);
BOTW_EXPORT(0x02c13f60, &uking::ui::registerImpactEffectA_02c13f60);
BOTW_EXPORT(0x02b2c924, &uking::ui::computeModelBoundingRadius_02b2c924);
BOTW_EXPORT(0x02f46278, &uking::ui::triggerScreenAnimationSet_02f46278);
BOTW_EXPORT(0x03001288, &uking::ui::applyThreeLabelTexts_03001288);
BOTW_EXPORT(0x0306da5c, &uking::ui::dispatchResourceAction_0306da5c);
BOTW_EXPORT(0x030b4e18, &uking::ui::formatTagSigned8_030b4e18);
BOTW_EXPORT(0x02b61020, &uking::ui::evalNamedBlackboardRounded_02b61020);
BOTW_EXPORT(0x02b63b00, &uking::ui::raycastWorldLayerD_02b63b00);
BOTW_EXPORT(0x02b678a8, &uking::ui::raycastWorldLayerE_02b678a8);
BOTW_EXPORT(0x02fd687c, &uking::ui::initChallengeTimerLayout_02fd687c);
BOTW_EXPORT(0x02fd6d4c, &uking::ui::updateChallengeTimerText_02fd6d4c);
BOTW_EXPORT(0x030c1eac, &uking::ui::buildOrthoMatrix_030c1eac);
BOTW_EXPORT(0x030ee678, &uking::ui::resetUiSoundContext_030ee678);
BOTW_EXPORT(0x02c155ec, &uking::ui::registerImpactEffectB_02c155ec);
BOTW_EXPORT(0x02c16000, &uking::ui::emitRigidBodyContact_02c16000);
BOTW_EXPORT(0x02d76fec, &uking::ui::matchTwoTaggedActorNames_02d76fec);

} // namespace uking::ui
