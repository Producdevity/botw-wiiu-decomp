#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kOSGetTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyCStrAddr = 0x10263a00u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestPtr(u32 addr, u8* val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::gptr<u8>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline u32 fctiwzU32(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return 0x80000000u;
    }
    if (val >= 2147483647.0) {
        return 0x7fffffffu;
    }
    return static_cast<u32>(static_cast<s32>(val));
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 s = shift & 0x3fu;
    return s < 32u ? (val << s) : 0u;
}

[[maybe_unused]] inline u32 ppcSrw(u32 val, u32 shift) {
    const u32 s = shift & 0x3fu;
    return s < 32u ? (val >> s) : 0u;
}

[[maybe_unused]] inline void unpackRgbaU8ToFloat(u8* outVec, const u8* rgba, u32 biasAddr,
                                                 u32 scaleAddr) {
    const f32 scale = readGuestF32(scaleAddr);
    const f32 r = static_cast<f32>(u32ToF64Sub(readU8(rgba + 0u), biasAddr)) / scale;
    const f32 g = static_cast<f32>(u32ToF64Sub(readU8(rgba + 1u), biasAddr)) / scale;
    const f32 b = static_cast<f32>(u32ToF64Sub(readU8(rgba + 2u), biasAddr)) / scale;
    const f32 a = static_cast<f32>(u32ToF64Sub(readU8(rgba + 3u), biasAddr)) / scale;
    writeF32(outVec + 0x00u, r);
    writeF32(outVec + 0x04u, g);
    writeF32(outVec + 0x08u, b);
    writeF32(outVec + 0x0cu, a);
}

[[maybe_unused]] inline void initPlayerPairTracker(u32 baseAddr, u32 valAAddr, u32 valBAddr,
                                                   u32 strAAddr, u32 strBAddr) {
    writeGuestU32(baseAddr + 0x24u, readGuestU32(valAAddr));
    writeGuestU32(baseAddr + 0x28u, readGuestU32(valBAddr));
    writeGuestU32(baseAddr + 0x2cu, 0x008004efu);
    writeGuestU32(baseAddr + 0x20u, 0u);
    writeGuestU64(baseAddr + 0x10u, callU64(kOSGetTimeAddr));
    writeGuestU32(baseAddr + 0x1cu, 0u);
    writeGuestU32(baseAddr + 0x18u, 0u);
    writeGuestU32(baseAddr + 0x0cu, kSafeStringVtblAddr);
    writeGuestU32(baseAddr + 0x08u, strBAddr);
    writeGuestU32(baseAddr + 0x04u, kSafeStringVtblAddr);
    writeGuestU32(baseAddr + 0x00u, strAAddr);
}

[[maybe_unused]] inline u8* initDebugShapeMarker(u8* self, const u8* params, u8* parent,
                                                 u32 vtblAddr, u32 labelAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<botw::be<u32>> initTag;
    callVoid(0x0329df04u, self, initTag.ptr(), parent, 0u);
    writeU32(self + 0x08u, vtblAddr);
    writeU32(self + 0x30u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x34u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x38u, readGuestU32(0x10549dd8u));

    u8* flagPtr = self + 0x3cu;
    if (toGuestAddr(flagPtr) == 0u) {
        flagPtr = callPtr(0x0308e578u, 1u);
    }
    if (flagPtr != nullptr) {
        writeU8(flagPtr, 0u);
    }

    writeF32(self + 0x30u, readF32(params + 0x00u));
    writeF32(self + 0x34u, readF32(params + 0x04u));
    writeF32(self + 0x38u, readF32(params + 0x08u));
    writeU8(self + 0x3cu, readU8(params + 0x0cu));

    botw::GuestLocal<std::array<u8, 0x20>> drawInfo{};
    callVoid(0x03192504u, drawInfo.ptr()->data());

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = labelAddr;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, drawInfo.ptr()->data(), labelStr.ptr());

    writeU32(drawInfo.ptr()->data() + 0x10u, 1u);
    writeF32(drawInfo.ptr()->data() + 0x14u, readF32(self + 0x30u));
    writeF32(drawInfo.ptr()->data() + 0x18u, readF32(self + 0x34u));
    writeF32(drawInfo.ptr()->data() + 0x1cu, readF32(self + 0x38u));

    u8* ctx = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, drawInfo.ptr()->data(), ctx);
    return self;
}

} // namespace

namespace ksys {

u8* initAnimUnit_0327e77c(u8* self, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x53cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03795650u, self, heap);
    writePtr(self + 0x164u, self);
    writeU32(self + 0x16cu, 0x037a7cb8u);
    writeU16(self + 0x168u, 0u);
    writeU32(self + 0x0ecu, 0x1029e7ccu);
    writeU32(self + 0x0f0u, 0x1029e7b4u);
    writeU16(self + 0x16au, 0xffffu);
    writeU32(self + 0x0e8u, 0x1029e2fcu);
    writeU32(self + 0x10cu, 2u);
    writeU32(self + 0x000u, 0x1029e7a4u);
    writeU32(self + 0x080u, 0u);
    return self;
}

void calcFrameAndFraction_03387410(const u8* self, u8* outInt, u8* outFrac, u32 sampleIdx) {
    const f32 sampleF = static_cast<f32>(s32ToF64Sub(sampleIdx, 0x102b72c0u));
    const f32 scaled =
        std::fmaf(sampleF, readF32(self + 0x5ecu), readF32(self + 0x5c0u)) * readF32(self + 0x5e4u);
    const f32 bias = readGuestF32(0x102b727cu);
    const f32 shifted = scaled + bias;
    const u32 intPart = fctiwzU32(static_cast<f64>(scaled));
    const u32 shiftedInt = fctiwzU32(static_cast<f64>(shifted));
    f32 frac = shifted - static_cast<f32>(s32ToF64Sub(shiftedInt, 0x102b72c0u));
    const f32 minVal = readGuestF32(0x102b7278u);
    if (frac < minVal) {
        writeU32(outInt, intPart);
        writeF32(outFrac, minVal);
    } else {
        if (frac > bias) {
            frac = bias;
        }
        writeU32(outInt, intPart);
        writeF32(outFrac, frac);
    }
}

void rotateVecByQuat_033c17f8(u8* vec, const u8* quat) {
    const f32 vx = readF32(vec + 0x00u);
    const f32 vy = readF32(vec + 0x04u);
    const f32 vz = readF32(vec + 0x08u);
    const f32 qx = readF32(quat + 0x00u);
    const f32 qy = readF32(quat + 0x04u);
    const f32 qz = readF32(quat + 0x08u);
    const f32 qw = readF32(quat + 0x0cu);

    const f32 tx = std::fmaf(qw, vx, std::fmaf(qy, vz, -(qz * vy)));
    const f32 ty = std::fmaf(qw, vy, std::fmaf(qz, vx, -(qx * vz)));
    const f32 tz = std::fmaf(qw, vz, std::fmaf(qx, vy, -(qy * vx)));
    const f32 tw = std::fmaf(-qz, vz, std::fmaf(-qy, vy, -(qx * vx)));

    const f32 rx = std::fmaf(-tw, qx, std::fmaf(tz, qy, std::fmaf(tx, qw, -(ty * qz))));
    writeF32(vec + 0x00u, rx);

    const f32 ry = std::fmaf(-tw, qy, std::fmaf(-tz, qx, std::fmaf(tx, qz, ty * qw)));
    writeF32(vec + 0x04u, ry);

    const f32 rz = std::fmaf(-tw, qz, std::fmaf(tz, qw, std::fmaf(ty, qx, -(tx * qy))));
    writeF32(vec + 0x08u, rz);
}

void initPlayerTrackerA_0351cb30() {
    initPlayerPairTracker(0x10555d20u, 0x102d60d4u, 0x102d60d8u, 0x102d60dcu, 0x102d60e4u);
}

void initPlayerTrackerB_035289a0() {
    initPlayerPairTracker(0x10555e38u, 0x102d7ca8u, 0x102d7cacu, 0x102d7cb0u, 0x102d7cb2u);
}

void initActorModelPart_03531aa0(u8* self, const u8* config) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x102d9524u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03548710u, self + 0x0cu, readPtr(config + 0x08u), keyStr.ptr(), 0u);

    u8* slotBuf = callPtr(0x0308e60cu, 0x20u, readPtr(config + 0x08u), 4u, guestPtr(0x102d9288u));
    if (slotBuf != nullptr) {
        writePtr(self + 0x1c8u, slotBuf);
        writeU32(self + 0x1d0u, 0u);
        writeU32(self + 0x1ccu, 8u);
        writeU32(self + 0x1d4u, 0u);
    }

    u8* table = callPtr(0x03519568u);
    writeU32(self + 0x134u, readU32(table + 0x64u));
}

void allocAndInitSoundBank_03891324(u8* outEntry, const u8* desc) {
    u8* heap = readPtr(desc + 0x00u);
    writeU32(outEntry + 0x04u, readU32(desc + 0x04u));
    u8* rawMem = callPtr(0x0308e5a0u, 0x12cu, heap, 4u);
    u8* bank = nullptr;
    if (rawMem != nullptr) {
        bank = callPtr(0x037d8b00u, rawMem, heap);
    }
    writePtr(outEntry + 0x00u, bank);

    u8* argObj = readPtr(desc + 0x08u);
    botw::GuestLocal<std::array<botw::be<u32>, 2>> tagPair;
    (*tagPair)[0] = readGuestU32(0x1032dca4u);
    (*tagPair)[1] = readGuestU32(0x1032dca8u);

    botw::GuestLocal<std::array<u8, 0x10>> tmpName{};
    callVoid(0x03047794u, tmpName.ptr()->data(), bank, tagPair.ptr()->data());
    callVoid(0x037d9504u, bank, argObj, heap, tmpName.ptr()->data());
}

void buildRenderStateBlock_0397d44c(const u8* self, u32 mode, u8* builder, u32 arg) {
    if (mode == 0u) {
        callVoid(0x03a837f4u, builder, 2u, arg);
        callVoid(0x03a83d34u, builder, 6u, 4u, 0u, 1u);
        callVoid(0x03a83d34u, builder, 6u, 3u, 0u, 1u);
        callVoid(0x03a83958u, builder, arg, 1u, 1u);
    } else {
        callVoid(0x03a83890u, builder, readPtr(self + 0x24u) + 0x70u);
        callVoid(0x03a83958u, builder, arg, 1u, 1u);
    }
}

void destroyActorController_0328d938(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x102a23bcu);
        writeU32(self + 0x04u, 0x102a23d4u);
        callVoid(0x0328d744u, self);
        callVoid(0x037d6a30u, self + 0x84u, 2u);
        callVoid(0x0420cd64u, self + 0x50u, 6u, 8u, 0x03293c70u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x08u, 6u, 0x0cu, 0x03293cc0u, 0u, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

void initGlobalRecordPool_03321734(u8* owner, u32 count, u8* heap, u32 val_3, u32 val_4) {
    writeGuestPtr(0x1046d790u, owner);
    writeGuestU32(0x1046d794u, count);
    writeGuestU32(0x1046d79cu, val_3);
    writeGuestU32(0x1046d7a0u, val_4);

    const u32 headerSize = readGuestU32(0x104809b8u);
    u8* mem = callPtr(0x0308e5b4u, count * 0x7cu + headerSize, heap, 4u);
    if (mem == nullptr) {
        writeGuestU32(0x1046d798u, 0u);
        callVoid(0x03321470u);
    } else {
        u8* arrayBase = mem + readGuestU32(0x104809b8u);
        u8* initialized = callPtr(0x0420cb94u, arrayBase, count, 0x7cu, 0x0332191cu, 0u);
        writeGuestPtr(0x1046d798u, initialized);
        callVoid(0x03321470u);
    }
}

void unpackRgbaU8ToFloatA_033d2f8c(u8* outVec, const u8* rgba) {
    unpackRgbaU8ToFloat(outVec, rgba, 0x102bc4a8u, 0x102bc4b0u);
}

void dispatchParamRequest_034f58f0(const u8* self) {
    if (callU32(0x037d8324u, readPtr(self + 0x18u)) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x28>> reqBuf{};
    writeU8(reqBuf.ptr()->data() + 0x00u, 0u);
    writeU8(reqBuf.ptr()->data() + 0x01u, 0u);
    writeU8(reqBuf.ptr()->data() + 0x02u, 8u);
    writeU32(reqBuf.ptr()->data() + 0x04u, readU32(self + 0x28u));
    writeU32(reqBuf.ptr()->data() + 0x08u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x0cu, 0u);
    writeU32(reqBuf.ptr()->data() + 0x10u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x14u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x18u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x1cu, kEmptyCStrAddr);
    writeU32(reqBuf.ptr()->data() + 0x20u, kSafeStringVtblAddr);
    writeU32(reqBuf.ptr()->data() + 0x24u, 0x102d0378u);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x102d06b8u;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, reqBuf.ptr()->data() + 0x1cu, labelStr.ptr());
    callVoid(0x037d8690u, readPtr(self + 0x18u), reqBuf.ptr()->data());
}

void initPlayerTrackerC_03513680() {
    writeGuestU32(0x10555bd4u, 0x008004efu);
    writeGuestU32(0x10555bccu, readGuestU32(0x102d4a6cu));
    writeGuestU32(0x10555bd0u, readGuestU32(0x102d4a70u));
    writeGuestU64(0x10555bb8u, callU64(kOSGetTimeAddr));
    writeGuestU32(0x10555bc0u, 0u);
    writeGuestU32(0x10555bc4u, 0u);
    writeGuestU32(0x10555bb4u, kSafeStringVtblAddr);
    writeGuestU32(0x10555bb0u, 0x102d4a7cu);
    writeGuestU32(0x10555bd8u, readGuestU32(0x102d4a74u));
    writeGuestU32(0x10555bc8u, 0u);
    writeGuestU32(0x10555bdcu, readGuestU32(0x102d4a78u));
}

void initPlayerTrackerD_0351ef08() {
    writeGuestU32(0x10555d88u, readGuestU32(0x102d66f4u));
    writeGuestU32(0x10555d7cu, kSafeStringVtblAddr);
    writeGuestU32(0x10555d80u, 0u);
    writeGuestU32(0x10555d6cu, kSafeStringVtblAddr);
    writeGuestU32(0x10555d68u, 0x102d6710u);
    writeGuestU32(0x10555d78u, 0x102d6700u);
    writeGuestU32(0x10555d74u, kSafeStringVtblAddr);
    writeGuestU32(0x10555d70u, 0x102d6708u);
    writeGuestU32(0x10555d84u, readGuestU32(0x102d66f0u));
    writeGuestU32(0x10555d98u, 0u);
    writeGuestU32(0x10555d8cu, 0x008004efu);
    writeGuestU32(0x10555d90u, readGuestU32(0x102d66f8u));
    writeGuestU32(0x10555d94u, readGuestU32(0x102d66fcu));
}

u8* createResourceSubNode_0352471c(const u8* self, const u8* descPtr) {
    const u32 descVal = readU32(descPtr);
    u8* mgr = readGuestPtr(0x1047c318u);
    u8* heap = readPtr(mgr + 0xe4u);
    u8* mem = callPtr(0x0308e5a0u, 0x180u, heap, 4u);
    if (mem == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<botw::be<u32>> initArg;
    *initArg.ptr() = 0u;
    u8* node = callPtr(0x03521f54u, mem, initArg.ptr());
    if (node != nullptr) {
        botw::GuestLocal<botw::be<u32>> descCopy;
        *descCopy.ptr() = descVal;
        callVoid(0x03522b60u, node, heap, descCopy.ptr(), readPtr(self + 0x0cu));
        callVoid(0x0354879cu, node);
        callVoid(0x03524658u, node);
    }
    return node;
}

void initGlobalDefaultTag_035482a0() {
    writeGuestU32(0x105560e0u, readGuestU32(0x102dfcc8u));
    writeGuestU32(0x105560f0u, 0x105560fcu);
    writeGuestU32(0x105560e4u, readGuestU32(0x102dfcccu));
    writeGuestU32(0x105560f4u, kFixedSafeStringVtblAddr);
    writeGuestU32(0x105560e8u, readGuestU32(0x102dfcd0u));
    writeGuestU32(0x105560f8u, 0x20u);
    writeGuestU32(0x105560ecu, readGuestU32(0x102dfcd4u));
    callVoid(0x030b0fbcu, guestPtr(0x105560f0u));
    writeGuestU8(readGuestU32(0x105560f0u), readGuestU8(kEmptyCStrAddr));
    writeGuestU32(0x105560f4u, 0x102dfc90u);
    callVoid(0x0420ce6cu, guestPtr(0x10470194u));
}

void updateGridBucketEntry_03562698(u8* self, u32 row, u32 col, const u8* idxPtr) {
    const u32 bucketIdx = readU32(idxPtr);
    u8* gridSlot = self + 0x10u;
    if (row < 0x21u) {
        gridSlot += row * 0x84u;
    }
    if (col < 0x21u) {
        gridSlot += col * 4u;
    }
    u8* entry = readPtr(gridSlot);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> rangePair;
    (*rangePair)[0] = readU32(entry + 0x0cu);
    (*rangePair)[1] = readU32(entry + 0x14u);
    const u32 token = callU32(0x03561eb8u, self, rangePair.ptr()->data());

    u8* bucket = self + bucketIdx * 0xa38u;
    writeU32(bucket + 0x1b64u, readU32(bucket + 0x1b64u) + 1u);

    botw::GuestLocal<botw::be<u32>> bucketIdxArg;
    *bucketIdxArg.ptr() = bucketIdx;
    callVoid(0x0356261cu, self, bucketIdxArg.ptr(), token, entry + 0x0cu);
}

void unpackRgbaU8ToFloatB_035bc80c(u8* outVec, const u8* rgba) {
    unpackRgbaU8ToFloat(outVec, rgba, 0x102e9320u, 0x102e9570u);
}

u8 submitMeshDrawTask_03609bf0(u8* self, u32 val_1, u32 val_2, u32 val_3) {
    botw::GuestLocal<std::array<u8, 4>> outFlag{};
    writeU8(outFlag.ptr()->data(), 0u);
    callVoid(0x03a30730u, readPtr(self + 0x00u), val_1, val_2, outFlag.ptr()->data(), val_3, 1u);

    u8* mesh = readPtr(self + 0x08u);
    writeU8(self + 0x35u, 1u);
    const s32 count = callS32(0x03c4b67cu, mesh);
    const s32 limit = static_cast<s32>(readU16(mesh + 0xceu)) + 10;
    callVoid(0x03609b6cu, self);
    if (count < limit) {
        return 0u;
    }
    callVoid(0x03a35310u, readPtr(self + 0x08u), self + 0x58u);
    return readU8(outFlag.ptr()->data());
}

u32 createActorInstanceEx_037b6040(u8* self, u8* actorName, u32 val_2, u32 val_3, u32 val_4,
                                   u32 val_5, u32 val_6, u32 val_7) {
    botw::GuestLocal<botw::be<u32>> resolvedName;
    if (callU32(0x0310f1a0u, readGuestPtr(0x1046ca84u), resolvedName.ptr(), actorName) == 0u) {
        return 0u;
    }
    botw::GuestLocal<botw::be<u32>> resolvedObj;
    callVoid(0x035d5e7cu, readGuestPtr(0x1047ae64u), resolvedObj.ptr(),
             static_cast<u32>(*resolvedName.ptr()));
    return callU32(0x037b5f38u, self, static_cast<u32>(*resolvedObj.ptr()), actorName, val_2, val_3,
                   val_4, val_5, val_6, val_7);
}

void worldPosToGridTile_037c65bc(u8* self, const u8* pos, u8* outTile) {
    (void)self;
    const f32 shiftedX = readF32(pos + 0x00u) + readGuestF32(0x1031c274u);
    const f32 shiftedZ = readF32(pos + 0x08u) + readGuestF32(0x1031c278u);
    const f32 cellSize = readGuestF32(0x1031c51cu);

    const u32 tileX = fctiwzU32(static_cast<f64>(shiftedX / cellSize));
    const u32 tileZ = fctiwzU32(static_cast<f64>(shiftedZ / cellSize));

    const f32 originX = static_cast<f32>(s32ToF64Sub(tileX * 1000u, 0x1031c520u));
    const f32 originZ = static_cast<f32>(s32ToF64Sub(tileZ * 1000u, 0x1031c520u));

    writeU32(outTile + 0x00u, tileX);
    writeU32(outTile + 0x04u, tileZ);
    writeF32(outTile + 0x08u, shiftedX - originX);
    writeF32(outTile + 0x0cu, shiftedZ - originZ);
}

void enqueueStatusMessage_037e86ac(const u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> ctxBuf{};
    writeU32(ctxBuf.ptr()->data() + 0x00u, toGuestAddr(ctxBuf.ptr()->data() + 0x04u));
    writeU32(ctxBuf.ptr()->data() + 0x04u, 0u);
    writeU32(ctxBuf.ptr()->data() + 0x08u, 0u);
    writeU32(ctxBuf.ptr()->data() + 0x0cu, 0x1031f4dcu);
    writeU16(ctxBuf.ptr()->data() + 0x10u, 0u);
    writeU16(ctxBuf.ptr()->data() + 0x12u, 0xffffu);
    writeU32(ctxBuf.ptr()->data() + 0x14u, 0x037e8648u);

    callVoid(0x030bb668u, guestPtr(0x10580738u));

    botw::GuestLocal<std::array<botw::be<u32>, 2>> tagPair;
    (*tagPair)[0] = readGuestU32(0x1031f354u);
    (*tagPair)[1] = readGuestU32(0x1031f358u);

    botw::GuestLocal<std::array<u8, 0x10>> outMsg{};
    callVoid(0x037e8d08u, outMsg.ptr()->data(), ctxBuf.ptr()->data(), tagPair.ptr()->data());
    if (readPtr(self + 0x08u) != nullptr) {
        callVoid(0x037e8db0u, readPtr(self + 0x08u), outMsg.ptr()->data());
    }
    callVoid(0x030bb69cu, guestPtr(0x10580738u));
}

u8* initAudioStreamDesc_038c7158(u8* desc, u8* header, u32 val_2, u32 slotIdx) {
    (void)val_2;
    const u32 slotTableAddr = 0x1058d42cu + slotIdx * 4u;
    const u32 slotBase = readGuestU32(slotTableAddr);

    writeU32(desc + 0x00u, 0u);
    writeU32(desc + 0x18u, 0x04d405e0u);
    writeU32(desc + 0x08u, 0x04d405e3u);
    writeU32(desc + 0x28u, 0x04d405e1u);
    writeU32(desc + 0x10u, slotBase + 0x1a7du);
    writeU32(desc + 0x50u, 0x8000u);
    writeU32(desc + 0x58u, 0x04d405eeu);
    writeU32(desc + 0x20u, slotBase + 0x1a7cu);
    writeU32(desc + 0x40u, 0x8000u);
    writeU32(desc + 0x30u, 0x8000u);
    writeU32(desc + 0x48u, 0x04d405e9u);
    writeU32(desc + 0x38u, 0x04d405eau);

    u8* slotObj = readGuestPtr(slotTableAddr);
    writePtr(slotObj + 0x1a78u, header);
    writeU32(slotObj + 0x1a74u, 0x038c5e28u);
    writeU32(desc + 0x68u, 0x005b8d84u);
    writeU32(desc + 0x78u, 0xffffffffu);
    writeU32(desc + 0x60u, readGuestU32(slotTableAddr) + 0x1a74u);
    return desc;
}

void registerRenderFormats_039827b8() {
    botw::GuestLocal<GuestSafeString> keyA0;
    keyA0->cstr = 0x10349940u;
    keyA0->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> keyA1;
    keyA1->cstr = 0x10349954u;
    keyA1->vtbl = kSafeStringVtblAddr;
    writeGuestPtr(0x10595e38u,
                  callPtr(0x03a91538u, keyA0.ptr(), keyA1.ptr(), 0x03982cb8u, 0u, 0x344u));

    botw::GuestLocal<GuestSafeString> keyB0;
    keyB0->cstr = 0x10349928u;
    keyB0->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<GuestSafeString> keyB1;
    keyB1->cstr = 0x1034997cu;
    keyB1->vtbl = kSafeStringVtblAddr;
    writeGuestPtr(0x10595e3cu,
                  callPtr(0x03a91538u, keyB0.ptr(), keyB1.ptr(), 0x03982cf0u, 0u, 0x294u));
}

u32 initMaterialAnimSlot_039852bc(u8* self, u32 val_1, u32 val_2, u32 val_3, u32 val_4) {
    u8* envMgr = readGuestPtr(0x1047ed30u);
    u8* envSub = readPtr(envMgr + 0x3cu);

    botw::GuestLocal<std::array<u8, 0x40>> reqBuf{};
    writeU32(reqBuf.ptr()->data() + 0x00u, 0xffffffffu);
    writeU32(reqBuf.ptr()->data() + 0x04u, 0xffffffffu);
    writeU32(reqBuf.ptr()->data() + 0x08u, 0xffffffffu);
    writeU8(reqBuf.ptr()->data() + 0x0cu, 1u);
    writeU8(reqBuf.ptr()->data() + 0x0du, 0u);
    writeU8(reqBuf.ptr()->data() + 0x0eu, 0u);
    writeU32(reqBuf.ptr()->data() + 0x10u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x14u, 0u);
    writeU32(reqBuf.ptr()->data() + 0x38u, 0u);
    writeU8(reqBuf.ptr()->data() + 0x3cu, 0u);

    const u32 slotHandle =
        callU32(0x0398989cu, val_1, 0u, val_2, val_3, self, reqBuf.ptr()->data(), val_4, envSub);
    writeU32(self + 0xa4u, slotHandle);

    u8* target = readPtr(self + 0xd8u);
    if (target != nullptr && envSub != nullptr) {
        callVoid(0x03991554u, target, reqBuf.ptr()->data(), envSub);
        return readU32(self + 0xa4u);
    }
    return slotHandle;
}

u32 queryGroundRayHit_032ae418(const u8* pos, u8* hitOut) {
    botw::GuestLocal<std::array<u8, 0x98>> queryBuf{};
    botw::GuestLocal<botw::be<u32>> flag0;
    *flag0.ptr() = 0xfu;
    callVoid(0x034cc1f8u, queryBuf.ptr()->data(), 0u, flag0.ptr());

    botw::GuestLocal<botw::be<u32>> flag1;
    *flag1.ptr() = 0xfu;
    callVoid(0x034c9d94u, queryBuf.ptr()->data(), flag1.ptr());

    botw::GuestLocal<botw::be<u32>> layerA;
    *layerA.ptr() = 2u;
    callVoid(0x034c9b4cu, queryBuf.ptr()->data(), layerA.ptr());

    botw::GuestLocal<botw::be<u32>> layerB;
    *layerB.ptr() = 8u;
    callVoid(0x034c9b4cu, queryBuf.ptr()->data(), layerB.ptr());

    botw::GuestLocal<botw::be<u32>> layerC;
    *layerC.ptr() = 9u;
    callVoid(0x034c9b4cu, queryBuf.ptr()->data(), layerC.ptr());

    botw::GuestLocal<std::array<botw::be<u32>, 3>> endPos;
    (*endPos)[0] = readU32(pos + 0x00u);
    const f32 endY = readF32(pos + 0x04u) + readGuestF32(0x102a414cu);
    (*endPos)[1] = std::bit_cast<u32>(endY);
    (*endPos)[2] = readU32(pos + 0x08u);

    callVoid(0x034c9dbcu, queryBuf.ptr()->data(), pos);
    callVoid(0x034c9dd8u, queryBuf.ptr()->data(), endPos.ptr()->data());

    u8* worldMgr = readGuestPtr(0x1047be88u);
    if (readU32(worldMgr + 0x530u) == 1u && readU32(worldMgr + 0x638u) == 1u &&
        readU32(worldMgr + 0x63cu) == 1u) {
        botw::GuestLocal<botw::be<u32>> extraFlag;
        *extraFlag.ptr() = 0x0cu;
        callVoid(0x034c9d94u, queryBuf.ptr()->data(), extraFlag.ptr());
    }
    if (hitOut != nullptr) {
        callVoid(0x034c9f0cu, queryBuf.ptr()->data(), hitOut);
    }

    const u32 result = callU32(0x034cc2ccu, queryBuf.ptr()->data(), 0u);
    callVoid(0x034cc278u, queryBuf.ptr()->data(), 2u);
    return result;
}

u32 updateWorldTimeSlots_03689eb8(u8* self, u32 arg) {
    const u32 flags = readU32(self + 0x29e0u);
    if ((flags & 2u) != 0u) {
        writeU32(self + 0x29e0u, flags & 0xfffffffdu);
        callVoid(0x0367d128u, self + 0x0018u, arg);
        callVoid(0x0367d128u, self + 0x0484u, arg);
        callVoid(0x0367d128u, self + 0x08f0u, arg);
        callVoid(0x0367d128u, self + 0x0d5cu, arg);
        callVoid(0x0367d128u, self + 0x11c8u, arg);
        callVoid(0x0367d128u, self + 0x1634u, arg);
        callVoid(0x0367d128u, self + 0x1aa0u, arg);
        callVoid(0x0367d128u, self + 0x1f0cu, arg);
        callVoid(0x0367d128u, self + 0x2378u, arg);
        return 1u;
    }

    u8* subMgr = readPtr(readGuestPtr(0x1047bf14u) + 0x940u);
    if (subMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> foundOut{};
        callVoid(0x03693424u, subMgr + 0x58u, foundOut.ptr()->data(), guestPtr(0x10304244u));
        u8* slot = readPtr(foundOut.ptr()->data());
        if (slot != nullptr) {
            const f64 ticks = callF64(0x04211484u, readGuestU64(0x1054ab18u));
            const u64 scaled = callU64(0x04211720u, readGuestF64(0x103041f8u) * ticks);
            writeU64(slot + 0x20u, scaled);
            if (readU8(foundOut.ptr()->data() + 4u) != 0u) {
                writeU8(readPtr(foundOut.ptr()->data()) + 0x2cu, 1u);
            }
        }
    }
    return 0u;
}

} // namespace ksys

BOTW_EXPORT(0x0327e77c, &ksys::initAnimUnit_0327e77c);
BOTW_EXPORT(0x03387410, &ksys::calcFrameAndFraction_03387410);
BOTW_EXPORT(0x033c17f8, &ksys::rotateVecByQuat_033c17f8);
BOTW_EXPORT(0x0351cb30, &ksys::initPlayerTrackerA_0351cb30);
BOTW_EXPORT(0x035289a0, &ksys::initPlayerTrackerB_035289a0);
BOTW_EXPORT(0x03531aa0, &ksys::initActorModelPart_03531aa0);
BOTW_EXPORT(0x03891324, &ksys::allocAndInitSoundBank_03891324);
BOTW_EXPORT(0x0397d44c, &ksys::buildRenderStateBlock_0397d44c);
BOTW_EXPORT(0x0328d938, &ksys::destroyActorController_0328d938);
BOTW_EXPORT(0x03321734, &ksys::initGlobalRecordPool_03321734);
BOTW_EXPORT(0x033d2f8c, &ksys::unpackRgbaU8ToFloatA_033d2f8c);
BOTW_EXPORT(0x034f58f0, &ksys::dispatchParamRequest_034f58f0);
BOTW_EXPORT(0x03513680, &ksys::initPlayerTrackerC_03513680);
BOTW_EXPORT(0x0351ef08, &ksys::initPlayerTrackerD_0351ef08);
BOTW_EXPORT(0x0352471c, &ksys::createResourceSubNode_0352471c);
BOTW_EXPORT(0x035482a0, &ksys::initGlobalDefaultTag_035482a0);
BOTW_EXPORT(0x03562698, &ksys::updateGridBucketEntry_03562698);
BOTW_EXPORT(0x035bc80c, &ksys::unpackRgbaU8ToFloatB_035bc80c);
BOTW_EXPORT(0x03609bf0, &ksys::submitMeshDrawTask_03609bf0);
BOTW_EXPORT(0x037b6040, &ksys::createActorInstanceEx_037b6040);
BOTW_EXPORT(0x037c65bc, &ksys::worldPosToGridTile_037c65bc);
BOTW_EXPORT(0x037e86ac, &ksys::enqueueStatusMessage_037e86ac);
BOTW_EXPORT(0x038c7158, &ksys::initAudioStreamDesc_038c7158);
BOTW_EXPORT(0x039827b8, &ksys::registerRenderFormats_039827b8);
BOTW_EXPORT(0x039852bc, &ksys::initMaterialAnimSlot_039852bc);
BOTW_EXPORT(0x032ae418, &ksys::queryGroundRayHit_032ae418);
BOTW_EXPORT(0x03689eb8, &ksys::updateWorldTimeSlots_03689eb8);
