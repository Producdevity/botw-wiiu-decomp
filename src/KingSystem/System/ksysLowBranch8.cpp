#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kSafeStringW16VtblAddr = 0x10263930u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringW16VtblAddr = 0x10263978u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtblAddr = 0x102639a0u;
[[maybe_unused]] constexpr u32 kFixedSafeStringW16VtblAddr = 0x102639d0u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kNullWCharAddr = 0x10263a02u;

[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050a8u;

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

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void initParameterBase(u8* paramBase, u32 strA, u32 strB, u32 strC,
                                               u8* listOwner) {
    botw::GuestLocal<GuestSafeString> localA;
    localA->cstr = strA;
    localA->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> localB;
    localB->cstr = strB;
    localB->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> localC;
    localC->cstr = strC;
    localC->vtbl = kSafeStringVtblAddr;

    callVoid(0x03acfe58u, paramBase);
    writeU32(paramBase + 0x08u, 0x1030f028u);
    writeU32(paramBase + 0x0cu, kNullCharAddr);
    writeU32(paramBase + 0x10u, kSafeStringVtblAddr);

    callVoid(0x03acfdfcu, paramBase, localA.ptr(), localB.ptr(), localC.ptr(), listOwner);
}

[[maybe_unused]] inline void bindShaderUniformBlock(const u8* bindings, u32 uniformBuf,
                                                    u32 uniformSize) {
    if (readS32(bindings) == -1) {
        return;
    }
    const s32 pixelLoc = static_cast<s8>(readU8(bindings + 0x01u));
    if (pixelLoc != -1) {
        callVoid(kGx2SetPixelUniformBlockAddr, pixelLoc, uniformBuf, uniformSize);
    }
    const s32 vertexLoc = static_cast<s8>(readU8(bindings + 0x00u));
    if (vertexLoc != -1) {
        callVoid(kGx2SetVertexUniformBlockAddr, vertexLoc, uniformBuf, uniformSize);
    }
    const s32 geomLoc = static_cast<s8>(readU8(bindings + 0x02u));
    if (geomLoc != -1) {
        callVoid(kGx2SetGeometryUniformBlockAddr, geomLoc, uniformBuf, uniformSize);
    }
}

[[maybe_unused]] inline void copyVec3Words(u8* dst, u32 wordAddr) {
    writeU32(dst + 0x00u, readGuestU32(wordAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(wordAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(wordAddr + 0x08u));
}

[[maybe_unused]] inline void copyFourWords(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
    writeU32(dst + 0x0cu, readU32(src + 0x0cu));
}

} // namespace

namespace ksys {

u8* constructParamObjPair03768290(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1030e3ccu);
    callVoid(0x03ad4ed0u, self + 0x04u);
    writeU32(self + 0x1cu, 0x1030f0b8u);
    writeU32(self + 0x00u, 0x1030ea94u);

    botw::GuestLocal<GuestSafeString> localName;
    localName->vtbl = kSafeStringVtblAddr;

    initParameterBase(self + 0x20u, 0x103159dcu, 0x103159bcu, 0x1030e2e4u, self + 0x04u);
    localName->cstr = 0x103159c0u;
    callVoid(0x030b0cb8u, self + 0x2cu, localName.ptr());

    initParameterBase(self + 0x34u, 0x103159c8u, 0x103159bcu, 0x1030e2e4u, self + 0x04u);
    localName->cstr = 0x103159bcu;
    callVoid(0x030b0cb8u, self + 0x40u, localName.ptr());

    return self;
}

u8* constructSceneNode03629a48(u8* self, const u8* paramDesc, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> dummyOut;
    callVoid(0x0329df04u, self, dummyOut.ptr()->data(), argObj, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x08u, 0x102fd78cu);

    u8* listArea = self + 0x30u;
    writeU32(listArea + 0x00u, 0u);
    writeU32(listArea + 0x04u, 0u);
    writeU32(listArea + 0x08u, 0u);
    writeU32(listArea + 0x0cu, 0u);

    u8* descArea = self + 0x40u;
    writeU32(descArea + 0x00u, 0u);
    copyVec3Words(descArea + 0x04u, 0x10549dd0u);
    writeU32(descArea + 0x10u, readGuestU32(0x102fd53cu));
    writeU32(descArea + 0x14u, readGuestU32(0x102fd540u));

    copyFourWords(descArea, paramDesc);
    writeU32(descArea + 0x10u, readU32(paramDesc + 0x10u));
    writeU32(descArea + 0x14u, readU32(paramDesc + 0x14u));

    botw::GuestLocal<std::array<u8, 12>> infoBuf;
    callVoid(0x03192504u, infoBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> str;
    str->cstr = 0x102fd544u;
    str->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, infoBuf.ptr()->data(), str.ptr());

    u8* nodePtr = readPtr(self + 0x40u);
    if (nodePtr != nullptr && readPtr(nodePtr + 0x448u) != nullptr) {
        writeU32(infoBuf.ptr()->data() + 0x08u, readU32(readPtr(nodePtr + 0x448u) + 0x50u));
    }

    u8* resMgr = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, infoBuf.ptr()->data(), resMgr);
    writePtr(self + 0x40u, nullptr);
    return self;
}

u8* constructResourceTask0313c360(u8* self, const u8* srcInfo, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    u8* sub = self + 0x10u;

    botw::GuestLocal<std::array<u8, 40>> cfg;
    u8* cfgPtr = cfg.ptr()->data();

    if (readU32(srcInfo + 0x0cu) == 0u) {
        writeU32(self + 0x0cu, 0u);
        callVoid(0x0382cbc8u, cfgPtr);
        writeU32(cfgPtr + 0x20u, readU32(self + 0x0cu));
        writeU32(cfgPtr + 0x00u, 0u);
        callVoid(0x030b0cb8u, cfgPtr + 0x04u, srcInfo + 0xd8u);
    } else {
        botw::GuestLocal<std::array<u8, 12>> strArg;
        u8* strPtr = strArg.ptr()->data();
        callVoid(0x03987f08u, strPtr);
        writeU8(strPtr + 0x08u, 0u);
        writeU8(strPtr + 0x09u, 0u);
        writeU32(strPtr + 0x00u, 1u);
        writeU32(strPtr + 0x04u, 1u);

        u8* pathObj = callPtr(0x03984674u, srcInfo + 0xd8u, strPtr, heap);
        u8* cloned = callPtr(0x03984d28u, pathObj, 0u, heap, 1u);
        writePtr(self + 0x0cu, cloned);
        callVoid(0x03984eb0u, cloned, readPtr(srcInfo + 0x0cu), 0u, heap);

        callVoid(0x0382cbc8u, cfgPtr);
        writeU32(cfgPtr + 0x20u, readU32(self + 0x0cu));
        writeU32(cfgPtr + 0x00u, 0u);
        callVoid(0x030b0cb8u, cfgPtr + 0x04u, srcInfo + 0xd8u);
    }

    u8* extPtr = readPtr(self + 0x0cu);
    writePtr(cfgPtr + 0x14u, sub);
    writeU32(cfgPtr + 0x24u, 1u);
    if (extPtr == nullptr) {
        writeU32(cfgPtr + 0x1cu, 0x10549e00u);
    } else {
        writePtr(cfgPtr + 0x1cu, extPtr + 100u);
    }

    u8* taskObj = callPtr(0x03828748u, cfgPtr, heap);
    writePtr(self + 0x08u, taskObj);
    if (taskObj != nullptr) {
        callVoid(0x0382af8cu, taskObj, heap);
    }

    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x44u, readGuestU32(0x10285298u));
    writeU8(self + 0x4cu, 0u);
    return self;
}

u8* constructParamHolder032aa15c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03ad417cu, self);
    writeU32(self + 0x20u, 0x102a3e10u);
    writeU32(self + 0x24u, 0x102a3f10u);
    writeU32(self + 0x28u, 0x102a3f20u);

    callVoid(0x03ad4ed0u, self + 0x2cu);
    writeU32(self + 0x44u, 0x102a3bf8u);

    botw::GuestLocal<GuestSafeString> localA;
    localA->cstr = 0x102a3ce0u;
    localA->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> localB;
    localB->cstr = 0x102a3d10u;
    localB->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<GuestSafeString> localC;
    localC->cstr = 0x102a3cf0u;
    localC->vtbl = kSafeStringVtblAddr;

    u8* paramNode = self + 0x48u;
    callVoid(0x03acfe58u, paramNode);
    writeU32(paramNode + 0x08u, 0x102a3a48u);
    callVoid(0x03acfdfcu, paramNode, localA.ptr(), localB.ptr(), localC.ptr(), self + 0x2cu);
    writeU32(paramNode + 0x0cu, 0u);

    callVoid(0x03ad417cu, self + 0x58u);
    writeU32(self + 0x78u, 0x102a3c40u);
    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x88u, 0u);

    botw::GuestLocal<GuestSafeString> listName;
    listName->vtbl = kSafeStringVtblAddr;

    listName->cstr = 0x102a3cd0u;
    callVoid(0x03ad425cu, self, self + 0x2cu, listName.ptr());

    listName->cstr = 0x102a3d00u;
    callVoid(0x03ad41f4u, self, self + 0x58u, listName.ptr());

    return self;
}

u8 checkGridBounds033ca3c4(f32 x, f32 y, const u8* flagsPtr) {
    if ((readU8(flagsPtr) & 1u) != 0u) {
        return 0u;
    }

    const f32 step = readGuestF32(0x102bc474u);
    const f32 zero = readGuestF32(0x102bc1ecu);

    const f32 qx = x / step;
    s32 ix = static_cast<s32>(qx);
    if (static_cast<f32>(ix) != qx && qx < zero) {
        ix -= 1;
    }

    const f32 qy = y / step;
    const f32 rx = std::fmaf(-static_cast<f32>(ix), step, x);

    s32 iy = static_cast<s32>(qy);
    if (static_cast<f32>(iy) != qy && qy < zero) {
        iy -= 1;
    }

    const f32 ry = std::fmaf(-static_cast<f32>(iy), step, y);
    const f32 thresh = readGuestF32(0x102bc480u);
    const f32 clampX = ((rx - thresh) >= 0.0f) ? thresh : zero;
    const f32 clampY = ((ry - thresh) >= 0.0f) ? thresh : zero;

    const u32 bitX = (rx < thresh) ? 0u : 4u;
    const u32 bitY = (ry < thresh) ? 0u : 8u;
    const f32 thresh2 = readGuestF32(0x102bc484u);
    const u32 bitHighY = ((ry - clampY) < thresh2) ? 0u : 2u;
    const u32 bitHighX = ((rx - clampX) < thresh2) ? 0u : 1u;

    return static_cast<u8>((bitX + bitY + bitHighX + bitHighY) & 0xffu);
}

void enableChannelFlags03281be0(u8* self) {
    botw::GuestLocal<botw::be<u32>> idArg;

    u8* maskArr = readPtr(self + 0x540u);
    if (maskArr != nullptr) {
        *idArg = 3u;
        u32 mask = callU32(0x0332ec0cu, idArg.ptr());
        *idArg = 3u;
        u32 wordIdx = callU32(0x0332ebe4u, idArg.ptr());
        u8* slot = (wordIdx < 2u) ? (maskArr + wordIdx * 4u) : maskArr;
        writeU32(slot, readU32(slot) | mask);

        *idArg = 4u;
        mask = callU32(0x0332ec0cu, idArg.ptr());
        *idArg = 4u;
        wordIdx = callU32(0x0332ebe4u, idArg.ptr());
        u8* slot2 = (wordIdx < 2u) ? (maskArr + wordIdx * 4u) : maskArr;
        writeU32(slot2, readU32(slot2) | mask);
    }

    u8* pairStruct = readPtr(self + 0x544u);
    if (pairStruct != nullptr) {
        *idArg = 3u;
        u32 mask = callU32(0x0332ec0cu, idArg.ptr());
        *idArg = 3u;
        u32 wordIdx = callU32(0x0332ebe4u, idArg.ptr());
        u8* setSlot = pairStruct + 0x0cu + ((wordIdx < 2u) ? wordIdx * 4u : 0u);
        u8* clrSlot = pairStruct + 0x14u + ((wordIdx < 2u) ? wordIdx * 4u : 0u);
        writeU32(setSlot, readU32(setSlot) | mask);
        writeU32(clrSlot, readU32(clrSlot) & ~mask);

        *idArg = 4u;
        mask = callU32(0x0332ec0cu, idArg.ptr());
        *idArg = 4u;
        wordIdx = callU32(0x0332ebe4u, idArg.ptr());
        setSlot = pairStruct + 0x0cu + ((wordIdx < 2u) ? wordIdx * 4u : 0u);
        clrSlot = pairStruct + 0x14u + ((wordIdx < 2u) ? wordIdx * 4u : 0u);
        writeU32(setSlot, readU32(setSlot) | mask);
        writeU32(clrSlot, readU32(clrSlot) & ~mask);
    }
}

u8* constructTransformTrack031899bc(u8* self, u32 initValue) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xacu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, initValue);
    copyVec3Words(self + 0x04u, 0x10549dd0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    callVoid(0x039886b4u, self + 0x1cu);

    copyVec3Words(self + 0x3cu, 0x10549dd0u);
    copyVec3Words(self + 0x48u, 0x10549dd0u);
    copyVec3Words(self + 0x54u, 0x10549dd0u);
    writeU16(self + 0x60u, 0u);

    const u32 defaultFloat = readGuestU32(0x1028bf18u);
    const u32 endFloat = readGuestU32(0x1028bf1cu);
    for (u32 off = 0x64u; off <= 0xa0u; off += 4u) {
        writeU32(self + off, defaultFloat);
    }
    writeU32(self + 0xa4u, endFloat);
    writeU32(self + 0xa8u, 0u);
    return self;
}

void updateAudioChannelState0351441c(u8* self, u8* state) {
    if (readS32(state) < 1) {
        callVoid(0x0352d374u, readPtr(self + 0x70u), state);
        callVoid(0x0351ed6cu, readPtr(self + 0x74u), state);
        callVoid(0x035143dcu, self, 0u);
        return;
    }

    if (readU8(state + 0x0fu) != 0u) {
        u8* primary = readPtr(self + 0x70u);
        if (primary != nullptr && readU32(primary + 0xecu) != 0u) {
            botw::GuestLocal<std::array<u8, 16>> zeroState;
            zeroState.ptr()->fill(0u);
            callVoid(0x0352d374u, primary, zeroState.ptr()->data());
        }
        if (readPtr(self + 0x74u) != nullptr) {
            callVoid(0x0351ed6cu, readPtr(self + 0x74u), state);
        }
        callVoid(0x035143dcu, self, 1u);
        return;
    }

    u8* secondary = readPtr(self + 0x74u);
    if (secondary != nullptr && readU32(secondary + 0xecu) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> zeroState;
        zeroState.ptr()->fill(0u);
        callVoid(0x0351ed6cu, secondary, zeroState.ptr()->data());
        callVoid(0x035143dcu, self, 0u);
    }
    if (readPtr(self + 0x70u) != nullptr) {
        callVoid(0x0352d374u, readPtr(self + 0x70u), state);
    }
}

u32 bindDualUniformPairA036c2924(u8* self, u8* drawCtx, const u8* shaderData, const u8* uniformObj,
                                 const u8* bindings) {
    (void)self;
    u8* block = readPtr(uniformObj + 0x10u);
    bindShaderUniformBlock(bindings, readU32(shaderData + 0x7e4u), readU32(shaderData + 0x7e0u));
    const u32 stride = readU32(block + 0x2cu);
    callVoid(0x039299ccu, block, drawCtx, stride, stride, 1u, 0u);

    bindShaderUniformBlock(bindings, readU32(shaderData + 0x810u), readU32(shaderData + 0x80cu));
    const u32 stride2 = readU32(block + 0x2cu);
    callVoid(0x039299ccu, block, drawCtx, stride2 << 1u, stride2, 1u, 0u);
    return 2u;
}

u32 bindDualUniformPairB036c2a84(u8* self, u8* drawCtx, const u8* shaderData, const u8* uniformObj,
                                 const u8* bindings) {
    (void)self;
    u8* block = readPtr(uniformObj + 0x10u);
    bindShaderUniformBlock(bindings, readU32(shaderData + 0x78cu), readU32(shaderData + 0x788u));
    callVoid(0x039299ccu, block, drawCtx, 0u, readU32(block + 0x2cu), 1u, 0u);

    bindShaderUniformBlock(bindings, readU32(shaderData + 0x7b8u), readU32(shaderData + 0x7b4u));
    const u32 stride = readU32(block + 0x2cu);
    callVoid(0x039299ccu, block, drawCtx, stride * 3u, stride, 1u, 0u);
    return 2u;
}

void destroySceneNode0362c74c(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }

    writeU8(self + 0x40u, 0u);
    writeU8(self + 0x41u, 0u);
    writeU32(self + 0x08u, 0x102fdb34u);

    u8* firstHandle = readPtr(self + 0x44u);
    if (firstHandle != nullptr && readU32(firstHandle + 0x0cu) == readU32(self + 0x48u)) {
        if (readU32(firstHandle + 0x0cu) == readU32(self + 0x48u)) {
            u8* mgr = readPtr(firstHandle + 0x10u);
            const u32 entryId = readU32(readPtr(firstHandle + 0x14u));
            callVoid(0x03b9f470u, mgr, guestPtr(0x102fd50cu), entryId);
            callVoid(0x03ba12a8u, mgr, readPtr(self + 0x44u), guestPtr(0x102fd50cu),
                     readU32(readPtr(readPtr(self + 0x44u) + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(self + 0x44u), 0xffffffffu);
        }
        writeU32(self + 0x48u, 0u);
        writeU32(self + 0x44u, 0u);
    }

    callVoid(0x0362c6d0u, self);

    u8* secondHandle = readPtr(self + 0x4cu);
    if (secondHandle != nullptr && readU32(secondHandle + 0x0cu) == readU32(self + 0x50u)) {
        u8* mgr = readPtr(secondHandle + 0x10u);
        const u32 entryId = readU32(readPtr(secondHandle + 0x14u));
        callVoid(0x03b9f470u, mgr, guestPtr(0x102fd524u), entryId);
        callVoid(0x03ba12a8u, mgr, readPtr(self + 0x4cu), guestPtr(0x102fd524u),
                 readU32(readPtr(readPtr(self + 0x4cu) + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x4cu), 0xffffffffu);
    }

    if (readPtr(self + 0x54u) != nullptr) {
        callVoid(0x03be1738u, readPtr(self + 0x54u));
        writePtr(self + 0x54u, nullptr);
    }

    callVoid(0x0329ef80u, self, 0u);
    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* constructSoundHandle035c9344(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x270u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* sub = self + 0x28u;
    botw::GuestLocal<botw::be<u32>> initArg;
    *initArg = 5u;
    callVoid(0x031a762cu, sub, initArg.ptr());
    writeU32(self + 0x1d4u, 0u);
    writeU32(self + 0x158u, 0x102eacb0u);
    callVoid(0x031a7fd0u, sub);
    callVoid(0x031a7fe0u, sub);

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writePtr(self + 0x10u, sub);
    writeU32(self + 0x18u, 0x102eac28u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x14u, (readU32(self + 0x14u) & 0xfffffff6u) | 4u);

    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x258u, 0u);
    writeU32(self + 0x260u, 0u);
    writeU32(self + 0x1cu, 0x102eae00u);
    writeU32(self + 0x254u, readGuestU32(0x102ead10u));
    writeU32(self + 0x20u, 2u);
    writeU32(self + 0x18u, 0x102ead40u);
    writeU32(self + 0x25cu, 0u);
    writeU64(self + 0x268u, callU64(kOsGetTimeAddr));
    return self;
}

u8* constructRenderTarget032f91f4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 defaultVal = readGuestU32(0x102acadcu);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x18u, readGuestU32(0x102acae4u));
    writeU32(self + 0x1cu, defaultVal);
    writeU8(self + 0x05u, 0u);
    writeU8(self + 0x20u, 0u);
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU8(self + 0x07u, 0u);
    writeU8(self + 0x06u, 0u);
    writeU32(self + 0x14u, readGuestU32(0x102acae0u));
    writeU32(self + 0x08u, defaultVal);
    writeU8(self + 0x22u, 1u);
    writeU32(self + 0x0cu, defaultVal);
    writeU8(self + 0x21u, 0u);
    writeU8(self + 0x23u, 3u);

    writeU32(self + 0x24u, kNullCharAddr);
    writeU32(self + 0x28u, kSafeStringVtblAddr);
    writeU32(self + 0x2cu, kNullCharAddr);
    writeU32(self + 0x30u, kSafeStringVtblAddr);

    writeU8(self + 0x34u, 0u);
    writeU8(self + 0x35u, 0u);
    writeU16(self + 0x36u, 2u);

    callVoid(0x04211384u, self + 0x38u, 0x18u);
    callVoid(0x0420cbd8u, self + 0x38u, 3u, 8u, 0x03300118u);
    return self;
}

u8* createAudioEffect0353b60c(u8* unused, u8* heapArg, u8* initArg) {
    (void)unused;
    u8* resolvedHeap = callPtr(0x037d36f8u, heapArg);
    u32 lockState = 1u;
    if (resolvedHeap != nullptr) {
        lockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), resolvedHeap);
    }

    botw::GuestLocal<std::array<u8, 4>> outStatus;
    u8* obj = callPtr(0x0308e5f8u, 0x1fcu, resolvedHeap, initArg, outStatus.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x030b70fcu, obj);
        botw::GuestLocal<GuestSafeString> str;
        str->cstr = 0x102db194u;
        str->vtbl = kSafeStringVtblAddr;
        callVoid(0x03ad3140u, obj + 0x14u, str.ptr(), 0u);

        writeU32(obj + 0x00u, 0x102db5c4u);
        writeU32(obj + 0x34u, 0x102db5f4u);
        writeU32(obj + 0x1a0u, 0u);
        writeU32(obj + 0x1a4u, 0u);
        callVoid(0x03ad417cu, obj + 0x1a8u);

        writeU32(obj + 0x1ccu, 0u);
        writeU32(obj + 0x1c8u, 0x102db428u);
        writeU32(obj + 0x1d0u, 0u);
        writeU32(obj + 0x1d4u, 0u);
        callVoid(0x03ad417cu, obj + 0x1d8u);
        writeU32(obj + 0x1f8u, 0x102db428u);
    }

    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return obj;
}

u8* constructTaskTimer03391c4c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1f8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writePtr(self + 0x10u, self + 0x30u);
    writeU32(self + 0x18u, 0x102b8e40u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x14u, (readU32(self + 0x14u) & 0xfffffff7u) | 5u);
    writeU32(self + 0x18u, 0x102b8edcu);
    writeU8(self + 0x2cu, 0u);

    botw::GuestLocal<botw::be<u32>> initArg;
    *initArg = 0xcu;
    callVoid(0x031a762cu, self + 0x30u, initArg.ptr());

    const u64 now = callU64(kOsGetTimeAddr);
    writeU64(self + 0x1e0u, now);
    writeU8(self + 0x1efu, 0u);
    writeU8(self + 0x1ecu, 0u);
    writeU8(self + 0x1f1u, 0u);
    writeU8(self + 0x2cu, 0u);
    writeU32(self + 0x1f4u, 0u);
    writeU8(self + 0x1edu, 0u);
    writeU8(self + 0x1f0u, 1u);
    writeU8(self + 0x1eeu, 0u);
    writeU32(self + 0x1e8u, readGuestU32(0x102b8ec8u));
    callVoid(0x031a7fd0u, self + 0x30u);
    return self;
}

u8* constructAudioVoice035211c0(u8* self, const u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x158u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, readU32(params + 0x00u));
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102d6d94u);

    botw::GuestLocal<botw::be<u32>> voiceParam;
    *voiceParam = readU32(params + 0x04u);
    callVoid(0x03548524u, self + 0x0cu, voiceParam.ptr());
    writeU32(self + 0x00u, 0x102d6e0cu);
    writeU32(self + 0x0cu, 0x102d6e84u);

    const u32 defaultFloat = readGuestU32(0x102d6cb0u);
    writeU32(self + 0x00u, 0x102d6f64u);
    writeU32(self + 0x0cu, 0x102d6fecu);
    writeU32(self + 0x150u, 0u);
    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x138u, defaultFloat);
    writeU32(self + 0x148u, defaultFloat);
    writeU32(self + 0x13cu, defaultFloat);
    writeU32(self + 0x144u, 0u);
    writeU32(self + 0x14cu, defaultFloat);
    writeU8(self + 0x154u, 0u);

    writeU32(self + 0x14cu, readGuestU32(0x102d6f38u));
    writeU32(self + 0x138u, readGuestU32(0x102d6f3cu));
    callVoid(0x03521160u, self, params);
    return self;
}

u8* constructResourceLoader037d9858(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, readGuestU32(0x10549db0u));
    writeU32(self + 0x04u, readGuestU32(0x10549db4u));
    writeU32(self + 0x08u, 0u);

    u8* delegate = self + 0x0cu;
    writePtr(delegate + 0x04u, owner);
    writeU32(delegate + 0x00u, 0x1031dc80u);
    writeU32(delegate + 0x08u, 0x1031dc40u);
    writeU32(delegate + 0x00u, 0x1031dcc0u);
    writeU32(delegate + 0x0cu, 0x1031dc60u);
    writeU32(delegate + 0x00u, 0x1031dd10u);

    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x14u, 0x1031dd64u);
    writeU32(self + 0x1cu, 0x1031dda4u);
    writeU32(self + 0x0cu, 0x1031de2cu);
    writeU32(self + 0x3cu, 0x1031ddc4u);
    writeU32(self + 0x18u, 0x1031dd84u);

    u8* ratePtr = callPtr(0x037d16e0u);
    writeU32(self + 0x28u, readU32(ratePtr));
    return self;
}

u8* constructBufferedSafeString031096c8(u8* self, u8* heap, s32 size, u32 alignment) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* buf = callPtr(0x0308e5b4u, size, heap, alignment);
    if (buf != nullptr) {
        callVoid(0x04211384u, buf, size);
    }

    writePtr(self + 0x00u, buf);
    writeU32(self + 0x04u, kSafeStringVtblAddr);
    writeS32(self + 0x08u, size);
    writeU32(self + 0x04u, kBufferedSafeStringVtblAddr);
    if (size < 1) {
        writeS32(self + 0x08u, 0);
        writePtr(self + 0x00u, nullptr);
    } else {
        callVoid(0x030b0fbcu, self);
    }

    writeU32(self + 0x04u, kFixedSafeStringVtblAddr);
    writeU8(readPtr(self + 0x00u), readGuestU8(kNullCharAddr));
    return self;
}

u8* constructBufferedWString03109a60(u8* self, u8* heap, s32 size, u32 alignment) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 byteSize = static_cast<u32>(size) << 1u;
    u8* buf = callPtr(0x0308e5b4u, byteSize, heap, alignment);
    if (buf != nullptr) {
        callVoid(0x04211384u, buf, byteSize);
    }

    writePtr(self + 0x00u, buf);
    writeU32(self + 0x04u, kSafeStringW16VtblAddr);
    writeS32(self + 0x08u, size);
    writeU32(self + 0x04u, kBufferedSafeStringW16VtblAddr);
    if (size < 1) {
        writeS32(self + 0x08u, 0);
        writePtr(self + 0x00u, nullptr);
    } else {
        callVoid(0x030b1210u, self);
    }

    writeU32(self + 0x04u, kFixedSafeStringW16VtblAddr);
    writeU16(readPtr(self + 0x00u), readGuestU16(kNullWCharAddr));
    return self;
}

u8* constructShapeQuery0367104c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x10302a8cu);
    writeU16(self + 0x04u, 0u);
    writeU8(self + 0x06u, 0u);
    callVoid(0x0386d1f0u, self + 0x08u);
    writeU32(self + 0x2cu, 0u);
    callVoid(0x03793f2cu, self + 0x40u);

    writeU8(self + 0x68u, 0u);
    const u32 defaultFloat = readGuestU32(0x10302a68u);
    const u32 altFloat = readGuestU32(0x10302a6cu);

    writeU32(self + 0x58u, defaultFloat);
    writeU32(self + 0x40u, altFloat);
    writeU32(self + 0x44u, altFloat);
    writeU32(self + 0x64u, altFloat);

    copyVec3Words(self + 0x34u, 0x10549df4u);
    writeU8(self + 0x6au, 1u);
    writeU8(self + 0x6bu, 0u);
    writeU32(self + 0x54u, defaultFloat);
    writeU32(self + 0x30u, defaultFloat);
    writeU32(self + 0x60u, defaultFloat);
    writeU8(self + 0x69u, 0u);
    writeU32(self + 0x4cu, defaultFloat);
    writeU32(self + 0x5cu, defaultFloat);
    writeU32(self + 0x50u, defaultFloat);
    return self;
}

u8* constructAnimKeyA03625968(u8* self, const u8* matA, const u8* matB, const u8* vecVal, u32 tag,
                              const u8* pairVal, u8 flag) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102fcff4u);

    u8* dstA = self + 0x04u;
    writeU32(dstA + 0x00u, 0xffffffffu);
    writeU32(dstA + 0x04u, 0xffffffffu);
    copyFourWords(dstA, matA);

    u8* dstB = self + 0x14u;
    writeU32(dstB + 0x00u, 0xffffffffu);
    writeU32(dstB + 0x04u, 0xffffffffu);
    copyFourWords(dstB, matB);

    writeU32(self + 0x24u, readU32(vecVal));
    writeU32(self + 0x28u, tag);
    writeU32(self + 0x2cu, 0xffffffffu);

    writeU32(self + 0x30u, readU32(pairVal + 0x00u));
    writeU32(self + 0x34u, readU32(pairVal + 0x04u));
    writeU8(self + 0x38u, flag);
    return self;
}

u32 processEventFrame034f180c(u8* self, const u8* ctx) {
    if (callS32(0x034f1240u, self) == 0) {
        return 1u;
    }
    if (callS32(0x034f12a4u, self) == 0) {
        return 0u;
    }

    callVoid(0x038e7be0u, readPtr(ctx + 0x14u));

    const u8 mode = readU8(self + 0xedu);
    const u8 prevState = readU8(self + 0x09u);
    u8 curState = prevState;

    if (mode != 0u) {
        if (mode == 1u) {
            callVoid(0x034f13ccu, self, ctx);
            curState = readU8(self + 0x09u);
        } else if (mode < 3u) {
            callVoid(0x034f15d8u, self, ctx);
            curState = readU8(self + 0x09u);
        } else if (mode == 3u) {
            callVoid(0x034f1678u, self, ctx);
            curState = readU8(self + 0x09u);
        } else {
            callVoid(0x034f05d4u, self);
            return 1u;
        }
    }

    if (curState != prevState) {
        callVoid(0x034f1790u, self);
    }

    callVoid(0x034f05d4u, self);
    return 1u;
}

u8* constructAudioNode035354e0(u8* self, const u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x16cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, readU32(params + 0x00u));
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102da104u);

    botw::GuestLocal<botw::be<u32>> voiceParam;
    *voiceParam = readU32(params + 0x04u);
    callVoid(0x03548524u, self + 0x0cu, voiceParam.ptr());
    writeU32(self + 0x00u, 0x102da17cu);
    writeU32(self + 0x0cu, 0x102da1f4u);

    const f32 initRate = readGuestF32(0x102da27cu);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x0cu, 0x102da344u);
    writeU32(self + 0x00u, 0x102da2bcu);

    botw::GuestLocal<botw::be<u32>> zeroArg;
    *zeroArg = 0u;
    callVoid(0x03bb5df0u, self + 0x13cu, zeroArg.ptr(), initRate);

    writeU32(self + 0x164u, 0u);
    writeU32(self + 0x160u, 0u);
    writeU8(self + 0x168u, 0u);
    callVoid(0x0353542cu, self, params);
    return self;
}

u8* constructWorldContext033034d0(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd74u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03795650u, self, argObj);
    writeU32(self + 0x00f0u, 0x102ad164u);
    writeU32(self + 0x00e8u, 0x102accb4u);
    writeU32(self + 0x0000u, 0x102ad154u);
    writeU32(self + 0x00ecu, 0x102ad17cu);
    callVoid(0x0378dca0u, self + 0x053cu);

    u8* ring = self + 0x0548u;
    callVoid(0x0385acb8u, ring, 0x10u, ring + 0x20u);
    writeU32(ring + 0x14u, 0x102acc04u);
    callVoid(0x0420cbd8u, ring + 0x20u, 0x10u, 0x80u, 0x03859db8u);

    writeU32(self + 0x0d68u, 0u);
    writeU32(self + 0x0d6cu, readGuestU32(0x102acc5cu));
    writeU8(self + 0x0d70u, 0u);
    return self;
}

u8* constructEffectEntry034e8430(u8* self, const u8* namePtr, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x4cu, 0x102cf648u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);

    writeU32(self + 0x44u, 0u);
    writeU8(self + 0x25u, 0u);
    writeU8(self + 0x27u, 0u);
    writeU32(self + 0x38u, kNullCharAddr);
    writeU32(self + 0x2cu, kNullCharAddr);
    writeU32(self + 0x20u, 3u);
    writeU32(self + 0x1cu, kNullCharAddr);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x30u, kNullCharAddr);
    writeU32(self + 0x18u, 0xffffffffu);
    writeU8(self + 0x28u, 0u);
    writePtr(self + 0x3cu, heap);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x40u, 0u);
    writeU8(self + 0x24u, 0u);
    writeU8(self + 0x26u, 0u);

    if (readPtr(namePtr) != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> outStatus;
        u8* mem = callPtr(0x0308e5c8u, 8u, readPtr(self + 0x3cu), outStatus.ptr()->data());
        u8* created = nullptr;
        if (mem != nullptr) {
            created = callPtr(0x0396be78u, mem, readPtr(namePtr));
        }
        writePtr(self + 0x48u, created);
    }
    return self;
}

u32 resolveLinkedValue036248f4(u8* self) {
    u8* link = readPtr(self + 0x24u);
    if (link == nullptr) {
        return readU32(self + 0x20u);
    }

    u8* selfLock = nullptr;
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        selfLock = self + 0x54u;
        callVoid(0x030bb668u, selfLock);
        link = readPtr(self + 0x24u);
    }
    if ((readU16(link + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb668u, link + 0x54u);
    }

    u32 result;
    if (readS32(self + 0x50u) == 1) {
        if (readU32(self + 0x98u) == callU32(0x03624074u, self)) {
            result = callU32(0x030a87bcu, self);
        } else {
            result = readU32(self + 0x20u);
        }
    } else {
        if (readU32(self + 0x94u) == callU32(0x0362405cu, self)) {
            result = callU32(0x03624854u, self);
        } else {
            result = readU32(self + 0x20u);
        }
    }

    if ((readU16(link + 0x90u) & 1u) != 0u) {
        callVoid(0x030bb69cu, link + 0x54u);
    }
    if (selfLock != nullptr) {
        callVoid(0x030bb69cu, selfLock);
    }
    return result;
}

void ensureBoundEffect03670228(u8* self) {
    if (readU8(self + 0x1du) == 0u || readPtr(self + 0x04u) == nullptr) {
        return;
    }

    if (callS32(0x03485c18u, readPtr(self + 0x04u)) == 0 ||
        callS32(0x03486c1cu, readPtr(self + 0x04u)) != 0) {
        callVoid(0x03485e4cu, readPtr(self + 0x04u));
    }

    if (readPtr(self + 0x00u) == nullptr) {
        botw::GuestLocal<std::array<u8, 24>> desc;
        u8* descPtr = desc.ptr()->data();
        writeU32(descPtr + 0x00u, readU32(self + 0x18u));
        writeU32(descPtr + 0x04u, readU32(self + 0x08u));
        writeU32(descPtr + 0x08u, readU32(self + 0x0cu));
        writeU32(descPtr + 0x0cu, readU32(self + 0x10u));
        writeU32(descPtr + 0x10u, readU32(self + 0x14u));
        writePtr(descPtr + 0x14u, readPtr(self + 0x04u));

        u8* resMgr = readGuestPtr(0x1047be88u);
        u8* ctx = nullptr;
        if (readU32(resMgr + 0x45cu) > 8u) {
            ctx = readPtr(readPtr(resMgr + 0x464u) + 0x20u);
        }

        u8* created = callPtr(0x03670ec4u, ctx, descPtr);
        writePtr(self + 0x00u, created);
        if (created != nullptr && readPtr(created + 0x04u) != nullptr) {
            u8* inner = readPtr(created + 0x04u);
            writeU32(inner + 0x0cu, readU32(self + 0x0cu));
            writeU32(inner + 0x10u, readU32(self + 0x10u));
            writeU32(inner + 0x14u, readU32(self + 0x14u));
            writeU32(readPtr(readPtr(self + 0x00u) + 0x04u) + 0x2cu, readU32(self + 0x08u));
            writeU8(readPtr(self + 0x00u) + 0x44u, readU8(self + 0x1cu));
        }
    }
}

void syncSlotFlags0354e75c(u8* self) {
    u8* mgr = callPtr(0x03519520u);
    if (mgr == nullptr) {
        return;
    }

    const s32 idxSigned = callS32(0x0353a910u, mgr, self + 0x04u);
    if (idxSigned < 0) {
        return;
    }

    const u32 idx = static_cast<u32>(idxSigned);
    u8* slot = nullptr;
    if (idx < readU32(mgr + 0x1a0u)) {
        slot = readPtr(mgr + 0x1a4u) + idx * 0x78u;
    }
    writeU32(self + 0x74u, readU32(slot + 0x34u));

    slot = nullptr;
    if (idx < readU32(mgr + 0x1a0u)) {
        slot = readPtr(mgr + 0x1a4u) + idx * 0x78u;
    }
    u8 flags = readU8(self + 0xa4u);
    if (readU8(slot + 0x44u) == 0u) {
        flags = static_cast<u8>(flags & 0xfeu);
    } else {
        flags = static_cast<u8>(flags | 1u);
    }
    writeU8(self + 0xa4u, flags);

    const u32 count = readU32(mgr + 0x1a0u);
    slot = nullptr;
    if (idx < count) {
        slot = readPtr(mgr + 0x1a4u) + idx * 0x78u;
    }
    if (readU8(slot + 0x54u) != 0u) {
        writeU8(self + 0xa4u, static_cast<u8>(flags | 2u));
    } else {
        writeU8(self + 0xa4u, static_cast<u8>(flags & 0xfdu));
    }
}

u8* constructAnimKeyB03625a94(u8* self, const u8* matA, const u8* vecVal, u32 tag,
                              const u8* pairVal, u8 flag) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102fcff4u);

    u8* dstA = self + 0x04u;
    writeU32(dstA + 0x00u, 0xffffffffu);
    writeU32(dstA + 0x04u, 0xffffffffu);
    copyFourWords(dstA, matA);

    u8* dstB = self + 0x14u;
    writeU32(dstB + 0x00u, 0xffffffffu);
    writeU32(dstB + 0x0cu, 0u);
    writeU32(dstB + 0x04u, 0xffffffffu);
    writeU32(dstB + 0x08u, 0u);

    writeU32(self + 0x24u, readU32(vecVal));
    writeU32(self + 0x28u, tag);
    writeU32(self + 0x2cu, 0xffffffffu);

    writeU32(self + 0x30u, readU32(pairVal + 0x00u));
    writeU32(self + 0x34u, readU32(pairVal + 0x04u));
    writeU8(self + 0x38u, flag);
    return self;
}

u32 resolveMaskEntry0387575c(u8* outEntry) {
    const u32 mask = readU32(readPtr(readPtr(readPtr(outEntry + 0x08u) + 0x188u) + 0x184u));
    u8* ctx = readPtr(readGuestPtr(0x1046f428u) + 0x850u);

    u32 val;
    if ((mask & 1u) == 0u) {
        if ((mask & 8u) == 0u) {
            if ((mask & 0x10u) == 0u) {
                if ((mask & 0x20u) == 0u) {
                    if ((mask & 0x100u) == 0u) {
                        if ((mask & 0x200u) == 0u) {
                            if ((mask & 0x400u) == 0u) {
                                val = callU32(0x033dda60u, ctx);
                            } else {
                                val = callU32(0x033ddaa0u, ctx);
                            }
                        } else {
                            val = callU32(0x033dda98u, ctx);
                        }
                    } else {
                        val = callU32(0x033dda90u, ctx);
                    }
                } else {
                    val = callU32(0x033dda88u, ctx);
                }
            } else {
                val = callU32(0x033dda80u, ctx);
            }
        } else {
            val = callU32(0x033dda70u, ctx);
        }
    } else if ((mask & 4u) == 0u) {
        val = callU32(0x033dda68u, ctx);
    } else {
        val = callU32(0x033dda78u, ctx);
    }

    writeU32(outEntry, val);
    return 1u;
}

u8* constructEventDispatcher034d6304(u8* self, const u8* namePtr) {
    const u32 nameVal = readU32(namePtr);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x44u, 0x102cd8acu);
    callVoid(0x04211384u, self, 8u);
    callVoid(0x0420cbd8u, self, 2u, 4u, 0x034d6b90u);
    callVoid(0x030bb710u, self + 0x08u, 0u, 2u);

    writeU32(self + 0x48u, nameVal);
    writeU32(self + 0x44u, 0x102cd8bcu);

    u8* list = self + 0x4cu;
    writePtr(list + 0x00u, list);
    writePtr(list + 0x04u, list);
    writeU32(list + 0x08u, 0u);
    writeU32(list + 0x0cu, 0xffffffffu);
    writeU32(self + 0x58u, 8u);
    return self;
}

u8* constructAudioMixer035156d8(u8* self, const u8* modePtr) {
    const s32 mode = readS32(modePtr);
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x78u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102d4e74u);
    callVoid(0x03511b58u, self + 0x04u);

    writeU32(self + 0x00u, 0x102d4eecu);
    writeU8(self + 0x64u, 0u);
    writeU8(self + 0x65u, (mode == 3) ? 1u : 0u);

    u8* delegate = self + 0x68u;
    writePtr(delegate + 0x04u, self);
    writeU32(delegate + 0x00u, 0x102d4e44u);
    writeU16(delegate + 0x08u, 0u);
    writeU16(delegate + 0x0au, 0xffffu);
    writeU32(delegate + 0x0cu, 0x03515c1cu);
    writeU32(delegate + 0x00u, 0x102d4e5cu);
    return self;
}

u8* createSmallObject0325a8a0(u8* unused, u8* heapArg, u8* initArg) {
    (void)unused;
    u8* resolvedHeap = callPtr(0x037d36f8u, heapArg);
    u32 lockState = 1u;
    if (resolvedHeap != nullptr) {
        lockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), resolvedHeap);
    }

    botw::GuestLocal<std::array<u8, 8>> outStatus;
    u8* obj = callPtr(0x0308e5f8u, 0x24u, resolvedHeap, initArg, outStatus.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x030b70fcu, obj);
        writeU32(obj + 0x14u, 0u);
        writeU32(obj + 0x00u, 0x1032dfa8u);
        writeU32(obj + 0x18u, 0u);
        writeU32(obj + 0x1cu, 0u);
        writeU32(obj + 0x20u, 0u);
    }

    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return obj;
}

u8* constructTrackState033e3e48(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0x102bdb3cu);

    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x08u, 0x102bdf8cu);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU8(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0u);
    writeU16(self + 0x2cu, 0u);
    writeU16(self + 0x2au, 0xffffu);
    writeU16(self + 0x28u, 0xffffu);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x4cu, 0u);

    const u32 defaultFloat = readGuestU32(0x102bdf40u);
    writeU32(self + 0x48u, 0xffffffffu);
    writeU32(self + 0x54u, defaultFloat);
    writeU32(self + 0x50u, defaultFloat);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x03768290, &ksys::constructParamObjPair03768290);
BOTW_EXPORT(0x03629a48, &ksys::constructSceneNode03629a48);
BOTW_EXPORT(0x0313c360, &ksys::constructResourceTask0313c360);
BOTW_EXPORT(0x032aa15c, &ksys::constructParamHolder032aa15c);
BOTW_EXPORT(0x033ca3c4, &ksys::checkGridBounds033ca3c4);
BOTW_EXPORT(0x03281be0, &ksys::enableChannelFlags03281be0);
BOTW_EXPORT(0x031899bc, &ksys::constructTransformTrack031899bc);
BOTW_EXPORT(0x0351441c, &ksys::updateAudioChannelState0351441c);
BOTW_EXPORT(0x036c2924, &ksys::bindDualUniformPairA036c2924);
BOTW_EXPORT(0x036c2a84, &ksys::bindDualUniformPairB036c2a84);
BOTW_EXPORT(0x0362c74c, &ksys::destroySceneNode0362c74c);
BOTW_EXPORT(0x035c9344, &ksys::constructSoundHandle035c9344);
BOTW_EXPORT(0x032f91f4, &ksys::constructRenderTarget032f91f4);
BOTW_EXPORT(0x0353b60c, &ksys::createAudioEffect0353b60c);
BOTW_EXPORT(0x03391c4c, &ksys::constructTaskTimer03391c4c);
BOTW_EXPORT(0x035211c0, &ksys::constructAudioVoice035211c0);
BOTW_EXPORT(0x037d9858, &ksys::constructResourceLoader037d9858);
BOTW_EXPORT(0x031096c8, &ksys::constructBufferedSafeString031096c8);
BOTW_EXPORT(0x03109a60, &ksys::constructBufferedWString03109a60);
BOTW_EXPORT(0x0367104c, &ksys::constructShapeQuery0367104c);
BOTW_EXPORT(0x03625968, &ksys::constructAnimKeyA03625968);
BOTW_EXPORT(0x034f180c, &ksys::processEventFrame034f180c);
BOTW_EXPORT(0x035354e0, &ksys::constructAudioNode035354e0);
BOTW_EXPORT(0x033034d0, &ksys::constructWorldContext033034d0);
BOTW_EXPORT(0x034e8430, &ksys::constructEffectEntry034e8430);
BOTW_EXPORT(0x036248f4, &ksys::resolveLinkedValue036248f4);
BOTW_EXPORT(0x03670228, &ksys::ensureBoundEffect03670228);
BOTW_EXPORT(0x0354e75c, &ksys::syncSlotFlags0354e75c);
BOTW_EXPORT(0x03625a94, &ksys::constructAnimKeyB03625a94);
BOTW_EXPORT(0x0387575c, &ksys::resolveMaskEntry0387575c);
BOTW_EXPORT(0x034d6304, &ksys::constructEventDispatcher034d6304);
BOTW_EXPORT(0x035156d8, &ksys::constructAudioMixer035156d8);
BOTW_EXPORT(0x0325a8a0, &ksys::createSmallObject0325a8a0);
BOTW_EXPORT(0x033e3e48, &ksys::constructTrackState033e3e48);
