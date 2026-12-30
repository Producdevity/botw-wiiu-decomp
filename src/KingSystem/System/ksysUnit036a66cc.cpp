#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace xlink2 {
u8* initTextureSamplerObject_03aee2e0(u8* self, const u8* resDesc, u8* extraData);
} // namespace xlink2

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kEndianModeGlobalAddr = 0x10549fe8u;
constexpr u32 kEndianConvTableBaseAddr = 0x102630d8u;

constexpr u32 kDelegateVtblWidthBufAddr = 0x10304988u;
constexpr u32 kDelegateFnWidthBufAddr = 0x036a7914u;
constexpr u32 kDelegateVtblTempPoolAddr = 0x103049a0u;
constexpr u32 kDelegateFnTempPoolAddr = 0x036a7988u;

constexpr u32 kAxisFallbackXAddr = 0x10549ddcu;
constexpr u32 kAxisFallbackYAddr = 0x10549de8u;

constexpr u32 kConstOneAddr = 0x10304948u;
constexpr u32 kConstZeroAddr = 0x1030494cu;
constexpr u32 kConstHalfAddr = 0x103049b8u;
constexpr u32 kConstNegTwoAddr = 0x103049c0u;
constexpr u32 kConstNegThreeAddr = 0x103049c4u;
constexpr u32 kConstThreeAddr = 0x103049c8u;
constexpr u32 kConstLeafThresholdAddr = 0x103049e4u;
constexpr u32 kConstMaxDirectLengthAddr = 0x103049f0u;
constexpr u32 kConstInvMaxDirectLengthAddr = 0x103049f4u;
constexpr u32 kConstSampleEpsilonAddr = 0x10304a00u;
constexpr u32 kConstMaxU16Addr = 0x10304a04u;

constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
constexpr u32 kOperatorNewAlignedAddr = 0x0308e5b4u;
constexpr u32 kFindContainHeapAddr = 0x030a9eb8u;
constexpr u32 kGetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kInitBvhNodeAddr = 0x036a0668u;
constexpr u32 kSampleSegmentArcLengthAddr = 0x036a2790u;
constexpr u32 kBuildBvhSubtreeAddr = 0x036a6720u;
constexpr u32 kSetSplineFlagsAddr = 0x036a7048u;
constexpr u32 kFitObbFromPointsAddr = 0x036bb538u;
constexpr u32 kFitObbFromSampleRangeAddr = 0x036bb83cu;
constexpr u32 kExtractObbCornersAddr = 0x036bbb40u;
constexpr u32 kComputeObbAabbAddr = 0x036bbc1cu;
constexpr u32 kAllocSplineTextureAddr = 0x036bdaa4u;
constexpr u32 kFreeGpuSurfaceAddr = 0x03a4d6dcu;
constexpr u32 kFlushGpuRangeAddr = 0x03a4d724u;
constexpr u32 kInitTextureDataAddr = 0x03a7e38cu;
constexpr u32 kFinalizeTextureDataAddr = 0x03a81644u;
constexpr u32 kCopyTextureDataAddr = 0x03a82dc8u;
constexpr u32 kCrossVec3Addr = 0x03c6fc8cu;
constexpr u32 kObbCornersStride = 0x60u;
#endif

constexpr u32 kSegmentStride = 0x48u;
constexpr u32 kBvhNodeStride = 0x54u;
constexpr u32 kSampleStride = 0x10u;

struct SplineVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(SplineVec3, 0x0cu);

struct SplineBufferHeader {
    botw::be<u32> size;
    botw::gptr<u8> data;
};
BOTW_CHECK_SIZE(SplineBufferHeader, 0x08u);
BOTW_CHECK_OFFSET(SplineBufferHeader, size, 0x00u);
BOTW_CHECK_OFFSET(SplineBufferHeader, data, 0x04u);

struct SplineCleanupDelegate {
    botw::be<u32> vtable;
    botw::gptr<u8> target;
    botw::be<u16> delta;
    botw::be<s16> vtableIdx;
    botw::be<u32> funcAddr;
};
BOTW_CHECK_SIZE(SplineCleanupDelegate, 0x10u);
BOTW_CHECK_OFFSET(SplineCleanupDelegate, vtable, 0x00u);
BOTW_CHECK_OFFSET(SplineCleanupDelegate, target, 0x04u);
BOTW_CHECK_OFFSET(SplineCleanupDelegate, funcAddr, 0x0cu);

struct SplineSurfaceMemRef {
    botw::be<u32> baseAddr;
    botw::be<u32> offset;
    botw::be<u32> handle;
};
BOTW_CHECK_SIZE(SplineSurfaceMemRef, 0x0cu);

struct SplineTextureDesc {
    std::array<u8, 0xa0> raw;
};
BOTW_CHECK_SIZE(SplineTextureDesc, 0xa0u);

struct SplineSampleContext {
    botw::gptr<u8> segPtr;
    botw::be<u32> segIdx;
    botw::be<f32> step;
    botw::be<f32> epsilon;
    botw::be<f32> curDist;
    botw::be<f32> stepSq;
    botw::be<u32> bufCap;
    botw::gptr<u8> bufPtr;
    botw::be<s32> bufCount;
};
BOTW_CHECK_SIZE(SplineSampleContext, 0x24u);
BOTW_CHECK_OFFSET(SplineSampleContext, step, 0x08u);
BOTW_CHECK_OFFSET(SplineSampleContext, bufCap, 0x18u);
BOTW_CHECK_OFFSET(SplineSampleContext, bufPtr, 0x1cu);
BOTW_CHECK_OFFSET(SplineSampleContext, bufCount, 0x20u);

struct SplineBvhTempPool {
    botw::be<u32> capacity;
    botw::be<u32> pointCount;
    botw::gptr<u8> rawBuffer;
    botw::be<u32> alignedBufferAddr;
};
BOTW_CHECK_SIZE(SplineBvhTempPool, 0x10u);
BOTW_CHECK_OFFSET(SplineBvhTempPool, pointCount, 0x04u);
BOTW_CHECK_OFFSET(SplineBvhTempPool, rawBuffer, 0x08u);
BOTW_CHECK_OFFSET(SplineBvhTempPool, alignedBufferAddr, 0x0cu);

struct SplineBvhBuildContext {
    botw::gptr<u8> nodeBuffer;
    botw::gptr<u8> sampleBuffer;
    botw::be<f32> sampleStep;
    std::array<botw::be<u32>, 32> depthCounts;
    botw::gptr<SplineBvhTempPool> tempPool;
};
BOTW_CHECK_SIZE(SplineBvhBuildContext, 0x90u);
BOTW_CHECK_OFFSET(SplineBvhBuildContext, nodeBuffer, 0x00u);
BOTW_CHECK_OFFSET(SplineBvhBuildContext, sampleBuffer, 0x04u);
BOTW_CHECK_OFFSET(SplineBvhBuildContext, sampleStep, 0x08u);
BOTW_CHECK_OFFSET(SplineBvhBuildContext, depthCounts, 0x0cu);
BOTW_CHECK_OFFSET(SplineBvhBuildContext, tempPool, 0x8cu);

struct Float3 {
    f32 x;
    f32 y;
    f32 z;
};

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline void writeU32(u8* ptr, u32 value) {
    const botw::be<u32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU16(u8* ptr, u16 value) {
    const botw::be<u16> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline void writeF32(u8* ptr, f32 value) {
    const botw::be<f32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writePtr(u8* ptr, u8* value) {
    const botw::gptr<u8> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline Float3 loadFloat3(const u8* ptr) {
    return {readF32(ptr), readF32(ptr + 4u), readF32(ptr + 8u)};
}

inline void storeFloat3(u8* ptr, const Float3& v) {
    writeF32(ptr, v.x);
    writeF32(ptr + 4u, v.y);
    writeF32(ptr + 8u, v.z);
}

inline u32 floatToBits(f32 v) { return std::bit_cast<u32>(v); }

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 fsel(f32 cond, f32 ifNonNeg, f32 ifNegOrNaN) {
    return cond >= 0.0f ? ifNonNeg : ifNegOrNaN;
}

inline s32 ppcFctiwz(f32 val) {
    const f64 d = static_cast<f64>(val);
    if (std::isnan(d)) {
        return static_cast<s32>(0x80000000u);
    }
    if (d >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (d <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(d);
}

inline f32 invSqrtRefine(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 refine = -static_cast<f32>(
        std::fma(static_cast<f64>(estSq), static_cast<f64>(value), -static_cast<f64>(threeConst)));
    return refine * halfEst;
}

#if BOTW_GUEST_LAYOUT
inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 raw = readGuestU32(addr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}
#endif

inline f32 constZero() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstZeroAddr);
#else
    return 0.0f;
#endif
}

inline f32 constOne() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstOneAddr);
#else
    return 1.0f;
#endif
}

inline f32 constHalf() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstHalfAddr);
#else
    return 0.5f;
#endif
}

inline f32 constNegTwo() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstNegTwoAddr);
#else
    return -2.0f;
#endif
}

inline f32 constNegThree() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstNegThreeAddr);
#else
    return -3.0f;
#endif
}

inline f32 constThree() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstThreeAddr);
#else
    return 3.0f;
#endif
}

inline f32 constLeafThreshold() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstLeafThresholdAddr);
#else
    return 10.0f;
#endif
}

inline f32 constMaxDirectLength() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstMaxDirectLengthAddr);
#else
    return 8192.0f;
#endif
}

inline f32 constInvMaxDirectLength() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstInvMaxDirectLengthAddr);
#else
    return 1.0f / 8192.0f;
#endif
}

inline f32 constSampleEpsilon() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstSampleEpsilonAddr);
#else
    return 0.001f;
#endif
}

inline f32 constMaxU16() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstMaxU16Addr);
#else
    return 65535.0f;
#endif
}

inline u8* callHeapAlloc(u8* heap, u32 size, s32 alignment) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(heap + 0x0cu);
    const u32 fn = readU32(botw::guest_to_host<u8>(vtbl) + 0x34u);
    return botw::abi::call<u8*>(fn, heap, size, alignment);
#else
    (void)heap;
    (void)size;
    (void)alignment;
    return nullptr;
#endif
}

#if BOTW_GUEST_LAYOUT
inline void callHeapFree(u8* heap, u8* ptr) {
    const u32 vtbl = readU32(heap + 0x0cu);
    const u32 fn = readU32(botw::guest_to_host<u8>(vtbl) + 0x3cu);
    botw::abi::call<void>(fn, heap, ptr);
}
#endif

inline u8* resolveHeap(u8* heap) {
    if (heap != nullptr) {
        return heap;
    }
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(kGetCurrentHeapAddr, readGuestPtr(kHeapMgrInstanceAddr));
#else
    return nullptr;
#endif
}

inline void freeBufferViaHeapMgr(u8* bufferPtr) {
#if BOTW_GUEST_LAYOUT
    u8* heap =
        botw::abi::call<u8*>(kFindContainHeapAddr, readGuestPtr(kHeapMgrInstanceAddr), bufferPtr);
    callHeapFree(heap, bufferPtr);
#else
    (void)bufferPtr;
#endif
}

inline void invokeCleanupDelegate(SplineCleanupDelegate* delegate) {
    if (delegate == nullptr) {
        return;
    }
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = static_cast<u32>(delegate->vtable);
    const u32 fn = readU32(botw::guest_to_host<u8>(vtbl) + 0x0cu);
    botw::abi::call<void>(fn, delegate);
#endif
}

inline u32 convertEndianU32(u32 fnAddr, u32 bits) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(fnAddr, bits);
#else
    (void)fnAddr;
    return bits;
#endif
}

inline u16 convertEndianU16(u32 fnAddr, u16 val) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(botw::abi::call<u32>(fnAddr, static_cast<u32>(val)));
#else
    (void)fnAddr;
    return val;
#endif
}

inline u8* getSegmentChecked(const u8* spline, u32 index) {
    const u32 count = readU32(spline + 0x14u);
    u8* base = readPtr(spline + 0x18u);
    if (index < count) {
        base += index * kSegmentStride;
    }
    return base;
}

inline std::array<f32, 4> computeScalarHermite(f32 a, f32 b, f32 m0, f32 m1, f32 negTwoVal,
                                               f32 negThreeVal, f32 threeVal, f32 zeroVal) {
    const f32 bZero = b * zeroVal;
    const f32 m1Zero = m1 * zeroVal;
    const f32 c0 = (fmadds(b, negTwoVal, a + a) + m0) + m1;
    const f32 c1 = fmadds(m0, negTwoVal, fmadds(a, negThreeVal, b * threeVal)) - m1;
    const f32 c2 = (fmadds(a, zeroVal, bZero) + m0) + m1Zero;
    const f32 c3 = fmadds(m0, zeroVal, a + bZero) + m1Zero;
    return {c0, c1, c2, c3};
}

inline void writeSwappedFloat4(u8* dst, u32 convU32Fn, const std::array<f32, 4>& vals) {
    for (u32 i = 0u; i < 4u; ++i) {
        writeU32(dst + i * 4u, convertEndianU32(convU32Fn, floatToBits(vals[i])));
    }
}

inline u8* getTexDataPtr(const SplineTextureDesc* desc) {
#if BOTW_GUEST_LAYOUT
    const u32 base = readU32(desc->raw.data() + 0x00u);
    const u32 off = readU32(desc->raw.data() + 0x04u);
    return botw::guest_to_host<u8>(base + off);
#else
    (void)desc;
    return nullptr;
#endif
}

inline void finalizeAndCopyTexture(SplineTextureDesc* texDesc, u8* targetSlot) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<SplineSurfaceMemRef> refA;
    botw::GuestLocal<SplineSurfaceMemRef> refB;
    const u32 w0 = readU32(texDesc->raw.data() + 0x00u);
    const u32 w1 = readU32(texDesc->raw.data() + 0x04u);
    const u32 w2 = readU32(texDesc->raw.data() + 0x08u);
    refA->baseAddr = w0;
    refA->offset = w1;
    refA->handle = w2;
    refB->baseAddr = w0;
    refB->offset = w1;
    refB->handle = w2;
    botw::abi::call<void>(kFinalizeTextureDataAddr, texDesc, refB.ptr(), 0u);

    refA->baseAddr = readU32(texDesc->raw.data() + 0x00u);
    refA->offset = readU32(texDesc->raw.data() + 0x04u);
    refA->handle = readU32(texDesc->raw.data() + 0x08u);
    const u32 flushSize = readU32(texDesc->raw.data() + 0x38u);
    botw::abi::call<void>(kFlushGpuRangeAddr, refA.ptr(), flushSize);
    botw::abi::call<void>(kCopyTextureDataAddr, targetSlot, texDesc);
#else
    (void)texDesc;
    (void)targetSlot;
#endif
}

inline void freeSurfaceMemRef(const u8* src) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<SplineSurfaceMemRef> ref;
    ref->baseAddr = readU32(src + 0x00u);
    ref->offset = readU32(src + 0x04u);
    ref->handle = readU32(src + 0x08u);
    botw::abi::call<void>(kFreeGpuSurfaceAddr, ref.ptr());
#else
    (void)src;
#endif
}

inline void expandBvhLeafAabb(u8* node, SplineBvhBuildContext* ctx, f32 startDist, f32 endDist,
                              f32 zeroVal, f32 halfVal, f32 threeVal) {
    const f32 step = static_cast<f32>(ctx->sampleStep);
    const f32 startRatio = startDist / step;
    s32 startIdx = ppcFctiwz(startRatio);
    if (static_cast<f32>(static_cast<f64>(startIdx)) != startRatio && startRatio < zeroVal) {
        --startIdx;
    }

    const f32 endRatio = endDist / step;
    s32 endIdx = ppcFctiwz(endRatio);
    if (static_cast<f32>(static_cast<f64>(endIdx)) != endRatio && !(endRatio < zeroVal)) {
        ++endIdx;
    }

    u8* sampleBuf = static_cast<u8*>(ctx->sampleBuffer);
    if (startIdx < 0) {
        startIdx = 0;
    }
    const s32 sampleCount = static_cast<s32>(readU32(sampleBuf + 0x00u));
    if (endIdx >= sampleCount) {
        endIdx = sampleCount - 1;
    }

#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kFitObbFromSampleRangeAddr, node + 0x2cu, readPtr(sampleBuf + 0x04u),
                          startIdx, endIdx);
#endif

    if (startIdx <= endIdx) {
        f32 maxWidth = readF32(node + 0x28u);
        s32 idx = startIdx;
        do {
            u8* curBuf = static_cast<u8*>(ctx->sampleBuffer);
            const u32 count = readU32(curBuf + 0x00u);
            u8* elem = readPtr(curBuf + 0x04u);
            if (static_cast<u32>(idx) < count) {
                elem += static_cast<u32>(idx) * kSampleStride;
            }
            if (maxWidth < readF32(elem + 0x0cu)) {
                const u32 count2 = readU32(curBuf + 0x00u);
                u8* elem2 = readPtr(curBuf + 0x04u);
                if (static_cast<u32>(idx) < count2) {
                    elem2 += static_cast<u32>(idx) * kSampleStride;
                }
                maxWidth = readF32(elem2 + 0x0cu);
                writeF32(node + 0x28u, maxWidth);
            }
            idx = static_cast<s32>(static_cast<u32>(idx) + 1u);
        } while (idx <= endIdx);
    }

#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kComputeObbAabbAddr, node + 0x08u, node + 0x2cu);
#endif

    u8* sampleBufAfter = static_cast<u8*>(ctx->sampleBuffer);
    const u32 countA = readU32(sampleBufAfter + 0x00u);
    u8* p0Ptr = readPtr(sampleBufAfter + 0x04u);
    if (static_cast<u32>(startIdx) < countA) {
        p0Ptr += static_cast<u32>(startIdx) * kSampleStride;
    }
    const Float3 p0 = loadFloat3(p0Ptr);

    const u32 countB = readU32(sampleBufAfter + 0x00u);
    u8* p1Ptr = readPtr(sampleBufAfter + 0x04u);
    if (static_cast<u32>(endIdx) < countB) {
        p1Ptr += static_cast<u32>(endIdx) * kSampleStride;
    }
    const Float3 p1 = loadFloat3(p1Ptr);

    botw::GuestLocal<SplineVec3> dirVec;
    const f32 dx = p1.x - p0.x;
    const f32 dy = p1.y - p0.y;
    const f32 dz = p1.z - p0.z;
    dirVec->x = dx;
    dirVec->y = dy;
    dirVec->z = dz;

    const f32 dirLenSq = fmadds(dz, dz, fmadds(dx, dx, dy * dy));
    Float3 offset{};
    bool usedTangent = false;
    if (dirLenSq > zeroVal) {
        const f32 invDirLen = invSqrtRefine(dirLenSq, threeVal, halfVal);
        const f32 dirLen = dirLenSq * invDirLen;
        dirVec->x = dx * invDirLen;
        dirVec->y = dy * invDirLen;
        dirVec->z = dz * invDirLen;

        if (dirLen > zeroVal) {
            usedTangent = true;
            botw::GuestLocal<SplineVec3> sideVec;
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kCrossVec3Addr, botw::guest_to_host<u8>(kAxisFallbackYAddr),
                                  dirVec.ptr(), sideVec.ptr());
#endif
            const f32 sx = static_cast<f32>(sideVec->x);
            const f32 sy = static_cast<f32>(sideVec->y);
            const f32 sz = static_cast<f32>(sideVec->z);
            const f32 sideLenSq = fmadds(sz, sz, fmadds(sx, sx, sy * sy));
            bool primaryValid = false;
            if (sideLenSq > zeroVal) {
                const f32 invSideLen = invSqrtRefine(sideLenSq, threeVal, halfVal);
                const f32 sideLen = sideLenSq * invSideLen;
                const f32 nsx = sx * invSideLen;
                const f32 nsy = sy * invSideLen;
                const f32 nsz = sz * invSideLen;
                sideVec->x = nsx;
                sideVec->y = nsy;
                sideVec->z = nsz;
                if (sideLen > zeroVal) {
                    primaryValid = true;
                    const f32 w = readF32(node + 0x28u);
                    offset = {nsx * w, nsy * w, nsz * w};
                }
            }
            if (!primaryValid) {
#if BOTW_GUEST_LAYOUT
                botw::abi::call<void>(kCrossVec3Addr, botw::guest_to_host<u8>(kAxisFallbackXAddr),
                                      dirVec.ptr(), sideVec.ptr());
#endif
                f32 fx = static_cast<f32>(sideVec->x);
                f32 fy = static_cast<f32>(sideVec->y);
                f32 fz = static_cast<f32>(sideVec->z);
                const f32 fallbackLenSq = fmadds(fz, fz, fmadds(fx, fx, fy * fy));
                if (fallbackLenSq > zeroVal) {
                    const f32 invFallbackLen = invSqrtRefine(fallbackLenSq, threeVal, halfVal);
                    fx *= invFallbackLen;
                    fy *= invFallbackLen;
                    fz *= invFallbackLen;
                    sideVec->x = fx;
                    sideVec->y = fy;
                    sideVec->z = fz;
                }
                const f32 w = readF32(node + 0x28u);
                offset = {fx * w, fy * w, fz * w};
            }
        }
    }
    if (!usedTangent) {
        const f32 w = readF32(node + 0x28u);
        offset = {w, zeroVal, w};
    }

    const Float3 halfOffset{offset.x * halfVal, offset.y * halfVal, offset.z * halfVal};
    const Float3 curMin = loadFloat3(node + 0x08u);
    const Float3 curMax = loadFloat3(node + 0x14u);

    const std::array<Float3, 4> corners{{
        {curMin.x - halfOffset.x, curMin.y - halfOffset.y, curMin.z - halfOffset.z},
        {curMin.x + halfOffset.x, curMin.y + halfOffset.y, curMin.z + halfOffset.z},
        {curMax.x - halfOffset.x, curMax.y - halfOffset.y, curMax.z - halfOffset.z},
        {curMax.x + halfOffset.x, curMax.y + halfOffset.y, curMax.z + halfOffset.z},
    }};

    Float3 outMin = corners[0];
    Float3 outMax = corners[0];
    for (u32 i = 1u; i < 4u; ++i) {
        const Float3& c = corners[i];
        if (outMin.x > c.x) {
            outMin.x = c.x;
        } else if (outMax.x < c.x) {
            outMax.x = c.x;
        }
        if (outMin.y > c.y) {
            outMin.y = c.y;
        } else if (outMax.y < c.y) {
            outMax.y = c.y;
        }
        if (outMin.z > c.z) {
            outMin.z = c.z;
        } else if (outMax.z < c.z) {
            outMax.z = c.z;
        }
    }
    storeFloat3(node + 0x08u, outMin);
    storeFloat3(node + 0x14u, outMax);
}

inline void mergeBvhChildren(u8* node, SplineBvhBuildContext* ctx) {
    std::array<std::array<u8*, 16>, 2> frontier{};
    frontier[0][0] = readPtr(node + 0x00u);
    frontier[0][1] = readPtr(node + 0x04u);

    u32 curBuf = 0u;
    u32 count = 2u;
    u32 shift = 1u;
    for (u32 level = 0u; level < 3u; ++level) {
        if (readPtr(frontier[curBuf][0] + 0x00u) == nullptr) {
            break;
        }
        const u32 n = 1u << shift;
        const u32 nextBuf = 1u - curBuf;
        for (u32 i = 0u; i < n; ++i) {
            u8* child = frontier[curBuf][i];
            frontier[nextBuf][i * 2u] = readPtr(child + 0x00u);
            frontier[nextBuf][i * 2u + 1u] = readPtr(child + 0x04u);
        }
        count = 2u << shift;
        ++shift;
        curBuf = nextBuf;
    }

    SplineBvhTempPool* pool = static_cast<SplineBvhTempPool*>(ctx->tempPool);
    pool->pointCount = count << 3u;
    for (u32 i = 0u; i < count; ++i) {
#if BOTW_GUEST_LAYOUT
        SplineBvhTempPool* curPool = static_cast<SplineBvhTempPool*>(ctx->tempPool);
        u8* dst = static_cast<u8*>(curPool->rawBuffer) + i * kObbCornersStride;
        botw::abi::call<void>(kExtractObbCornersAddr, dst, frontier[curBuf][i] + 0x2cu);
#endif
    }
#if BOTW_GUEST_LAYOUT
    SplineBvhTempPool* finalPool = static_cast<SplineBvhTempPool*>(ctx->tempPool);
    botw::abi::call<void>(kFitObbFromPointsAddr, node + 0x2cu,
                          static_cast<u8*>(finalPool->rawBuffer), 0u,
                          static_cast<u32>(finalPool->pointCount));
#endif

    const u8* left = readPtr(node + 0x00u);
    const u8* right = readPtr(node + 0x04u);

    const f32 rMaxW = readF32(right + 0x28u);
    const f32 lMaxW = readF32(left + 0x28u);
    writeF32(node + 0x28u, fsel(rMaxW - lMaxW, rMaxW, lMaxW));

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 minOff = 0x08u + axis * 4u;
        const f32 lMin = readF32(left + minOff);
        const f32 rMin = readF32(right + minOff);
        writeF32(node + minOff, fsel(rMin - lMin, lMin, rMin));
    }
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 maxOff = 0x14u + axis * 4u;
        const f32 lMax = readF32(left + maxOff);
        const f32 rMax = readF32(right + maxOff);
        writeF32(node + maxOff, fsel(rMax - lMax, rMax, lMax));
    }
}

} // namespace

namespace ksys {

bool buildSplineLookupTextures(u8* self, u8* outSampleBuf, u8* texMemMgr, u8* heap) {
    const f32 totalLen = readF32(self + 0x1cu);
    const f32 maxDirectLen = constMaxDirectLength();
    writeF32(self + 0x20u, constOne());
    if (totalLen > maxDirectLen) {
        writeF32(self + 0x20u, totalLen * constInvMaxDirectLength());
    }

    botw::GuestLocal<SplineBufferHeader> widthCoeffBuf;
    widthCoeffBuf->size = 0u;
    widthCoeffBuf->data = nullptr;

    botw::GuestLocal<SplineCleanupDelegate> widthGuard;
#if BOTW_GUEST_LAYOUT
    widthGuard->vtable = kDelegateVtblWidthBufAddr;
    widthGuard->target = reinterpret_cast<u8*>(widthCoeffBuf.ptr());
    widthGuard->delta = 0u;
    widthGuard->vtableIdx = -1;
    widthGuard->funcAddr = kDelegateFnWidthBufAddr;
#else
    widthGuard->vtable = 0u;
    widthGuard->target = nullptr;
    widthGuard->delta = 0u;
    widthGuard->vtableIdx = -1;
    widthGuard->funcAddr = 0u;
#endif

    const u32 initSegCount = readU32(self + 0x14u);
    const u32 coeffFloatCount = initSegCount << 2u;
    if (static_cast<s32>(coeffFloatCount) <= 0) {
        invokeCleanupDelegate(widthGuard.ptr());
        return false;
    }

    u8* allocHeap = resolveHeap(heap);
    u8* coeffMem = callHeapAlloc(allocHeap, coeffFloatCount << 2u, -4);
    if (coeffMem == nullptr) {
        invokeCleanupDelegate(widthGuard.ptr());
        return false;
    }

    widthCoeffBuf->size = coeffFloatCount;
    widthCoeffBuf->data = coeffMem;

    botw::GuestLocal<SplineTextureDesc> texDesc;
#if BOTW_GUEST_LAYOUT
    const u32 texWidth1 = readU32(self + 0x14u);
    botw::abi::call<void>(kInitTextureDataAddr, texDesc.ptr());
    const u32 texOk1 = botw::abi::call<u32>(kAllocSplineTextureAddr, texDesc.ptr(), texMemMgr, 0u,
                                            0x2eu, texWidth1, 6u, 1u, 0u, 1u);
    if (texOk1 == 0u) {
        invokeCleanupDelegate(widthGuard.ptr());
        return false;
    }
#else
    (void)texMemMgr;
#endif

    u8* texBase = getTexDataPtr(texDesc.ptr());
#if BOTW_GUEST_LAYOUT
    const u32 swapIdx = (readGuestU32(kEndianModeGlobalAddr) ^ 1u) << 2u;
    const u32 convU32Fn = readGuestU32(kEndianConvTableBaseAddr + 0x10u + swapIdx);
    const u32 convU16Fn = readGuestU32(kEndianConvTableBaseAddr + 0x08u + swapIdx);
#else
    const u32 convU32Fn = 0u;
    const u32 convU16Fn = 0u;
#endif

    u32 segCount = readU32(self + 0x14u);
    if (static_cast<s32>(segCount) > 0) {
        u32 rem = segCount;
        u32 idx = 0u;
        do {
            const u8* seg = getSegmentChecked(self, idx);
            u8* dstX = texBase + idx * 16u;
            u8* dstY = texBase + (segCount + idx) * 16u;
            u8* dstZ = texBase + (segCount * 2u + idx) * 16u;

            writeU32(dstX + 0x00u, convertEndianU32(convU32Fn, readU32(seg + 0x00u)));
            writeU32(dstX + 0x04u, convertEndianU32(convU32Fn, readU32(seg + 0x0cu)));
            writeU32(dstX + 0x08u, convertEndianU32(convU32Fn, readU32(seg + 0x18u)));
            writeU32(dstX + 0x0cu, convertEndianU32(convU32Fn, readU32(seg + 0x24u)));

            writeU32(dstY + 0x00u, convertEndianU32(convU32Fn, readU32(seg + 0x04u)));
            writeU32(dstY + 0x04u, convertEndianU32(convU32Fn, readU32(seg + 0x10u)));
            writeU32(dstY + 0x08u, convertEndianU32(convU32Fn, readU32(seg + 0x1cu)));
            writeU32(dstY + 0x0cu, convertEndianU32(convU32Fn, readU32(seg + 0x28u)));

            writeU32(dstZ + 0x00u, convertEndianU32(convU32Fn, readU32(seg + 0x08u)));
            writeU32(dstZ + 0x04u, convertEndianU32(convU32Fn, readU32(seg + 0x14u)));
            writeU32(dstZ + 0x08u, convertEndianU32(convU32Fn, readU32(seg + 0x20u)));
            writeU32(dstZ + 0x0cu, convertEndianU32(convU32Fn, readU32(seg + 0x2cu)));

            --rem;
            segCount = readU32(self + 0x14u);
            ++idx;
        } while (rem != 0u);
    }

    const f32 halfVal = constHalf();
    const f32 negTwoVal = constNegTwo();
    const f32 negThreeVal = constNegThree();
    const f32 threeVal = constThree();
    const f32 zeroVal = constZero();

    auto getWidthCoeffSlot = [&](u32 floatIdx) -> u8* {
        if (floatIdx < static_cast<u32>(widthCoeffBuf->size)) {
            return static_cast<u8*>(widthCoeffBuf->data) + floatIdx * 4u;
        }
        return nullptr;
    };

    // Row 4: width Hermite coefficients (also saved in widthCoeffBuf)
    if (static_cast<s32>(segCount) > 2) {
        u8* dstRow4 = texBase + (segCount << 6u);
        u8* coeff0 = getWidthCoeffSlot(0u);
        const f32 v0 = readF32(getSegmentChecked(self, 0u) + 0x30u);
        const f32 v1 = readF32(getSegmentChecked(self, 1u) + 0x30u);
        const f32 v2 = readF32(getSegmentChecked(self, 2u) + 0x30u);

        const f32 d0 = v1 - v0;
        const f32 d1 = v2 - v1;
        const f32 m0 = (d0 + d0) * halfVal;
        const f32 m1 = (d1 + d0) * halfVal;
        const auto c =
            computeScalarHermite(v0, v1, m0, m1, negTwoVal, negThreeVal, threeVal, zeroVal);
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(coeff0 + k * 4u, c[k]);
        }
        writeSwappedFloat4(dstRow4, convU32Fn, c);

        f32 prevVal = v0;
        segCount = readU32(self + 0x14u);
        if (static_cast<s32>(segCount - 2u) > 1) {
            u32 rem = segCount - 3u;
            u32 idx = 1u;
            do {
                u8* coeffSlot = getWidthCoeffSlot(idx * 4u);
                u8* dst = texBase + (segCount * 4u + idx) * 16u;
                const f32 curVal = readF32(getSegmentChecked(self, idx) + 0x30u);
                const f32 nextVal = readF32(getSegmentChecked(self, idx + 1u) + 0x30u);
                const f32 nextNextVal = readF32(getSegmentChecked(self, idx + 2u) + 0x30u);

                const f32 t0 = ((nextVal - curVal) + (curVal - prevVal)) * halfVal;
                const f32 t1 = ((nextNextVal - nextVal) + (nextVal - curVal)) * halfVal;
                const auto mc = computeScalarHermite(curVal, nextVal, t0, t1, negTwoVal,
                                                     negThreeVal, threeVal, zeroVal);
                for (u32 k = 0u; k < 4u; ++k) {
                    writeF32(coeffSlot + k * 4u, mc[k]);
                }
                writeSwappedFloat4(dst, convU32Fn, mc);

                prevVal = curVal;
                --rem;
                segCount = readU32(self + 0x14u);
                ++idx;
            } while (rem != 0u);
        }

        const u32 lastMidIdx = segCount - 2u;
        u8* lastMidCoeff = getWidthCoeffSlot(lastMidIdx * 4u);
        u8* dstLastMid = texBase + (segCount * 4u + lastMidIdx) * 16u;
        const f32 curVal = readF32(getSegmentChecked(self, lastMidIdx) + 0x30u);
        const f32 nextVal = readF32(getSegmentChecked(self, lastMidIdx + 1u) + 0x30u);
        const f32 dCur = nextVal - curVal;
        const f32 t0 = (dCur + (curVal - prevVal)) * halfVal;
        const f32 t1 = (dCur + dCur) * halfVal;
        const auto lmc = computeScalarHermite(curVal, nextVal, t0, t1, negTwoVal, negThreeVal,
                                              threeVal, zeroVal);
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(lastMidCoeff + k * 4u, lmc[k]);
        }
        writeSwappedFloat4(dstLastMid, convU32Fn, lmc);

        segCount = readU32(self + 0x14u);
        const u32 lastIdx = segCount - 1u;
        u8* lastCoeff = getWidthCoeffSlot(lastIdx * 4u);
        u8* dstLast = texBase + (segCount * 4u + lastIdx) * 16u;
        const f32 endVal = readF32(getSegmentChecked(self, lastIdx) + 0x30u);
        const std::array<f32, 4> endC{zeroVal, zeroVal, zeroVal, endVal};
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(lastCoeff + k * 4u, endC[k]);
        }
        writeSwappedFloat4(dstLast, convU32Fn, endC);
        segCount = readU32(self + 0x14u);
    } else if (static_cast<s32>(segCount) > 1) {
        u8* dstRow4 = texBase + (segCount << 6u);
        u8* coeff0 = getWidthCoeffSlot(0u);
        const u8* segBase = readPtr(self + 0x18u);
        const f32 v0 = readF32(segBase + 0x30u);
        const f32 v1 = readF32(segBase + kSegmentStride + 0x30u);
        const std::array<f32, 4> c{zeroVal, zeroVal, v1 - v0, fmadds(v1, zeroVal, v0)};
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(coeff0 + k * 4u, c[k]);
        }
        writeSwappedFloat4(dstRow4, convU32Fn, c);
        segCount = readU32(self + 0x14u);
    } else {
        u8* dstRow4 = texBase + (segCount << 6u);
        u8* coeff0 = getWidthCoeffSlot(0u);
        const u8* segBase = readPtr(self + 0x18u);
        const f32 v0 = readF32(segBase + 0x30u);
        const std::array<f32, 4> c{zeroVal, zeroVal, zeroVal, v0};
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(coeff0 + k * 4u, c[k]);
        }
        writeSwappedFloat4(dstRow4, convU32Fn, c);
        segCount = readU32(self + 0x14u);
    }

    // Row 3: secondary scalar Hermite coefficients (+0x34)
    if (static_cast<s32>(segCount) > 2) {
        u8* dstRow3 = texBase + (segCount * 3u) * 16u;
        const f32 v0 = readF32(getSegmentChecked(self, 0u) + 0x34u);
        const f32 v1 = readF32(getSegmentChecked(self, 1u) + 0x34u);
        const f32 v2 = readF32(getSegmentChecked(self, 2u) + 0x34u);

        const f32 d0 = v1 - v0;
        const f32 d1 = v2 - v1;
        const f32 m0 = (d0 + d0) * halfVal;
        const f32 m1 = (d1 + d0) * halfVal;
        writeSwappedFloat4(
            dstRow3, convU32Fn,
            computeScalarHermite(v0, v1, m0, m1, negTwoVal, negThreeVal, threeVal, zeroVal));

        f32 prevVal = v0;
        segCount = readU32(self + 0x14u);
        if (static_cast<s32>(segCount - 2u) > 1) {
            u32 rem = segCount - 3u;
            u32 idx = 1u;
            do {
                u8* dst = texBase + (segCount * 3u + idx) * 16u;
                const f32 curVal = readF32(getSegmentChecked(self, idx) + 0x34u);
                const f32 nextVal = readF32(getSegmentChecked(self, idx + 1u) + 0x34u);
                const f32 nextNextVal = readF32(getSegmentChecked(self, idx + 2u) + 0x34u);

                const f32 t0 = ((nextVal - curVal) + (curVal - prevVal)) * halfVal;
                const f32 t1 = ((nextNextVal - nextVal) + (nextVal - curVal)) * halfVal;
                writeSwappedFloat4(dst, convU32Fn,
                                   computeScalarHermite(curVal, nextVal, t0, t1, negTwoVal,
                                                        negThreeVal, threeVal, zeroVal));

                prevVal = curVal;
                --rem;
                segCount = readU32(self + 0x14u);
                ++idx;
            } while (rem != 0u);
        }

        const u32 lastMidIdx = segCount - 2u;
        u8* dstLastMid = texBase + (segCount * 3u + lastMidIdx) * 16u;
        const f32 curVal = readF32(getSegmentChecked(self, lastMidIdx) + 0x34u);
        const f32 nextVal = readF32(getSegmentChecked(self, lastMidIdx + 1u) + 0x34u);
        const f32 dCur = nextVal - curVal;
        const f32 t0 = (dCur + (curVal - prevVal)) * halfVal;
        const f32 t1 = (dCur + dCur) * halfVal;
        writeSwappedFloat4(dstLastMid, convU32Fn,
                           computeScalarHermite(curVal, nextVal, t0, t1, negTwoVal, negThreeVal,
                                                threeVal, zeroVal));

        segCount = readU32(self + 0x14u);
        const u32 lastIdx = segCount - 1u;
        u8* dstLast = texBase + (segCount * 3u + lastIdx) * 16u;
        const f32 endVal = readF32(getSegmentChecked(self, lastIdx) + 0x34u);
        writeSwappedFloat4(dstLast, convU32Fn, {zeroVal, zeroVal, zeroVal, endVal});
        segCount = readU32(self + 0x14u);
    } else if (static_cast<s32>(segCount) > 1) {
        const u8* segBase = readPtr(self + 0x18u);
        const f32 v0 = readF32(segBase + 0x34u);
        const f32 v1 = readF32(segBase + kSegmentStride + 0x34u);
        writeSwappedFloat4(texBase + 0x60u, convU32Fn,
                           {zeroVal, zeroVal, v1 - v0, fmadds(v1, zeroVal, v0)});
        segCount = readU32(self + 0x14u);
    } else {
        u8* dstRow = texBase + (segCount << 6u);
        u8* coeff0 = getWidthCoeffSlot(0u);
        const u8* segBase = readPtr(self + 0x18u);
        const f32 v0 = readF32(segBase + 0x34u);
        const std::array<f32, 4> c{zeroVal, zeroVal, zeroVal, v0};
        for (u32 k = 0u; k < 4u; ++k) {
            writeF32(coeff0 + k * 4u, c[k]);
        }
        writeSwappedFloat4(dstRow, convU32Fn, c);
        segCount = readU32(self + 0x14u);
    }

    // Row 5: metadata and arc-length delta (+0x38, +0x3c, +0x40)
    const u32 spanCount = segCount - 1u;
    if (static_cast<s32>(spanCount) > 0) {
        u32 rem = spanCount;
        u32 idx = 0u;
        do {
            const u8* segCur = getSegmentChecked(self, idx);
            const u8* segNext = getSegmentChecked(self, idx + 1u);
            u8* dst = texBase + (segCount * 5u + idx) * 16u;
            const f32 m0 = static_cast<f32>(static_cast<f64>(readU32(segCur + 0x38u)));
            const f32 m1 = static_cast<f32>(static_cast<f64>(readU32(segCur + 0x3cu)));
            const f32 m2 = readF32(segCur + 0x40u);
            const f32 m3 = readF32(segNext + 0x40u) - m2;
            writeSwappedFloat4(dst, convU32Fn, {m0, m1, m2, m3});
            --rem;
            segCount = readU32(self + 0x14u);
            ++idx;
        } while (rem != 0u);
    }

    {
        const u32 lastIdx = segCount - 1u;
        const u8* segLast = getSegmentChecked(self, lastIdx);
        u8* dst = texBase + (segCount * 6u - 1u) * 16u;
        const f32 m0 = static_cast<f32>(static_cast<f64>(readU32(segLast + 0x38u)));
        const f32 m1 = static_cast<f32>(static_cast<f64>(readU32(segLast + 0x3cu)));
        const f32 m2 = readF32(segLast + 0x40u);
        writeSwappedFloat4(dst, convU32Fn, {m0, m1, m2, zeroVal});
    }

    finalizeAndCopyTexture(texDesc.ptr(), self + 0x1b0u);

    const f32 sampleRatio = readF32(self + 0x1cu) / readF32(self + 0x20u);
    s32 numSamples = ppcFctiwz(sampleRatio);
    if (static_cast<f32>(static_cast<f64>(numSamples)) != sampleRatio && !(sampleRatio < zeroVal)) {
        ++numSamples;
    }
    if (numSamples < 1) {
        numSamples = 1;
    }

#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kInitTextureDataAddr, texDesc.ptr());
#endif

    if (numSamples > 0) {
        u8* sampleHeap = resolveHeap(heap);
        u8* sampleMem = callHeapAlloc(sampleHeap, static_cast<u32>(numSamples) << 4u, -4);
        if (sampleMem == nullptr) {
            invokeCleanupDelegate(widthGuard.ptr());
            return false;
        }
        writeU32(outSampleBuf + 0x00u, static_cast<u32>(numSamples));
        writePtr(outSampleBuf + 0x04u, sampleMem);
    }

#if BOTW_GUEST_LAYOUT
    const u32 texOk2 = botw::abi::call<u32>(kAllocSplineTextureAddr, texDesc.ptr(), texMemMgr, 0u,
                                            5u, static_cast<u32>(numSamples), 1u, 1u, 0u, 1u);
    if (texOk2 == 0u) {
        u8* sampleMem = readPtr(outSampleBuf + 0x04u);
        if (sampleMem != nullptr) {
            freeBufferViaHeapMgr(sampleMem);
            writeU32(outSampleBuf + 0x00u, 0u);
            writePtr(outSampleBuf + 0x04u, nullptr);
        }
        freeSurfaceMemRef(self + 0x258u);
        invokeCleanupDelegate(widthGuard.ptr());
        return false;
    }
#endif

    botw::GuestLocal<SplineSampleContext> sampleCtx;
    const f32 step = readF32(self + 0x20u);
    sampleCtx->step = step;
    sampleCtx->epsilon = constSampleEpsilon();
    sampleCtx->curDist = step;
    sampleCtx->stepSq = step * step;
    sampleCtx->bufCap = 0u;
    sampleCtx->bufPtr = nullptr;
    sampleCtx->bufCount = 0;

    const s32 paramBufCap = numSamples + 2;
    u8* paramBufMem = nullptr;
    if (paramBufCap > 0) {
        u8* paramHeap = resolveHeap(heap);
        paramBufMem = callHeapAlloc(paramHeap, static_cast<u32>(paramBufCap) << 2u, -4);
    }
    if (paramBufMem == nullptr) {
        u8* sampleMem = readPtr(outSampleBuf + 0x04u);
        if (sampleMem != nullptr) {
            freeBufferViaHeapMgr(sampleMem);
            writeU32(outSampleBuf + 0x00u, 0u);
            writePtr(outSampleBuf + 0x04u, nullptr);
        }
        freeSurfaceMemRef(self + 0x258u);
        freeSurfaceMemRef(texDesc->raw.data());
        invokeCleanupDelegate(widthGuard.ptr());
        return false;
    }

    sampleCtx->bufCap = static_cast<u32>(paramBufCap);
    sampleCtx->bufPtr = paramBufMem;

    segCount = readU32(self + 0x14u);
    if (static_cast<s32>(segCount) > 0) {
        const f32 oneVal = constOne();
        u32 rem = segCount;
        u32 idx = 0u;
        do {
            sampleCtx->segPtr = getSegmentChecked(self, idx);
            sampleCtx->segIdx = idx;
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kSampleSegmentArcLengthAddr, self, sampleCtx.ptr(), zeroVal,
                                  oneVal);
#else
            (void)oneVal;
#endif
            --rem;
            segCount = readU32(self + 0x14u);
            ++idx;
        } while (rem != 0u);
    }

    while (static_cast<s32>(sampleCtx->bufCount) < numSamples) {
        const u32 writeIdx = static_cast<u32>(sampleCtx->bufCount);
        sampleCtx->bufCount = static_cast<s32>(writeIdx + 1u);
        const f32 lastParam = static_cast<f32>(static_cast<f64>(static_cast<s32>(segCount - 1u)));
        u8* dst = static_cast<u8*>(sampleCtx->bufPtr);
        if (writeIdx < static_cast<u32>(sampleCtx->bufCap)) {
            dst += writeIdx * 4u;
        }
        writeF32(dst, lastParam);
        segCount = readU32(self + 0x14u);
    }

    {
        const u32 lastWriteIdx = static_cast<u32>(sampleCtx->bufCount) - 1u;
        u8* dst = static_cast<u8*>(sampleCtx->bufPtr);
        if (lastWriteIdx < static_cast<u32>(sampleCtx->bufCap)) {
            dst += lastWriteIdx * 4u;
        }
        writeF32(dst, static_cast<f32>(static_cast<f64>(static_cast<s32>(segCount - 1u))));
    }

    u8* tex2Base = getTexDataPtr(texDesc.ptr());
    const u32 loopCount = numSamples > 0 ? static_cast<u32>(numSamples) : 1u;
    const f32 maxU16Val = constMaxU16();
    const f32 oneVal = constOne();

    for (u32 i = 0u; i < loopCount; ++i) {
        const u32 tBufCap = static_cast<u32>(sampleCtx->bufCap);
        const u8* tBufBase = static_cast<const u8*>(sampleCtx->bufPtr);
        const f32 sampleT = (i < tBufCap) ? readF32(tBufBase + i * 4u) : readF32(tBufBase);

        const u32 segIdx = static_cast<u32>(ppcFctiwz(sampleT));
        const f32 localT = sampleT - static_cast<f32>(static_cast<f64>(segIdx));
        const u8* seg = getSegmentChecked(self, segIdx);

        const Float3 c0 = loadFloat3(seg + 0x00u);
        const Float3 c1 = loadFloat3(seg + 0x0cu);
        const Float3 c2 = loadFloat3(seg + 0x18u);
        const Float3 c3 = loadFloat3(seg + 0x24u);

        const Float3 pos{
            ((c0.x * localT + c1.x) * localT + c2.x) * localT + c3.x,
            ((c0.y * localT + c1.y) * localT + c2.y) * localT + c3.y,
            ((c0.z * localT + c1.z) * localT + c2.z) * localT + c3.z,
        };

        const s32 maxSegSpan = static_cast<s32>(readU32(self + 0x14u) - 1u);
        const f32 normT = sampleT / static_cast<f32>(static_cast<f64>(maxSegSpan));
        const f32 clampedNormT = fsel(oneVal - normT, normT, oneVal);
        const u16 packedT = static_cast<u16>(ppcFctiwz(maxU16Val * clampedNormT));
        writeU16(tex2Base + i * 2u, convertEndianU16(convU16Fn, packedT));

        auto writeSampleField = [&](u32 fieldOff, f32 val) {
            const u32 sampleCount = readU32(outSampleBuf + 0x00u);
            u8* dst = readPtr(outSampleBuf + 0x04u);
            if (i < sampleCount) {
                dst += i * kSampleStride;
            }
            writeF32(dst + fieldOff, val);
        };
        writeSampleField(0x00u, pos.x);
        writeSampleField(0x04u, pos.y);
        writeSampleField(0x08u, pos.z);

        const u32 sampleCount = readU32(outSampleBuf + 0x00u);
        u8* dstW = readPtr(outSampleBuf + 0x04u);
        if (i < sampleCount) {
            dstW += i * kSampleStride;
        }
        const u8* wCoeff = getWidthCoeffSlot(segIdx * 4u);
        f32 widthVal = fmadds(readF32(wCoeff + 0x00u), localT, readF32(wCoeff + 0x04u));
        widthVal = fmadds(widthVal, localT, readF32(wCoeff + 0x08u));
        widthVal = fmadds(widthVal, localT, readF32(wCoeff + 0x0cu));
        writeF32(dstW + 0x0cu, widthVal);
    }

    u8* paramBufFinal = static_cast<u8*>(sampleCtx->bufPtr);
    if (paramBufFinal != nullptr) {
        freeBufferViaHeapMgr(paramBufFinal);
        sampleCtx->bufCap = 0u;
        sampleCtx->bufPtr = nullptr;
    }

    finalizeAndCopyTexture(texDesc.ptr(), self + 0x34u);

    xlink2::initTextureSamplerObject_03aee2e0(self + 0x32cu, self + 0xdcu, nullptr);
    xlink2::initTextureSamplerObject_03aee2e0(self + 0x3ecu, self + 0x258u, nullptr);

    writeU32(self + 0x4acu, readU32(self + 0x4acu) | 0x8u);
    invokeCleanupDelegate(widthGuard.ptr());
    return true;
}

void buildSplineBvh(u8* self, u8* sampleBuf, u8* heap) {
    botw::GuestLocal<SplineBvhTempPool> tempPool;
    botw::GuestLocal<SplineBvhBuildContext> ctx;
    std::memset(ctx.ptr(), 0, sizeof(SplineBvhBuildContext));

    ctx->nodeBuffer = self + 0x24u;
    ctx->sampleBuffer = sampleBuf;
    ctx->sampleStep = readF32(self + 0x20u);
    const f32 totalLen = readF32(self + 0x1cu);

    tempPool->capacity = 0u;
    tempPool->pointCount = 0u;
    tempPool->rawBuffer = nullptr;
    tempPool->alignedBufferAddr = 0u;

#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kOSBlockSetAddr, ctx->depthCounts.data(), 0u, 0x80u);
#else
    ctx->depthCounts.fill(0u);
#endif

    botw::GuestLocal<SplineCleanupDelegate> poolGuard;
#if BOTW_GUEST_LAYOUT
    poolGuard->vtable = kDelegateVtblTempPoolAddr;
    poolGuard->target = reinterpret_cast<u8*>(tempPool.ptr());
    poolGuard->delta = 0u;
    poolGuard->vtableIdx = -1;
    poolGuard->funcAddr = kDelegateFnTempPoolAddr;

    u8* rawPoolMem = botw::abi::call<u8*>(kOperatorNewAlignedAddr, 0xc00u, heap, -4);
    tempPool->capacity = 0x100u;
    tempPool->pointCount = 0u;
    tempPool->rawBuffer = rawPoolMem;
    tempPool->alignedBufferAddr = (botw::host_to_guest(rawPoolMem) + 31u) & ~31u;
#else
    (void)heap;
    poolGuard->vtable = 0u;
    poolGuard->target = nullptr;
    poolGuard->delta = 0u;
    poolGuard->vtableIdx = -1;
    poolGuard->funcAddr = 0u;
#endif
    ctx->tempPool = tempPool.ptr();

    const u32 rootIdx = static_cast<u32>(ctx->depthCounts[0]);
    ctx->depthCounts[0] = rootIdx + 1u;
    u8* rootNode = readPtr(static_cast<u8*>(ctx->nodeBuffer) + 0x04u) + rootIdx * kBvhNodeStride;
    writePtr(self + 0x2cu, rootNode);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kInitBvhNodeAddr, rootNode);
#endif

    const f32 leafThreshold = constLeafThreshold();
    const f32 zeroVal = constZero();
    const f32 halfVal = constHalf();
    const f32 threeVal = constThree();

    writeF32(rootNode + 0x20u, zeroVal);
    writeF32(rootNode + 0x24u, totalLen);
    writeF32(rootNode + 0x28u, zeroVal);

    if (!(totalLen > leafThreshold)) {
        expandBvhLeafAabb(rootNode, ctx.ptr(), zeroVal, totalLen, zeroVal, halfVal, threeVal);
    } else {
        const f32 halfLen = totalLen * halfVal;

        const u32 leftIdx = static_cast<u32>(ctx->depthCounts[1]) + 1u;
        ctx->depthCounts[1] = leftIdx;
        u8* leftNode =
            readPtr(static_cast<u8*>(ctx->nodeBuffer) + 0x04u) + leftIdx * kBvhNodeStride;
        writePtr(rootNode + 0x00u, leftNode);
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kInitBvhNodeAddr, leftNode);
#endif
        writeF32(leftNode + 0x20u, zeroVal);
        writeF32(leftNode + 0x24u, halfLen);
        writeF32(leftNode + 0x28u, zeroVal);

        if (!(halfLen > leafThreshold)) {
            expandBvhLeafAabb(leftNode, ctx.ptr(), zeroVal, halfLen, zeroVal, halfVal, threeVal);
        } else {
            const f32 qtrLen = halfLen * halfVal;
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kBuildBvhSubtreeAddr, ctx.ptr(), leftNode + 0x00u, 2u, zeroVal,
                                  qtrLen);
            botw::abi::call<void>(kBuildBvhSubtreeAddr, ctx.ptr(), leftNode + 0x04u, 2u, qtrLen,
                                  halfLen);
#else
            (void)qtrLen;
#endif
            mergeBvhChildren(leftNode, ctx.ptr());
        }

        const u32 rightIdx = static_cast<u32>(ctx->depthCounts[1]) + 1u;
        ctx->depthCounts[1] = rightIdx;
        u8* rightNode =
            readPtr(static_cast<u8*>(ctx->nodeBuffer) + 0x04u) + rightIdx * kBvhNodeStride;
        writePtr(rootNode + 0x04u, rightNode);
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kInitBvhNodeAddr, rightNode);
#endif
        writeF32(rightNode + 0x20u, halfLen);
        writeF32(rightNode + 0x24u, totalLen);
        writeF32(rightNode + 0x28u, zeroVal);

        if (!(totalLen - halfLen > leafThreshold)) {
            expandBvhLeafAabb(rightNode, ctx.ptr(), halfLen, totalLen, zeroVal, halfVal, threeVal);
        } else {
            const f32 midLen = (halfLen + totalLen) * halfVal;
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kBuildBvhSubtreeAddr, ctx.ptr(), rightNode + 0x00u, 2u, halfLen,
                                  midLen);
            botw::abi::call<void>(kBuildBvhSubtreeAddr, ctx.ptr(), rightNode + 0x04u, 2u, midLen,
                                  totalLen);
#else
            (void)midLen;
#endif
            mergeBvhChildren(rightNode, ctx.ptr());
        }

        mergeBvhChildren(rootNode, ctx.ptr());
    }

    ctx->tempPool = nullptr;
    invokeCleanupDelegate(poolGuard.ptr());
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSetSplineFlagsAddr, self + 0x4acu, 0x10u);
#endif
}

BOTW_EXPORT(0x036a2c54, &ksys::buildSplineLookupTextures);
BOTW_EXPORT(0x036a48cc, &ksys::buildSplineBvh);

} // namespace ksys
