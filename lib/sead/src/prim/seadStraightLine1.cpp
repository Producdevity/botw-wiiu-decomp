#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u64>>(addr);
#else
    (void)addr;
    return 0ull;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] constexpr std::array<u8, 47> kVecElementSelectors = {
    0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 1, 0,
    0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1,
};

[[maybe_unused]] constexpr std::array<u8, 94> kMatrixFloatSelectors = {
    0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1,
};

[[maybe_unused]] constexpr std::array<u8, 94> kMatrixDoubleSelectors = {
    0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
};

[[maybe_unused]] constexpr std::array<u8, 72> kGfxDefaultFloatSelectors = {
    0, 0, 0, 2, 2, 4, 2, 2, 2, 0, 1, 0, 2, 3, 2, 2, 2, 2, 0, 1, 1, 3, 3, 4,
    2, 2, 2, 0, 0, 1, 3, 2, 5, 2, 2, 2, 1, 0, 1, 2, 2, 3, 2, 2, 2, 1, 1, 1,
    2, 3, 5, 2, 2, 2, 1, 1, 0, 3, 3, 4, 2, 2, 2, 1, 0, 0, 3, 2, 5, 2, 2, 2,
};

struct HalfUniformMapping {
    u8 srcFloatIdx;
    u8 dstByteOff;
};

[[maybe_unused]] constexpr std::array<HalfUniformMapping, 16> kExtraHalfUniforms = {{
    {2u, 0x20u},
    {3u, 0x30u},
    {4u, 0x40u},
    {5u, 0x50u},
    {8u, 0x24u},
    {9u, 0x34u},
    {10u, 0x44u},
    {11u, 0x54u},
    {14u, 0x28u},
    {15u, 0x38u},
    {16u, 0x48u},
    {17u, 0x58u},
    {20u, 0x2cu},
    {21u, 0x3cu},
    {22u, 0x4cu},
    {23u, 0x5cu},
}};

[[maybe_unused]] constexpr std::array<HalfUniformMapping, 8> kBaseHalfUniforms = {{
    {0u, 0x00u},
    {1u, 0x10u},
    {6u, 0x04u},
    {7u, 0x14u},
    {12u, 0x08u},
    {13u, 0x18u},
    {18u, 0x0cu},
    {19u, 0x1cu},
}};

} // namespace

namespace sead {

void initSeadMathIntAndFloatConstants() {
    for (u32 i = 0u; i < 47u; ++i) {
        const u32 val = static_cast<u32>(kVecElementSelectors[i]);
        writeGuestU32(0x10549c38u + i * 4u, val);
        writeGuestU32(0x10549cf4u + i * 4u, val);
    }

    const u32 f32ZeroBits = readGuestU32(0x102630c0u);
    const u32 f32OneBits = readGuestU32(0x102630c4u);
    const u64 f64ZeroBits = readGuestU64(0x102630c8u);
    const u64 f64OneBits = readGuestU64(0x102630d0u);

    for (u32 i = 0u; i < 47u; ++i) {
        writeGuestU32(0x10549db0u + i * 4u,
                      kVecElementSelectors[i] != 0u ? f32OneBits : f32ZeroBits);
        writeGuestU64(0x10549e70u + i * 8u,
                      kVecElementSelectors[i] != 0u ? f64OneBits : f64ZeroBits);
    }
}

void initSeadMathScalarAndDoubleConstants() {
    const u32 f32ZeroBits = readGuestU32(0x10263090u);
    const u32 f32OneBits = readGuestU32(0x10263094u);
    const u64 f64ZeroBits = readGuestU64(0x10263098u);
    const u64 f64OneBits = readGuestU64(0x102630a0u);

    for (u32 i = 0u; i < 94u; ++i) {
        writeGuestU32(0x1054979cu + i * 4u,
                      kMatrixFloatSelectors[i] != 0u ? f32OneBits : f32ZeroBits);
        writeGuestU64(0x10549918u + i * 8u,
                      kMatrixDoubleSelectors[i] != 0u ? f64OneBits : f64ZeroBits);
    }
}

void initGraphicsDefaultMatrices(u8* dstMatrix34, u8* dstMatrix44) {
    if (readGuestU32(0x1054ae40u) == 0u) {
        for (u32 i = 0u; i < 72u; ++i) {
            const u32 srcAddr = 0x1027d068u + static_cast<u32>(kGfxDefaultFloatSelectors[i]) * 4u;
            writeGuestU32(0x1054acd4u + i * 4u, readGuestU32(srcAddr));
        }
        writeGuestU32(0x1054ae40u, 1u);
    }
    if (dstMatrix34 != nullptr) {
        callVoid(0x04004fd0u, dstMatrix34, guestPtr(0x1054acd4u), 0x120u, 0u);
    }
    if (dstMatrix44 != nullptr) {
        callVoid(0x04004fd0u, dstMatrix44, guestPtr(0x1027d020u), 0x48u, 0u);
    }
}

u32 initPtclResourceSet(u8* self, u8* resData, u32 bufSize, u32 workSize, u32 shaderMode,
                        u8* heap) {
    if (callU32(0x030c66dcu, self) == 0u) {
        return 0u;
    }

    const u32 primarySize = callU32(0x03c175a4u, self + 4u, resData, shaderMode);
    u8* const primaryBuf = callPtr(0x0308e5b4u, primarySize, heap, 0x40u);
    writeU32(self + 0x154u, toGuestAddr(primaryBuf));

    botw::GuestLocal<std::array<u8, 36>> initArg;
    u8* const argPtr = initArg.ptr()->data();
    writeU32(argPtr + 0x00u, toGuestAddr(resData));
    writeU32(argPtr + 0x0cu, primarySize);
    writeU32(argPtr + 0x14u, bufSize);
    writeU32(argPtr + 0x20u, shaderMode);

    u32 result = 0u;
    if (bufSize == 0u) {
        writeU32(argPtr + 0x04u, readU32(self + 0x174u));
        writeU32(argPtr + 0x18u, readU32(self + 0x16cu));
        writeU32(self + 0x15cu, 0u);
        writeU32(argPtr + 0x1cu, readU32(self + 0x170u));
        writeU32(argPtr + 0x10u, 0u);
        writeU32(argPtr + 0x08u, readU32(self + 0x154u));
        result = callU32(0x03c18aa8u, self + 4u, argPtr);
        writeU32(self + 0x160u, 0u);
        writeU32(self + 0x158u, primarySize);
    } else {
        u8* const secondaryBuf = callPtr(0x0308e5b4u, bufSize, heap, 0x40u);
        writeU32(argPtr + 0x10u, toGuestAddr(secondaryBuf));
        writeU32(self + 0x15cu, toGuestAddr(secondaryBuf));
        if (workSize == 0u) {
            writeU32(argPtr + 0x1cu, readU32(self + 0x170u));
            writeU32(argPtr + 0x18u, readU32(self + 0x16cu));
            writeU32(argPtr + 0x04u, readU32(self + 0x174u));
            writeU32(argPtr + 0x08u, readU32(self + 0x154u));
            result = callU32(0x03c18aa8u, self + 4u, argPtr);
            writeU32(self + 0x160u, bufSize);
            writeU32(self + 0x158u, primarySize);
        } else {
            const u32 alignedWork = (workSize + 0x3fu) & 0xffffffc0u;
            const u32 workAllocSize = callU32(0x03c18a58u, self + 4u, resData, alignedWork);
            writeU32(self + 0x170u, workAllocSize);
            u8* const workBuf = callPtr(0x0308e5b4u, workAllocSize, heap, 0x40u);
            writeU32(argPtr + 0x18u, toGuestAddr(workBuf));
            writeU32(argPtr + 0x1cu, readU32(self + 0x170u));
            writeU32(self + 0x16cu, toGuestAddr(workBuf));
            writeU32(argPtr + 0x08u, readU32(self + 0x154u));
            writeU32(argPtr + 0x04u, readU32(self + 0x174u));
            writeU32(argPtr + 0x10u, readU32(self + 0x15cu));
            result = callU32(0x03c18aa8u, self + 4u, argPtr);
            writeU32(self + 0x158u, primarySize);
            writeU32(self + 0x160u, bufSize);
        }
    }
    return result;
}

u8* constructControllerMgr(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x810u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1028ae8cu);
    callVoid(0x04211384u, self + 0x14u, 0x420u);
    callVoid(0x0420cbd8u, self + 0x14u, 3u, 0x160u, 0x031761e4u);
    callVoid(0x04211384u, self + 0x434u, 0x160u);
    callVoid(0x0420cbd8u, self + 0x434u, 8u, 0x2cu, 0x0317616cu);
    callVoid(0x04211384u, self + 0x594u, 0x84u);
    callVoid(0x0420cbd8u, self + 0x594u, 3u, 0x2cu, 0x0317616cu);
    callVoid(0x04211384u, self + 0x618u, 0x84u);
    callVoid(0x0420cbd8u, self + 0x618u, 3u, 0x2cu, 0x0317616cu);

    const u32 c1c = readGuestU32(0x1028ae1cu);
    const u32 c20 = readGuestU32(0x1028ae20u);
    const u32 c24 = readGuestU32(0x1028ae24u);
    const u32 c28 = readGuestU32(0x1028ae28u);
    const u32 c2c = readGuestU32(0x1028ae2cu);
    const u32 c30 = readGuestU32(0x1028ae30u);

    writeU32(self + 0x69cu, 0u);
    writeU32(self + 0x6a0u, 0x01800000u);
    writeU32(self + 0x6a4u, c1c);
    writeU32(self + 0x6a8u, 0u);
    writeU32(self + 0x6acu, 0u);
    writeU32(self + 0x6b0u, 0u);
    writeU32(self + 0x6b4u, c20);
    writeU32(self + 0x6b8u, c24);
    writeU32(self + 0x6bcu, c28);
    writeU32(self + 0x6c0u, c2c);
    writeU32(self + 0x6c4u, c1c);
    writeU32(self + 0x6c8u, c1c);
    writeU32(self + 0x6ccu, c30);
    writeU32(self + 0x6d0u, 0u);

    callVoid(0x035d75c4u, self + 0x6d4u);
    callVoid(0x035d835cu, self + 0x6f8u);
    callVoid(0x035d9fd8u, self + 0x73cu);

    writeU32(self + 0x7b0u, readGuestU32(0x1028ae34u));
    writeU32(self + 0x7b4u, readGuestU32(0x1028ae38u));
    writeU32(self + 0x7b8u, readGuestU32(0x1028ae3cu));

    callVoid(0x04211384u, self + 0x7bcu, 0x18u);
    callVoid(0x0420cbd8u, self + 0x7bcu, 2u, 0xcu, 0x031760d4u);

    writeU32(self + 0x7d4u, 0x01800000u);
    writeU32(self + 0x7d8u, 0u);
    writeU32(self + 0x7dcu, 0x1028abe0u);
    callVoid(0x037d6948u, self + 0x7e0u, self + 0x7dcu);

    writeU8(self + 0x80cu, 0u);
    u8* flagA = self + 0x80du;
    if (toGuestAddr(self) + 0x80du == 0u) {
        flagA = callPtr(0x0308e578u, 1u);
    }
    if (flagA != nullptr) {
        writeU8(flagA, 0u);
    }
    u8* flagB = self + 0x80eu;
    if (toGuestAddr(self) + 0x80eu == 0u) {
        flagB = callPtr(0x0308e578u, 1u);
    }
    if (flagB != nullptr) {
        writeU8(flagB, 0u);
    }

    callVoid(0x0317213cu, self);
    callVoid(0x03172144u, self);
    callVoid(0x03172170u, self);
    return self;
}

void writeShaderHalfUniforms([[maybe_unused]] u8* ctx, u8* dst, u8* src, u32 hasExtra) {
    if (hasExtra == 0u) {
        callVoid(0x040052a8u, dst + 0x20u, 0u, 0x10u);
        callVoid(0x040052a8u, dst + 0x30u, 0u, 0x10u);
        callVoid(0x040052a8u, dst + 0x40u, 0u, 0x10u);
        callVoid(0x040052a8u, dst + 0x50u, 0u, 0x10u);
    } else {
        for (const auto& entry : kExtraHalfUniforms) {
            const u16 halfVal =
                static_cast<u16>(callU32(0x03c21e80u, readF32(src + entry.srcFloatIdx * 4u)));
            writeU16(dst + entry.dstByteOff, halfVal);
            writeU16(dst + entry.dstByteOff + 2u, 0u);
        }
    }
    for (const auto& entry : kBaseHalfUniforms) {
        const u16 halfVal =
            static_cast<u16>(callU32(0x03c21e80u, readF32(src + entry.srcFloatIdx * 4u)));
        writeU16(dst + entry.dstByteOff, halfVal);
        writeU16(dst + entry.dstByteOff + 2u, 0u);
    }
}

BOTW_EXPORT(0x030abe38, &initSeadMathIntAndFloatConstants);
BOTW_EXPORT(0x030aba54, &initSeadMathScalarAndDoubleConstants);
BOTW_EXPORT(0x030dd3dc, &initGraphicsDefaultMatrices);
BOTW_EXPORT(0x030c6da4, &initPtclResourceSet);
BOTW_EXPORT(0x03172178, &constructControllerMgr);
BOTW_EXPORT(0x03c21ec4, &writeShaderHalfUniforms);

} // namespace sead
