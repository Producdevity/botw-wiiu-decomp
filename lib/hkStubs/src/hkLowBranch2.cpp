#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsMemsetAddr = 0x040052a8u;
[[maybe_unused]] constexpr u32 kCafeOsSetErrnoAddr = 0x04005238u;

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyCStringAddr = 0x10263a00u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 guestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    (void)ptr;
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

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
    return std::bit_cast<f32>(readGuestU32(addr));
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
    return std::bit_cast<f64>(readGuestU64(addr));
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    botw::be<u64> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u64>(val);
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return guestPtr(readU32(ptr));
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, guestAddr(val));
#else
    std::memcpy(ptr, &val, sizeof(val));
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
    return static_cast<s32>(callU32(target, std::forward<Args>(args)...));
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

[[maybe_unused]] inline bool isF32Inf(f32 val) {
    const u32 bits = std::bit_cast<u32>(val);
    return (bits << 1u) == 0xff000000u && (static_cast<s32>(bits) >> 30) != 0;
}

[[maybe_unused]] inline bool isF64Inf(f64 val) {
    const u64 bits = std::bit_cast<u64>(val);
    const u32 hi = static_cast<u32>(bits >> 32u);
    const u32 lo = static_cast<u32>(bits);
    return (hi << 1u) == 0xffe00000u && lo == 0u && (static_cast<s32>(hi) >> 30) != 0;
}

[[maybe_unused]] inline f32 u32ToF32WithBias(u32 val, u32 biasGlobalAddr) {
    const u64 rawBits = (0x43300000ull << 32u) | (val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(rawBits) - readGuestF64(biasGlobalAddr));
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 cap, u32 midVtbl, u32 finalVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, cap);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, midVtbl);
    *readPtr(strObj + 0x00u) = readGuestU8(kEmptyCStringAddr);
    writeU32(strObj + 0x04u, finalVtbl);
}

[[maybe_unused]] inline u8* initCallbackTask(u8* self, u32 nameVtbl, u32 taskVtbl, u32 workVtbl,
                                             u32 subBaseVtbl, u32 subDerivedVtbl) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0308ed04u, self);
    writePtr(self + 0x10u, self);
    writeU32(self + 0x18u, kSafeStringVtblAddr);
    writeU32(self + 0x14u, nameVtbl);
    callVoid(0x030a594cu, self + 0x1cu);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x50u, taskVtbl);
    writeU32(self + 0x28u, workVtbl);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x4cu, 0u);

    u8* const sub = self + 0x2cu;
    writeU32(sub + 0x0cu, 0u);
    writeU16(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, subBaseVtbl);
    writeU16(sub + 0x0au, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x00u, subDerivedVtbl);

    writeU32(self + 0x44u, 0u);
    return self;
}

} // namespace

namespace hk {

f64 approxAtan_04210f2c(f64 value) {
    const f32 c0 = readGuestF32(0x10417eb8u);
    const f32 one = readGuestF32(0x10417ebcu);
    const f32 halfPi = readGuestF32(0x10417ec0u);
    const f32 q0 = readGuestF32(0x10417ec4u);
    const f32 zero = readGuestF32(0x10417ec8u);
    const f32 smallThresh = readGuestF32(0x10417eccu);

    f64 x = value;
    u32 inverted = 0u;
    if (x < static_cast<f64>(zero)) {
        x = -x;
        if (x > static_cast<f64>(one)) {
            x = static_cast<f64>(static_cast<f32>(static_cast<f64>(one) / x));
            inverted = 1u;
        }
        if (!(x > static_cast<f64>(smallThresh))) {
            if (inverted == 0u) {
                return -x;
            }
            return static_cast<f64>(readGuestF32(0x10417ed0u));
        }

        const f32 x2 = static_cast<f32>(x * x);
        const f32 q1 = readGuestF32(0x10417ed4u);
        const f32 p0 = readGuestF32(0x10417ed8u);
        const f32 den0 = static_cast<f32>(x2 + q0);
        const f32 den1 = static_cast<f32>(
            std::fma(static_cast<f64>(den0), static_cast<f64>(x2), static_cast<f64>(q1)));
        const f32 den2 = static_cast<f32>(
            std::fma(static_cast<f64>(den1), static_cast<f64>(x2), static_cast<f64>(c0)));
        const f32 reduced = static_cast<f32>(x / static_cast<f64>(den2));
        const f32 p1 = readGuestF32(0x10417edcu);
        const f32 num0 = static_cast<f32>(
            std::fma(static_cast<f64>(p0), static_cast<f64>(x2), static_cast<f64>(p1)));
        const f32 p2 = readGuestF32(0x10417ee0u);
        const f32 num1 = static_cast<f32>(
            std::fma(static_cast<f64>(num0), static_cast<f64>(x2), static_cast<f64>(p2)));
        const f32 num2 = static_cast<f32>(
            std::fma(static_cast<f64>(num1), static_cast<f64>(x2), static_cast<f64>(c0)));
        const f32 approx = static_cast<f32>(num2 * reduced);
        if (inverted == 0u) {
            return static_cast<f64>(-approx);
        }
        return static_cast<f64>(static_cast<f32>(approx - halfPi));
    }

    if (x > static_cast<f64>(one)) {
        x = static_cast<f64>(static_cast<f32>(static_cast<f64>(one) / x));
        inverted = 1u;
    }
    if (!(x > static_cast<f64>(smallThresh))) {
        if (inverted == 0u) {
            return x;
        }
        return static_cast<f64>(halfPi);
    }

    const f32 x2 = static_cast<f32>(x * x);
    const f32 den0 = static_cast<f32>(x2 + q0);
    const f32 q1 = readGuestF32(0x10417ed4u);
    const f32 den1 = static_cast<f32>(
        std::fma(static_cast<f64>(den0), static_cast<f64>(x2), static_cast<f64>(q1)));
    const f32 den2 = static_cast<f32>(
        std::fma(static_cast<f64>(den1), static_cast<f64>(x2), static_cast<f64>(c0)));
    const f32 reduced = static_cast<f32>(x / static_cast<f64>(den2));
    const f32 p0 = readGuestF32(0x10417ed8u);
    const f32 p1 = readGuestF32(0x10417edcu);
    const f32 num0 = static_cast<f32>(
        std::fma(static_cast<f64>(p0), static_cast<f64>(x2), static_cast<f64>(p1)));
    const f32 p2 = readGuestF32(0x10417ee0u);
    const f32 num1 = static_cast<f32>(
        std::fma(static_cast<f64>(num0), static_cast<f64>(x2), static_cast<f64>(p2)));
    const f32 num2 = static_cast<f32>(
        std::fma(static_cast<f64>(num1), static_cast<f64>(x2), static_cast<f64>(c0)));
    const f32 approx = static_cast<f32>(num2 * reduced);
    if (inverted == 0u) {
        return static_cast<f64>(approx);
    }
    return static_cast<f64>(static_cast<f32>(halfPi - approx));
}

u8* initFrameHeap_042176dc(u8* bufferStart, u32 bufferSize, u32 optFlags) {
#if BOTW_GUEST_LAYOUT
    const u32 rawStart = guestAddr(bufferStart);
    const u32 startAddr = (rawStart + 3u) & ~3u;
    const u32 endAddr = (rawStart + bufferSize) & ~3u;
    if (endAddr < startAddr || (endAddr - startAddr) < 0x34u) {
        return nullptr;
    }
    u8* const heap = guestPtr(startAddr);
    u8* const endPtr = guestPtr(endAddr);
#else
    const uintptr_t rawStart = reinterpret_cast<uintptr_t>(bufferStart);
    const uintptr_t startAddr = (rawStart + 3u) & ~static_cast<uintptr_t>(3u);
    const uintptr_t endAddr = (rawStart + bufferSize) & ~static_cast<uintptr_t>(3u);
    if (endAddr < startAddr || (endAddr - startAddr) < 0x34u) {
        return nullptr;
    }
    u8* const heap = reinterpret_cast<u8*>(startAddr);
    u8* const endPtr = reinterpret_cast<u8*>(endAddr);
#endif

    if (heap != nullptr) {
        writeU32(heap + 0x00u, 0u);
        writeU32(heap + 0x04u, 0u);
        writeU32(heap + 0x08u, 0x1041a684u);
        writeU32(heap + 0x08u, 0x1041a694u);
        u8* const listHead = heap + 0x18u;
        u8* const sentinel = listHead + 0x04u;
        writeU32(listHead + 0x00u, 0u);
        writePtr(listHead + 0x08u, sentinel);
        writePtr(sentinel, sentinel);
        writeU32(heap + 0x08u, 0x1041a6a4u);
    }

    callVoid(0x04217c78u, heap, 0x46524d48u, heap + 0x34u, endPtr, optFlags);
    writeU32(heap + 0x2cu, readU32(heap + 0x10u));
    writeU32(heap + 0x28u, readU32(heap + 0x0cu));
    writeU32(heap + 0x30u, 0u);
    return heap;
}

u32 allocRenderTargetTex_03ae0be0(u8* self, u8* drawArg, u8* texDesc) {
    s32 targetMode = readS32(self + 0x6b0u);
    if (targetMode == 2 && readU32(self + 0x6c4u) != 0u) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readPtr(self + 0x6c4u));
        targetMode = readS32(self + 0x6b0u);
    }
    if (targetMode == 3 && readU32(self + 0x6c8u) != 0u) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readPtr(self + 0x6c8u));
    }

    s32 width = readS32(texDesc + 0x1cu);
    const u16 format = readU16(texDesc + 0x98u);
    if (width < 1) {
        width = 1;
    }
    const s32 minHeight = callS32(0x03a7e470u, texDesc);
    u8* const currentTexMgr = readGuestPtr(0x1047eb9cu);
    s32 height = readS32(texDesc + 0x20u);
    if (height < minHeight) {
        height = minHeight;
    }

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    botw::GuestLocal<std::array<u8, 1036>> logBuf{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1036d5f0u);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    u8* const createdTex = callPtr(0x03ac4ac0u, currentTexMgr, drawArg, nameStr.ptr()->data(),
                                   static_cast<u32>(format), width, height, 1u, 0u, 3u, 1u, 0u);
    if (createdTex == nullptr) {
        callVoid(0x03ae273cu, logBuf.ptr()->data(), guestPtr(0x1036d5fcu));
        return 0u;
    }

    callVoid(0x03a7ea04u, texDesc, drawArg, createdTex, 0u, 0u);
    const s32 modeAfter = readS32(self + 0x6b0u);
    if (modeAfter == 2) {
        writePtr(self + 0x6c4u, createdTex);
    } else if (modeAfter == 3) {
        writePtr(self + 0x6c8u, createdTex);
    } else {
        callVoid(0x03ac4e2cu, currentTexMgr, createdTex);
    }
    return 1u;
}

void dispatchShaderDraw_03ac6bf4(u8* drawCtx, u32 argA, u32 argB, const u8* vecA, const u8* vecB,
                                 const u8* vecC, const u8* vecD, u32 argE) {
    const u8* const shaderMgr = readGuestPtr(0x1047ed58u);
    u8* shaderProg = nullptr;
    if (readU32(shaderMgr + 0x14u) > 0x31u) {
        shaderProg = readPtr(readPtr(shaderMgr + 0x1cu) + 0xc4u);
    }
    callVoid(0x03a7ad10u, shaderProg, drawCtx, 1u);

    u32 slotCount = readU32(shaderProg + 0x30u);
    u8* slots = readPtr(shaderProg + 0x34u);
    u8* slotA = (slotCount < 0x0du) ? slots : (slots + 0x90u);
    if (readS32(slotA) != -1) {
        callVoid(0x03a788f8u, slotA, drawCtx, 4u, vecA);
        slotCount = readU32(shaderProg + 0x30u);
        slots = readPtr(shaderProg + 0x34u);
    }

    u8* slotB = (slotCount < 0x0eu) ? slots : (slots + 0x9cu);
    if (readS32(slotB) != -1) {
        callVoid(0x03a788f8u, slotB, drawCtx, 4u, vecB);
        slotCount = readU32(shaderProg + 0x30u);
        slots = readPtr(shaderProg + 0x34u);
    }

    u8* slotC = (slotCount > 0x0eu) ? (slots + 0xa8u) : slots;
    if (readS32(slotC) != -1) {
        callVoid(0x03a788f8u, slotC, drawCtx, 4u, vecC);
    }

    callVoid(0x03ac5a08u, drawCtx, shaderProg, argA, argB, vecD, argE);
}

u8* initEnvDebugNode_03ab7d38(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x66cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03abaf2cu, self);
    botw::GuestLocal<std::array<u8, 8>> nameA{};
    writeU32(nameA.ptr()->data() + 0x00u, 0x103698dcu);
    writeU32(nameA.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03ad3140u, self + 0x104u, nameA.ptr()->data(), 1u);

    writeU32(self + 0x124u, 0x10369a00u);
    writeU32(self + 0x1cu, 0x103699c0u);
    writeU32(self + 0xe8u, 0x103699e0u);
    writeU32(self + 0x290u, 0x103699f0u);

    u8* const paramBase = self + 0x294u;
    callVoid(0x03acfe58u, paramBase);
    writeU32(paramBase + 0x08u, 0x103694a8u);

    writeU32(self + 0x2a4u, 0u);
    writeU32(self + 0x2a8u, 0u);
    writeU32(self + 0x2acu, 0u);
    writeU32(self + 0x2b0u, 0u);
    writeU32(self + 0x2b4u, 0u);
    writeU32(self + 0x2b8u, 0u);

    callVoid(0x030c0928u, self + 0x2bcu);
    callVoid(0x030c0928u, self + 0x354u);
    callVoid(0x030c0928u, self + 0x3ecu);
    callVoid(0x03abd324u, self + 0x484u);

    botw::GuestLocal<std::array<u8, 8>> nameB{};
    writeU32(nameB.ptr()->data() + 0x00u, 0x103698e4u);
    writeU32(nameB.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03b3f408u, self + 0x290u, nameB.ptr()->data());
    return self;
}

u8* initTextureSamplerNode_03ac2994(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1a0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1036a258u);
    writeU32(self + 0x14u, 0x40u);
    callVoid(0x0420cbd8u, self + 0x18u, 4u, 0x38u, 0x03ac51f4u);
    writeU32(self + 0xf8u, 0u);
    writeU32(self + 0xfcu, 0u);
    callVoid(0x030bb49cu, self + 0x100u);
    callVoid(0x030bb49cu, self + 0x13cu);
    writeU32(self + 0x17cu, 0u);
    writeU32(self + 0x180u, 0u);
    writeU32(self + 0x178u, 0u);
    writeU32(self + 0x184u, 0u);
    writeU32(self + 0x188u, 0u);
    writeU32(self + 0x18cu, 0u);
    writeU16(self + 0x190u, 0u);
    writeU32(self + 0x194u, 0u);
    writeU32(self + 0x198u, 0u);
    writeU16(self + 0x19cu, 0u);
    writeU32(self + 0x14u, readU32(self + 0x14u) & 0xfffffdffu);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1036a20cu);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03b3f408u, self, nameStr.ptr()->data());
    return self;
}

void unlinkEmitterParticle_03b665dc(u8* listMgr, u8* node) {
    u8* nextNode = readPtr(node + 0x148u);
    u8* const prevNode = readPtr(node + 0x14cu);
    if (nextNode == nullptr && prevNode == nullptr && node[0x07] != 0u) {
        callVoid(0x03b664d8u, listMgr, node);
        return;
    }

    u8* const heads = listMgr + 0x78u;
    u32 bucketOff = static_cast<u32>(node[0x08]) * 4u;
    if (node == readPtr(heads + bucketOff)) {
        writePtr(heads + bucketOff, nextNode);
        bucketOff = static_cast<u32>(node[0x08]) * 4u;
        u8* const newHead = readPtr(heads + bucketOff);
        if (newHead != nullptr) {
            writeU32(newHead + 0x14cu, 0u);
            bucketOff = static_cast<u32>(node[0x08]) << 2u;
        }
        if (node == readPtr(listMgr + 0x178u + bucketOff)) {
            writeU32(listMgr + 0x178u + bucketOff, 0u);
            writeU32(node + 0x14cu, 0u);
            writeU32(node + 0x148u, 0u);
            return;
        }
    } else {
        if (node == readPtr(listMgr + 0x178u + bucketOff)) {
            writePtr(listMgr + 0x178u + bucketOff, prevNode);
            nextNode = readPtr(node + 0x148u);
        }
        if (nextNode != nullptr) {
            writePtr(nextNode + 0x14cu, prevNode);
        }
        if (prevNode != nullptr) {
            writePtr(prevNode + 0x148u, readPtr(node + 0x148u));
            writeU32(node + 0x14cu, 0u);
            writeU32(node + 0x148u, 0u);
            return;
        }
        callVoid(0x03b5b4e0u, guestPtr(0x103a66c0u));
    }

    writeU32(node + 0x14cu, 0u);
    writeU32(node + 0x148u, 0u);
}

u8* createAnimCurveByType_03bc37d0(const u8* curveDesc, u8* heap) {
    const u32 curveType = readU32(curveDesc);
    u8* curve = nullptr;
    if (curveType == 0u) {
        return nullptr;
    }

    u32 vtblAddr = 0u;
    if (curveType == 1u) {
        vtblAddr = 0x103d19a0u;
    } else if (curveType < 3u) {
        vtblAddr = 0x103d19c8u;
    } else if (curveType == 3u) {
        vtblAddr = 0x103d1950u;
    } else if (curveType == 4u) {
        vtblAddr = 0x103d1978u;
    } else {
        return nullptr;
    }

    curve = callPtr(0x0308e5a0u, 0x14u, heap, 4u);
    if (curve != nullptr) {
        callVoid(0x03bc342cu, curve);
        writeU32(curve + 0x10u, vtblAddr);
    }
    return curve;
}

void initBinarySectionTable_03ba6598(u8* table, const u8* binHeader, const u8* extraCounts) {
    writePtr(table + 0x00u, binHeader);
    writeU32(table + 0x2cu, 0u);
    writeU32(table + 0x14u, 0u);
    writeU32(table + 0x24u, 0u);
    writeU32(table + 0x28u, 0u);
    writeU32(table + 0x1cu, 0u);
    writeU32(table + 0x18u, 0u);
    writeU32(table + 0x10u, 0u);
    writeU32(table + 0x20u, 0u);
    writeU32(table + 0x0cu, 0u);
    writeU32(table + 0x08u, 0u);
    writeU32(table + 0x04u, 0u);

    const u32 count0 = readU32(binHeader + 0x04u);
    const u8* cursor = binHeader + 0x30u;
    if (count0 != 0u) {
        writePtr(table + 0x04u, cursor);
    }
    cursor += count0 * 4u;

    const u32 countExtra = readU32(extraCounts);
    if (countExtra != 0u) {
        writePtr(table + 0x08u, cursor);
    }
    cursor += countExtra * 4u;

    const u32 count2 = readU32(binHeader + 0x08u);
    if (count2 != 0u) {
        writePtr(table + 0x0cu, cursor);
    }
    cursor += count2 * 2u;
    if ((count2 & 1u) != 0u) {
        cursor += 2u;
    }

    if (count2 != 0u) {
        writePtr(table + 0x10u, cursor);
    }
    if (count2 != readU32(binHeader + 0x0cu)) {
        writePtr(table + 0x14u, cursor + count2 * 0x20u);
    }

    cursor = binHeader + readU32(binHeader + 0x2cu);
    const u32 count5 = readU32(binHeader + 0x14u);
    if (count5 != 0u) {
        writePtr(table + 0x18u, cursor);
    }
    cursor += count5 * 8u;

    const u32 count6 = readU32(binHeader + 0x18u);
    if (count6 != 0u) {
        writePtr(table + 0x1cu, cursor);
    }
    cursor += count6 * 0x0cu;

    const u32 count7 = readU32(binHeader + 0x1cu);
    if (count7 != 0u) {
        writePtr(table + 0x20u, cursor);
    }
    cursor += count7 * 0x18u;

    const u32 count8 = readU32(binHeader + 0x20u);
    if (count8 != 0u) {
        writePtr(table + 0x24u, cursor);
    }
    cursor += count8 * 0x10u;

    const u32 count9 = readU32(binHeader + 0x24u);
    if (count9 != 0u) {
        writePtr(table + 0x28u, cursor);
    }
    cursor += count9 * 0x14u;

    if (readU32(binHeader + 0x28u) != 0u) {
        writePtr(table + 0x2cu, cursor);
    }
}

void queryPlayerInputMask_02fcafbc(u8* outFlags) {
    writeU32(outFlags, 0u);
    u8* const worldMgr = readGuestPtr(0x10463f38u);
    if (worldMgr == nullptr) {
        return;
    }

    const u8* const player = callPtr(0x02d497c4u, worldMgr);
    if (player == nullptr) {
        return;
    }

    u8* const inputMgr = readGuestPtr(0x10463798u);
    u32 flags = 0u;
    if (callS32(0x02a2c608u, inputMgr, 1u) == 0) {
        flags = readU32(outFlags) & 0xfffffffeu;
        writeU32(outFlags, flags);
    } else {
        flags = readU32(outFlags) | 1u;
        writeU32(outFlags, flags);
    }

    if (callS32(0x02a2c608u, inputMgr, 0u) == 0) {
        flags = readU32(outFlags) & 0xfffffffdu;
        writeU32(outFlags, flags);
    } else {
        flags = readU32(outFlags) | 2u;
        writeU32(outFlags, flags);
    }

    u8 flag901 = player[0x901];
    if (flag901 == 0u || player[0x903] == 0u) {
        flags &= 0xfffffffbu;
        writeU32(outFlags, flags);
        flag901 = player[0x901];
    } else {
        flags |= 4u;
        writeU32(outFlags, flags);
        flag901 = player[0x901];
    }

    if (flag901 == 0u || player[0x902] == 0u) {
        writeU32(outFlags, flags & 0xfffffff7u);
        return;
    }
    writeU32(outFlags, flags | 8u);
}

u8* initSaveSlotCollection_02e9d410(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7b4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x7b0u, 0x1021b4c0u);
    callVoid(0x04211384u, self, 0x720u);
    callVoid(0x0420cbd8u, self, 0x0cu, 0x98u, 0x02ead4f8u);
    initFixedSafeString(self + 0x720u, 0x80u, 0x10218eacu, 0x10218edcu);
    writeU32(self + 0x7acu, 0xffffffffu);
    return self;
}

void updateControllerRemap_02ebac4c(u8* self, u32 mode, s32 skipApply) {
    u8* const mutex = self + 0x10u;
    callVoid(0x030bb668u, mutex);
    u8* const entry = self + 0x4cu;
    if (readU32(self + 0x54u) != 0u) {
        writeU32(self + 0x3813cu, mode);
        callVoid(0x02ec28d4u, readU32(entry + 0x04u), readU32(entry + 0x00u),
                 readU32(entry + 0x08u), readU32(entry + 0x0cu), 0x02eb2648u);
        if (mode == 0u) {
            const u32 cur = callU32(0x02e1ac2cu, 0u);
            callVoid(0x02e1ac3cu, (cur ^ 1u) & 0xffu, 0u);
        } else if (mode == 1u) {
            const u32 cur = callU32(0x02e1abecu, 0u);
            callVoid(0x02e1abfcu, (cur ^ 1u) & 0xffu, 0u);
        } else if (mode < 3u) {
            const u32 cur = callU32(0x02e1ac0cu, 0u);
            callVoid(0x02e1ac1cu, (cur ^ 1u) & 0xffu, 0u);
        } else if (mode == 3u) {
            const u32 cur = callU32(0x02e1abccu, 0u);
            callVoid(0x02e1abdcu, (cur ^ 1u) & 0xffu, 0u);
        }
        if (skipApply == 0) {
            callVoid(0x02eb2884u, self, entry);
            const u32 ctx = callU32(0x02eb3460u, self, entry);
            callVoid(0x02eb3764u, ctx, entry);
        }
    }
    callVoid(0x030bb69cu, mutex);
}

u8* initUiPauseMenuScreen_0303e5f4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1bf4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03008710u, self);
    writeU32(self + 0x0cu, 0x102581d8u);
    writeU32(self + 0xa8u, 0x102586b8u);
    writeU32(self + 0x10u, 0x102586a8u);
    writeU32(self + 0xa4u, 0x102586d0u);
    initFixedSafeString(self + 0x1b68u, 0x80u, 0x10258014u, 0x10258044u);
    return self;
}

void resolveLayoutTransform_02f57ef4(u8* self, u8* outTransform) {
    const s32 mode = callS32(0x02f51834u, self);
    const u32 tableOff = static_cast<u32>(mode) * 0x1cu;
    for (u32 off = 0u; off < 0x1cu; off += 4u) {
        writeU32(outTransform + off, readGuestU32(0x10469f60u + tableOff + off));
    }

    const u8* const sysMgr = readGuestPtr(0x1047ec78u);
    const u8* ptrSlot = readPtr(sysMgr + 0x24u);
    if (readU32(sysMgr + 0x20u) > 1u) {
        ptrSlot += 4u;
    }
    if (callS32(0x03ae4aa0u, readPtr(ptrSlot)) != 0) {
        if (mode == 0 || mode == 3) {
            if (callS32(0x02f518b4u, self) == 0) {
                writeF32(outTransform + 0x10u, -readF32(outTransform + 0x10u));
            }
        } else if ((mode == 1 || mode == 2 || mode == 4 || mode == 5) &&
                   callS32(0x02f518b4u, self) == 0) {
            writeF32(outTransform + 0x10u,
                     static_cast<f32>(readF32(outTransform + 0x10u) - readGuestF32(0x1022e970u)));
        }
    }
}

u8* initCallbackTaskA_02daca84(u8* self) {
    return initCallbackTask(self, 0x101e9290u, 0x101e92bcu, 0x101e92dcu, 0x101e9294u, 0x101e92ecu);
}

u32 dispatchNextAsyncJob_02ed1e1c(u8* self, u8* jobArg) {
    if (readS32(self + 0x154u) < 1) {
        return 0u;
    }
    u8* const linkNode = readPtr(self + 0x150u);
    if (linkNode == nullptr) {
        return 0u;
    }
    u8* const job = linkNode - 0x54u;
    if (job == nullptr) {
        return 0u;
    }

    const s32 state = readS32(self + 0x8cu);
    if (state == 0 || state == 2 || state == 4 || state == 6) {
        const u32 res = callU32(0x036028e0u, self, jobArg);
        callVoid(0x02ed1a68u, self);
        return res;
    }

    const u64 pair = callU64(0x02ed1da4u, readPtr(self + 0xbcu), readU32(job));
    if (static_cast<u32>(pair >> 32u) == 0u) {
        callVoid(0x02ed1a68u, self);
    } else {
        if (callS32(0x02ed1ddcu, static_cast<u32>(pair)) != 0) {
            return 0u;
        }
        callVoid(0x03060c60u, self + 0xa4u);
        callVoid(0x0308e808u, linkNode);
        writeS32(self + 0x154u, readS32(self + 0x154u) - 1);
        writePtr(job, readPtr(self + 0x158u));
        writePtr(self + 0x158u, job);
        if ((callU32(0x02ed1e0cu, readPtr(self + 0xbcu)) & 0xffu) == 1u) {
            return 0u;
        }
    }

    callVoid(0x03602954u, self, 0u);
    return callU32(0x036028e0u, self, jobArg);
}

void syncActorGrabState_02b3df20(u8* holder) {
    if (readPtr(holder) == nullptr) {
        return;
    }

    u8* const mutexA = readPtr(holder) + 0x198u;
    callVoid(0x030bb668u, mutexA);
    callVoid(0x030bb69cu, mutexA);

    u8* const target = readPtr(holder);
    u8* const mutexB = target + 0x198u;
    callVoid(0x030bb668u, mutexB);
    const u8 grabMode = target[0x248];
    callVoid(0x030bb69cu, mutexB);

    if (grabMode == 0u) {
        return;
    }
    if (grabMode == 1u) {
        if ((readU32(readPtr(holder) + 0x1d4u) & 0x41000u) == 0u && readS32(holder + 0x04u) == 0) {
            writeS32(holder + 0x04u, 1);
        }
    } else if (grabMode < 3u) {
        if ((readU32(readPtr(holder) + 0x1d4u) & 0x41000u) == 0u) {
            writeS32(holder + 0x04u, 3);
        }
    } else if (grabMode == 3u) {
        if ((readU32(readPtr(holder) + 0x1d4u) & 0x41000u) == 0u) {
            const s32 curState = readS32(holder + 0x04u);
            if (curState == 0 || curState == -1) {
                writeS32(holder + 0x04u, 2);
            }
        }
    }
}

u8* initControllerDeviceEntry_02ec2b04(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x68u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initFixedSafeString(self, 0x40u, 0x1021bf08u, 0x1021bf38u);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x5cu, 0xffffffffu);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x50u, 0u);
    self[0x60] = 0u;
    writeU32(self + 0x4cu, 0u);
    return self;
}

u8* initActorStatusEntry_02ef7858(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0xffffffffu);
    writeU32(self + 0x08u, 0xffffffffu);
    writeU32(self + 0x5cu, 0x10221844u);
    writeU32(self + 0x00u, 0u);
    initFixedSafeString(self + 0x10u, 0x40u, 0x1022125cu, 0x1022128cu);
    return self;
}

void updateShaderSlotIndex_0328b648(u8* self, const u8* idxPtr) {
    if (self[0x554] == 0u) {
        return;
    }

    const u32 idx = readU32(idxPtr);
    if (idx >= 0x10u) {
        return;
    }

    u8* const model = readPtr(self + 0x330u);
    writeU32(self + 0x54cu, idx);
    if (model == nullptr) {
        return;
    }
    u8* const matGroup = readPtr(model + 0xa4u);
    if (matGroup == nullptr) {
        return;
    }
    s32 matCount = readS32(matGroup + 0x30u);
    if (matCount <= 1) {
        return;
    }

    u8* const baseSlots = readPtr(matGroup + 0x34u);
    u8* slotLast = baseSlots;
    if (static_cast<u32>(matCount - 1) < static_cast<u32>(matCount)) {
        slotLast = baseSlots + static_cast<u32>(matCount - 1) * 0x1cu;
    }
    if ((readS32(slotLast) >> 16) != -1 && readS16(slotLast + 0x02u) != -1) {
        callVoid(0x03989e78u, matGroup, static_cast<f64>(u32ToF32WithBias(idx, 0x102a1900u)),
                 static_cast<u32>(matCount - 1));
        matCount = readS32(matGroup + 0x30u);
    }

    u8* const baseSlots2 = readPtr(matGroup + 0x34u);
    u8* slotPrev = baseSlots2;
    if (static_cast<u32>(matCount - 2) < static_cast<u32>(matCount)) {
        slotPrev = baseSlots2 + static_cast<u32>(matCount - 2) * 0x1cu;
    }
    if ((readS32(slotPrev) >> 16) != -1 && readS16(slotPrev + 0x02u) != -1) {
        callVoid(0x03989e78u, matGroup,
                 static_cast<f64>(u32ToF32WithBias(readU32(self + 0x54cu), 0x102a1900u)),
                 static_cast<u32>(matCount - 2));
    }

    callVoid(0x03985574u, model, model, 2u);
}

u8* initPhysicsShapeHolder_038c38a4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x78u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x10332268u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x04211384u, self + 0x0cu, 0x54u);
    callVoid(0x038c37b4u, self + 0x0cu);
    callVoid(0x04211384u, self + 0x60u, 0x0cu);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x74u, 0u);

    const u32 cA = readGuestU32(0x10332284u);
    const u32 cB = readGuestU32(0x10332234u);
    writeU32(self + 0x24u, readGuestU32(0x1033228cu));
    writeU32(self + 0x1cu, cA);
    const u32 cC = readGuestU32(0x10332230u);
    writeU32(self + 0x14u, cB);
    writeU32(self + 0x10u, cC);
    const u32 cD = readGuestU32(0x10332288u);
    writeU32(self + 0x0cu, cB);
    writeU32(self + 0x20u, cD);
    writeU32(self + 0x28u, cB);
    writeU32(self + 0x48u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x4cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x50u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x18u, cB);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x54u, 0x800u);
    return self;
}

u8* initBehaviorCallback_03532b10(u8* self, const u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x184u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, readU32(params + 0x00u));
    self[0x04] = 0u;
    writeU32(self + 0x00u, 0x102d9698u);

    botw::GuestLocal<std::array<u8, 4>> localArg{};
    writeU32(localArg.ptr()->data(), readU32(params + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, localArg.ptr()->data());
    writeU32(self + 0x00u, 0x102d9710u);
    writeU32(self + 0x0cu, 0x102d9788u);

    writeU32(self + 0x134u, 0u);
    const f64 initVal = static_cast<f64>(readGuestF32(0x102d9814u));
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x0cu, 0x102d98ccu);
    writeU32(self + 0x00u, 0x102d9844u);

    botw::GuestLocal<std::array<u8, 4>> zeroWord{};
    writeU32(zeroWord.ptr()->data(), 0u);
    callVoid(0x03bb5df0u, initVal, self + 0x13cu, zeroWord.ptr()->data());

    writeU32(self + 0x160u, 0u);
    writeU32(self + 0x164u, 0u);
    writeU32(self + 0x168u, 0u);
    writeU32(self + 0x16cu, 0u);
    writeU32(self + 0x170u, 0u);
    const u32 defaultFloat = readGuestU32(0x102d9810u);
    writeU32(self + 0x17cu, 0u);
    writeU32(self + 0x178u, defaultFloat);
    writeU32(self + 0x174u, defaultFloat);
    writeU32(self + 0x180u, 0xffffffffu);
    callVoid(0x03532a30u, self, params);
    return self;
}

u8* createShaderParamNode_0392e27c(u16 paramId, const u8* desc) {
    u8* const node = callPtr(0x0308e5a0u, 0x88u, readPtr(desc + 0x04u), 4u);
    if (node == nullptr) {
        return nullptr;
    }

    const u16 subId = static_cast<u16>(readU32(desc + 0x0cu));
    writeU16(node + 0x02u, subId);
    writeU16(node + 0x00u, paramId);
    writeU32(node + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, node + 0x04u);

    u8* const inner = node + 0x28u;
    writeU32(node + 0x24u, 0x1033ac0cu);
    callVoid(0x03ad417cu, inner);
    writeU32(inner + 0x20u, 0x1033ac0cu);
    writeU32(inner + 0x24u, 0u);
    writeU32(inner + 0x28u, 0u);

    writeU32(node + 0x54u, 0x1033af20u);
    callVoid(0x03ad4ed0u, node + 0x58u);

    u8* const param = node + 0x74u;
    writeU32(node + 0x70u, 0x1033abc4u);
    callVoid(0x03acfe58u, param);
    writeU32(param + 0x08u, 0x1033ab34u);
    writeU32(param + 0x10u, kSafeStringVtblAddr);
    writeU32(param + 0x0cu, kEmptyCStringAddr);
    writeU32(node + 0x54u, 0x1033ac9cu);
    return node;
}

bool checkCollisionLayerMask_034b9ba8(const u8* self, u32 layerA, u32 layerB) {
    if (self[0x10c] != 0u) {
        return false;
    }

    if ((layerB & 0x80000000u) == 0u) {
        const u32 groupB = (layerB >> 16u) & 0x3ffu;
        const u32 groupA = (layerA >> 18u) & 0x3ffu;
        if (groupA == groupB) {
            if (groupB > 0x0fu) {
                return false;
            }
        } else if ((groupA != 0u && groupA < 0x10u) || (groupB != 0u && groupB < 0x10u)) {
            return false;
        }
        return ((layerA & 0x1ffffu) & std::rotl(1u, static_cast<s32>(layerB & 0x1fu))) != 0u;
    }

    if (((layerA & 0x1ffffu) & (1u << ((layerB >> 25u) & 0x1fu))) == 0u) {
        return false;
    }
    if ((((layerA >> 17u) & 1u) & (layerB & 1u)) != 0u) {
        return false;
    }
    return ((1u << (layerA >> 28u)) & ((layerB >> 8u) & 0xffffu)) == 0u;
}

u8* initModelResourceNode_033ef494(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7ccu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102bebd0u);
    writeU32(self + 0x04u, 0xc00u);
    const u32 defaultFloat = readGuestU32(0x102beb6cu);
    writeU32(self + 0x0cu, defaultFloat);
    writeU32(self + 0x08u, defaultFloat);
    writeU32(self + 0x10u, defaultFloat);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);

    callVoid(0x03a82f34u, self + 0x20u);
    callVoid(0x03a75964u, self + 0x19cu);
    callVoid(0x03a7732cu, self + 0x1dcu);
    callVoid(0x030c3ef8u, self + 0x334u);
    writeU32(self + 0x34cu, 0u);
    callVoid(0x03a83618u, self + 0x350u);

    u8* const nodeA = self + 0x37cu;
    callVoid(0x03a4d9f4u, nodeA);
    writeU32(nodeA + 0x18u, 0x102beb00u);

    u8* const nodeB = self + 0x398u;
    callVoid(0x03a4d9f4u, nodeB);
    writeU32(nodeB + 0x18u, 0x102beb10u);

    callVoid(0x03a84854u, self + 0x3b4u);
    callVoid(0x03a756f4u, self + 0x510u);
    callVoid(0x03a840fcu, self + 0x530u);
    callVoid(0x03abd324u, self + 0x5e4u);
    return self;
}

u32 updateCameraTriggerState_031ea0dc(u8* self, s32 enable) {
    const u32 oldFlags = readU32(self + 0x10cu);
    u32 newFlags = 0u;
    u32 flagBit = 0u;
    if (enable == 0) {
        newFlags = oldFlags & 0xfffdffffu;
        writeU32(self + 0x10cu, newFlags);
        flagBit = (newFlags >> 12u) & 1u;
        writeU16(self + 0x104u, 0u);
    } else {
        newFlags = oldFlags | 0x20000u;
        writeU32(self + 0x10cu, newFlags);
        flagBit = oldFlags & 0x1000u;
        writeU16(self + 0x104u, 0u);
    }

    if (flagBit == 0u && ((newFlags >> 16u) & 1u) == 0u) {
        u32 ready = 1u;
        if (((newFlags >> 13u) & 1u) != 1u) {
            if (callS32(0x031e9350u, self) != 0) {
                if (((readU32(self + 0x10cu) >> 12u) & 1u) != 0u) {
                    return 1u;
                }
                callVoid(0x031e9924u, self, enable);
                writeU32(self + 0x10cu, readU32(self + 0x10cu) | 0x2000u);
            }
            ready = (readU32(self + 0x10cu) >> 13u) & 1u;
            writeU16(self + 0x104u, readU16(self + 0x104u) | 0x200u);
        }
        if (ready == 0u || callS32(0x031e9a90u, self, enable) == 0) {
            return 0u;
        }
    } else if (readU32(self + 0x100u) != 0u) {
        callVoid(0x034eedf4u, readPtr(self + 0x100u), 3u);
        writeU32(self + 0x100u, 0u);
        return 1u;
    }
    return 1u;
}

u8* initPhysicsParamEntry_034ced58(u8* self, const u8* namePtr, u32 paramA, u32 paramB,
                                   u32 paramC) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, kSafeStringVtblAddr);
    writeU32(self + 0x00u, readU32(namePtr));
    writeU32(self + 0x30u, 0x102cd018u);
    writeU32(self + 0x08u, 0u);

    callVoid(0x04211384u, self + 0x0cu, 8u);
    callVoid(0x0420cbd8u, self + 0x0cu, 2u, 4u, 0x034cf37cu);
    callVoid(0x04211384u, self + 0x14u, 8u);
    callVoid(0x0420cbd8u, self + 0x14u, 2u, 4u, 0x034cf37cu);

    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x1cu, paramA);
    writeU32(self + 0x24u, paramC);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, paramB);
    writeU32(self + 0x30u, 0x102cd034u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

void copyModelRenderFlags_0339f71c(u8* self, u8* srcObj) {
    if (srcObj != nullptr) {
        u32 dstFlags = readU32(self + 0x364u);
        if (((readU32(srcObj + 0x364u) >> 5u) & 1u) == 0u) {
            dstFlags &= 0xffffffdfu;
        } else {
            dstFlags |= 0x20u;
        }
        writeU32(self + 0x364u, dstFlags);

        const u32 srcFlags = readU32(srcObj + 0x364u);
        u8* const dstModel = readPtr(self + 0x330u);
        if ((srcFlags & 1u) == 0u) {
            writeU32(self + 0x364u, dstFlags & 0xfffffffeu);
        } else {
            writeU32(self + 0x364u, dstFlags | 1u);
        }
        u8* const srcModel = readPtr(srcObj + 0x330u);

        if (dstModel != nullptr && srcModel != nullptr) {
            const u32 val = callU32(0x03985be8u, srcModel);
            callVoid(0x03985b84u, dstModel, val);
            const u32 srcGroup = callU32(0x033962a8u, srcObj);
            const u32 dstGroup = callU32(0x033962a8u, self);
            if (dstGroup != srcGroup) {
                callVoid(0x03986fa4u, dstModel, srcGroup, 0xffffffffu);
            }
        }
        return;
    }

    u8* const dstModel = readPtr(self + 0x330u);
    writeU32(self + 0x364u, readU32(self + 0x364u) & 0xffffffdeu);
    if (dstModel == nullptr) {
        return;
    }
    callVoid(0x03985a50u, dstModel, 1u, 0u);
    if (callU32(0x033962a8u, self) != 0u) {
        callVoid(0x03986fa4u, dstModel, 0u, 0xffffffffu);
    }
}

u8* initPhysicsShapePair_034ceb10(u8* self, const u8* namePtr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x68u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x44u, 0x102ccff8u);
    callVoid(0x04211384u, self, 8u);
    callVoid(0x0420cbd8u, self, 2u, 4u, 0x034cecbcu);
    callVoid(0x030bb710u, self + 0x08u, 0u, 2u);

    writeU32(self + 0x4cu, kSafeStringVtblAddr);
    writeU32(self + 0x48u, readU32(namePtr));
    writeU32(self + 0x44u, 0x102cd008u);

    u8* const listNode = self + 0x50u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x0cu, 0xffffffffu);

    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x5cu, 8u);
    return self;
}

u8* initColorTargetEntry_03572f28(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 c0 = readGuestU32(0x102e3c74u);
    const u32 c1 = readGuestU32(0x102e3c78u);
    const u32 c2 = readGuestU32(0x102e3c7cu);
    writeU32(self + 0x04u, c1);
    writeU32(self + 0x0cu, c1);
    writeU32(self + 0x08u, c0);
    writeU32(self + 0x00u, c0);
    writeU32(self + 0x10u, c2);
    initFixedSafeString(self + 0x14u, 0x30u, 0x102e3c80u, 0x102e3cb0u);
    self[0x50] = 0u;
    return self;
}

u8* initCallbackTaskB_031ffca8(u8* self) {
    return initCallbackTask(self, 0x1029674cu, 0x10296778u, 0x10296798u, 0x10296750u, 0x102967a8u);
}

u8* initBoneTracker_034a1700(u8* self, u32 initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xdcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0349ebacu, self, initArg);
    writeU32(self + 0x0cu, 0x102cb260u);
    callVoid(0x034a1664u, self + 0x10u);

    u8* const arrayObj = self + 0x4cu;
    writeU32(self + 0x48u, 0u);
    writeU32(arrayObj + 0x04u, 0u);
    writeU32(arrayObj + 0x00u, 0u);
    writeU32(arrayObj + 0x08u, 0u);
    callVoid(0x0308ea24u, arrayObj, 8u, arrayObj + 0x0cu);

    const u32 cA = readGuestU32(0x102cb240u);
    const u32 cB = readGuestU32(0x102cb088u);
    writeU32(self + 0x84u, cB);
    writeU32(self + 0x8cu, cA);
    writeU32(self + 0x7cu, cB);
    writeU32(self + 0x90u, cB);
    writeU32(self + 0x78u, cB);
    writeU32(self + 0x80u, cB);
    writeU32(self + 0x88u, cB);
    writeU32(self + 0x94u, 0u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x9cu, readGuestU32(0x102cb090u));
    callVoid(0x030bb49cu, self + 0xa0u);
    return self;
}

void handleControllerEvent_03517888(u8* self, const u8* eventDesc) {
    const u32 eventId = readU32(eventDesc + 0x08u);
    if (eventId < 0x0du) {
        if (eventId == 5u) {
            writeU32(self + 0x70u, 0u);
        } else if (eventId == 0x0bu) {
            u8* const listener = readPtr(self + 0x64u);
            if (listener != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> payload{};
                writeU32(payload.ptr()->data(), 1u);
                callVoid(0x035300d0u, listener, payload.ptr()->data(), 0u);
            }
        } else if (eventId == 0x0cu) {
            u8* const listener = readPtr(self + 0x64u);
            if (listener != nullptr) {
                botw::GuestLocal<std::array<u8, 4>> payload{};
                writeU32(payload.ptr()->data(), 2u);
                callVoid(0x035300d0u, listener, payload.ptr()->data(), 0u);
            }
        }
    } else if (eventId == 0x0du) {
        u8* const listener = readPtr(self + 0x64u);
        if (listener != nullptr) {
            botw::GuestLocal<std::array<u8, 4>> payload{};
            writeU32(payload.ptr()->data(), 3u);
            callVoid(0x035300d0u, listener, payload.ptr()->data(), 0u);
        }
    } else if (eventId == 0x10u) {
        writeU32(self + 0x68u, 0u);
    } else if (eventId == 0x11u) {
        writeU32(self + 0x6cu, 0u);
    }
}

u8* initResourceTaskObj_037d2d50(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x224u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x220u, 0x1031cfecu);
    writeU32(self + 0x00u, 0x1031ce38u);
    writeU32(self + 0x04u, 0x1031cdc8u);
    u8* const inner = self + 0x08u;
    writePtr(inner + 0x04u, self);
    writeU32(inner + 0x0cu, 0u);
    writeU32(inner + 0x00u, 0x1031cf68u);
    writeU32(inner + 0x08u, 0u);
    callVoid(0x03625d84u, self + 0x18u, self + 0x04u, guestPtr(0x10580488u));
    writeU32(self + 0x00u, 0x1031cea8u);
    writeU32(self + 0x2cu, 0u);
    callVoid(0x030c3ef8u, self + 0x30u);
    callVoid(0x0308f114u, self + 0x50u);
    writeU32(self + 0x21cu, 0u);
    return self;
}

void updateShaderMatScale_03376f3c(f64 value, [[maybe_unused]] u32 unusedArg, const u8* holder,
                                   s32 useAltRange) {
    u8* const target = readPtr(holder);
    if (target == nullptr) {
        return;
    }

    const u32 expectedId = readU32(holder + 0x04u);
    if (readU32(target + 0x0cu) != expectedId) {
        return;
    }

    const f32 minVal = readGuestF32(0x102b69dcu);
    const f32 maxVal = readGuestF32(0x102b69f8u);
    f32 scale = maxVal;

    if (useAltRange == 0) {
        const f32 denom = readGuestF32(0x1046dde0u);
        if (denom > minVal) {
            const f32 base = readGuestF32(0x1046dddcu);
            scale = static_cast<f32>(static_cast<f32>(value - static_cast<f64>(base)) / denom);
        }
        if (scale < minVal) {
            scale = static_cast<f32>(minVal * minVal);
        } else {
            if (scale > maxVal) {
                scale = maxVal;
            }
            scale = static_cast<f32>(scale * scale);
        }
        const f32 floorVal = readGuestF32(0x1046dde4u);
        if (scale < floorVal) {
            scale = floorVal;
        }
        if (readU32(target + 0x0cu) != expectedId) {
            return;
        }
    } else {
        const f32 denom = readGuestF32(0x1046ddf0u);
        if (denom > minVal) {
            const f32 base = readGuestF32(0x1046dddcu);
            scale = static_cast<f32>(static_cast<f32>(value - static_cast<f64>(base)) / denom);
        }
        if (scale < minVal) {
            scale = static_cast<f32>(minVal * minVal);
        } else {
            if (scale > maxVal) {
                scale = maxVal;
            }
            scale = static_cast<f32>(scale * scale);
        }
        const f32 floorVal = readGuestF32(0x1046ddf4u);
        if (scale < floorVal) {
            scale = floorVal;
        }
        if (readU32(target + 0x0cu) != expectedId) {
            return;
        }
    }

    if (!(scale >= 0.0f)) {
        scale = minVal;
    }
    writeF32(target + 0x58u, scale);
    writeU16(target + 0x54u, readU16(target + 0x54u) | 1u);
    writeU16(target + 0x56u, readU16(target + 0x56u) | 1u);
}

u8* initAnimNameBinding_035fd3dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x80u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    self[0x14] = 1u;
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, 0x102f7a08u);
    self[0x15] = 0u;
    initFixedSafeString(self + 0x20u, 0x40u, 0x102f78b0u, 0x102f78e0u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x70u, 0xffffffffu);
    writeU32(self + 0x6cu, 0xffffffffu);
    writeU32(self + 0x7cu, readGuestU32(0x102f79b0u));
    writeU32(self + 0x74u, 0xffffffffu);
    return self;
}

void refreshActorEquipmentState_031438e0([[maybe_unused]] u8* self, u8* actor) {
    if (readU32(actor + 0x24u) != 0u || ((readU32(actor) >> 2u) & 1u) != 0u) {
        callVoid(0x0313b83cu, actor, 0u);
    }

    if (callS32(0x0313b6a8u, actor) != 0) {
        u8* const equipMgr = readGuestPtr(0x1047c318u);
        callVoid(0x037c6670u, equipMgr, actor);
        callVoid(0x037c446cu, equipMgr, actor, 0u);
    }

    if (((actor[0x0a] >> 4u) & 1u) != 0u && callS32(0x0339aa80u, actor) != 0) {
        actor[0x0a] &= 0xefu;
    }

    u8* const subObj = readPtr(actor + 0x28u);
    if (subObj != nullptr &&
        (callS32(0x0313dde0u, subObj, 0u) != 0 || callS32(0x0313dde0u, subObj, 9u) != 0)) {
        callVoid(0x0313b9c4u, actor);
    }

    const u32 tag = callU32(0x031378ecu, actor);
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), tag, 0xd53a8775u) != 0 &&
        readPtr(actor + 0x28u) != nullptr &&
        callS32(0x0313dc30u, readPtr(actor + 0x28u) + 0x20u, 0u) != 0) {
        writeU16(actor + 0x06u, readU16(actor + 0x06u) | 0x8000u);
    }
}

void enqueuePooledRequest_0356c3a4(u8* self, u8* reqTarget, s32 highPriority) {
    u8* const mutex = self + 0x81cu;
    callVoid(0x030bb668u, mutex);

    if (readS32(self + 0x0cu) < readS32(self + 0x18u)) {
        u8* node = readPtr(self + 0x10u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0x04u, 0x18u);
            writeS32(self + 0x0cu, readS32(self + 0x0cu) + 1);
        } else {
            writePtr(self + 0x10u, readPtr(node));
            writeU32(node + 0x00u, 0u);
            writeU32(node + 0x04u, 0u);
            node[0x14] = 0u;
            writeU32(node + 0x18u, 0u);
            writeU32(node + 0x1cu, 0u);
            callVoid(0x0308e7e8u, self + 0x04u, node + 0x18u);
            writeS32(self + 0x0cu, readS32(self + 0x0cu) + 1);
        }

        if (node != nullptr) {
            writePtr(node + 0x00u, reqTarget);
            writeU32(node + 0x04u, (reqTarget != nullptr) ? readU32(reqTarget + 0x0cu) : 0u);
            if (highPriority != 0) {
                node[0x14] |= 1u;
                callVoid(0x030bb69cu, mutex);
                return;
            }
            node[0x14] &= 0xfeu;
        }
    }

    callVoid(0x030bb69cu, mutex);
}

u32 queryActorStateBit_0370f0d8(u8* self, [[maybe_unused]] u32 unusedArg, u32 bitIdx) {
    if (callS32(0x0370f0ccu, self, bitIdx) == 0) {
        return 0u;
    }

    if (bitIdx == 6u) {
        const u8* const subA = readPtr(self + 0xa4u);
        if (subA != nullptr) {
            const u8* const subB = readPtr(subA + 0x3b0u);
            if (subB != nullptr && (readU32(subB + 0x0cu) & 2u) == 0u) {
                return 1u;
            }
        }
        return 0u;
    }

    if (bitIdx == 0u) {
        u8* const subA = readPtr(self + 0xa4u);
        if (subA != nullptr) {
            return callU32(0x0339a0d0u, subA);
        }
        return 0u;
    }

    if (bitIdx == 0x19u) {
        u8* const subA = readPtr(self + 0xa4u);
        if (subA != nullptr) {
            return callU32(0x0339a164u, subA);
        }
        return 0u;
    }

    const u8* const bitset = callPtr(0x0370f098u, self, 0u);
    if (bitset == nullptr) {
        return 0u;
    }

    const u64 mask = 1ull << (bitIdx & 0x3fu);
    return (readU64(bitset) & mask) != 0ull ? 1u : 0u;
}

u8* initAudioChannelRack_03788a8c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2fcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    self[0x00] = 0u;
    self[0x01] = 0u;
    initFixedSafeString(self + 0x04u, 0x40u, 0x10318b0cu, 0x10318b3cu);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x54u, 0u);
    callVoid(0x0420cbd8u, self + 0x58u, 8u, 0x4cu, 0x0378850cu);
    writeU32(self + 0x2d8u, 0u);
    callVoid(0x034ebc10u, self + 0x2dcu);
    writeU32(self + 0x2f8u, 0u);
    return self;
}

BOTW_EXPORT(0x04210f2c, &hk::approxAtan_04210f2c);
BOTW_EXPORT(0x042176dc, &hk::initFrameHeap_042176dc);
BOTW_EXPORT(0x03ae0be0, &hk::allocRenderTargetTex_03ae0be0);
BOTW_EXPORT(0x03ac6bf4, &hk::dispatchShaderDraw_03ac6bf4);
BOTW_EXPORT(0x03ab7d38, &hk::initEnvDebugNode_03ab7d38);
BOTW_EXPORT(0x03ac2994, &hk::initTextureSamplerNode_03ac2994);
BOTW_EXPORT(0x03b665dc, &hk::unlinkEmitterParticle_03b665dc);
BOTW_EXPORT(0x03bc37d0, &hk::createAnimCurveByType_03bc37d0);
BOTW_EXPORT(0x03ba6598, &hk::initBinarySectionTable_03ba6598);
BOTW_EXPORT(0x02fcafbc, &hk::queryPlayerInputMask_02fcafbc);
BOTW_EXPORT(0x02e9d410, &hk::initSaveSlotCollection_02e9d410);
BOTW_EXPORT(0x02ebac4c, &hk::updateControllerRemap_02ebac4c);
BOTW_EXPORT(0x0303e5f4, &hk::initUiPauseMenuScreen_0303e5f4);
BOTW_EXPORT(0x02f57ef4, &hk::resolveLayoutTransform_02f57ef4);
BOTW_EXPORT(0x02daca84, &hk::initCallbackTaskA_02daca84);
BOTW_EXPORT(0x02ed1e1c, &hk::dispatchNextAsyncJob_02ed1e1c);
BOTW_EXPORT(0x02b3df20, &hk::syncActorGrabState_02b3df20);
BOTW_EXPORT(0x02ec2b04, &hk::initControllerDeviceEntry_02ec2b04);
BOTW_EXPORT(0x02ef7858, &hk::initActorStatusEntry_02ef7858);
BOTW_EXPORT(0x0328b648, &hk::updateShaderSlotIndex_0328b648);
BOTW_EXPORT(0x038c38a4, &hk::initPhysicsShapeHolder_038c38a4);
BOTW_EXPORT(0x03532b10, &hk::initBehaviorCallback_03532b10);
BOTW_EXPORT(0x0392e27c, &hk::createShaderParamNode_0392e27c);
BOTW_EXPORT(0x034b9ba8, &hk::checkCollisionLayerMask_034b9ba8);
BOTW_EXPORT(0x033ef494, &hk::initModelResourceNode_033ef494);
BOTW_EXPORT(0x031ea0dc, &hk::updateCameraTriggerState_031ea0dc);
BOTW_EXPORT(0x034ced58, &hk::initPhysicsParamEntry_034ced58);
BOTW_EXPORT(0x0339f71c, &hk::copyModelRenderFlags_0339f71c);
BOTW_EXPORT(0x034ceb10, &hk::initPhysicsShapePair_034ceb10);
BOTW_EXPORT(0x03572f28, &hk::initColorTargetEntry_03572f28);
BOTW_EXPORT(0x031ffca8, &hk::initCallbackTaskB_031ffca8);
BOTW_EXPORT(0x034a1700, &hk::initBoneTracker_034a1700);
BOTW_EXPORT(0x03517888, &hk::handleControllerEvent_03517888);
BOTW_EXPORT(0x037d2d50, &hk::initResourceTaskObj_037d2d50);
BOTW_EXPORT(0x03376f3c, &hk::updateShaderMatScale_03376f3c);
BOTW_EXPORT(0x035fd3dc, &hk::initAnimNameBinding_035fd3dc);
BOTW_EXPORT(0x031438e0, &hk::refreshActorEquipmentState_031438e0);
BOTW_EXPORT(0x0356c3a4, &hk::enqueuePooledRequest_0356c3a4);
BOTW_EXPORT(0x0370f0d8, &hk::queryActorStateBit_0370f0d8);
BOTW_EXPORT(0x03788a8c, &hk::initAudioChannelRack_03788a8c);

} // namespace hk
