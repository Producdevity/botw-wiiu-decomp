#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_unit035ad6f4_part2 {

constexpr u32 kBuildScaleTransMtxAddr = 0x02523e94u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;
constexpr u32 kAppendWithFormatAddr = 0x030b0f34u;
constexpr u32 kCtorGraphicsContextAddr = 0x030c0928u;
constexpr u32 kApplyGraphicsContextAddr = 0x030c0a80u;
constexpr u32 kDrawWaterGridInfoAddr = 0x035a822cu;
constexpr u32 kDrawWaterHeightFieldAddr = 0x035a83e0u;
constexpr u32 kDrawWaterSampleModeAAddr = 0x035a8be8u;
constexpr u32 kDrawWaterSampleModeBAddr = 0x035a901cu;
constexpr u32 kDrawWaterSampleModeCAddr = 0x035a9450u;
constexpr u32 kDrawWaterCageDebugAddr = 0x035a94dcu;
constexpr u32 kCtorVec3fAddr = 0x035ad864u;
constexpr u32 kFloatAbsHelperAddr = 0x035ad914u;
constexpr u32 kFloatSignHelperAddr = 0x035ad91cu;
constexpr u32 kAllocMatrixIfNullAddr = 0x035ad934u;
constexpr u32 kBuildScaleTransMtxTailAddr = 0x035ad960u;
constexpr u32 kSetMatrixScaleAddr = 0x035ad964u;
constexpr u32 kReadPairIndexAddr = 0x035ade34u;
constexpr u32 kReadOtherPairIndexAddr = 0x035ade3cu;
constexpr u32 kGetPairSlotPtrAddr = 0x035ade4cu;
constexpr u32 kQuerySceneDataAAddr = 0x036965bcu;
constexpr u32 kSetupPrimitiveRendererAddr = 0x03abe12cu;
constexpr u32 kDrawPrimitiveLineAddr = 0x03abe24cu;
constexpr u32 kDrawQuadPassAddr = 0x03abfb5cu;
constexpr u32 kMakeScaleMatrixAddr = 0x03c700fcu;
constexpr u32 kBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kFloatZeroAddr = 0x102e9068u;
constexpr u32 kFloatHalfAddr = 0x102e906cu;
constexpr u32 kFloatThreeAddr = 0x102e9070u;
constexpr u32 kFixedStr2048VtblAddr = 0x102e911cu;
constexpr u32 kFloatOneAddr = 0x102e9158u;
constexpr u32 kFloatNegOneAddr = 0x102e91d0u;
constexpr u32 kFloatTenthAddr = 0x102e91d8u;
constexpr u32 kFloatTwoAddr = 0x102e91e4u;
constexpr u32 kFloatEightAddr = 0x102e91ecu;
constexpr u32 kFloatFourAddr = 0x102e91f8u;
constexpr u32 kFloatNegTwoAddr = 0x102e925cu;
constexpr u32 kFloatPointEightAddr = 0x102e9260u;
constexpr u32 kFloatNegHalfAddr = 0x102e9264u;

constexpr u32 kStrDebugHeaderAAddr = 0x102e9268u;
constexpr u32 kStrDebugFmtAAddr = 0x102e9274u;
constexpr u32 kStrDebugFmtBAddr = 0x102e9288u;
constexpr u32 kStrDebugHeaderBAddr = 0x102e929cu;
constexpr u32 kStrDebugFmtCAddr = 0x102e92a8u;
constexpr u32 kStrDebugFmtDAddr = 0x102e92bcu;

constexpr u32 kActorWorldMgrGlobalAddr = 0x1046cd00u;
constexpr u32 kSampleGridRadiusGlobalAddr = 0x104726b4u;
constexpr u32 kSampleGridStepGlobalAddr = 0x104726b8u;
constexpr u32 kIdentityProjMtxGlobalAddr = 0x105498d4u;
constexpr u32 kColorCrosshairAddr = 0x1054a4fcu;
constexpr u32 kColorWhiteAddr = 0x1054a51cu;
constexpr u32 kColorDiffSubBoxAddr = 0x1054a52cu;
constexpr u32 kColorCageBAddr = 0x1054a53cu;
constexpr u32 kColorCageAAddr = 0x1054a57cu;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kSlotStride = 0x6be8u;
constexpr u32 kPairStride = 0x424u;

struct SafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
BOTW_CHECK_OFFSET(SafeStringRaw, vtbl, 0x04);

template <std::size_t N> struct FixedSafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, N> buf;
};

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fRaw, 0x0c);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallGuest(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    u8* vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline f32 strictMulF32(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline f32 ppcFmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 ppcFmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 ppcFnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 fselFloat(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return (cond >= 0.0f) ? ifGeZero : ifLtOrNan;
}

inline s32 ppcFctiwz(f32 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    const f64 d = static_cast<f64>(val);
    if (d <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (d >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(d);
}

inline s32 ppcFloorToS32(f32 val, f32 zeroF) {
    s32 trunc = ppcFctiwz(val);
    const f32 truncF = static_cast<f32>(static_cast<f64>(trunc));
    if (truncF != val && val < zeroF) {
        trunc = static_cast<s32>(static_cast<u32>(trunc) - 1u);
    }
    return trunc;
}

inline s32 calcSafeStringLength(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (str[len] != nullChar) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
    }
    return len;
}

inline void appendLiteralToFixedStr2048(FixedSafeStringRaw<2048>* dst, u32 litAddr, u8 nullChar,
                                        bool directAssure) {
    u8* dstObjPtr = reinterpret_cast<u8*>(dst);
    u8* dstBuf = static_cast<u8*>(dst->cstr);

    botw::GuestLocal<SafeStringRaw> lit;
    lit->cstr = guestAddrToPtr(litAddr);
    lit->vtbl = kSafeStringVtblAddr;
    u8* litPtr = reinterpret_cast<u8*>(lit.ptr());

    if (directAssure) {
        callGuest<void>(kAssureTerminationAddr, dstObjPtr);
    } else {
        vcallGuest<void>(dstObjPtr, 0x04u, 0x1cu);
    }
    const s32 curLen = calcSafeStringLength(readPtr(dstObjPtr), nullChar);
    const s32 writePos = (curLen >= 0) ? curLen : 0;

    vcallGuest<void>(litPtr, 0x04u, 0x1cu);
    s32 addLen = calcSafeStringLength(readPtr(litPtr), nullChar);
    const s32 remaining = static_cast<s32>(dst->bufSize) - writePos;
    if (addLen >= remaining) {
        addLen = remaining - 1;
    }
    if (addLen > 0) {
        vcallGuest<void>(litPtr, 0x04u, 0x1cu);
        callGuest<void>(kBlockMoveAddr, addOffset(dstBuf, static_cast<u32>(writePos)),
                        readPtr(litPtr), static_cast<u32>(addLen), 0u);
        if (writePos + addLen > curLen) {
            dstBuf[writePos + addLen] = nullChar;
        }
    }
}

inline void drawDirectLine(u8* drawCtx, Vec3fRaw* p0, Vec3fRaw* p1, f32 x0, f32 y0, f32 z0, f32 x1,
                           f32 y1, f32 z1, u32 colorAddr, f32 width) {
    p0->x = x0;
    p0->y = y0;
    p0->z = z0;
    p1->x = x1;
    p1->y = y1;
    p1->z = z1;
    callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, reinterpret_cast<u8*>(p0),
                    reinterpret_cast<u8*>(p1), guestAddrToPtr(colorAddr), width);
}

inline void drawDirectSquareRing(u8* self, u8* drawCtx, Vec3fRaw* p0, Vec3fRaw* p1, f32 halfExtent,
                                 f32 yOffset, bool addYOffset, u32 colorAddr, f32 width) {
    auto evalY = [&]() -> f32 {
        const f32 cy = readF32(addOffset(self, 0x408u));
        return addYOffset ? (cy + yOffset) : cy;
    };
    auto drawSeg = [&](s32 sx0, s32 sz0, s32 sx1, s32 sz1) {
        const f32 cx0 = readF32(addOffset(self, 0x404u));
        const f32 y0 = evalY();
        const f32 cz0 = readF32(addOffset(self, 0x40cu));
        const f32 x0 = (sx0 < 0) ? (cx0 - halfExtent) : (cx0 + halfExtent);
        const f32 z0 = (sz0 < 0) ? (cz0 - halfExtent) : (cz0 + halfExtent);

        const f32 cx1 = readF32(addOffset(self, 0x404u));
        const f32 y1 = evalY();
        const f32 cz1 = readF32(addOffset(self, 0x40cu));
        const f32 x1 = (sx1 < 0) ? (cx1 - halfExtent) : (cx1 + halfExtent);
        const f32 z1 = (sz1 < 0) ? (cz1 - halfExtent) : (cz1 + halfExtent);

        drawDirectLine(drawCtx, p0, p1, x0, y0, z0, x1, y1, z1, colorAddr, width);
    };
    drawSeg(-1, -1, 1, -1);
    drawSeg(1, -1, 1, 1);
    drawSeg(1, 1, -1, 1);
    drawSeg(-1, 1, -1, -1);
}

inline void drawCtorLine(u8* drawCtx, u8* bufA, u8* bufB, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1,
                         f32 z1, u32 colorAddr, f32 width) {
    u8* p0 = callGuest<u8*>(kCtorVec3fAddr, bufA, x0, y0, z0);
    u8* p1 = callGuest<u8*>(kCtorVec3fAddr, bufB, x1, y1, z1);
    callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, p0, p1, guestAddrToPtr(colorAddr), width);
}

inline void drawCtorSquareRing(u8* centerPtr, u8* drawCtx, u8* bufA, u8* bufB, f32 halfExtent,
                               f32 yOffset, bool addYOffset, u32 colorAddr, f32 width,
                               bool skipFirstEdge) {
    auto evalY = [&]() -> f32 {
        const f32 cy = readF32(addOffset(centerPtr, 4u));
        return addYOffset ? (cy + yOffset) : cy;
    };
    auto drawSeg = [&](s32 sx0, s32 sz0, s32 sx1, s32 sz1) {
        const f32 cx0 = readF32(centerPtr);
        const f32 y0 = evalY();
        const f32 cz0 = readF32(addOffset(centerPtr, 8u));
        const f32 x0 = (sx0 < 0) ? (cx0 - halfExtent) : (cx0 + halfExtent);
        const f32 z0 = (sz0 < 0) ? (cz0 - halfExtent) : (cz0 + halfExtent);
        u8* p0 = callGuest<u8*>(kCtorVec3fAddr, bufA, x0, y0, z0);

        const f32 cx1 = readF32(centerPtr);
        const f32 y1 = evalY();
        const f32 cz1 = readF32(addOffset(centerPtr, 8u));
        const f32 x1 = (sx1 < 0) ? (cx1 - halfExtent) : (cx1 + halfExtent);
        const f32 z1 = (sz1 < 0) ? (cz1 - halfExtent) : (cz1 + halfExtent);
        u8* p1 = callGuest<u8*>(kCtorVec3fAddr, bufB, x1, y1, z1);

        callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, p0, p1, guestAddrToPtr(colorAddr), width);
    };
    if (!skipFirstEdge) {
        drawSeg(-1, -1, 1, -1);
    }
    drawSeg(1, -1, 1, 1);
    drawSeg(1, 1, -1, 1);
    drawSeg(-1, 1, -1, -1);
}

inline void configureAndApplyBlendCtx(u8* gfxCtxPtr, u8* drawCtx, f32 r, f32 g, f32 b, f32 a,
                                      u32 colorMaskBits) {
    callGuest<void>(kCtorGraphicsContextAddr, gfxCtxPtr);
    writeU32(gfxCtxPtr, readU32(gfxCtxPtr) & ~3u);
    writeU32(addOffset(gfxCtxPtr, 0x04u), readU32(addOffset(gfxCtxPtr, 0x04u)) & ~6u);
    writeU32(addOffset(gfxCtxPtr, 0x20u),
             (readU32(addOffset(gfxCtxPtr, 0x20u)) & 0xff1fe000u) | 0x00000e0du);

    writeF32(addOffset(gfxCtxPtr, 0x84u), r);
    writeF32(addOffset(gfxCtxPtr, 0x88u), g);
    writeF32(addOffset(gfxCtxPtr, 0x8cu), b);
    writeF32(addOffset(gfxCtxPtr, 0x90u), a);
    writeF32(addOffset(gfxCtxPtr, 0x5cu), r);
    writeF32(addOffset(gfxCtxPtr, 0x60u), g);
    writeF32(addOffset(gfxCtxPtr, 0x64u), b);
    writeF32(addOffset(gfxCtxPtr, 0x68u), a);

    const u32 curMaskWord = (readU32(addOffset(gfxCtxPtr, 0x6cu)) & ~0xfu) | colorMaskBits;
    writeU32(addOffset(gfxCtxPtr, 0x6cu), curMaskWord);

    const u32 maskField = (curMaskWord == 0u) ? 0x10u : 0x00u;
    const u32 cur18 = readU32(addOffset(gfxCtxPtr, 0x18u));
    writeU32(addOffset(gfxCtxPtr, 0x18u), (cur18 & ~0x70u) | 0x100u | maskField);
    callGuest<void>(kApplyGraphicsContextAddr, gfxCtxPtr, drawCtx);
}

} // namespace detail_unit035ad6f4_part2
#endif

namespace ksys {

void drawWaterCageDebug035a94dc(u8* self, u8* drawCtx, u8* cameraInfo) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)drawCtx;
    (void)cameraInfo;
#else
    using namespace detail_unit035ad6f4_part2;

    botw::GuestLocal<std::array<u8, 0x98>> gfxCtx;
    u8* gfxCtxPtr = gfxCtx->data();
    callGuest<void>(kCtorGraphicsContextAddr, gfxCtxPtr);
    writeU32(addOffset(gfxCtxPtr, 0x18u), readU32(addOffset(gfxCtxPtr, 0x18u)) | 0x00000100u);
    writeU32(addOffset(gfxCtxPtr, 0x04u), (readU32(addOffset(gfxCtxPtr, 0x04u)) & ~4u) | 2u);
    callGuest<void>(kApplyGraphicsContextAddr, gfxCtxPtr, drawCtx);
    callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, addOffset(cameraInfo, 0x20u),
                    addOffset(cameraInfo, 0x80u));

    botw::GuestLocal<Vec3fRaw> vecA;
    botw::GuestLocal<Vec3fRaw> vecB;

    const f32 halfExtentA = readF32(addOffset(self, 0x424u));
    const f32 oneF = readGuestF32(kFloatOneAddr);
    const f32 twoF = readGuestF32(kFloatTwoAddr);
    const f32 threeF = readGuestF32(kFloatThreeAddr);
    const f32 fourF = readGuestF32(kFloatFourAddr);
    const f32 eightF = readGuestF32(kFloatEightAddr);
    const f32 negOneF = readGuestF32(kFloatNegOneAddr);
    const f32 negTwoF = readGuestF32(kFloatNegTwoAddr);

    drawDirectSquareRing(self, drawCtx, vecA.ptr(), vecB.ptr(), halfExtentA, oneF, true,
                         kColorCageAAddr, eightF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, twoF, true,
                         kColorCageAAddr, twoF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, threeF, true,
                         kColorCageAAddr, twoF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, fourF, true,
                         kColorCageAAddr, twoF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, 0.0f, false,
                         kColorCageAAddr, twoF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, negOneF, true,
                         kColorCageAAddr, twoF);
    drawDirectSquareRing(self, drawCtx, vecB.ptr(), vecA.ptr(), halfExtentA, negTwoF, true,
                         kColorCageAAddr, twoF);

    auto drawDirectPillar = [&](s32 sx, s32 sz) {
        const f32 cx0 = readF32(addOffset(self, 0x404u));
        const f32 cy0 = readF32(addOffset(self, 0x408u));
        const f32 cz0 = readF32(addOffset(self, 0x40cu));
        const f32 x0 = (sx < 0) ? (cx0 - halfExtentA) : (cx0 + halfExtentA);
        const f32 z0 = (sz < 0) ? (cz0 - halfExtentA) : (cz0 + halfExtentA);

        const f32 cx1 = readF32(addOffset(self, 0x404u));
        const f32 cy1 = readF32(addOffset(self, 0x408u));
        const f32 cz1 = readF32(addOffset(self, 0x40cu));
        const f32 x1 = (sx < 0) ? (cx1 - halfExtentA) : (cx1 + halfExtentA);
        const f32 z1 = (sz < 0) ? (cz1 - halfExtentA) : (cz1 + halfExtentA);

        drawDirectLine(drawCtx, vecB.ptr(), vecA.ptr(), x0, cy0 - halfExtentA, z0, x1,
                       cy1 + halfExtentA, z1, kColorCageAAddr, oneF);
    };
    drawDirectPillar(-1, -1);
    drawDirectPillar(1, -1);
    drawDirectPillar(-1, 1);
    drawDirectPillar(1, 1);

    const f32 halfExtentB = readF32(addOffset(self, 0x424u));
    u8* centerB = addOffset(self, 0x428u);
    botw::GuestLocal<Vec3fRaw> vecC;
    botw::GuestLocal<Vec3fRaw> vecD;
    u8* vecCPtr = reinterpret_cast<u8*>(vecC.ptr());
    u8* vecDPtr = reinterpret_cast<u8*>(vecD.ptr());

    vecC->x = readF32(centerB) - halfExtentB;
    vecC->y = readF32(addOffset(centerB, 4u)) + oneF;
    vecC->z = readF32(addOffset(centerB, 8u)) - halfExtentB;
    u8* firstEnd = callGuest<u8*>(kCtorVec3fAddr, vecDPtr, readF32(centerB) + halfExtentB,
                                  readF32(addOffset(centerB, 4u)) + oneF,
                                  readF32(addOffset(centerB, 8u)) - halfExtentB);
    callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, vecCPtr, firstEnd,
                    guestAddrToPtr(kColorCageBAddr), eightF);

    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, oneF, true, kColorCageBAddr,
                       eightF, true);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, twoF, true, kColorCageBAddr,
                       twoF, false);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, threeF, true,
                       kColorCageBAddr, twoF, false);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, fourF, true,
                       kColorCageBAddr, twoF, false);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, 0.0f, false,
                       kColorCageBAddr, twoF, false);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, negOneF, true,
                       kColorCageBAddr, twoF, false);
    drawCtorSquareRing(centerB, drawCtx, vecDPtr, vecCPtr, halfExtentB, negTwoF, true,
                       kColorCageBAddr, twoF, false);

    auto drawCtorPillar = [&](s32 sx, s32 sz) {
        const f32 cx0 = readF32(centerB);
        const f32 cy0 = readF32(addOffset(centerB, 4u));
        const f32 cz0 = readF32(addOffset(centerB, 8u));
        const f32 x0 = (sx < 0) ? (cx0 - halfExtentB) : (cx0 + halfExtentB);
        const f32 z0 = (sz < 0) ? (cz0 - halfExtentB) : (cz0 + halfExtentB);
        u8* p0 = callGuest<u8*>(kCtorVec3fAddr, vecDPtr, x0, cy0 - halfExtentB, z0);

        const f32 cx1 = readF32(centerB);
        const f32 cy1 = readF32(addOffset(centerB, 4u));
        const f32 cz1 = readF32(addOffset(centerB, 8u));
        const f32 x1 = (sx < 0) ? (cx1 - halfExtentB) : (cx1 + halfExtentB);
        const f32 z1 = (sz < 0) ? (cz1 - halfExtentB) : (cz1 + halfExtentB);
        u8* p1 = callGuest<u8*>(kCtorVec3fAddr, vecCPtr, x1, cy1 + halfExtentB, z1);

        callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, p0, p1, guestAddrToPtr(kColorCageBAddr),
                        oneF);
    };
    drawCtorPillar(-1, -1);
    drawCtorPillar(1, -1);
    drawCtorPillar(-1, 1);
    drawCtorPillar(1, 1);
#endif
}

void drawWaterDebug035aadf0(u8* self, u8* drawCtx, u32 slotIdx) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)drawCtx;
    (void)slotIdx;
#else
    using namespace detail_unit035ad6f4_part2;

    u8* slot = readPtr(addOffset(self, 0x08u));
    if (slotIdx < readU32(addOffset(self, 0x04u))) {
        slot = addOffset(slot, slotIdx * kSlotStride);
    }

    u8* pairBase = addOffset(slot, 0x1cu);
    const u32 initPairIdx = readU32(addOffset(slot, 0x18u));
    u8* curPair = (initPairIdx < 2u) ? addOffset(pairBase, initPairIdx * kPairStride) : pairBase;
    u32 debugFlags = readU32(addOffset(self, 0x0cu));

    if (((debugFlags >> 8) & 1u) != 0u) {
        callGuest<void>(kDrawWaterGridInfoAddr, addOffset(slot, 0x118cu), drawCtx);

        botw::GuestLocal<FixedSafeStringRaw<2048>> infoStr;
        u8* infoStrPtr = reinterpret_cast<u8*>(infoStr.ptr());
        infoStr->cstr = infoStr->buf.data();
        infoStr->vtbl = kBufferedSafeStringVtblAddr;
        infoStr->bufSize = 2048;
        callGuest<void>(kAssureTerminationAddr, infoStrPtr);

        const u8 nullChar = readGuestU8(kNullCharAddr);
        *static_cast<u8*>(infoStr->cstr) = nullChar;
        infoStr->vtbl = kFixedStr2048VtblAddr;

        appendLiteralToFixedStr2048(infoStr.ptr(), kStrDebugHeaderAAddr, nullChar, true);
        callGuest<void>(kAppendWithFormatAddr, infoStrPtr, guestAddrToPtr(kStrDebugFmtAAddr),
                        readU32(addOffset(slot, 0x6b24u)));
        callGuest<void>(kAppendWithFormatAddr, infoStrPtr, guestAddrToPtr(kStrDebugFmtBAddr),
                        readU32(addOffset(slot, 0x6b18u)));

        appendLiteralToFixedStr2048(infoStr.ptr(), kStrDebugHeaderBAddr, nullChar, false);

        const u32 idxA = 1u - readU32(addOffset(slot, 0x6bd8u));
        u8* countPtrA = addOffset(slot, 0x6bdcu);
        if (idxA < 2u) {
            countPtrA = addOffset(countPtrA, idxA * 4u);
        }
        callGuest<void>(kAppendWithFormatAddr, infoStrPtr, guestAddrToPtr(kStrDebugFmtCAddr),
                        readU32(countPtrA));

        const u32 idxB = 1u - readU32(addOffset(slot, 0x117cu));
        u8* countPtrB = addOffset(slot, 0x1180u);
        if (idxB < 2u) {
            countPtrB = addOffset(countPtrB, idxB * 4u);
        }
        callGuest<void>(kAppendWithFormatAddr, infoStrPtr, guestAddrToPtr(kStrDebugFmtDAddr),
                        readU32(countPtrB));

        debugFlags = readU32(addOffset(self, 0x0cu));
    }

    if (((debugFlags >> 7) & 1u) != 0u) {
        u8* camInfo = readPtr(addOffset(slot, 0x0cu));
        callGuest<void>(kDrawWaterHeightFieldAddr, addOffset(slot, 0x118cu), drawCtx,
                        addOffset(camInfo, 0x20u), addOffset(camInfo, 0x80u));
        debugFlags = readU32(addOffset(self, 0x0cu));
    }

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    if ((debugFlags & 0x38u) != 0u) {
        u8* camMgr = readPtr(addOffset(readGuestPtr(kActorWorldMgrGlobalAddr), 0x90u));
        u8* cam = vcallGuest<u8*>(camMgr, 0x00u, 0x29cu);
        const s32 baseIx = ppcFloorToS32(readF32(addOffset(cam, 0x204u)), zeroF);
        const s32 baseIz = ppcFloorToS32(readF32(addOffset(cam, 0x224u)), zeroF);
        const f32 baseX = static_cast<f32>(static_cast<f64>(baseIx));
        const f32 baseZ = static_cast<f32>(static_cast<f64>(baseIz));

        const s32 initRadius = readGuestS32(kSampleGridRadiusGlobalAddr);
        s32 zOff = static_cast<s32>(0u - static_cast<u32>(initRadius));
        if (zOff <= initRadius) {
            botw::GuestLocal<std::array<botw::be<f32>, 2>> sampleXZ;
            botw::GuestLocal<botw::be<f32>> sampleHeight;
            for (;;) {
                const s32 curRad = readGuestS32(kSampleGridRadiusGlobalAddr);
                s32 xOff = static_cast<s32>(0u - static_cast<u32>(curRad));
                if (xOff <= curRad) {
                    const f32 zOffF = static_cast<f32>(static_cast<f64>(zOff));
                    for (;;) {
                        const f32 xOffF = static_cast<f32>(static_cast<f64>(xOff));
                        const f32 step = readGuestF32(kSampleGridStepGlobalAddr);
                        (*sampleXZ)[0] = ppcFmadds(step, xOffF, baseX);
                        *sampleHeight = zeroF;
                        (*sampleXZ)[1] = ppcFmadds(step, zOffF, baseZ);

                        callGuest<void>(kQuerySceneDataAAddr,
                                        reinterpret_cast<u8*>(sampleHeight.ptr()),
                                        reinterpret_cast<u8*>(sampleXZ.ptr()),
                                        readU32(addOffset(readPtr(addOffset(slot, 0x0cu)), 0x14u)),
                                        0xffffffffu, 0u);

                        const u32 curFlags = readU32(addOffset(self, 0x0cu));
                        if (((curFlags >> 3) & 1u) != 0u) {
                            callGuest<void>(kDrawWaterSampleModeAAddr, self,
                                            reinterpret_cast<u8*>(sampleXZ.ptr()));
                        } else if (((curFlags >> 4) & 1u) != 0u) {
                            callGuest<void>(kDrawWaterSampleModeBAddr, self,
                                            reinterpret_cast<u8*>(sampleXZ.ptr()));
                        } else {
                            callGuest<void>(kDrawWaterSampleModeCAddr, self,
                                            reinterpret_cast<u8*>(sampleXZ.ptr()));
                        }

                        xOff = static_cast<s32>(static_cast<u32>(xOff) + 1u);
                        if (xOff > readGuestS32(kSampleGridRadiusGlobalAddr)) {
                            break;
                        }
                    }
                }
                zOff = static_cast<s32>(static_cast<u32>(zOff) + 1u);
                if (zOff > readGuestS32(kSampleGridRadiusGlobalAddr)) {
                    break;
                }
            }
        }
        debugFlags = readU32(addOffset(self, 0x0cu));
    }

    if (((debugFlags >> 1) & 1u) == 0u) {
        return;
    }

    u8* subC8c = addOffset(slot, 0xc8cu);
    callGuest<void>(kDrawWaterCageDebugAddr, subC8c, drawCtx, readPtr(addOffset(slot, 0x0cu)));

    const f32 tenthF = readGuestF32(kFloatTenthAddr);
    const f32 halfF = readGuestF32(kFloatHalfAddr);
    const f32 oneF = readGuestF32(kFloatOneAddr);

    botw::GuestLocal<std::array<u8, 0x98>> gfxCtx;
    u8* gfxCtxPtr = gfxCtx->data();
    configureAndApplyBlendCtx(gfxCtxPtr, drawCtx, tenthF, halfF, halfF, oneF, 7u);

    const u32 pairIdx1 = readU32(addOffset(slot, 0x18u));
    const f32 aspect = readF32(addOffset(readPtr(addOffset(slot, 0x0cu)), 0x10cu));
    const f32 invScale = oneF / readF32(addOffset(slot, 0x10b0u));
    u8* pairVec = (pairIdx1 < 2u) ? addOffset(pairBase, pairIdx1 * kPairStride + 0x404u)
                                  : addOffset(pairBase, 0x404u);
    u8* c8cVec = addOffset(subC8c, 0x404u);

    const f32 twoF = readGuestF32(kFloatTwoAddr);
    botw::GuestLocal<std::array<u8, 0x40>> mtx44;
    u8* mtx44Ptr = mtx44->data();
    callGuest<void>(kMakeScaleMatrixAddr, mtx44Ptr, twoF / aspect, twoF, oneF);
    callGuest<void>(kDrawQuadPassAddr, drawCtx, addOffset(subC8c, 0x18u), mtx44Ptr,
                    guestAddrToPtr(kIdentityProjMtxGlobalAddr), guestAddrToPtr(kColorWhiteAddr));

    const f32 pointEightF = readGuestF32(kFloatPointEightAddr);
    configureAndApplyBlendCtx(gfxCtxPtr, drawCtx, halfF, halfF, pointEightF, oneF, 4u);

    const f32 selfRad = readF32(addOffset(self, 0x10u));
    const f32 diamScaled = (selfRad + selfRad) * invScale;
    botw::GuestLocal<Vec3fRaw> scaleV;
    scaleV->x = diamScaled / aspect;
    scaleV->y = diamScaled;
    scaleV->z = oneF;

    botw::GuestLocal<Vec3fRaw> transV;
    transV->x = ((readF32(pairVec) - readF32(c8cVec)) * invScale) / aspect;
    transV->y = -((readF32(addOffset(pairVec, 8u)) - readF32(addOffset(c8cVec, 8u))) * invScale);
    transV->z = zeroF;

    callGuest<void>(kBuildScaleTransMtxAddr, mtx44Ptr, reinterpret_cast<u8*>(scaleV.ptr()),
                    reinterpret_cast<u8*>(transV.ptr()));

    const u32 pairIdx2 = readU32(addOffset(slot, 0x18u));
    u8* pairTex = (pairIdx2 < 2u) ? addOffset(pairBase, pairIdx2 * kPairStride + 0x18u)
                                  : addOffset(pairBase, 0x18u);
    callGuest<void>(kDrawQuadPassAddr, drawCtx, pairTex, mtx44Ptr,
                    guestAddrToPtr(kIdentityProjMtxGlobalAddr), guestAddrToPtr(kColorWhiteAddr));

    configureAndApplyBlendCtx(gfxCtxPtr, drawCtx, halfF, halfF, halfF, oneF, 7u);

    callGuest<void>(kMakeScaleMatrixAddr, gfxCtxPtr, invScale / aspect, -invScale, oneF);
    callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, gfxCtxPtr,
                    guestAddrToPtr(kIdentityProjMtxGlobalAddr));

    botw::GuestLocal<Vec3fRaw> lineA;
    botw::GuestLocal<Vec3fRaw> lineB;
    u8* lineAPtr = reinterpret_cast<u8*>(lineA.ptr());
    u8* lineBPtr = reinterpret_cast<u8*>(lineB.ptr());

    const f32 halfExtent = oneF / invScale;
    const f32 dx = readF32(addOffset(subC8c, 0x428u)) - readF32(c8cVec);
    const f32 dz = readF32(addOffset(subC8c, 0x430u)) - readF32(addOffset(c8cVec, 8u));
    const f32 zMin = dz - halfExtent;
    const f32 zMax = dz + halfExtent;
    const f32 xMin = dx - halfExtent;
    const f32 xMax = dx + halfExtent;

    drawDirectLine(drawCtx, lineA.ptr(), lineB.ptr(), xMin, zMin, oneF, xMin, zMax, oneF,
                   kColorWhiteAddr, oneF);
    drawDirectLine(drawCtx, lineB.ptr(), lineA.ptr(), xMax, zMin, oneF, xMax, zMax, oneF,
                   kColorWhiteAddr, oneF);
    drawDirectLine(drawCtx, lineB.ptr(), lineA.ptr(), xMin, zMin, oneF, xMax, zMin, oneF,
                   kColorWhiteAddr, oneF);
    drawDirectLine(drawCtx, lineB.ptr(), lineA.ptr(), xMin, zMax, oneF, xMax, zMax, oneF,
                   kColorWhiteAddr, oneF);
    drawDirectLine(drawCtx, lineB.ptr(), lineA.ptr(), dx, zMin, oneF, dx, zMax, oneF,
                   kColorCrosshairAddr, oneF);
    drawDirectLine(drawCtx, lineB.ptr(), lineA.ptr(), xMin, dz, oneF, xMax, dz, oneF,
                   kColorCrosshairAddr, oneF);

    const u32 pairIdx3 = readU32(addOffset(slot, 0x18u));
    const u32 otherIdx3 = (pairIdx3 == 0u) ? 1u : 0u;
    const f32 curX = readF32(addOffset(
        (pairIdx3 < 2u) ? addOffset(pairBase, pairIdx3 * kPairStride) : pairBase, 0x404u));
    const f32 otherX = readF32(addOffset(pairBase, otherIdx3 * kPairStride + 0x404u));
    const f32 negOneF = readGuestF32(kFloatNegOneAddr);

    if (!(curX == otherX)) {
        const f32 deltaX = readF32(addOffset(curPair, 0x404u)) -
                           readF32(addOffset(pairBase, otherIdx3 * kPairStride + 0x404u));
        const f32 invRad = oneF / readF32(addOffset(self, 0x10u));
        const f32 signX = fselFloat(deltaX, oneF, negOneF);
        const f32 invExt = oneF / readF32(addOffset(subC8c, 0x424u));
        const f32 absDX = std::fabs(deltaX);
        const f32 normDXExt = absDX * invExt;
        const f32 normDXRad = absDX * invRad;

        callGuest<void>(kMakeScaleMatrixAddr, gfxCtxPtr, oneF / aspect, oneF, oneF);
        callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, gfxCtxPtr,
                        guestAddrToPtr(kIdentityProjMtxGlobalAddr));

        const f32 halfAbsDX = absDX * halfF;
        const f32 fullHeight = (readGuestF32(kFloatTwoAddr) / invRad) * invExt;
        const f32 negHalfF = readGuestF32(kFloatNegHalfAddr);
        const f32 yLo = negHalfF * fullHeight;
        const f32 xLo = negHalfF * normDXExt;
        const f32 yHi = halfF * fullHeight;
        const f32 xHi = halfF * normDXExt;

        {
            const f32 offX = strictMulF32(signX, readF32(addOffset(self, 0x10u)) - halfAbsDX);
            const f32 px0 = ppcFmadds((readF32(addOffset(curPair, 0x404u)) + offX) -
                                          readF32(addOffset(subC8c, 0x404u)),
                                      invExt, xLo);
            const f32 py0 =
                ppcFnmsubs(readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(subC8c, 0x40cu)),
                           invExt, yLo);
            const f32 px1 = ppcFmadds((readF32(addOffset(curPair, 0x404u)) + offX) -
                                          readF32(addOffset(subC8c, 0x404u)),
                                      invExt, xLo);
            const f32 py1 =
                ppcFnmsubs(readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(subC8c, 0x40cu)),
                           invExt, yHi);
            drawDirectLine(drawCtx, lineA.ptr(), lineB.ptr(), px0, py0, oneF, px1, py1, oneF,
                           kColorCageBAddr, oneF);
        }

        {
            const f32 offX = strictMulF32(signX, readF32(addOffset(self, 0x10u)) - halfAbsDX);
            lineB->x = ppcFmadds((readF32(addOffset(curPair, 0x404u)) + offX) -
                                     readF32(addOffset(subC8c, 0x404u)),
                                 invExt, xHi);
            lineB->y =
                ppcFnmsubs(readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(subC8c, 0x40cu)),
                           invExt, yLo);
            lineB->z = oneF;
            const f32 px1 = ppcFmadds((readF32(addOffset(curPair, 0x404u)) + offX) -
                                          readF32(addOffset(subC8c, 0x404u)),
                                      invExt, xHi);
            const f32 py1 =
                ppcFnmsubs(readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(subC8c, 0x40cu)),
                           invExt, yHi);
            u8* endPt = callGuest<u8*>(kCtorVec3fAddr, lineAPtr, px1, py1, oneF);
            callGuest<void>(kDrawPrimitiveLineAddr, drawCtx, lineBPtr, endPt,
                            guestAddrToPtr(kColorCageBAddr), oneF);
        }

        auto evalXDiffX = [&](f32 xOff) -> f32 {
            const f32 shifted = ppcFmadds(signX, readF32(addOffset(self, 0x10u)) - halfAbsDX,
                                          readF32(addOffset(curPair, 0x404u)));
            return ppcFmadds(shifted - readF32(addOffset(subC8c, 0x404u)), invExt, xOff);
        };
        auto evalXDiffY = [&](f32 yOff) -> f32 {
            return ppcFnmsubs(readF32(addOffset(curPair, 0x40cu)) -
                                  readF32(addOffset(subC8c, 0x40cu)),
                              invExt, yOff);
        };
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, evalXDiffX(xLo), evalXDiffY(yLo), oneF,
                     evalXDiffX(xHi), evalXDiffY(yLo), oneF, kColorCageBAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, evalXDiffX(xLo), evalXDiffY(yHi), oneF,
                     evalXDiffX(xHi), evalXDiffY(yHi), oneF, kColorCageBAddr, oneF);

        const f32 sy = readF32(addOffset(self, 0x10u)) * invScale;
        u8* sVec = callGuest<u8*>(kCtorVec3fAddr, lineBPtr, sy / aspect, sy, oneF);
        const f32 tx =
            ((readF32(addOffset(curPair, 0x404u)) - readF32(c8cVec)) * invScale) / aspect;
        const f32 ty =
            -((readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(c8cVec, 8u))) * invScale);
        u8* tVec = callGuest<u8*>(kCtorVec3fAddr, lineAPtr, tx, ty, zeroF);
        callGuest<void>(kBuildScaleTransMtxTailAddr, gfxCtxPtr, sVec, tVec);
        callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, gfxCtxPtr,
                        guestAddrToPtr(kIdentityProjMtxGlobalAddr));

        const f32 halfNorm = strictMulF32(halfF, normDXRad);
        const f32 shiftedX = strictMulF32(signX, oneF - halfNorm);
        const f32 subX0 = ppcFmadds(readGuestF32(kFloatNegHalfAddr), normDXRad, shiftedX);
        const f32 subX1 = halfNorm + shiftedX;

        drawCtorLine(drawCtx, lineBPtr, lineAPtr, subX0, negOneF, oneF, subX0, oneF, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, subX1, negOneF, oneF, subX1, oneF, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, subX0, negOneF, oneF, subX1, negOneF, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, subX0, oneF, oneF, subX1, oneF, oneF,
                     kColorDiffSubBoxAddr, oneF);
    }

    const u32 pairIdxA = callGuest<u32>(kReadPairIndexAddr, addOffset(slot, 0x18u));
    u8* pairA = callGuest<u8*>(kGetPairSlotPtrAddr, pairBase, pairIdxA);
    const u32 pairIdxB = callGuest<u32>(kReadOtherPairIndexAddr, addOffset(slot, 0x18u));
    u8* pairB = callGuest<u8*>(kGetPairSlotPtrAddr, pairBase, pairIdxB);

    if (!(readF32(addOffset(pairA, 0x40cu)) == readF32(addOffset(pairB, 0x40cu)))) {
        const f32 deltaZ = readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(pairB, 0x40cu));
        const f32 signZ = callGuest<f32>(kFloatSignHelperAddr, deltaZ);
        const f32 absDZ = callGuest<f32>(kFloatAbsHelperAddr, deltaZ);
        const f32 invRad = oneF / readF32(addOffset(self, 0x10u));
        const f32 invExt = oneF / readF32(addOffset(subC8c, 0x424u));
        const f32 normDZRad = absDZ * invRad;
        const f32 normDZExt = absDZ * invExt;

        callGuest<void>(kAllocMatrixIfNullAddr, gfxCtxPtr);
        u8* scaleObj = callGuest<u8*>(kCtorVec3fAddr, lineAPtr, oneF / aspect, oneF, oneF);
        callGuest<void>(kSetMatrixScaleAddr, gfxCtxPtr, scaleObj);
        callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, gfxCtxPtr,
                        guestAddrToPtr(kIdentityProjMtxGlobalAddr));

        const f32 halfAbsDZ = absDZ * halfF;
        const f32 fullWidth = (readGuestF32(kFloatTwoAddr) / invRad) * invExt;
        const f32 negHalfF = readGuestF32(kFloatNegHalfAddr);
        const f32 zLo = negHalfF * normDZExt;
        const f32 xLo = negHalfF * fullWidth;
        const f32 zHi = halfF * normDZExt;
        const f32 xHi = halfF * fullWidth;

        auto evalZDiffX = [&](f32 xOff) -> f32 {
            return ppcFmadds(readF32(addOffset(curPair, 0x404u)) -
                                 readF32(addOffset(subC8c, 0x404u)),
                             invExt, xOff);
        };
        auto evalZDiffY = [&](f32 zOff) -> f32 {
            const f32 shifted = ppcFmadds(signZ, readF32(addOffset(self, 0x10u)) - halfAbsDZ,
                                          readF32(addOffset(curPair, 0x40cu)));
            return ppcFnmsubs(shifted - readF32(addOffset(subC8c, 0x40cu)), invExt, zOff);
        };

        drawCtorLine(drawCtx, lineAPtr, lineBPtr, evalZDiffX(xLo), evalZDiffY(zLo), oneF,
                     evalZDiffX(xLo), evalZDiffY(zHi), oneF, kColorCageBAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, evalZDiffX(xHi), evalZDiffY(zLo), oneF,
                     evalZDiffX(xHi), evalZDiffY(zHi), oneF, kColorCageBAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, evalZDiffX(xLo), evalZDiffY(zLo), oneF,
                     evalZDiffX(xHi), evalZDiffY(zLo), oneF, kColorCageBAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, evalZDiffX(xLo), evalZDiffY(zHi), oneF,
                     evalZDiffX(xHi), evalZDiffY(zHi), oneF, kColorCageBAddr, oneF);

        const f32 sy = readF32(addOffset(self, 0x10u)) * invScale;
        u8* sVec = callGuest<u8*>(kCtorVec3fAddr, lineBPtr, sy / aspect, sy, oneF);
        const f32 tx =
            ((readF32(addOffset(curPair, 0x404u)) - readF32(c8cVec)) * invScale) / aspect;
        const f32 ty =
            -((readF32(addOffset(curPair, 0x40cu)) - readF32(addOffset(c8cVec, 8u))) * invScale);
        u8* tVec = callGuest<u8*>(kCtorVec3fAddr, lineAPtr, tx, ty, zeroF);
        callGuest<void>(kBuildScaleTransMtxTailAddr, gfxCtxPtr, sVec, tVec);
        callGuest<void>(kSetupPrimitiveRendererAddr, drawCtx, gfxCtxPtr,
                        guestAddrToPtr(kIdentityProjMtxGlobalAddr));

        const f32 halfNorm = strictMulF32(halfF, normDZRad);
        const f32 shiftedZ = strictMulF32(signZ, oneF - halfNorm);
        const f32 subY0 = ppcFmsubs(readGuestF32(kFloatNegHalfAddr), normDZRad, shiftedZ);
        const f32 subY1 = halfNorm - shiftedZ;

        drawCtorLine(drawCtx, lineBPtr, lineAPtr, negOneF, subY0, oneF, negOneF, subY1, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, oneF, subY0, oneF, oneF, subY1, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, negOneF, subY0, oneF, oneF, subY0, oneF,
                     kColorDiffSubBoxAddr, oneF);
        drawCtorLine(drawCtx, lineBPtr, lineAPtr, negOneF, subY1, oneF, oneF, subY1, oneF,
                     kColorDiffSubBoxAddr, oneF);
    }
#endif
}

} // namespace ksys

BOTW_EXPORT(0x035a94dc, &ksys::drawWaterCageDebug035a94dc);
BOTW_EXPORT(0x035aadf0, &ksys::drawWaterDebug035aadf0);
