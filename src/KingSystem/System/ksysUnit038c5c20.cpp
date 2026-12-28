#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace {

constexpr u32 kUnit038c5c20SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit038c5c20ChunkMemVtblAddr = 0x10330f40u;
constexpr u32 kUnit038c5c20SubObjVtblAddr = 0x10372788u;
constexpr u32 kUnit038c5c20SharedDrawTableAddr = 0x1054a4fcu;

constexpr u32 kUnit038c5c20DefaultHeapHolderAddr = 0x1046c8b0u;
constexpr u32 kUnit038c5c20TexMgrGlobalAddr = 0x1047eb9cu;
constexpr u32 kUnit038c5c20DrawMgrGlobalAddr = 0x1047ebc0u;
constexpr u32 kUnit038c5c20CtxMgrGlobalAddr = 0x1047ec50u;

constexpr u32 kUnit038c5c20ParamIOBaseVtblAddr = 0x1033130cu;
constexpr u32 kUnit038c5c20ParamIOVtblAddr = 0x10331990u;
constexpr u32 kUnit038c5c20ParamIOListVtblAddr = 0x103319a8u;
constexpr u32 kUnit038c5c20ParamObjVtblAddr = 0x10331488u;
constexpr u32 kUnit038c5c20ParamF32VtblAddr = 0x103313f8u;
constexpr u32 kUnit038c5c20EmptyMetaStrAddr = 0x103312f8u;
constexpr u32 kUnit038c5c20ParamIONameAddr = 0x103314fcu;
constexpr u32 kUnit038c5c20ParamObjNameAddr = 0x1033189cu;

constexpr u32 kUnit038c5c20ParamVecXAddr = 0x103314d0u;
constexpr u32 kUnit038c5c20ParamVecYAddr = 0x103314d4u;
constexpr u32 kUnit038c5c20ParamVecZAddr = 0x103314d8u;

constexpr u32 kUnit038c5c20InitConst0Addr = 0x10330fc4u;
constexpr u32 kUnit038c5c20InitConst1Addr = 0x10330fc8u;
constexpr u32 kUnit038c5c20InitConst2Addr = 0x10330fccu;
constexpr u32 kUnit038c5c20InitFloat0Addr = 0x10330fd0u;
constexpr u32 kUnit038c5c20InitFloat1Addr = 0x10330fd4u;
constexpr u32 kUnit038c5c20InitFloat2Addr = 0x10330fd8u;
constexpr u32 kUnit038c5c20InitFloat3Addr = 0x10330fdcu;
constexpr u32 kUnit038c5c20InitFloat4Addr = 0x10330fe0u;
constexpr u32 kUnit038c5c20InitPair0Addr = 0x10330e48u;
constexpr u32 kUnit038c5c20InitPair1Addr = 0x10330e50u;
constexpr u32 kUnit038c5c20InitPair2Addr = 0x10330e58u;
constexpr u32 kUnit038c5c20InitShaderNameAddr = 0x10330fe4u;
constexpr u32 kUnit038c5c20InitGroupNameAddr = 0x10330ff4u;
constexpr u32 kUnit038c5c20InitParam0Addr = 0x10549db0u;
constexpr u32 kUnit038c5c20InitParam1Addr = 0x10549db4u;
constexpr u32 kUnit038c5c20InitParam2Addr = 0x10549dc8u;
constexpr u32 kUnit038c5c20InitParam3Addr = 0x10549dccu;
constexpr u32 kUnit038c5c20InitZeroVecAddr = 0x10549dd0u;

constexpr u32 kUnit038c5c20MultiClear1Addr = 0x10331010u;
constexpr u32 kUnit038c5c20MultiClear2Addr = 0x10331038u;
constexpr u32 kUnit038c5c20MultiTexName0Addr = 0x1033103cu;
constexpr u32 kUnit038c5c20MultiTexName1Addr = 0x10331060u;
constexpr u32 kUnit038c5c20MultiTexName2Addr = 0x10331080u;

constexpr u32 kUnit038c5c20TwoPow31Addr = 0x103320e0u;
constexpr u32 kUnit038c5c20OneConstAddr = 0x103320e4u;
constexpr u32 kUnit038c5c20ZeroConstAddr = 0x103320f0u;
constexpr u32 kUnit038c5c20EffectTexName0Addr = 0x10332134u;
constexpr u32 kUnit038c5c20EffectTexName1Addr = 0x10332140u;
constexpr u32 kUnit038c5c20EffectTexName2Addr = 0x1033214cu;
constexpr u32 kUnit038c5c20MaskTexName0Addr = 0x1033215cu;
constexpr u32 kUnit038c5c20MaskTexName1Addr = 0x10332170u;

constexpr u32 kUnit038c5c20FnReturnSelf = 0x02f4c3bcu;
constexpr u32 kUnit038c5c20FnSetTexRef = 0x02f4c3c0u;
constexpr u32 kUnit038c5c20FnOperatorNew = 0x0308e578u;
constexpr u32 kUnit038c5c20FnOperatorNewAligned = 0x0308e5a0u;
constexpr u32 kUnit038c5c20FnGetDefaultHeap = 0x030aa1acu;
constexpr u32 kUnit038c5c20FnApplyRenderTarget = 0x030c078cu;
constexpr u32 kUnit038c5c20FnInitRenderState = 0x030c0928u;
constexpr u32 kUnit038c5c20FnApplyRenderState = 0x030c0a80u;
constexpr u32 kUnit038c5c20FnSetClearParams = 0x030c3fc4u;
constexpr u32 kUnit038c5c20FnInitViewport = 0x030c4190u;
constexpr u32 kUnit038c5c20FnApplyViewport = 0x030c44ccu;
constexpr u32 kUnit038c5c20FnReturnSelfAlt = 0x033ea150u;
constexpr u32 kUnit038c5c20FnSetTexRefAlt = 0x033ea154u;
constexpr u32 kUnit038c5c20FnSubElemCtor = 0x038b2f88u;
constexpr u32 kUnit038c5c20FnFlushRange = 0x03a4d724u;
constexpr u32 kUnit038c5c20FnInitChunkHeader = 0x03a4d844u;
constexpr u32 kUnit038c5c20FnInitChunkBase = 0x03a4d9f4u;
constexpr u32 kUnit038c5c20FnAllocChunkMem = 0x03a4db98u;
constexpr u32 kUnit038c5c20FnCtorRenderTarget = 0x03a75964u;
constexpr u32 kUnit038c5c20FnSetTargetIndex = 0x03a75b68u;
constexpr u32 kUnit038c5c20FnClearTarget = 0x03a76b2cu;
constexpr u32 kUnit038c5c20FnCtorTexSlot = 0x03a7732cu;
constexpr u32 kUnit038c5c20FnFlushTarget = 0x03a775ecu;
constexpr u32 kUnit038c5c20FnCtorDepthSlot = 0x03a777d8u;
constexpr u32 kUnit038c5c20FnActivateShader = 0x03a7ad10u;
constexpr u32 kUnit038c5c20FnFindShaderIdx = 0x03a7dc28u;
constexpr u32 kUnit038c5c20FnInitTexHeader = 0x03a7e618u;
constexpr u32 kUnit038c5c20FnAttachTexMem = 0x03a7e6f8u;
constexpr u32 kUnit038c5c20FnBindTextureObj = 0x03a82dc8u;
constexpr u32 kUnit038c5c20FnCtorSampler = 0x03a82f34u;
constexpr u32 kUnit038c5c20FnBindSampler = 0x03a833ecu;
constexpr u32 kUnit038c5c20FnCtorUniformHolder = 0x03a83618u;
constexpr u32 kUnit038c5c20FnAllocUniformTable = 0x03a837f4u;
constexpr u32 kUnit038c5c20FnShareUniformTable = 0x03a83890u;
constexpr u32 kUnit038c5c20FnAllocUniformMem = 0x03a83958u;
constexpr u32 kUnit038c5c20FnAddUniformMember = 0x03a83d34u;
constexpr u32 kUnit038c5c20FnUpdateUniformVec4 = 0x03a83f6cu;
constexpr u32 kUnit038c5c20FnApplyCtxState = 0x03a84740u;
constexpr u32 kUnit038c5c20FnCtorParamAux = 0x03abd324u;
constexpr u32 kUnit038c5c20FnInitPassGroup = 0x03abd63cu;
constexpr u32 kUnit038c5c20FnAllocTempTex1 = 0x03ac47c0u;
constexpr u32 kUnit038c5c20FnAllocTempTex5 = 0x03ac487cu;
constexpr u32 kUnit038c5c20FnFreeTempTex = 0x03ac4e2cu;
constexpr u32 kUnit038c5c20FnInitParamNode = 0x03acfdfcu;
constexpr u32 kUnit038c5c20FnCtorParamBase = 0x03acfe58u;
constexpr u32 kUnit038c5c20FnCtorParamIO = 0x03ad3140u;
constexpr u32 kUnit038c5c20FnAddParamObj = 0x03ad425cu;
constexpr u32 kUnit038c5c20FnCtorParamObj = 0x03ad4ed0u;
constexpr u32 kUnit038c5c20FnCtorTimerQuery = 0x03b24510u;
constexpr u32 kUnit038c5c20FnInitTimerQuery = 0x03b245e8u;
constexpr u32 kUnit038c5c20FnConstructArray = 0x0420cbd8u;
constexpr u32 kUnit038c5c20FnDrawIndexed = 0x04347d58u;
constexpr u32 kUnit038c5c20FnBeginGpuQuery = 0x043481e0u;
constexpr u32 kUnit038c5c20FnEndGpuQuery = 0x043481f0u;
constexpr u32 kUnit038c5c20FnBindUniformC = 0x04348528u;
constexpr u32 kUnit038c5c20FnBindUniformA = 0x04348588u;
constexpr u32 kUnit038c5c20FnBindUniformB = 0x043486d0u;

struct Unit038c5c20SafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(Unit038c5c20SafeString, 0x08);
BOTW_CHECK_OFFSET(Unit038c5c20SafeString, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(Unit038c5c20SafeString, vtblAddr, 0x04);

struct Unit038c5c20ParamDesc {
    u32 offset;
    u32 nameAddr;
    u32 labelAddr;
    u32 defaultAddr;
};

constexpr std::array<Unit038c5c20ParamDesc, 18> kUnit038c5c20ParamTable = {{
    {0x3d4u, 0x1033157cu, 0x103316f0u, 0x103314dcu},
    {0x3e4u, 0x103316fcu, 0x103315c4u, 0x103314e0u},
    {0x3f4u, 0x103315e0u, 0x10331718u, 0x103314e4u},
    {0x404u, 0x103315f4u, 0x1033150cu, 0x103314d0u},
    {0x414u, 0x1033160cu, 0x10331534u, 0x103314e4u},
    {0x424u, 0x10331620u, 0x10331728u, 0x103314e8u},
    {0x434u, 0x10331754u, 0x10331638u, 0x103314ecu},
    {0x3b4u, 0x10331768u, 0x10331650u, 0x103314f0u},
    {0x3c4u, 0x10331780u, 0x10331504u, 0x103314dcu},
    {0x474u, 0x10331794u, 0x10331544u, 0x103314f4u},
    {0x484u, 0x103317b0u, 0x10331554u, 0x103314e4u},
    {0x494u, 0x103317ccu, 0x103317e8u, 0x103314dcu},
    {0x444u, 0x103317f8u, 0x10331814u, 0x103314f4u},
    {0x454u, 0x10331830u, 0x1033184cu, 0x103314e4u},
    {0x464u, 0x10331868u, 0x10331668u, 0x103314f8u},
    {0x4a4u, 0x10331680u, 0x10331690u, 0x103314f4u},
    {0x4b4u, 0x10331564u, 0x103316b4u, 0x103314d8u},
    {0x4c4u, 0x10331884u, 0x10331590u, 0x103314d8u},
}};

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    botw::be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<u8>(addr), sizeof(val));
    return static_cast<u32>(val);
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    botw::be<f32> val{};
    std::memcpy(&val, botw::guest_to_host<u8>(addr), sizeof(val));
    return static_cast<f32>(val);
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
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

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline std::array<u32, 2> readGuestU32Pair(u32 addr) {
    return {readGuestU32(addr), readGuestU32(addr + 4u)};
}

inline void writeU32Pair(u8* dst, const std::array<u32, 2>& vals) {
    writeU32(dst + 0x00u, vals[0]);
    writeU32(dst + 0x04u, vals[1]);
}

inline u32 encodeBeU32(u32 val) {
    const botw::be<u32> encoded = val;
    u32 raw = 0u;
    std::memcpy(&raw, &encoded, sizeof(raw));
    return raw;
}

inline void atomicOrBeU32(u8* ptr, u32 mask) {
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_or(encodeBeU32(mask), std::memory_order_acq_rel);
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

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
inline R vcallAt(u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtblAddr = readU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOffset;
    (void)slotOffset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

inline s32 ppcFctiwz(f32 value) {
    if (std::isnan(value) || value < -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483648.0f) {
        return 0x7fffffff;
    }
    return static_cast<s32>(value);
}

inline u32 ppcFloatToU32(f32 value, f32 twoPow31) {
    if (!(value < twoPow31)) {
        return static_cast<u32>(ppcFctiwz(value - twoPow31)) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(value));
}

inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline u8* addGuestSignedOffset(u8* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
#else
    return base + offset;
#endif
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(bufHeader + 0x04u);
    return index < count ? addGuestOffset(data, index * stride) : data;
}

inline u8* selectProgramAt10(const u8* self, u32 index) {
    const u8* const holder = readPtr(self + 0x1f8u);
    const u8* const progList = readPtr(holder);
    u8* prog = readPtr(progList + 0x10u);
    if (index != 0u && index < readU32(progList + 0x0cu)) {
        prog = addGuestOffset(prog, index * 0xacu);
    }
    return prog;
}

inline void bindUniformBlockSlots(const u8* prog, const u8* elem, u32 idxOffset, u32 dataOffset) {
    const u8* const slotInfo = readPtr(prog + 0x3cu);
    const u32 blockIdx = readU32(elem + idxOffset);
    const u32 blockData = readU32(elem + dataOffset);
    if (readS32(slotInfo) != -1) {
        const s32 slotA = readS8(slotInfo + 0x01u);
        if (slotA != -1) {
            callVoid(kUnit038c5c20FnBindUniformA, slotA, blockData, blockIdx);
        }
        const s32 slotB = readS8(slotInfo + 0x00u);
        if (slotB != -1) {
            callVoid(kUnit038c5c20FnBindUniformB, slotB, blockData, blockIdx);
        }
        const s32 slotC = readS8(slotInfo + 0x02u);
        if (slotC != -1) {
            callVoid(kUnit038c5c20FnBindUniformC, slotC, blockData, blockIdx);
        }
    }
}

inline void bindShaderSampler(const u8* prog, u32 slotIndex, u8* texObj, u8* drawCtx) {
    u8* slotPtr = readPtr(prog + 0x4cu);
    if (slotIndex != 0u && slotIndex < readU32(prog + 0x48u)) {
        slotPtr = addGuestOffset(slotPtr, slotIndex * 0x0cu);
    }
    callVoid(kUnit038c5c20FnBindSampler, texObj, drawCtx, slotPtr, 0xffffffffu, 0u);
}

inline void issueDrawIfReady(const u8* drawMgr, u32 baseOffset) {
    const u32 count = readU32(drawMgr + baseOffset + 0x14u);
    if (count != 0u) {
        callVoid(kUnit038c5c20FnDrawIndexed, readU32(drawMgr + baseOffset + 0x04u), count,
                 readU32(drawMgr + baseOffset + 0x00u),
                 readU32(drawMgr + baseOffset + 0x08u) + readU32(drawMgr + baseOffset + 0x0cu), 0u,
                 1u, 0u);
    }
}

inline u8* allocTempTex1(u8* texMgr, u8* drawCtx, u32 nameAddr, u32 format, u32 width, u32 height,
                         u32 slices, u8* outMeta, u32 extra, u8 flagA, u8 flagB) {
    botw::GuestLocal<Unit038c5c20SafeString> label{};
    label->cstrAddr = nameAddr;
    label->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    return callPtr(kUnit038c5c20FnAllocTempTex1, texMgr, drawCtx, label.ptr(), format, width,
                   height, slices, outMeta, extra, flagA, flagB);
}

inline u8* allocTempTex5(u8* texMgr, u8* drawCtx, u32 nameAddr, u32 format, u32 width, u32 height,
                         u32 slices, u32 depth, u32 extraA, u32 extraB, u8 flagA, u8 flagB) {
    botw::GuestLocal<Unit038c5c20SafeString> label{};
    label->cstrAddr = nameAddr;
    label->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    return callPtr(kUnit038c5c20FnAllocTempTex5, texMgr, drawCtx, label.ptr(), format, width,
                   height, slices, depth, extraA, extraB, flagA, flagB);
}

inline void updateAndApplyViewport(u8* target, u8* drawCtx) {
    botw::GuestLocal<std::array<u8, 0x1cu>> viewport{};
    callPtr(kUnit038c5c20FnInitViewport, viewport.ptr()->data(), target);
    callVoid(kUnit038c5c20FnApplyViewport, viewport.ptr()->data(), drawCtx, target);
}

inline void setTexRefForElem(u8* target, u8* tex) {
    callVoid(kUnit038c5c20FnSetTexRef, target, tex, readU8(target + 0xa6u),
             readU16(target + 0xa4u));
}

inline void setTexRefAltForElem(u8* target, u8* tex) {
    callVoid(kUnit038c5c20FnSetTexRefAlt, target, tex, readU8(target + 0xa6u),
             readU16(target + 0xa4u));
}

inline u8* placementOrNew(u8* candidate, u32 size) {
    if (candidate != nullptr) {
        return candidate;
    }
    return callPtr(kUnit038c5c20FnOperatorNew, size);
}

} // namespace

namespace ksys {

void renderEffectPass_038c0780(u8* self, u8* drawCtx, u32 index, u8* envMgr) {
    const f32 zeroConst = readGuestF32(kUnit038c5c20ZeroConstAddr);
    const f32 twoPow31 = readGuestF32(kUnit038c5c20TwoPow31Addr);
    const f32 oneConst = readGuestF32(kUnit038c5c20OneConstAddr);

    const u8* const envEntry = getBufferElem(envMgr + 0x04u, index, 0x3444u);
    u8* const envData = readPtr(envEntry + 0x2e5cu);
    const f32 widthF = readF32(envData + 0x10c8u) - readF32(envData + 0x10c0u);
    const f32 heightF = readF32(envData + 0x10ccu) - readF32(envData + 0x10c4u);
    const u32 width = ppcFloatToU32(widthF, twoPow31);
    const u32 height = ppcFloatToU32(heightF, twoPow31);

    u8* const elem = getBufferElem(self + 0x08u, index, 0x600u);

    botw::GuestLocal<std::array<botw::be<f32>, 4>> invSize{};
    (*invSize)[0] = oneConst / widthF;
    (*invSize)[1] = oneConst / heightF;
    (*invSize)[2] = zeroConst;
    (*invSize)[3] = zeroConst;
    callVoid(kUnit038c5c20FnUpdateUniformVec4, elem + 0x5d4u, readU32(elem + 0x5d8u), 1u,
             invSize.ptr()->data(), 0u, 1u);

    botw::GuestLocal<std::array<botw::be<u32>, 6>> flushSpan{};
    const u32 baseAddr = readU32(elem + 0x5e8u);
    const u32 spanSize = readU32(elem + 0x5e0u) * (static_cast<u32>(readU8(elem + 0x5f5u)) *
                                                   static_cast<u32>(readU16(elem + 0x5f8u))) +
                         readU32(elem + 0x5ecu);
    const u32 spanMeta = readU32(elem + 0x5f0u);
    (*flushSpan)[0] = baseAddr;
    (*flushSpan)[1] = spanSize;
    (*flushSpan)[2] = spanMeta;
    (*flushSpan)[3] = baseAddr;
    (*flushSpan)[4] = spanSize;
    (*flushSpan)[5] = spanMeta;
    callVoid(kUnit038c5c20FnFlushRange, flushSpan.ptr()->data(), readU32(elem + 0x5dcu));

    const u32 selfFlags = readU32(self + 0x04u);
    if ((selfFlags & 1u) != 1u || ((selfFlags >> 1u) & 1u) != 1u ||
        ((readU8(envData + 0x01u) >> 5u) & 1u) == 0u) {
        return;
    }

    u8* const ctxMgr = readGuestPtr(kUnit038c5c20CtxMgrGlobalAddr);
    u8* const texMgr = readGuestPtr(kUnit038c5c20TexMgrGlobalAddr);
    u8* const drawMgr = readGuestPtr(kUnit038c5c20DrawMgrGlobalAddr);
    u8* const envTex = envData + 0x2e4cu;

    callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x5b0u, drawCtx);

    u8* const rt = elem + 0x17cu;
    f32 minX = widthF;
    f32 maxX = zeroConst;
    if (zeroConst < widthF) {
        minX = zeroConst;
        maxX = widthF;
    }
    f32 minY = heightF;
    f32 maxY = zeroConst;
    if (zeroConst < heightF) {
        minY = zeroConst;
        maxY = heightF;
    }
    writeF32(rt + 0x00u, widthF);
    writeF32(rt + 0x04u, heightF);
    writeF32(rt + 0x08u, minX);
    writeF32(rt + 0x0cu, minY);
    writeF32(rt + 0x10u, maxX);
    writeF32(rt + 0x14u, maxY);
    copyRawU32(rt + 0x3cu, envData + 0x10f4u);

    botw::GuestLocal<std::array<u8, 0xa0u>> renderState{};
    u8* const rs = renderState.ptr()->data();
    callVoid(kUnit038c5c20FnInitRenderState, rs);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & 0xffff00ffu);
    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x74u) | 0x52u);

    u8* const fullTex = allocTempTex1(texMgr, drawCtx, kUnit038c5c20EffectTexName2Addr, 0x1du,
                                      width, height, 1u, nullptr, 0u, 1u, 0u);

    const u8* const prog0 = selectProgramAt10(self, 0u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog0), drawCtx, 1u);
    bindUniformBlockSlots(prog0, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog0, 1u, envTex, drawCtx);

    setTexRefForElem(elem + 0x1bcu, fullTex);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    updateAndApplyViewport(rt, drawCtx);

    writeU32(rs + 0x6cu, 0xfu);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & ~0x70u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    const u8* const progHolder = readPtr(self + 0x1f8u);
    const u8* const progAux = readPtr(readPtr(progHolder) + 0x08u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(progAux), drawCtx, 1u);
    bindUniformBlockSlots(progAux, elem, 0x5d8u, 0x5dcu);

    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x70u) | 0x20u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    const u8* const prog1 = selectProgramAt10(self, 1u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog1), drawCtx, 1u);
    bindUniformBlockSlots(prog1, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog1, 1u, elem, drawCtx);

    setTexRefForElem(elem + 0x1bcu, envTex + 0xa8u);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);

    writeU32(rs + 0x6cu, 0xeu);
    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x70u) | 0x50u);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & ~0x70u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, fullTex);

    u8* const halfTexA = allocTempTex1(texMgr, drawCtx, kUnit038c5c20EffectTexName0Addr, 1u,
                                       width >> 1u, height >> 1u, 1u, nullptr, 0u, 1u, 0u);
    u8* const halfTexB = allocTempTex1(texMgr, drawCtx, kUnit038c5c20EffectTexName1Addr, 1u,
                                       width >> 1u, height >> 1u, 1u, nullptr, 0u, 1u, 0u);

    writeU32(rs + 0x04u, readU32(rs + 0x04u) & ~0x06u);
    writeU32(rs + 0x6cu, 0xfu);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & ~0x70u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

    setTexRefForElem(elem + 0x1bcu, halfTexA);
    callVoid(kUnit038c5c20FnSetTargetIndex, rt, 0u);
    writeU32(elem + 0x1b8u, 0u);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    updateAndApplyViewport(rt, drawCtx);

    const u8* const prog2 = selectProgramAt10(self, 2u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog2), drawCtx, 1u);
    bindUniformBlockSlots(prog2, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog2, 1u, envTex, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    const u8* const prog3 = selectProgramAt10(self, 3u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog3), drawCtx, 1u);
    bindUniformBlockSlots(prog3, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog3, 1u, elem, drawCtx);
    setTexRefForElem(elem + 0x1bcu, halfTexB);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    const u8* const prog4 = selectProgramAt10(self, 4u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog4), drawCtx, 1u);
    bindUniformBlockSlots(prog4, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog4, 1u, elem, drawCtx);
    setTexRefForElem(elem + 0x1bcu, halfTexA);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    const u8* const prog5 = selectProgramAt10(self, 5u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog5), drawCtx, 1u);
    bindUniformBlockSlots(prog5, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog5, 1u, elem, drawCtx);
    setTexRefForElem(elem + 0x1bcu, envTex + 0xa8u);
    callVoid(kUnit038c5c20FnSetTargetIndex, rt, 0u);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    updateAndApplyViewport(rt, drawCtx);

    writeU32(rs + 0x6cu, 4u);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & ~0x70u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, halfTexA);
    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, halfTexB);
}

void renderMultiPass_038b1f30(u8* self, u8* drawCtx, u32 index) {
    u8* const elem = getBufferElem(self + 0x08u, index, 0x1af8u);
    if ((readU8(elem + 0x1a75u) & 1u) != 1u) {
        return;
    }

    u8* const texMgr = readGuestPtr(kUnit038c5c20TexMgrGlobalAddr);
    u8* const drawMgr = readGuestPtr(kUnit038c5c20DrawMgrGlobalAddr);
    u8* const ctxMgr = readGuestPtr(kUnit038c5c20CtxMgrGlobalAddr);
    const f32 clearVal0 = readGuestF32(kUnit038c5c20InitConst2Addr);
    const f32 clearVal1 = readGuestF32(kUnit038c5c20MultiClear2Addr);
    const f32 clearVal2 = readGuestF32(kUnit038c5c20MultiClear1Addr);

    const s32 activeSlot = readS8(elem + 0x1a74u);
    u8* const passBuf = addGuestSignedOffset(addGuestOffset(elem, 0xd8cu), activeSlot * 0x674);
    const u8 mode = readU8(elem + 0x1a77u);

    if (mode == 0u) {
        botw::GuestLocal<std::array<u8, 0xa0u>> renderState{};
        u8* const rs = renderState.ptr()->data();
        callVoid(kUnit038c5c20FnInitRenderState, rs);
        writeU32(rs + 0x6cu, 0xfffu);
        writeU32(rs + 0x04u, readU32(rs + 0x04u) & ~0x06u);
        writeU32(rs + 0x18u, readU32(rs + 0x18u) & 0xffff008fu);
        callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

        u8* savedTexA0 = nullptr;
        u8* savedTexB0 = nullptr;
        u8* savedTexA1 = nullptr;
        u8* savedTexC1 = nullptr;

        for (u32 outer = 0u; outer < 2u; ++outer) {
            u8* curTexA = readPtr(elem + 0xa98u);
            u8* curTexB = nullptr;
            u8* curTexC =
                outer == 1u ? callPtr(kUnit038c5c20FnReturnSelfAlt, elem + 0x1c4u) : nullptr;
            u32 dim = readU32(elem + 0x1accu);
            u32 inner = 0u;
            u8* nextTexA = nullptr;
            u8* nextTexB = nullptr;

            do {
                u8* const prevTexC = curTexC;
                callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x32cu, curTexA);
                if (curTexB != nullptr) {
                    callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x624u, curTexB);
                }
                if (curTexC != nullptr) {
                    callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x7a0u, curTexC);
                }

                s32 nextDim = static_cast<s32>(dim) / 4;
                if (nextDim < 2) {
                    nextDim = 1;
                }
                dim = static_cast<u32>(nextDim);

                const u32 fmtA = outer == 0u ? 0x1du : 0x2bu;
                nextTexA = allocTempTex1(texMgr, drawCtx, kUnit038c5c20MultiTexName1Addr, fmtA, dim,
                                         dim, 1u, nullptr, 0u, 1u, 0u);
                setTexRefForElem(elem + 0xadcu, nextTexA);

                if (outer == 1u) {
                    curTexC = allocTempTex1(texMgr, drawCtx, kUnit038c5c20MultiTexName2Addr, 0x19u,
                                            dim, dim, 1u, nullptr, 0u, 1u, 0u);
                    setTexRefForElem(elem + 0xc34u, curTexC);
                    nextTexB = curTexB;
                } else {
                    nextTexB = allocTempTex1(texMgr, drawCtx, kUnit038c5c20MultiTexName0Addr, 9u,
                                             dim, dim, 1u, nullptr, 0u, 1u, 0u);
                    setTexRefForElem(elem + 0xc34u, nextTexB);
                }

                callVoid(kUnit038c5c20FnSetTargetIndex, elem + 0xa9cu, 0u);
                callVoid(kUnit038c5c20FnApplyRenderTarget, elem + 0xa9cu, drawCtx);
                updateAndApplyViewport(elem + 0xa9cu, drawCtx);

                const u32 progIdx = outer != 0u ? (inner != 0u ? 3u : 2u) : (inner != 0u ? 1u : 0u);
                const u8* const holder = readPtr(self + 0x1f8u);
                const u8* const subList = readPtr(holder) + 0x08u;
                u8* prog = nullptr;
                if (progIdx == 0u) {
                    prog = readPtr(subList);
                } else {
                    prog = readPtr(subList + 0x08u);
                    if (progIdx - 1u < readU32(subList + 0x04u)) {
                        prog = addGuestOffset(prog, (progIdx - 1u) * 0xacu);
                    }
                }

                callVoid(kUnit038c5c20FnActivateShader, prog, drawCtx, 1u);
                bindUniformBlockSlots(prog, elem, 0x04u, 0x08u);
                bindShaderSampler(prog, 0u, elem + 0x32cu, drawCtx);
                bindShaderSampler(prog, 1u, elem + 0x4a8u, drawCtx);
                bindShaderSampler(prog, 2u, elem + 0x624u, drawCtx);
                bindShaderSampler(prog, 3u, elem + 0x7a0u, drawCtx);

                callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x5b0u, drawCtx);
                issueDrawIfReady(drawMgr, 0x3b4u);
                for (u32 slotOff = 0xadcu; slotOff != 0xd8cu; slotOff += 0x158u) {
                    callVoid(kUnit038c5c20FnFlushTarget, elem + slotOff, drawCtx);
                }

                ++inner;
                if (curTexA != readPtr(elem + 0xa98u)) {
                    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, curTexA);
                }
                if (curTexB != nullptr) {
                    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, curTexB);
                }
                if (prevTexC != nullptr &&
                    prevTexC != callPtr(kUnit038c5c20FnReturnSelfAlt, elem + 0x1c4u)) {
                    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, prevTexC);
                }

                curTexA = nextTexA;
                curTexB = nextTexB;
            } while (static_cast<s32>(dim) >= 2);

            if (outer == 0u) {
                callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x4a8u, nextTexA);
                callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x624u, nextTexB);
                savedTexA0 = nextTexA;
                savedTexB0 = nextTexB;
            } else {
                callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x32cu, nextTexA);
                callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x7a0u, curTexC);
                savedTexA1 = nextTexA;
                savedTexC1 = curTexC;
            }
        }

        const u32 rs6c = (readU32(rs + 0x6cu) & 0xfffff0ffu) | 0xff00u;
        writeU32(rs + 0x6cu, rs6c);
        const u32 modeBits = rs6c != 0u ? 0u : 0x10u;
        writeU32(rs + 0x18u, (readU32(rs + 0x18u) & ~0x70u) | modeBits);
        callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

        const u8* const prog3 = selectProgramAt10(self, 3u);
        callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog3), drawCtx, 1u);
        bindUniformBlockSlots(prog3, elem, 0x04u, 0x08u);
        bindShaderSampler(prog3, 0u, elem + 0x32cu, drawCtx);
        bindShaderSampler(prog3, 1u, elem + 0x4a8u, drawCtx);
        bindShaderSampler(prog3, 2u, elem + 0x624u, drawCtx);
        bindShaderSampler(prog3, 3u, elem + 0x7a0u, drawCtx);
        bindShaderSampler(prog3, 4u, elem + 0x91cu, drawCtx);

        u8* const passTarget = addGuestOffset(passBuf, 0x5e8u);
        callVoid(kUnit038c5c20FnApplyRenderTarget, passTarget, drawCtx);
        botw::GuestLocal<std::array<u8, 0x1cu>> clearBuf{};
        callVoid(kUnit038c5c20FnSetClearParams, clearBuf.ptr()->data(), clearVal0, clearVal1,
                 clearVal2, clearVal2);
        callVoid(kUnit038c5c20FnApplyViewport, clearBuf.ptr()->data(), drawCtx, passTarget);
        callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x5b0u, drawCtx);
        issueDrawIfReady(drawMgr, 0x3b4u);
        callVoid(kUnit038c5c20FnFlushTarget, readPtr(addGuestOffset(passBuf, 0x604u)), drawCtx);

        u8* const baseTex = readPtr(elem + 0xa98u);
        if (savedTexA0 != baseTex) {
            callVoid(kUnit038c5c20FnFreeTempTex, texMgr, savedTexA0);
        }
        if (savedTexA1 != readPtr(elem + 0xa98u)) {
            callVoid(kUnit038c5c20FnFreeTempTex, texMgr, savedTexA1);
        }
        if (savedTexB0 != nullptr) {
            callVoid(kUnit038c5c20FnFreeTempTex, texMgr, savedTexB0);
        }
        if (savedTexC1 != nullptr &&
            savedTexC1 != callPtr(kUnit038c5c20FnReturnSelfAlt, elem + 0x1c4u)) {
            callVoid(kUnit038c5c20FnFreeTempTex, texMgr, savedTexC1);
        }

        callVoid(kUnit038c5c20FnApplyRenderTarget, elem + 0x2cu, drawCtx);
        updateAndApplyViewport(elem + 0x2cu, drawCtx);

        const u8* const prog5 = selectProgramAt10(self, 5u);
        callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog5), drawCtx, 1u);
        writeU32(rs + 0x6cu, 0u);
        writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x04u) | 0x02u);
        writeU32(rs + 0x18u, (readU32(rs + 0x18u) & ~0x70u) | 0x10u);
        callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

        callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x32cu, addGuestOffset(passBuf, 0x4a8u));
        callVoid(kUnit038c5c20FnBindTextureObj, elem + 0x4a8u, addGuestOffset(passBuf, 0x548u));
        bindShaderSampler(prog5, 0u, elem + 0x32cu, drawCtx);
        bindShaderSampler(prog5, 1u, elem + 0x4a8u, drawCtx);

        const u32 queryAddr =
            readU32(elem + 0x1ad8u) + (static_cast<u32>(readU8(elem + 0x1ad4u)) << 6u);
        callVoid(kUnit038c5c20FnBeginGpuQuery, 2u, queryAddr);
        callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x4fcu, drawCtx);
        issueDrawIfReady(drawMgr, 0x1c4u);
        callVoid(kUnit038c5c20FnEndGpuQuery, 2u, queryAddr);
    } else if (mode == 1u) {
        callVoid(kUnit038c5c20FnFlushTarget, readPtr(elem + 0x4cu), drawCtx);

        botw::GuestLocal<std::array<u8, 0xa0u>> renderState{};
        u8* const rs = renderState.ptr()->data();
        callVoid(kUnit038c5c20FnInitRenderState, rs);
        writeU32(rs + 0x6cu, 0xffffu);
        writeU32(rs + 0x04u, readU32(rs + 0x04u) & ~0x06u);
        writeU32(rs + 0x18u, readU32(rs + 0x18u) & 0xffff008fu);
        callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

        u8* const passTarget = addGuestOffset(passBuf, 0x5e8u);
        callVoid(kUnit038c5c20FnApplyRenderTarget, passTarget, drawCtx);
        botw::GuestLocal<std::array<u8, 0x1cu>> clearBuf{};
        callVoid(kUnit038c5c20FnSetClearParams, clearBuf.ptr()->data(), clearVal0, clearVal1,
                 clearVal2, clearVal2);
        callVoid(kUnit038c5c20FnApplyViewport, clearBuf.ptr()->data(), drawCtx, passTarget);

        const u8* const prog4 = selectProgramAt10(self, 4u);
        callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog4), drawCtx, 1u);
        bindUniformBlockSlots(prog4, elem, 0x04u, 0x08u);
        bindShaderSampler(prog4, 0u, elem + 0x32cu, drawCtx);
        bindShaderSampler(prog4, 4u, elem + 0x91cu, drawCtx);

        callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x5b0u, drawCtx);
        issueDrawIfReady(drawMgr, 0x3b4u);
        callVoid(kUnit038c5c20FnFlushTarget, readPtr(addGuestOffset(passBuf, 0x604u)), drawCtx);
    }

    u8* const finalTex = readPtr(elem + 0xa98u);
    if (finalTex != nullptr) {
        callVoid(kUnit038c5c20FnFreeTempTex, texMgr, finalTex);
    }
    writePtr(elem + 0xa98u, nullptr);
    writeU8(elem + 0x1a75u, readU8(elem + 0x1a75u) | 8u);
}

void renderMaskPass_038c14f0(u8* self, u8* drawCtx, u32 index, u8* envMgr, u8* extraTex) {
    if ((readU32(self + 0x04u) & 1u) != 1u) {
        return;
    }

    const u8* const envEntry = getBufferElem(envMgr + 0x04u, index, 0x3444u);
    u8* const envData = readPtr(envEntry + 0x2e5cu);
    u8* const elem = getBufferElem(self + 0x08u, index, 0x600u);
    const u32 selfFlags = readU32(self + 0x04u);
    if (((selfFlags >> 5u) & 1u) != 1u || (readU8(envData + 0x01u) & 1u) == 0u) {
        return;
    }

    u8* const texMgr = readGuestPtr(kUnit038c5c20TexMgrGlobalAddr);
    const f32 twoPow31 = readGuestF32(kUnit038c5c20TwoPow31Addr);
    const f32 widthF = readF32(envData + 0x10c8u) - readF32(envData + 0x10c0u);
    const f32 heightF = readF32(envData + 0x10ccu) - readF32(envData + 0x10c4u);
    const u32 width = ppcFloatToU32(widthF, twoPow31);
    const u32 height = ppcFloatToU32(heightF, twoPow31);

    botw::GuestLocal<std::array<botw::be<u32>, 3>> metaOut{};
    (*metaOut)[0] = 0u;
    (*metaOut)[1] = 0u;
    (*metaOut)[2] = 0u;

    u8* const tempTexA = allocTempTex5(texMgr, drawCtx, kUnit038c5c20MaskTexName0Addr, 1u, width,
                                       height, 1u, 1u, 0u, 0u, 1u, 0u);
    u8* const tempTexB =
        allocTempTex1(texMgr, drawCtx, kUnit038c5c20MaskTexName1Addr, 0x3bu, width, height, 1u,
                      reinterpret_cast<u8*>(metaOut.ptr()->data()), 0u, 1u, 0u);

    bool useMeta = true;
    if (((width | height) & 7u) != 0u && ((readU32(self + 0x04u) >> 7u) & 1u) == 0u) {
        useMeta = false;
    }

    setTexRefForElem(elem + 0x1bcu, envData + 0x2a74u);
    u8* const auxTarget = elem + 0x46cu;
    setTexRefAltForElem(auxTarget, tempTexB);

    u32 m0 = 0u;
    u32 m1 = 0u;
    u32 m2 = 0u;
    if (((readU32(self + 0x04u) >> 6u) & 1u) != 0u && useMeta) {
        m0 = static_cast<u32>((*metaOut)[0]);
        m1 = static_cast<u32>((*metaOut)[1]);
        m2 = static_cast<u32>((*metaOut)[2]);
    }
    if (m0 != readU32(auxTarget + 0xb0u) || m1 != readU32(auxTarget + 0xb4u) ||
        m2 != readU32(auxTarget + 0xb8u)) {
        writeU32(auxTarget + 0xb4u, m1);
        writeU32(auxTarget + 0xb8u, m2);
        writeU32(auxTarget + 0xb0u, m0);
        atomicOrBeU32(auxTarget + 0xa0u, 8u);
    }

    u8* const rt = elem + 0x17cu;
    writePtr(elem + 0x1b8u, auxTarget);
    callVoid(kUnit038c5c20FnSetTargetIndex, rt, 0u);

    botw::GuestLocal<std::array<u8, 0x1cu>> viewport{};
    callPtr(kUnit038c5c20FnInitViewport, viewport.ptr()->data(), rt);
    callVoid(kUnit038c5c20FnApplyViewport, viewport.ptr()->data(), drawCtx, rt);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    callVoid(kUnit038c5c20FnClearTarget, readGuestF32(kUnit038c5c20OneConstAddr), rt, drawCtx, 0u,
             2u, guestPtr(kUnit038c5c20SharedDrawTableAddr), 0u, viewport.ptr()->data(), 1u);

    u8* const ctxMgr = readGuestPtr(kUnit038c5c20CtxMgrGlobalAddr);
    u8* const drawMgr = readGuestPtr(kUnit038c5c20DrawMgrGlobalAddr);
    callVoid(kUnit038c5c20FnApplyCtxState, ctxMgr + 0x5b0u, drawCtx);

    botw::GuestLocal<std::array<u8, 0xa0u>> renderState{};
    u8* const rs = renderState.ptr()->data();
    callVoid(kUnit038c5c20FnInitRenderState, rs);
    writeU32(rs + 0x04u, readU32(rs + 0x04u) | 0x76u);
    writeU32(rs + 0x6cu, 0xf8u);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & 0xffff008fu);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

    u8* const depthTarget = elem + 0x314u;
    setTexRefForElem(depthTarget, envData + 0x2774u);
    if (readU16(depthTarget + 0xa4u) != 1u) {
        atomicOrBeU32(depthTarget + 0xa0u, 2u);
        writeU16(depthTarget + 0xa4u, 1u);
    }
    writePtr(elem + 0x19cu, depthTarget);

    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    callVoid(kUnit038c5c20FnApplyViewport, viewport.ptr()->data(), drawCtx, rt);

    const u8* const prog6 = selectProgramAt10(self, 6u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog6), drawCtx, 1u);
    bindUniformBlockSlots(prog6, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog6, 0u, envData + 0x30cu, drawCtx);
    bindShaderSampler(prog6, 2u, envData + 0x26ccu, drawCtx);
    bindShaderSampler(prog6, 3u, extraTex, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    writePtr(elem + 0x19cu, nullptr);
    writeU32(rs + 0x6cu, 0xfu);
    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x04u) | 0x02u);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & 0xffff008fu);

    setTexRefForElem(elem + 0x1bcu, tempTexA);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    callVoid(kUnit038c5c20FnApplyViewport, viewport.ptr()->data(), drawCtx, rt);

    const u8* const prog8 = selectProgramAt10(self, 8u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog8), drawCtx, 1u);
    bindUniformBlockSlots(prog8, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog8, 2u, elem, drawCtx);

    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x70u) | 0x20u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    const u8* const prog7 = selectProgramAt10(self, 7u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog7), drawCtx, 1u);
    bindUniformBlockSlots(prog7, elem, 0x5d8u, 0x5dcu);

    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x70u) | 0x50u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnBindTextureObj, elem,
             callPtr(kUnit038c5c20FnReturnSelf, elem + 0x1bcu));

    writeU32(rs + 0x6cu, 8u);
    writeU32(rs + 0x18u, readU32(rs + 0x18u) & ~0x70u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

    setTexRefForElem(elem + 0x1bcu, envData + 0x2a74u);
    callVoid(kUnit038c5c20FnApplyRenderTarget, rt, drawCtx);
    callVoid(kUnit038c5c20FnApplyViewport, viewport.ptr()->data(), drawCtx, rt);

    writeU32(rs + 0x04u, (readU32(rs + 0x04u) & ~0x70u) | 0x20u);
    callVoid(kUnit038c5c20FnApplyRenderState, rs, drawCtx);

    const u8* const prog9 = selectProgramAt10(self, 9u);
    callVoid(kUnit038c5c20FnActivateShader, const_cast<u8*>(prog9), drawCtx, 1u);
    bindUniformBlockSlots(prog9, elem, 0x5d8u, 0x5dcu);
    bindShaderSampler(prog9, 2u, elem, drawCtx);
    issueDrawIfReady(drawMgr, 0x3b4u);

    callVoid(kUnit038c5c20FnFlushTarget, elem + 0x1bcu, drawCtx);
    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, tempTexA);
    callVoid(kUnit038c5c20FnFreeTempTex, texMgr, tempTexB);
}

void initializeEffectBuffers_038b08d8(u8* self, s32 count, u8* resMgr, u8* heap) {
    const u32 const0 = readGuestU32(kUnit038c5c20InitConst0Addr);
    const u32 const1 = readGuestU32(kUnit038c5c20InitConst1Addr);
    const u32 const2 = readGuestU32(kUnit038c5c20InitConst2Addr);

    if (count > 0) {
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(kUnit038c5c20FnGetDefaultHeap,
                                readGuestPtr(kUnit038c5c20DefaultHeapHolderAddr));
        }
        u8* const arrBuf =
            vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(count) * 0x1af8u, 4u);
        if (arrBuf != nullptr) {
            const u32 zeroVec0 = readGuestU32(kUnit038c5c20InitZeroVecAddr + 0x00u);
            const u32 zeroVec1 = readGuestU32(kUnit038c5c20InitZeroVecAddr + 0x04u);
            const u32 zeroVec2 = readGuestU32(kUnit038c5c20InitZeroVecAddr + 0x08u);
            for (s32 idx = 0; idx < count; ++idx) {
                u8* const elem = addGuestOffset(arrBuf, static_cast<u32>(idx) * 0x1af8u);
                if (elem != nullptr) {
                    callVoid(kUnit038c5c20FnCtorUniformHolder, elem);
                    callVoid(kUnit038c5c20FnCtorRenderTarget, elem + 0x2cu);
                    callVoid(kUnit038c5c20FnCtorTexSlot, elem + 0x6cu);
                    callVoid(kUnit038c5c20FnCtorDepthSlot, elem + 0x1c4u);
                    callVoid(kUnit038c5c20FnCtorSampler, elem + 0x32cu);
                    callVoid(kUnit038c5c20FnCtorSampler, elem + 0x4a8u);
                    callVoid(kUnit038c5c20FnCtorSampler, elem + 0x624u);
                    callVoid(kUnit038c5c20FnCtorSampler, elem + 0x7a0u);
                    callVoid(kUnit038c5c20FnCtorSampler, elem + 0x91cu);
                    callVoid(kUnit038c5c20FnCtorRenderTarget, elem + 0xa9cu);
                    callVoid(kUnit038c5c20FnConstructArray, elem + 0xadcu, 2u, 0x158u,
                             kUnit038c5c20FnCtorTexSlot);
                    callVoid(kUnit038c5c20FnConstructArray, elem + 0xd8cu, 2u, 0x674u,
                             kUnit038c5c20FnSubElemCtor);

                    if (u8* const flagByte = placementOrNew(addGuestOffset(elem, 0x1a75u), 1u);
                        flagByte != nullptr) {
                        writeU8(flagByte, 0u);
                    }
                    if (u8* const vec4 = placementOrNew(addGuestOffset(elem, 0x1a7cu), 0x10u);
                        vec4 != nullptr) {
                        writeU32(vec4 + 0x00u, const1);
                        writeU32(vec4 + 0x04u, const1);
                        writeU32(vec4 + 0x08u, const0);
                        writeU32(vec4 + 0x0cu, const0);
                    }
                    writeU32(elem + 0x1a8cu, const1);
                    writeU32(elem + 0x1a90u, const1);
                    writeU32(elem + 0x1a94u, const1);
                    writeU32(elem + 0x1a98u, const0);
                    writeU32(elem + 0x1a9cu, const0);
                    writeU32(elem + 0x1aa0u, const0);
                    writeU32(elem + 0x1aacu, zeroVec0);
                    writeU32(elem + 0x1ab0u, zeroVec1);
                    writeU32(elem + 0x1ab4u, zeroVec2);
                    writeU32(elem + 0x1ab8u, const2);

                    if (u8* const queryObj = placementOrNew(addGuestOffset(elem, 0x1ad4u), 0x24u);
                        queryObj != nullptr) {
                        callVoid(kUnit038c5c20FnCtorTimerQuery, queryObj);
                        writeU32(queryObj + 0x08u, kUnit038c5c20SubObjVtblAddr);
                        if (u8* const queryData =
                                placementOrNew(addGuestOffset(queryObj, 0x0cu), 0x18u);
                            queryData != nullptr) {
                            writeU32(queryData + 0x00u, const1);
                            writeU32(queryData + 0x04u, const1);
                            writeU32(queryData + 0x08u, const1);
                            writeU32(queryData + 0x0cu, const0);
                            writeU32(queryData + 0x10u, const0);
                            writeU32(queryData + 0x14u, const0);
                        }
                    }
                }
            }
            writeS32(self + 0x08u, count);
            writePtr(self + 0x0cu, arrBuf);
        }
    }

    const u32 elemCount = readU32(self + 0x08u);
    u8* const arrBase = readPtr(self + 0x0cu);
    const u32 arrSpan = elemCount * 0x1af8u;
    if (arrSpan != 0u) {
        const u32 initF0 = readGuestU32(kUnit038c5c20InitFloat0Addr);
        const u32 initF1 = readGuestU32(kUnit038c5c20InitFloat1Addr);
        const u32 initF2 = readGuestU32(kUnit038c5c20InitFloat2Addr);
        const u32 initF3 = readGuestU32(kUnit038c5c20InitFloat3Addr);
        const u32 initF4 = readGuestU32(kUnit038c5c20InitFloat4Addr);
        const u32 param0 = readGuestU32(kUnit038c5c20InitParam0Addr);
        const u32 param1 = readGuestU32(kUnit038c5c20InitParam1Addr);
        const u32 param2 = readGuestU32(kUnit038c5c20InitParam2Addr);
        const u32 param3 = readGuestU32(kUnit038c5c20InitParam3Addr);
        const auto pair0 = readGuestU32Pair(kUnit038c5c20InitPair0Addr);
        const auto pair1 = readGuestU32Pair(kUnit038c5c20InitPair1Addr);
        const auto pair2 = readGuestU32Pair(kUnit038c5c20InitPair2Addr);

        for (u32 offset = 0u; offset != arrSpan; offset += 0x1af8u) {
            u8* const elem = addGuestOffset(arrBase, offset);
            const bool isFirst = (offset / 0x1af8u) == 0u;
            writePtr(elem + 0x68u, addGuestOffset(elem, 0x1c4u));
            writePtr(elem + 0x4cu, addGuestOffset(elem, 0x6cu));
            for (u32 slotIdx = 0u; slotIdx < 2u; ++slotIdx) {
                writePtr(elem + 0xab8u + slotIdx * 4u,
                         addGuestOffset(elem, 0xadcu + slotIdx * 0x158u));
            }
            writePtr(elem + 0xa98u, nullptr);
            writeU8(elem + 0x1ad0u, 0u);

            if (isFirst) {
                callVoid(kUnit038c5c20FnAllocUniformTable, elem, 2u, heap);
                callVoid(kUnit038c5c20FnAddUniformMember, elem, 6u, 1u, 0u, 1u);
                callVoid(kUnit038c5c20FnAddUniformMember, elem, 6u, 1u, 0u, 1u);
                callVoid(kUnit038c5c20FnAllocUniformMem, elem, heap, 2u, 1u);
            } else {
                callVoid(kUnit038c5c20FnShareUniformTable, elem, readPtr(self + 0x0cu));
                callVoid(kUnit038c5c20FnAllocUniformMem, elem, heap, 2u, 1u);
            }

            writeU8(elem + 0x1a74u, 0u);
            writeU32(elem + 0x1a78u, 0u);
            writeU32(elem + 0x1a7cu, const1);
            writeU32(elem + 0x1a80u, const1);
            writeU32(elem + 0x1a84u, const0);
            writeU32(elem + 0x1a88u, const0);
            writeU32(elem + 0x1a8cu, const1);
            writeU32(elem + 0x1a90u, const1);
            writeU32(elem + 0x1a94u, const1);
            writeU32(elem + 0x1a98u, const0);
            writeU32(elem + 0x1a9cu, const0);
            writeU32(elem + 0x1aa0u, const0);
            writeU32(elem + 0x1aa4u, const2);
            writeU32(elem + 0x1aa8u, const2);

            writeU8(elem + 0x490u, 0u);
            writeU8(elem + 0x491u, 0u);
            writeU8(elem + 0x492u, 0u);
            atomicOrBeU32(elem + 0x49cu, 4u);

            writeU8(elem + 0x60cu, 0u);
            writeU8(elem + 0x60du, 0u);
            writeU8(elem + 0x60eu, 0u);
            atomicOrBeU32(elem + 0x618u, 4u);

            writeU8(elem + 0x904u, 0u);
            writeU8(elem + 0x905u, 0u);
            writeU8(elem + 0x906u, 0u);
            atomicOrBeU32(elem + 0x910u, 4u);

            writeU8(elem + 0x1a77u, 0u);
            writeU8(elem + 0x1a76u, 0u);
            writeU32(elem + 0x1abcu, param0);
            writeU32(elem + 0x1ac0u, param1);
            writeU32(elem + 0x1ac4u, param2);
            writeU32(elem + 0x1ac8u, param3);
            writeU32(elem + 0x1accu, 0x100u);
            callVoid(kUnit038c5c20FnInitTimerQuery, elem + 0x1ad4u, heap);

            for (u32 subIdx = 0u; subIdx < 2u; ++subIdx) {
                u8* const subElem = addGuestOffset(elem, 0xd8cu + subIdx * 0x674u);
                u8* const texBase = addGuestOffset(subElem, 0x408u);
                callVoid(kUnit038c5c20FnInitTexHeader, texBase + 0x000u, 1u, 0x1du, 4u, 4u, 1u, 1u,
                         1u, 0u, 1u);
                callVoid(kUnit038c5c20FnInitTexHeader, texBase + 0x0a0u, 1u, 0x2eu, 4u, 4u, 1u, 1u,
                         1u, 0u, 1u);
                callVoid(kUnit038c5c20FnInitTexHeader, texBase + 0x140u, 1u, 0x2eu, 4u, 4u, 1u, 1u,
                         1u, 0u, 1u);

                for (u32 texIdx = 0u; texIdx < 3u; ++texIdx) {
                    u8* const tex = addGuestOffset(texBase, texIdx * 0xa0u);
                    const u32 sizeA = (readU32(tex + 0x38u) + 0x3fu) & ~0x3fu;
                    const u32 sizeB = (readU32(tex + 0x50u) + 0x3fu) & ~0x3fu;
                    u8* const chunkMem =
                        callPtr(kUnit038c5c20FnOperatorNewAligned, 0x1cu, heap, 4u);
                    botw::GuestLocal<std::array<botw::be<u32>, 3>> chunkInfo{};
                    if (chunkMem != nullptr) {
                        callVoid(kUnit038c5c20FnInitChunkBase, chunkMem);
                        writeU32(chunkMem + 0x18u, kUnit038c5c20ChunkMemVtblAddr);
                        callVoid(kUnit038c5c20FnAllocChunkMem, chunkMem, sizeA, heap, sizeB, 8u);
                        callVoid(kUnit038c5c20FnInitChunkHeader, chunkInfo.ptr()->data(), chunkMem,
                                 0u);
                    } else {
                        callVoid(kUnit038c5c20FnAllocChunkMem, nullptr, sizeA, heap, sizeB, 8u);
                        callVoid(kUnit038c5c20FnInitChunkHeader, chunkInfo.ptr()->data(), nullptr,
                                 0u);
                    }

                    botw::GuestLocal<std::array<botw::be<u32>, 3>> chunkCopy{};
                    (*chunkCopy)[0] = (*chunkInfo)[0];
                    (*chunkCopy)[1] = (*chunkInfo)[1];
                    (*chunkCopy)[2] = (*chunkInfo)[2];
                    callVoid(kUnit038c5c20FnAttachTexMem, tex, chunkCopy.ptr()->data(), 0u);

                    u8* const slot = addGuestOffset(subElem, texIdx * 0x158u);
                    setTexRefForElem(slot, tex);
                    writePtr(subElem + 0x604u + texIdx * 4u, slot);
                }

                callVoid(kUnit038c5c20FnSetTargetIndex, subElem + 0x5e8u, 0u);
                writeU32(subElem + 0x628u, initF0);
                writeU32(subElem + 0x62cu, initF1);
                writeU32(subElem + 0x630u, initF2);
                writeU32(subElem + 0x634u, initF3);
                writeU32(subElem + 0x638u, initF4);
                writeU32(subElem + 0x63cu, initF3);
                writeU32(subElem + 0x640u, initF4);
                writeU32Pair(subElem + 0x644u, pair1);
                writeU32Pair(subElem + 0x64cu, pair0);
                writeU32Pair(subElem + 0x654u, pair2);
                writeU32Pair(subElem + 0x65cu, pair0);
                writeU32Pair(subElem + 0x664u, pair0);
                writeU32Pair(subElem + 0x66cu, pair1);
            }
        }
    }

    botw::GuestLocal<Unit038c5c20SafeString> shaderName{};
    shaderName->cstrAddr = kUnit038c5c20InitShaderNameAddr;
    shaderName->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    const s32 progIdx =
        static_cast<s32>(callU32(kUnit038c5c20FnFindShaderIdx, resMgr, shaderName.ptr()));
    if (progIdx < 0 || static_cast<u32>(progIdx) >= readU32(resMgr + 0x1cu)) {
        writePtr(self + 0x1f8u, nullptr);
    } else {
        writePtr(self + 0x1f8u,
                 addGuestOffset(readPtr(resMgr + 0x20u), static_cast<u32>(progIdx) * 0xacu));
    }

    botw::GuestLocal<Unit038c5c20SafeString> groupName{};
    groupName->cstrAddr = kUnit038c5c20InitGroupNameAddr;
    groupName->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    callVoid(kUnit038c5c20FnInitPassGroup, self + 0x10u, static_cast<u32>(count), groupName.ptr(),
             heap);
}

u8* constructEffectParamIO_038b37c0(u8* self) {
    if (self == nullptr) {
        self = callPtr(kUnit038c5c20FnOperatorNew, 0x4d4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x000u, kUnit038c5c20ParamIOBaseVtblAddr);

    botw::GuestLocal<Unit038c5c20SafeString> ioName{};
    ioName->cstrAddr = kUnit038c5c20ParamIONameAddr;
    ioName->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    callVoid(kUnit038c5c20FnCtorParamIO, self + 0x004u, ioName.ptr(), 0u);

    writeU32(self + 0x000u, kUnit038c5c20ParamIOVtblAddr);
    writeU32(self + 0x024u, kUnit038c5c20ParamIOListVtblAddr);

    if (u8* const modeWord = placementOrNew(self + 0x190u, 4u); modeWord != nullptr) {
        writeU32(modeWord, 2u);
    }
    if (u8* const linkPair = placementOrNew(self + 0x194u, 8u); linkPair != nullptr) {
        writeU32(linkPair + 0x00u, 0u);
        writeU32(linkPair + 0x04u, 0u);
    }
    writeU32(self + 0x19cu, 0u);
    callVoid(kUnit038c5c20FnCtorParamAux, self + 0x1a0u);
    writeU8(self + 0x388u, 0u);

    u8* const paramObj = self + 0x38cu;
    callVoid(kUnit038c5c20FnCtorParamObj, paramObj);
    writeU32(self + 0x3a4u, kUnit038c5c20ParamObjVtblAddr);
    writeU32(self + 0x3a8u, readGuestU32(kUnit038c5c20ParamVecXAddr));
    writeU32(self + 0x3acu, readGuestU32(kUnit038c5c20ParamVecYAddr));
    writeU32(self + 0x3b0u, readGuestU32(kUnit038c5c20ParamVecZAddr));

    for (u32 idx = 0u; idx < 18u; ++idx) {
        u8* const paramPtr = placementOrNew(self + 0x3b4u + idx * 0x10u, 0x10u);
        if (paramPtr != nullptr) {
            callVoid(kUnit038c5c20FnCtorParamBase, paramPtr);
            writeU32(paramPtr + 0x08u, kUnit038c5c20ParamF32VtblAddr);
        }
    }

    for (const auto& entry : kUnit038c5c20ParamTable) {
        botw::GuestLocal<Unit038c5c20SafeString> nameStr{};
        botw::GuestLocal<Unit038c5c20SafeString> labelStr{};
        botw::GuestLocal<Unit038c5c20SafeString> metaStr{};
        nameStr->cstrAddr = entry.nameAddr;
        nameStr->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
        labelStr->cstrAddr = entry.labelAddr;
        labelStr->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
        metaStr->cstrAddr = kUnit038c5c20EmptyMetaStrAddr;
        metaStr->vtblAddr = kUnit038c5c20SafeStringVtblAddr;

        u8* const paramPtr = self + entry.offset;
        callVoid(kUnit038c5c20FnInitParamNode, paramPtr, nameStr.ptr(), labelStr.ptr(),
                 metaStr.ptr(), paramObj);
        writeU32(paramPtr + 0x0cu, readGuestU32(entry.defaultAddr));
    }

    botw::GuestLocal<Unit038c5c20SafeString> objName{};
    objName->cstrAddr = kUnit038c5c20ParamObjNameAddr;
    objName->vtblAddr = kUnit038c5c20SafeStringVtblAddr;
    callVoid(kUnit038c5c20FnAddParamObj, self + 0x004u, paramObj, objName.ptr());

    return self;
}

} // namespace ksys

BOTW_EXPORT(0x038c0780, &ksys::renderEffectPass_038c0780);
BOTW_EXPORT(0x038b1f30, &ksys::renderMultiPass_038b1f30);
BOTW_EXPORT(0x038c14f0, &ksys::renderMaskPass_038c14f0);
BOTW_EXPORT(0x038b08d8, &ksys::initializeEffectBuffers_038b08d8);
BOTW_EXPORT(0x038b37c0, &ksys::constructEffectParamIO_038b37c0);
