#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_036ceb44 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnCtorVec4 = 0x036cecc4u;
constexpr u32 kFnCtorCascadeBlock = 0x036cf098u;
constexpr u32 kFnResolveCascadeIndex = 0x036d26d4u;
constexpr u32 kFnFlushUniformDesc = 0x03a4d724u;
constexpr u32 kFnGetTexMinHeight = 0x03a7e470u;
constexpr u32 kFnBeginUniformBlock = 0x03a83cbcu;
constexpr u32 kFnUpdateUniformVec4 = 0x03a83f6cu;
constexpr u32 kFnUploadUniformSlot = 0x03a84008u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;

constexpr u32 kFnGx2SetGeometryUniformBlock = 0x04004818u;
constexpr u32 kFnGx2SetPixelUniformBlock = 0x04004848u;
constexpr u32 kFnGx2SetVertexUniformBlock = 0x04004918u;

constexpr u32 kResourceRttiAddr = 0x10305a74u;
constexpr u32 kConstOneF32Addr = 0x10305d90u;
constexpr u32 kConstZeroF32Addr = 0x10305d94u;
constexpr u32 kConstHalfF32Addr = 0x10306218u;
constexpr u32 kConstUnsignedBiasF64Addr = 0x10306220u;
constexpr u32 kConstSignedBiasF64Addr = 0x10306238u;
constexpr u32 kConstLayerBiasF32Addr = 0x10306274u;

constexpr u32 kSystemMgrPtrAddr = 0x1047bf14u;
constexpr u32 kResourceRttiValueAddr = 0x10495d54u;
constexpr u32 kResourceRttiFlagAddr = 0x10495d58u;
constexpr u32 kSharedQuadUniformAddr = 0x10549e0cu;

constexpr u32 kCascadeUniformBaseOff = 0x09fcu;
constexpr u32 kCascadeUniformStride = 0x2cu;
constexpr u32 kCascadeLevelBaseOff = 0x30u;
constexpr u32 kCascadeLevelStride = 0x84u;
constexpr u32 kCascadeTransformBaseOff = 0x0d64u;
constexpr u32 kCascadeAuxTransformBaseOff = 0x3050u;
constexpr u32 kLayerCountOff = 0x5318u;
constexpr u32 kLayerArrayOff = 0x531cu;
constexpr u32 kActiveLayerCountOff = 0x5320u;
constexpr u32 kLayerEntryStride = 100u;
constexpr u32 kSentinelSlotId = 0x8du;
constexpr u32 kFallbackSlotId = 0x78u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s32 readS8(const u8* ptr) { return static_cast<s32>(static_cast<s8>(*ptr)); }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

inline void writeU64(u8* ptr, u64 val) {
    const botw::be<u64> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void copyU32(u8* dst, const u8* src) {
    u32 bits = 0u;
    std::memcpy(&bits, src, sizeof(bits));
    std::memcpy(dst, &bits, sizeof(bits));
}

inline void copyVec4(u8* dst, const u8* src) { std::memcpy(dst, src, 16u); }

inline u32 readGuestU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGuestF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline f64 readGuestF64(u32 addr) {
    botw::be<f64> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<f64>(val);
}

inline u8* readGuestPtr(u32 addr) { return readPtr(botw::guest_to_host<const u8>(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { writeU32(botw::guest_to_host<u8>(addr), val); }

inline void copyGuestU32(u8* dst, u32 addr) { copyU32(dst, botw::guest_to_host<const u8>(addr)); }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    const u8* const vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
}

inline s32 wrappingAddS32(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) + static_cast<u32>(rhs));
}

inline s32 wrappingSubS32(s32 lhs, s32 rhs) {
    return static_cast<s32>(static_cast<u32>(lhs) - static_cast<u32>(rhs));
}

inline u32 wrappingSubU32(u32 lhs, u32 rhs) { return lhs - rhs; }

inline u32 wrappingMulU32(u32 lhs, u32 rhs) { return lhs * rhs; }

inline u32 ppcShiftLeftOne(u32 shift) {
    const u32 masked = shift & 0x3fu;
    return masked < 32u ? (1u << masked) : 0u;
}

inline f32 negF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (0x43300000ull << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (0x43300000ull << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

inline s32 fctiwzToS32(f32 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    const f64 wide = static_cast<f64>(val);
    if (wide >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (wide <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(wide);
}

inline s32 ceilNonNegF32ToS32(f32 val, f32 zeroConst, f64 signedBias) {
    s32 truncated = fctiwzToS32(val);
    const f32 back = static_cast<f32>(s32ToF64Sub(static_cast<u32>(truncated), signedBias));
    if (back != val && !(val < zeroConst)) {
        truncated = wrappingAddS32(truncated, 1);
    }
    return truncated;
}

inline void flushUniformBlock(const u8* block) {
    botw::GuestLocal<std::array<u8, 12>> desc{};
    u8* const descData = desc.ptr()->data();
    const u32 elemCount = static_cast<u32>(readU8(addOffset(block, 0x21u))) *
                          static_cast<u32>(readU16(addOffset(block, 0x24u)));
    const u32 byteOffset = wrappingMulU32(readU32(addOffset(block, 0x0cu)), elemCount) +
                           readU32(addOffset(block, 0x18u));
    copyU32(addOffset(descData, 0x00u), addOffset(block, 0x14u));
    writeU32(addOffset(descData, 0x04u), byteOffset);
    copyU32(addOffset(descData, 0x08u), addOffset(block, 0x1cu));
    callVoid(kFnFlushUniformDesc, descData, readU32(addOffset(block, 0x08u)));
}

inline u8* queryDynamicCast(u8* obj, u32 rttiFlagAddr, u32 rttiSlotAddr, u32 rttiValueAddr) {
    if (readGuestU32(rttiFlagAddr) == 0u) {
        writeGuestU32(rttiSlotAddr, rttiValueAddr);
        writeGuestU32(rttiFlagAddr, 1u);
    }
    if (obj == nullptr) {
        return nullptr;
    }
    if (vcallAt<u32>(obj, 0x20u, 0x0cu, guestPtr(rttiSlotAddr)) == 0u) {
        return nullptr;
    }
    return obj;
}

inline void bindUniformBlockStages(const u8* stageLocs, u32 blockSize, u8* blockPtr) {
    if (readS32(stageLocs) == -1) {
        return;
    }
    const s32 pixelLoc = readS8(addOffset(stageLocs, 1u));
    if (pixelLoc != -1) {
        callVoid(kFnGx2SetPixelUniformBlock, pixelLoc, blockSize, blockPtr);
    }
    const s32 vertexLoc = readS8(stageLocs);
    if (vertexLoc != -1) {
        callVoid(kFnGx2SetVertexUniformBlock, vertexLoc, blockSize, blockPtr);
    }
    const s32 geomLoc = readS8(addOffset(stageLocs, 2u));
    if (geomLoc != -1) {
        callVoid(kFnGx2SetGeometryUniformBlock, geomLoc, blockSize, blockPtr);
    }
}

inline void initQuadUniformBlock(u8* block, const u8* slot1Src, const u8* slot2Src,
                                 const u8* slot3Src, u32 slot4Val) {
    callVoid(kFnBeginUniformBlock, block, 0u);

    botw::GuestLocal<std::array<u8, 16>> slot0{};
    u8* const slot0Data = slot0.ptr()->data();
    copyGuestU32(addOffset(slot0Data, 0x00u), kConstOneF32Addr);
    copyGuestU32(addOffset(slot0Data, 0x04u), kConstOneF32Addr);
    copyGuestU32(addOffset(slot0Data, 0x08u), kConstZeroF32Addr);
    copyGuestU32(addOffset(slot0Data, 0x0cu), kConstZeroF32Addr);
    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 0u, slot0Data, 0u, 1u);

    botw::GuestLocal<std::array<u8, 8>> pairBuf{};
    u8* const pairData = pairBuf.ptr()->data();
    std::memcpy(pairData, slot1Src, 8u);
    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 1u, pairData, 0u, 1u);

    std::memcpy(pairData, slot2Src, 8u);
    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 2u, pairData, 0u, 1u);

    std::memcpy(pairData, slot3Src, 8u);
    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 3u, pairData, 0u, 1u);

    botw::GuestLocal<u32> slot4{};
    *slot4.ptr() = slot4Val;
    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 4u, slot4.ptr(), 0u,
             1u);

    callVoid(kFnUpdateUniformVec4, block, readPtr(addOffset(block, 0x04u)), 5u,
             guestPtr(kSharedQuadUniformAddr), 0u, 1u);

    flushUniformBlock(block);
}

inline std::array<f32, 4> computeUvTransformValues(const f32* scaleXY, const u8* levelVec) {
    const f32 lx = readF32(addOffset(levelVec, 0x00u));
    const f32 ly = readF32(addOffset(levelVec, 0x04u));
    const f32 lz = readF32(addOffset(levelVec, 0x08u));
    const f32 lw = readF32(addOffset(levelVec, 0x0cu));
    return {scaleXY[0] * lx, scaleXY[1] * ly, std::fmaf(scaleXY[2], lx, lz),
            std::fmaf(scaleXY[3], ly, lw)};
}

inline void computeUvTransform(u8* dst, const f32* scaleXY, const u8* levelVec) {
    const std::array<f32, 4> uv = computeUvTransformValues(scaleXY, levelVec);
    writeF32(addOffset(dst, 0x00u), uv[0]);
    writeF32(addOffset(dst, 0x04u), uv[1]);
    writeF32(addOffset(dst, 0x08u), uv[2]);
    writeF32(addOffset(dst, 0x0cu), uv[3]);
}
#endif

} // namespace detail_036ceb44

void updateCascadeUniforms_036c5b14(u8* self, u32 levelIdx, const u8* params) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_036ceb44;

    const f32 cHalf = readGuestF32(kConstHalfF32Addr);
    const f32 cOne = readGuestF32(kConstOneF32Addr);
    const f32 cZero = readGuestF32(kConstZeroF32Addr);
    const f64 unsignedBias = readGuestF64(kConstUnsignedBiasF64Addr);
    const f64 signedBias = readGuestF64(kConstSignedBiasF64Addr);

    const f32 divScale =
        static_cast<f32>(s32ToF64Sub(readU32(addOffset(params, 0x60u)), signedBias));
    const u8* const sysMgr = readGuestPtr(kSystemMgrPtrAddr);
    const f32 ratioA = readF32(addOffset(sysMgr, 0x32cu)) / divScale;
    const f32 ratioB = readF32(addOffset(sysMgr, 0x330u)) / divScale;
    const f32 invRatioA = cOne / ratioA;
    const f32 negDepth = negF32(((cHalf - ratioA) - ratioB) / ratioA);

    const s32 cascadeArg = readS32(addOffset(params, 0x5cu));
    botw::GuestLocal<std::array<u8, 16>> cascadeState{};
    u8* const statePtr = cascadeState.ptr()->data();
    writeS32(addOffset(statePtr, 0x00u), cascadeArg);
    writeS32(addOffset(statePtr, 0x04u), cascadeArg);
    const s32 cascadePrev1 = wrappingSubS32(cascadeArg, 1);
    writeS32(addOffset(statePtr, 0x08u), cascadePrev1 < 0 ? 0 : cascadePrev1);
    const s32 cascadePrev2 = wrappingSubS32(cascadeArg, 2);
    writeS32(addOffset(statePtr, 0x0cu), cascadePrev2 < 0 ? 0 : cascadePrev2);

    u8* const ubo = addOffset(self, kCascadeUniformBaseOff + levelIdx * kCascadeUniformStride);
    const u8* const levelData =
        addOffset(self, kCascadeLevelBaseOff + levelIdx * kCascadeLevelStride);

    std::array<f32, 4> vecA{};
    std::array<f32, 4> vecMid{};
    std::array<f32, 4> vecB{};
    for (u32 c = 0u; c < 4u; ++c) {
        vecA[c] = readF32(addOffset(params, 0x04u + c * 4u));
        vecMid[c] = readF32(addOffset(params, 0x14u + c * 4u));
        vecB[c] = readF32(addOffset(params, 0x24u + c * 4u));
    }

    botw::GuestLocal<std::array<u8, 32>> auxVecsBuf{};
    u8* const auxVecs = auxVecsBuf.ptr()->data();
    callVoid(kFnConstructArray, auxVecs, 2u, 0x10u, kFnCtorVec4);
    std::memcpy(auxVecs, addOffset(params, 0x34u), 32u);

    u32 clampedIdx = readU32(addOffset(params, 0x58u));
    if (levelIdx < clampedIdx) {
        clampedIdx = levelIdx;
    }

    const u32 shift0 = readU32(addOffset(levelData, 0x30u));
    const u32 shift1 = readU32(addOffset(levelData, 0x44u));
    const u32 shift2 = readU32(addOffset(levelData, 0x58u));
    const f32 scale0 = cOne / static_cast<f32>(s32ToF64Sub(ppcShiftLeftOne(shift0), signedBias));
    vecA[2] *= scale0;
    vecA[3] *= scale0;
    const f32 scale1 = cOne / static_cast<f32>(s32ToF64Sub(ppcShiftLeftOne(shift1), signedBias));
    vecMid[2] *= scale1;
    vecMid[3] *= scale1;
    const f32 scale2 = cOne / static_cast<f32>(s32ToF64Sub(ppcShiftLeftOne(shift2), signedBias));
    vecB[2] *= scale2;
    vecB[3] *= scale2;

    std::array<std::array<f32, 4>, 2> auxScaled{};
    for (u32 k = 0u; k < 2u; ++k) {
        u8* const dst = addOffset(auxVecs, k * 0x10u);
        const u32 shiftK = readU32(addOffset(levelData, 0x6cu + k * 0x14u));
        const f32 scaleK =
            cOne / static_cast<f32>(s32ToF64Sub(ppcShiftLeftOne(shiftK), signedBias));
        auxScaled[k][0] = readF32(addOffset(dst, 0x00u));
        auxScaled[k][1] = readF32(addOffset(dst, 0x04u));
        auxScaled[k][2] = readF32(addOffset(dst, 0x08u)) * scaleK;
        auxScaled[k][3] = readF32(addOffset(dst, 0x0cu)) * scaleK;
    }

    const u8* const tableA = readPtr(readPtr(addOffset(self, 0x04u)));
    const u8* const tableB = readPtr(readPtr(addOffset(self, 0x14u)));
    const f32 spanA = readF32(addOffset(tableA, levelIdx * 0x1cu + 0x18u));
    const f32 spanB = readF32(addOffset(tableB, levelIdx * 0x1cu + 0x18u));
    const f32 ratioAA = (invRatioA * spanA) / spanA;
    const f32 ratioBA = (invRatioA * spanB) / spanA;

    f32 accumX = cOne;
    f32 accumY = cOne;
    f32 accumZ = cZero;
    f32 accumW = cZero;
    const u8* const transBase = addOffset(self, kCascadeTransformBaseOff);
    if (clampedIdx < levelIdx) {
        const u32 steps = wrappingSubU32(levelIdx, clampedIdx);
        for (u32 step = 0u; step < steps; ++step) {
            const u8* const row = addOffset(transBase, (clampedIdx + 1u + step) << 4u);
            accumZ = std::fmaf(readF32(addOffset(row, 0x08u)), accumX, accumZ);
            accumW = std::fmaf(readF32(addOffset(row, 0x0cu)), accumY, accumW);
            accumX *= readF32(addOffset(row, 0x00u));
            accumY *= readF32(addOffset(row, 0x04u));
        }
    }

    const u8* const clampedVec =
        addOffset(self, kCascadeLevelBaseOff + clampedIdx * kCascadeLevelStride + 0x34u);
    const u8* const curTrans = addOffset(transBase, levelIdx << 4u);
    const u8* const curAuxTrans = addOffset(self, kCascadeAuxTransformBaseOff + (levelIdx << 4u));

    std::array<u8, 16> tmpMeta0{};
    std::array<u8, 16> tmpMeta1{};
    copyGuestU32(tmpMeta0.data() + 0x00u, kConstHalfF32Addr);
    copyGuestU32(tmpMeta0.data() + 0x04u, kConstHalfF32Addr);
    writeF32(tmpMeta0.data() + 0x08u, ratioAA);
    writeF32(tmpMeta0.data() + 0x0cu, negDepth);

    copyGuestU32(tmpMeta1.data() + 0x00u, kConstHalfF32Addr);
    copyGuestU32(tmpMeta1.data() + 0x04u, kConstHalfF32Addr);
    writeF32(tmpMeta1.data() + 0x08u, ratioBA);
    writeF32(tmpMeta1.data() + 0x0cu, negDepth);

    botw::GuestLocal<std::array<u8, 0x50>> block0Buf{};
    botw::GuestLocal<std::array<u8, 0x50>> block1Buf{};
    botw::GuestLocal<std::array<u8, 0x50>> block2Buf{};
    botw::GuestLocal<std::array<u8, 0x50>> block3Buf{};
    botw::GuestLocal<std::array<u8, 0xa0>> block4Buf{};
    u8* const block0 = block0Buf.ptr()->data();
    u8* const block1 = block1Buf.ptr()->data();
    u8* const block2 = block2Buf.ptr()->data();
    u8* const block3 = block3Buf.ptr()->data();
    u8* const block4 = block4Buf.ptr()->data();

    callVoid(kFnConstructArray, block4, 2u, 0x50u, kFnCtorCascadeBlock);

    auto initCommonHeader = [&](u8* dst) {
        copyVec4(addOffset(dst, 0x00u), addOffset(levelData, 0x00u));
        copyVec4(addOffset(dst, 0x10u), curTrans);
        std::memcpy(addOffset(dst, 0x30u), tmpMeta0.data(), 16u);
    };

    initCommonHeader(block0);
    initCommonHeader(block1);
    initCommonHeader(block2);
    initCommonHeader(block3);
    initCommonHeader(block4);
    initCommonHeader(addOffset(block4, 0x50u));

    copyVec4(addOffset(block4, 0x50u), addOffset(levelData, 0x10u));
    copyVec4(addOffset(block4, 0x60u), curAuxTrans);
    std::memcpy(addOffset(block4, 0x80u), tmpMeta1.data(), 16u);

    const std::array<f32, 4> baseUv = computeUvTransformValues(vecMid.data(), clampedVec);
    writeF32(addOffset(block0, 0x40u), baseUv[0] * accumX);
    writeF32(addOffset(block0, 0x44u), baseUv[1] * accumY);
    writeF32(addOffset(block0, 0x48u), std::fmaf(accumZ, baseUv[0], baseUv[2]));
    writeF32(addOffset(block0, 0x4cu), std::fmaf(accumW, baseUv[1], baseUv[3]));

    computeUvTransform(addOffset(block1, 0x40u), vecA.data(), addOffset(levelData, 0x20u));
    computeUvTransform(addOffset(block2, 0x40u), vecMid.data(), addOffset(levelData, 0x34u));
    computeUvTransform(addOffset(block3, 0x40u), vecB.data(), addOffset(levelData, 0x48u));
    for (u32 k = 0u; k < 2u; ++k) {
        computeUvTransform(addOffset(block4, k * 0x50u + 0x40u), auxScaled[k].data(),
                           addOffset(levelData, 0x5cu + k * 0x14u));
    }

    const u32 resolvedIdx = readU32(
        callPtr(kFnResolveCascadeIndex, statePtr, levelIdx, readU32(addOffset(params, 0x64u))));
    const f32 clampedF = static_cast<f32>(u32ToF64Sub(clampedIdx, unsignedBias));
    const f32 levelF = static_cast<f32>(u32ToF64Sub(levelIdx, unsignedBias));

    writeF32(addOffset(block0, 0x20u), clampedF);
    writeF32(addOffset(block0, 0x24u), cZero);
    writeF32(addOffset(block0, 0x28u), levelF);

    auto writeShiftInfo = [&](u8* dst, u32 shiftVal) {
        writeF32(addOffset(dst, 0x20u),
                 static_cast<f32>(u32ToF64Sub(wrappingSubU32(levelIdx, shiftVal), unsignedBias)));
        writeF32(addOffset(dst, 0x24u),
                 static_cast<f32>(s32ToF64Sub(wrappingSubU32(resolvedIdx, shiftVal), signedBias)));
        writeF32(addOffset(dst, 0x28u), levelF);
    };

    writeShiftInfo(block1, shift0);
    writeShiftInfo(block2, shift1);
    writeShiftInfo(block3, shift2);
    for (u32 k = 0u; k < 2u; ++k) {
        const u32 shiftK = readU32(addOffset(levelData, 0x6cu + k * 0x14u));
        writeShiftInfo(addOffset(block4, k * 0x50u), shiftK);
    }

    callVoid(kFnBeginUniformBlock, ubo, 0u);
    callVoid(kFnUploadUniformSlot, ubo, readPtr(addOffset(ubo, 0x04u)), 0u, block0, 0u, 1u, 0x50u);
    callVoid(kFnUploadUniformSlot, ubo, readPtr(addOffset(ubo, 0x04u)), 1u, block1, 0u, 1u, 0x50u);
    callVoid(kFnUploadUniformSlot, ubo, readPtr(addOffset(ubo, 0x04u)), 2u, block2, 0u, 1u, 0x50u);
    callVoid(kFnUploadUniformSlot, ubo, readPtr(addOffset(ubo, 0x04u)), 3u, block3, 0u, 1u, 0x50u);
    callVoid(kFnUploadUniformSlot, ubo, readPtr(addOffset(ubo, 0x04u)), 4u, block4, 0u, 2u, 0x50u);
    flushUniformBlock(ubo);
#else
    (void)self;
    (void)levelIdx;
    (void)params;
#endif
}

void updateLayerUniforms_036c6844(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_036ceb44;

    const u32 initialCount = readU32(addOffset(self, kActiveLayerCountOff));
    if (initialCount == 0u) {
        return;
    }

    const f32 cOne = readGuestF32(kConstOneF32Addr);
    const f32 cHalf = readGuestF32(kConstHalfF32Addr);
    const f32 cZero = readGuestF32(kConstZeroF32Addr);
    const f32 cLayerBias = readGuestF32(kConstLayerBiasF32Addr);
    const f64 unsignedBias = readGuestF64(kConstUnsignedBiasF64Addr);
    const f64 signedBias = readGuestF64(kConstSignedBiasF64Addr);

    botw::GuestLocal<std::array<u8, 16>> slot0Buf{};
    botw::GuestLocal<f32> slot1Buf{};
    botw::GuestLocal<f32> slot2Buf{};
    botw::GuestLocal<std::array<u8, 8>> slot3Buf{};
    botw::GuestLocal<std::array<u8, 16>> slot4Buf{};
    botw::GuestLocal<std::array<u8, 16>> slot5Buf{};
    botw::GuestLocal<std::array<u8, 16>> slot6Buf{};

    u8* const slot0 = slot0Buf.ptr()->data();
    u8* const slot3 = slot3Buf.ptr()->data();
    u8* const slot4 = slot4Buf.ptr()->data();
    u8* const slot5 = slot5Buf.ptr()->data();
    u8* const slot6 = slot6Buf.ptr()->data();

    u32 idx = 0u;
    while (idx < readU32(addOffset(self, kActiveLayerCountOff))) {
        const u32 layerCap = readU32(addOffset(self, kLayerCountOff));
        u8* const entry = (idx < layerCap) ? addOffset(readPtr(addOffset(self, kLayerArrayOff)),
                                                       idx * kLayerEntryStride)
                                           : nullptr;
        if (readU32(addOffset(entry, 0x14u)) != kSentinelSlotId) {
            u8* const obj0 = readPtr(addOffset(entry, 0x00u));
            u8* const obj1 = readPtr(addOffset(entry, 0x04u));
            u8* const obj2 = readPtr(addOffset(entry, 0x08u));

            s32 countRaw = readS32(addOffset(obj0, 0xf8u));
            if (countRaw < 1) {
                countRaw = 1;
            }
            const f32 countF =
                static_cast<f32>(u32ToF64Sub(static_cast<u32>(countRaw), unsignedBias));
            const f32 objScale = readF32(addOffset(obj0, 0x1cu));
            const f32 norm1 = readF32(addOffset(obj1, 0x20u)) / objScale;
            const f32 norm2 = readF32(addOffset(obj2, 0x24u)) / objScale;

            const f32 biasFrac = (countF - cLayerBias) / countF;
            const f32 halfInvCount = cHalf / countF;
            const f32 blend1 = std::fmaf(norm1, biasFrac, halfInvCount);
            f32 blend2 = std::fmaf(norm2, biasFrac, halfInvCount);

            u32 slotIdA = readU32(addOffset(entry, 0x14u));
            if (slotIdA == kSentinelSlotId) {
                slotIdA = kFallbackSlotId;
            }
            u32 slotIdB = readU32(addOffset(entry, 0x18u));
            if (slotIdB == kSentinelSlotId) {
                slotIdB = kFallbackSlotId;
            }

            u8* const resTable = readPtr(addOffset(readGuestPtr(kSystemMgrPtrAddr), 0x2c0u));
            u8* const resA =
                queryDynamicCast(readPtr(addOffset(resTable, (slotIdA << 2u) + 8u)),
                                 kResourceRttiFlagAddr, kResourceRttiValueAddr, kResourceRttiAddr);
            (void)queryDynamicCast(readPtr(addOffset(resTable, (slotIdB << 2u) + 8u)),
                                   kResourceRttiFlagAddr, kResourceRttiValueAddr,
                                   kResourceRttiAddr);

            if (blend2 > cOne) {
                blend2 = cOne;
            }

            u8* const subObj = addOffset(obj0, 0x1b0u);
            s32 subDimA = readS32(addOffset(subObj, 0xc4u));
            if (subDimA < 1) {
                subDimA = 1;
            }
            const f32 subDimAF =
                static_cast<f32>(u32ToF64Sub(static_cast<u32>(subDimA), unsignedBias));
            const s32 texMinHeight =
                static_cast<s32>(callU32(kFnGetTexMinHeight, addOffset(subObj, 0xa8u)));
            const s32 subDimBCur = readS32(addOffset(subObj, 0xc8u));
            const s32 subDimB = (texMinHeight > subDimBCur) ? texMinHeight : subDimBCur;
            const f32 subDimBF =
                static_cast<f32>(u32ToF64Sub(static_cast<u32>(subDimB), unsignedBias));

            const f32 invSubA = cOne / subDimAF;
            const f32 halfInvSubA = cHalf / subDimAF;
            const f32 invSubB = cOne / subDimBF;
            const f32 spanSubA = subDimAF - cOne;
            const f32 spanSubB = subDimBF - cOne;
            const f32 oneMinusInvSubA = cOne - invSubA;
            const f32 oneMinusInvSubB = cOne - invSubB;

            writeF32(addOffset(slot5, 0x00u), spanSubA);
            writeF32(addOffset(slot5, 0x04u), cOne / spanSubA);
            writeF32(addOffset(slot5, 0x08u), spanSubB);
            writeF32(addOffset(slot5, 0x0cu), cOne / spanSubB);

            writeF32(addOffset(slot6, 0x00u), oneMinusInvSubA);
            writeF32(addOffset(slot6, 0x04u), oneMinusInvSubB);
            writeF32(addOffset(slot6, 0x08u), halfInvSubA);
            writeF32(addOffset(slot6, 0x0cu), oneMinusInvSubA);

            const u32 tblIdx = readU32(addOffset(entry, 0x10u));
            const u8* const tblBase = readPtr(readPtr(addOffset(self, 0x04u)));
            const u8* const tblRow = addOffset(tblBase, tblIdx * 0x1cu);
            const f32 halfSpan = readF32(addOffset(tblRow, 0x18u)) * cHalf;
            const f32 cx = readF32(addOffset(tblRow, 0x00u));
            const f32 cy = readF32(addOffset(tblRow, 0x04u));
            const f32 minX = cx - halfSpan;
            const f32 minY = cy - halfSpan;
            const f32 maxX = cx + halfSpan;
            const f32 maxY = cy + halfSpan;
            const f32 invSpanX = cOne / (maxX - minX);
            const f32 invSpanY = cOne / (maxY - minY);
            writeF32(addOffset(slot0, 0x00u), invSpanX);
            writeF32(addOffset(slot0, 0x04u), invSpanY);
            writeF32(addOffset(slot0, 0x08u), negF32(minX * invSpanX));
            writeF32(addOffset(slot0, 0x0cu), negF32(minY * invSpanY));

            const f32 entryCountF =
                static_cast<f32>(u32ToF64Sub(readU32(addOffset(entry, 0x0cu)), unsignedBias));
            const f32 scaledA = entryCountF * readF32(addOffset(entry, 0x1cu));
            const s32 dimA = ceilNonNegF32ToS32(scaledA, cZero, signedBias);
            const u32 resCountA = vcallAt<u32>(resA, 0x20u, 0x5cu);
            const f32 resCountAF = static_cast<f32>(u32ToF64Sub(resCountA, unsignedBias));
            const f32 dimAF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(dimA), signedBias));
            writeF32(addOffset(slot3, 0x00u), resCountAF / dimAF);

            const f32 entryCountFB =
                static_cast<f32>(u32ToF64Sub(readU32(addOffset(entry, 0x0cu)), unsignedBias));
            const f32 scaledB = entryCountFB * readF32(addOffset(entry, 0x20u));
            const s32 dimB = ceilNonNegF32ToS32(scaledB, cZero, signedBias);
            const u32 resCountB = vcallAt<u32>(resA, 0x20u, 0x5cu);
            const f32 resCountBF = static_cast<f32>(u32ToF64Sub(resCountB, unsignedBias));
            const f32 dimBF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(dimB), signedBias));
            writeF32(addOffset(slot3, 0x04u), resCountBF / dimBF);

            *slot1Buf.ptr() = blend1;
            *slot2Buf.ptr() = blend2;

            writeF32(addOffset(slot4, 0x00u), objScale);
            writeF32(addOffset(slot4, 0x04u), cOne / countF);
            writeF32(addOffset(slot4, 0x08u), halfInvCount);
            writeF32(addOffset(slot4, 0x0cu), cZero);

            u8* const ubo = addOffset(entry, 0x38u);
            callVoid(kFnBeginUniformBlock, ubo, 0u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 0u, slot0, 0u, 1u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 1u, slot1Buf.ptr(),
                     0u, 1u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 2u, slot2Buf.ptr(),
                     0u, 1u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 3u, slot3, 0u, 2u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 4u, slot4, 0u, 1u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 5u, slot5, 0u, 1u);
            callVoid(kFnUpdateUniformVec4, ubo, readPtr(addOffset(ubo, 0x04u)), 6u, slot6, 0u, 1u);
            flushUniformBlock(ubo);
        }
        ++idx;
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x036c5b14, &ksys::updateCascadeUniforms_036c5b14);
BOTW_EXPORT(0x036c6844, &ksys::updateLayerUniforms_036c6844);
