#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#include "hkClass.h"

namespace {

template <typename T> [[maybe_unused]] inline T readBe(const u8* base, u32 offset = 0u) {
    return static_cast<T>(*reinterpret_cast<const botw::be<T>*>(base + offset));
}

template <> [[maybe_unused]] inline u8 readBe<u8>(const u8* base, u32 offset) {
    return *(base + offset);
}

template <typename T> [[maybe_unused]] inline void writeBe(u8* base, u32 offset, T value) {
    *reinterpret_cast<botw::be<T>*>(base + offset) = value;
}

template <> [[maybe_unused]] inline void writeBe<u8>(u8* base, u32 offset, u8 value) {
    *(base + offset) = value;
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* toHostPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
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

[[maybe_unused]] inline f64 int32XorBiasToF64(u32 val, u32 biasDoubleAddr) {
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(val ^ 0x80000000u));
    return d - readGuestF64(biasDoubleAddr);
}

[[maybe_unused]] inline f64 uint32BiasToF64(u32 val, u32 biasDoubleAddr) {
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(val));
    return d - readGuestF64(biasDoubleAddr);
}

[[maybe_unused]] inline s32 truncF32ToS32(f32 val) {
    if (!(val >= -2147483648.0f)) {
        return INT32_MIN;
    }
    if (val >= 2147483648.0f) {
        return INT32_MAX;
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeBe<u64>(dst, 0u, readBe<u64>(src, 0u));
    writeBe<u32>(dst, 8u, readBe<u32>(src, 8u));
}

[[maybe_unused]] inline void transformVec3Mtx(u8* outVec, const u8* mtx, f32 px, f32 py, f32 pz,
                                              f32 tx, f32 ty, f32 tz) {
    const f32 x = std::fmaf(readBe<f32>(mtx, 0x08u), pz,
                            std::fmaf(readBe<f32>(mtx, 0x00u), px, readBe<f32>(mtx, 0x04u) * py)) +
                  tx;
    const f32 y = std::fmaf(readBe<f32>(mtx, 0x18u), pz,
                            std::fmaf(readBe<f32>(mtx, 0x10u), px, readBe<f32>(mtx, 0x14u) * py)) +
                  ty;
    const f32 z = std::fmaf(readBe<f32>(mtx, 0x28u), pz,
                            std::fmaf(readBe<f32>(mtx, 0x20u), px, readBe<f32>(mtx, 0x24u) * py)) +
                  tz;
    writeBe<f32>(outVec, 0u, x);
    writeBe<f32>(outVec, 4u, y);
    writeBe<f32>(outVec, 8u, z);
}

[[maybe_unused]] inline void crc64StepWord(u32& hi, u32& lo, u32 word) {
    constexpr u32 kTableBase = 0x103fcd88u;
    for (u32 shift = 24u;; shift -= 8u) {
        const u32 idx = ((lo ^ (word >> shift)) & 0xffu) * 8u;
        const u32 nextLo = readGuestU32(kTableBase + 4u + idx) ^ ((hi << 24) | (lo >> 8));
        const u32 nextHi = readGuestU32(kTableBase + idx) ^ (hi >> 8);
        lo = nextLo;
        hi = nextHi;
        if (shift == 0u) {
            break;
        }
    }
}

[[maybe_unused]] inline void evalSinCosTable(f32 angle, f32& outSin, f32& outCos) {
    const f64 scaled =
        static_cast<f64>(angle) * readGuestF64(0x103d3248u) + readGuestF64(0x103d3250u);
    const u32 lowWord = static_cast<u32>(std::bit_cast<u64>(scaled));
    const u32 tblOff = (lowWord >> 20) & 0xff0u;
    const f32 frac = static_cast<f32>(uint32BiasToF64(lowWord & 0xffffffu, 0x103d3258u)) *
                     readGuestF32(0x103d3260u);
    const u32 tblAddr = 0x103d2140u + tblOff;
    outSin = std::fmaf(readGuestF32(tblAddr + 8u), frac, readGuestF32(tblAddr + 0u));
    outCos = std::fmaf(readGuestF32(tblAddr + 12u), frac, readGuestF32(tblAddr + 4u));
}

[[maybe_unused]] inline u32 convertFloatToHalf(f32 value) {
    return callU32(0x03c21e80u, static_cast<f64>(value));
}

[[maybe_unused]] inline u32 writeHalfField(u32 halfBits, u8* dst) {
    return callU32(0x03c225d0u, halfBits, dst);
}

[[maybe_unused]] inline void initHkMemberFlags(u32 addr, u8 f0, u8 f1, u8 f2, u8 f16, u8 f17,
                                               u8 f18) {
    writeGuestU8(addr + 0u, f0);
    writeGuestU8(addr + 1u, f1);
    writeGuestU8(addr + 2u, f2);
    writeGuestU8(addr + 16u, f16);
    writeGuestU8(addr + 17u, f17);
    writeGuestU8(addr + 18u, f18);
}

[[maybe_unused]] inline void copyShadowVecWithOffsets(u8* texObj, u32 fieldOff, u32 addOff,
                                                      u8* workPtr, u8* heap) {
    const u32 count = readBe<u32>(texObj, fieldOff);
    if (count == 0u) {
        return;
    }
    const u32 align = readBe<u32>(texObj, 0x1ccu);
    u8* const allocObj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    if (allocObj == nullptr) {
        callVoid(0x03a4db98u, 0u, count, heap, align, 0u);
        callVoid(0x03a4d844u, workPtr, 0u, 0u);
    } else {
        callVoid(0x03a4d9f4u, allocObj);
        writeBe<u32>(allocObj, 0x18u, 0x10362b60u);
        callVoid(0x03a4db98u, allocObj, count, heap, align, 0u);
        callVoid(0x03a4d844u, workPtr, allocObj, 0u);
    }
    writeBe<u32>(texObj, addOff + 0u, readBe<u32>(workPtr, 0u));
    writeBe<u32>(texObj, addOff + 8u, readBe<u32>(workPtr, 8u));
    writeBe<u32>(texObj, addOff + 4u, readBe<u32>(workPtr, 4u));
}

[[maybe_unused]] inline void appendTexCoordSlice(u8* texObj, u8* workPtr, u32 countOff,
                                                 u32 outOff) {
    const u32 sliceSize = readBe<u32>(texObj, countOff);
    if (sliceSize == 0u) {
        return;
    }
    callVoid(0x03a4d6fcu, workPtr, readBe<u32>(texObj, 0x1ccu));
    const u32 curOffset = readBe<u32>(workPtr, 4u);
    writeBe<u32>(texObj, outOff + 4u, curOffset);
    writeBe<u32>(texObj, outOff + 8u, readBe<u32>(workPtr, 8u));
    writeBe<u32>(workPtr, 4u, curOffset + sliceSize);
    writeBe<u32>(texObj, outOff + 0u, readBe<u32>(workPtr, 0u));
}

} // namespace

namespace gsys {

void initHkTypeInfo_0432b780() {
    const u32 v0c = readGuestU32(0x1045480cu);
    const u32 v10 = readGuestU32(0x10454810u);
    const u32 v14 = readGuestU32(0x10454814u);
    const u32 v18 = readGuestU32(0x10454818u);
    const u32 v1c = readGuestU32(0x1045481cu);
    const u32 v20 = readGuestU32(0x10454820u);

    writeGuestU32(0x105d9974u, v0c);
    writeGuestU32(0x105d9978u, v10);
    writeGuestU32(0x105d997cu, v14);
    writeGuestU32(0x105d9980u, v18);
    writeGuestU32(0x105d9984u, v0c);
    writeGuestU32(0x105d9988u, v10);
    writeGuestU32(0x105d998cu, v14);
    writeGuestU32(0x105d9990u, v18);
    writeGuestU32(0x105d9994u, v1c);
    writeGuestU32(0x105d9998u, v10);
    writeGuestU32(0x105d999cu, v20);
    writeGuestU32(0x105d99a0u, v18);
    writeGuestU32(0x105d99a4u, v20);
    writeGuestU32(0x105d99a8u, v10);
    writeGuestU32(0x105d99acu, v20);
    writeGuestU32(0x105d99b0u, v10);
    writeGuestU32(0x105d99b4u, v20);
    writeGuestU32(0x105d99b8u, v10);
    writeGuestU32(0x105d99bcu, v20);
    writeGuestU32(0x105d99c0u, v10);

    writeGuestU8(0x105d99c4u, 4u);
    writeGuestU8(0x105d99c5u, 4u);
    writeGuestU8(0x105d99c6u, 1u);

    initHkMemberFlags(0x10484fa4u, 1u, 1u, 0u, 0u, 0u, 0u);
    initHkMemberFlags(0x10484fb8u, 1u, 1u, 0u, 1u, 0u, 0u);
    initHkMemberFlags(0x10484fccu, 1u, 1u, 0u, 0u, 0u, 0u);
    initHkMemberFlags(0x10484fe0u, 1u, 1u, 0u, 0u, 0u, 0u);
    initHkMemberFlags(0x10484ff4u, 1u, 1u, 0u, 0u, 0u, 0u);
    initHkMemberFlags(0x10485008u, 1u, 1u, 0u, 0u, 0u, 0u);
    initHkMemberFlags(0x1048501cu, 1u, 1u, 0u, 1u, 0u, 0u);

    hk::registerHkClass(0x105d992cu, 0x10454824u, 0x105d7da0u, 0x60u, 0u, 0u, 0u, 0u, 0x10454aa4u,
                        8u, 0x104548e4u, 0u, 0u, 0u);
    const u32 classObj = callU32(0x0420ce94u, 0x10455754u);
    writeGuestU32(0x105d995cu, 0x10454824u);
    writeGuestU32(0x105d9960u, 0x10454834u);
    writeGuestU32(0x105d9964u, 0x0432b6a8u);
    writeGuestU32(0x105d9968u, 0x0432b76cu);
    writeGuestU32(0x105d996cu, classObj);
    writeGuestU32(0x105d9970u, 0x60u);
}

void uploadBeamShaderUniforms_03b39bb8(const u8* beamMgr, u32 slotIdx) {
    if (readBe<u8>(beamMgr, 0x324u) == 0u) {
        return;
    }

    u32 elemAddr = readBe<u32>(beamMgr, 0x08u);
    if (slotIdx < readBe<u32>(beamMgr, 0x04u)) {
        elemAddr += slotIdx * 0x554u;
    }
    const u8* const elem = toHostPtr(elemAddr);
    callVoid(0x03a83cbcu, elem, 0u);

    const u32 shaderObj = readBe<u32>(elem, 0x04u);
    callVoid(0x03a83f6cu, elem, shaderObj, 0u, toHostPtr(elemAddr + 0xccu), 0u, 4u);
    callVoid(0x03a83f6cu, elem, shaderObj, 1u, toHostPtr(elemAddr + 0x2cu), 0u, 3u);
    callVoid(0x03a83f6cu, elem, shaderObj, 2u, toHostPtr(elemAddr + 0x5cu), 0u, 3u);
    callVoid(0x03a83f6cu, elem, shaderObj, 3u, toHostPtr(elemAddr + 0x8cu), 0u, 4u);

    botw::GuestLocal<std::array<u8, 72>> localBuf{};
    u8* const buf = localBuf.ptr()->data();

    writeBe<u32>(buf, 0u, readBe<u32>(elem, 0x220u));
    callVoid(0x03a83f6cu, elem, shaderObj, 4u, buf + 0u, 0u, 1u);

    writeBe<f32>(buf, 4u, readBe<f32>(elem, 0x224u) - readBe<f32>(elem, 0x220u));
    callVoid(0x03a83f6cu, elem, shaderObj, 5u, buf + 4u, 0u, 1u);

    writeBe<u32>(buf, 8u, readBe<u32>(elem, 0x22cu));
    callVoid(0x03a83f6cu, elem, shaderObj, 6u, buf + 8u, 0u, 1u);

    writeBe<u32>(buf, 12u, readBe<u32>(beamMgr, 0x344u));
    callVoid(0x03a83f6cu, elem, shaderObj, 7u, buf + 12u, 0u, 1u);

    writeBe<f32>(buf, 16u, -readBe<f32>(beamMgr, 0x34cu));
    callVoid(0x03a83f6cu, elem, shaderObj, 8u, buf + 16u, 0u, 1u);

    writeBe<u32>(buf, 20u, readBe<u32>(elem, 0x10cu));
    callVoid(0x03a83f6cu, elem, shaderObj, 9u, buf + 20u, 0u, 1u);

    writeBe<u32>(buf, 24u, readBe<u32>(elem, 0x110u));
    callVoid(0x03a83f6cu, elem, shaderObj, 10u, buf + 24u, 0u, 1u);

    writeBe<u32>(buf, 28u, readBe<u32>(elem, 0x114u));
    callVoid(0x03a83f6cu, elem, shaderObj, 0x0bu, buf + 28u, 0u, 1u);

    writeBe<u32>(buf, 32u, readBe<u32>(elem, 0x118u));
    callVoid(0x03a83f6cu, elem, shaderObj, 0x0cu, buf + 32u, 0u, 1u);

    writeBe<u32>(buf, 36u, readBe<u32>(elem, 0x11cu));
    callVoid(0x03a83f6cu, elem, shaderObj, 0x0fu, buf + 36u, 0u, 1u);

    writeBe<u32>(buf, 40u, readBe<u32>(elem, 0x120u));
    callVoid(0x03a83f6cu, elem, shaderObj, 0x0du, buf + 40u, 0u, 1u);

    writeBe<u32>(buf, 44u, readBe<u32>(elem, 0x124u));
    callVoid(0x03a83f6cu, elem, shaderObj, 0x0eu, buf + 44u, 0u, 1u);

    const u32 v14 = readBe<u32>(elem, 0x14u);
    const u32 vOffset = readBe<u32>(elem, 0x0cu) * static_cast<u32>(readBe<u8>(elem, 0x21u)) *
                            static_cast<u32>(readBe<u16>(elem, 0x24u)) +
                        readBe<u32>(elem, 0x18u);
    const u32 v1c = readBe<u32>(elem, 0x1cu);
    writeBe<u32>(buf, 48u, v14);
    writeBe<u32>(buf, 52u, vOffset);
    writeBe<u32>(buf, 56u, v1c);
    writeBe<u32>(buf, 60u, v14);
    writeBe<u32>(buf, 64u, vOffset);
    writeBe<u32>(buf, 68u, v1c);
    callVoid(0x03a4d724u, buf + 48u, readBe<u32>(elem, 0x08u));
}

void setupShadowPassRenderState_03ab911c(u8* shadowSys, u8* drawCtx, u8* passObj, u8* uniformVec) {
    callVoid(0x030c078cu, passObj + 0x180u);
    callVoid(0x030c44ccu, passObj + 0x480u, drawCtx, passObj + 0x180u);
    callVoid(0x030c0a80u, shadowSys + 0x354u, drawCtx);

    const u32 tableMgr = readGuestU32(0x1047ed58u);
    u32 targetAddr = 0u;
    if (0x8au < readGuestU32(tableMgr + 0x14u)) {
        targetAddr = readGuestU32(readGuestU32(tableMgr + 0x1cu) + 0x228u);
    }
    callVoid(0x03a7ad10u, toHostPtr(targetAddr), drawCtx, 1u);

    const u32 regSlotPtr = readGuestU32(targetAddr + 0x34u);
    if (static_cast<s32>(readGuestU32(regSlotPtr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(regSlotPtr), drawCtx, 4u, uniformVec);
    }

    callVoid(0x03a84740u, toHostPtr(readGuestU32(0x1047ec50u) + 0x4fcu), drawCtx);

    const u32 gpuState = readGuestU32(0x1047ebc0u);
    const u32 count = readGuestU32(gpuState + 0x1d8u);
    if (count != 0u) {
        callVoid(0x040045f0u, readGuestU32(gpuState + 0x1c8u), count,
                 readGuestU32(gpuState + 0x1c4u),
                 readGuestU32(gpuState + 0x1ccu) + readGuestU32(gpuState + 0x1d0u), 0u, 1u, 0u);
    }
    callVoid(0x03a775ecu, readBe<u32>(passObj, 0x19cu), drawCtx);
}

u32 dispatchParticleComputePass_03b592f8(const u8* sysPtrs, u8* emitterObj, u8* shaderObj,
                                         s32 passId, s32 activeFlag, u32 extraArg) {
    if (static_cast<s32>(readBe<u32>(emitterObj, 0x30u)) == passId ||
        readBe<f32>(emitterObj, 0x4cu) == readGuestF32(0x103a5534u) || activeFlag == 0) {
        return 0u;
    }

    callVoid(0x040047b8u, 0u, 0u, 3u);
    callVoid(0x04004880u, 0u, 1u);
    callVoid(0x040048b8u, 1u);
    callVoid(0x03b64f24u, shaderObj);
    callVoid(0x03b646d8u, shaderObj, 2u,
             emitterObj + 0x110u + readBe<u32>(emitterObj, 0x2cu) * 0xcu);
    const u32 resAddr = readBe<u32>(emitterObj, 0x188u);
    callVoid(0x03b646d8u, shaderObj, 1u, toHostPtr(resAddr + 8u));
    if (readGuestU32(resAddr + 0x24u) != 0u) {
        callVoid(0x03b646d8u, shaderObj, 3u, toHostPtr(resAddr + 0x18u));
    }

    const u32 shaderKey0 = readBe<u32>(shaderObj, 0x63cu);
    const u32 shaderKey1 = readBe<u32>(shaderObj, 0x640u);
    u8* const mgr = callPtr(0x03b6ac74u);
    if (callU32(readGuestU32(readBe<u32>(mgr, 0x08u) + 0x14u), mgr, shaderKey0, shaderKey1, 5u) !=
        0u) {
        callVoid(0x03b683f8u, sysPtrs + 0x24u, shaderKey0, shaderKey1, 5u);
    }

    botw::GuestLocal<std::array<u8, 16>> taskArgs{};
    u8* const taskPtr = taskArgs.ptr()->data();
    writeBe<u8>(taskPtr, 0x0cu, 1u);
    writeBe<u32>(taskPtr, 0x04u, 0u);
    writeBe<u32>(taskPtr, 0x00u, toGuestAddr(emitterObj));
    writeBe<u32>(taskPtr, 0x08u, extraArg);

    const u32 coreArrBase = readBe<u32>(sysPtrs, 0x00u);
    const u32 coreId0 = callU32(0x04005070u);
    u8* const slot0 = toHostPtr(coreArrBase + coreId0 * 4u);
    writeBe<u32>(slot0, 0x128cu, toGuestAddr(shaderObj));
    writeBe<u32>(slot0, 0x1298u, 6u);
    callVoid(0x03b56370u, taskPtr);

    const u32 coreId1 = callU32(0x04005070u);
    u8* const slot1 = toHostPtr(coreArrBase + coreId1 * 4u);
    writeBe<u32>(slot1, 0x1298u, 6u);
    writeBe<u32>(slot1, 0x128cu, 0u);

    const u32 count = readBe<u32>(emitterObj, 0x20u);
    callVoid(0x03b6880cu, 8u, count * 0x30u, 0u, 0x30u, readBe<u32>(emitterObj, 0x144u));
    callVoid(0x03b6880cu, 9u, count * 0xb0u, 0u, 0xb0u, readBe<u32>(emitterObj, 0x158u));

    const u32 flipIdx = 1u - readBe<u32>(emitterObj, 0x378u);
    writeBe<u32>(emitterObj, 0x378u, flipIdx);
    callVoid(0x03b65564u, emitterObj + 0x2c0u, readBe<u32>(shaderObj, 0x4dcu));
    callVoid(0x03b65564u, emitterObj + 0x31cu, readBe<u32>(shaderObj, 0x4e0u), flipIdx);
    callVoid(0x03b655ccu, emitterObj + 0x2c0u, 0u, flipIdx);
    callVoid(0x03b655ccu, emitterObj + 0x31cu, 1u, flipIdx);
    callVoid(0x03b5f3fcu, 1u, 1u, count);
    callVoid(0x03b65650u, emitterObj + 0x2c0u, 0u);
    callVoid(0x03b65650u, emitterObj + 0x31cu, 1u);
    callVoid(0x040048b8u, 0u);

    const u8 blendMode = readGuestU8(readGuestU32(readBe<u32>(emitterObj, 0x74u) + 0x0cu) + 6u);
    callVoid(0x04004880u, 1u, static_cast<u32>(blendMode));
    writeBe<u32>(emitterObj, 0x30u, static_cast<u32>(passId));
    return 1u;
}

u32 readSystemNetworkConfig_03c706a8(u8* outBuf) {
    botw::GuestLocal<std::array<u8, 192>> alignedStorage{};
    const u32 rawAddr = toGuestAddr(alignedStorage.ptr()->data());
    u8* const configBuf = toHostPtr((rawAddr + 0x3fu) & ~0x3fu);

    const s32 handle = static_cast<s32>(callU32(0x04004f58u));
    if (handle < 0) {
        callVoid(0x04004e48u, 1u, 0x103e1630u, 0x103e1660u, 0x83u, static_cast<u32>(handle));
        callVoid(0x04004f48u, static_cast<u32>(handle));
        return 0u;
    }

    const s32 rc = static_cast<s32>(callU32(0x04004f50u, static_cast<u32>(handle), configBuf));
    if (rc == 0) {
        callVoid(0x04004f48u, static_cast<u32>(handle));
        callVoid(0x04005298u, outBuf, configBuf, 0x46u);
        return 1u;
    }

    callVoid(0x04004e48u, 1u, 0x103e15f4u, 0x103e1660u, 0x8cu, static_cast<u32>(rc));
    callVoid(0x04004f48u, static_cast<u32>(handle));
    return 0xffffffffu;
}

u64 getAudioTrackPosition64_03cbbb80(const u8* player, u32 trackIdx, u8* queryCtx, u8* outActive) {
    if (outActive == nullptr) {
        return 0ull;
    }

    botw::GuestLocal<std::array<u8, 8>> posBuf{};
    u8* const posPtr = posBuf.ptr()->data();
    writeBe<u64>(posPtr, 0u, 0ull);

    const u32 queryRes = callU32(0x03cbcf38u, player + 0x48u, posPtr);
    if ((queryRes & 1u) == 0u) {
        writeBe<u8>(outActive, 0u, 1u);
    }

    if (callU32(0x03c9369cu, trackIdx, 0u, readBe<u32>(player, 0xa4u)) == 0u) {
        const u32 trackAddr = readGuestU32(readBe<u32>(player, 0xa0u) + trackIdx * 4u);
        const u64 basePos =
            readBe<u64>(posPtr, 0u) + static_cast<u64>(readGuestU32(trackAddr + 0x3cu));
        writeBe<u64>(posPtr, 0u, basePos);
        const u32 extra = callU32(0x03cbe480u, toHostPtr(trackAddr), queryCtx);
        return basePos + static_cast<u64>(extra);
    }

    return readBe<u64>(posPtr, 0u);
}

u32 finalizeDynamicVertexBuffer_03a74b3c(u8* bufObj, u8* heap) {
    botw::GuestLocal<std::array<u8, 0x24>> stackWork{};
    u8* const base = stackWork.ptr()->data();
    u8* const finalBuf = base + 0x00u;
    u8* const tmpBuf = base + 0x0cu;
    u8* const passBuf = base + 0x18u;

    writeBe<u32>(finalBuf, 0u, 0u);
    writeBe<u32>(finalBuf, 4u, 0u);
    writeBe<u32>(finalBuf, 8u, 0u);

    u32 result = callU32(0x03a748fcu);
    callVoid(0x03a745e0u, bufObj, result);

    if (readBe<u32>(bufObj, 0x14u) != 0u) {
        callVoid(0x03a74a94u, bufObj);
        const u32 byteSize = readBe<u32>(bufObj, 0x14u);
        if (byteSize != 0u) {
            u8* const allocObj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
            if (allocObj == nullptr) {
                callVoid(0x03a4db98u, 0u, byteSize, heap, 0x20u, 1u);
                callVoid(0x03a4d844u, tmpBuf, 0u, 0u);
            } else {
                callVoid(0x03a4d9f4u, allocObj);
                writeBe<u32>(allocObj, 0x18u, 0x10362440u);
                callVoid(0x03a4db98u, allocObj, byteSize, heap, 0x20u, 1u);
                callVoid(0x03a4d844u, tmpBuf, allocObj, 0u);
            }
            const u32 baseAddr = readBe<u32>(tmpBuf, 0u);
            const u32 offset = readBe<u32>(tmpBuf, 4u);
            writeBe<u32>(finalBuf, 0u, baseAddr);
            writeBe<u32>(finalBuf, 4u, offset);
            writeBe<u32>(finalBuf, 8u, readBe<u32>(tmpBuf, 8u));

            const u32 srcBase = readBe<u32>(bufObj, 0u);
            const u32 srcOff = readBe<u32>(bufObj, 4u);
            writeBe<u32>(tmpBuf, 0u, srcBase);
            writeBe<u32>(tmpBuf, 4u, srcOff);
            writeBe<u32>(tmpBuf, 8u, readBe<u32>(bufObj, 8u));

            callVoid(0x04004fd0u, toHostPtr(baseAddr + offset), toHostPtr(srcBase + srcOff),
                     readBe<u32>(bufObj, 0x14u), 0u);
            callVoid(0x03a4d724u, finalBuf, readBe<u32>(bufObj, 0x14u));
            callVoid(0x03a74a34u, bufObj);
            result = readBe<u32>(bufObj, 0x14u);
        }
    }

    writeBe<u32>(passBuf, 0u, readBe<u32>(finalBuf, 0u));
    writeBe<u32>(passBuf, 8u, readBe<u32>(finalBuf, 8u));
    writeBe<u32>(passBuf, 4u, readBe<u32>(finalBuf, 4u));
    const u32 retObj = callU32(0x03a74610u, bufObj, passBuf, result);
    callVoid(0x03a745e0u, toHostPtr(retObj), result);
    return result;
}

u32 formatAndMeasureWideText_03a35758(u8* textRenderer, const u8* fmtStr, u32 fmtLen, u8* outHasVar,
                                      u32 tagParamA, u32 tagParamB, u32 tagParamC) {
    if (fmtStr == nullptr) {
        if (outHasVar != nullptr) {
            writeBe<u8>(outHasVar, 0u, 0u);
        }
        callVoid(readGuestU32(readGuestU32(0x10549ff8u) + 0x1cu), 0x10549ff4u);
        return callU32(0x03c4bab8u, textRenderer, toHostPtr(readGuestU32(0x10549ff4u)), 0u, 0u);
    }

    botw::GuestLocal<std::array<u8, 0x1020>> workBuf{};
    u8* const base = workBuf.ptr()->data();
    u8* const outLenPtr = base + 0x00u;
    u8* const outModePtr = base + 0x04u;
    u8* const wStrObj = base + 0x08u;
    u8* const wCharBuf = base + 0x14u;

    writeBe<u32>(wStrObj, 0u, toGuestAddr(wCharBuf));
    writeBe<u32>(wStrObj, 8u, 0x800u);
    writeBe<u32>(wStrObj, 4u, 0x10263978u);
    callVoid(0x030b1210u, wStrObj);
    writeBe<u16>(wCharBuf, 0u, readGuestU16(0x10263a02u));
    writeBe<u32>(outModePtr, 0u, 0u);
    writeBe<u32>(outLenPtr, 0u, 0u);
    writeBe<u32>(wStrObj, 4u, 0x1035cca0u);

    const u32 vtblAddr = readBe<u32>(textRenderer, 0x08u);
    const s32 status =
        static_cast<s32>(callU32(readGuestU32(vtblAddr + 0x104u), textRenderer, wStrObj, outLenPtr,
                                 outModePtr, fmtStr, fmtLen, tagParamA, tagParamB, tagParamC));
    if (outHasVar != nullptr) {
        writeBe<u8>(outHasVar, 0u, (status == 1) ? 1u : 0u);
    }

    callVoid(readGuestU32(readBe<u32>(wStrObj, 4u) + 0x1cu), wStrObj);
    const u32 res = callU32(0x03c4bab8u, textRenderer, toHostPtr(readBe<u32>(wStrObj, 0u)), 0u,
                            readBe<u32>(outLenPtr, 0u) & 0xffffu);
    callVoid(readGuestU32(vtblAddr + 0x10cu), textRenderer, 0u);
    return res;
}

void renderBloomStagePass_039b1e08(const u8* renderMgr, u8* drawCtx, u8* sceneObj, u32 unusedParam,
                                   s32 isPreview, u32 passArg) {
    (void)unusedParam;
    const u32 sysCtx = readGuestU32(0x1047e3f0u);
    const u32 stateArr = readGuestU32(sysCtx + 0x14u);

    if (isPreview != 0) {
        const u32 sceneCfg = readBe<u32>(sceneObj, 0x0cu);
        const u32 coreA = callU32(0x04005070u);
        writeGuestU8(stateArr + coreA + 7u, 0u);

        botw::GuestLocal<std::array<u8, 8>> flagsBuf{};
        u8* const flags = flagsBuf.ptr()->data();
        const f32 w = readGuestF32(sceneCfg + 0x140u);
        const f32 h = readGuestF32(sceneCfg + 0x144u);

        writeBe<u32>(flags, 0u, 2u);
        callVoid(0x039bd3e0u, static_cast<f64>(w), static_cast<f64>(h), sceneObj, drawCtx, 0x11u,
                 flags + 0u, toHostPtr(sceneCfg), toHostPtr(sceneCfg + 0xc0u),
                 toHostPtr(sceneCfg + 0x60u), 0xffffffffu);

        writeBe<u32>(flags, 4u, 2u);
        callVoid(0x039bd3e0u, static_cast<f64>(w), static_cast<f64>(h), sceneObj, drawCtx, 0x12u,
                 flags + 4u, toHostPtr(sceneCfg), toHostPtr(sceneCfg + 0xc0u),
                 toHostPtr(sceneCfg + 0x60u), 0xffffffffu);

        const u32 stateArr2 = readGuestU32(readGuestU32(0x1047e3f0u) + 0x14u);
        const u32 coreB = callU32(0x04005070u);
        writeGuestU8(stateArr2 + coreB + 7u, 1u);
        return;
    }

    if (readGuestU8(stateArr + 5u) != 0u && ((readBe<u8>(sceneObj, 0x205u) >> 1) & 1u) != 0u) {
        callVoid(0x039fdcd0u, toHostPtr(sysCtx), drawCtx, readBe<u32>(sceneObj, 0x20cu), 1u);
    }
    const u32 targetMgr = readBe<u32>(renderMgr, 0x1f0u);
    callVoid(0x039bd008u, sceneObj, drawCtx, targetMgr, 0x11u, 2u, passArg, 0u);
    callVoid(0x039bd008u, sceneObj, drawCtx, targetMgr, 0x12u, 2u, passArg, 0u);
}

void bindMaterialShaderSlots_03a2dcd8(u8* matBinder, u8* resMat, u8* renderNode) {
    writeBe<u32>(matBinder, 0x0cu, toGuestAddr(renderNode));

    constexpr std::array<u32, 4> kSlotNames{0x1035c2d4u, 0x1035c2e8u, 0x1035c2f4u, 0x1035c2dcu};
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 sym = callU32(0x03c47588u, resMat, kSlotNames[i]);
        u8* const shaderRes = toHostPtr(readBe<u32>(renderNode, 0x0cu));
        const u32 vtblAddr = readBe<u32>(shaderRes, 0x08u);
        const u32 slotVal = callU32(readGuestU32(vtblAddr + 0x5cu), shaderRes, sym, 1u);
        writeBe<u32>(matBinder, 0x14u + i * 4u, slotVal);
    }

    const u32 modelObj = readGuestU32(readBe<u32>(matBinder, 0x0cu) + 0x4cu);
    const u32 modelSub = readGuestU32(modelObj + 0x14u);
    botw::GuestLocal<std::array<u8, 8>> keyPair{};
    u8* const keyPtr = keyPair.ptr()->data();
    const u32 nodeKey = callU32(0x03a3e7f0u, toHostPtr(modelObj));
    writeBe<u32>(keyPtr, 0u, nodeKey);
    writeBe<u32>(keyPtr, 4u, nodeKey);
    callVoid(0x03a2f224u, toHostPtr(readGuestU32(modelSub + 800u)), keyPtr, matBinder);

    const u32 modelObjAfter = readGuestU32(readBe<u32>(matBinder, 0x0cu) + 0x4cu);
    writeGuestU8(modelObjAfter + 0x9fu, readGuestU8(modelObjAfter + 0x9fu) | 4u);
}

void renderDofStagePass_039b18a8(const u8* renderMgr, u8* drawCtx, u8* sceneObj, u32 unusedParam,
                                 s32 isPreview, u32 passArg) {
    (void)unusedParam;
    callVoid(0x0399c2b0u, sceneObj, 4u);

    if (isPreview == 0) {
        const u32 targetMgr = readBe<u32>(renderMgr, 0x1f0u);
        callVoid(0x039bd008u, sceneObj, drawCtx, targetMgr, 0x14u, 2u, passArg, 0u);
        callVoid(0x039bd008u, sceneObj, drawCtx, targetMgr, 0x15u, 2u, passArg, 0u);
        return;
    }

    const u32 sceneCfg = readBe<u32>(sceneObj, 0x0cu);
    const u32 stateArr = readGuestU32(readGuestU32(0x1047e3f0u) + 0x14u);
    const u32 coreA = callU32(0x04005070u);
    writeGuestU8(stateArr + coreA + 7u, 0u);

    botw::GuestLocal<std::array<u8, 8>> flagsBuf{};
    u8* const flags = flagsBuf.ptr()->data();

    const u32 cfgA = readBe<u32>(sceneObj, 0x0cu);
    writeBe<u32>(flags, 0u, 1u);
    callVoid(0x039bd3e0u, static_cast<f64>(readGuestF32(sceneCfg + 0x140u)),
             static_cast<f64>(readGuestF32(cfgA + 0x144u)), sceneObj, drawCtx, 0x14u, flags + 0u,
             toHostPtr(cfgA), toHostPtr(cfgA + 0xc0u), toHostPtr(sceneCfg + 0x60u), 0xffffffffu);

    const u32 cfgB = readBe<u32>(sceneObj, 0x0cu);
    writeBe<u32>(flags, 4u, 1u);
    callVoid(0x039bd3e0u, static_cast<f64>(readGuestF32(sceneCfg + 0x140u)),
             static_cast<f64>(readGuestF32(cfgB + 0x144u)), sceneObj, drawCtx, 0x15u, flags + 4u,
             toHostPtr(cfgB), toHostPtr(cfgB + 0xc0u), toHostPtr(sceneCfg + 0x60u), 0xffffffffu);

    const u32 stateArr2 = readGuestU32(readGuestU32(0x1047e3f0u) + 0x14u);
    const u32 coreB = callU32(0x04005070u);
    writeGuestU8(stateArr2 + coreB + 7u, 1u);
}

void initShadowMapTarget_039d43d0(u8* shadowMgr, const u8* configObj, u8* heap, u32 targetFlags) {
    const u8* const mgrCfg = toHostPtr(readBe<u32>(shadowMgr, 0x04u));
    botw::GuestLocal<std::array<u8, 0x44>> stackWork{};
    u8* const base = stackWork.ptr()->data();
    u8* const targetDesc = base + 0x00u;
    u8* const sizeDesc = base + 0x20u;

    writeBe<u32>(targetDesc, 0x04u, readBe<u32>(mgrCfg, 0xcc4u));
    writeBe<u32>(targetDesc, 0x00u, readBe<u32>(mgrCfg, 0xcb4u));
    writeBe<u8>(targetDesc, 0x1cu, readBe<u8>(mgrCfg, 0x1104u));
    writeBe<u32>(targetDesc, 0x10u, 0x2bu);
    writeBe<u32>(targetDesc, 0x18u, 100u);
    writeBe<u32>(targetDesc, 0x0cu, 0x2bu);
    writeBe<u32>(targetDesc, 0x08u, 0x33u);
    writeBe<u32>(targetDesc, 0x14u, 100u);
    if (readBe<u8>(mgrCfg, 0x1154u) != 0u) {
        writeBe<u32>(targetDesc, 0x08u, 0x1au);
        writeBe<u32>(targetDesc, 0x0cu, 0x1au);
        writeBe<u32>(targetDesc, 0x10u, 0x1au);
    }

    callVoid(0x03a23294u, sizeDesc);
    writeBe<u32>(sizeDesc, 0x00u, readBe<u32>(configObj, 0x24u));
    writeBe<u32>(sizeDesc, 0x08u, readGuestU32(readBe<u32>(shadowMgr, 0x04u) + 0x1144u));

    u8* targetObj = callPtr(0x0308e5a0u, 0xb54u, heap, 4u);
    if (targetObj != nullptr) {
        targetObj = callPtr(0x03a223c0u, targetObj);
    }
    writeBe<u32>(shadowMgr, 0x37cu, toGuestAddr(targetObj));
    callVoid(0x03a22590u, targetObj, sizeDesc, targetDesc, heap);

    u8* const renderTarget = callPtr(0x039d3c68u, shadowMgr);
    callVoid(0x03a1bbd4u, renderTarget, 10u, targetFlags);

    u32 cfgAddr = readBe<u32>(shadowMgr, 0x04u);
    if (readGuestU8(cfgAddr + 0x1154u) != 0u) {
        writeBe<u32>(renderTarget, 0x38cu, readBe<u32>(renderTarget, 0x38cu) | 0x40000000u);
        cfgAddr = readBe<u32>(shadowMgr, 0x04u);
    }
    writeBe<u32>(renderTarget, 0x370u, readGuestU32(cfgAddr + 0x1114u));
    writeBe<u32>(renderTarget, 0x374u, readGuestU32(readBe<u32>(shadowMgr, 0x04u) + 0x1124u));
}

void formatDebugViewTitle_03a1bd38(u8* viewMgr, u32 modeIdx, s32 subIdx, u8* outObj) {
    if (outObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x820>> workBuf{};
    u8* const base = workBuf.ptr()->data();
    u8* const strObj = base + 0x00u;
    u8* const charBuf = base + 0x0cu;
    u8* const fmtOut = base + 0x40cu;

    if (subIdx != 4) {
        callVoid(0x03a1c10cu, strObj, 0x10359924u, readGuestU32(0x1047e470u + modeIdx * 4u),
                 readGuestU32(0x1047e434u + static_cast<u32>(subIdx) * 4u));
        callVoid(0x03a1bc78u, viewMgr, modeIdx, strObj, outObj);
        return;
    }

    writeBe<u32>(strObj, 0u, toGuestAddr(charBuf));
    writeBe<u32>(strObj, 8u, 0x400u);
    writeBe<u32>(strObj, 4u, 0x10263950u);
    callVoid(0x030b0fbcu, strObj);
    writeBe<u8>(charBuf, 0u, readGuestU8(0x10263a00u));
    writeBe<u32>(strObj, 4u, 0x10359538u);
    callVoid(0x03a1c10cu, fmtOut, 0x1035992cu, readGuestU32(0x1047e444u + modeIdx * 4u));
    callVoid(0x03a1bb74u, strObj, fmtOut);
}

void uploadShadowCascadePlanes_03aaa904(u32 unusedCtx, u8* drawCtx, const u8* shadowCam,
                                        const u8* shaderBinder) {
    (void)unusedCtx;
    const f32 nearP = readBe<f32>(shadowCam, 0x14u);
    const u8* const camCfg = toHostPtr(readBe<u32>(shadowCam, 0x0cu));
    const f32 farP = readBe<f32>(shadowCam, 0x18u);
    const f32 numBias = (nearP + nearP) * nearP * farP;

    f32 plane0 = readBe<f32>(camCfg, 0xdcu);
    if (readBe<f32>(camCfg, 0xecu) - plane0 < 0.0f) {
        plane0 = readBe<f32>(camCfg, 0xecu);
    }

    botw::GuestLocal<std::array<u8, 16>> planesBuf{};
    u8* const planes = planesBuf.ptr()->data();
    writeBe<f32>(planes, 8u,
                 (nearP * plane0 * (farP + nearP) - numBias) / (nearP * plane0 * (farP - nearP)));

    const f32 kDefaultPlane = readGuestF32(0x103676f0u);
    f32 plane1 = kDefaultPlane;
    if (readBe<u8>(camCfg, 0x0cu) != 0u) {
        f32 p = readBe<f32>(camCfg, 0x10cu);
        if (p - readBe<f32>(camCfg, 0xfcu) < 0.0f) {
            p = readBe<f32>(camCfg, 0xfcu);
        }
        plane1 = (nearP * p * (farP + nearP) - numBias) / (nearP * p * (farP - nearP));
    }
    writeBe<f32>(planes, 12u, plane1);
    writeBe<f32>(planes, 4u, kDefaultPlane);
    writeBe<f32>(planes, 0u, kDefaultPlane);

    u32 slotPtr = readBe<u32>(shaderBinder, 0x34u);
    if (6u < readBe<u32>(shaderBinder, 0x30u)) {
        slotPtr += 0x48u;
    }
    if (static_cast<s32>(readGuestU32(slotPtr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(slotPtr), drawCtx, 4u, planes);
    }
    callVoid(0x03a833ecu, toHostPtr(readBe<u32>(shadowCam, 0x08u) + 0x790u), drawCtx,
             readBe<u32>(shaderBinder, 0x4cu), 0xffffffffu, 0u);
}

u32 loadModelShaderResource_039e60cc(u8* modelRes, u8* resArg) {
    const u32 vtblAddr = readBe<u32>(modelRes, 0x74u);
    const u32 ext0 = callU32(readGuestU32(vtblAddr + 0xbcu), modelRes);
    const u32 ext1 = callU32(readGuestU32(vtblAddr + 0x1ccu), modelRes);
    const u32 ext2 = callU32(readGuestU32(vtblAddr + 0x204u), modelRes);
    const u32 shaderKey = callU32(0x039e5678u, ext2, ext0, ext1);

    botw::GuestLocal<std::array<u8, 16>> scopeBuf{};
    u8* const scopePtr = scopeBuf.ptr()->data();
    callVoid(0x03983ffcu, scopePtr);
    if (callU32(0x03984060u, scopePtr, resArg, shaderKey, 4u) == 0u) {
        callVoid(0x0398404cu, scopePtr, 2u);
        return 0u;
    }

    writeBe<u8>(modelRes, 0u, readBe<u8>(modelRes, 0u) | 2u);
    const u32 res = callU32(0x039e5a0cu, modelRes, scopePtr, resArg);
    callVoid(0x0398404cu, scopePtr, 2u);
    return res;
}

void destroyRenderQueueManager_039fb418(u8* queueMgr, u32 flags) {
    if (queueMgr == nullptr) {
        return;
    }
    writeBe<u32>(queueMgr, 0x10a0u, 0x103554e4u);
    const u32 stateArr = readGuestU32(readGuestU32(0x1047e3f0u) + 0x14u);

    const u32 core0 = callU32(0x04005070u);
    writeGuestU32(stateArr + core0 * 0xcu + 0x920u, 0u);
    writeGuestU32(stateArr + core0 * 0xcu + 0x924u, 0u);

    const u32 core1 = callU32(0x04005070u);
    const u32 base944 = stateArr + 0x944u;
    writeGuestU32(base944 + core1 * 0xcu, 0u);
    writeGuestU32(base944 + core1 * 0xcu + 4u, 0u);

    const u32 core2 = callU32(0x04005070u);
    writeGuestU32(base944 + core2 * 0xcu, 0u);
    writeGuestU32(base944 + core2 * 0xcu + 4u, 0u);

    callVoid(0x03a77990u, queueMgr + 0xf30u, 2u);
    callVoid(0x03a75b14u, queueMgr + 0xed8u, 2u);
    callVoid(0x03a774c4u, queueMgr + 0xd80u, 2u);
    callVoid(0x03a75b14u, queueMgr + 0xbc0u, 2u);
    callVoid(0x03a774c4u, queueMgr + 0xa68u, 2u);
    callVoid(0x03a75b14u, queueMgr + 0x8a8u, 2u);
    callVoid(0x03a774c4u, queueMgr + 0x750u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, queueMgr);
    }
}

void drawDebugShadowFrustum_03aa051c(const u8* shadowMgr, u8* drawCtx, u32 cascadeIdx, s32 subIdx,
                                     u32 drawArg) {
    u32 cascadeAddr = readBe<u32>(shadowMgr, 0x30cu);
    if (cascadeIdx < readBe<u32>(shadowMgr, 0x308u)) {
        cascadeAddr += cascadeIdx * 0xc38u;
    }

    const u32 maskedIdx = cascadeIdx & readBe<u32>(shadowMgr, 0x10u);
    u32 slotPtrAddr = readBe<u32>(shadowMgr, 0x314u);
    if (maskedIdx < readBe<u32>(shadowMgr, 0x310u)) {
        slotPtrAddr += maskedIdx * 4u;
    }
    const u32 itemAddr = readGuestU32(slotPtrAddr) + static_cast<u32>(subIdx) * 0x50u;
    if (readGuestU8(itemAddr + 0xc4u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x28>> stackWork{};
    u8* const base = stackWork.ptr()->data();
    u8* const rangePair = base + 0x00u;
    u8* const colorParams = base + 0x08u;

    writeBe<u32>(rangePair, 0u, readGuestU32(itemAddr + 0xd4u));
    writeBe<u32>(rangePair, 4u, readGuestU32(itemAddr + 0xe4u));

    writeBe<u32>(colorParams, 0x00u, readGuestU32(0x1054a4fcu));
    writeBe<u32>(colorParams, 0x04u, readGuestU32(0x1054a500u));
    writeBe<u32>(colorParams, 0x08u, readGuestU32(0x1054a504u));
    writeBe<u32>(colorParams, 0x0cu, readGuestU32(0x1054a508u));
    writeBe<u32>(colorParams, 0x10u, readGuestU32(0x1054a51cu));
    writeBe<u32>(colorParams, 0x14u, readGuestU32(0x1054a520u));
    writeBe<u32>(colorParams, 0x18u, readGuestU32(0x1054a524u));
    writeBe<u32>(colorParams, 0x1cu, readGuestU32(0x1054a528u));

    callVoid(0x03abfc04u, static_cast<f64>(readGuestF32(cascadeAddr + 0xc14u)),
             static_cast<f64>(readGuestF32(cascadeAddr + 0xc18u)), drawCtx, drawArg, 2u, rangePair,
             colorParams);
}

void buildEffectEmitterNode_03a34fb8(u8* emitterSrc, u8* listHead, u32 nodeFlags) {
    botw::GuestLocal<std::array<u8, 8>> stackWork{};
    u8* const workPtr = stackWork.ptr()->data();

    const u32 vtblAddr = readBe<u32>(emitterSrc, 0x08u);
    if (callU32(readGuestU32(vtblAddr + 300u), emitterSrc, workPtr) == 0u) {
        return;
    }

    const f32 paramVal = readBe<f32>(workPtr, 0u);
    u8* const memBlock = callPtr(0x03c540d4u, 0x58u, 4u);
    if (memBlock == nullptr) {
        const u32 owner = callU32(0x03a47458u);
        callVoid(0x03a2a3c4u, 0u, toHostPtr(owner), emitterSrc, nodeFlags);
        callVoid(0x03a2b0e0u, static_cast<f64>(paramVal), 0u);
        writeBe<u32>(workPtr, 4u, toGuestAddr(listHead + 4u));
        callVoid(0x03c0e660u, listHead, workPtr + 4u, 0u);
    } else {
        u8* const node = callPtr(0x03a2a210u, memBlock);
        const u32 owner = callU32(0x03a47458u);
        callVoid(0x03a2a3c4u, node, toHostPtr(owner), emitterSrc, nodeFlags);
        callVoid(0x03a2b0e0u, static_cast<f64>(paramVal), node);
        writeBe<u32>(workPtr, 4u, toGuestAddr(listHead + 4u));
        callVoid(0x03c0e660u, listHead, workPtr + 4u, node);
    }
}

u8* createParticleShaderParam_03a407b4(u8* emitterObj, u8* heap) {
    const u32 mgrAddr = readGuestU32(readBe<u32>(emitterObj, 0x14u) + 0x31cu);
    u8* const paramObj = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* resultPtr = nullptr;
    u32 vtblAddr{};
    if (paramObj == nullptr) {
        vtblAddr = readGuestU32(mgrAddr + 0x10u);
    } else {
        resultPtr = callPtr(0x03a331f4u, paramObj, toHostPtr(mgrAddr),
                            readGuestU32(readBe<u32>(emitterObj, 0x14u) + 0x330u));
        vtblAddr = readGuestU32(mgrAddr + 0x10u);
    }

    const u32 nameCstr = callU32(readGuestU32(readBe<u32>(emitterObj, 0x0cu) + 0x8cu), emitterObj);
    botw::GuestLocal<std::array<u8, 8>> nameArg{};
    u8* const namePtr = nameArg.ptr()->data();
    writeBe<u32>(namePtr, 0u, nameCstr);
    writeBe<u32>(namePtr, 4u, 0x10263910u);

    const u32 foundAddr = callU32(readGuestU32(vtblAddr + 0x44u), toHostPtr(mgrAddr), namePtr);
    if (foundAddr == 0u) {
        return nullptr;
    }
    callVoid(0x03a33384u, resultPtr, readGuestU32(foundAddr + 0x68u));
    return resultPtr;
}

} // namespace gsys

BOTW_EXPORT(0x0432b780, &gsys::initHkTypeInfo_0432b780);
BOTW_EXPORT(0x03b39bb8, &gsys::uploadBeamShaderUniforms_03b39bb8);
BOTW_EXPORT(0x03ab911c, &gsys::setupShadowPassRenderState_03ab911c);
BOTW_EXPORT(0x03b592f8, &gsys::dispatchParticleComputePass_03b592f8);
BOTW_EXPORT(0x03c706a8, &gsys::readSystemNetworkConfig_03c706a8);
BOTW_EXPORT(0x03cbbb80, &gsys::getAudioTrackPosition64_03cbbb80);
BOTW_EXPORT(0x03a74b3c, &gsys::finalizeDynamicVertexBuffer_03a74b3c);
BOTW_EXPORT(0x03a35758, &gsys::formatAndMeasureWideText_03a35758);
BOTW_EXPORT(0x039b1e08, &gsys::renderBloomStagePass_039b1e08);
BOTW_EXPORT(0x03a2dcd8, &gsys::bindMaterialShaderSlots_03a2dcd8);
BOTW_EXPORT(0x039b18a8, &gsys::renderDofStagePass_039b18a8);
BOTW_EXPORT(0x039d43d0, &gsys::initShadowMapTarget_039d43d0);
BOTW_EXPORT(0x03a1bd38, &gsys::formatDebugViewTitle_03a1bd38);
BOTW_EXPORT(0x03aaa904, &gsys::uploadShadowCascadePlanes_03aaa904);
BOTW_EXPORT(0x039e60cc, &gsys::loadModelShaderResource_039e60cc);
BOTW_EXPORT(0x039fb418, &gsys::destroyRenderQueueManager_039fb418);
BOTW_EXPORT(0x03aa051c, &gsys::drawDebugShadowFrustum_03aa051c);
BOTW_EXPORT(0x03a34fb8, &gsys::buildEffectEmitterNode_03a34fb8);
BOTW_EXPORT(0x03a407b4, &gsys::createParticleShaderParam_03a407b4);
