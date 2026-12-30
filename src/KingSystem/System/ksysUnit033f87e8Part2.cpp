#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033f87e8_part2 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;

constexpr u32 kOneFloatAddr = 0x102bebf4u;
constexpr u32 kHalfFloatAddr = 0x102bec00u;
constexpr u32 kDeltaJStrAddr = 0x102bf768u;
constexpr u32 kSingleIrradStrAddr = 0x102bf770u;
constexpr u32 kSingleScatMieStrAddr = 0x102bf784u;
constexpr u32 kSingleScatRayleighStrAddr = 0x102bf79cu;

constexpr u32 kSkipPrecomputeFlagAddr = 0x1046f40cu;
constexpr u32 kTexMgrGlobalAddr = 0x1047eb9cu;
constexpr u32 kDrawMgrGlobalAddr = 0x1047ebc0u;
constexpr u32 kClearColorMgrGlobalAddr = 0x1047ebc8u;
constexpr u32 kCtxMgrGlobalAddr = 0x1047ec50u;

constexpr u32 kFnInitRenderState = 0x030c0928u;
constexpr u32 kFnApplyRenderState = 0x030c0a80u;
constexpr u32 kFnComputeAtmoVec = 0x033f099cu;
constexpr u32 kFnBuildSizeVec = 0x033f39a0u;
constexpr u32 kFnBuildScalarVec = 0x033f3a24u;
constexpr u32 kFnBeginAtmoPass = 0x033f3a7cu;
constexpr u32 kFnEndAtmoPass = 0x033f3cc4u;
constexpr u32 kFnBindUniformsA = 0x033f8838u;
constexpr u32 kFnDrawQuadA = 0x033f8ae0u;
constexpr u32 kFnDrawSliceA = 0x033f8b4cu;
constexpr u32 kFnGetShaderProgHolder = 0x033f8c9cu;
constexpr u32 kFnGetSamplerLoc = 0x033f8ca8u;
constexpr u32 kFnGetShaderVariant = 0x033f8cc4u;
constexpr u32 kFnBindUniformsB = 0x033f906cu;
constexpr u32 kFnDrawQuadB = 0x033f9210u;
constexpr u32 kFnDrawSliceB = 0x033f927cu;
constexpr u32 kFnGetShaderSlot = 0x033f9598u;
constexpr u32 kFnSetBitField = 0x033f95b4u;
constexpr u32 kFnBindTempTarget = 0x033f95c8u;
constexpr u32 kFnUploadUniform = 0x03a788f8u;
constexpr u32 kFnActivateShader = 0x03a7ad10u;
constexpr u32 kFnBindTextureObj = 0x03a82dc8u;
constexpr u32 kFnBindSampler = 0x03a833ecu;
constexpr u32 kFnApplyCtxState = 0x03a84740u;
constexpr u32 kFnAllocTempTex2D = 0x03ac47c0u;
constexpr u32 kFnAllocTempTex3D = 0x03ac4940u;
constexpr u32 kFnFreeTempTex = 0x03ac4e2cu;
constexpr u32 kFnClearRenderTarget = 0x03ac8080u;
constexpr u32 kFnDrawIndexed = 0x040045f0u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u32 readGuestU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline void writePtr(u8* ptr, const u8* value) {
    writeU32(ptr, value != nullptr ? botw::host_to_guest(value) : 0u);
}

inline void copyRawWords(u8* dst, const u8* src, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        writeU32(addGuestOffset(dst, idx * 4u), readU32(addGuestOffsetConst(src, idx * 4u)));
    }
}

inline f32 strictMulF32(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline f32 fmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 negF32Bits(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return static_cast<s32>(callU32(target, std::forward<Args>(args)...));
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(addGuestOffsetConst(bufHeader, 0x04u));
    return index < count ? addGuestOffset(data, index * stride) : data;
}

inline void uploadUniformSlotCount(const u8* shader, u32 slotIdx, u8* drawCtx, u32 count,
                                   const u8* data) {
    u8* const loc = getBufferElem(addGuestOffsetConst(shader, 0x30u), slotIdx, 0x0cu);
    if (readS32(loc) != -1) {
        callVoid(kFnUploadUniform, loc, drawCtx, count, data);
    }
}

inline void uploadUniformSlot(const u8* shader, u32 slotIdx, u8* drawCtx, const u8* data) {
    uploadUniformSlotCount(shader, slotIdx, drawCtx, 4u, data);
}

inline void bindSamplerSlot(u8* sampler, u8* drawCtx, const u8* shader, u32 slotIdx) {
    u8* const loc = getBufferElem(addGuestOffsetConst(shader, 0x48u), slotIdx, 0x0cu);
    callVoid(kFnBindSampler, sampler, drawCtx, loc, 0xffffffffu, 0u);
}

inline void bindSamplerSlot0Direct(u8* sampler, u8* drawCtx, const u8* shader) {
    u8* const loc = readPtr(addGuestOffsetConst(shader, 0x4cu));
    callVoid(kFnBindSampler, sampler, drawCtx, loc, 0xffffffffu, 0u);
}

inline void drawFullscreenQuad() {
    u8* const drawMgr = readGuestPtr(kDrawMgrGlobalAddr);
    const s32 idxCount = readS32(addGuestOffsetConst(drawMgr, 0x3c8u));
    if (idxCount != 0) {
        const u32 primMode = readU32(addGuestOffsetConst(drawMgr, 0x3b8u));
        const u32 idxFormat = readU32(addGuestOffsetConst(drawMgr, 0x3b4u));
        const u32 idxPtr = readU32(addGuestOffsetConst(drawMgr, 0x3bcu)) +
                           readU32(addGuestOffsetConst(drawMgr, 0x3c0u));
        callVoid(kFnDrawIndexed, primMode, idxCount, idxFormat, idxPtr, 0u, 1u, 0u);
    }
}

inline void uploadCommonPrecomputeUniforms(u8* ctxA, const u8* paramBlock) {
    u8* const drawCtx = readPtr(addGuestOffsetConst(ctxA, 0x04u));
    u8* const shader = readPtr(addGuestOffsetConst(ctxA, 0x08u));
    u8* const loc0 = readPtr(addGuestOffsetConst(shader, 0x34u));
    if (readS32(loc0) != -1) {
        callVoid(kFnUploadUniform, loc0, drawCtx, 4u, paramBlock);
    }

    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 1u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)),
                      addGuestOffsetConst(paramBlock, 0x10u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 2u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)),
                      addGuestOffsetConst(paramBlock, 0x40u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 3u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)),
                      addGuestOffsetConst(paramBlock, 0x50u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 4u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)),
                      addGuestOffsetConst(paramBlock, 0x60u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 5u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)),
                      addGuestOffsetConst(paramBlock, 0x70u));

    u8* const self = readPtr(ctxA);
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 6u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)), addGuestOffset(self, 0x6c0u));

    botw::GuestLocal<std::array<u8, 4>> scalarLocal;
    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(readPtr(ctxA), 0x6e8u)));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 7u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)), scalarLocal.ptr()->data());

    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(readPtr(ctxA), 0x6f8u)));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 8u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)), scalarLocal.ptr()->data());

    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(readPtr(ctxA), 0x6bcu)));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 9u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)), scalarLocal.ptr()->data());

    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(readPtr(ctxA), 0x6d8u)));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 10u,
                      readPtr(addGuestOffsetConst(ctxA, 0x04u)), scalarLocal.ptr()->data());
}

} // namespace detail_033f87e8_part2
#endif

void precomputeAtmosphereLuts_033f3d44(u8* self, u8* drawCtx, u32 viewIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033f87e8_part2;

    if (readU8(botw::guest_to_host<const u8>(kSkipPrecomputeFlagAddr)) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> ctxALocal{};
    botw::GuestLocal<std::array<u8, 8>> ctxBLocal{};
    u8* const ctxA = ctxALocal.ptr()->data();
    u8* const ctxB = ctxBLocal.ptr()->data();
    writePtr(ctxA, self);
    writePtr(addGuestOffset(ctxA, 0x04u), drawCtx);
    writeU32(addGuestOffset(ctxA, 0x08u), 0u);
    writePtr(ctxB, drawCtx);
    writeU32(addGuestOffset(ctxB, 0x04u), 0u);

    u8* const texMgr = readGuestPtr(kTexMgrGlobalAddr);

    botw::GuestLocal<std::array<u8, 160>> renderStateLocal;
    u8* const renderState = renderStateLocal.ptr()->data();
    callVoid(kFnInitRenderState, renderState);
    writeU32(addGuestOffset(renderState, 0x04u),
             readU32(addGuestOffsetConst(renderState, 0x04u)) & 0xfffffff9u);
    writeU32(addGuestOffset(renderState, 0x10u),
             readU32(addGuestOffsetConst(renderState, 0x10u)) & 0xfffffff7u);
    writeU32(addGuestOffset(renderState, 0x20u),
             (readU32(addGuestOffsetConst(renderState, 0x20u)) & 0xe000e000u) | 0x01010101u);
    writeU32(addGuestOffset(renderState, 0x28u),
             (readU32(addGuestOffsetConst(renderState, 0x28u)) & 0xe000e000u) | 0x01010101u);

    botw::GuestLocal<std::array<u8, 16>> tmpVecLocal;
    botw::GuestLocal<std::array<u8, 128>> paramBlockLocal{};
    u8* const paramBlock = paramBlockLocal.ptr()->data();

    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), addGuestOffset(self, 0x198u));
    copyRawWords(addGuestOffset(paramBlock, 0x00u), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), addGuestOffset(self, 0x1a0u));
    copyRawWords(addGuestOffset(paramBlock, 0x10u), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u))));
    copyRawWords(addGuestOffset(paramBlock, 0x40u), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1acu))));
    copyRawWords(addGuestOffset(paramBlock, 0x50u), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1b0u))));
    copyRawWords(addGuestOffset(paramBlock, 0x60u), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1b4u))));
    copyRawWords(addGuestOffset(paramBlock, 0x70u), tmpVecLocal.ptr()->data(), 4u);

    const u32 dimB0 = readU32(addGuestOffsetConst(self, 0x1b0u));
    const f32 oneConst = readGuestF32(kOneFloatAddr);
    const f32 halfConst = readGuestF32(kHalfFloatAddr);
    writeF32(addGuestOffset(paramBlock, 0x6cu),
             oneConst / fmsubs(static_cast<f32>(dimB0), halfConst, oneConst));

    const u32 dimA8 = readU32(addGuestOffsetConst(self, 0x1a8u));
    const u32 dimAC = readU32(addGuestOffsetConst(self, 0x1acu));
    const u32 dimB4 = readU32(addGuestOffsetConst(self, 0x1b4u));
    const u32 dim3DW = dimB4 * dimAC;

    botw::GuestLocal<SafeStringLocal> rtNameLocal{};
    rtNameLocal->cstrAddr = kSingleIrradStrAddr;
    rtNameLocal->vtblAddr = kSafeStringVtblAddr;
    const u32 rtIrrad = callU32(kFnAllocTempTex2D, texMgr, drawCtx, rtNameLocal.ptr(), 43u,
                                readU32(addGuestOffsetConst(self, 0x1a0u)),
                                readU32(addGuestOffsetConst(self, 0x1a4u)), 1u, 0u, 0u, 1u, 0u);

    rtNameLocal->cstrAddr = kSingleScatRayleighStrAddr;
    rtNameLocal->vtblAddr = kSafeStringVtblAddr;
    const u32 rtRayleigh = callU32(kFnAllocTempTex3D, texMgr, drawCtx, rtNameLocal.ptr(), 43u,
                                   dim3DW, dimB0, dimA8, 1u, 0u, 0u, 1u, 0u);

    rtNameLocal->cstrAddr = kSingleScatMieStrAddr;
    rtNameLocal->vtblAddr = kSafeStringVtblAddr;
    const u32 rtMie = callU32(kFnAllocTempTex3D, texMgr, drawCtx, rtNameLocal.ptr(), 43u, dim3DW,
                              dimB0, dimA8, 1u, 0u, 0u, 1u, 0u);

    rtNameLocal->cstrAddr = kDeltaJStrAddr;
    rtNameLocal->vtblAddr = kSafeStringVtblAddr;
    const u32 rtDeltaJ = callU32(kFnAllocTempTex3D, texMgr, drawCtx, rtNameLocal.ptr(), 43u, dim3DW,
                                 dimB0, dimA8, 1u, 0u, 0u, 1u, 0u);

    writeU32(addGuestOffset(renderState, 0x18u),
             readU32(addGuestOffsetConst(renderState, 0x18u)) & 0xffff00ffu);
    callVoid(kFnApplyRenderState, renderState, drawCtx);

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(self, 0x598u), 0u, 0u, 0u,
             7u);
    callVoid(kFnClearRenderTarget, drawCtx,
             readU32(addGuestOffsetConst(readGuestPtr(kClearColorMgrGlobalAddr), 0x38u)));
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(self, 0x2a0u), 0u, 0u, 0u,
             7u);
    u8* const shader0 = readPtr(
        addGuestOffsetConst(readPtr(readPtr(readPtr(addGuestOffsetConst(self, 0x194u)))), 0x08u));
    writePtr(addGuestOffset(ctxA, 0x08u), shader0);
    callVoid(kFnActivateShader, shader0, readPtr(addGuestOffsetConst(ctxA, 0x04u)), 1u);
    uploadCommonPrecomputeUniforms(ctxA, paramBlock);
    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u),
             readPtr(addGuestOffsetConst(ctxA, 0x04u)));
    drawFullscreenQuad();
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtIrrad, 0u, 0u, 0u, 7u);
    u8* const shader1 = readPtr(addGuestOffsetConst(
        readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 1u, 4u))), 0x08u));
    writePtr(addGuestOffset(ctxA, 0x08u), shader1);
    callVoid(kFnActivateShader, shader1, readPtr(addGuestOffsetConst(ctxA, 0x04u)), 1u);
    uploadCommonPrecomputeUniforms(ctxA, paramBlock);
    bindSamplerSlot0Direct(addGuestOffset(self, 0x1f8u), drawCtx,
                           readPtr(addGuestOffsetConst(ctxA, 0x08u)));
    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u),
             readPtr(addGuestOffsetConst(ctxA, 0x04u)));
    drawFullscreenQuad();
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    u8* const shader2 = readPtr(addGuestOffsetConst(
        readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 2u, 4u))), 0x08u));
    writePtr(addGuestOffset(ctxA, 0x08u), shader2);
    callVoid(kFnActivateShader, shader2, readPtr(addGuestOffsetConst(ctxA, 0x04u)), 1u);
    uploadCommonPrecomputeUniforms(ctxA, paramBlock);
    bindSamplerSlot0Direct(addGuestOffset(self, 0x1f8u), drawCtx,
                           readPtr(addGuestOffsetConst(ctxA, 0x08u)));

    botw::GuestLocal<std::array<u8, 16>> atmoVecLocal;
    for (u32 slice = 0u; slice < readU32(addGuestOffsetConst(self, 0x1a8u)); ++slice) {
        callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtRayleigh, 0u, slice, 0u,
                 (slice == 0u) ? 5u : 1u);
        callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtMie, 0u, slice, 1u, 2u);
        const f32 sliceRatio = static_cast<f32>(slice) /
                               static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u)) - 1u);
        callVoid(kFnComputeAtmoVec, atmoVecLocal.ptr()->data(), sliceRatio);
        uploadUniformSlot(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 11u,
                          readPtr(addGuestOffsetConst(ctxA, 0x04u)), atmoVecLocal.ptr()->data());
        callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u),
                 readPtr(addGuestOffsetConst(ctxA, 0x04u)));
        drawFullscreenQuad();
    }
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    u8* const shader5 = readPtr(addGuestOffsetConst(
        readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 5u, 4u))), 0x08u));
    writePtr(addGuestOffset(ctxB, 0x04u), shader5);
    callVoid(kFnActivateShader, shader5, readPtr(ctxB), 1u);
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 1u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x20u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 2u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x30u));
    {
        u8* const prog = readPtr(addGuestOffsetConst(ctxB, 0x04u));
        u8* const loc0 = readPtr(addGuestOffsetConst(prog, 0x34u));
        if (readS32(loc0) != -1) {
            callVoid(kFnUploadUniform, loc0, readPtr(ctxB), 4u,
                     addGuestOffsetConst(paramBlock, 0x10u));
        }
    }
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 3u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x40u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 4u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x50u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 5u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x60u));
    uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 6u, readPtr(ctxB),
                      addGuestOffsetConst(paramBlock, 0x70u));

    callVoid(
        kFnBindTextureObj,
        addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x66cu), viewIdx, 0xd6cu), 0x770u),
        rtRayleigh);
    bindSamplerSlot(
        addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x66cu), viewIdx, 0xd6cu), 0x770u),
        drawCtx, readPtr(addGuestOffsetConst(ctxB, 0x04u)), 2u);

    callVoid(
        kFnBindTextureObj,
        addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x66cu), viewIdx, 0xd6cu), 0x8ecu),
        rtMie);
    bindSamplerSlot(
        addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x66cu), viewIdx, 0xd6cu), 0x8ecu),
        drawCtx, readPtr(addGuestOffsetConst(ctxB, 0x04u)), 3u);

    botw::GuestLocal<std::array<u8, 4>> sliceScalarLocal;
    botw::GuestLocal<std::array<u8, 4>> sliceFlagLocal;
    for (u32 slice = 0u; slice < readU32(addGuestOffsetConst(self, 0x1a8u)); ++slice) {
        callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(self, 0x41cu), 0u, slice,
                 0u, (slice == 0u) ? 7u : 3u);
        const f32 sliceRatio = static_cast<f32>(slice) /
                               static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u)) - 1u);
        callVoid(kFnComputeAtmoVec, atmoVecLocal.ptr()->data(), sliceRatio);
        uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 15u, readPtr(ctxB),
                          atmoVecLocal.ptr()->data());
        writeF32(sliceScalarLocal.ptr()->data(), sliceRatio);
        uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 17u, readPtr(ctxB),
                          sliceScalarLocal.ptr()->data());
        writeU32(sliceFlagLocal.ptr()->data(), 1u);
        uploadUniformSlot(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 18u, readPtr(ctxB),
                          sliceFlagLocal.ptr()->data());
        callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u),
                 readPtr(ctxB));
        drawFullscreenQuad();
    }
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    for (u32 order = 0u; order < readU32(addGuestOffsetConst(self, 0x680u)); ++order) {
        writeU32(addGuestOffset(renderState, 0x18u),
                 readU32(addGuestOffsetConst(renderState, 0x18u)) & 0xffff00ffu);
        callVoid(kFnApplyRenderState, renderState, drawCtx);

        u8* const prog3 =
            readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 3u, 4u)));
        u8* const shader3 = (order == 0u)
                                ? readPtr(addGuestOffsetConst(prog3, 0x08u))
                                : getBufferElem(addGuestOffsetConst(prog3, 0x0cu), 0u, 0xacu);
        writePtr(addGuestOffset(ctxA, 0x08u), shader3);
        callVoid(kFnActivateShader, shader3, readPtr(addGuestOffsetConst(ctxA, 0x04u)), 1u);
        uploadCommonPrecomputeUniforms(ctxA, paramBlock);

        u8* const loc0A = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 0u);
        callVoid(kFnBindSampler, addGuestOffset(self, 0x1f8u), drawCtx, loc0A, 0xffffffffu, 0u);

        u8* const sampIrradA = callPtr(kFnBindTempTarget, self, viewIdx, 0u, rtIrrad);
        u8* const loc1A = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 1u);
        callVoid(kFnBindSampler, sampIrradA, drawCtx, loc1A, 0xffffffffu, 0u);

        u8* const sampRayA = callPtr(kFnBindTempTarget, self, viewIdx, 1u, rtRayleigh);
        u8* const loc3A = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 3u);
        callVoid(kFnBindSampler, sampRayA, drawCtx, loc3A, 0xffffffffu, 0u);

        u8* const sampMieA = callPtr(kFnBindTempTarget, self, viewIdx, 2u, rtMie);
        u8* const loc4A = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 4u);
        callVoid(kFnBindSampler, sampMieA, drawCtx, loc4A, 0xffffffffu, 0u);

        for (u32 slice = 0u; slice < readU32(addGuestOffsetConst(self, 0x1a8u)); ++slice) {
            callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtDeltaJ, 0u, slice, 0u,
                     (slice == 0u) ? 7u : 3u);
            const f32 sliceRatio =
                static_cast<f32>(slice) /
                static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u)) - 1u);
            callVoid(kFnDrawSliceA, ctxA, sliceRatio);
        }
        callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

        u8* const slot1Ptr = callPtr(kFnGetShaderSlot, addGuestOffset(self, 0x190u), 1u);
        u8* const sh1Var =
            callPtr(kFnGetShaderVariant, callPtr(kFnGetShaderProgHolder, readPtr(slot1Ptr)),
                    (order == 0u) ? 1u : 2u);
        callVoid(kFnBindUniformsA, ctxA, sh1Var, paramBlock);

        u8* const loc0B = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 0u);
        callVoid(kFnBindSampler, addGuestOffset(self, 0x1f8u), drawCtx, loc0B, 0xffffffffu, 0u);

        u8* const sampRayB = callPtr(kFnBindTempTarget, self, viewIdx, 0u, rtRayleigh);
        u8* const loc3B = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 3u);
        callVoid(kFnBindSampler, sampRayB, drawCtx, loc3B, 0xffffffffu, 0u);

        u8* const sampMieB = callPtr(kFnBindTempTarget, self, viewIdx, 1u, rtMie);
        u8* const loc4B = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 4u);
        callVoid(kFnBindSampler, sampMieB, drawCtx, loc4B, 0xffffffffu, 0u);

        callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtIrrad, 0u, 0u, 0u, 7u);
        callVoid(kFnDrawQuadA, ctxA);
        callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

        u8* const slot2Ptr = callPtr(kFnGetShaderSlot, addGuestOffset(self, 0x190u), 2u);
        u8* const sh2Var =
            callPtr(kFnGetShaderVariant, callPtr(kFnGetShaderProgHolder, readPtr(slot2Ptr)), 1u);
        callVoid(kFnBindUniformsA, ctxA, sh2Var, paramBlock);

        u8* const loc0C = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 0u);
        callVoid(kFnBindSampler, addGuestOffset(self, 0x1f8u), drawCtx, loc0C, 0xffffffffu, 0u);

        u8* const sampDeltaJC = callPtr(kFnBindTempTarget, self, viewIdx, 0u, rtDeltaJ);
        u8* const loc2C = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxA, 0x08u)), 72), 2u);
        callVoid(kFnBindSampler, sampDeltaJC, drawCtx, loc2C, 0xffffffffu, 0u);

        for (u32 slice = 0u; slice < readU32(addGuestOffsetConst(self, 0x1a8u)); ++slice) {
            callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, rtRayleigh, 0u, slice, 0u,
                     (slice == 0u) ? 7u : 3u);
            const f32 sliceRatio =
                static_cast<f32>(slice) /
                static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u)) - 1u);
            callVoid(kFnDrawSliceA, ctxA, sliceRatio);
        }
        callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

        writeU32(addGuestOffset(renderState, 0x18u),
                 callU32(kFnSetBitField, readU32(addGuestOffsetConst(renderState, 0x18u)), 8u,
                         0x0000ff00u, 1u));
        callVoid(kFnApplyRenderState, renderState, drawCtx);

        u8* const slot5Ptr = callPtr(kFnGetShaderSlot, addGuestOffset(self, 0x190u), 5u);
        u8* const sh5Var =
            callPtr(kFnGetShaderVariant, callPtr(kFnGetShaderProgHolder, readPtr(slot5Ptr)), 1u);
        callVoid(kFnBindUniformsB, ctxB, sh5Var, paramBlock);

        u8* const sampRayD = callPtr(kFnBindTempTarget, self, viewIdx, 0u, rtRayleigh);
        u8* const loc2D = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 72), 2u);
        callVoid(kFnBindSampler, sampRayD, drawCtx, loc2D, 0xffffffffu, 0u);

        for (u32 slice = 0u; slice < readU32(addGuestOffsetConst(self, 0x1a8u)); ++slice) {
            callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(self, 0x41cu), 0u,
                     slice, 0u, (slice == 0u) ? 7u : 3u);
            const f32 sliceRatio =
                static_cast<f32>(slice) /
                static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u)) - 1u);
            callVoid(kFnDrawSliceB, ctxB, 1u, sliceRatio);
        }
        callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

        u8* const slot4Ptr = callPtr(kFnGetShaderSlot, addGuestOffset(self, 0x190u), 4u);
        callVoid(kFnBindUniformsB, ctxB, readPtr(slot4Ptr), paramBlock);

        u8* const sampIrradE = callPtr(kFnBindTempTarget, self, viewIdx, 0u, rtIrrad);
        u8* const loc0E = callPtr(
            kFnGetSamplerLoc, addGuestOffset(readPtr(addGuestOffsetConst(ctxB, 0x04u)), 72), 0u);
        callVoid(kFnBindSampler, sampIrradE, drawCtx, loc0E, 0xffffffffu, 0u);

        callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(self, 0x598u), 0u, 0u, 0u,
                 7u);
        callVoid(kFnDrawQuadB, ctxB);
        callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);
    }

    callVoid(kFnFreeTempTex, texMgr, rtIrrad);
    callVoid(kFnFreeTempTex, texMgr, rtDeltaJ);
    callVoid(kFnFreeTempTex, texMgr, rtRayleigh);
    callVoid(kFnFreeTempTex, texMgr, rtMie);
#else
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
#endif
}

BOTW_EXPORT(0x033f3d44, &precomputeAtmosphereLuts_033f3d44);

} // namespace ksys
