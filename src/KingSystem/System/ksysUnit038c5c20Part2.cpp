#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_038c5c20p2 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kDefaultVecOneAddr = 0x1027b334u;
constexpr u32 kDefaultVecZeroAddr = 0x1027b338u;

constexpr u32 kFlareZeroFloatAddr = 0x10330fccu;
constexpr u32 kFlareTwoPow31Addr = 0x10331000u;
constexpr u32 kFlareOneFloatAddr = 0x10331010u;
constexpr u32 kFlareHalfFloatAddr = 0x10331014u;

constexpr u32 kLumaChunkVtblAddr = 0x103313dcu;
constexpr u32 kLumaDefaultScalarAddr = 0x103314dcu;
constexpr u32 kLumaGroupNameAddr = 0x10331904u;
constexpr u32 kLumaShaderNameAddr = 0x10331914u;
constexpr u32 kLumaTwoPow31Addr = 0x10331930u;
constexpr u32 kLumaTexName0Addr = 0x10331934u;
constexpr u32 kLumaTexName1Addr = 0x10331950u;
constexpr u32 kLumaDebugFmtAddr = 0x1033196cu;

constexpr u32 kBloomTwoPow31Addr = 0x103320e0u;
constexpr u32 kBloomOneFloatAddr = 0x103320e4u;
constexpr u32 kBloomZeroFloatAddr = 0x103320f0u;
constexpr u32 kBloomTexName0Addr = 0x103320f4u;
constexpr u32 kBloomTexName1Addr = 0x10332118u;

constexpr u32 kEnvBlendMaxAddr = 0x103321fcu;
constexpr u32 kEnvBlendInitAddr = 0x10332214u;

constexpr u32 kDefaultHeapHolderAddr = 0x1046c8b0u;
constexpr u32 kTexMgrGlobalAddr = 0x1047eb9cu;
constexpr u32 kDrawMgrGlobalAddr = 0x1047ebc0u;
constexpr u32 kCtxMgrGlobalAddr = 0x1047ec50u;

constexpr u32 kBloomClearColorAddr = 0x10549db0u;
constexpr u32 kLumaDefaultColorAddr = 0x1054a51cu;

constexpr u32 kFnReturnSelf = 0x02f4c3bcu;
constexpr u32 kFnSetTexRef = 0x02f4c3c0u;
constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnAllocAligned = 0x0308e5a0u;
constexpr u32 kFnGetListNodeAt = 0x0308e8a0u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnApplyRenderTarget = 0x030c078cu;
constexpr u32 kFnInitRenderState = 0x030c0928u;
constexpr u32 kFnApplyRenderState = 0x030c0a80u;
constexpr u32 kFnInitViewport = 0x030c4190u;
constexpr u32 kFnApplyViewport = 0x030c44ccu;
constexpr u32 kFnFormatLumaLabel = 0x038b56dcu;
constexpr u32 kFnStepFlipBufferTimer = 0x038c2758u;
constexpr u32 kFnSwitchEnvFlipState = 0x038c285cu;
constexpr u32 kFnFlushRange = 0x03a4d724u;
constexpr u32 kFnInitChunkHeader = 0x03a4d844u;
constexpr u32 kFnGetChunkOffset = 0x03a4d8f8u;
constexpr u32 kFnInitChunkBase = 0x03a4d9f4u;
constexpr u32 kFnAllocChunkMem = 0x03a4db98u;
constexpr u32 kFnCtorRenderTarget = 0x03a75964u;
constexpr u32 kFnSetTargetIndex = 0x03a75b68u;
constexpr u32 kFnCtorTexSlot = 0x03a7732cu;
constexpr u32 kFnFlushTarget = 0x03a775ecu;
constexpr u32 kFnActivateShader = 0x03a7ad10u;
constexpr u32 kFnFindShaderIdx = 0x03a7dc28u;
constexpr u32 kFnCtorTexData = 0x03a7e38cu;
constexpr u32 kFnGetTexMinHeight = 0x03a7e470u;
constexpr u32 kFnInitTexHeader = 0x03a7e618u;
constexpr u32 kFnAttachTexMem = 0x03a7e6f8u;
constexpr u32 kFnInvalidateTexCache = 0x03a7e894u;
constexpr u32 kFnCtorTexReader = 0x03a7fee4u;
constexpr u32 kFnDtorTexReader = 0x03a7fff8u;
constexpr u32 kFnReadTexU32Quad = 0x03a80568u;
constexpr u32 kFnReadTexF32Quad = 0x03a807b0u;
constexpr u32 kFnBindTexReader = 0x03a812b8u;
constexpr u32 kFnBindTextureObj = 0x03a82dc8u;
constexpr u32 kFnCtorSampler = 0x03a82f34u;
constexpr u32 kFnBindSampler = 0x03a833ecu;
constexpr u32 kFnCtorUniformHolder = 0x03a83618u;
constexpr u32 kFnAllocUniformTable = 0x03a837f4u;
constexpr u32 kFnShareUniformTable = 0x03a83890u;
constexpr u32 kFnAllocUniformMem = 0x03a83958u;
constexpr u32 kFnAddUniformMember = 0x03a83d34u;
constexpr u32 kFnUpdateUniformVec4 = 0x03a83f6cu;
constexpr u32 kFnApplyCtxState = 0x03a84740u;
constexpr u32 kFnAppendQueueNode = 0x03a8a2b0u;
constexpr u32 kFnResetQueue = 0x03a8a514u;
constexpr u32 kFnSetQueueNodePos = 0x03a8a6dcu;
constexpr u32 kFnGetQueueNodePos = 0x03a8a6f8u;
constexpr u32 kFnSetQueueNodeWeight = 0x03a8a710u;
constexpr u32 kFnInitPassGroup = 0x03abd63cu;
constexpr u32 kFnAllocTempTex = 0x03ac47c0u;
constexpr u32 kFnFreeTempTex = 0x03ac4e2cu;
constexpr u32 kFnDrawBloomComposite = 0x03ac68d8u;
constexpr u32 kFnGetTimerQueryResult = 0x03b24638u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnMtx34MulVec3 = 0x03c6fdb4u;
constexpr u32 kFnDrawIndexed = 0x040045f0u;
constexpr u32 kFnBindGeometryUniform = 0x04004818u;
constexpr u32 kFnBindPixelUniform = 0x04004848u;
constexpr u32 kFnBindVertexUniform = 0x04004918u;
constexpr u32 kFnApproxTan = 0x04210340u;
constexpr u32 kFnU64ToF32 = 0x042115d0u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

inline u32 toGuestAddr(const void* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline u32 readLeU32(const u8* ptr) {
    return static_cast<u32>(readU8(addGuestOffsetConst(ptr, 0u))) |
           (static_cast<u32>(readU8(addGuestOffsetConst(ptr, 1u))) << 8u) |
           (static_cast<u32>(readU8(addGuestOffsetConst(ptr, 2u))) << 16u) |
           (static_cast<u32>(readU8(addGuestOffsetConst(ptr, 3u))) << 24u);
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeS8(u8* ptr, s8 value) { *ptr = static_cast<u8>(value); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const void* value) { writeU32(ptr, toGuestAddr(value)); }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return static_cast<s32>(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtblAddr = readU32(addGuestOffsetConst(obj, vptrOffset));
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(addGuestOffsetConst(bufHeader, 0x04u));
    return index < count ? addGuestOffset(data, index * stride) : data;
}

inline f32 negF32Bits(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
}

inline u32 ppcFloatToU32(f32 val, f32 twoPow31) {
    if (val >= twoPow31) {
        return static_cast<u32>(ppcFctiwz(static_cast<f64>(val - twoPow31))) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(static_cast<f64>(val)));
}

inline void bindUniformBlockSlots(const u8* shader, u32 uboSize, u8* uboPtr) {
    const u8* const loc = readPtr(addGuestOffsetConst(shader, 0x3cu));
    if (readS32(loc) == -1) {
        return;
    }
    const s32 pixelSlot = static_cast<s32>(readS8(addGuestOffsetConst(loc, 1u)));
    if (pixelSlot != -1) {
        callVoid(kFnBindPixelUniform, pixelSlot, uboSize, uboPtr);
    }
    const s32 vertexSlot = static_cast<s32>(readS8(addGuestOffsetConst(loc, 0u)));
    if (vertexSlot != -1) {
        callVoid(kFnBindVertexUniform, vertexSlot, uboSize, uboPtr);
    }
    const s32 geomSlot = static_cast<s32>(readS8(addGuestOffsetConst(loc, 2u)));
    if (geomSlot != -1) {
        callVoid(kFnBindGeometryUniform, geomSlot, uboSize, uboPtr);
    }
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

inline u8* allocTempTex(u8* texMgr, u8* drawCtx, u32 nameAddr, u32 format, u32 width, u32 height) {
    botw::GuestLocal<SafeStringLocal> label{};
    label->cstrAddr = nameAddr;
    label->vtblAddr = kSafeStringVtblAddr;
    return callPtr(kFnAllocTempTex, texMgr, drawCtx, label.ptr(), format, width, height, 1u, 0u, 0u,
                   1u, 0u);
}

inline void bindSamplerSlot(u8* sampler, u8* drawCtx, const u8* shader, u32 slotIdx) {
    u8* const loc = getBufferElem(addGuestOffsetConst(shader, 0x48u), slotIdx, 0x0cu);
    callVoid(kFnBindSampler, sampler, drawCtx, loc, 0xffffffffu, 0u);
}

inline void copyLeQuad(u8* dst, u8* chunkHolder, u8* basePtrField) {
    u8* const baseObj = readPtr(basePtrField);
    const u32 baseAddr = baseObj != nullptr ? readU32(baseObj) : 0u;
    const u32 offset = callU32(kFnGetChunkOffset, chunkHolder);
    const u8* const src = guestPtr(baseAddr + offset);
    writeU32(addGuestOffset(dst, 0x00u), readLeU32(addGuestOffsetConst(src, 0x00u)));
    writeU32(addGuestOffset(dst, 0x04u), readLeU32(addGuestOffsetConst(src, 0x04u)));
    writeU32(addGuestOffset(dst, 0x08u), readLeU32(addGuestOffsetConst(src, 0x08u)));
    writeU32(addGuestOffset(dst, 0x0cu), readLeU32(addGuestOffsetConst(src, 0x0cu)));
}

} // namespace detail_038c5c20p2
#endif

namespace ksys {

void drawBloomBlurPass_038bfeb0(u8* self, u8* drawCtx, u32 viewIdx, const u8* viewportRect,
                                u8* srcSampler, u8* dstTex) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038c5c20p2;

    const f32 rectW = readF32(addGuestOffsetConst(viewportRect, 0x10u)) -
                      readF32(addGuestOffsetConst(viewportRect, 0x08u));
    const f32 rectH = readF32(addGuestOffsetConst(viewportRect, 0x14u)) -
                      readF32(addGuestOffsetConst(viewportRect, 0x0cu));
    const f32 twoPow31 = readGuestF32(kBloomTwoPow31Addr);
    const u32 texW = ppcFloatToU32(rectW, twoPow31);
    const u32 texH = ppcFloatToU32(rectH, twoPow31);

    u8* const elem = getBufferElem(addGuestOffsetConst(self, 0x08u), viewIdx, 0x600u);
    if ((readU32(addGuestOffsetConst(self, 0x04u)) & 1u) != 1u) {
        return;
    }

    s32 dstW = readS32(addGuestOffsetConst(dstTex, 0x1cu));
    if (dstW < 1) {
        dstW = 1;
    }
    const s32 minH = callS32(kFnGetTexMinHeight, dstTex);
    s32 dstH = readS32(addGuestOffsetConst(dstTex, 0x20u));
    if (dstH < minH) {
        dstH = minH;
    }

    const f32 zeroF = readGuestF32(kBloomZeroFloatAddr);
    const f32 oneF = readGuestF32(kBloomOneFloatAddr);
    const f64 oneD = static_cast<f64>(oneF);

    botw::GuestLocal<std::array<u8, 16>> invSizeVec;
    writeF32(addGuestOffset(invSizeVec.ptr()->data(), 0x00u),
             static_cast<f32>(oneD / static_cast<f64>(static_cast<f32>(static_cast<u32>(dstW)))));
    writeF32(addGuestOffset(invSizeVec.ptr()->data(), 0x04u),
             static_cast<f32>(oneD / static_cast<f64>(static_cast<f32>(static_cast<u32>(dstH)))));
    writeF32(addGuestOffset(invSizeVec.ptr()->data(), 0x08u), zeroF);
    writeF32(addGuestOffset(invSizeVec.ptr()->data(), 0x0cu), zeroF);
    callVoid(kFnUpdateUniformVec4, addGuestOffset(elem, 0x5d4u),
             readPtr(addGuestOffsetConst(elem, 0x5d8u)), 0u, invSizeVec.ptr()->data(), 0u, 1u);

    botw::GuestLocal<std::array<u8, 12>> flushRange;
    writeU32(addGuestOffset(flushRange.ptr()->data(), 0x00u),
             readU32(addGuestOffsetConst(elem, 0x5e8u)));
    const u32 stride = readU32(addGuestOffsetConst(elem, 0x5e0u)) *
                           static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x5f5u))) *
                           static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x5f8u))) +
                       readU32(addGuestOffsetConst(elem, 0x5ecu));
    writeU32(addGuestOffset(flushRange.ptr()->data(), 0x04u), stride);
    writeU32(addGuestOffset(flushRange.ptr()->data(), 0x08u),
             readU32(addGuestOffsetConst(elem, 0x5f0u)));
    callVoid(kFnFlushRange, flushRange.ptr()->data(), readU32(addGuestOffsetConst(elem, 0x5dcu)));

    u8* const texMgr = readGuestPtr(kTexMgrGlobalAddr);
    u8* const renderTarget = addGuestOffset(elem, 0x17cu);
    const f32 minX = rectW <= zeroF ? rectW : zeroF;
    const f32 maxX = rectW <= zeroF ? zeroF : rectW;
    const f32 minY = rectH <= zeroF ? rectH : zeroF;
    const f32 maxY = rectH <= zeroF ? zeroF : rectH;
    writeF32(addGuestOffset(elem, 0x184u), minX);
    writeF32(addGuestOffset(elem, 0x188u), minY);
    writeF32(addGuestOffset(elem, 0x18cu), maxX);
    writeF32(addGuestOffset(elem, 0x190u), maxY);
    writeF32(addGuestOffset(elem, 0x17cu), rectW);
    writeF32(addGuestOffset(elem, 0x180u), rectH);
    writeU32(addGuestOffset(elem, 0x1b8u), 0u);

    botw::GuestLocal<std::array<u8, 160>> renderStateLocal;
    u8* const renderState = renderStateLocal.ptr()->data();
    callVoid(kFnInitRenderState, renderState);
    writeU32(addGuestOffset(renderState, 0x6cu), 0xffu);
    writeU32(addGuestOffset(renderState, 0x18u),
             readU32(addGuestOffsetConst(renderState, 0x18u)) & 0xffff008fu);
    writeU32(addGuestOffset(renderState, 0x04u),
             readU32(addGuestOffsetConst(renderState, 0x04u)) & 0xfffffff9u);
    callVoid(kFnApplyRenderState, renderState, drawCtx);

    u8* const tmpTex0 = allocTempTex(texMgr, drawCtx, kBloomTexName0Addr, 1u, texW, texH);
    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);

    u8* const shaderGroup0 = readPtr(readPtr(addGuestOffsetConst(self, 0x1f8u)));
    u8* const shader10 = getBufferElem(addGuestOffsetConst(shaderGroup0, 0x0cu), 10u, 0xacu);
    callVoid(kFnActivateShader, shader10, drawCtx, 1u);
    bindUniformBlockSlots(shader10, readU32(addGuestOffsetConst(elem, 0x5dcu)),
                          readPtr(addGuestOffsetConst(elem, 0x5d8u)));
    bindSamplerSlot(srcSampler, drawCtx, shader10, 1u);

    callVoid(kFnSetTexRef, addGuestOffset(elem, 0x1bcu), tmpTex0,
             static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x262u))),
             static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x260u))));
    callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
    botw::GuestLocal<std::array<u8, 24>> vpLocal;
    callVoid(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
    callVoid(kFnApplyViewport, vpLocal.ptr()->data(), drawCtx, renderTarget);
    drawFullscreenQuad();
    callVoid(kFnFlushTarget, addGuestOffset(elem, 0x1bcu), drawCtx);

    u8* const boundTex0 = callPtr(kFnReturnSelf, addGuestOffset(elem, 0x1bcu));
    callVoid(kFnBindTextureObj, elem, boundTex0);
    callVoid(kFnSetTexRef, addGuestOffset(elem, 0x1bcu), dstTex,
             static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x262u))),
             static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x260u))));
    callVoid(kFnSetTargetIndex, renderTarget, 0u);
    callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
    callVoid(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
    callVoid(kFnApplyViewport, vpLocal.ptr()->data(), drawCtx, renderTarget);
    callVoid(kFnDrawBloomComposite, drawCtx, elem, vpLocal.ptr()->data(), 2u,
             guestPtr(kBloomClearColorAddr), oneF);
    callVoid(kFnFlushTarget, addGuestOffset(elem, 0x1bcu), drawCtx);

    s32 dstW2 = readS32(addGuestOffsetConst(dstTex, 0x1cu));
    if (dstW2 < 1) {
        dstW2 = 1;
    }
    const s32 minH2 = callS32(kFnGetTexMinHeight, dstTex);
    s32 dstH2 = readS32(addGuestOffsetConst(dstTex, 0x20u));
    if (dstH2 < minH2) {
        dstH2 = minH2;
    }
    u8* const tmpTex1 = allocTempTex(texMgr, drawCtx, kBloomTexName1Addr, 1u,
                                     static_cast<u32>(dstW2), static_cast<u32>(dstH2));
    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);

    const u32 iterCount = static_cast<u32>(readU8(addGuestOffsetConst(self, 0x1fcu)));
    for (u32 iter = 0u; iter < iterCount; ++iter) {
        u8* const srcTexA = callPtr(kFnReturnSelf, addGuestOffset(elem, 0x1bcu));
        callVoid(kFnBindTextureObj, elem, srcTexA);
        u8* const shaderGroupA = readPtr(readPtr(addGuestOffsetConst(self, 0x1f8u)));
        u8* const shader11 = getBufferElem(addGuestOffsetConst(shaderGroupA, 0x0cu), 11u, 0xacu);
        callVoid(kFnActivateShader, shader11, drawCtx, 1u);
        bindUniformBlockSlots(shader11, readU32(addGuestOffsetConst(elem, 0x5dcu)),
                              readPtr(addGuestOffsetConst(elem, 0x5d8u)));
        bindSamplerSlot(elem, drawCtx, shader11, 1u);
        callVoid(kFnSetTexRef, addGuestOffset(elem, 0x1bcu), tmpTex1,
                 static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x262u))),
                 static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x260u))));
        callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
        callVoid(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
        callVoid(kFnApplyViewport, vpLocal.ptr()->data(), drawCtx, renderTarget);
        drawFullscreenQuad();
        callVoid(kFnFlushTarget, addGuestOffset(elem, 0x1bcu), drawCtx);

        u8* const srcTexB = callPtr(kFnReturnSelf, addGuestOffset(elem, 0x1bcu));
        callVoid(kFnBindTextureObj, elem, srcTexB);
        u8* const shaderGroupB = readPtr(readPtr(addGuestOffsetConst(self, 0x1f8u)));
        u8* const shader12 = getBufferElem(addGuestOffsetConst(shaderGroupB, 0x0cu), 12u, 0xacu);
        callVoid(kFnActivateShader, shader12, drawCtx, 1u);
        bindUniformBlockSlots(shader12, readU32(addGuestOffsetConst(elem, 0x5dcu)),
                              readPtr(addGuestOffsetConst(elem, 0x5d8u)));
        bindSamplerSlot(elem, drawCtx, shader12, 1u);
        callVoid(kFnSetTexRef, addGuestOffset(elem, 0x1bcu), dstTex,
                 static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x262u))),
                 static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x260u))));
        callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
        drawFullscreenQuad();
        callVoid(kFnFlushTarget, addGuestOffset(elem, 0x1bcu), drawCtx);
    }

    callVoid(kFnFreeTempTex, texMgr, tmpTex0);
    callVoid(kFnFreeTempTex, texMgr, tmpTex1);
#else
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
    (void)viewportRect;
    (void)srcSampler;
    (void)dstTex;
#endif
}

void drawLumaReductionPass_038b4d70(u8* self, u8* drawCtx, u32 viewIdx, u8* sceneData,
                                    u8* srcSampler) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038c5c20p2;

    if (((readU32(addGuestOffsetConst(self, 0x190u)) >> 1u) & 1u) != 1u) {
        return;
    }

    u8* const elem = getBufferElem(addGuestOffsetConst(self, 0x194u), viewIdx, 0x6f0u);
    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);

    u8* const texMgr = readGuestPtr(kTexMgrGlobalAddr);
    u8* const tmpTex0 = allocTempTex(texMgr, drawCtx, kLumaTexName0Addr, 0x1au, 1u, 1u);

    botw::GuestLocal<std::array<u8, 160>> renderStateLocal;
    u8* const renderState = renderStateLocal.ptr()->data();
    callVoid(kFnInitRenderState, renderState);
    writeU32(addGuestOffset(renderState, 0x04u),
             readU32(addGuestOffsetConst(renderState, 0x04u)) & 0xfffffff9u);
    writeU32(addGuestOffset(renderState, 0x6cu), 0xfu);
    writeU32(addGuestOffset(renderState, 0x18u),
             readU32(addGuestOffsetConst(renderState, 0x18u)) & 0xffff008fu);
    callVoid(kFnApplyRenderState, renderState, drawCtx);

    u8* const renderTarget = addGuestOffset(elem, 0x2cu);
    callVoid(kFnSetTexRef, addGuestOffset(elem, 0x6cu), tmpTex0,
             static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x112u))),
             static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x110u))));
    callVoid(kFnGetTexMinHeight, tmpTex0);
    callVoid(kFnSetTargetIndex, renderTarget, 0u);
    callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);

    botw::GuestLocal<std::array<u8, 24>> vpLocal;
    u8* const vpPtr0 = callPtr(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
    callVoid(kFnApplyViewport, vpPtr0, drawCtx, renderTarget);

    u8* const shaderGroup0 = readPtr(readPtr(addGuestOffsetConst(self, 0x19cu)));
    u8* const shader4 = getBufferElem(addGuestOffsetConst(shaderGroup0, 0x0cu), 4u, 0xacu);
    callVoid(kFnActivateShader, shader4, drawCtx, 1u);
    bindUniformBlockSlots(shader4, readU32(addGuestOffsetConst(elem, 0x08u)),
                          readPtr(addGuestOffsetConst(elem, 0x04u)));
    bindSamplerSlot(srcSampler, drawCtx, shader4, 3u);
    drawFullscreenQuad();
    callVoid(kFnFlushTarget, addGuestOffset(elem, 0x6cu), drawCtx);
    callVoid(kFnBindTextureObj, addGuestOffset(elem, 0x4bcu), tmpTex0);

    const f32 twoPow31 = readGuestF32(kLumaTwoPow31Addr);
    s32 sceneW = readS32(addGuestOffsetConst(sceneData, 0x2f10u));
    if (sceneW < 1) {
        sceneW = 1;
    }
    const f32 scaledW =
        (static_cast<f32>(static_cast<u32>(sceneW)) * readF32(addGuestOffsetConst(self, 0x3a8u))) *
        readF32(addGuestOffsetConst(self, 0x3acu));
    u32 curW = ppcFloatToU32(scaledW, twoPow31);

    const s32 minH = callS32(kFnGetTexMinHeight, addGuestOffset(sceneData, 0x2ef4u));
    s32 sceneH = readS32(addGuestOffsetConst(sceneData, 0x2f14u));
    if (sceneH < minH) {
        sceneH = minH;
    }
    const f32 scaledH =
        static_cast<f32>(static_cast<u32>(sceneH)) * readF32(addGuestOffsetConst(self, 0x3acu));
    u32 curH = ppcFloatToU32(scaledH, twoPow31);

    if (curW < 2u) {
        curW = 3u;
    }
    if (curH < 2u) {
        curH = 3u;
    }

    u8* prevTex = nullptr;
    s32 passIdx = 0;
    botw::GuestLocal<std::array<u8, 272>> labelBufLocal;
    while (curW > 2u || curH > 2u) {
        curW = (curW + 1u) >> 1u;
        curH = (curH + 1u) >> 1u;
        if (curW < 2u) {
            curW = 2u;
        }
        if (curH < 2u) {
            curH = 2u;
        }

        u8* const curTex = allocTempTex(texMgr, drawCtx, kLumaTexName1Addr, 9u, curW, curH);
        callVoid(kFnSetTexRef, addGuestOffset(elem, 0x6cu), curTex,
                 static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x112u))),
                 static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x110u))));

        u32 shaderChoice = passIdx != 0 ? 1u : 0u;
        u8* const curGroup = readPtr(readPtr(addGuestOffsetConst(self, 0x19cu)));
        if (curW == 2u && curH == 2u) {
            shaderChoice = 2u;
        }
        u8* curShader = nullptr;
        if (shaderChoice == 0u) {
            curShader = readPtr(addGuestOffsetConst(curGroup, 0x08u));
        } else {
            curShader =
                getBufferElem(addGuestOffsetConst(curGroup, 0x0cu), shaderChoice - 1u, 0xacu);
        }
        callVoid(kFnActivateShader, curShader, drawCtx, 1u);
        bindUniformBlockSlots(curShader, readU32(addGuestOffsetConst(elem, 0x08u)),
                              readPtr(addGuestOffsetConst(elem, 0x04u)));
        bindSamplerSlot(addGuestOffset(elem, 0x1c4u), drawCtx, curShader, 1u);
        callVoid(kFnBindSampler, addGuestOffset(sceneData, 0x2e4cu), drawCtx,
                 readPtr(addGuestOffsetConst(curShader, 0x4cu)), 0xffffffffu, 0u);
        callVoid(kFnSetTargetIndex, renderTarget, 0u);
        callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
        u8* const vpPtr = callPtr(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
        callVoid(kFnApplyViewport, vpPtr, drawCtx, renderTarget);
        drawFullscreenQuad();
        callVoid(kFnFlushTarget, addGuestOffset(elem, 0x6cu), drawCtx);
        u8* const reducedTex = callPtr(kFnReturnSelf, addGuestOffset(elem, 0x6cu));
        callVoid(kFnBindTextureObj, addGuestOffset(elem, 0x1c4u), reducedTex);
        callVoid(kFnFormatLumaLabel, labelBufLocal.ptr()->data(), guestPtr(kLumaDebugFmtAddr),
                 passIdx);
        if (prevTex != nullptr) {
            callVoid(kFnFreeTempTex, texMgr, prevTex);
        }
        ++passIdx;
        prevTex = curTex;
    }

    callVoid(kFnSetTexRef, addGuestOffset(elem, 0x6cu), addGuestOffset(elem, 0x638u),
             static_cast<u32>(readU8(addGuestOffsetConst(elem, 0x112u))),
             static_cast<u32>(readU16(addGuestOffsetConst(elem, 0x110u))));
    callVoid(kFnSetTargetIndex, renderTarget, 0u);
    callVoid(kFnApplyRenderTarget, renderTarget, drawCtx);
    u8* const vpPtrFinal = callPtr(kFnInitViewport, vpLocal.ptr()->data(), renderTarget);
    callVoid(kFnApplyViewport, vpPtrFinal, drawCtx, renderTarget);

    u8* const shaderGroupFinal = readPtr(readPtr(addGuestOffsetConst(self, 0x19cu)));
    u8* const shader3 = getBufferElem(addGuestOffsetConst(shaderGroupFinal, 0x0cu), 3u, 0xacu);
    callVoid(kFnActivateShader, shader3, drawCtx, 1u);
    bindUniformBlockSlots(shader3, readU32(addGuestOffsetConst(elem, 0x08u)),
                          readPtr(addGuestOffsetConst(elem, 0x04u)));
    bindSamplerSlot(addGuestOffset(elem, 0x4bcu), drawCtx, shader3, 4u);
    bindSamplerSlot(srcSampler, drawCtx, shader3, 3u);
    bindSamplerSlot(addGuestOffset(elem, 0x1c4u), drawCtx, shader3, 2u);
    drawFullscreenQuad();
    callVoid(kFnFlushTarget, addGuestOffset(elem, 0x6cu), drawCtx);

    callVoid(kFnFreeTempTex, texMgr, prevTex);
    callVoid(kFnFreeTempTex, texMgr, tmpTex0);
#else
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
    (void)sceneData;
    (void)srcSampler;
#endif
}

void updateFlareQueryResult_038b12d0(u8* self, u32 viewIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038c5c20p2;

    u8* const elem = getBufferElem(addGuestOffsetConst(self, 0x08u), viewIdx, 0x1af8u);
    if (readU8(addGuestOffsetConst(elem, 0x1ad0u)) != 0u) {
        writeU8(addGuestOffset(elem, 0x1a76u), 0u);
        writeU8(addGuestOffset(elem, 0x1a75u), 0u);
        writeU8(addGuestOffset(elem, 0x1ad0u), 0u);
    }

    const u8 flags = readU8(addGuestOffsetConst(elem, 0x1a75u));
    if ((flags & 1u) != 1u || (((flags >> 2u) & 1u) != 0u && ((flags >> 3u) & 1u) != 1u)) {
        writeU8(addGuestOffset(elem, 0x1a75u), static_cast<u8>(flags & 0xf9u));
        writeU8(addGuestOffset(elem, 0x1a76u), 0u);
        return;
    }

    const s32 nextIdx = static_cast<s32>(readS8(addGuestOffsetConst(elem, 0x1a74u))) + 1;
    writeU8(addGuestOffset(elem, 0x1a75u), static_cast<u8>((flags & 0xf7u) | 4u));
    const s8 wrappedIdx = static_cast<s8>(nextIdx - ((nextIdx - (nextIdx >> 31)) & ~1));
    writeS8(addGuestOffset(elem, 0x1ad4u), wrappedIdx);
    writeS8(addGuestOffset(elem, 0x1a74u), wrappedIdx);
    if (readU8(addGuestOffsetConst(elem, 0x1a76u)) != 2u) {
        return;
    }

    u8* const subElem = addGuestOffset(
        elem, 0xd8cu + static_cast<u32>(
                           static_cast<s32>(readS8(addGuestOffsetConst(elem, 0x1a74u))) * 0x674));
    for (u32 off = 0x408u; off != 0x5e8u; off += 0xa0u) {
        callVoid(kFnInvalidateTexCache, addGuestOffset(subElem, off));
    }

    botw::GuestLocal<std::array<u8, 816>> readerLocal;
    botw::GuestLocal<std::array<u8, 16>> colorQuadLocal;
    botw::GuestLocal<std::array<u8, 16>> uvQuadLocal;
    botw::GuestLocal<std::array<u8, 16>> depthQuadLocal;

    u8* const reader = readerLocal.ptr()->data();
    callVoid(kFnCtorTexReader, reader);
    callVoid(kFnBindTexReader, reader, addGuestOffset(subElem, 0x408u));
    callVoid(kFnReadTexU32Quad, reader, colorQuadLocal.ptr()->data(), 0u, 0u);
    callVoid(kFnBindTexReader, reader, addGuestOffset(subElem, 0x4a8u));
    callVoid(kFnReadTexF32Quad, reader, uvQuadLocal.ptr()->data(), 0u, 0u);
    callVoid(kFnBindTexReader, reader, addGuestOffset(subElem, 0x548u));
    callVoid(kFnReadTexF32Quad, reader, depthQuadLocal.ptr()->data(), 0u, 0u);

    const u32 c0 = readU32(addGuestOffsetConst(colorQuadLocal.ptr()->data(), 0x00u));
    const u32 c1 = readU32(addGuestOffsetConst(colorQuadLocal.ptr()->data(), 0x04u));
    const u32 c2 = readU32(addGuestOffsetConst(colorQuadLocal.ptr()->data(), 0x08u));
    const u32 c3 = readU32(addGuestOffsetConst(colorQuadLocal.ptr()->data(), 0x0cu));
    writeU32(addGuestOffset(elem, 0x1a78u), (c0 << 24u) | (c1 << 16u) | (c2 << 8u) | c3);

    const f32 uvX0 = readF32(addGuestOffsetConst(uvQuadLocal.ptr()->data(), 0x00u));
    const f32 uvY0 = readF32(addGuestOffsetConst(uvQuadLocal.ptr()->data(), 0x04u));
    const f32 uvX1 = readF32(addGuestOffsetConst(uvQuadLocal.ptr()->data(), 0x08u));
    const f32 uvY1 = readF32(addGuestOffsetConst(uvQuadLocal.ptr()->data(), 0x0cu));

    const f32 minU = uvX1 <= uvX0 ? uvX1 : uvX0;
    const f32 maxU = uvX1 <= uvX0 ? uvX0 : uvX1;
    const f32 minV = uvY1 <= uvY0 ? uvY1 : uvY0;
    const f32 maxV = uvY1 <= uvY0 ? uvY0 : uvY1;
    writeF32(addGuestOffset(elem, 0x1a7cu), minU);
    writeF32(addGuestOffset(elem, 0x1a84u), maxU);
    writeF32(addGuestOffset(elem, 0x1a80u), minV);
    writeF32(addGuestOffset(elem, 0x1a88u), maxV);

    const f32 twoPow31 = readGuestF32(kFlareTwoPow31Addr);
    const f32 screenPixels = readF32(addGuestOffsetConst(subElem, 0x63cu)) *
                             readF32(addGuestOffsetConst(subElem, 0x640u));
    const f32 area = (maxU - minU) * (maxV - minV);
    const u32 screenPixelsU = ppcFloatToU32(screenPixels, twoPow31);
    const f32 expectedSamplesF = area * static_cast<f32>(screenPixelsU);
    const u32 expectedSamplesU = ppcFloatToU32(expectedSamplesF, twoPow31);

    botw::GuestLocal<std::array<u8, 8>> queryOutLocal;
    callVoid(kFnGetTimerQueryResult, addGuestOffset(elem, 0x1ad4u), queryOutLocal.ptr()->data(),
             static_cast<s32>(readS8(addGuestOffsetConst(elem, 0x1a74u))));

    const f32 zeroF = readGuestF32(kFlareZeroFloatAddr);
    const f32 expectedSamplesF2 = static_cast<f32>(expectedSamplesU);
    bool wroteRatio = false;
    if (zeroF < expectedSamplesF2) {
        const u32 ok = callU32(kFnGetTimerQueryResult, addGuestOffset(elem, 0x1ad4u),
                               queryOutLocal.ptr()->data(),
                               static_cast<s32>(readS8(addGuestOffsetConst(elem, 0x1a74u))));
        if (ok != 0u) {
            const f32 queryF =
                callF32(kFnU64ToF32, readU32(addGuestOffsetConst(queryOutLocal.ptr()->data(), 0u)),
                        readU32(addGuestOffsetConst(queryOutLocal.ptr()->data(), 4u)));
            writeF32(addGuestOffset(elem, 0x1aa8u), queryF / (area * expectedSamplesF2));
            wroteRatio = true;
        }
    }
    if (!wroteRatio) {
        writeF32(addGuestOffset(elem, 0x1aa8u), zeroF);
    }

    const f32 nearVal = readF32(addGuestOffsetConst(subElem, 0x628u));
    const f32 farVal = readF32(addGuestOffsetConst(subElem, 0x62cu));
    const f32 oneF = readGuestF32(kFlareOneFloatAddr);
    const f32 halfF = readGuestF32(kFlareHalfFloatAddr);
    const f32 depthZ = readF32(addGuestOffsetConst(depthQuadLocal.ptr()->data(), 0x0cu));
    const f32 denom = -std::fmaf(depthZ, oneF - (nearVal / farVal), -oneF);
    const f32 viewZ = negF32Bits(nearVal / denom);
    writeF32(addGuestOffset(elem, 0x1aa4u), viewZ);

    const f32 tanHalfFov =
        callF32(kFnApproxTan, readF32(addGuestOffsetConst(subElem, 0x630u)) * halfF);
    const f32 aspect = readF32(addGuestOffsetConst(subElem, 0x634u)) /
                       readF32(addGuestOffsetConst(subElem, 0x638u));
    const f32 halfW = tanHalfFov * aspect;
    const f32 fullW = halfW + halfW;
    const f32 fullH = tanHalfFov + tanHalfFov;
    const f32 negFullW = negF32Bits(fullW);

    botw::GuestLocal<std::array<u8, 12>> cornerLocal0;
    botw::GuestLocal<std::array<u8, 12>> cornerLocal1;
    botw::GuestLocal<std::array<u8, 12>> worldCorner0;
    botw::GuestLocal<std::array<u8, 12>> worldCorner1;

    const f32 curZ0 = readF32(addGuestOffsetConst(elem, 0x1aa4u));
    writeF32(addGuestOffset(cornerLocal0.ptr()->data(), 0x00u),
             (negFullW * (uvX0 - halfF)) * curZ0);
    writeF32(addGuestOffset(cornerLocal0.ptr()->data(), 0x04u), (fullH * (uvY0 - halfF)) * curZ0);
    writeF32(addGuestOffset(cornerLocal0.ptr()->data(), 0x08u), curZ0);

    const f32 curZ1 = readF32(addGuestOffsetConst(elem, 0x1aa4u));
    writeF32(addGuestOffset(cornerLocal1.ptr()->data(), 0x00u),
             (negFullW * (uvX1 - halfF)) * curZ1);
    writeF32(addGuestOffset(cornerLocal1.ptr()->data(), 0x04u), (fullH * (uvY1 - halfF)) * curZ1);
    writeF32(addGuestOffset(cornerLocal1.ptr()->data(), 0x08u), curZ1);

    callVoid(kFnMtx34MulVec3, addGuestOffset(subElem, 0x644u), cornerLocal0.ptr()->data(),
             worldCorner0.ptr()->data());
    callVoid(kFnMtx34MulVec3, addGuestOffset(subElem, 0x644u), cornerLocal1.ptr()->data(),
             worldCorner1.ptr()->data());

    const f32 w0x = readF32(addGuestOffsetConst(worldCorner0.ptr()->data(), 0x00u));
    const f32 w0y = readF32(addGuestOffsetConst(worldCorner0.ptr()->data(), 0x04u));
    const f32 w0z = readF32(addGuestOffsetConst(worldCorner0.ptr()->data(), 0x08u));
    const f32 w1x = readF32(addGuestOffsetConst(worldCorner1.ptr()->data(), 0x00u));
    const f32 w1y = readF32(addGuestOffsetConst(worldCorner1.ptr()->data(), 0x04u));
    const f32 w1z = readF32(addGuestOffsetConst(worldCorner1.ptr()->data(), 0x08u));

    if (w0x < w1x) {
        writeF32(addGuestOffset(elem, 0x1a8cu), w0x);
        writeF32(addGuestOffset(elem, 0x1a98u), w1x);
    } else {
        writeF32(addGuestOffset(elem, 0x1a8cu), w1x);
        writeF32(addGuestOffset(elem, 0x1a98u), w0x);
    }
    if (w0y < w1y) {
        writeF32(addGuestOffset(elem, 0x1a90u), w0y);
        writeF32(addGuestOffset(elem, 0x1a9cu), w1y);
    } else {
        writeF32(addGuestOffset(elem, 0x1a90u), w1y);
        writeF32(addGuestOffset(elem, 0x1a9cu), w0y);
    }
    if (w0z < w1z) {
        writeF32(addGuestOffset(elem, 0x1a94u), w0z);
        writeF32(addGuestOffset(elem, 0x1aa0u), w1z);
    } else {
        writeF32(addGuestOffset(elem, 0x1a94u), w1z);
        writeF32(addGuestOffset(elem, 0x1aa0u), w0z);
    }

    botw::GuestLocal<std::array<u8, 12>> diffLocal;
    writeF32(addGuestOffset(diffLocal.ptr()->data(), 0x00u),
             readF32(addGuestOffsetConst(cornerLocal1.ptr()->data(), 0x00u)) -
                 readF32(addGuestOffsetConst(cornerLocal0.ptr()->data(), 0x00u)));
    writeF32(addGuestOffset(diffLocal.ptr()->data(), 0x04u),
             readF32(addGuestOffsetConst(cornerLocal1.ptr()->data(), 0x04u)) -
                 readF32(addGuestOffsetConst(cornerLocal0.ptr()->data(), 0x04u)));
    writeF32(addGuestOffset(diffLocal.ptr()->data(), 0x08u),
             readF32(addGuestOffsetConst(cornerLocal1.ptr()->data(), 0x08u)) -
                 readF32(addGuestOffsetConst(cornerLocal0.ptr()->data(), 0x08u)));
    const f32 diagLen = callF32(kFnVec3Length, diffLocal.ptr()->data());
    writeF32(addGuestOffset(elem, 0x1ab8u), diagLen * halfF);

    writeF32(addGuestOffset(elem, 0x1aacu), (w0x + w1x) * halfF);
    writeF32(addGuestOffset(elem, 0x1ab0u), (w0y + w1y) * halfF);
    writeF32(addGuestOffset(elem, 0x1ab4u), (w0z + w1z) * halfF);

    for (u32 off = 0x408u; off != 0x5e8u; off += 0xa0u) {
        callVoid(kFnInvalidateTexCache, addGuestOffset(subElem, off));
    }

    writeU8(addGuestOffset(elem, 0x1a75u),
            static_cast<u8>(readU8(addGuestOffsetConst(elem, 0x1a75u)) | 2u));
    callVoid(kFnDtorTexReader, reader, 2u);
#else
    (void)self;
    (void)viewIdx;
#endif
}

void updateEnvTransition_038c28e4(u8* self, const u8* targetPos) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038c5c20p2;

    if ((readU32(addGuestOffsetConst(self, 0x348u)) & 1u) == 0u ||
        readU32(addGuestOffsetConst(readPtr(addGuestOffsetConst(self, 0x08u)), 0x1bcu)) < 2u) {
        writeU32(addGuestOffset(self, 0x348u),
                 readU32(addGuestOffsetConst(self, 0x348u)) & 0xfffffffdu);
        return;
    }

    const s8 counter = readS8(addGuestOffsetConst(self, 0x1aeu));
    if (counter < 1) {
        if (counter < 0) {
            callVoid(kFnSwitchEnvFlipState, self, 0u);
            writeS8(addGuestOffset(self, 0x1aeu),
                    static_cast<s8>(-readS8(addGuestOffsetConst(self, 0x1aeu))));
        }
    } else {
        const s8 dec = static_cast<s8>(counter - 1);
        writeS8(addGuestOffset(self, 0x1aeu), dec);
        if (dec == 0) {
            const u32 bit3 = ((readU32(addGuestOffsetConst(self, 0x348u)) >> 3u) & 1u) ^ 1u;
            callVoid(kFnSwitchEnvFlipState, self, bit3);
        }
    }

    const u32 stateFlags = readU32(addGuestOffsetConst(self, 0x348u));
    copyRawU32(addGuestOffset(self, 0x194u), addGuestOffsetConst(targetPos, 0x00u));
    copyRawU32(addGuestOffset(self, 0x198u), addGuestOffsetConst(targetPos, 0x04u));
    copyRawU32(addGuestOffset(self, 0x19cu), addGuestOffsetConst(targetPos, 0x08u));

    if (((stateFlags >> 1u) & 1u) == 1u && ((stateFlags >> 2u) & 1u) == 0u) {
        if ((stateFlags & 0x48u) != 0u) {
            callVoid(kFnStepFlipBufferTimer, self);
        }
    } else {
        u8* const envObj0 = readPtr(addGuestOffsetConst(self, 0x08u));
        u32 node0 = callU32(kFnGetListNodeAt, addGuestOffset(envObj0, 0x1b4u), 0u);
        if (node0 != 0u) {
            node0 -= readU32(addGuestOffsetConst(envObj0, 0x1c0u));
        }

        u8* const envObj1 = readPtr(addGuestOffsetConst(self, 0x08u));
        u32 node1 = callU32(kFnGetListNodeAt, addGuestOffset(envObj1, 0x1b4u), 1u);
        if (node1 != 0u) {
            node1 -= readU32(addGuestOffsetConst(envObj1, 0x1c0u));
        }

        callVoid(kFnResetQueue, readPtr(addGuestOffsetConst(self, 0x08u)));
        callVoid(kFnSetQueueNodeWeight, readPtr(addGuestOffsetConst(self, 0x08u)), node0, 0u);
        callVoid(kFnSetQueueNodeWeight, readPtr(addGuestOffsetConst(self, 0x08u)), node1, 0u);
        callVoid(kFnSetQueueNodePos, readPtr(addGuestOffsetConst(self, 0x08u)), node0,
                 addGuestOffset(self, 0x194u));
        callVoid(kFnSetQueueNodePos, readPtr(addGuestOffsetConst(self, 0x08u)), node1,
                 addGuestOffset(self, 0x194u));
        callVoid(kFnAppendQueueNode, readPtr(addGuestOffsetConst(self, 0x08u)), node0);
        callVoid(kFnAppendQueueNode, readPtr(addGuestOffsetConst(self, 0x08u)), node1);

        writeU32(addGuestOffset(self, 0x348u),
                 (readU32(addGuestOffsetConst(self, 0x348u)) & 0xfffffffbu) | 2u);
        copyRawU32(addGuestOffset(self, 0x18cu), guestPtr(kEnvBlendInitAddr));
        writeU32(addGuestOffset(self, 0x1acu),
                 readU32(addGuestOffsetConst(self, 0x1acu)) & 0xffffff7fu);
    }

    copyLeQuad(addGuestOffset(self, 0x26cu), addGuestOffset(self, 0x250u),
               addGuestOffset(self, 0x258u));
    copyLeQuad(addGuestOffset(self, 0x338u), addGuestOffset(self, 0x31cu),
               addGuestOffset(self, 0x324u));

    u8* const envObj2 = readPtr(addGuestOffsetConst(self, 0x08u));
    const u32 activeIdx = (readU32(addGuestOffsetConst(self, 0x1acu)) >> 7u) & 1u;
    u32 activeNode = callU32(kFnGetListNodeAt, addGuestOffset(envObj2, 0x1b4u), activeIdx);
    if (activeNode != 0u) {
        activeNode -= readU32(addGuestOffsetConst(envObj2, 0x1c0u));
    }
    const u8* const nodePos =
        callPtr(kFnGetQueueNodePos, readPtr(addGuestOffsetConst(self, 0x08u)), activeNode);

    const f32 blendT = readF32(addGuestOffsetConst(self, 0x18cu));
    const f32 maxBlend = readGuestF32(kEnvBlendMaxAddr);
    if (blendT < maxBlend) {
        const f32 curX = readF32(addGuestOffsetConst(self, 0x1a0u));
        const f32 curY = readF32(addGuestOffsetConst(self, 0x1a4u));
        const f32 curZ = readF32(addGuestOffsetConst(self, 0x1a8u));
        const f32 dstX = readF32(addGuestOffsetConst(nodePos, 0x00u));
        const f32 dstY = readF32(addGuestOffsetConst(nodePos, 0x04u));
        const f32 dstZ = readF32(addGuestOffsetConst(nodePos, 0x08u));
        writeF32(addGuestOffset(self, 0x1a0u), curX + ((dstX - curX) * blendT));
        writeF32(addGuestOffset(self, 0x1a4u), curY + ((dstY - curY) * blendT));
        writeF32(addGuestOffset(self, 0x1a8u), curZ + ((dstZ - curZ) * blendT));
    } else {
        copyRawU32(addGuestOffset(self, 0x1a0u), addGuestOffsetConst(self, 0x194u));
        copyRawU32(addGuestOffset(self, 0x1a4u), addGuestOffsetConst(self, 0x198u));
        copyRawU32(addGuestOffset(self, 0x1a8u), addGuestOffsetConst(self, 0x19cu));
    }
#else
    (void)self;
    (void)targetPos;
#endif
}

void initLumaReduction_038b4280(u8* self, s32 count, u8* shaderArchive, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038c5c20p2;

    if (count > 0) {
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(kFnGetCurrentHeap, readGuestPtr(kDefaultHeapHolderAddr));
        }
        u8* const buf = vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(count) * 0x6f0u, 4u);
        if (buf != nullptr) {
            const u32 vecZero = readGuestU32(kDefaultVecZeroAddr);
            const u32 vecOne = readGuestU32(kDefaultVecOneAddr);
            for (s32 idx = 0; idx < count; ++idx) {
                u8* const elem = addGuestOffset(buf, static_cast<u32>(idx) * 0x6f0u);
                if (elem != nullptr) {
                    callVoid(kFnCtorUniformHolder, elem);
                    callVoid(kFnCtorRenderTarget, addGuestOffset(elem, 0x2cu));
                    callVoid(kFnCtorTexSlot, addGuestOffset(elem, 0x6cu));
                    callVoid(kFnCtorSampler, addGuestOffset(elem, 0x1c4u));
                    callVoid(kFnCtorSampler, addGuestOffset(elem, 0x340u));
                    callVoid(kFnCtorSampler, addGuestOffset(elem, 0x4bcu));
                    callVoid(kFnCtorTexData, addGuestOffset(elem, 0x638u));
                    u8* colorVec = addGuestOffset(elem, 0x6d8u);
                    if (colorVec == nullptr) {
                        colorVec = callPtr(kFnAllocDefault, 0x10u);
                    }
                    if (colorVec != nullptr) {
                        writeU32(addGuestOffset(colorVec, 0x04u), vecZero);
                        writeU32(addGuestOffset(colorVec, 0x08u), vecZero);
                        writeU32(addGuestOffset(colorVec, 0x00u), vecZero);
                        writeU32(addGuestOffset(colorVec, 0x0cu), vecOne);
                    }
                }
            }
            writeS32(addGuestOffset(self, 0x194u), count);
            writePtr(addGuestOffset(self, 0x198u), buf);
        }
    }

    const u32 baseAddr = readU32(addGuestOffsetConst(self, 0x198u));
    const u32 endAddr = baseAddr + (readU32(addGuestOffsetConst(self, 0x194u)) * 0x6f0u);
    const u32 defaultScalar = readGuestU32(kLumaDefaultScalarAddr);

    constexpr std::array<u32, 24> kMemberTypes = {{
        6u, 6u, 3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u,
        3u, 3u, 3u, 3u, 3u, 3u, 6u, 3u, 3u, 3u, 3u, 3u,
    }};

    botw::GuestLocal<std::array<u8, 12>> chunkHdrLocal;
    for (u32 curAddr = baseAddr; curAddr != endAddr; curAddr += 0x6f0u) {
        u8* const elem = guestPtr(curAddr);
        if (((curAddr - baseAddr) / 0x6f0u) == 0u) {
            callVoid(kFnAllocUniformTable, elem, 24u, heap);
            for (u32 mType : kMemberTypes) {
                callVoid(kFnAddUniformMember, elem, mType, 1u, 0u, 1u);
            }
        } else {
            callVoid(kFnShareUniformTable, elem, readPtr(addGuestOffsetConst(self, 0x198u)));
        }

        callVoid(kFnAllocUniformMem, elem, heap, 2u, 1u);
        writePtr(addGuestOffset(elem, 0x48u), addGuestOffset(elem, 0x6cu));
        callVoid(kFnInitTexHeader, addGuestOffset(elem, 0x638u), 1u, 0x1au, 0x0cu, 1u, 1u, 1u, 0u,
                 0u, 1u);

        const u32 texBytes = readU32(addGuestOffsetConst(elem, 0x670u));
        const u32 texAlign = readU32(addGuestOffsetConst(elem, 0x688u));
        u8* const chunkObj = callPtr(kFnAllocAligned, 0x1cu, heap, 4u);
        if (chunkObj != nullptr) {
            callVoid(kFnInitChunkBase, chunkObj);
            writeU32(addGuestOffset(chunkObj, 0x18u), kLumaChunkVtblAddr);
        }
        callVoid(kFnAllocChunkMem, chunkObj, texBytes, heap, texAlign, 4u);
        callVoid(kFnInitChunkHeader, chunkHdrLocal.ptr()->data(), chunkObj, 0u);
        callVoid(kFnAttachTexMem, addGuestOffset(elem, 0x638u), chunkHdrLocal.ptr()->data(), 0u);

        copyRawU32(addGuestOffset(elem, 0x6d8u), guestPtr(kLumaDefaultColorAddr + 0x00u));
        copyRawU32(addGuestOffset(elem, 0x6dcu), guestPtr(kLumaDefaultColorAddr + 0x04u));
        copyRawU32(addGuestOffset(elem, 0x6e0u), guestPtr(kLumaDefaultColorAddr + 0x08u));
        copyRawU32(addGuestOffset(elem, 0x6e4u), guestPtr(kLumaDefaultColorAddr + 0x0cu));
        writeU32(addGuestOffset(elem, 0x6e8u), defaultScalar);
        writeU32(addGuestOffset(elem, 0x6ecu), defaultScalar);
    }

    botw::GuestLocal<SafeStringLocal> nameLocal{};
    nameLocal->cstrAddr = kLumaShaderNameAddr;
    nameLocal->vtblAddr = kSafeStringVtblAddr;
    const s32 shaderIdx = callS32(kFnFindShaderIdx, shaderArchive, nameLocal.ptr());
    if (shaderIdx < 0 ||
        static_cast<u32>(shaderIdx) >= readU32(addGuestOffsetConst(shaderArchive, 0x1cu))) {
        writeU32(addGuestOffset(self, 0x19cu), 0u);
    } else {
        writePtr(addGuestOffset(self, 0x19cu),
                 addGuestOffset(readPtr(addGuestOffsetConst(shaderArchive, 0x20u)),
                                static_cast<u32>(shaderIdx) * 0xacu));
    }

    nameLocal->cstrAddr = kLumaGroupNameAddr;
    nameLocal->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnInitPassGroup, addGuestOffset(self, 0x1a0u), count, nameLocal.ptr(), heap);
#else
    (void)self;
    (void)count;
    (void)shaderArchive;
    (void)heap;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x038bfeb0, &ksys::drawBloomBlurPass_038bfeb0);
BOTW_EXPORT(0x038b4d70, &ksys::drawLumaReductionPass_038b4d70);
BOTW_EXPORT(0x038b12d0, &ksys::updateFlareQueryResult_038b12d0);
BOTW_EXPORT(0x038c28e4, &ksys::updateEnvTransition_038c28e4);
BOTW_EXPORT(0x038b4280, &ksys::initLumaReduction_038b4280);
