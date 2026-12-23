#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] constexpr u32 kGx2BeginDisplayListExAddr = 0x04004548u;
[[maybe_unused]] constexpr u32 kGx2EndDisplayListAddr = 0x040045f8u;
[[maybe_unused]] constexpr u32 kGx2SetFetchShaderAddr = 0x040047d8u;
[[maybe_unused]] constexpr u32 kGx2SetPixelShaderAddr = 0x04004838u;
[[maybe_unused]] constexpr u32 kGx2SetVertexShaderAddr = 0x04004908u;
[[maybe_unused]] constexpr u32 kAxInitAddr = 0x040049f8u;
[[maybe_unused]] constexpr u32 kAxInitProfileAddr = 0x04004a00u;
[[maybe_unused]] constexpr u32 kAxRegisterAppFrameCallbackAddr = 0x04004a10u;
[[maybe_unused]] constexpr u32 kAxSetDefaultMixerSelectAddr = 0x04004a88u;
[[maybe_unused]] constexpr u32 kCosWarnAddr = 0x04004e48u;
[[maybe_unused]] constexpr u32 kDcInvalidateRangeAddr = 0x04004e60u;
[[maybe_unused]] constexpr u32 kOsCreateAlarmAddr = 0x04005000u;
[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOsLockMutexAddr = 0x04005138u;
[[maybe_unused]] constexpr u32 kOsSetAlarmUserDataAddr = 0x04005190u;
[[maybe_unused]] constexpr u32 kOsUnlockMutexAddr = 0x040051e0u;
[[maybe_unused]] constexpr u32 kMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

[[maybe_unused]] inline u32 readLeU32(const u8* ptr) {
    return static_cast<u32>(ptr[0]) | (static_cast<u32>(ptr[1]) << 8u) |
           (static_cast<u32>(ptr[2]) << 16u) | (static_cast<u32>(ptr[3]) << 24u);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = const_cast<u8*>(val);
}

[[maybe_unused]] inline void writeLeU32(u8* ptr, u32 val) {
    ptr[0] = static_cast<u8>(val & 0xffu);
    ptr[1] = static_cast<u8>((val >> 8u) & 0xffu);
    ptr[2] = static_cast<u8>((val >> 16u) & 0xffu);
    ptr[3] = static_cast<u8>((val >> 24u) & 0xffu);
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(ptr));
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline void writeSafeStringPtr(u8* ptr, const u8* cstr) {
    writePtr(ptr, cstr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 ppcU32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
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

[[maybe_unused]] inline f32 ppcFmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

[[maybe_unused]] inline f32 ppcFnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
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

[[maybe_unused]] inline f32 calcActorScaledRate(const u8* actor, u32 slotIndex, u32 entryOffset,
                                                u32 flagMask) {
    const u8* node = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* slotPtr = readPtr(node + 0x244u);
    if (slotIndex < readU32(node + 0x240u)) {
        slotPtr += slotIndex * 4u;
    }
    const f32 base = readF32(readPtr(slotPtr) + entryOffset);
    if ((readU32(actor + 0xae0u) & flagMask) == 0u) {
        return base * readGuestF32(0x100c4f94u);
    }
    const f32 num = ppcS32BiasToF32(readU32(actor + 0xae4u), 0x100c4fe0u);
    return base * (num / readGuestF32(0x100c4fd4u));
}

[[maybe_unused]] inline s32 calcScaledStat(const u8* self, u32 mgrOffset, u32 selfOffset) {
    const u8* mgr = callPtr(0x02af8fd8u);
    if (mgr == nullptr) {
        return 0;
    }
    const f32 base = ppcS32BiasToF32(readU32(mgr + mgrOffset), 0x101a8640u);
    return ppcFctiwz(static_cast<f64>(base * readF32(self + selfOffset)));
}

[[maybe_unused]] inline u8* initCompactRecord(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x0eu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    *(self + 0x0au) = 0u;
    *(self + 0x04u) = 0x7fu;
    *(self + 0x0bu) = 0u;
    *(self + 0x01u) = 0u;
    *(self + 0x02u) = 0u;
    *(self + 0x00u) = 0u;
    *(self + 0x08u) = 0x40u;
    *(self + 0x09u) = 0u;
    callVoid(kMemsetAddr, self + 0x0cu, 0xffffffffu, 2u);
    callVoid(kMemsetAddr, self + 0x05u, 0u, 3u);
    return self;
}

} // namespace

namespace uking {

u32 getActorActionParam_0249e254(u8* actor) {
    if (callU32(0x0249df4cu, actor, 0u) == 0u) {
        return 0u;
    }
    const u8* data = callPtr(0x030e15b8u, actor);
    const u8* slotPtr = readPtr(data + 0x244u);
    if (9u < readU32(data + 0x240u)) {
        slotPtr += 9u * 4u;
    }
    const u8* entry = readPtr(slotPtr);
    callVoid(0x030e0578u, actor);
    return callU32(0x0249dffcu, readF32(entry + 0x1d4u));
}

f32 calcActorScaledRateB_024a00e8(const u8* actor) {
    return calcActorScaledRate(actor, 0x11u, 0x2b4u, 0x40u);
}

void triggerTimerAction_02603388(u8* self) {
    const f32 scale = readGuestF32(0x100f499cu);
    const f32 value = readF32(readPtr(self + 0x34u));
    writeF32(self + 0x20u, value);
    s32 count = ppcFctiwz(static_cast<f64>(value * scale));
    if (count > 0x1e) {
        count = 0x1e;
    }
    writeF32(self + 0x48u, ppcS32BiasToF32(static_cast<u32>(count), 0x100f49a0u));
    callVoid(0x037b8284u, self, guestPtr(0x100f49a8u), nullptr);
}

void setEntryNameAndFlags_029f9550(u8* self, u32 tag, const u8* name, const u8* flagsPtr) {
    botw::GuestLocal<std::array<u8, 8>> localStr;
    writeSafeStringPtr(localStr.ptr()->data(), name);
    callVoid(0x030b0cb8u, self + 0x90u, localStr.ptr()->data());
    writeU16(self + 0x9au, readU16(flagsPtr));
    writeU32(self + 0x8cu, tag);
    if (readS32(self + 0x80u) != -1 && readS32(self + 0x84u) != -1) {
        callVoid(0x03c6048cu, self + 0x38u, 0u);
    }
}

void destroyEntryArrays_029f9800(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        callVoid(0x0420cd64u, self + 0x15f4u, 7u, 0x230u, 0x029f51b0u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x14u, 10u, 0x230u, 0x029f51b0u, 0u, 0u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

s32 calcScaledStatA_02ae119c(const u8* self) { return calcScaledStat(self, 0x6dcu, 0x94u); }

s32 calcScaledStatB_02ae1228(const u8* self) { return calcScaledStat(self, 0x76cu, 0x98u); }

s32 calcScaledStatC_02ae146c(const u8* self) { return calcScaledStat(self, 0x65cu, 0x90u); }

s32 calcScaledStatD_02ae14f8(const u8* self) { return calcScaledStat(self, 0x67cu, 0x90u); }

s32 calcScaledStatE_02ae4910(const u8* self) { return calcScaledStat(self, 0x6ecu, 0x94u); }

u8* initSegmentRecord_02af4190(u8* self, const u8* startVec, const u8* endVec, u32 tag, u8 flagA,
                               u8 flagB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x20u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, readU32(startVec + 0x00u));
    writeU32(self + 0x04u, readU32(startVec + 0x04u));
    writeU32(self + 0x08u, readU32(startVec + 0x08u));
    writeU32(self + 0x0cu, readU32(endVec + 0x00u));
    writeU32(self + 0x10u, readU32(endVec + 0x04u));
    writeU32(self + 0x14u, readU32(endVec + 0x08u));
    *(self + 0x1du) = flagB;
    writeU32(self + 0x18u, tag);
    *(self + 0x1cu) = flagA;
    return self;
}

void computeFrustumMetrics_03b1e2c4(u8* outMetricA, u8* outMetricB, const u8* src) {
    botw::GuestLocal<std::array<u8, 0x40>> localMat;
    u8* mat = localMat.ptr()->data();
    callVoid(0x030c2fdcu, mat, src);
    if (outMetricA != nullptr) {
        const f32 m28 = readF32(mat + 0x28u);
        const f32 m2c = readF32(mat + 0x2cu);
        const f32 m38 = readF32(mat + 0x38u);
        const f32 m3c = readF32(mat + 0x3cu);
        writeF32(outMetricA, -((m2c - m28) / (m3c - m38)));
    }
    if (outMetricB != nullptr) {
        const f32 m28 = readF32(mat + 0x28u);
        const f32 m2c = readF32(mat + 0x2cu);
        const f32 m38 = readF32(mat + 0x38u);
        const f32 m3c = readF32(mat + 0x3cu);
        writeF32(outMetricB, -((m28 + m2c) / (m38 + m3c)));
    }
}

void moveNodeToPrimaryList_03acb7a8(u8* self) {
    u8* oldList = readPtr(self + 0x0cu);
    u8* newList = readPtr(self + 0x58u);
    if (oldList != nullptr) {
        writeU32(self + 0x0cu, 0u);
        callVoid(0x0308e808u, self);
        writeS32(oldList + 0x08u, readS32(oldList + 0x08u) - 1);
    }
    writePtr(self + 0x0cu, newList);
    callVoid(0x0308e7c8u, newList, self);
    writeS32(newList + 0x08u, readS32(newList + 0x08u) + 1);
    *(self + 0x80u) = 0u;
    callVoid(0x03acb798u, self);
}

void initRenderPreset_03af8ecc(u32 unused, u8* out) {
    (void)unused;
    writeU16(out + 0x00u, 3u);
    writeU32(out + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(out + 0x10u, readGuestU32(0x10549dd4u));
    writeU32(out + 0x18u, readGuestU32(0x1036edccu));
    writeU32(out + 0x14u, readGuestU32(0x10549dd8u));
    writeU32(out + 0x1cu, readGuestU32(0x1054a51cu));
    writeU32(out + 0x20u, readGuestU32(0x1054a520u));
    writeU32(out + 0x24u, readGuestU32(0x1054a524u));
    writeU32(out + 0x28u, readGuestU32(0x1054a528u));
    writeU32(out + 0x2cu, readGuestU32(0x1054a4fcu));
    writeU32(out + 0x30u, readGuestU32(0x1054a500u));
    writeU32(out + 0x34u, readGuestU32(0x1054a504u));
    writeU32(out + 0x38u, readGuestU32(0x1054a508u));
    writeU32(out + 0x3cu, readGuestU32(0x1036edc8u));
    writeU32(out + 0x40u, readGuestU32(0x1036eff4u));
}

void syncDrawParams_03b4f974(u8* self) {
    const u8* bounds = readPtr(self + 0x08u);
    u8* target = readPtr(self + 0x0cu);
    if (bounds != nullptr && target != nullptr) {
        writeU32(self + 0x574u, readU32(bounds + 0x08u));
        writeU32(self + 0x578u, readU32(bounds + 0x0cu));
        writeU32(self + 0x57cu, readU32(bounds + 0x10u));
        writeU32(self + 0x580u, readU32(bounds + 0x14u));
        const u8* boundsHead = readPtr(self + 0x08u);
        writeU32(self + 0x56cu, readU32(boundsHead + 0x00u));
        writeU32(self + 0x570u, readU32(boundsHead + 0x04u));
        callVoid(0x02f4c3c0u, self + 0x414u, readPtr(self + 0x0cu), *(self + 0x4bau),
                 readU16(self + 0x4b8u));
        writeU32(self + 0x7e8u, readU32(self + 0x7e8u) | 0x400u);
    }
}

void updateCoreFlag_03ac5978(u8* outFlag) {
    const u8* mgr = readGuestPtr(0x1047eb9cu);
    const u32 coreId = callU32(kOsGetCoreIdAddr);
    const s32 slot = readGuestS32(0x1054aba0u + coreId * 4u);
    if ((readU32(mgr + slot * 0x38 + 0x48u) & 1u) == 0u) {
        *outFlag &= 0xfeu;
        return;
    }
    *outFlag |= 1u;
}

void moveNodeToSecondaryList_03acb894(u8* self) {
    u8* oldList = readPtr(self + 0x0cu);
    u8* targetBase = readPtr(self + 0x54u);
    u8* newList = targetBase + 0x190u;
    if (oldList != nullptr) {
        writeU32(self + 0x0cu, 0u);
        callVoid(0x0308e808u, self);
        writeS32(oldList + 0x08u, readS32(oldList + 0x08u) - 1);
    }
    writePtr(self + 0x0cu, newList);
    callVoid(0x0308e7e8u, newList, self);
    writeS32(targetBase + 0x198u, readS32(targetBase + 0x198u) + 1);
    *(self + 0x80u) = 1u;
    *(self + 0x70u) = 1u;
}

void startFadeEffect_03aebd48(u8* self, u32 param) {
    if (*(self + 0x701u) != 0u && readU32(self + 0x688u) == 0u) {
        botw::GuestLocal<std::array<u8, 8>> safeStr;
        writeSafeString(safeStr.ptr()->data(), 0x1036e07cu);
        const u32 handle =
            callU32(0x03ac4ac0u, readGuestPtr(0x1047eb9cu), param, safeStr.ptr()->data(), 0x27u,
                    readU32(self + 0x08u), readU32(self + 0x0cu), 1u, 0u, 2u, 1u, 0u);
        writeU32(self + 0x688u, handle);
    }
}

u32 findChannelPair_03b681d0(u8* outPair, const u8* channelDesc, const u8* channelName) {
    const s32 first = static_cast<s32>(callU32(0x03b6510cu, channelDesc, channelName));
    writeS32(outPair + 0x00u, first);
    const s32 second = static_cast<s32>(callU32(0x03b65188u, channelDesc, channelName));
    writeS32(outPair + 0x04u, second);
    if (first == -1 && second == -1) {
        return 0u;
    }
    return 1u;
}

f32 getELinkDelay_03b861b0(u8* self, u8* assetCtb, u32 overwriteIdx, u8* userInstance) {
    if (callU32(0x03b99200u, self, overwriteIdx, 5u) == 0u) {
        return callF32(0x03b85290u, self, assetCtb, userInstance);
    }
    return callF32(0x03b86120u, self, overwriteIdx, userInstance);
}

f32 getELinkScale_03b86248(u8* self, u8* assetCtb, u32 overwriteIdx, u8* userInstance) {
    if (callU32(0x03b99200u, self, overwriteIdx, 0x0cu) == 0u) {
        return callF32(0x03b85460u, self, assetCtb, userInstance);
    }
    return callF32(0x03b8615cu, self, overwriteIdx, userInstance);
}

f32 getSLinkStopFrame_03b9032c(u8* self, u8* assetCtb, u32 overwriteIdx, u8* userInstance) {
    if (callU32(0x03b99200u, self, overwriteIdx, 8u) == 0u) {
        return callF32(0x03b8fb34u, self, assetCtb, userInstance);
    }
    return callF32(0x03b902ccu, self, overwriteIdx, userInstance);
}

f32 getSLinkFadeInTime_03b903c4(u8* self, u8* assetCtb, u32 overwriteIdx, u8* userInstance) {
    if (callU32(0x03b99200u, self, overwriteIdx, 9u) == 0u) {
        return callF32(0x03b8fc00u, self, assetCtb, userInstance);
    }
    return callF32(0x03b902d8u, self, overwriteIdx, userInstance);
}

f32 getSLinkDelay_03b9045c(u8* self, u8* assetCtb, u32 overwriteIdx, u8* userInstance) {
    if (callU32(0x03b99200u, self, overwriteIdx, 0x0bu) == 0u) {
        return callF32(0x03b8fd80u, self, assetCtb, userInstance);
    }
    return callF32(0x03b902e4u, self, overwriteIdx, userInstance);
}

u8* createAudioSink_03be3cfc(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03be19c4u, self, arg);
    writeU32(self + 0x08u, 0x103cf750u);
    writeU32(self + 0x1cu, 0x103cf7c8u);
    writeU32(self + 0x20u, 0x103cf7e0u);
    writeU32(self + 0xb8u, readGuestU32(0x10549de8u));
    writeU32(self + 0xbcu, readGuestU32(0x10549decu));
    writeU32(self + 0xc0u, readGuestU32(0x10549df0u));
    return self;
}

void unlinkAudioNode_03bbdbbc(u8* listObj, u8* node) {
    u8* ptrA = readPtr(node + 0x4cu);
    callVoid(0x0308e6d0u, ptrA);
    callVoid(0x0308e6d0u, readPtr(node + 0x50u));
    writeS32(listObj + 0x10u, readS32(listObj + 0x10u) - readS32(node + 0x54u));
    if (ptrA != nullptr) {
        u8* ctx = callPtr(0x03bb1598u);
        callVoid(0x03be1018u, readPtr(ctx + 0x4cu), node + 0x5cu);
    }
    callVoid(0x0308e7e8u, listObj + 0x18u, node + readS32(listObj + 0x24u));
    writeS32(listObj + 0x20u, readS32(listObj + 0x20u) + 1);
}

void initAudioEngine_03be6374(u8* self, const u8* params) {
    callVoid(kAxInitAddr);
    callVoid(kAxSetDefaultMixerSelectAddr, 0u);
    botw::GuestLocal<std::array<u8, 0x28>> localDesc;
    u8* desc = localDesc.ptr()->data();
    callVoid(0x03c28888u, desc);
    writeU32(desc + 0x10u, readU32(params + 0x0cu));
    writeU32(desc + 0x00u, readU32(params + 0x00u));
    writeU32(desc + 0x04u, readU32(params + 0x04u));
    writeU32(desc + 0x14u, readU32(params + 0x10u));
    const u32 size = callU32(0x03c24284u, desc);
    u8* buf = callPtr(0x0308e5b4u, size, readPtr(self + 0x08u), 0x40u);
    writePtr(self + 0xa1cu, buf);
    callVoid(0x03c23ed4u, desc, buf, size);
}

u8* initCompactRecordA_03be9418(u8* self) { return initCompactRecord(self); }

void setParamInt_03b9afcc(u8* self, u32 index, u32 value) {
    if (*(self + 0x50u) == 0u) {
        return;
    }
    u8* values = readPtr(self + 0x34u);
    if (values == nullptr) {
        return;
    }
    if (readU32(self + 0x2cu) <= index) {
        return;
    }
    const u32 offset = index * 4u;
    const u8* def = readPtr(readPtr(self + 0x30u) + offset);
    if (readS32(def + 0x4cu) == 2) {
        return;
    }
    if (readU32(values + offset) == value) {
        return;
    }
    writeU32(values + offset, value);
    writeU64(self + 0x38u, readU64(self + 0x38u) | (1ull << (index & 0x3fu)));
}

void initDefaultAssetNames_03bb2654() {
    writeGuestU32(0x10598030u, kSafeStringVtable);
    writeGuestU32(0x1059802cu, 0x103c8d08u);
    writeGuestU32(0x10598038u, kSafeStringVtable);
    writeGuestU32(0x10598034u, 0x103c8d14u);
    writeGuestU32(0x10598040u, kSafeStringVtable);
    writeGuestU32(0x1059803cu, 0x103c8d20u);
    writeGuestU32(0x10598048u, kSafeStringVtable);
    writeGuestU32(0x10598044u, 0x103c8d2cu);
    writeGuestU32(0x10598050u, kSafeStringVtable);
    writeGuestU32(0x1059804cu, 0x103c8d3cu);
    writeGuestU32(0x10598058u, kSafeStringVtable);
    writeGuestU32(0x10598024u, readGuestU32(0x103c8d00u));
    writeGuestU32(0x10598028u, readGuestU32(0x103c8d04u));
    writeGuestU32(0x10598054u, 0x103c8d4cu);
}

bool bindResourceByName_03bd0b48(u8* self, const u8* keyPtr, const u8* nameSafeStr) {
    const u32 keyVal = readU32(keyPtr);
    u32 resolved = 0u;
    const u8* str = readPtr(nameSafeStr);
    if (*str != readGuestU8(0x10263a00u)) {
        u8* mgr = callPtr(0x03bb1520u);
        resolved = callU32(0x03bcc390u, mgr, nameSafeStr);
    }
    botw::GuestLocal<std::array<u8, 4>> localKey;
    writeU32(localKey.ptr()->data(), keyVal);
    callVoid(0x03bd08b8u, self, localKey.ptr()->data(), resolved);
    return resolved != 0u;
}

void resetAudioMetrics_03be7830(u8* self) {
    callVoid(0x03be77ccu, readGuestF32(0x103cfc38u));
    u8* dst = readPtr(self + 0x1cu);
    if (dst != nullptr) {
        botw::GuestLocal<std::array<u8, 0x10>> localRect;
        const u8* src = callPtr(0x03bdd5d4u, localRect.ptr()->data());
        writeU32(dst + 0x00u, readU32(src + 0x00u));
        writeU32(dst + 0x04u, readU32(src + 0x04u));
        writeU32(dst + 0x08u, readU32(src + 0x08u));
        writeU32(dst + 0x0cu, readU32(src + 0x0cu));
    }
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x18u, 0x7fu);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
}

void updateTexSamplerState_03bf6940(u8* texState, u32 stageIdx, u32 unitIdx, u32 modeBits) {
    u8* dst = callPtr(0x03bf66f4u, texState, stageIdx, unitIdx);
    const u32 entryAddr = 0x103d1d88u + (modeBits & 0x3fu) * 8u;

    u32 word0 = readLeU32(dst + 0x00u);
    const u32 byte2 = readGuestU8(entryAddr + 2u);
    word0 = (word0 & 0x03ffffffu) | ((byte2 & 0x3fu) << 26u);
    writeLeU32(dst + 0x00u, word0);

    u32 word1 = readLeU32(dst + 0x04u);
    const u32 tblVal = readGuestU32(entryAddr + 4u);
    const u32 byte1 = readGuestU8(entryAddr + 1u);
    const u32 flag = ((modeBits & 0x800u) == 0u) ? ((modeBits >> 8u) & 1u) : 2u;
    word1 = (word1 & 0x802001ffu) | (flag << 28u) | ((tblVal >> 15u) & 0x00000e00u) |
            ((tblVal >> 4u) & 0x00007000u) | ((tblVal << 7u) & 0x00038000u) |
            ((tblVal << 18u) & 0x001c0000u) | ((modeBits << 21u) & 0x40000000u) |
            ((byte1 & 0x3fu) << 22u);
    writeLeU32(dst + 0x04u, word1);

    u32 word2 = readLeU32(dst + 0x08u);
    const u32 byte3 = readGuestU8(entryAddr + 3u);
    word2 = (word2 & 0xfffcffffu) | ((byte3 & 3u) << 16u);
    writeLeU32(dst + 0x08u, word2);
}

u32 packPacketDesc_03c2c35c(const u8* holder, u8* out) {
    const u8* src = readPtr(holder);
    writeU32(out + 0x00u, 2u);
    *(out + 0x04u) = 0u;
    writeU32(out + 0x08u, 1u);
    writeU32(out + 0x10u, 0u);
    writeU32(out + 0x0cu, readU32(src + 0x08u));
    writeU32(out + 0x14u, readU32(src + 0x00u));
    writePtr(out + 0x1cu, readPtr(holder) + 0x60u);
    callVoid(kMemcpyAddr, out + 0x20u, src + 0x1cu, 0x20u);
    callVoid(kMemcpyAddr, out + 0x40u, src + 0x3eu, 0x06u);
    return 1u;
}

void enqueuePacket_03c2c6cc(u8* self, u8* item, s32 index) {
    callVoid(0x04217fecu, item + 0x08u);
    writeU32(item + 0x2cu, 1u);
    callVoid(kOsLockMutexAddr, self + 0x2cu);
    u8* slot = self + index * 0x0c;
    botw::GuestLocal<std::array<u8, 4>> localSlotPtr;
    writePtr(localSlotPtr.ptr()->data(), slot + 0x04u);
    callVoid(0x03c0e660u, slot, localSlotPtr.ptr()->data(), item);
    callVoid(kOsUnlockMutexAddr, self + 0x2cu);
    callVoid(0x0421820cu, self + 0x5cu, 0u, 0u);
}

void resetShaderSlot16_03c9c42c(u8* self) {
    callVoid(0x03ca7d98u, self);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x80u, 0xffffffffu);
    writeU32(self + 0x9cu, 0xffffffffu);
    writeU32(self + 0x50u, 0x10u);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x90u, 0xffffffffu);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x98u, 0xffffffffu);
    writeU32(self + 0x8cu, 0xffffffffu);
    writeU32(self + 0x94u, 0xffffffffu);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x84u, 0xffffffffu);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x88u, 0xffffffffu);
    writeU32(self + 0x4cu, 0x0cu);
    writeU32(self + 0x58u, 0u);
}

u32 allocTexRingBuffer_03c010e4(u8* self, u32 align, u32 maxBytes) {
    const u64 res = callU64(0x03c010bcu, self, align, maxBytes);
    const u32 allocBytes = static_cast<u32>(res >> 32);
    const u32 bufAddr = static_cast<u32>(res);
    if (maxBytes < allocBytes) {
        return 0u;
    }
    writeU32(self + 0x48u, bufAddr);
    callVoid(0x03bf6314u, self + 0x18u, bufAddr, allocBytes / *(self + 0x06u));
    callVoid(0x03bf6b10u, self + 0x18u);
    callVoid(kDcInvalidateRangeAddr, readPtr(self + 0x18u), allocBytes);
    writeU16(self + 0x04u, readU16(self + 0x04u) | 1u);
    return 1u;
}

u8* createAudioStream_03c16b0c(u8* self, u32 streamMgr, u32 heapAddr, u32 streamId) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03c16a9cu, self);
    writeU32(self + 0x0cu, 0x103d79b4u);
    callVoid(0x03c15b9cu, self, streamMgr, heapAddr, guestPtr(0x103dab6cu), streamId);
    return self;
}

u8* createAlarmPair_03c1c70c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x10u, 0u);
    *(self + 0x03u) = 0u;
    writeU32(self + 0x0cu, 0u);
    *(self + 0x01u) = 0u;
    *(self + 0x05u) = 0u;
    writeU32(self + 0x38u, 0u);
    *(self + 0x02u) = 0u;
    *(self + 0x04u) = 0u;
    *(self + 0x00u) = 0u;
    callVoid(kOsCreateAlarmAddr, self + 0x40u);
    callVoid(kOsSetAlarmUserDataAddr, self + 0x40u, self);
    callVoid(kOsCreateAlarmAddr, self + 0x98u);
    callVoid(kOsSetAlarmUserDataAddr, self + 0x98u, self);
    return self;
}

u32 setupAxCallbackAndProfile_03c23e40(u8* self, u32 unused1, u32 unused2, u32 unused3, u32 tag,
                                       u32 mode) {
    (void)unused1;
    (void)unused2;
    (void)unused3;
    *(self + 0x984u) = 0u;
    if (callU32(0x03c21accu, self, mode) != 0u) {
        writeU32(self + 0x978u, tag);
        if (callU32(kAxRegisterAppFrameCallbackAddr, 0x03c23e1cu) == 0u) {
            callVoid(kAxInitProfileAddr, self + 0x998u, 0x20u);
            writeU32(self + 0x3c98u, 0u);
            writeU32(self + 0x3c9cu, 0u);
            return 1u;
        }
    }
    return 0u;
}

s32 calcAudioHeapSize_03c24284(const u8* desc) {
    const s32 a = static_cast<s32>(callU32(0x03c1ce10u));
    const s32 b = readS32(desc + 0x14u);
    const u32 cArg = callU32(0x03c1e2e4u);
    const s32 c = static_cast<s32>(callU32(0x03c21708u, cArg, readGuestU32(0x1047f1b0u)));
    const u32 dArg = callU32(0x03c33dfcu);
    const s32 d = static_cast<s32>(callU32(0x03c4117cu, dArg, readGuestU32(0x1047f1b0u)));
    s32 total = a + b + c + d + readS32(desc + 0x04u);
    if (*(desc + 0x1du) != 0u) {
        total = total + readS32(desc + 0x20u) * 0x1f80 + 0xd724;
    }
    return total + 0x1f;
}

void postAudioCmd4d_03c24a60(u32 voiceId, u32 callbackAddr, u32 userData) {
    u8* queue = callPtr(0x03c14d70u);
    u8* cmd = callPtr(0x03c14f18u, queue, 0x20u);
    if (cmd != nullptr) {
        writeU32(cmd + 0x1cu, callbackAddr);
        writeU32(cmd + 0x10u, voiceId);
        writeU32(cmd + 0x18u, userData);
        writeU32(cmd + 0x04u, 0x4du);
        callVoid(0x03c15034u, queue);
        const u32 token = callU32(0x03c1510cu, queue, 1u);
        callVoid(0x03c1530cu, queue, token);
    }
}

u8* initCompactRecordB_03c2da00(u8* self) { return initCompactRecord(self); }

void destroyAudioVoicePool_03c2ef7c(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        writeU32(self + 0x174u, 0x103dd9d8u);
        writeU32(self + 0x180u, 0x103dda28u);
        callVoid(0x03c2ef04u, self);
        callVoid(0x0420cd64u, self + 0x4a4u, 0x10u, 0x4ccu, 0x03c44410u, 0u, 0u);
        callVoid(0x04217fd4u, self, 2u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u8* createAudioSubSystem_03c3ae74(u8* self, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x61f0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03c36934u, self);
    writeU32(self + 0x2a0u, arg);
    writeU32(self + 0x298u, 0x103ddc48u);
    callVoid(0x0420cbd8u, self + 0x2a4u, 8u, 0x10u, 0x03c4475cu);
    writeU32(self + 0x330u, 0u);
    writeU32(self + 0x334u, 0u);
    *(self + 0x326u) = 0u;
    callVoid(0x03c3ad10u, self + 0x338u);
    return self;
}

void initQuadColorParams_03c759e4(u8* self) {
    callVoid(0x03c75928u, self, self + 0x78u, guestPtr(0x103e1e88u), guestPtr(0x103e1e70u));
    callVoid(0x03c75928u, self, self + 0x88u, guestPtr(0x103e1eb0u), guestPtr(0x103e1ed8u));
    callVoid(0x03c75928u, self, self + 0x7cu, guestPtr(0x103e1e9cu), guestPtr(0x103e1e7cu));
    callVoid(0x03c75928u, self, self + 0x8cu, guestPtr(0x103e1ec4u), guestPtr(0x103e1f7cu));
}

void resetSevenTimers_03cb00fc(u8* self) {
    writeU32(self + 0x30u, 0u);
    callVoid(0x04211a94u, self + 0x3cu, 3u);
    callVoid(0x04211a94u, self + 0x48u, 3u);
    callVoid(0x04211a94u, self + 0x54u, 3u);
    callVoid(0x04211a94u, self + 0x60u, 3u);
    callVoid(0x04211a94u, self + 0x6cu, 3u);
    callVoid(0x04211a94u, self + 0x78u, 3u);
    callVoid(0x04211a94u, self + 0x84u, 3u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x34u, 0u);
}

u32 readAndDispatchFrame_03c15fa8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x200>> scratch;
    u8* rawBuf = scratch.ptr()->data();
#if BOTW_GUEST_LAYOUT
    const u32 guestAddr = botw::host_to_guest(rawBuf);
    u8* alignedBuf = rawBuf + ((0x100u - (guestAddr & 0xffu)) & 0xffu);
#else
    u8* alignedBuf = rawBuf;
#endif
    writeU32(self + 0x398u, static_cast<u32>(*(self + 0x62bu)));
    const s32 readBytes = static_cast<s32>(callU32(0x03c15db8u, self + 0x314u, alignedBuf, 0x100u));
    if (readBytes == 0x100) {
        callVoid(0x03c15f54u, self + 0x2d0u, alignedBuf);
        callVoid(0x03c14a28u, self, self + 0x2d0u);
        return 1u;
    }
    return 0u;
}

void applyTrackEventParams_03c1b440(u32 unused, u8* target, const u8* event) {
    (void)unused;
    const f32 norm = ppcU32BiasToF32(*(event + 0x0au), 0x103dab78u) / readGuestF32(0x103dab80u);
    callVoid(0x03c385dcu, target, norm);
    callVoid(0x03c386d0u, target, readU32(event + 0x0cu));
    callVoid(0x03c3875cu, target, readU32(event + 0x10u));
    callVoid(0x03c38874u, target, *(event + 0x0bu));
}

void postAudioCmd0f_03c39c00(u8* self, u32 busId, u32 channelMask, u32 fadeFrames, u8 loopFlag,
                             u8 muteFlag, u32 extraA, u32 extraB) {
    u8* queue = callPtr(0x03c14d70u);
    u8* cmd = callPtr(0x03c14f18u, queue, 0x2cu);
    if (cmd != nullptr) {
        writeU32(cmd + 0x18u, channelMask);
        *(cmd + 0x21u) = muteFlag;
        writePtr(cmd + 0x10u, self + 0x2a8u);
        writeU32(cmd + 0x14u, busId);
        writeU32(cmd + 0x1cu, fadeFrames);
        writeU32(cmd + 0x24u, extraA);
        writeU32(cmd + 0x28u, extraB);
        writeU32(cmd + 0x04u, 0x0fu);
        *(cmd + 0x20u) = loopFlag;
        callVoid(0x03c15034u, queue);
    }
}

void updateChannelState_03c44b80(u8* self) {
    u8* state = readPtr(self + 0x38u);
    if (callU32(0x03c3c988u, state) == 0u) {
        if (*(state + 0x2fu) == 0u) {
            callVoid(0x03c3c920u, state);
            return;
        }
        callVoid(0x03c0e828u, guestPtr(0x103dc030u), 0x143u, guestPtr(0x103dc048u));
        callVoid(0x03c3d4acu, readPtr(self + 0x38u));
    } else {
        callVoid(0x03c3d4acu, readPtr(self + 0x38u));
    }
}

void recordDisplayListDraw_03c51d0c(u32 unused, u8* drawState) {
    (void)unused;
    writeU32(drawState + 0x3cu, 0u);
    if (readU32(drawState + 0x34u) != 0u) {
        callVoid(kGx2BeginDisplayListExAddr, readU32(drawState + 0x34u), readU32(drawState + 0x38u),
                 1u);
    }
    const u32 vertexShader = readU32(drawState + 0x00u);
    const u32 pixelShader = readU32(drawState + 0x04u);
    callVoid(kGx2SetFetchShaderAddr, drawState + 0x08u);
    callVoid(kGx2SetVertexShaderAddr, vertexShader);
    callVoid(kGx2SetPixelShaderAddr, pixelShader);
    if (readU32(drawState + 0x34u) != 0u) {
        writeU32(drawState + 0x3cu, callU32(kGx2EndDisplayListAddr, readU32(drawState + 0x34u)));
    }
}

void shutdownRenderContext_03c52f0c(u8* self) {
    if (*(self + 0x2ecu) != 0u) {
        *(self + 0x2ecu) = 0u;
        callVoid(0x03c540f4u, readU32(self + 0x254u));
        writeU32(self + 0x254u, 0u);
        callVoid(0x03c540f4u, readU32(self + 0x258u));
        writeU32(self + 0x258u, 0u);
        u8* freed = callPtr(0x03c51d9cu, self + 0x25cu);
        callVoid(0x03c540f4u, freed);
        if (readU32(self + 0x00u) != 0u) {
            callVoid(0x03c540f4u, readU32(self + 0x00u));
        }
        writeU32(self + 0x00u, 0u);
        writeU32(self + 0x04u, 0u);
        callVoid(0x04218454u, self + 0x08u);
        callVoid(0x03c540f4u, readU32(self + 0x24cu));
    }
}

u32 validateBlockHeader_03c6ece4(const u8* hdr) {
    if (readU32(hdr + 0x00u) != 0x424c4b7bu) {
        callVoid(kCosWarnAddr, 1u, guestPtr(0x103e13b0u));
        return 0u;
    }
    if (readS32(hdr + 0x08u) == 1) {
        return 1u;
    }
    callVoid(kCosWarnAddr, 1u, guestPtr(0x103e13d4u));
    return 0u;
}

void resetShaderSlot8A_03cc0a14(u8* self) {
    callVoid(0x03ca7d98u, self);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x94u, 0xffffffffu);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x90u, 0xffffffffu);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x80u, 0xffffffffu);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0x78u, 0xffffffffu);
    writeU32(self + 0x50u, 0x10u);
    writeU32(self + 0x88u, 0xffffffffu);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x4cu, 8u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x84u, 0xffffffffu);
    writeU32(self + 0x7cu, 0xffffffffu);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x8cu, 0xffffffffu);
}

void resetShaderSlot8B_03cc279c(u8* self) {
    callVoid(0x03ca7d98u, self);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x94u, 0xffffffffu);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x90u, 0xffffffffu);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x80u, 0xffffffffu);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0x78u, 0xffffffffu);
    writeU32(self + 0x50u, 0x10u);
    writeU32(self + 0x88u, 0xffffffffu);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x4cu, 8u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x84u, 0xffffffffu);
    writeU32(self + 0x7cu, 0xffffffffu);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x8cu, 0xffffffffu);
}

void scaleWidePair_03cd8544(u8* hiA, u8* loA, u8* hiB, u8* loB, s32 expShift) {
    botw::GuestLocal<std::array<u8, 4>> localLo;
    const u32 hi0 = callU32(0x03ccc3fcu, 0x40000000u, expShift, localLo.ptr()->data());
    callVoid(0x03ccc484u, readU32(hiA), readU32(loA), hi0, readU32(localLo.ptr()->data()), hiA,
             loA);
    const u32 hi1 = callU32(0x03ccc3fcu, 0x40000000u, 2 - expShift, localLo.ptr()->data());
    callVoid(0x03ccc484u, readU32(hiB), readU32(loB), hi1, readU32(localLo.ptr()->data()), hiB,
             loB);
}

} // namespace uking

BOTW_EXPORT(0x0249e254, &uking::getActorActionParam_0249e254);
BOTW_EXPORT(0x024a00e8, &uking::calcActorScaledRateB_024a00e8);
BOTW_EXPORT(0x02603388, &uking::triggerTimerAction_02603388);
BOTW_EXPORT(0x029f9550, &uking::setEntryNameAndFlags_029f9550);
BOTW_EXPORT(0x029f9800, &uking::destroyEntryArrays_029f9800);
BOTW_EXPORT(0x02ae119c, &uking::calcScaledStatA_02ae119c);
BOTW_EXPORT(0x02ae1228, &uking::calcScaledStatB_02ae1228);
BOTW_EXPORT(0x02ae146c, &uking::calcScaledStatC_02ae146c);
BOTW_EXPORT(0x02ae14f8, &uking::calcScaledStatD_02ae14f8);
BOTW_EXPORT(0x02ae4910, &uking::calcScaledStatE_02ae4910);
BOTW_EXPORT(0x02af4190, &uking::initSegmentRecord_02af4190);
BOTW_EXPORT(0x03b1e2c4, &uking::computeFrustumMetrics_03b1e2c4);
BOTW_EXPORT(0x03acb7a8, &uking::moveNodeToPrimaryList_03acb7a8);
BOTW_EXPORT(0x03af8ecc, &uking::initRenderPreset_03af8ecc);
BOTW_EXPORT(0x03b4f974, &uking::syncDrawParams_03b4f974);
BOTW_EXPORT(0x03ac5978, &uking::updateCoreFlag_03ac5978);
BOTW_EXPORT(0x03acb894, &uking::moveNodeToSecondaryList_03acb894);
BOTW_EXPORT(0x03aebd48, &uking::startFadeEffect_03aebd48);
BOTW_EXPORT(0x03b681d0, &uking::findChannelPair_03b681d0);
BOTW_EXPORT(0x03b861b0, &uking::getELinkDelay_03b861b0);
BOTW_EXPORT(0x03b86248, &uking::getELinkScale_03b86248);
BOTW_EXPORT(0x03b9032c, &uking::getSLinkStopFrame_03b9032c);
BOTW_EXPORT(0x03b903c4, &uking::getSLinkFadeInTime_03b903c4);
BOTW_EXPORT(0x03b9045c, &uking::getSLinkDelay_03b9045c);
BOTW_EXPORT(0x03be3cfc, &uking::createAudioSink_03be3cfc);
BOTW_EXPORT(0x03bbdbbc, &uking::unlinkAudioNode_03bbdbbc);
BOTW_EXPORT(0x03be6374, &uking::initAudioEngine_03be6374);
BOTW_EXPORT(0x03be9418, &uking::initCompactRecordA_03be9418);
BOTW_EXPORT(0x03b9afcc, &uking::setParamInt_03b9afcc);
BOTW_EXPORT(0x03bb2654, &uking::initDefaultAssetNames_03bb2654);
BOTW_EXPORT(0x03bd0b48, &uking::bindResourceByName_03bd0b48);
BOTW_EXPORT(0x03be7830, &uking::resetAudioMetrics_03be7830);
BOTW_EXPORT(0x03bf6940, &uking::updateTexSamplerState_03bf6940);
BOTW_EXPORT(0x03c2c35c, &uking::packPacketDesc_03c2c35c);
BOTW_EXPORT(0x03c2c6cc, &uking::enqueuePacket_03c2c6cc);
BOTW_EXPORT(0x03c9c42c, &uking::resetShaderSlot16_03c9c42c);
BOTW_EXPORT(0x03c010e4, &uking::allocTexRingBuffer_03c010e4);
BOTW_EXPORT(0x03c16b0c, &uking::createAudioStream_03c16b0c);
BOTW_EXPORT(0x03c1c70c, &uking::createAlarmPair_03c1c70c);
BOTW_EXPORT(0x03c23e40, &uking::setupAxCallbackAndProfile_03c23e40);
BOTW_EXPORT(0x03c24284, &uking::calcAudioHeapSize_03c24284);
BOTW_EXPORT(0x03c24a60, &uking::postAudioCmd4d_03c24a60);
BOTW_EXPORT(0x03c2da00, &uking::initCompactRecordB_03c2da00);
BOTW_EXPORT(0x03c2ef7c, &uking::destroyAudioVoicePool_03c2ef7c);
BOTW_EXPORT(0x03c3ae74, &uking::createAudioSubSystem_03c3ae74);
BOTW_EXPORT(0x03c759e4, &uking::initQuadColorParams_03c759e4);
BOTW_EXPORT(0x03cb00fc, &uking::resetSevenTimers_03cb00fc);
BOTW_EXPORT(0x03c15fa8, &uking::readAndDispatchFrame_03c15fa8);
BOTW_EXPORT(0x03c1b440, &uking::applyTrackEventParams_03c1b440);
BOTW_EXPORT(0x03c39c00, &uking::postAudioCmd0f_03c39c00);
BOTW_EXPORT(0x03c44b80, &uking::updateChannelState_03c44b80);
BOTW_EXPORT(0x03c51d0c, &uking::recordDisplayListDraw_03c51d0c);
BOTW_EXPORT(0x03c52f0c, &uking::shutdownRenderContext_03c52f0c);
BOTW_EXPORT(0x03c6ece4, &uking::validateBlockHeader_03c6ece4);
BOTW_EXPORT(0x03cc0a14, &uking::resetShaderSlot8A_03cc0a14);
BOTW_EXPORT(0x03cc279c, &uking::resetShaderSlot8B_03cc279c);
BOTW_EXPORT(0x03cd8544, &uking::scaleWidePair_03cd8544);
