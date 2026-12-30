#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033e96d8 {

constexpr u32 kSplitStringAddr = 0x030ac648u;
constexpr u32 kGetCsAddr = 0x030ac724u;
constexpr u32 kAssureTermAddr = 0x030b0fbcu;
constexpr u32 kLockCsAddr = 0x030bb668u;
constexpr u32 kUnlockCsAddr = 0x030bb69cu;
constexpr u32 kGetCamPosAddr = 0x030bedb8u;
constexpr u32 kRotateVecByCamAddr = 0x030bee28u;
constexpr u32 kGetCamAtAddr = 0x030bee60u;
constexpr u32 kDestroyCamAddr = 0x030bf26cu;
constexpr u32 kInitRenderStateAddr = 0x030c0928u;
constexpr u32 kApplyRenderStateAddr = 0x030c0a80u;
constexpr u32 kSetProjFovAddr = 0x030c16d0u;
constexpr u32 kInitViewportAddr = 0x030c40dcu;
constexpr u32 kMakeViewportRectAddr = 0x030c4190u;
constexpr u32 kMakeSrtMtxAddr = 0x0243f28cu;
constexpr u32 kBindColorTargetAddr = 0x02f4c3c0u;
constexpr u32 kRegisterModelPass3Addr = 0x033bebf0u;
constexpr u32 kRegisterModelPass0Addr = 0x033e7c84u;
constexpr u32 kBindDepthTargetAddr = 0x033ea154u;
constexpr u32 kSetupMaterialExtraAddr = 0x033eb460u;
constexpr u32 kPostSetupModelAAddr = 0x033eb47cu;
constexpr u32 kPostSetupModelBAddr = 0x033eb688u;
constexpr u32 kRegisterModelBoxAddr = 0x038a63d0u;
constexpr u32 kRegisterModelPass2Addr = 0x038a9f60u;
constexpr u32 kEvalBoolStrAddr = 0x0396e0ccu;
constexpr u32 kCheckMatFlagAddr = 0x03971934u;
constexpr u32 kBeginSceneFrameAddr = 0x0399b8d8u;
constexpr u32 kSetSceneCameraAddr = 0x0399bcf0u;
constexpr u32 kSubmitSceneDrawAddr = 0x0399be9cu;
constexpr u32 kEndScenePassAddr = 0x0399c16cu;
constexpr u32 kBeginScenePassAddr = 0x0399c200u;
constexpr u32 kInitDrawDescAddr = 0x0399c334u;
constexpr u32 kPrepareDrawListAddr = 0x0399d544u;
constexpr u32 kCalcShapeBoundAddr = 0x0399e130u;
constexpr u32 kSetModelPassFlagAddr = 0x039e475cu;
constexpr u32 kClearModelOptAddr = 0x039e483cu;
constexpr u32 kSetMatPassMaskAddr = 0x039e4934u;
constexpr u32 kSetModelMaskAddr = 0x039e4b60u;
constexpr u32 kSetModelModeAddr = 0x039e5100u;
constexpr u32 kSetModelChannelAddr = 0x039e5278u;
constexpr u32 kSetUboFlipAddr = 0x03a0a5a0u;
constexpr u32 kSetViewportScaleUbosAddr = 0x03a0a80cu;
constexpr u32 kGetMatSamplerTexAddr = 0x03a64924u;
constexpr u32 kGetMatSamplerNameAddr = 0x03a64a34u;
constexpr u32 kClearRenderBufferAddr = 0x03a76b2cu;
constexpr u32 kFlushRenderTargetAddr = 0x03a775ecu;
constexpr u32 kGetTexHeightAddr = 0x03a7e470u;
constexpr u32 kInitTexSamplerAddr = 0x03a82dc8u;
constexpr u32 kSubmitDebugDrawAddr = 0x03ab3e60u;
constexpr u32 kAllocTempTexAddr = 0x03ac47c0u;
constexpr u32 kFreeTempTexAddr = 0x03ac4e2cu;
constexpr u32 kInitTexDataAddr = 0x03aee148u;
constexpr u32 kLookupDictAddr = 0x03c06fd4u;
constexpr u32 kCopyMtx34Addr = 0x03c6fe5cu;
constexpr u32 kMulMtx34Addr = 0x03c6fe90u;
constexpr u32 kRegisterAtExitAddr = 0x0420ce6cu;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kLookAtCamVtblAddr = 0x1027b294u;

constexpr u32 kAtExitNodeAddr = 0x1046f358u;
constexpr u32 kGlobalModelMgrPtrAddr = 0x1046f428u;
constexpr u32 kTempTexMgrPtrAddr = 0x1047eb9cu;
constexpr u32 kFallbackTexMgrPtrAddr = 0x1047ebc8u;

constexpr u32 kModelRttiFlagAddr = 0x10486344u;
constexpr u32 kModelRttiDescAddr = 0x10486b2cu;
constexpr u32 kModelRttiVtbl801cAddr = 0x102be210u;
constexpr u32 kSkipRttiFlagAddr = 0x1048637cu;
constexpr u32 kSkipRttiDescAddr = 0x10493bbcu;
constexpr u32 kModelRttiVtblB704Addr = 0x102be580u;

constexpr u32 kStaticNamesTableAddr = 0x10493b04u;
constexpr u32 kStaticNamesPtrAddr = 0x10493b44u;
constexpr u32 kStaticNamesInitFlagAddr = 0x10493b48u;
constexpr u32 kStaticStrObjAddr = 0x10493b4cu;
constexpr u32 kStaticStrInitFlagAddr = 0x10493b70u;
constexpr u32 kStaticStrMidVtblAddr = 0x102be0d0u;
constexpr u32 kStaticStrFinVtblAddr = 0x102be100u;
constexpr u32 kStaticStrSrcAddr = 0x102be3d8u;

constexpr u32 kConstZeroAddr = 0x102be42cu;
constexpr u32 kConstOneAddr = 0x102be47cu;
constexpr u32 kConstFovScaleAddr = 0x102be480u;
constexpr u32 kConstU32BiasAddr = 0x102be488u;
constexpr u32 kConstHalfAddr = 0x102be490u;
constexpr u32 kConstThreeAddr = 0x102be494u;
constexpr u32 kColorTexNameAddr = 0x102be4a0u;
constexpr u32 kDepthTexNameAddr = 0x102be4b8u;
constexpr u32 kPassDescNameAddr = 0x102be4d0u;
constexpr u32 kSamplerMatchNameAddr = 0x102be4dcu;

constexpr u32 kConstInvScaleNumAddr = 0x102be744u;
constexpr u32 kConstAabbMaxAddr = 0x102be794u;
constexpr u32 kConstAabbMinAddr = 0x102be798u;
constexpr u32 kConstInvScaleDenAddr = 0x102be79cu;
constexpr u32 kDictMatchValAddr = 0x102be7a0u;
constexpr u32 kModelSuffixStrAddr = 0x102be7a4u;
constexpr u32 kMatFlagAStrAddr = 0x102be7acu;
constexpr u32 kMatFlagCStrAddr = 0x102be7ccu;
constexpr u32 kMatFlagPairBStrAddr = 0x102be7f0u;
constexpr u32 kDictSubKeyAddr = 0x102be818u;
constexpr u32 kMatFlagBStrAddr = 0x102be830u;
constexpr u32 kDictDepthKeyAddr = 0x102be848u;
constexpr u32 kMatParamScaleNameAddr = 0x102be864u;
constexpr u32 kMatFlagPairAStrAddr = 0x102be878u;

constexpr u32 kIdentityMtxSrcAddr = 0x10549864u;
constexpr u32 kDefaultVecParamAddr = 0x10549dc8u;
constexpr u32 kDefaultVecZeroAddr = 0x10549dd0u;
constexpr u32 kDefaultVecAxisAddr = 0x10549de8u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 0x0c);

inline u8* offsetGuest(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuest(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* base, s32 offset) { return *offsetGuest(base, offset); }

inline u16 readU16(const u8* base, s32 offset) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(offsetGuest(base, offset)));
}

inline s16 readS16(const u8* base, s32 offset) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(offsetGuest(base, offset)));
}

inline u32 readU32(const u8* base, s32 offset) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(offsetGuest(base, offset)));
}

inline s32 readS32(const u8* base, s32 offset) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(offsetGuest(base, offset)));
}

inline f32 readF32(const u8* base, s32 offset) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(offsetGuest(base, offset)));
}

inline void writeU8(u8* base, s32 offset, u8 value) { *offsetGuest(base, offset) = value; }

inline void writeU16(u8* base, s32 offset, u16 value) {
    *reinterpret_cast<botw::be<u16>*>(offsetGuest(base, offset)) = value;
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = value;
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(offsetGuest(base, offset)) = value;
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u16 readGlobalU16(u32 addr) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(addr));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline f64 readGlobalF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
}

inline void writeGlobalU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline void writeGlobalU16(u32 addr, u16 value) {
    *botw::guest_to_host<botw::be<u16>>(addr) = value;
}

inline void writeGlobalU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return cond >= 0.0f ? ifGeZero : ifLtOrNan;
}

inline f32 u32ToF32ViaBias(u32 val) {
    const u64 bits = (0x43300000ull << 32u) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGlobalF64(kConstU32BiasAddr));
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 cHalf = readGlobalF32(kConstHalfAddr);
    const f32 cThree = readGlobalF32(kConstThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(cHalf));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = std::fmaf(-estSq, x, cThree);
    return refined * halfEst;
}

inline void copySafeStringIntoBuffered(u32 dstBufferedAddr, u8* srcSafeStr) {
    const u32 dstBufAddr = readGlobalU32(dstBufferedAddr);
    const u32 srcVtbl1 = readU32(srcSafeStr, 4);
    botw::abi::call<void>(readGlobalU32(srcVtbl1 + 28u), srcSafeStr);
    const u32 srcBufAddr = readU32(srcSafeStr, 0);
    if (dstBufAddr == srcBufAddr)
        return;

    const u32 srcVtbl2 = readU32(srcSafeStr, 4);
    botw::abi::call<void>(readGlobalU32(srcVtbl2 + 28u), srcSafeStr);

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const u32 scanAddr = readU32(srcSafeStr, 0);
    s32 length = 0;
    while (readGlobalU8(scanAddr + static_cast<u32>(length)) != nullChar) {
        ++length;
        if (length > 0x80000) {
            length = 0;
            break;
        }
    }
    const s32 maxLen = static_cast<s32>(readGlobalU32(dstBufferedAddr + 8u));
    if (length >= maxLen)
        length = maxLen - 1;

    botw::abi::call<void>(kOSBlockMoveAddr, dstBufAddr, srcBufAddr, static_cast<u32>(length), 0u);
    writeGlobalU8(dstBufAddr + static_cast<u32>(length), nullChar);
}

inline void initStaticShaderNamesLocked() {
    if (readGlobalU32(kStaticNamesPtrAddr) != 0u)
        return;
    if (readGlobalU32(kStaticStrInitFlagAddr) == 0u) {
        writeGlobalU32(kStaticStrInitFlagAddr, 1u);
        writeGlobalU32(kStaticStrObjAddr + 0u, kStaticStrObjAddr + 12u);
        writeGlobalU32(kStaticStrObjAddr + 4u, kBufferedSafeStringVtblAddr);
        writeGlobalU32(kStaticStrObjAddr + 8u, 23u);
        botw::abi::call<void>(kAssureTermAddr, kStaticStrObjAddr);
        writeGlobalU32(kStaticStrObjAddr + 4u, kStaticStrMidVtblAddr);

        botw::GuestLocal<GuestSafeString> srcStr;
        srcStr.ptr()->cstr = kStaticStrSrcAddr;
        srcStr.ptr()->vtbl = kSafeStringVtblAddr;
        copySafeStringIntoBuffered(kStaticStrObjAddr, reinterpret_cast<u8*>(srcStr.ptr()));

        writeGlobalU32(kStaticStrObjAddr + 4u, kStaticStrFinVtblAddr);
        botw::abi::call<void>(kRegisterAtExitAddr, kAtExitNodeAddr);
    }

    const u32 vtbl1 = readGlobalU32(kStaticStrObjAddr + 4u);
    botw::abi::call<void>(readGlobalU32(vtbl1 + 28u), kStaticStrObjAddr);

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const u32 strAddr = readGlobalU32(kStaticStrObjAddr + 0u);
    s32 len = 0;
    bool overflow = false;
    while (readGlobalU8(strAddr + static_cast<u32>(len)) != nullChar) {
        ++len;
        if (len > 0x80000) {
            overflow = true;
            break;
        }
    }
    if (!overflow && len == 22) {
        const u32 vtbl2 = readGlobalU32(kStaticStrObjAddr + 4u);
        botw::abi::call<void>(readGlobalU32(vtbl2 + 28u), kStaticStrObjAddr);
        botw::abi::call<void>(kSplitStringAddr, kStaticNamesTableAddr,
                              readGlobalU32(kStaticStrObjAddr + 0u), 2u);
    }
    writeGlobalU32(kStaticNamesPtrAddr, kStaticNamesTableAddr);
}

inline void ensureStaticShaderNames() {
    if (readGlobalU32(kStaticNamesInitFlagAddr) == 0u) {
        writeGlobalU32(kStaticNamesPtrAddr, 0u);
        writeGlobalU32(kStaticNamesInitFlagAddr, 1u);
        const u32 cs = botw::abi::call<u32>(kGetCsAddr);
        botw::abi::call<void>(kLockCsAddr, cs);
        initStaticShaderNamesLocked();
        botw::abi::call<void>(kUnlockCsAddr, cs);
    } else if (readGlobalU32(kStaticNamesPtrAddr) == 0u) {
        const u32 cs = botw::abi::call<u32>(kGetCsAddr);
        botw::abi::call<void>(kLockCsAddr, cs);
        initStaticShaderNamesLocked();
        botw::abi::call<void>(kUnlockCsAddr, cs);
    }
}

inline bool compareGuestSafeStrings(u32 lhsCstrAddr, u32 rhsCstrAddr) {
    botw::GuestLocal<GuestSafeString> lhs;
    botw::GuestLocal<GuestSafeString> rhs;
    lhs.ptr()->cstr = lhsCstrAddr;
    lhs.ptr()->vtbl = kSafeStringVtblAddr;
    rhs.ptr()->cstr = rhsCstrAddr;
    rhs.ptr()->vtbl = kSafeStringVtblAddr;

    botw::abi::call<void>(readGlobalU32(kSafeStringVtblAddr + 28u), lhs.ptr());
    botw::abi::call<void>(readGlobalU32(static_cast<u32>(lhs.ptr()->vtbl) + 28u), lhs.ptr());
    const u32 lhsPtr = static_cast<u32>(lhs.ptr()->cstr);
    botw::abi::call<void>(readGlobalU32(static_cast<u32>(rhs.ptr()->vtbl) + 28u), rhs.ptr());
    const u32 rhsPtr = static_cast<u32>(rhs.ptr()->cstr);
    if (lhsPtr == rhsPtr)
        return true;

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const u32 lhsScan = static_cast<u32>(lhs.ptr()->cstr);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 cL = readGlobalU8(lhsScan + i);
        const u8 cR = readGlobalU8(rhsPtr + i);
        if (cL != cR)
            return false;
        if (cL == nullChar)
            return true;
    }
    return false;
}

inline void finishShadowCameraUpdate(u8* self) {
    const u32 camVtbl = readU32(self, 224);
    u8* camObj = offsetGuest(self, 176);
    botw::abi::call<void>(readGlobalU32(camVtbl + 36u), camObj, camObj);
    botw::abi::call<void>(kSetSceneCameraAddr, offsetGuest(self, 976), 0u, camObj,
                          offsetGuest(self, 276), camObj);
    const u32 uboObj = readU32(self, 1400);
    u8* vpPtr = offsetGuest(self, 1544);
    u8* rectPtr = offsetGuest(self, 1608);
    writeU32(self, 1408, botw::host_to_guest(vpPtr));
    writeU32(self, 1412, botw::host_to_guest(rectPtr));
    botw::abi::call<void>(kSetViewportScaleUbosAddr, uboObj, vpPtr, rectPtr);
}

} // namespace detail_033e96d8
#endif

void submitModelDrawList(u8* self, u8* model) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033e96d8;
    if (readGlobalU32(kModelRttiFlagAddr) == 0u) {
        writeGlobalU32(kModelRttiFlagAddr, 1u);
        writeGlobalU32(kModelRttiDescAddr, kModelRttiVtbl801cAddr);
    }

    u8* castModel = nullptr;
    if (model != nullptr) {
        const u32 vtbl = readU32(model, 116);
        const u32 matched =
            botw::abi::call<u32>(readGlobalU32(vtbl + 12u), model, kModelRttiDescAddr);
        if (matched != 0u)
            castModel = model;
    }

    const u32 listHolderAddr = readU32(model, 84);
    const u32 listPtrAddr = readGlobalU32(listHolderAddr);
    if (listPtrAddr == 0u)
        return;

    const f32 planeX = readF32(self, 208);
    const f32 planeY = readF32(self, 212);
    const f32 planeZ = readF32(self, 216);
    const f32 planeW = readF32(self, 220);

    const u8 bufIdx = readU8(self, 3296);
    u8* flagBufDesc = offsetGuest(self, 3280 + static_cast<s32>(bufIdx) * 8);
    const u8 entryIdx = readGlobalU8(listPtrAddr + 16u);
    const u32 flagCap = readU32(flagBufDesc, 0);
    u32 flagDataAddr = readU32(flagBufDesc, 4);
    if (static_cast<u32>(entryIdx) < flagCap)
        flagDataAddr += static_cast<u32>(entryIdx);
    writeGlobalU8(flagDataAddr, 1u);

    const u32 elemCount = readGlobalU32(listPtrAddr);
    u32 curAddr = readGlobalU32(listPtrAddr + 4u);
    const u32 endAddr = curAddr + elemCount * 84u;
    if (curAddr == endAddr)
        return;

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    const f32 cOne = readGlobalF32(kConstOneAddr);

    do {
        u8* elem = botw::guest_to_host<u8>(curAddr);
        u8 flags = readU8(elem, 79);
        if (flags != 0u) {
            const s32 matIdx = static_cast<s32>(readS16(elem, 76));
            if ((flags & 1u) != 0u) {
                ensureStaticShaderNames();
                const u32 namesAddr = readGlobalU32(kStaticNamesPtrAddr);
                botw::GuestLocal<GuestSafeString> paramName;
                paramName.ptr()->cstr = readGlobalU32(namesAddr);
                paramName.ptr()->vtbl = kSafeStringVtblAddr;
                const u32 vtbl = readU32(model, 116);
                const s32 paramIdx = botw::abi::call<s32>(readGlobalU32(vtbl + 212u), model, matIdx,
                                                          paramName.ptr());
                if (paramIdx != -1) {
                    const u32 vtbl2 = readU32(model, 116);
                    botw::abi::call<void>(readGlobalU32(vtbl2 + 348u), model, matIdx, paramIdx,
                                          offsetGuest(elem, 16));
                }
                flags = readU8(elem, 79);
            }

            if ((flags & 2u) != 0u) {
                const u32 vtbl = readU32(model, 116);
                botw::abi::call<void>(readGlobalU32(vtbl + 436u), model, matIdx,
                                      static_cast<u32>((flags >> 4u) & 1u));
                flags = readU8(elem, 79);
            }

            if ((flags & 8u) != 0u) {
                ensureStaticShaderNames();
                const u32 namesAddr = readGlobalU32(kStaticNamesPtrAddr);
                botw::GuestLocal<GuestSafeString> paramName;
                paramName.ptr()->cstr = readGlobalU32(namesAddr + 4u);
                paramName.ptr()->vtbl = kSafeStringVtblAddr;
                const u32 vtbl = readU32(model, 116);
                const s32 paramIdx = botw::abi::call<s32>(readGlobalU32(vtbl + 212u), model, matIdx,
                                                          paramName.ptr());
                if (paramIdx != -1) {
                    const u32 vtbl2 = readU32(model, 116);
                    botw::abi::call<void>(readGlobalU32(vtbl2 + 380u), model, matIdx, paramIdx,
                                          kDefaultVecParamAddr, offsetGuest(elem, 68), cZero);
                }
                flags = readU8(elem, 79);
            }

            if ((flags & 4u) != 0u) {
                const u16 shapeCount = readU16(model, 14);
                if (shapeCount != 0u) {
                    const u32 shapePtrArr = readU32(model, 24);
                    for (u32 s = 0u; s < static_cast<u32>(shapeCount); ++s) {
                        const u32 shapeEntry = readGlobalU32(shapePtrArr + s * 4u);
                        if (static_cast<u32>(readGlobalU16(shapeEntry + 10u)) ==
                            static_cast<u32>(matIdx)) {
                            const u16 idx8 = readGlobalU16(shapeEntry + 8u);
                            const u32 boneObj = readGlobalU32(readU32(castModel, 160) +
                                                              static_cast<u32>(idx8) * 52u);
                            const u32 boneIdx = static_cast<u32>(readGlobalU16(boneObj + 16u));
                            if (boneIdx != 0xffffffffu) {
                                const u32 skelBase = readGlobalU32(readU32(castModel, 156) + 8u);
                                const u16 parentBone = readGlobalU16(skelBase + boneIdx * 64u + 6u);
                                if (parentBone != 0xffffu) {
                                    botw::GuestLocal<std::array<u8, 48>> localMtx;
                                    botw::GuestLocal<std::array<u8, 48>> parentMtx;
                                    botw::abi::call<void>(
                                        kMakeSrtMtxAddr, localMtx.ptr(), offsetGuest(elem, 56),
                                        offsetGuest(elem, 44), offsetGuest(elem, 32));
                                    const u32 vtbl1 = readU32(model, 116);
                                    botw::abi::call<void>(readGlobalU32(vtbl1 + 116u), model,
                                                          parentMtx.ptr(),
                                                          static_cast<u32>(parentBone));
                                    botw::abi::call<void>(kMulMtx34Addr, parentMtx.ptr(),
                                                          localMtx.ptr(), localMtx.ptr());
                                    const u32 vtbl2 = readU32(model, 116);
                                    botw::abi::call<void>(readGlobalU32(vtbl2 + 108u), model,
                                                          localMtx.ptr(), boneIdx);
                                }
                            }
                            break;
                        }
                    }
                }
            }
            writeU8(elem, 81, 1u);
        }

        const u32 subCount = readU32(elem, 0);
        u32 subCur = readU32(elem, 4);
        const u32 subEnd = subCur + subCount * 8u;
        while (subCur != subEnd) {
            u8* sub = botw::guest_to_host<u8>(subCur);
            const s32 shapeId = static_cast<s32>(readS16(sub, 0));
            const u32 modelVtbl = readU32(model, 116);
            u8* shapeObj = botw::abi::call<u8*>(readGlobalU32(modelVtbl + 468u), model, shapeId);
            const u32 shapeVtbl = readU32(shapeObj, 16);
            const u32 visible = botw::abi::call<u32>(readGlobalU32(shapeVtbl + 44u), shapeObj);
            if (visible != 0u) {
                const u32 drawIdx = readU32(self, 1540);
                writeU32(self, 1540, drawIdx + 1u);

                botw::GuestLocal<std::array<botw::be<u32>, 4>> boundSphereRaw;
                (*boundSphereRaw.ptr())[0] = readGlobalU32(kDefaultVecZeroAddr + 0u);
                (*boundSphereRaw.ptr())[1] = readGlobalU32(kDefaultVecZeroAddr + 4u);
                (*boundSphereRaw.ptr())[2] = readGlobalU32(kDefaultVecZeroAddr + 8u);
                (*boundSphereRaw.ptr())[3] = std::bit_cast<u32>(cZero);
                botw::abi::call<void>(kCalcShapeBoundAddr, shapeObj, boundSphereRaw.ptr());

                const u8* bs = reinterpret_cast<const u8*>(boundSphereRaw.ptr()->data());
                const f32 bx = readF32(bs, 0);
                const f32 by = readF32(bs, 4);
                const f32 bz = readF32(bs, 8);
                const f32 br = readF32(bs, 12);
                const f32 p0 = std::fmaf(bz, planeZ, bx * planeX);
                const f32 p1 = std::fmaf(cOne, planeW, by * planeY);
                const f32 depth = (p0 + p1) + br;

                u32 sortMask = readU32(sub, 4);
                if ((readU8(elem, 79) & 0x20u) != 0u) {
                    const s8 subByte2 = static_cast<s8>(readU8(sub, 2));
                    if (subByte2 < 0) {
                        const u32 sh = static_cast<u32>(static_cast<s32>(subByte2) + 8);
                        sortMask = (sh < 32u) ? (1u << sh) : 0u;
                    }
                }

                const u32 cap1 = readU32(self, 1488);
                const u32 base1 = readU32(self, 1492);
                const u32 shapeField4 = readU32(shapeObj, 4);
                const u32 itemAddr1 = (drawIdx < cap1) ? (base1 + drawIdx * 20u) : base1;
                u8* item = botw::guest_to_host<u8>(itemAddr1);
                writeU32(item, 0, botw::host_to_guest(shapeObj));
                writeU32(item, 4, sortMask);
                writeU16(item, 10, 0xffffu);
                writeU8(item, 8, readU8(shapeObj, 12));
                const u32 shapeVtbl2 = readU32(shapeObj, 16);
                const u32 passVal = botw::abi::call<u32>(readGlobalU32(shapeVtbl2 + 28u), shapeObj);
                writeU32(item, 12, shapeField4);
                writeF32(item, 16, depth);
                writeU8(item, 9, static_cast<u8>((passVal << 2u) & 0xffu));

                const u32 cap2 = readU32(self, 1488);
                const u32 base2 = readU32(self, 1492);
                const u32 itemAddr2 = (drawIdx < cap2) ? (base2 + drawIdx * 20u) : base2;

                const u32 outIdx = readU32(self, 1536);
                writeU32(self, 1536, outIdx + 1u);
                writeGlobalU32(readU32(self, 1528) + outIdx * 4u, itemAddr2);
            }
            subCur += 8u;
        }
        curAddr += 84u;
    } while (curAddr != endAddr);
#else
    (void)self;
    (void)model;
#endif
}

void updateShadowCamera(u8* self, u8* camera) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033e96d8;
    const u8 flip = static_cast<u8>(1u - static_cast<u32>(readU8(self, 472)));
    writeU8(self, 472, flip);
    botw::abi::call<void>(kBeginSceneFrameAddr, offsetGuest(self, 976));
    botw::abi::call<void>(kSetUboFlipAddr, readU32(self, 1400), 0u,
                          static_cast<u32>(readU8(self, 472)));

    const f32 fovBase = readF32(self, 460);
    const f32 nearPlane = readF32(self, 464);
    const f32 farPlane = readF32(self, 468);
    writeF32(self, 424, nearPlane);
    writeF32(self, 428, farPlane);
    writeU8(self, 276, 1u);
    botw::abi::call<void>(kSetProjFovAddr, offsetGuest(self, 276),
                          fovBase * readGlobalF32(kConstFovScaleAddr));

    const f32 widthF = u32ToF32ViaBias(readU32(self, 68));
    const f32 heightF = u32ToF32ViaBias(readU32(self, 72));
    const u32 flags = readU32(self, 4);
    writeU8(self, 276, 1u);
    writeF32(self, 448, widthF / heightF);

    if ((flags & 2u) != 0u) {
        botw::abi::call<void>(kCopyMtx34Addr, camera, offsetGuest(self, 228));
        finishShadowCameraUpdate(self);
        return;
    }

    if ((flags & 4u) != 0u) {
        botw::GuestLocal<GuestVec3> camAtOut;
        botw::GuestLocal<GuestVec3> camPosOut;
        botw::abi::call<void>(kGetCamAtAddr, offsetGuest(self, 76), camAtOut.ptr());
        botw::abi::call<void>(kGetCamPosAddr, offsetGuest(self, 76), camPosOut.ptr());

        f32 dx = readF32(self, 476) - static_cast<f32>(camPosOut.ptr()->x);
        f32 dy = readF32(self, 480) - static_cast<f32>(camPosOut.ptr()->y);
        f32 dz = readF32(self, 484) - static_cast<f32>(camPosOut.ptr()->z);

        const f32 cZero = readGlobalF32(kConstZeroAddr);
        f32 dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (dist > cZero) {
            const f32 inv = invSqrt(dist);
            dx *= inv;
            dy *= inv;
            dz *= inv;
            dist *= inv;
        }

        botw::GuestLocal<GuestVec3> dirLocal;
        dirLocal.ptr()->x = dx;
        dirLocal.ptr()->y = dy;
        dirLocal.ptr()->z = dz;
        botw::abi::call<void>(kRotateVecByCamAddr, camera, dirLocal.ptr());

        const f32 posX = readF32(self, 476) + static_cast<f32>(dirLocal.ptr()->x) * dist;
        const f32 posY = readF32(self, 480) + static_cast<f32>(dirLocal.ptr()->y) * dist;
        const f32 posZ = readF32(self, 484) + static_cast<f32>(dirLocal.ptr()->z) * dist;

        botw::GuestLocal<std::array<u8, 88>> lookAtCamStorage;
        u8* lookAtCam = lookAtCamStorage.ptr()->data();
        for (u32 i = 0u; i < 12u; ++i)
            writeU32(lookAtCam, static_cast<s32>(i * 4u),
                     readGlobalU32(kIdentityMtxSrcAddr + i * 4u));
        writeU32(lookAtCam, 48, kLookAtCamVtblAddr);
        writeF32(lookAtCam, 52, posX);
        writeF32(lookAtCam, 56, posY);
        writeF32(lookAtCam, 60, posZ);
        writeF32(lookAtCam, 64, readF32(self, 476));
        writeF32(lookAtCam, 68, readF32(self, 480));
        writeF32(lookAtCam, 72, readF32(self, 484));

        f32 ux = readGlobalF32(kDefaultVecAxisAddr + 0u);
        f32 uy = readGlobalF32(kDefaultVecAxisAddr + 4u);
        f32 uz = readGlobalF32(kDefaultVecAxisAddr + 8u);
        writeF32(lookAtCam, 76, ux);
        writeF32(lookAtCam, 80, uy);
        writeF32(lookAtCam, 84, uz);
        const f32 upLenSq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
        if (upLenSq > cZero) {
            const f32 inv = invSqrt(upLenSq);
            writeF32(lookAtCam, 76, ux * inv);
            writeF32(lookAtCam, 80, uy * inv);
            writeF32(lookAtCam, 84, uz * inv);
        }

        const u32 lookAtVtbl = readU32(lookAtCam, 48);
        botw::abi::call<void>(readGlobalU32(lookAtVtbl + 36u), lookAtCam, lookAtCam);
        botw::abi::call<void>(kCopyMtx34Addr, lookAtCam, offsetGuest(self, 228));
        botw::abi::call<void>(kDestroyCamAddr, lookAtCam, 2u);
        finishShadowCameraUpdate(self);
        return;
    }

    botw::abi::call<void>(kCopyMtx34Addr, offsetGuest(self, 76), offsetGuest(self, 228));
    finishShadowCameraUpdate(self);
#else
    (void)self;
    (void)camera;
#endif
}

void renderShadowPass(u8* self, u8* drawContext) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033e96d8;
    const s32 drawCount = readS32(self, 1536);
    if (drawCount <= 0 || readU32(self, 1632) != 0u) {
        const u32 fallbackMgr = readGlobalU32(kFallbackTexMgrPtrAddr);
        const u32 fallbackTex = readGlobalU32(fallbackMgr + 56u);
        botw::abi::call<void>(kInitTexSamplerAddr, offsetGuest(self, 1636), fallbackTex + 168u);
        return;
    }

    const u32 texMgr = readGlobalU32(kTempTexMgrPtrAddr);
    botw::GuestLocal<GuestSafeString> texName;
    texName.ptr()->cstr = kColorTexNameAddr;
    texName.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 colorTex =
        botw::abi::call<u32>(kAllocTempTexAddr, texMgr, drawContext, texName.ptr(), 29u,
                             readU32(self, 68), readU32(self, 72), 1u, 0u, 0u, 1u, 0u);
    writeU32(self, 1632, colorTex);
    botw::abi::call<void>(kInitTexSamplerAddr, offsetGuest(self, 1636), colorTex);

    texName.ptr()->cstr = kDepthTexNameAddr;
    texName.ptr()->vtbl = kSafeStringVtblAddr;
    const u32 colorTexObj = readU32(self, 1632);
    s32 depthW = static_cast<s32>(readGlobalU32(colorTexObj + 28u));
    if (depthW < 1)
        depthW = 1;
    s32 depthH = botw::abi::call<s32>(kGetTexHeightAddr, colorTexObj);
    const s32 texH = static_cast<s32>(readGlobalU32(colorTexObj + 32u));
    if (texH > depthH)
        depthH = texH;
    const u32 depthTex = botw::abi::call<u32>(kAllocTempTexAddr, texMgr, drawContext, texName.ptr(),
                                              60u, static_cast<u32>(depthW),
                                              static_cast<u32>(depthH), 1u, 0u, 0u, 1u, 0u);

    const f32 wf = u32ToF32ViaBias(readU32(self, 68));
    const f32 hf = u32ToF32ViaBias(readU32(self, 72));
    const f32 cZero = readGlobalF32(kConstZeroAddr);
    writeF32(self, 1544, wf);
    writeF32(self, 1548, hf);
    const f32 xMin = (cZero < wf) ? cZero : wf;
    const f32 xMax = (cZero < wf) ? wf : cZero;
    const f32 yMin = (cZero < hf) ? cZero : hf;
    const f32 yMax = (cZero < hf) ? hf : cZero;
    writeF32(self, 1552, xMin);
    writeF32(self, 1556, yMin);
    writeF32(self, 1560, xMax);
    writeF32(self, 1564, yMax);
    botw::abi::call<void>(kInitViewportAddr, offsetGuest(self, 1608), offsetGuest(self, 1544));
    botw::abi::call<void>(kBindColorTargetAddr, offsetGuest(self, 2016), readU32(self, 1632),
                          static_cast<u32>(readU8(self, 2182)),
                          static_cast<u32>(readU16(self, 2180)));
    botw::abi::call<void>(kBindDepthTargetAddr, offsetGuest(self, 2360), depthTex,
                          static_cast<u32>(readU8(self, 2526)),
                          static_cast<u32>(readU16(self, 2524)));

    botw::abi::call<void>(kBeginScenePassAddr, offsetGuest(self, 976), drawContext, 0u);
    botw::abi::call<void>(kPrepareDrawListAddr, offsetGuest(self, 1500));

    const u32 modelAddr = readU32(self, 3264);
    const u32 modelVtbl = readGlobalU32(modelAddr + 116u);
    const s32 matCount = botw::abi::call<s32>(readGlobalU32(modelVtbl + 188u), modelAddr);
    u8* targetSampler = offsetGuest(self, 2880);
    if (matCount > 0) {
        for (s32 i = 0; i < matCount; ++i) {
            const u32 m = readU32(self, 3264);
            const u32 matEntryAddr = readGlobalU32(m + 164u) + static_cast<u32>(i) * 64u;
            const u32 matDataAddr = readGlobalU32(matEntryAddr);
            const u32 samplerCount = static_cast<u32>(readGlobalU8(matDataAddr + 17u));
            for (u32 j = 0u; j < samplerCount; ++j) {
                const u32 samplerName =
                    botw::abi::call<u32>(kGetMatSamplerNameAddr, matEntryAddr, j);
                if (compareGuestSafeStrings(samplerName, kSamplerMatchNameAddr)) {
                    const u32 texHandle =
                        botw::abi::call<u32>(kGetMatSamplerTexAddr, matEntryAddr, j);
                    botw::abi::call<void>(kInitTexDataAddr, offsetGuest(self, 2720), texHandle);
                    botw::abi::call<void>(kInitTexSamplerAddr, targetSampler,
                                          offsetGuest(self, 2720));
                    break;
                }
            }
        }
    }
    writeU32(self, 1084, botw::host_to_guest(targetSampler));

    const f32 cOne = readGlobalF32(kConstOneAddr);
    botw::GuestLocal<std::array<botw::be<f32>, 4>> clearColor;
    (*clearColor.ptr())[0] = cZero;
    (*clearColor.ptr())[1] = cZero;
    (*clearColor.ptr())[2] = cZero;
    (*clearColor.ptr())[3] = cZero;
    botw::GuestLocal<std::array<u8, 24>> rect1;
    const u32 rectRet1 =
        botw::abi::call<u32>(kMakeViewportRectAddr, rect1.ptr(), offsetGuest(self, 1544));
    botw::abi::call<void>(kClearRenderBufferAddr, offsetGuest(self, 1544), drawContext, 0u, 3u,
                          clearColor.ptr(), 0u, rectRet1, 1u, cOne);

    botw::GuestLocal<GuestSafeString> passDescName;
    passDescName.ptr()->cstr = kPassDescNameAddr;
    passDescName.ptr()->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<botw::be<u32>> passFlag;
    *passFlag.ptr() = 2u;
    botw::GuestLocal<std::array<u8, 60>> drawDescStorage;
    u8* drawDesc = drawDescStorage.ptr()->data();
    botw::abi::call<void>(kInitDrawDescAddr, drawDesc, passDescName.ptr(), offsetGuest(self, 1500),
                          passFlag.ptr(), 0u, 1u, 0u, 0x0001e080u, 0x0000ffffu);
    writeU32(drawDesc, 48, 2u);

    botw::GuestLocal<std::array<u8, 152>> stateStorage;
    u8* state = stateStorage.ptr()->data();

    // Pass 1
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 24, readU32(state, 24) | 0x00000100u);
    writeU32(state, 4, readU32(state, 4) | 0x76u);
    writeU32(state, 32, (readU32(state, 32) & 0xe000e000u) | 0x00640104u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Pass 2
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 24, readU32(state, 24) | 0x00000100u);
    writeU32(state, 4, readU32(state, 4) | 0x76u);
    writeU32(state, 0, readU32(state, 0) & 0xfffffffcu);
    writeU32(state, 32, (readU32(state, 32) & 0xe0e0e0e0u) | 0x01040104u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 52u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Pass 3
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 4, (readU32(state, 4) | 2u) & 0xfffffffbu);
    writeU32(state, 24, readU32(state, 24) | 0x00000100u);
    writeU32(state, 32, (readU32(state, 32) & 0xff1fffffu) | 0x00600000u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 1u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Clear 2
    (*clearColor.ptr())[0] = cZero;
    (*clearColor.ptr())[1] = cZero;
    (*clearColor.ptr())[2] = cZero;
    (*clearColor.ptr())[3] = cZero;
    botw::GuestLocal<std::array<u8, 24>> rect2;
    const u32 rectRet2 =
        botw::abi::call<u32>(kMakeViewportRectAddr, rect2.ptr(), offsetGuest(self, 1544));
    botw::abi::call<void>(kClearRenderBufferAddr, offsetGuest(self, 1544), drawContext, 0u, 2u,
                          clearColor.ptr(), 0u, rectRet2, 1u, cOne);

    // Pass 4
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 4, readU32(state, 4) & 0xfffffff9u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 64u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Pass 5
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 4, readU32(state, 4) | 6u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 128u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Pass 6
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 4, readU32(state, 4) | 6u);
    const u32 s108 = readU32(state, 108) & 0xfffffff0u;
    writeU32(state, 108, s108);
    const u32 bit4 = (s108 == 0u) ? 0x10u : 0u;
    writeU32(state, 24, (readU32(state, 24) & 0xffffff8fu) | bit4);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 64u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    // Pass 7
    botw::abi::call<void>(kInitRenderStateAddr, state);
    writeU32(state, 4, readU32(state, 4) | 6u);
    botw::abi::call<void>(kApplyRenderStateAddr, state, drawContext);
    writeU32(drawDesc, 12, 8u);
    botw::abi::call<void>(kSubmitSceneDrawAddr, offsetGuest(self, 976), drawContext, drawDesc);

    botw::abi::call<void>(kFlushRenderTargetAddr, offsetGuest(self, 2016), drawContext);

    if ((readU32(self, 4) & 8u) != 0u) {
        const u32 debugTarget = readU32(self, 3260) + 12056u;
        if (debugTarget != 0u) {
            botw::abi::call<void>(kSubmitDebugDrawAddr, debugTarget, drawContext, 0u,
                                  offsetGuest(self, 1544), offsetGuest(self, 1608),
                                  offsetGuest(self, 1636), 0u, 0u, 0u);
        }
    }

    botw::abi::call<void>(kEndScenePassAddr, offsetGuest(self, 976), 0u);
    botw::abi::call<void>(kFreeTempTexAddr, texMgr, depthTex);
#else
    (void)self;
    (void)drawContext;
#endif
}

void setupModelRenderFlags(u8* self, u8* model) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033e96d8;
    if (readGlobalU32(kSkipRttiFlagAddr) == 0u) {
        writeGlobalU32(kSkipRttiDescAddr, kModelRttiVtblB704Addr);
        writeGlobalU32(kSkipRttiFlagAddr, 1u);
    }
    if (model != nullptr) {
        const u32 vtbl = readU32(model, 116);
        if (botw::abi::call<u32>(readGlobalU32(vtbl + 12u), model, kSkipRttiDescAddr) != 0u)
            return;
    }

    if (readGlobalU32(kModelRttiFlagAddr) == 0u) {
        writeGlobalU32(kModelRttiDescAddr, kModelRttiVtblB704Addr);
        writeGlobalU32(kModelRttiFlagAddr, 1u);
    }
    u8* castModel = nullptr;
    if (model != nullptr) {
        const u32 vtbl = readU32(model, 116);
        if (botw::abi::call<u32>(readGlobalU32(vtbl + 12u), model, kModelRttiDescAddr) != 0u)
            castModel = model;
    }

    botw::GuestLocal<GuestSafeString> modelName;
    botw::abi::call<void>(readGlobalU32(readU32(model, 116) + 44u), model, modelName.ptr());

    botw::GuestLocal<GuestSafeString> suffixStr;
    suffixStr.ptr()->cstr = kModelSuffixStrAddr;
    suffixStr.ptr()->vtbl = kSafeStringVtblAddr;
    botw::abi::call<void>(readGlobalU32(kSafeStringVtblAddr + 28u), suffixStr.ptr());

    const u8 nullChar = readGlobalU8(kNullCharAddr);
    const u32 suffixAddr = static_cast<u32>(suffixStr.ptr()->cstr);
    s32 suffixLen = 0;
    bool endsWithMatch = false;
    bool suffixOverflow = false;
    while (readGlobalU8(suffixAddr + static_cast<u32>(suffixLen)) != nullChar) {
        ++suffixLen;
        if (suffixLen > 0x80000) {
            suffixOverflow = true;
            break;
        }
    }
    if (suffixOverflow || suffixLen == 0) {
        endsWithMatch = true;
    } else {
        const u32 nameAddrBefore = static_cast<u32>(modelName.ptr()->cstr);
        botw::abi::call<void>(readGlobalU32(static_cast<u32>(modelName.ptr()->vtbl) + 28u),
                              modelName.ptr());
        const u32 nameAddrScan = static_cast<u32>(modelName.ptr()->cstr);
        s32 nameLen = 0;
        while (readGlobalU8(nameAddrScan + static_cast<u32>(nameLen)) != nullChar) {
            ++nameLen;
            if (nameLen > 0x80000) {
                nameLen = 0;
                break;
            }
        }
        if (nameLen >= suffixLen) {
            const u32 startOff = static_cast<u32>(nameLen - suffixLen);
            endsWithMatch = true;
            for (s32 i = 0; i < suffixLen; ++i) {
                if (readGlobalU8(nameAddrBefore + startOff + static_cast<u32>(i)) !=
                    readGlobalU8(suffixAddr + static_cast<u32>(i))) {
                    endsWithMatch = false;
                    break;
                }
            }
        }
    }

    botw::GuestLocal<std::array<botw::be<f32>, 6>> aabb;
    const f32 cMax = readGlobalF32(kConstAabbMaxAddr);
    const f32 cMin = readGlobalF32(kConstAabbMinAddr);
    (*aabb.ptr())[0] = cMax;
    (*aabb.ptr())[1] = cMax;
    (*aabb.ptr())[2] = cMax;
    (*aabb.ptr())[3] = cMin;
    (*aabb.ptr())[4] = cMin;
    (*aabb.ptr())[5] = cMin;
    botw::abi::call<void>(readGlobalU32(readU32(model, 116) + 524u), model, aabb.ptr(), 0u);

    const f32 dx = static_cast<f32>((*aabb.ptr())[3]) - static_cast<f32>((*aabb.ptr())[0]);
    const f32 dy = static_cast<f32>((*aabb.ptr())[4]) - static_cast<f32>((*aabb.ptr())[1]);
    const f32 dz = static_cast<f32>((*aabb.ptr())[5]) - static_cast<f32>((*aabb.ptr())[2]);
    const f32 mXY = fsel(dy - dx, dy, dx);
    const f32 maxDim = fsel(dz - mXY, dz, mXY);

    botw::abi::call<void>(kClearModelOptAddr, model, 2u);
    botw::abi::call<void>(kClearModelOptAddr, model, 3u);
    botw::abi::call<void>(kClearModelOptAddr, model, 15u);
    botw::abi::call<void>(kClearModelOptAddr, model, 21u);
    botw::abi::call<void>(kSetModelMaskAddr, model, 0u, 0xffffffffu);
    botw::abi::call<void>(kSetModelMaskAddr, model, 4u, 0xffffffffu);
    botw::abi::call<void>(kSetModelModeAddr, model, 1u, 0u);
    botw::abi::call<void>(kSetModelChannelAddr, model, 0u, 0u);
    botw::abi::call<void>(kSetModelChannelAddr, model, 1u, 0u);
    botw::abi::call<void>(kSetModelChannelAddr, model, 2u, 0u);
    botw::abi::call<void>(kSetModelChannelAddr, model, 3u, 0u);
    botw::abi::call<void>(kSetModelChannelAddr, model, 4u, 0u);

    bool allowDepth = true;
    const u32 userDataAddr = readU32(model, 84);
    if ((readU16(model, 10) & 2u) != 0u) {
        const u32 boxMgr = readGlobalU32(readGlobalU32(kGlobalModelMgrPtrAddr) + 2124u);
        if (boxMgr != 0u)
            botw::abi::call<void>(kRegisterModelBoxAddr, boxMgr, model, aabb.ptr());
        if (maxDim < readF32(self, 52)) {
            botw::abi::call<void>(kSetModelChannelAddr, model, 1u, 0u);
            allowDepth = false;
        }
        if (maxDim < readF32(self, 56))
            botw::abi::call<void>(kSetModelPassFlagAddr, model, 2u, 0u);
    }

    if (castModel != nullptr) {
        s32 matCount =
            botw::abi::call<s32>(readGlobalU32(readU32(castModel, 116) + 188u), castModel);
        if (matCount > 0) {
            const f32 invScale = readGlobalF32(kConstInvScaleNumAddr) /
                                 (maxDim * readGlobalF32(kConstInvScaleDenAddr));
            u32 idx = 0u;
            do {
                const u32 matEntry = readGlobalU32(readU32(castModel, 164) + idx * 64u);
                const u32 matRes = readGlobalU32(matEntry + 72u);
                if (userDataAddr != 0u) {
                    const u32 cap = readGlobalU32(userDataAddr + 20u);
                    const u32 arr = readGlobalU32(userDataAddr + 24u);
                    writeGlobalU32(idx < cap ? (arr + idx * 4u) : arr, 0u);
                }
                const u32 m68 = readU32(model, 68) + idx * 12u;
                writeGlobalU16(m68 + 6u, static_cast<u16>(readGlobalU16(m68 + 6u) | 8u));

                botw::GuestLocal<GuestSafeString> keyStr;
                keyStr.ptr()->cstr = kMatFlagAStrAddr;
                keyStr.ptr()->vtbl = kSafeStringVtblAddr;
                const u32 hasA = botw::abi::call<u32>(kCheckMatFlagAddr, matRes, keyStr.ptr());

                keyStr.ptr()->cstr = kMatFlagBStrAddr;
                keyStr.ptr()->vtbl = kSafeStringVtblAddr;
                const u32 hasB = botw::abi::call<u32>(kCheckMatFlagAddr, matRes, keyStr.ptr());

                keyStr.ptr()->cstr = kMatFlagCStrAddr;
                keyStr.ptr()->vtbl = kSafeStringVtblAddr;
                const u32 hasC = botw::abi::call<u32>(kCheckMatFlagAddr, matRes, keyStr.ptr());

                if ((hasA | hasB) != 0u) {
                    botw::abi::call<void>(kSetMatPassMaskAddr, castModel, idx, 4u, 0u, 0xffffffffu);
                    const u32 cm68a = readU32(castModel, 68) + idx * 12u;
                    writeGlobalU32(cm68a, readGlobalU32(cm68a) & 0xffff7fffu);
                    writeU8(castModel, 0, static_cast<u8>(readU8(castModel, 0) | 1u));
                    const u32 cm68b = readU32(castModel, 68) + idx * 12u;
                    writeGlobalU16(cm68b + 6u, static_cast<u16>(readGlobalU16(cm68b + 6u) | 2u));
                    if (hasB != 0u) {
                        const u32 cm68c = readU32(castModel, 68) + idx * 12u;
                        writeGlobalU32(cm68c, readGlobalU32(cm68c) | 0x2000u);
                        writeU8(castModel, 0, static_cast<u8>(readU8(castModel, 0) | 1u));
                        const u32 cm68d = readU32(castModel, 68) + idx * 12u;
                        writeGlobalU16(cm68d + 6u,
                                       static_cast<u16>(readGlobalU16(cm68d + 6u) | 2u));
                    }
                }

                if (userDataAddr != 0u && allowDepth) {
                    const u32 matRes12 = readGlobalU32(matRes + 12u);
                    const u32 rel28 = readGlobalU32(matRes12 + 28u);
                    const u32 dictAddr = (rel28 != 0u) ? (matRes12 + 28u + rel28) : 0u;
                    const u32 dictEntry =
                        botw::abi::call<u32>(kLookupDictAddr, dictAddr, kDictDepthKeyAddr);
                    if (dictEntry != 0u && readGlobalU16(dictEntry) != 0u) {
                        const u32 rel8 = readGlobalU32(dictEntry + 8u);
                        const u32 valStrAddr = (rel8 != 0u) ? (dictEntry + 8u + rel8) : 0u;
                        botw::GuestLocal<GuestSafeString> valStr;
                        valStr.ptr()->cstr = valStrAddr;
                        valStr.ptr()->vtbl = kSafeStringVtblAddr;
                        const u32 isTrue = botw::abi::call<u32>(kEvalBoolStrAddr, valStr.ptr());
                        const u32 cap = readGlobalU32(userDataAddr + 20u);
                        const u32 arr = readGlobalU32(userDataAddr + 24u);
                        const u32 slotAddr = (idx < cap) ? (arr + idx * 4u) : arr;
                        if (isTrue != 0u)
                            writeGlobalU32(slotAddr, readGlobalU32(slotAddr) | 2u);
                        else
                            writeGlobalU32(slotAddr, readGlobalU32(slotAddr) & 0xfffffffdu);
                    }
                }

                botw::abi::call<void>(kSetupMaterialExtraAddr, self, castModel, idx);

                if (endsWithMatch && (readGlobalU8(matRes + 188u) & 7u) == 3u) {
                    botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 436u), castModel,
                                          idx, 0u);
                }

                if (hasC != 0u)
                    botw::abi::call<void>(kSetModelChannelAddr, model, 4u, 1u);

                keyStr.ptr()->cstr = kMatParamScaleNameAddr;
                keyStr.ptr()->vtbl = kSafeStringVtblAddr;
                const s32 paramIdx = botw::abi::call<s32>(
                    readGlobalU32(readU32(castModel, 116) + 212u), castModel, idx, keyStr.ptr());
                if (paramIdx != -1) {
                    botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 284u), castModel,
                                          idx, paramIdx, invScale);
                }

                botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 452u), castModel, idx,
                                      9u, 0u);
                botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 452u), castModel, idx,
                                      7u, 2u);
                botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 452u), castModel, idx,
                                      8u, 0u);

                keyStr.ptr()->cstr = kMatFlagPairAStrAddr;
                keyStr.ptr()->vtbl = kSafeStringVtblAddr;
                bool hasPair = false;
                if (botw::abi::call<u32>(kCheckMatFlagAddr, matRes, keyStr.ptr()) != 0u) {
                    botw::GuestLocal<GuestSafeString> keyStr2;
                    keyStr2.ptr()->cstr = kMatFlagPairBStrAddr;
                    keyStr2.ptr()->vtbl = kSafeStringVtblAddr;
                    if (botw::abi::call<u32>(kCheckMatFlagAddr, matRes, keyStr2.ptr()) != 0u)
                        hasPair = true;
                }
                if (hasPair) {
                    if (userDataAddr != 0u) {
                        const u32 cap = readGlobalU32(userDataAddr + 20u);
                        const u32 arr = readGlobalU32(userDataAddr + 24u);
                        const u32 slotAddr = (idx < cap) ? (arr + idx * 4u) : arr;
                        writeGlobalU32(slotAddr, readGlobalU32(slotAddr) | 1u);
                    }
                    botw::abi::call<void>(readGlobalU32(readU32(castModel, 116) + 452u), castModel,
                                          idx, 8u, 2u);
                }

                const u32 matRes12b = readGlobalU32(matRes + 12u);
                const u32 rel36 = readGlobalU32(matRes12b + 36u);
                const u32 blk = (rel36 != 0u) ? (matRes12b + 36u + rel36) : 0u;
                const u32 rel24 = readGlobalU32(blk + 24u);
                const u32 subDict = (rel24 != 0u) ? (blk + 24u + rel24) : 0u;
                const u32 valPtr = botw::abi::call<u32>(kLookupDictAddr, subDict, kDictSubKeyAddr);
                if (valPtr != 0u && compareGuestSafeStrings(valPtr, kDictMatchValAddr)) {
                    const u32 cap = readGlobalU32(userDataAddr + 20u);
                    const u32 arr = readGlobalU32(userDataAddr + 24u);
                    const u32 slotAddr = (idx < cap) ? (arr + idx * 4u) : arr;
                    writeGlobalU32(slotAddr, readGlobalU32(slotAddr) | 4u);
                }

                ++idx;
                matCount =
                    botw::abi::call<s32>(readGlobalU32(readU32(castModel, 116) + 188u), castModel);
            } while (static_cast<s32>(idx) < matCount);
        }
    }

    if (const u32 g1 = readGlobalU32(readGlobalU32(kGlobalModelMgrPtrAddr) + 492u))
        botw::abi::call<void>(kRegisterModelPass0Addr, g1, model, 0u);
    if (const u32 g2 = readGlobalU32(readGlobalU32(kGlobalModelMgrPtrAddr) + 504u))
        botw::abi::call<void>(kRegisterModelPass2Addr, g2, model, 2u);
    if (const u32 g3 = readGlobalU32(readGlobalU32(kGlobalModelMgrPtrAddr) + 508u))
        botw::abi::call<void>(kRegisterModelPass3Addr, g3, model, 3u);
    botw::abi::call<void>(kPostSetupModelAAddr, self, model);
    botw::abi::call<void>(kPostSetupModelBAddr, self, model);
#else
    (void)self;
    (void)model;
#endif
}

BOTW_EXPORT(0x033e801c, &submitModelDrawList);
BOTW_EXPORT(0x033e8a48, &updateShadowCamera);
BOTW_EXPORT(0x033e8ecc, &renderShadowPass);
BOTW_EXPORT(0x033eb704, &setupModelRenderFlags);

} // namespace ksys
