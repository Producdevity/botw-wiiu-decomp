#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

namespace ksys {

namespace {

constexpr u32 kUnit035ad6f4SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit035ad6f4ZeroF32Addr = 0x102e9068u;
constexpr u32 kUnit035ad6f4HalfF32Addr = 0x102e906cu;
constexpr u32 kUnit035ad6f4ThreeF32Addr = 0x102e9070u;
constexpr u32 kUnit035ad6f4InitTagAddr = 0x102e90ccu;
constexpr u32 kUnit035ad6f4SubFloatAAddr = 0x102e9154u;
constexpr u32 kUnit035ad6f4OneF32Addr = 0x102e9158u;
constexpr u32 kUnit035ad6f4SubFloatBAddr = 0x102e9174u;
constexpr u32 kUnit035ad6f4SubFloatCAddr = 0x102e9178u;
constexpr u32 kUnit035ad6f4StrTargetBAddr = 0x102e917cu;
constexpr u32 kUnit035ad6f4StrGroupAAddr = 0x102e918cu;
constexpr u32 kUnit035ad6f4StrTargetAAddr = 0x102e91a8u;
constexpr u32 kUnit035ad6f4StrGroupBAddr = 0x102e91b4u;
constexpr u32 kUnit035ad6f4HeightBiasAddr = 0x102e91d8u;
constexpr u32 kUnit035ad6f4WaveBiasAddr = 0x102e91e4u;
constexpr u32 kUnit035ad6f4RippleParamAddr = 0x102e91f8u;
constexpr u32 kUnit035ad6f4InstDrawParamAddr = 0x102e9210u;
constexpr u32 kUnit035ad6f4MaxDistAddr = 0x102e92d0u;
constexpr u32 kUnit035ad6f4WaveScaleAddr = 0x102e92d4u;
constexpr u32 kUnit035ad6f4SplashScaleAddr = 0x102e92d8u;
constexpr u32 kUnit035ad6f4WaveNumerAddr = 0x104726a8u;

constexpr u32 kUnit035ad6f4HeapMgrPtrAddr = 0x1046c8b0u;
constexpr u32 kUnit035ad6f4SystemMgrPtrAddr = 0x1047bf14u;
constexpr u32 kUnit035ad6f4InstDrawObjPtrAddr = 0x1047e660u;
constexpr u32 kUnit035ad6f4DrawMgrPtrAddr = 0x1047ebc0u;
constexpr u32 kUnit035ad6f4ResMgrPtrAddr = 0x1047ec50u;
constexpr u32 kUnit035ad6f4InitFlagAddr = 0x10486550u;
constexpr u32 kUnit035ad6f4InitValueAddr = 0x104927ecu;
constexpr u32 kUnit035ad6f4RefVecXAddr = 0x10549dd0u;
constexpr u32 kUnit035ad6f4RefVecYAddr = 0x10549dd4u;
constexpr u32 kUnit035ad6f4RefVecZAddr = 0x10549dd8u;

constexpr u32 kUnit035ad6f4Sub424CtorAddr = 0x035adb84u;
constexpr u32 kUnit035ad6f4Entry2614CtorAddr = 0x035adcfcu;

constexpr u32 kUnit035ad6f4FnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kUnit035ad6f4FnCtorMutex = 0x030bb49cu;
constexpr u32 kUnit035ad6f4FnLockMutex = 0x030bb668u;
constexpr u32 kUnit035ad6f4FnUnlockMutex = 0x030bb69cu;
constexpr u32 kUnit035ad6f4FnActivateState = 0x030c078cu;
constexpr u32 kUnit035ad6f4FnCtorPassState = 0x030c0928u;
constexpr u32 kUnit035ad6f4FnBindPassState = 0x030c0a80u;
constexpr u32 kUnit035ad6f4FnCtorViewport = 0x030c3ef8u;
constexpr u32 kUnit035ad6f4FnApplyViewport = 0x030c44ccu;
constexpr u32 kUnit035ad6f4FnCreateGroupMgr = 0x034d6410u;
constexpr u32 kUnit035ad6f4FnAddGroupSlot = 0x034d6460u;
constexpr u32 kUnit035ad6f4FnCtorStreamSet = 0x035a1880u;
constexpr u32 kUnit035ad6f4FnInitBufferGroup = 0x035a1c10u;
constexpr u32 kUnit035ad6f4FnInitVertexStreams = 0x035a1d20u;
constexpr u32 kUnit035ad6f4FnInitSlotSubC8C = 0x035a1e38u;
constexpr u32 kUnit035ad6f4FnInitSlotSub118C = 0x035a2048u;
constexpr u32 kUnit035ad6f4FnSetupGlobalState = 0x035a2424u;
constexpr u32 kUnit035ad6f4FnGetTargetObj0 = 0x035a25b0u;
constexpr u32 kUnit035ad6f4FnGetTargetObj1 = 0x035a25c0u;
constexpr u32 kUnit035ad6f4FnGetTargetObj2 = 0x035a25d0u;
constexpr u32 kUnit035ad6f4FnPrepareSubC8C = 0x035a6478u;
constexpr u32 kUnit035ad6f4FnRegisterModelSlot = 0x035a64ecu;
constexpr u32 kUnit035ad6f4FnUpdateSubC8C = 0x035a658cu;
constexpr u32 kUnit035ad6f4FnEmitRippleSimple = 0x035ac56cu;
constexpr u32 kUnit035ad6f4FnEmitRippleDir = 0x035ac62cu;
constexpr u32 kUnit035ad6f4FnInitSlotTail = 0x035adeb4u;
constexpr u32 kUnit035ad6f4FnGetWaterSubMgr = 0x036f3c04u;
constexpr u32 kUnit035ad6f4FnEmitSplashB = 0x036ff9f8u;
constexpr u32 kUnit035ad6f4FnEmitSplashA = 0x036ffa48u;
constexpr u32 kUnit035ad6f4FnNotifyKind0 = 0x039155ccu;
constexpr u32 kUnit035ad6f4FnNotifyKind2 = 0x03915eacu;
constexpr u32 kUnit035ad6f4FnNotifyKind1 = 0x03916028u;
constexpr u32 kUnit035ad6f4FnNotifyKind6 = 0x0391619cu;
constexpr u32 kUnit035ad6f4FnBindInstDraw = 0x03a549b8u;
constexpr u32 kUnit035ad6f4FnCtorDepthTarget = 0x03a75964u;
constexpr u32 kUnit035ad6f4FnClearRenderBuf = 0x03a76184u;
constexpr u32 kUnit035ad6f4FnCtorRenderTarget = 0x03a7732cu;
constexpr u32 kUnit035ad6f4FnFlushRenderTarget = 0x03a775ecu;
constexpr u32 kUnit035ad6f4FnActivateProgram = 0x03a7ad10u;
constexpr u32 kUnit035ad6f4FnCtorTexSampler = 0x03a82f34u;
constexpr u32 kUnit035ad6f4FnBindShaderBlock = 0x03a833ecu;
constexpr u32 kUnit035ad6f4FnCtorUniformObj = 0x03a83618u;
constexpr u32 kUnit035ad6f4FnAllocUniformTable = 0x03a837f4u;
constexpr u32 kUnit035ad6f4FnLinkUniformObj = 0x03a83890u;
constexpr u32 kUnit035ad6f4FnAllocUniformMem = 0x03a83958u;
constexpr u32 kUnit035ad6f4FnAddUniformMember = 0x03a83d34u;
constexpr u32 kUnit035ad6f4FnBindResSampler = 0x03a84740u;
constexpr u32 kUnit035ad6f4FnCtorTailObj = 0x03abd324u;
constexpr u32 kUnit035ad6f4FnInitTargetBuffer = 0x03abd63cu;
constexpr u32 kUnit035ad6f4FnInitTexSamplerObj = 0x03aee2e0u;
constexpr u32 kUnit035ad6f4FnVec3Distance = 0x03c6fd44u;
constexpr u32 kUnit035ad6f4FnConstructArray = 0x0420cbd8u;
constexpr u32 kUnit035ad6f4FnZeroMemory = 0x04211384u;
constexpr u32 kUnit035ad6f4FnDrawIndexed = 0x040045f0u;
constexpr u32 kUnit035ad6f4FnBindUniformC = 0x04004818u;
constexpr u32 kUnit035ad6f4FnBindUniformA = 0x04004848u;
constexpr u32 kUnit035ad6f4FnBindUniformB = 0x04004918u;
constexpr u32 kUnit035ad6f4FnMemset = 0x04004fd8u;

constexpr u32 kUnit035ad6f4SlotStride = 0x6be8u;
constexpr u32 kUnit035ad6f4PairStride = 0x424u;
constexpr u32 kUnit035ad6f4UniformStride = 0x2cu;
constexpr u32 kUnit035ad6f4ProgramStride = 0xacu;
constexpr u32 kUnit035ad6f4UniformArrayCount = 0x200u;

struct Unit035ad6f4SafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};

BOTW_CHECK_SIZE(Unit035ad6f4SafeString, 0x08);
BOTW_CHECK_OFFSET(Unit035ad6f4SafeString, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(Unit035ad6f4SafeString, vtblAddr, 0x04);

struct Unit035ad6f4EdgeInfo {
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 length;
    f32 originCoord;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 endDeltaY;
};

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

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    const botw::be<u32> encoded = val;
    std::memcpy(botw::guest_to_host<u8>(addr), &encoded, sizeof(encoded));
#else
    (void)addr;
    (void)val;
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

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

inline u8* selectSlotPair(u8* slotBase, u32 pairIndex) {
    return pairIndex < 2u ? addGuestOffset(slotBase, pairIndex * kUnit035ad6f4PairStride)
                          : slotBase;
}

inline u8* selectListItem(const u8* listHeader, u32 index) {
    const u32 count = readU32(listHeader);
    if (index >= count) {
        return nullptr;
    }
    return readPtr(addGuestOffset(readPtr(listHeader + 0x08u), index * 4u));
}

inline u8* selectUniformEntry(const u8* self, u32 index) {
    u8* const base = readPtr(self + 0x54c8u);
    return index < readU32(self + 0x54c4u)
               ? addGuestOffset(base, index * kUnit035ad6f4UniformStride)
               : base;
}

inline u8* selectProgramEntry(const u8* group, u32 index) {
    if (index == 0u) {
        return readPtr(group + 0x08u);
    }
    u8* const entries = readPtr(group + 0x10u);
    const u32 offsetIndex = index - 1u;
    return offsetIndex < readU32(group + 0x0cu)
               ? addGuestOffset(entries, offsetIndex * kUnit035ad6f4ProgramStride)
               : entries;
}

inline void bindUniformBlock(const u8* slotInfo, u32 blockIdx, u32 blockData) {
    if (readS32(slotInfo) == -1) {
        return;
    }
    const s32 slotA = readS8(slotInfo + 0x01u);
    if (slotA != -1) {
        callVoid(kUnit035ad6f4FnBindUniformA, slotA, blockData, blockIdx);
    }
    const s32 slotB = readS8(slotInfo + 0x00u);
    if (slotB != -1) {
        callVoid(kUnit035ad6f4FnBindUniformB, slotB, blockData, blockIdx);
    }
    const s32 slotC = readS8(slotInfo + 0x02u);
    if (slotC != -1) {
        callVoid(kUnit035ad6f4FnBindUniformC, slotC, blockData, blockIdx);
    }
}

inline void issueDrawIfReady(const u8* drawMgr, u32 baseOffset) {
    const u32 count = readU32(drawMgr + baseOffset + 0x14u);
    if (count != 0u) {
        callVoid(kUnit035ad6f4FnDrawIndexed, readU32(drawMgr + baseOffset + 0x04u), count,
                 readU32(drawMgr + baseOffset + 0x00u),
                 readU32(drawMgr + baseOffset + 0x08u) + readU32(drawMgr + baseOffset + 0x0cu), 0u,
                 1u, 0u);
    }
}

inline void clearRenderBuffer(u8* renderBuf, u8* drawCtx, f32 clearValue) {
    botw::GuestLocal<std::array<u8, 16>> clearColor{};
    writeF32(clearColor.ptr()->data() + 0x00u, clearValue);
    writeF32(clearColor.ptr()->data() + 0x04u, clearValue);
    writeF32(clearColor.ptr()->data() + 0x08u, clearValue);
    writeF32(clearColor.ptr()->data() + 0x0cu, clearValue);
    callVoid(kUnit035ad6f4FnClearRenderBuf, clearValue, renderBuf, drawCtx, 0u, 1u,
             clearColor.ptr()->data(), 0u);
}

inline void constructSub424(u8* sub, f32 oneVal, f32 zeroVal) {
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x10u, 0u);
    writeU32(sub + 0x14u, 0u);
    callVoid(kUnit035ad6f4FnCtorTexSampler, sub + 0x18u);
    callVoid(kUnit035ad6f4FnZeroMemory, sub + 0x194u, 0xc0u);
    callVoid(kUnit035ad6f4FnCtorDepthTarget, sub + 0x254u);
    callVoid(kUnit035ad6f4FnCtorRenderTarget, sub + 0x294u);
    callVoid(kUnit035ad6f4FnCtorViewport, sub + 0x3ecu);
    writeF32(sub + 0x404u, zeroVal);
    writeF32(sub + 0x408u, zeroVal);
    writeF32(sub + 0x40cu, zeroVal);
    writeF32(sub + 0x410u, oneVal);
    writeF32(sub + 0x414u, zeroVal);
    writeF32(sub + 0x418u, zeroVal);
    writeF32(sub + 0x41cu, zeroVal);
    writeF32(sub + 0x420u, zeroVal);
    callVoid(kUnit035ad6f4FnMemset, sub + 0x194u, 0u, 0xc0u);
}

inline void constructSlotElement(u8* slot, f32 zeroVal, f32 oneVal, f32 subFloatA, f32 subFloatB,
                                 f32 subFloatC) {
    writeU32(slot + 0x10u, 0u);
    writeU32(slot + 0x14u, 0u);

    u8* const pairSet = slot + 0x18u;
    writeU32(pairSet + 0x00u, 0u);
    callVoid(kUnit035ad6f4FnZeroMemory, pairSet + 0x04u, 0x848u);
    callVoid(kUnit035ad6f4FnConstructArray, pairSet + 0x04u, 2u, kUnit035ad6f4PairStride,
             kUnit035ad6f4Sub424CtorAddr);
    callVoid(kUnit035ad6f4FnZeroMemory, pairSet + 0x84cu, kUnit035ad6f4PairStride);
    callVoid(kUnit035ad6f4FnConstructArray, pairSet + 0x84cu, 1u, kUnit035ad6f4PairStride,
             kUnit035ad6f4Sub424CtorAddr);
    writeU32(pairSet + 0xc70u, 0u);

    u8* const subC8C = slot + 0xc8cu;
    constructSub424(subC8C, oneVal, zeroVal);
    writeF32(subC8C + 0x424u, subFloatB);
    writeF32(subC8C + 0x428u, zeroVal);
    writeF32(subC8C + 0x42cu, zeroVal);
    writeF32(subC8C + 0x430u, zeroVal);
    writeF32(subC8C + 0x434u, zeroVal);
    writeF32(subC8C + 0x438u, zeroVal);
    writeF32(subC8C + 0x43cu, zeroVal);
    writeU32(subC8C + 0x440u, 0u);
    writeU32(subC8C + 0x444u, 0u);
    writeU32(subC8C + 0x448u, 0u);
    writeU32(subC8C + 0x44cu, 0u);
    callVoid(kUnit035ad6f4FnCtorStreamSet, subC8C + 0x450u);

    u8* const sub118C = slot + 0x118cu;
    callVoid(kUnit035ad6f4FnCtorMutex, sub118C);
    constructSub424(sub118C + 0x3cu, oneVal, zeroVal);
    constructSub424(sub118C + 0x460u, oneVal, zeroVal);
    writeF32(sub118C + 0x884u, subFloatC);
    writeF32(sub118C + 0x888u, subFloatA);
    writeF32(sub118C + 0x88cu, zeroVal);
    writeF32(sub118C + 0x890u, zeroVal);
    writeU32(sub118C + 0x894u, 0u);
    writeU32(sub118C + 0x898u, 0u);
    callVoid(kUnit035ad6f4FnConstructArray, sub118C + 0x89cu, 2u, 0x2614u,
             kUnit035ad6f4Entry2614CtorAddr);
    writeU32(sub118C + 0x54c4u, 0u);
    writeU32(sub118C + 0x54c8u, 0u);
    writeU32(sub118C + 0x54ccu, 0u);
    callVoid(kUnit035ad6f4FnCtorUniformObj, sub118C + 0x54d0u);
    callVoid(kUnit035ad6f4FnCtorPassState, sub118C + 0x54fcu);
    callVoid(kUnit035ad6f4FnCtorPassState, sub118C + 0x5594u);
    callVoid(kUnit035ad6f4FnCtorPassState, sub118C + 0x562cu);
    callVoid(kUnit035ad6f4FnCtorTailObj, sub118C + 0x56c4u);

    callVoid(kUnit035ad6f4FnCtorUniformObj, slot + 0x6a38u);
    callVoid(kUnit035ad6f4FnConstructArray, slot + 0x6a70u, 2u, kUnit035ad6f4UniformStride,
             kUnit035ad6f4FnCtorUniformObj);

    u8* const sub6AC8 = slot + 0x6ac8u;
    callVoid(kUnit035ad6f4FnCtorMutex, sub6AC8);
    writeU32(sub6AC8 + 0x3cu, 0u);
    writeU32(sub6AC8 + 0x40u, 0u);
    writeU32(sub6AC8 + 0x44u, 0u);
    writeU32(sub6AC8 + 0x48u, 0u);
    writeU32(sub6AC8 + 0x4cu, 0u);
    writeU32(sub6AC8 + 0x50u, 0u);
    writeU32(sub6AC8 + 0x54u, 0u);
    writeU32(sub6AC8 + 0x58u, 0u);
    writeU32(sub6AC8 + 0x5cu, 0u);
    writeU32(sub6AC8 + 0x60u, 0u);
    writeU32(sub6AC8 + 0x64u, 0u);

    writeU32(slot + 0x6b30u, 0u);
    writeU32(slot + 0x6b34u, 0u);
    callVoid(kUnit035ad6f4FnCtorStreamSet, slot + 0x6b38u);
}

inline void initTwoMemberUniform(u8* target, u8* heap) {
    callVoid(kUnit035ad6f4FnAllocUniformTable, target, 2u, heap);
    callVoid(kUnit035ad6f4FnAddUniformMember, target, 6u, 1u, 0u, 1u);
    callVoid(kUnit035ad6f4FnAddUniformMember, target, 6u, 1u, 0u, 1u);
    callVoid(kUnit035ad6f4FnAllocUniformMem, target, heap, 2u, 1u);
}

inline void registerDefaultGroupSlots(u8* groupObj) {
    constexpr std::array<u32, 7> kSlotIds{{0u, 1u, 2u, 3u, 4u, 5u, 12u}};
    botw::GuestLocal<std::array<u8, 28>> idStorage{};
    for (u32 idx = 0u; idx < kSlotIds.size(); ++idx) {
        u8* const slotPtr = idStorage.ptr()->data() + idx * 4u;
        writeU32(slotPtr, kSlotIds[idx]);
        callVoid(kUnit035ad6f4FnAddGroupSlot, groupObj, slotPtr);
    }
}

} // namespace

void initWaterSystem_035a25e0(u8* self, const u8* params) {
    const f32 zeroVal = readGuestF32(kUnit035ad6f4ZeroF32Addr);
    writeU32(self + 0x0cu, 4u);
    u8* const initHeap = readPtr(params + 0x00u);
    writePtr(self + 0x00u, initHeap);
    const s32 slotCount = readS32(params + 0x04u);

    if (slotCount > 0) {
        u8* allocHeap = initHeap;
        if (allocHeap == nullptr) {
            allocHeap =
                callPtr(kUnit035ad6f4FnGetCurrentHeap, readGuestPtr(kUnit035ad6f4HeapMgrPtrAddr));
        }
        u8* const slots = vcallAt<u8*>(allocHeap, 0x0cu, 0x34u,
                                       static_cast<u32>(slotCount) * kUnit035ad6f4SlotStride, 4u);
        if (slots != nullptr) {
            const f32 subFloatB = readGuestF32(kUnit035ad6f4SubFloatBAddr);
            const f32 oneVal = readGuestF32(kUnit035ad6f4OneF32Addr);
            const f32 subFloatA = readGuestF32(kUnit035ad6f4SubFloatAAddr);
            const f32 subFloatC = readGuestF32(kUnit035ad6f4SubFloatCAddr);
            for (s32 idx = 0; idx < slotCount; ++idx) {
                u8* const slot =
                    addGuestOffset(slots, static_cast<u32>(idx) * kUnit035ad6f4SlotStride);
                if (slot != nullptr) {
                    constructSlotElement(slot, zeroVal, oneVal, subFloatA, subFloatB, subFloatC);
                }
            }
            writeS32(self + 0x04u, slotCount);
            writePtr(self + 0x08u, slots);
        }
    }

    u8* const baseSlots = readPtr(self + 0x08u);
    const u32 activeSpan = readU32(self + 0x04u) * kUnit035ad6f4SlotStride;
    for (u32 slotOff = 0u; slotOff != activeSpan; slotOff += kUnit035ad6f4SlotStride) {
        const u32 slotIdx = slotOff / kUnit035ad6f4SlotStride;
        u8* const slot = addGuestOffset(baseSlots, slotOff);
        writeF32(slot + 0x00u, zeroVal);
        writeF32(slot + 0x04u, zeroVal);
        writeF32(slot + 0x08u, zeroVal);
        writeU32(slot + 0x0cu, 0u);
        writeU32(slot + 0x10u, 0u);
        writeU32(slot + 0x14u, 0u);

        callVoid(kUnit035ad6f4FnInitBufferGroup, slot + 0x18u, readPtr(self + 0x00u), 0x100u);
        callVoid(kUnit035ad6f4FnInitSlotSubC8C, slot + 0xc8cu, readPtr(self + 0x00u));
        callVoid(kUnit035ad6f4FnInitSlotSub118C, slot + 0x118cu, readPtr(self + 0x00u));
        callVoid(kUnit035ad6f4FnInitSlotTail, slot + 0x6ac8u, kUnit035ad6f4UniformArrayCount,
                 readPtr(self + 0x00u));
        writeU8(slot + 0x6a6cu, 0u);

        u8* const uniformA = slot + 0x6a38u;
        u8* const uniformB = slot + 0x6a70u;
        u8* const uniformC = slot + 0x6a9cu;
        if (slotIdx == 0u) {
            initTwoMemberUniform(uniformA, readPtr(self + 0x00u));
            initTwoMemberUniform(uniformB, readPtr(self + 0x00u));
        } else {
            u8* const firstSlot = readPtr(self + 0x08u);
            callVoid(kUnit035ad6f4FnLinkUniformObj, uniformA, firstSlot + 0x6a38u);
            callVoid(kUnit035ad6f4FnAllocUniformMem, uniformA, readPtr(self + 0x00u), 2u, 1u);
            u8* const firstSlotB = readPtr(self + 0x08u);
            callVoid(kUnit035ad6f4FnLinkUniformObj, uniformB, firstSlotB + 0x6a70u);
            callVoid(kUnit035ad6f4FnAllocUniformMem, uniformB, readPtr(self + 0x00u), 2u, 1u);
        }
        u8* const firstSlotC = readPtr(self + 0x08u);
        callVoid(kUnit035ad6f4FnLinkUniformObj, uniformC, firstSlotC + 0x6a70u);
        callVoid(kUnit035ad6f4FnAllocUniformMem, uniformC, readPtr(self + 0x00u), 2u, 1u);

        u8* allocHeap = readPtr(self + 0x00u);
        if (allocHeap == nullptr) {
            allocHeap =
                callPtr(kUnit035ad6f4FnGetCurrentHeap, readGuestPtr(kUnit035ad6f4HeapMgrPtrAddr));
        }
        u8* const uniformItems =
            vcallAt<u8*>(allocHeap, 0x0cu, 0x34u,
                         kUnit035ad6f4UniformArrayCount * kUnit035ad6f4UniformStride, 4u);
        if (uniformItems != nullptr) {
            for (u32 itemIdx = 0u; itemIdx < kUnit035ad6f4UniformArrayCount; ++itemIdx) {
                u8* const item = addGuestOffset(uniformItems, itemIdx * kUnit035ad6f4UniformStride);
                if (item != nullptr) {
                    callVoid(kUnit035ad6f4FnCtorUniformObj, item);
                }
            }
            writeU32(slot + 0x6b30u, kUnit035ad6f4UniformArrayCount);
            writePtr(slot + 0x6b34u, uniformItems);
        }

        u8* const itemArray = readPtr(slot + 0x6b34u);
        const u32 itemSpan = readU32(slot + 0x6b30u) * kUnit035ad6f4UniformStride;
        for (u32 itemOff = 0u; itemOff != itemSpan; itemOff += kUnit035ad6f4UniformStride) {
            const u32 itemIdx = itemOff / kUnit035ad6f4UniformStride;
            u8* const item = addGuestOffset(itemArray, itemOff);
            if (slotIdx == 0u && itemIdx == 0u) {
                callVoid(kUnit035ad6f4FnAllocUniformTable, item, 5u, readPtr(self + 0x00u));
                for (u32 memberIdx = 0u; memberIdx < 5u; ++memberIdx) {
                    callVoid(kUnit035ad6f4FnAddUniformMember, item, 6u, 1u, 0u, 1u);
                }
                callVoid(kUnit035ad6f4FnAllocUniformMem, item, readPtr(self + 0x00u), 2u, 1u);
            } else {
                u8* const sharedFirst = readPtr(readPtr(self + 0x08u) + 0x6b34u);
                callVoid(kUnit035ad6f4FnLinkUniformObj, item, sharedFirst);
                callVoid(kUnit035ad6f4FnAllocUniformMem, item, readPtr(self + 0x00u), 2u, 1u);
            }
        }
        callVoid(kUnit035ad6f4FnInitVertexStreams, slot + 0x6b38u, 0x80u, readPtr(self + 0x00u));
    }

    botw::GuestLocal<Unit035ad6f4SafeString> labelStr{};
    botw::GuestLocal<std::array<u8, 4>> countBuf{};

    labelStr->cstrAddr = kUnit035ad6f4StrGroupAAddr;
    labelStr->vtblAddr = kUnit035ad6f4SafeStringVtblAddr;
    writeU32(countBuf.ptr()->data(), 8u);
    u8* const groupA = callPtr(kUnit035ad6f4FnCreateGroupMgr, readPtr(self + 0x00u),
                               countBuf.ptr()->data(), 7u, labelStr.ptr());
    writePtr(self + 0x3f4u, groupA);
    registerDefaultGroupSlots(groupA);

    labelStr->cstrAddr = kUnit035ad6f4StrGroupBAddr;
    labelStr->vtblAddr = kUnit035ad6f4SafeStringVtblAddr;
    writeU32(countBuf.ptr()->data(), 6u);
    u8* const groupB = callPtr(kUnit035ad6f4FnCreateGroupMgr, readPtr(self + 0x00u),
                               countBuf.ptr()->data(), 7u, labelStr.ptr());
    writePtr(self + 0x3f8u, groupB);
    registerDefaultGroupSlots(groupB);

    writeU32(self + 0x400u, readU32(self + 0x400u) & ~0x6u);
    writeU32(self + 0x468u, (readU32(self + 0x468u) & 0xfffffff0u) | 3u);
    writeU32(self + 0x414u, readU32(self + 0x414u) & 0xfffffe8fu);

    writeU32(self + 0x52cu, readU32(self + 0x52cu) & ~0x3u);
    writeU32(self + 0x530u, readU32(self + 0x530u) & ~0x6u);
    writeU32(self + 0x598u, (readU32(self + 0x598u) & 0xfffffff0u) | 3u);
    writeU32(self + 0x544u, readU32(self + 0x544u) & 0xfffffe8fu);

    writeU32(self + 0x494u, readU32(self + 0x494u) & ~0x3u);
    writeU32(self + 0x498u, readU32(self + 0x498u) & ~0x6u);
    writeU32(self + 0x500u, (readU32(self + 0x500u) & 0xfffffff0u) | 3u);
    writeU32(self + 0x4b4u, (readU32(self + 0x4b4u) & 0xff1fff1fu) | 0x00400040u);
    writeU32(self + 0x4acu, (readU32(self + 0x4acu) & 0xfffffe8fu) | 0x00000100u);

    callVoid(kUnit035ad6f4FnSetupGlobalState, self, readPtr(self + 0x00u));

    labelStr->cstrAddr = kUnit035ad6f4StrTargetAAddr;
    labelStr->vtblAddr = kUnit035ad6f4SafeStringVtblAddr;
    callVoid(kUnit035ad6f4FnInitTargetBuffer, self + 0x1cu, readU32(params + 0x04u), labelStr.ptr(),
             readPtr(self + 0x00u));

    labelStr->cstrAddr = kUnit035ad6f4StrTargetBAddr;
    labelStr->vtblAddr = kUnit035ad6f4SafeStringVtblAddr;
    callVoid(kUnit035ad6f4FnInitTargetBuffer, self + 0x204u, readU32(params + 0x04u),
             labelStr.ptr(), readPtr(self + 0x00u));

    u8* const target0 = callPtr(kUnit035ad6f4FnGetTargetObj0, self);
    callVoid(kUnit035ad6f4FnInitTexSamplerObj, self + 0x82cu, target0 + 0xa8u, 0u);
    u8* const target1 = callPtr(kUnit035ad6f4FnGetTargetObj1, self);
    callVoid(kUnit035ad6f4FnInitTexSamplerObj, self + 0x8ecu, target1 + 0xa8u, 0u);
    u8* const target2 = callPtr(kUnit035ad6f4FnGetTargetObj2, self);
    callVoid(kUnit035ad6f4FnInitTexSamplerObj, self + 0x9acu, target2 + 0xa8u, 0u);
}

void drawWaterSubPass_035a6cb8(u8* self, u8* drawCtx) {
    callVoid(kUnit035ad6f4FnLockMutex, self);
    u8* const sub460 = self + 0x460u;
    u8* const sub3C = self + 0x3cu;

    callVoid(kUnit035ad6f4FnBindPassState, self + 0x54fcu, drawCtx);
    callVoid(kUnit035ad6f4FnActivateState, self + 0x6b4u, drawCtx);
    callVoid(kUnit035ad6f4FnApplyViewport, self + 0x84cu, drawCtx, self + 0x6b4u);

    u8* const sysMgr = readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr);
    u8* const progHolderA = readPtr(readPtr(readPtr(sysMgr + 0x2c0u) + 0x300u));
    u8* const progA = readPtr(progHolderA + 0x10u);
    callVoid(kUnit035ad6f4FnActivateProgram, progA, drawCtx, 1u);
    callVoid(kUnit035ad6f4FnBindShaderBlock, self + 0x54u, drawCtx, readPtr(progA + 0x4cu), 0u, 0u);
    bindUniformBlock(readPtr(progA + 0x3cu), readU32(self + 0x54d4u), readU32(self + 0x54d8u));

    u8* const resMgr = readGuestPtr(kUnit035ad6f4ResMgrPtrAddr);
    callVoid(kUnit035ad6f4FnBindResSampler, resMgr + 0x5b0u, drawCtx);
    issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x3b4u);

    u8* listHdr = readPtr(self + 0x898u);
    if (readS32(listHdr) > 0) {
        callVoid(kUnit035ad6f4FnBindPassState, self + 0x5594u, drawCtx);
        callVoid(kUnit035ad6f4FnActivateState, sub460 + 0x254u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, sub460 + 0x3ecu, drawCtx, sub460 + 0x254u);

        u8* const sysMgrCur = readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr);
        u8* const progHolderB = readPtr(readPtr(sysMgrCur + 0x2c0u) + 0x2f4u);
        u8* const resMgrCur = readGuestPtr(kUnit035ad6f4ResMgrPtrAddr);
        callVoid(kUnit035ad6f4FnBindResSampler, resMgrCur + 0x4fcu, drawCtx);

        u8* activeProg = readPtr(readPtr(progHolderB) + 0x08u);
        callVoid(kUnit035ad6f4FnActivateProgram, activeProg, drawCtx, 1u);

        const f32 refX = readGuestF32(kUnit035ad6f4RefVecXAddr);
        const f32 refY = readGuestF32(kUnit035ad6f4RefVecYAddr);
        const f32 refZ = readGuestF32(kUnit035ad6f4RefVecZAddr);

        listHdr = readPtr(self + 0x898u);
        for (u32 idx = 0u; static_cast<s32>(idx) < readS32(listHdr); ++idx) {
            const u8* const item = selectListItem(listHdr, idx);
            if (readU8(item + 0x20u) == 0u) {
                const u8* const itemCheck = selectListItem(listHdr, idx);
                if (readF32(itemCheck + 0x0cu) == refX && readF32(itemCheck + 0x10u) == refY &&
                    readF32(itemCheck + 0x14u) == refZ) {
                    const u8* const uniform = selectUniformEntry(self, idx);
                    bindUniformBlock(readPtr(activeProg + 0x3cu), readU32(uniform + 0x04u),
                                     readU32(uniform + 0x08u));
                    issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
                    listHdr = readPtr(self + 0x898u);
                }
            }
        }

        const u8* const groupB = readPtr(activeProg);
        const u32 selIdxB = readU16(readPtr(groupB + 0x18u) + 0x18u);
        activeProg = selectProgramEntry(groupB, selIdxB);
        callVoid(kUnit035ad6f4FnActivateProgram, activeProg, drawCtx, 1u);

        listHdr = readPtr(self + 0x898u);
        for (u32 idx = 0u; static_cast<s32>(idx) < readS32(listHdr); ++idx) {
            const u8* const item = selectListItem(listHdr, idx);
            if (readU8(item + 0x20u) == 0u) {
                const u8* const itemCheck = selectListItem(listHdr, idx);
                if (readF32(itemCheck + 0x0cu) != refX || readF32(itemCheck + 0x10u) != refY ||
                    readF32(itemCheck + 0x14u) != refZ) {
                    const u8* const uniform = selectUniformEntry(self, idx);
                    bindUniformBlock(readPtr(activeProg + 0x3cu), readU32(uniform + 0x04u),
                                     readU32(uniform + 0x08u));
                    issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
                    listHdr = readPtr(self + 0x898u);
                }
            }
        }

        const u8* const groupC = readPtr(activeProg);
        u8* descC = readPtr(groupC + 0x18u);
        if (readU32(groupC + 0x14u) > 1u) {
            descC = addGuestOffset(descC, 0x1cu);
        }
        const u32 selIdxC = readU16(descC + 0x18u);
        activeProg = selectProgramEntry(groupC, selIdxC);
        callVoid(kUnit035ad6f4FnActivateProgram, activeProg, drawCtx, 1u);

        listHdr = readPtr(self + 0x898u);
        for (u32 idx = 0u; static_cast<s32>(idx) < readS32(listHdr); ++idx) {
            const u8* const item = selectListItem(listHdr, idx);
            if (readU8(item + 0x20u) != 0u) {
                const u8* const uniform = selectUniformEntry(self, idx);
                bindUniformBlock(readPtr(activeProg + 0x3cu), readU32(uniform + 0x04u),
                                 readU32(uniform + 0x08u));
                issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
                listHdr = readPtr(self + 0x898u);
            }
        }

        callVoid(kUnit035ad6f4FnFlushRenderTarget, readPtr(sub460 + 0x270u), drawCtx);
    }

    callVoid(kUnit035ad6f4FnBindPassState, self + 0x562cu, drawCtx);
    callVoid(kUnit035ad6f4FnActivateState, sub3C + 0x254u, drawCtx);
    callVoid(kUnit035ad6f4FnApplyViewport, sub3C + 0x3ecu, drawCtx, sub3C + 0x254u);

    u8* const sysMgrEnd = readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr);
    u8* const progEnd = readPtr(readPtr(sysMgrEnd + 0x2c0u) + 0x308u);
    callVoid(kUnit035ad6f4FnActivateProgram, progEnd, drawCtx, 1u);
    callVoid(kUnit035ad6f4FnBindShaderBlock, sub460 + 0x18u, drawCtx, readPtr(progEnd + 0x4cu), 0u,
             0u);
    callVoid(kUnit035ad6f4FnBindResSampler, readGuestPtr(kUnit035ad6f4ResMgrPtrAddr) + 0x5b0u,
             drawCtx);
    issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x3b4u);
    callVoid(kUnit035ad6f4FnFlushRenderTarget, readPtr(sub3C + 0x270u), drawCtx);
    callVoid(kUnit035ad6f4FnUnlockMutex, self);
}

void renderWaterSlot_035a7454(u8* self, u8* drawCtx, u32 slotIndex) {
    u8* const baseSlots = readPtr(self + 0x08u);
    u8* const slot = slotIndex < readU32(self + 0x04u)
                         ? addGuestOffset(baseSlots, slotIndex * kUnit035ad6f4SlotStride)
                         : baseSlots;

    if (((readU32(self + 0x0cu) >> 30) & 1u) != 1u) {
        return;
    }
    const s32 activeFlagIdx = readS32(self + 0x3ecu);
    if (readU8(addGuestSignedOffset(self, activeFlagIdx) + 0x3f0u) == 0u) {
        return;
    }

    u8* const slotBase = slot + 0x1cu;
    u8* const slotSub864 = slot + 0x864u;
    if ((readU32(slot + 0x14u) & 1u) == 0u) {
        const f32 oneVal = readGuestF32(kUnit035ad6f4OneF32Addr);

        u8* curPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        callVoid(kUnit035ad6f4FnActivateState, curPair + 0x254u, drawCtx);
        curPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        callVoid(kUnit035ad6f4FnApplyViewport, curPair + 0x3ecu, drawCtx, curPair + 0x254u);
        curPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        clearRenderBuffer(curPair + 0x254u, drawCtx, oneVal);

        u32 otherIdx = readU32(slot + 0x18u) == 0u ? 1u : 0u;
        u8* otherPair = addGuestOffset(slotBase, otherIdx * kUnit035ad6f4PairStride);
        callVoid(kUnit035ad6f4FnActivateState, otherPair + 0x254u, drawCtx);
        otherIdx = readU32(slot + 0x18u) == 0u ? 1u : 0u;
        otherPair = addGuestOffset(slotBase, otherIdx * kUnit035ad6f4PairStride);
        callVoid(kUnit035ad6f4FnApplyViewport, otherPair + 0x3ecu, drawCtx, otherPair + 0x254u);
        otherIdx = readU32(slot + 0x18u) == 0u ? 1u : 0u;
        otherPair = addGuestOffset(slotBase, otherIdx * kUnit035ad6f4PairStride);
        clearRenderBuffer(otherPair + 0x254u, drawCtx, oneVal);

        callVoid(kUnit035ad6f4FnActivateState, slot + 0xab8u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, slot + 0xc50u, drawCtx, slot + 0xab8u);
        clearRenderBuffer(slot + 0xab8u, drawCtx, oneVal);

        callVoid(kUnit035ad6f4FnActivateState, slot + 0xab8u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, slot + 0xc50u, drawCtx, slot + 0xab8u);
        clearRenderBuffer(slot + 0xab8u, drawCtx, oneVal);

        callVoid(kUnit035ad6f4FnPrepareSubC8C, slot + 0xc8cu, drawCtx);
        callVoid(kUnit035ad6f4FnRegisterModelSlot, slot + 0x118cu, drawCtx);
        writeU32(slot + 0x14u, readU32(slot + 0x14u) | 1u);
    }

    callVoid(kUnit035ad6f4FnBindPassState, self + 0x3fcu, drawCtx);

    const u32 backIdx = readU32(slot + 0x18u) == 0u ? 1u : 0u;
    u8* const backPair = addGuestOffset(slotBase, backIdx * kUnit035ad6f4PairStride);
    u8* const sysMgr = readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr);
    u8* const mainProg = readPtr(readPtr(readPtr(readPtr(sysMgr + 0x2c0u) + 0x300u)) + 0x08u);
    callVoid(kUnit035ad6f4FnActivateProgram, mainProg, drawCtx, 1u);
    callVoid(kUnit035ad6f4FnBindShaderBlock, backPair + 0x18u, drawCtx, readPtr(mainProg + 0x4cu),
             0u, 0u);
    bindUniformBlock(readPtr(mainProg + 0x3cu), readU32(slot + 0x6a3cu), readU32(slot + 0x6a40u));

    const f32 zeroVal = readGuestF32(kUnit035ad6f4ZeroF32Addr);
    if ((readU32(self + 0x0cu) & 0x00300000u) != 0u || readF32(slot + 0x6a64u) != zeroVal ||
        readF32(slot + 0x6a68u) != zeroVal) {
        u8* const curPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        callVoid(kUnit035ad6f4FnActivateState, curPair + 0x254u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, curPair + 0x3ecu, drawCtx, curPair + 0x254u);
        callVoid(kUnit035ad6f4FnBindResSampler, readGuestPtr(kUnit035ad6f4ResMgrPtrAddr) + 0x5b0u,
                 drawCtx);
        issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x3b4u);

        callVoid(kUnit035ad6f4FnActivateState, slotSub864 + 0x254u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, slotSub864 + 0x3ecu, drawCtx, slotSub864 + 0x254u);
        issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x3b4u);

        const u32 flags = readU32(self + 0x0cu);
        if (((flags >> 20) & 1u) != 0u) {
            writeU32(self + 0x0cu, (flags & ~0x00100000u) | 0x00200000u);
        } else {
            writeU32(self + 0x0cu, flags & ~0x00300000u);
        }
    }
    callVoid(kUnit035ad6f4FnUpdateSubC8C, slot + 0xc8cu, drawCtx, self + 0x5c4u);

    const u32 cmpIdx = readU32(slot + 0x18u);
    u8* const cmpCur = selectSlotPair(slotBase, cmpIdx);
    u8* const cmpOther =
        addGuestOffset(slotBase, (cmpIdx == 0u ? 1u : 0u) * kUnit035ad6f4PairStride);
    if (readF32(cmpCur + 0x404u) != readF32(cmpOther + 0x404u) ||
        readF32(cmpCur + 0x408u) != readF32(cmpOther + 0x408u) ||
        readF32(cmpCur + 0x40cu) != readF32(cmpOther + 0x40cu)) {
        writeU32(self + 0x0cu, readU32(self + 0x0cu) | 0x00100000u);
        u8* const diffTarget = selectSlotPair(slotBase, readU32(slot + 0x18u));
        callVoid(kUnit035ad6f4FnBindPassState, self + 0x52cu, drawCtx);
        callVoid(kUnit035ad6f4FnActivateState, diffTarget + 0x254u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, diffTarget + 0x3ecu, drawCtx, diffTarget + 0x254u);

        const u32 curIdxAfter = readU32(slot + 0x18u);
        u8* const curAfter = selectSlotPair(slotBase, curIdxAfter);
        u8* const otherAfter =
            addGuestOffset(slotBase, (curIdxAfter == 0u ? 1u : 0u) * kUnit035ad6f4PairStride);
        u8* const diffProg =
            readPtr(readPtr(readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr) + 0x2c0u) + 0x304u);
        callVoid(kUnit035ad6f4FnActivateProgram, diffProg, drawCtx, 1u);
        callVoid(kUnit035ad6f4FnBindShaderBlock, slot + 0xca4u, drawCtx, readPtr(diffProg + 0x4cu),
                 0u, 0u);
        callVoid(kUnit035ad6f4FnBindResSampler, readGuestPtr(kUnit035ad6f4ResMgrPtrAddr) + 0x4fcu,
                 drawCtx);

        if (readF32(curAfter + 0x404u) != readF32(otherAfter + 0x404u)) {
            bindUniformBlock(readPtr(diffProg + 0x3cu), readU32(slot + 0x6a74u),
                             readU32(slot + 0x6a78u));
            issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
        }
        if (readF32(curAfter + 0x40cu) != readF32(otherAfter + 0x40cu)) {
            bindUniformBlock(readPtr(diffProg + 0x3cu), readU32(slot + 0x6aa0u),
                             readU32(slot + 0x6aa4u));
            issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
        }
        callVoid(kUnit035ad6f4FnFlushRenderTarget, readPtr(diffTarget + 0x270u), drawCtx);
    }

    if (readS32(slot + 0x6b24u) > 0) {
        u8* const activePair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        for (u32 passIdx = 0u; passIdx < 2u; ++passIdx) {
            const u32 modeBits = passIdx == 0u ? 1u : 2u;
            const u32 stateWord = (readU32(self + 0x500u) & 0xfffffff0u) | modeBits;
            writeU32(self + 0x500u, stateWord);
            const u32 maskBits = stateWord != 0u ? 0x00u : 0x10u;
            writeU32(self + 0x4acu, (readU32(self + 0x4acu) & ~0x70u) | maskBits);

            callVoid(kUnit035ad6f4FnBindPassState, self + 0x494u, drawCtx);
            callVoid(kUnit035ad6f4FnActivateState, activePair + 0x254u, drawCtx);
            callVoid(kUnit035ad6f4FnApplyViewport, activePair + 0x3ecu, drawCtx,
                     activePair + 0x254u);

            u8* const subProg =
                readPtr(readPtr(readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr) + 0x2c0u) + 0x2f8u);
            callVoid(kUnit035ad6f4FnActivateProgram, subProg, drawCtx, 1u);
            callVoid(kUnit035ad6f4FnBindResSampler,
                     readGuestPtr(kUnit035ad6f4ResMgrPtrAddr) + 0x4fcu, drawCtx);

            const u32 itemCount = readU32(slot + 0x6b24u);
            u8* const items = readPtr(slot + 0x6b2cu);
            for (u32 itemIdx = 0u; itemIdx < itemCount; ++itemIdx) {
                const u8* const item = readPtr(addGuestOffset(items, itemIdx * 4u));
                if (readU8(item + 0x10u) == passIdx) {
                    u8* const uniformBase = readPtr(slot + 0x6b34u);
                    u8* const uniform =
                        itemIdx < readU32(slot + 0x6b30u)
                            ? addGuestOffset(uniformBase, itemIdx * kUnit035ad6f4UniformStride)
                            : uniformBase;
                    bindUniformBlock(readPtr(subProg + 0x3cu), readU32(uniform + 0x04u),
                                     readU32(uniform + 0x08u));
                    issueDrawIfReady(readGuestPtr(kUnit035ad6f4DrawMgrPtrAddr), 0x1c4u);
                    writeU32(self + 0x0cu, readU32(self + 0x0cu) | 0x00100000u);
                }
            }
        }
    }

    const u32 instSlotIdx = 1u - readU32(slot + 0x6bd8u);
    u8* const instCountsBase = slot + 0x6bdcu;
    const s32 instCount = instSlotIdx < 2u
                              ? readS32(addGuestOffset(instCountsBase, instSlotIdx * 4u))
                              : readS32(instCountsBase);
    if (instCount > 0) {
        u8* const curPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
        const u32 stateWord = (readU32(self + 0x500u) & 0xfffffff0u) | 2u;
        writeU32(self + 0x500u, stateWord);
        writeU32(self + 0x4acu, readU32(self + 0x4acu) & ~0x70u);

        callVoid(kUnit035ad6f4FnBindPassState, self + 0x494u, drawCtx);
        callVoid(kUnit035ad6f4FnActivateState, curPair + 0x254u, drawCtx);
        callVoid(kUnit035ad6f4FnApplyViewport, curPair + 0x3ecu, drawCtx, curPair + 0x254u);

        u8* const instProg = readPtr(
            readPtr(readPtr(readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr) + 0x2c0u) + 0x2fcu) +
            0x08u);
        callVoid(kUnit035ad6f4FnActivateProgram, instProg, drawCtx, 1u);
        callVoid(kUnit035ad6f4FnBindResSampler, self + 0x778u, drawCtx);

        bindUniformBlock(readPtr(instProg + 0x3cu), readU32(slot + 0x6b78u),
                         readU32(slot + 0x6b7cu));
        u8* slotInfo1 = readPtr(instProg + 0x3cu);
        if (readU32(instProg + 0x38u) > 1u) {
            slotInfo1 = addGuestOffset(slotInfo1, 0x0cu);
        }
        bindUniformBlock(slotInfo1, readU32(slot + 0x6ba4u), readU32(slot + 0x6ba8u));

        callVoid(kUnit035ad6f4FnBindInstDraw, zeroVal, readGuestF32(kUnit035ad6f4InstDrawParamAddr),
                 readGuestPtr(kUnit035ad6f4InstDrawObjPtrAddr), drawCtx);

        const u32 drawIdx = 1u - readU32(slot + 0x6bd8u);
        const u32 drawInstCount = drawIdx < 2u
                                      ? readU32(addGuestOffset(instCountsBase, drawIdx * 4u))
                                      : readU32(instCountsBase);
        const u32 indexCount = readU32(self + 0x76cu);
        if (indexCount != 0u) {
            callVoid(kUnit035ad6f4FnDrawIndexed, readU32(self + 0x75cu), indexCount,
                     readU32(self + 0x758u), readU32(self + 0x760u) + readU32(self + 0x764u), 0u,
                     drawInstCount, 0u);
        }
        writeU32(self + 0x0cu, readU32(self + 0x0cu) | 0x00100000u);
    }

    if (((readU32(self + 0x0cu) >> 16) & 1u) == 0u) {
        drawWaterSubPass_035a6cb8(slot + 0x118cu, drawCtx);
    }

    u8* const finalPair = selectSlotPair(slotBase, readU32(slot + 0x18u));
    callVoid(kUnit035ad6f4FnFlushRenderTarget, readPtr(finalPair + 0x270u), drawCtx);
    callVoid(kUnit035ad6f4FnFlushRenderTarget, readPtr(slotSub864 + 0x270u), drawCtx);
}

void updateWaterInteraction_035ac6ec(f32 waterHeight, u8* self, u8* entityRef) {
    if (entityRef == nullptr) {
        return;
    }
    u8* const entityObj = readPtr(entityRef + 0x04u);
    if (entityObj == nullptr) {
        return;
    }
    u8* const sysMgr = readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr);
    if (((readU32(sysMgr + 0x944u) >> 1) & 1u) == 0u) {
        return;
    }

    if (readGuestU32(kUnit035ad6f4InitFlagAddr) == 0u) {
        writeGuestU32(kUnit035ad6f4InitFlagAddr, 1u);
        writeGuestU32(kUnit035ad6f4InitValueAddr, kUnit035ad6f4InitTagAddr);
    }

    if (vcallAt<u32>(entityObj, 0x08u, 0x0cu) == 0u) {
        return;
    }
    if (vcallAt<u32>(entityObj, 0x08u, 0x5cu) == 0u) {
        return;
    }

    const u8* const posPtr = vcallAt<u8*>(entityObj, 0x08u, 0x3cu);
    botw::GuestLocal<std::array<u8, 24>> posPair{};
    const u32 posXBits = readU32(posPtr + 0x00u);
    const u32 posYBits = readU32(posPtr + 0x04u);
    const u32 posZBits = readU32(posPtr + 0x08u);
    writeU32(posPair.ptr()->data() + 0x00u, posXBits);
    writeU32(posPair.ptr()->data() + 0x04u, posYBits);
    writeU32(posPair.ptr()->data() + 0x08u, posZBits);
    writeU32(posPair.ptr()->data() + 0x0cu, posXBits);
    writeF32(posPair.ptr()->data() + 0x10u,
             waterHeight + readGuestF32(kUnit035ad6f4HeightBiasAddr));
    writeU32(posPair.ptr()->data() + 0x14u, posZBits);

    u8* const posA = posPair.ptr()->data();
    u8* const posB = posPair.ptr()->data() + 0x0cu;

    const f32 dist = callF32(kUnit035ad6f4FnVec3Distance, posA, readPtr(self + 0x08u));
    if (dist > readGuestF32(kUnit035ad6f4MaxDistAddr)) {
        return;
    }

    const f32 radius = vcallAt<f32>(entityObj, 0x08u, 0xccu);
    const f32 heightDiff = readF32(posA + 0x04u) - waterHeight;
    const f32 halfConst = readGuestF32(kUnit035ad6f4HalfF32Addr);
    const f32 zeroConst = readGuestF32(kUnit035ad6f4ZeroF32Addr);
    const f32 threeConst = readGuestF32(kUnit035ad6f4ThreeF32Addr);
    const f32 oneConst = readGuestF32(kUnit035ad6f4OneF32Addr);

    const f32 radiusSq = radius * radius;
    const f32 chordSq = -std::fmaf(heightDiff, heightDiff, -radiusSq);
    const f32 crossRadius = chordSq > zeroConst ? invSqrt(chordSq, threeConst, halfConst) * chordSq
                                                : zeroConst * zeroConst;

    const f32 shiftedHeight = heightDiff - oneConst;
    const f32 clampedHeight = shiftedHeight >= 0.0f ? shiftedHeight : zeroConst;
    f32 strength = zeroConst;
    if (clampedHeight < radius) {
        const f32 subChordSq = -std::fmaf(clampedHeight, clampedHeight, -radiusSq);
        const f32 subCross = subChordSq > zeroConst
                                 ? invSqrt(subChordSq, threeConst, halfConst) * subChordSq
                                 : zeroConst * subChordSq;
        strength = subCross * readF32(self + 0x14u);
    }

    u8* const subMgr =
        callPtr(kUnit035ad6f4FnGetWaterSubMgr, readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr));
    const u32 kind = readU32(readPtr(entityRef) + 0x1dcu);
    u8* const target = readPtr(subMgr + 0x1cu);

    if (kind == 0u) {
        callVoid(kUnit035ad6f4FnNotifyKind0, strength, target, entityRef);
        u8* const subMgrAfter =
            callPtr(kUnit035ad6f4FnGetWaterSubMgr, readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr));
        callVoid(kUnit035ad6f4FnEmitSplashA, strength + zeroConst,
                 readGuestF32(kUnit035ad6f4RippleParamAddr), subMgrAfter, posA);
        return;
    }
    if (kind == 1u) {
        callVoid(kUnit035ad6f4FnNotifyKind1, target, entityRef);
        return;
    }
    if (kind == 2u) {
        callVoid(kUnit035ad6f4FnNotifyKind2, target, entityRef);
        const u32 subKind = readU32(readPtr(entityRef) + 0x19cu);
        if (subKind == 1u) {
            botw::GuestLocal<std::array<u8, 12>> outNormal{};
            const f32 hitDot =
                vcallAt<f32>(entityObj, 0x08u, 0x7cu, outNormal.ptr()->data(), posB, 0u);
            const f32 scaled =
                (readGuestF32(kUnit035ad6f4WaveScaleAddr) * readF32(self + 0xa6cu)) / hitDot;
            const f32 paramA = crossRadius * readF32(self + 0x18u);
            const f32 invScaled =
                scaled > zeroConst ? invSqrt(scaled, threeConst, halfConst) : zeroConst;
            const f32 factor = -std::fmaf(invScaled, scaled, -oneConst);
            callVoid(kUnit035ad6f4FnEmitRippleSimple, paramA, paramA * factor, self, posA);
            return;
        }
        if (subKind == 2u) {
            botw::GuestLocal<std::array<u8, 12>> outDir{};
            const f32 hitDot =
                vcallAt<f32>(entityObj, 0x08u, 0x7cu, outDir.ptr()->data(), posB, 0u);
            const f32 scaled =
                (readGuestF32(kUnit035ad6f4WaveScaleAddr) * readF32(self + 0xa6cu)) / hitDot;
            const f32 paramA = crossRadius * readF32(self + 0x18u);
            const f32 invScaled =
                scaled > zeroConst ? invSqrt(scaled, threeConst, halfConst) : zeroConst;
            const f32 factor = -std::fmaf(invScaled, scaled, -oneConst);
            callVoid(kUnit035ad6f4FnEmitRippleDir, paramA, paramA * factor, self, posA,
                     outDir.ptr()->data());
            return;
        }
        callVoid(kUnit035ad6f4FnEmitRippleSimple, strength, zeroConst, self, posA);
        return;
    }
    if (kind == 4u) {
        botw::GuestLocal<std::array<u8, 16>> outProbe{};
        const f32 probeDist =
            vcallAt<f32>(entityObj, 0x08u, 0x84u, oneConst, outProbe.ptr()->data(), posB, 0u);
        if (probeDist > zeroConst) {
            const f32 waveBias = readGuestF32(kUnit035ad6f4WaveBiasAddr);
            const f32 radiusSum = crossRadius + waveBias;
            const f32 ratio = readGuestF32(kUnit035ad6f4WaveNumerAddr) / probeDist;
            const f32 rawWave = radiusSum * (oneConst - ratio);
            const f32 clampedWave = rawWave >= 0.0f ? rawWave : zeroConst;
            u8* const subMgrAfter =
                callPtr(kUnit035ad6f4FnGetWaterSubMgr, readGuestPtr(kUnit035ad6f4SystemMgrPtrAddr));
            callVoid(kUnit035ad6f4FnEmitSplashB,
                     readGuestF32(kUnit035ad6f4SplashScaleAddr) * (radiusSum + clampedWave),
                     waveBias, subMgrAfter, posA);
            callVoid(kUnit035ad6f4FnEmitRippleSimple, radiusSum + radiusSum, clampedWave, self,
                     posA);
        }
        return;
    }
    if (kind == 6u) {
        callVoid(kUnit035ad6f4FnNotifyKind6, target, entityRef);
    }
}

} // namespace ksys

BOTW_EXPORT(0x035a25e0, &ksys::initWaterSystem_035a25e0);
BOTW_EXPORT(0x035a6cb8, &ksys::drawWaterSubPass_035a6cb8);
BOTW_EXPORT(0x035a7454, &ksys::renderWaterSlot_035a7454);
BOTW_EXPORT(0x035ac6ec, &ksys::updateWaterInteraction_035ac6ec);
