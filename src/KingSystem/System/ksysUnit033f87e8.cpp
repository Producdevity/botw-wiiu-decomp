#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_033f87e8 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;

constexpr u32 kZeroFloatAddr = 0x102bebe8u;
constexpr u32 kRangeScaleFloatAddr = 0x102bebecu;
constexpr u32 kOneFloatAddr = 0x102bebf4u;
constexpr u32 kHalfFloatAddr = 0x102bec00u;
constexpr u32 kThreeFloatAddr = 0x102bec04u;
constexpr u32 kAtmoConstCAddr = 0x102bec0cu;
constexpr u32 kMetaEmptyAAddr = 0x102bec18u;
constexpr u32 kMetaEmptyBAddr = 0x102bec1bu;
constexpr u32 kChunkMemVtblAddr = 0x102becdcu;

constexpr u32 kShaderTableAddr = 0x102bf050u;
constexpr u32 kInitVec3XAddr = 0x102bf100u;
constexpr u32 kInitVec3YAddr = 0x102bf104u;
constexpr u32 kInitVec3ZAddr = 0x102bf108u;
constexpr u32 kParamDefault6bcAddr = 0x102bf10cu;
constexpr u32 kParamDefault6d8Addr = 0x102bf110u;
constexpr u32 kParamDefault6e8Addr = 0x102bf114u;
constexpr u32 kParamDefault6f8Addr = 0x102bf118u;
constexpr u32 kParamDefault75cAddr = 0x102bf11cu;
constexpr u32 kParamDefault730Addr = 0x102bf120u;
constexpr u32 kParamDefault73cAddr = 0x102bf124u;
constexpr u32 kParamDefault770Addr = 0x102bf128u;
constexpr u32 kParamDefault780Addr = 0x102bf12cu;
constexpr u32 kParamDefault7a0Addr = 0x102bf130u;
constexpr u32 kParamDefault82cAddr = 0x102bf134u;

constexpr u32 kParamObjNameAddr = 0x102bf140u;
constexpr u32 kParamIONameAddr = 0x102bf154u;
constexpr u32 kAtmoDivScaleAddr = 0x102bf7b8u;
constexpr u32 kAtmoVtbl18cAddr = 0x102bfb20u;
constexpr u32 kAtmoVtbl20Addr = 0x102bfb30u;

constexpr u32 kDrawMgrGlobalAddr = 0x1047ebc0u;
constexpr u32 kCtxMgrGlobalAddr = 0x1047ec50u;
constexpr u32 kDefaultColor4Addr = 0x1054a51cu;
constexpr u32 kDefaultDirVec3Addr = 0x105530a8u;

constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnAllocAligned = 0x0308e5a0u;
constexpr u32 kFnInitRenderState = 0x030c0928u;
constexpr u32 kFnApplyRenderState = 0x030c0a80u;
constexpr u32 kFnComputeAtmoVec = 0x033f099cu;
constexpr u32 kFnConstructSevenParams = 0x033f0b00u;
constexpr u32 kFnCtorParamBlock = 0x033f0f3cu;
constexpr u32 kFnNormalizeDirParam = 0x033f12f8u;
constexpr u32 kFnBuildSizeVec = 0x033f39a0u;
constexpr u32 kFnBuildScalarVec = 0x033f3a24u;
constexpr u32 kFnBeginAtmoPass = 0x033f3a7cu;
constexpr u32 kFnEndAtmoPass = 0x033f3cc4u;
constexpr u32 kFnApproxLog = 0x033f5a2cu;
constexpr u32 kFnDtorSafeString = 0x033f8824u;
constexpr u32 kFnCtorSafeString = 0x033f8c14u;
constexpr u32 kFnSetFlagBit = 0x033f8c64u;
constexpr u32 kFnInitParamBool = 0x033f8d5cu;
constexpr u32 kFnInitParamF32Meta = 0x033f8df0u;
constexpr u32 kFnInitParamF32 = 0x033f8e54u;
constexpr u32 kFnInitParamColor = 0x033f8efcu;
constexpr u32 kFnFlushRange = 0x03a4d724u;
constexpr u32 kFnInitChunkHeader = 0x03a4d844u;
constexpr u32 kFnInitChunkBase = 0x03a4d9f4u;
constexpr u32 kFnAllocChunkMem = 0x03a4db98u;
constexpr u32 kFnUploadUniform = 0x03a788f8u;
constexpr u32 kFnActivateShader = 0x03a7ad10u;
constexpr u32 kFnAllocShaderUniforms = 0x03a7b08cu;
constexpr u32 kFnSetShaderUniformName = 0x03a7b260u;
constexpr u32 kFnAllocShaderSamplers = 0x03a7b300u;
constexpr u32 kFnSetShaderSamplerName = 0x03a7b4d4u;
constexpr u32 kFnFindShaderIdx = 0x03a7dc28u;
constexpr u32 kFnCtorTexData = 0x03a7e38cu;
constexpr u32 kFnGetTexMinHeight = 0x03a7e470u;
constexpr u32 kFnInitTexHeader = 0x03a7e618u;
constexpr u32 kFnAttachTexMem = 0x03a7e6f8u;
constexpr u32 kFnBindTextureObj = 0x03a82dc8u;
constexpr u32 kFnCtorSampler = 0x03a82f34u;
constexpr u32 kFnBindSampler = 0x03a833ecu;
constexpr u32 kFnApplyCtxState = 0x03a84740u;
constexpr u32 kFnInitParamNode = 0x03acfdfcu;
constexpr u32 kFnCtorParamIO = 0x03ad3140u;
constexpr u32 kFnAddParamObj = 0x03ad425cu;
constexpr u32 kFnInvertMtx34 = 0x03c6ff74u;
constexpr u32 kFnDrawIndexed = 0x040045f0u;
constexpr u32 kFnZeroMemory = 0x04211384u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

struct NamedIndex {
    u32 index;
    u32 nameAddr;
};

struct ParamNodeInitDesc {
    u32 fieldOffset;
    u32 nameAddr;
    u32 labelAddr;
    u32 metaAddr;
    u32 valOffset;
    u32 valAddr;
    bool isConstU32;
    u32 constU32;
};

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

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline void copyRawWords(u8* dst, const u8* src, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        copyRawU32(addGuestOffset(dst, idx * 4u), addGuestOffsetConst(src, idx * 4u));
    }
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

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline void uploadUniformSlot(const u8* shader, u32 slotIdx, u8* drawCtx, const u8* data) {
    u8* const loc = getBufferElem(addGuestOffsetConst(shader, 0x30u), slotIdx, 0x0cu);
    if (readS32(loc) != -1) {
        callVoid(kFnUploadUniform, loc, drawCtx, 4u, data);
    }
}

inline void bindSamplerSlot(u8* sampler, u8* drawCtx, const u8* shader, u32 slotIdx) {
    u8* const loc = getBufferElem(addGuestOffsetConst(shader, 0x48u), slotIdx, 0x0cu);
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

inline void allocAndBindTex(u8* samplerObj, u8* heap, u32 texType, u32 width, u32 height,
                            u32 depth) {
    botw::GuestLocal<std::array<u8, 160>> texDataLocal;
    botw::GuestLocal<std::array<u8, 12>> chunkHdrLocal;
    botw::GuestLocal<std::array<u8, 12>> flushRangeLocal;

    u8* const texData = texDataLocal.ptr()->data();
    callVoid(kFnCtorTexData, texData);
    callVoid(kFnInitTexHeader, texData, texType, 0x2bu, width, height, depth, 1u, 0u, 0u, 1u);

    const u32 texBytes = readU32(addGuestOffsetConst(texData, 0x38u));
    const u32 texAlign = readU32(addGuestOffsetConst(texData, 0x50u));
    u8* const chunkObj = callPtr(kFnAllocAligned, 0x1cu, heap, 4u);
    if (chunkObj != nullptr) {
        callVoid(kFnInitChunkBase, chunkObj);
        writeU32(addGuestOffset(chunkObj, 0x18u), kChunkMemVtblAddr);
    }
    callVoid(kFnAllocChunkMem, chunkObj, texBytes, heap, texAlign, 8u);
    callVoid(kFnInitChunkHeader, chunkHdrLocal.ptr()->data(), chunkObj, 0u);
    callVoid(kFnAttachTexMem, texData, chunkHdrLocal.ptr()->data(), 0u);

    copyRawWords(flushRangeLocal.ptr()->data(), texData, 3u);
    callVoid(kFnFlushRange, flushRangeLocal.ptr()->data(),
             readU32(addGuestOffsetConst(texData, 0x38u)));
    callVoid(kFnBindTextureObj, samplerObj, texData);
}

inline void initParamNodeWithStrings(u8* paramObj, u8* parentObj, u32 nameAddr, u32 labelAddr,
                                     u32 metaAddr) {
    botw::GuestLocal<SafeStringLocal> nameStr{};
    botw::GuestLocal<SafeStringLocal> labelStr{};
    botw::GuestLocal<SafeStringLocal> metaStr{};
    nameStr->cstrAddr = nameAddr;
    nameStr->vtblAddr = kSafeStringVtblAddr;
    labelStr->cstrAddr = labelAddr;
    labelStr->vtblAddr = kSafeStringVtblAddr;
    metaStr->cstrAddr = metaAddr;
    metaStr->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnInitParamNode, paramObj, nameStr.ptr(), labelStr.ptr(), metaStr.ptr(), parentObj);
}

inline void registerNamedItems(u8* shader, u32 fnAddr, const NamedIndex* items, u32 count) {
    botw::GuestLocal<SafeStringLocal> nameStr{};
    for (u32 idx = 0u; idx < count; ++idx) {
        nameStr->cstrAddr = items[idx].nameAddr;
        nameStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(fnAddr, shader, items[idx].index, nameStr.ptr());
    }
}

} // namespace detail_033f87e8
#endif

namespace ksys {

void drawAtmosphereTables_033f5a98(u8* self, u8* drawCtx, u32 viewIdx, const u8* mat4, f32 nearVal,
                                   f32 farVal) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033f87e8;

    const u32 flags = readU32(addGuestOffsetConst(self, 0x88cu));
    if ((flags & 1u) != 1u || ((flags >> 2u) & 1u) != 1u) {
        return;
    }

    u8* const slot = getBufferElem(addGuestOffsetConst(self, 0x66cu), viewIdx, 0xd6cu);
    if (readU8(slot) == 0u) {
        return;
    }
    if (((flags >> 16u) & 1u) != 0u || (flags & 0x60u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 160>> renderStateLocal;
    u8* const renderState = renderStateLocal.ptr()->data();
    callVoid(kFnInitRenderState, renderState);
    writeU32(addGuestOffset(renderState, 0x10u),
             readU32(addGuestOffsetConst(renderState, 0x10u)) & 0xfffffff7u);
    writeU32(addGuestOffset(renderState, 0x18u),
             readU32(addGuestOffsetConst(renderState, 0x18u)) & 0xfffffeffu);
    writeU32(addGuestOffset(renderState, 0x04u),
             readU32(addGuestOffsetConst(renderState, 0x04u)) & 0xfffffff9u);
    callVoid(kFnApplyRenderState, renderState, drawCtx);

    s32 texW = readS32(addGuestOffsetConst(slot, 0xc8u));
    if (texW < 1) {
        texW = 1;
    }
    const s32 minH = callS32(kFnGetTexMinHeight, addGuestOffset(slot, 0xacu));
    s32 texH = readS32(addGuestOffsetConst(slot, 0xccu));
    if (texH < minH) {
        texH = minH;
    }

    botw::GuestLocal<std::array<u8, 16>> tmpVecLocal;
    botw::GuestLocal<std::array<u8, 16>> vec1Local;
    botw::GuestLocal<std::array<u8, 16>> vec2Local;
    botw::GuestLocal<std::array<u8, 16>> vec3Local;
    botw::GuestLocal<std::array<u8, 16>> vec4Local;
    botw::GuestLocal<std::array<u8, 16>> vec5Local;
    botw::GuestLocal<std::array<u8, 16>> vec6Local;
    botw::GuestLocal<std::array<u8, 16>> vec7Local;
    botw::GuestLocal<std::array<u8, 8>> sizePairLocal;

    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), addGuestOffset(self, 0x198u));

    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), addGuestOffset(self, 0x1a0u));
    copyRawWords(vec1Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    writeS32(addGuestOffset(sizePairLocal.ptr()->data(), 0x00u), texW);
    writeS32(addGuestOffset(sizePairLocal.ptr()->data(), 0x04u), texH);
    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), sizePairLocal.ptr()->data());
    copyRawWords(vec2Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildSizeVec, tmpVecLocal.ptr()->data(), addGuestOffset(self, 0x1c0u));
    copyRawWords(vec3Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1a8u))));
    copyRawWords(vec4Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1acu))));
    copyRawWords(vec5Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1b0u))));
    copyRawWords(vec6Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    callVoid(kFnBuildScalarVec, tmpVecLocal.ptr()->data(),
             static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1b4u))));
    copyRawWords(vec7Local.ptr()->data(), tmpVecLocal.ptr()->data(), 4u);

    const f32 halfConst = readGuestF32(kHalfFloatAddr);
    const f32 oneConst = readGuestF32(kOneFloatAddr);
    const f32 b0Float = static_cast<f32>(readU32(addGuestOffsetConst(self, 0x1b0u)));
    writeF32(addGuestOffset(vec6Local.ptr()->data(), 0x0cu),
             oneConst / std::fmaf(b0Float, halfConst, -oneConst));

    botw::GuestLocal<std::array<u8, 48>> invMatLocal;
    callVoid(kFnInvertMtx34, mat4, invMatLocal.ptr()->data());
    const f32 matVal = readF32(addGuestOffsetConst(invMatLocal.ptr()->data(), 0x1cu));
    const f32 atmoC = readGuestF32(kAtmoConstCAddr);
    const f32 atmoScale = (matVal / readGuestF32(kParamDefault770Addr)) + atmoC;
    writeF32(addGuestOffset(slot, 0xd64u), atmoScale);
    const f32 altRatio = matVal / readGuestF32(kAtmoDivScaleAddr);
    const f32 logVal = callF32(kFnApproxLog, atmoC / atmoScale);
    writeF32(addGuestOffset(slot, 0xd68u), negF32Bits(logVal));

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(slot, 0xacu), 0u, 0u, 0u, 7u);

    u8* const shaderEntry6 = readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 6u, 4u));
    u8* const prog6 = readPtr(shaderEntry6);
    const u32 curFlags = readU32(addGuestOffsetConst(self, 0x88cu));
    const u32 var1 = static_cast<u32>(readU16(addGuestOffsetConst(
                         getBufferElem(addGuestOffsetConst(prog6, 0x14u), 1u, 0x1cu), 0x18u))) *
                     ((curFlags >> 19u) & 1u);
    const u32 var2 = static_cast<u32>(readU16(addGuestOffsetConst(
                         getBufferElem(addGuestOffsetConst(prog6, 0x14u), 2u, 0x1cu), 0x18u))) *
                     ((curFlags >> 24u) & 1u);
    const s32 varIdx = static_cast<s32>(var1 + var2);
    u8* shader6 = nullptr;
    if (varIdx <= 0) {
        shader6 = readPtr(addGuestOffsetConst(prog6, 0x08u));
    } else {
        shader6 =
            getBufferElem(addGuestOffsetConst(prog6, 0x0cu), static_cast<u32>(varIdx - 1), 0xacu);
    }

    callVoid(kFnActivateShader, shader6, drawCtx, 1u);
    uploadUniformSlot(shader6, 1u, drawCtx, vec2Local.ptr()->data());
    uploadUniformSlot(shader6, 2u, drawCtx, vec3Local.ptr()->data());
    uploadUniformSlot(shader6, 0u, drawCtx, vec1Local.ptr()->data());
    uploadUniformSlot(shader6, 3u, drawCtx, vec4Local.ptr()->data());
    uploadUniformSlot(shader6, 4u, drawCtx, vec5Local.ptr()->data());
    uploadUniformSlot(shader6, 5u, drawCtx, vec6Local.ptr()->data());
    uploadUniformSlot(shader6, 6u, drawCtx, vec7Local.ptr()->data());
    bindSamplerSlot(addGuestOffset(self, 0x374u), drawCtx, shader6, 4u);

    const f32 negDirX = negF32Bits(readF32(addGuestOffsetConst(self, 0x72cu)));
    const f32 negDirY = negF32Bits(readF32(addGuestOffsetConst(self, 0x730u)));
    const f32 negDirZ = negF32Bits(readF32(addGuestOffsetConst(self, 0x734u)));
    const f32 dirLenSq =
        std::fmaf(negDirZ, negDirZ, std::fmaf(negDirX, negDirX, negDirY * negDirY));
    f32 normDirY = 0.0f;
    if (dirLenSq > readGuestF32(kZeroFloatAddr)) {
        const f32 inv = invSqrt(dirLenSq, readGuestF32(kThreeFloatAddr), halfConst);
        normDirY = negDirY * inv;
    }

    botw::GuestLocal<std::array<u8, 12>> scaledColorLocal;
    const f32 colorScale = readF32(addGuestOffsetConst(self, 0x758u));
    writeF32(addGuestOffset(scaledColorLocal.ptr()->data(), 0x00u),
             readF32(addGuestOffsetConst(self, 0x74cu)) * colorScale);
    writeF32(addGuestOffset(scaledColorLocal.ptr()->data(), 0x04u),
             readF32(addGuestOffsetConst(self, 0x750u)) * colorScale);
    writeF32(addGuestOffset(scaledColorLocal.ptr()->data(), 0x08u),
             readF32(addGuestOffsetConst(self, 0x754u)) * colorScale);

    botw::GuestLocal<std::array<u8, 4>> scalarLocal;
    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(self, 0x708u)));
    uploadUniformSlot(shader6, 9u, drawCtx, scalarLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(self, 0x728u)));
    uploadUniformSlot(shader6, 10u, drawCtx, scalarLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(self, 0x718u)));
    uploadUniformSlot(shader6, 11u, drawCtx, scalarLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), normDirY);
    uploadUniformSlot(shader6, 12u, drawCtx, scalarLocal.ptr()->data());
    uploadUniformSlot(shader6, 13u, drawCtx, scaledColorLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), readF32(addGuestOffsetConst(self, 0x760u)));
    uploadUniformSlot(shader6, 14u, drawCtx, scalarLocal.ptr()->data());

    const u32 slotFlag3A = static_cast<u32>(readU8(addGuestOffsetConst(slot, 0x03u)));
    const f32 param6e8 = readF32(addGuestOffsetConst(self, 0x6e8u));
    uploadUniformSlot(shader6, 7u, drawCtx, addGuestOffset(self, 0x6c0u));
    writeF32(scalarLocal.ptr()->data(), param6e8);
    uploadUniformSlot(shader6, 8u, drawCtx, scalarLocal.ptr()->data());

    botw::GuestLocal<std::array<u8, 16>> atmoVecLocal;
    callVoid(kFnComputeAtmoVec, atmoVecLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader6, 15u, drawCtx, atmoVecLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader6, 17u, drawCtx, scalarLocal.ptr()->data());
    writeU32(scalarLocal.ptr()->data(), slotFlag3A);
    uploadUniformSlot(shader6, 18u, drawCtx, scalarLocal.ptr()->data());

    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);
    drawFullscreenQuad();
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    if (((readU32(addGuestOffsetConst(self, 0x88cu)) >> 18u) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 16>> rangeVecLocal;
    const f32 rangeDiff = farVal - nearVal;
    const f32 rangeInv = oneConst / (rangeDiff * readGuestF32(kRangeScaleFloatAddr));
    writeF32(addGuestOffset(rangeVecLocal.ptr()->data(), 0x00u), nearVal);
    writeF32(addGuestOffset(rangeVecLocal.ptr()->data(), 0x04u), farVal);
    writeF32(addGuestOffset(rangeVecLocal.ptr()->data(), 0x08u), rangeDiff);
    writeF32(addGuestOffset(rangeVecLocal.ptr()->data(), 0x0cu), rangeInv);

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(slot, 0x228u), 0u, 0u, 0u,
             7u);
    u8* const shader7 = readPtr(addGuestOffsetConst(
        readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 7u, 4u))), 0x08u));
    callVoid(kFnActivateShader, shader7, drawCtx, 1u);
    uploadUniformSlot(shader7, 1u, drawCtx, vec2Local.ptr()->data());
    uploadUniformSlot(shader7, 2u, drawCtx, vec3Local.ptr()->data());
    uploadUniformSlot(shader7, 0u, drawCtx, vec1Local.ptr()->data());
    uploadUniformSlot(shader7, 3u, drawCtx, vec4Local.ptr()->data());
    uploadUniformSlot(shader7, 4u, drawCtx, vec5Local.ptr()->data());
    uploadUniformSlot(shader7, 5u, drawCtx, vec6Local.ptr()->data());
    uploadUniformSlot(shader7, 6u, drawCtx, vec7Local.ptr()->data());
    bindSamplerSlot(addGuestOffset(self, 0x4f0u), drawCtx, shader7, 5u);
    bindSamplerSlot(addGuestOffset(self, 0x1f8u), drawCtx, shader7, 6u);

    const u32 slotFlag3B = static_cast<u32>(readU8(addGuestOffsetConst(slot, 0x03u)));
    callVoid(kFnComputeAtmoVec, atmoVecLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader7, 15u, drawCtx, atmoVecLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader7, 17u, drawCtx, scalarLocal.ptr()->data());
    writeU32(scalarLocal.ptr()->data(), slotFlag3B);
    uploadUniformSlot(shader7, 18u, drawCtx, scalarLocal.ptr()->data());

    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);
    drawFullscreenQuad();
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);

    callVoid(kFnBeginAtmoPass, self, drawCtx, viewIdx, addGuestOffset(slot, 0x3a4u), 0u, 0u, 0u,
             7u);
    u8* const shader8 = readPtr(addGuestOffsetConst(
        readPtr(readPtr(getBufferElem(addGuestOffsetConst(self, 0x190u), 8u, 4u))), 0x08u));
    callVoid(kFnActivateShader, shader8, drawCtx, 1u);
    uploadUniformSlot(shader8, 1u, drawCtx, vec2Local.ptr()->data());
    uploadUniformSlot(shader8, 2u, drawCtx, vec3Local.ptr()->data());
    uploadUniformSlot(shader8, 0u, drawCtx, vec1Local.ptr()->data());
    uploadUniformSlot(shader8, 3u, drawCtx, vec4Local.ptr()->data());
    uploadUniformSlot(shader8, 4u, drawCtx, vec5Local.ptr()->data());
    uploadUniformSlot(shader8, 5u, drawCtx, vec6Local.ptr()->data());
    uploadUniformSlot(shader8, 6u, drawCtx, vec7Local.ptr()->data());
    bindSamplerSlot(addGuestOffset(self, 0x1f8u), drawCtx, shader8, 6u);
    uploadUniformSlot(shader8, 16u, drawCtx, rangeVecLocal.ptr()->data());

    const u32 slotFlag3C = static_cast<u32>(readU8(addGuestOffsetConst(slot, 0x03u)));
    callVoid(kFnComputeAtmoVec, atmoVecLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader8, 15u, drawCtx, atmoVecLocal.ptr()->data());
    writeF32(scalarLocal.ptr()->data(), altRatio);
    uploadUniformSlot(shader8, 17u, drawCtx, scalarLocal.ptr()->data());
    writeU32(scalarLocal.ptr()->data(), slotFlag3C);
    uploadUniformSlot(shader8, 18u, drawCtx, scalarLocal.ptr()->data());

    callVoid(kFnApplyCtxState, addGuestOffset(readGuestPtr(kCtxMgrGlobalAddr), 0x5b0u), drawCtx);
    drawFullscreenQuad();
    callVoid(kFnEndAtmoPass, self, drawCtx, viewIdx);
#else
    (void)self;
    (void)drawCtx;
    (void)viewIdx;
    (void)mat4;
    (void)nearVal;
    (void)farVal;
#endif
}

u8* constructAtmosphere_033f164c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033f87e8;

    if (self == nullptr) {
        self = callPtr(kFnAllocDefault, 0xc94u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<SafeStringLocal> strLocalA{};
    strLocalA->cstrAddr = kParamIONameAddr;
    strLocalA->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnCtorParamIO, self, strLocalA.ptr(), 0u);
    writeU32(addGuestOffset(self, 0x20u), kAtmoVtbl20Addr);
    writeU32(addGuestOffset(self, 0x18cu), kAtmoVtbl18cAddr);

    u8* buf190 = addGuestOffset(self, 0x190u);
    if (buf190 == nullptr) {
        buf190 = callPtr(kFnAllocDefault, 8u);
    }
    if (buf190 != nullptr) {
        writeU32(addGuestOffset(buf190, 0x04u), 0u);
        writeU32(addGuestOffset(buf190, 0x00u), 0u);
    }

    u8* const cfg198 = addGuestOffset(self, 0x198u);
    callVoid(kFnZeroMemory, cfg198, 0x30u);
    u8* const cfg1c8 = addGuestOffset(self, 0x1c8u);
    callVoid(kFnZeroMemory, cfg1c8, 0x30u);

    callVoid(kFnCtorSampler, addGuestOffset(self, 0x1f8u));
    callVoid(kFnCtorSampler, addGuestOffset(self, 0x374u));
    callVoid(kFnCtorSampler, addGuestOffset(self, 0x4f0u));

    u8* buf66c = addGuestOffset(self, 0x66cu);
    if (buf66c == nullptr) {
        buf66c = callPtr(kFnAllocDefault, 8u);
    }
    if (buf66c != nullptr) {
        writeU32(addGuestOffset(buf66c, 0x04u), 0u);
        writeU32(addGuestOffset(buf66c, 0x00u), 0u);
    }

    copyRawU32(addGuestOffset(self, 0x674u), guestPtr(kDefaultDirVec3Addr + 0x00u));
    copyRawU32(addGuestOffset(self, 0x678u), guestPtr(kDefaultDirVec3Addr + 0x04u));
    copyRawU32(addGuestOffset(self, 0x67cu), guestPtr(kDefaultDirVec3Addr + 0x08u));
    writeU32(addGuestOffset(self, 0x680u), 8u);

    u8* const paramBlock = addGuestOffset(self, 0x684u);
    callVoid(kFnZeroMemory, paramBlock, 0x208u);
    callVoid(kFnCtorParamBlock, paramBlock);

    u8* flagsPtr = addGuestOffset(self, 0x88cu);
    if (flagsPtr == nullptr) {
        flagsPtr = callPtr(kFnAllocDefault, 4u);
    }
    if (flagsPtr != nullptr) {
        writeU32(flagsPtr, 0u);
    }
    writeU32(addGuestOffset(self, 0xc90u), 0u);

    strLocalA->cstrAddr = kParamObjNameAddr;
    strLocalA->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnAddParamObj, self, paramBlock, strLocalA.ptr());

    for (u32 off = 0u; off < 0x30u; off += 4u) {
        writeU32(addGuestOffset(cfg198, off), 0u);
    }
    for (u32 off = 0u; off < 0x30u; off += 4u) {
        writeU32(addGuestOffset(cfg1c8, off), 0u);
    }

    const u32 oneBits = readGuestU32(kOneFloatAddr);
    const u32 zeroBits = readGuestU32(kZeroFloatAddr);
    botw::GuestLocal<std::array<u8, 12>> normDirLocal;
    callVoid(kFnNormalizeDirParam, normDirLocal.ptr()->data(), addGuestOffset(self, 0x674u));
    copyRawWords(addGuestOffset(self, 0x6c0u), normDirLocal.ptr()->data(), 3u);

    constexpr std::array<ParamNodeInitDesc, 8> kFirstGroup = {{
        {0x6a0u, 0x102bf138u, 0x102bf150u, kMetaEmptyAAddr, 0x6acu, 0u, true, 2u},
        {0x6b0u, 0x102bf224u, 0x102bf41cu, 0x102bf2ecu, 0x6bcu, kParamDefault6bcAddr, false, 0u},
        {0x6ccu, 0x102bf42cu, 0x102bf41cu, 0x102bf15cu, 0x6d8u, kParamDefault6d8Addr, false, 0u},
        {0x6dcu, 0x102bf240u, 0x102bf444u, 0x102bf464u, 0x6e8u, kParamDefault6e8Addr, false, 0u},
        {0x6ecu, 0x102bf25cu, 0x102bf174u, 0x102bf184u, 0x6f8u, kParamDefault6f8Addr, false, 0u},
        {0x6fcu, 0x102bf480u, 0x102bf49cu, 0x102bf4dcu, 0x708u, kOneFloatAddr, false, 0u},
        {0x70cu, 0x102bf4f4u, 0x102bf174u, 0x102bf184u, 0x718u, kParamDefault6f8Addr, false, 0u},
        {0x71cu, 0x102bf304u, 0x102bf49cu, 0x102bf4dcu, 0x728u, kOneFloatAddr, false, 0u},
    }};
    for (const auto& desc : kFirstGroup) {
        initParamNodeWithStrings(addGuestOffset(self, desc.fieldOffset), paramBlock, desc.nameAddr,
                                 desc.labelAddr, desc.metaAddr);
        if (desc.isConstU32) {
            writeU32(addGuestOffset(self, desc.valOffset), desc.constU32);
        } else {
            copyRawU32(addGuestOffset(self, desc.valOffset), guestPtr(desc.valAddr));
        }
    }

    initParamNodeWithStrings(addGuestOffset(self, 0x740u), paramBlock, 0x102bf31cu, 0x102bf32cu,
                             kMetaEmptyBAddr);
    writeU32(addGuestOffset(self, 0x74cu), oneBits);
    writeU32(addGuestOffset(self, 0x750u), oneBits);
    copyRawU32(addGuestOffset(self, 0x754u), guestPtr(kInitVec3XAddr));
    copyRawU32(addGuestOffset(self, 0x758u), guestPtr(kInitVec3YAddr));
    copyRawU32(addGuestOffset(self, 0x75cu), guestPtr(kParamDefault75cAddr));
    writeU32(addGuestOffset(self, 0x734u), zeroBits);
    copyRawU32(addGuestOffset(self, 0x730u), guestPtr(kParamDefault730Addr));
    writeU32(addGuestOffset(self, 0x72cu), zeroBits);
    writeU32(addGuestOffset(self, 0x738u), zeroBits);
    writeU32(addGuestOffset(self, 0x760u), zeroBits);
    copyRawU32(addGuestOffset(self, 0x73cu), guestPtr(kParamDefault73cAddr));

    constexpr std::array<ParamNodeInitDesc, 10> kSecondGroup = {{
        {0x764u, 0x102bf514u, 0x102bf338u, 0x102bf528u, 0x770u, kParamDefault770Addr, false, 0u},
        {0x774u, 0x102bf1acu, 0x102bf350u, 0x102bf528u, 0x780u, kParamDefault780Addr, false, 0u},
        {0x784u, 0x102bf278u, 0x102bf1bcu, 0x102bf368u, 0x790u, kOneFloatAddr, false, 0u},
        {0x794u, 0x102bf380u, 0x102bf548u, 0x102bf394u, 0x7a0u, kParamDefault7a0Addr, false, 0u},
        {0x7a4u, 0x102bf55cu, 0x102bf28cu, 0x102bf394u, 0x7b0u, kOneFloatAddr, false, 0u},
        {0x7b4u, 0x102bf570u, 0x102bf338u, 0x102bf528u, 0x7c0u, kParamDefault770Addr, false, 0u},
        {0x7c4u, 0x102bf3acu, 0x102bf350u, 0x102bf528u, 0x7d0u, kParamDefault780Addr, false, 0u},
        {0x7d4u, 0x102bf2a8u, 0x102bf580u, 0x102bf394u, 0x7e0u, kOneFloatAddr, false, 0u},
        {0x7e4u, 0x102bf2bcu, 0x102bf3bcu, 0x102bf394u, 0x7f0u, kHalfFloatAddr, false, 0u},
        {0x7f4u, 0x102bf5a8u, 0x102bf5c8u, 0x102bf184u, 0x800u, kHalfFloatAddr, false, 0u},
    }};
    for (const auto& desc : kSecondGroup) {
        initParamNodeWithStrings(addGuestOffset(self, desc.fieldOffset), paramBlock, desc.nameAddr,
                                 desc.labelAddr, desc.metaAddr);
        copyRawU32(addGuestOffset(self, desc.valOffset), guestPtr(desc.valAddr));
    }

    initParamNodeWithStrings(addGuestOffset(self, 0x804u), paramBlock, 0x102bf1ccu, 0x102bf144u,
                             kMetaEmptyBAddr);
    copyRawWords(addGuestOffset(self, 0x810u), guestPtr(kDefaultColor4Addr), 4u);

    constexpr std::array<ParamNodeInitDesc, 3> kThirdGroup = {{
        {0x820u, 0x102bf5f4u, 0x102bf3e0u, 0x102bf60cu, 0x82cu, kParamDefault82cAddr, false, 0u},
        {0x830u, 0x102bf1dcu, 0x102bf3f8u, 0x102bf628u, 0x83cu, kOneFloatAddr, false, 0u},
        {0x840u, 0x102bf1ecu, 0x102bf2d0u, 0x102bf640u, 0x84cu, kOneFloatAddr, false, 0u},
    }};
    for (const auto& desc : kThirdGroup) {
        initParamNodeWithStrings(addGuestOffset(self, desc.fieldOffset), paramBlock, desc.nameAddr,
                                 desc.labelAddr, desc.metaAddr);
        copyRawU32(addGuestOffset(self, desc.valOffset), guestPtr(desc.valAddr));
    }

    botw::GuestLocal<std::array<u8, 16>> vecInitLocal;
    copyRawU32(addGuestOffset(vecInitLocal.ptr()->data(), 0x00u), guestPtr(kInitVec3ZAddr));
    copyRawU32(addGuestOffset(vecInitLocal.ptr()->data(), 0x04u), guestPtr(kInitVec3ZAddr));
    copyRawU32(addGuestOffset(vecInitLocal.ptr()->data(), 0x08u), guestPtr(kInitVec3ZAddr));
    writeU32(addGuestOffset(vecInitLocal.ptr()->data(), 0x0cu), zeroBits);

    botw::GuestLocal<SafeStringLocal> s0{};
    botw::GuestLocal<SafeStringLocal> s1{};
    botw::GuestLocal<SafeStringLocal> s2{};
    s0->cstrAddr = 0x102bf658u;
    s0->vtblAddr = kSafeStringVtblAddr;
    s1->cstrAddr = 0x102bf404u;
    s1->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnInitParamColor, addGuestOffset(self, 0x850u), vecInitLocal.ptr()->data(), s0.ptr(),
             s1.ptr(), paramBlock);
    callVoid(kFnDtorSafeString, s1.ptr(), 2u);
    callVoid(kFnDtorSafeString, s0.ptr(), 2u);

    botw::GuestLocal<std::array<u8, 4>> valLocal;
    writeU32(valLocal.ptr()->data(), oneBits);
    u8* const pName0 = callPtr(kFnCtorSafeString, s0.ptr(), guestPtr(0x102bf668u), 0u);
    u8* const pLabel0 = callPtr(kFnCtorSafeString, s1.ptr(), guestPtr(0x102bf680u), 0u);
    u8* const pMeta0 = callPtr(kFnCtorSafeString, s2.ptr(), guestPtr(0x102bf394u), 0u);
    callVoid(kFnInitParamF32Meta, addGuestOffset(self, 0x86cu), valLocal.ptr()->data(), pName0,
             pLabel0, pMeta0, paramBlock);
    callVoid(kFnDtorSafeString, s2.ptr(), 2u);
    callVoid(kFnDtorSafeString, s1.ptr(), 2u);
    callVoid(kFnDtorSafeString, s0.ptr(), 2u);

    writeU32(valLocal.ptr()->data(), 0u);
    u8* const pName1 = callPtr(kFnCtorSafeString, s0.ptr(), guestPtr(0x102bf148u), 0u);
    u8* const pLabel1 = callPtr(kFnCtorSafeString, s1.ptr(), guestPtr(0x102bf150u), 0u);
    callVoid(kFnInitParamBool, addGuestOffset(self, 0x87cu), valLocal.ptr()->data(), pName1,
             pLabel1, paramBlock);
    callVoid(kFnDtorSafeString, s1.ptr(), 2u);
    callVoid(kFnDtorSafeString, s0.ptr(), 2u);

    callVoid(kFnCtorSafeString, strLocalA.ptr(), guestPtr(0x102bf14cu), 0u);
    callVoid(kFnDtorSafeString, strLocalA.ptr(), 2u);

    callVoid(kFnSetFlagBit, addGuestOffset(self, 0x88cu), 0x01090000u);
    callVoid(kFnSetFlagBit, addGuestOffset(self, 0x88cu), 0x60u);

    u8* const sevenParams = addGuestOffset(self, 0x890u);
    if (sevenParams != nullptr) {
        callVoid(kFnZeroMemory, sevenParams, 0x8cu);
        callVoid(kFnConstructSevenParams, sevenParams);
    }

    constexpr std::array<NamedIndex, 7> kSevenF32Params = {{
        {0x890u, 0x102bf6c0u},
        {0x8a0u, 0x102bf1fcu},
        {0x8b0u, 0x102bf6d8u},
        {0x8c0u, 0x102bf6f0u},
        {0x8d0u, 0x102bf708u},
        {0x8e0u, 0x102bf728u},
        {0x8f0u, 0x102bf20cu},
    }};
    for (const auto& item : kSevenF32Params) {
        writeU32(valLocal.ptr()->data(), zeroBits);
        u8* const nStr = callPtr(kFnCtorSafeString, s0.ptr(), guestPtr(item.nameAddr), 0u);
        u8* const lStr = callPtr(kFnCtorSafeString, s1.ptr(), guestPtr(0x102bf150u), 0u);
        callVoid(kFnInitParamF32, addGuestOffset(self, item.index), valLocal.ptr()->data(), nStr,
                 lStr, paramBlock);
        callVoid(kFnDtorSafeString, s1.ptr(), 2u);
        callVoid(kFnDtorSafeString, s0.ptr(), 2u);
    }

    u8* const colorName = callPtr(kFnCtorSafeString, s0.ptr(), guestPtr(0x102bf410u), 0u);
    u8* const colorLabel = callPtr(kFnCtorSafeString, s1.ptr(), guestPtr(0x102bf150u), 0u);
    callVoid(kFnInitParamColor, addGuestOffset(self, 0x900u), guestPtr(kDefaultColor4Addr),
             colorName, colorLabel, paramBlock);
    callVoid(kFnDtorSafeString, s1.ptr(), 2u);
    callVoid(kFnDtorSafeString, s0.ptr(), 2u);

    return self;
#else
    (void)self;
    return nullptr;
#endif
}

void registerAtmosphereShaders_033f7c88(u8* shaderArchive, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033f87e8;

    constexpr std::array<NamedIndex, 5> kSamplersA = {{
        {0u, 0x102bf91cu},
        {1u, 0x102bf9b0u},
        {2u, 0x102bf9bcu},
        {3u, 0x102bf878u},
        {4u, 0x102bf884u},
    }};
    constexpr std::array<NamedIndex, 12> kUniformsA = {{
        {0u, 0x102bf9c8u},
        {1u, 0x102bf7d0u},
        {4u, 0x102bf9dcu},
        {3u, 0x102bf890u},
        {5u, 0x102bf930u},
        {2u, 0x102bf944u},
        {6u, 0x102bf9f4u},
        {7u, 0x102bf8a4u},
        {8u, 0x102bf7e0u},
        {9u, 0x102bf7f8u},
        {10u, 0x102bfa10u},
        {11u, 0x102bf808u},
    }};

    constexpr std::array<NamedIndex, 7> kSamplersB = {{
        {0u, 0x102bf9b0u},
        {1u, 0x102bf9bcu},
        {2u, 0x102bf878u},
        {3u, 0x102bf884u},
        {4u, 0x102bf954u},
        {6u, 0x102bf91cu},
        {5u, 0x102bfa1cu},
    }};
    constexpr std::array<NamedIndex, 19> kUniformsB = {{
        {1u, 0x102bf8b8u},  {2u, 0x102bfa2cu},  {0u, 0x102bf7d0u},  {5u, 0x102bf9dcu},
        {4u, 0x102bf890u},  {6u, 0x102bf930u},  {3u, 0x102bf944u},  {7u, 0x102bf9f4u},
        {8u, 0x102bf8a4u},  {9u, 0x102bfa4cu},  {10u, 0x102bf964u}, {11u, 0x102bf7e0u},
        {12u, 0x102bf818u}, {13u, 0x102bf974u}, {14u, 0x102bf7c8u}, {15u, 0x102bf808u},
        {16u, 0x102bfa60u}, {17u, 0x102bf980u}, {18u, 0x102bfa6cu},
    }};

    constexpr std::array<NamedIndex, 9> kSamplersC = {{
        {0u, 0x102bf98cu},
        {1u, 0x102bf998u},
        {2u, 0x102bf91cu},
        {3u, 0x102bfa1cu},
        {4u, 0x102bf954u},
        {5u, 0x102bfa84u},
        {6u, 0x102bf8ccu},
        {7u, 0x102bf8e0u},
        {8u, 0x102bf9a4u},
    }};
    constexpr std::array<NamedIndex, 25> kUniformsC = {{
        {1u, 0x102bf9c8u},  {2u, 0x102bf7d0u},  {5u, 0x102bf9dcu},  {4u, 0x102bf890u},
        {6u, 0x102bf930u},  {3u, 0x102bf944u},  {7u, 0x102bf9f4u},  {8u, 0x102bf8a4u},
        {9u, 0x102bf7e0u},  {10u, 0x102bfa4cu}, {11u, 0x102bf964u}, {12u, 0x102bf828u},
        {13u, 0x102bf838u}, {14u, 0x102bf848u}, {15u, 0x102bf7c0u}, {16u, 0x102bf974u},
        {17u, 0x102bfa98u}, {18u, 0x102bfa60u}, {19u, 0x102bfaa8u}, {20u, 0x102bf8fcu},
        {21u, 0x102bfab4u}, {22u, 0x102bfac8u}, {23u, 0x102bf858u}, {24u, 0x102bf868u},
        {25u, 0x102bf910u},
    }};

    botw::GuestLocal<SafeStringLocal> lookupStr{};
    for (u32 idx = 0u; idx < 11u; ++idx) {
        const u32 entryAddr = kShaderTableAddr + idx * 8u;
        lookupStr->cstrAddr = readGuestU32(entryAddr + 4u);
        lookupStr->vtblAddr = kSafeStringVtblAddr;
        const s32 foundIdx = callS32(kFnFindShaderIdx, shaderArchive, lookupStr.ptr());
        const u32 shaderKind = readGuestU32(entryAddr);
        u8* shader = nullptr;
        if (foundIdx >= 0 &&
            static_cast<u32>(foundIdx) < readU32(addGuestOffsetConst(shaderArchive, 0x1cu))) {
            shader = addGuestOffset(readPtr(addGuestOffsetConst(shaderArchive, 0x20u)),
                                    static_cast<u32>(foundIdx) * 0xacu);
        }

        if (shaderKind < 4u) {
            callVoid(kFnAllocShaderSamplers, shader, 5u, heap);
            callVoid(kFnAllocShaderUniforms, shader, 12u, heap);
            registerNamedItems(shader, kFnSetShaderSamplerName, kSamplersA.data(),
                               static_cast<u32>(kSamplersA.size()));
            registerNamedItems(shader, kFnSetShaderUniformName, kUniformsA.data(),
                               static_cast<u32>(kUniformsA.size()));
        } else if (shaderKind < 9u) {
            callVoid(kFnAllocShaderSamplers, shader, 7u, heap);
            callVoid(kFnAllocShaderUniforms, shader, 19u, heap);
            registerNamedItems(shader, kFnSetShaderSamplerName, kSamplersB.data(),
                               static_cast<u32>(kSamplersB.size()));
            registerNamedItems(shader, kFnSetShaderUniformName, kUniformsB.data(),
                               static_cast<u32>(kUniformsB.size()));
        } else if (shaderKind < 11u) {
            callVoid(kFnAllocShaderSamplers, shader, 9u, heap);
            callVoid(kFnAllocShaderUniforms, shader, 26u, heap);
            registerNamedItems(shader, kFnSetShaderSamplerName, kSamplersC.data(),
                               static_cast<u32>(kSamplersC.size()));
            registerNamedItems(shader, kFnSetShaderUniformName, kUniformsC.data(),
                               static_cast<u32>(kUniformsC.size()));
        }
    }
#else
    (void)shaderArchive;
    (void)heap;
#endif
}

void allocAtmosphereTextures_033f2980(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033f87e8;

    vcallAt<void>(heap, 0x0cu, 0x7cu);
    allocAndBindTex(addGuestOffset(self, 0x1f8u), heap, 1u,
                    readU32(addGuestOffsetConst(self, 0x198u)),
                    readU32(addGuestOffsetConst(self, 0x19cu)), 1u);

    vcallAt<void>(heap, 0x0cu, 0x7cu);
    const u32 scatterW =
        readU32(addGuestOffsetConst(self, 0x1b4u)) * readU32(addGuestOffsetConst(self, 0x1acu));
    allocAndBindTex(addGuestOffset(self, 0x374u), heap, 2u, scatterW,
                    readU32(addGuestOffsetConst(self, 0x1b0u)),
                    readU32(addGuestOffsetConst(self, 0x1a8u)));

    vcallAt<void>(heap, 0x0cu, 0x7cu);
    botw::GuestLocal<std::array<u8, 160>> unusedTexData;
    callVoid(kFnCtorTexData, unusedTexData.ptr()->data());
    allocAndBindTex(addGuestOffset(self, 0x4f0u), heap, 1u,
                    readU32(addGuestOffsetConst(self, 0x1a0u)),
                    readU32(addGuestOffsetConst(self, 0x1a4u)), 1u);

    vcallAt<void>(heap, 0x0cu, 0x7cu);
    s32 slotCount = readS32(addGuestOffsetConst(self, 0x66cu));
    for (s32 idx = 0; idx < slotCount; ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        u8* const slotA = getBufferElem(addGuestOffsetConst(self, 0x66cu), uIdx, 0xd6cu);
        allocAndBindTex(addGuestOffset(slotA, 0x04u), heap, 1u,
                        readU32(addGuestOffsetConst(self, 0x1bcu)),
                        readU32(addGuestOffsetConst(self, 0x1b8u)), 1u);
        vcallAt<void>(heap, 0x0cu, 0x7cu);

        u8* const slotB = getBufferElem(addGuestOffsetConst(self, 0x66cu), uIdx, 0xd6cu);
        allocAndBindTex(addGuestOffset(slotB, 0x180u), heap, 1u,
                        readU32(addGuestOffsetConst(self, 0x1a0u)),
                        readU32(addGuestOffsetConst(self, 0x1a4u)), 1u);
        vcallAt<void>(heap, 0x0cu, 0x7cu);

        u8* const slotC = getBufferElem(addGuestOffsetConst(self, 0x66cu), uIdx, 0xd6cu);
        allocAndBindTex(addGuestOffset(slotC, 0x2fcu), heap, 1u,
                        readU32(addGuestOffsetConst(self, 0x1c0u)),
                        readU32(addGuestOffsetConst(self, 0x1c4u)), 1u);
        vcallAt<void>(heap, 0x0cu, 0x7cu);

        slotCount = readS32(addGuestOffsetConst(self, 0x66cu));
    }

    writeU32(addGuestOffset(self, 0x88cu), readU32(addGuestOffsetConst(self, 0x88cu)) | 2u);
#else
    (void)self;
    (void)heap;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x033f5a98, &ksys::drawAtmosphereTables_033f5a98);
BOTW_EXPORT(0x033f164c, &ksys::constructAtmosphere_033f164c);
BOTW_EXPORT(0x033f7c88, &ksys::registerAtmosphereShaders_033f7c88);
BOTW_EXPORT(0x033f2980, &ksys::allocAtmosphereTextures_033f2980);
