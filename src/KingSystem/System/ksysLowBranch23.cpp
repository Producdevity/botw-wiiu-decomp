#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kGhsArrayPreInitAddr = 0x04211384u;
[[maybe_unused]] constexpr u32 kGhsRegisterAtExitAddr = 0x0420ce6cu;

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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = const_cast<u8*>(v);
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 value) {
    if (std::isnan(value) || value <= -2147483648.0f) {
        return INT32_MIN;
    }
    if (value >= 2147483648.0f) {
        return INT32_MAX;
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline u32 ppcFloatToU32(f32 value) {
    constexpr f32 kSignBitF32 = 2147483648.0f;
    if (value >= kSignBitF32) {
        return static_cast<u32>(ppcFctiwz(value - kSignBitF32)) + 0x80000000u;
    }
    return static_cast<u32>(ppcFctiwz(value));
}

[[maybe_unused]] inline void copyVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

[[maybe_unused]] inline void copyVec3FromPtr(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyMatrix34FromGuest(u8* dst, u32 baseGuestAddr) {
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(dst + i * 4u, readGuestU32(baseGuestAddr + i * 4u));
    }
}

[[maybe_unused]] inline void copyMatrix34FromPtr(u8* dst, const u8* src) {
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroBounds5(u8* bounds) {
    writeU32(bounds + 0x10u, 0u);
    writeU32(bounds + 0x00u, 0u);
    writeU32(bounds + 0x08u, 0u);
    writeU32(bounds + 0x0cu, 0u);
    writeU32(bounds + 0x04u, 0u);
}

[[maybe_unused]] inline void initParameterBase(u8* paramObj, u32 vtblAddr) {
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, vtblAddr);
}

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline void resolveActorHandleBySlot(const u8* slot, u8* handleBuf, u32 rttiAddr) {
    if (readS32(slot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return;
    }
    u8* const lock = callPtr(0x0378d87cu, readPtr(slot + 0x00u));
    u8* actor =
        callPtr(0x0378d8dcu, readPtr(slot + 0x00u), readS32(slot + 0x04u), readU8(slot + 0x08u));
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, rtti) == 0) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

[[maybe_unused]] inline s32 sumActorSlotValues(const u8* self, u32 argAddr) {
    s32 total = 0;
    const u8* const slots = self + 0x08u;
    for (u32 i = 0u; i < 3u; ++i) {
        const u8* const slot = slots + i * 0x0cu;
        if (callS32(0x0378da88u, slot) == 0) {
            continue;
        }
        botw::GuestLocal<std::array<u8, 12>> handleBuf;
        writeU8(handleBuf.ptr()->data() + 0x00u, 0u);
        writeU32(handleBuf.ptr()->data() + 0x04u, 0u);
        writeU8(handleBuf.ptr()->data() + 0x08u, 0u);

        resolveActorHandleBySlot(slot, handleBuf.ptr()->data(), 0x102a22b0u);
        total += callS32(0x0328c7f4u, handleBuf.ptr()->data(), guestPtr(argAddr));
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    }
    return total;
}

[[maybe_unused]] inline f32 sampleTextureChannel(const u8* tex, const u8* coords, u32 shift) {
    const f32 cZero = readGuestF32(0x102e9068u);
    const f32 cHalf = readGuestF32(0x102e906cu);
    const f32 cOne = readGuestF32(0x102e9158u);
    const f32 invScale = readF32(tex + 0x424u);

    f32 u = std::fmaf((readF32(coords + 0x00u) - readF32(tex + 0x404u)) / invScale, cHalf, cHalf);
    f32 v = std::fmaf((readF32(coords + 0x04u) - readF32(tex + 0x40cu)) / invScale, cHalf, cHalf);

    if (u < cZero) {
        u += cOne;
    }
    if (cOne < u) {
        u -= cOne;
    }
    if (v < cZero) {
        v += cOne;
    }
    if (cOne < v) {
        v -= cOne;
    }

    const u32 stride = readU32(tex + 0x04u);
    const f32 strideF = static_cast<f32>(stride);
    const u32 ix = ppcFloatToU32(strideF * u);
    const u32 iy = ppcFloatToU32(strideF * v);

    botw::GuestLocal<std::array<u8, 12>> flushArgs;
    writeU32(flushArgs.ptr()->data() + 0x00u, readU32(tex + 0x08u));
    writeU32(flushArgs.ptr()->data() + 0x04u, ix + iy * stride + readU32(tex + 0x0cu));
    writeU32(flushArgs.ptr()->data() + 0x08u, readU32(tex + 0x10u));
    callVoid(0x03a4d724u, flushArgs.ptr()->data(), 4u);

    const u32 rawPixel = readU32(readPtr(tex + 0x08u) + (ix + iy * readU32(tex + 0x04u)) * 4u +
                                 readU32(tex + 0x0cu));
    const u32 converted = callU32(readGuestU32(0x102630ecu), rawPixel);
    const u32 channel = (converted >> shift) & 0xffu;
    return static_cast<f32>(channel) / readGuestF32(0x102e9258u);
}

[[maybe_unused]] inline u8* initPhysicsShapeWithFlags(u8* body, u8* shapeDesc, u8* param3,
                                                      const u8* layerCfg, u32 guardAddr,
                                                      u32 slotAddr, u32 lookupFn, u32 createFn) {
    u8* const rtti = getGuardedRtti(guardAddr, slotAddr, 0x102ca34cu);
    u8* subHandle = nullptr;
    if (body != nullptr && vcallAt<s32>(body, 0x00u, 0x0cu, rtti) != 0) {
        subHandle = callPtr(lookupFn, body, param3);
    } else {
        subHandle = callPtr(lookupFn, nullptr, param3);
    }
    u8* const shape = callPtr(createFn, subHandle, 1u, shapeDesc, param3);
    writeU32(shape + 0x50u, readU32(shape + 0x50u) | 2u);

    const u32 maskInfo = callU32(0x0348782cu, shape);
    const u32 cfgVal = (layerCfg != nullptr) ? readU32(layerCfg + 0x08u) : 0u;
    if ((readU32(shape + 0x50u) & 1u) == 0u) {
        callVoid(0x03487248u, shape, (cfgVal << 16u) | (maskInfo & 0xfc00ffffu));
    } else {
        callVoid(0x03487248u, shape, (cfgVal << 21u) | (maskInfo & 0x801fffffu));
    }
    callVoid(0x03490710u, shape, 0u, 0u);
    return shape;
}

} // namespace

namespace ksys {

u8* constructSoundParamMgr_0361f4dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6b8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102fc7b0u);

    u8* const channelArr = self + 0x14u;
    callVoid(kGhsArrayPreInitAddr, channelArr, 0x160u);
    callVoid(kGhsArrayConstructAddr, channelArr, 8u, 0x2cu, 0x0361f258u);
    callVoid(kGhsArrayPreInitAddr, self + 0x174u, 0x390u);
    callVoid(kGhsArrayConstructAddr, self + 0x174u, 3u, 0x130u, 0x03621bd4u);
    callVoid(kGhsArrayPreInitAddr, self + 0x504u, 0x140u);
    callVoid(kGhsArrayConstructAddr, self + 0x504u, 4u, 0x50u, 0x03621c2cu);

    copyVec3(self + 0x644u, 0x10549dd0u);
    writeU32(self + 0x650u, readGuestU32(0x102fc768u));
    writeU32(self + 0x654u, 0u);
    writeU32(self + 0x658u, 0x102fc7e0u);
    callVoid(0x037d6948u, self + 0x65cu, self + 0x658u);

    u8* const subMgr = self + 0x688u;
    callVoid(0x03625fa0u, subMgr);
    writeU32(subMgr + 0x00u, 0x102fc7c0u);
    u8* const innerNode = subMgr + 0x04u;
    writeU32(innerNode + 0x00u, 0x102fc828u);
    writeU32(innerNode + 0x04u, 0xffffffffu);
    callVoid(kGhsArrayConstructAddr, innerNode + 0x08u, 1u, 0x10u, 0x03621ae0u);

    writeU8(self + 0x6b4u, 0u);

    static constexpr std::array<u32, 24> kSlotStrings = {
        0x105587d4u, 0x105587e0u, 0x105587ecu, 0x105587f8u, 0x10558804u, 0x10558810u,
        0x1055881cu, 0x10558828u, 0x10558834u, 0x10558840u, 0x1055884cu, 0x10558858u,
        0x10558864u, 0x10558870u, 0x1055887cu, 0x10558888u, 0x10558894u, 0x105588a0u,
        0x105588acu, 0x105588b8u, 0x105588c4u, 0x105588d0u, 0x105588dcu, 0x105588e8u,
    };
    for (u32 i = 0u; i < 8u; ++i) {
        u8* const elem = channelArr + i * 0x2cu;
        writeU32(elem + 0x14u, kSlotStrings[i * 3u + 0u]);
        writeU32(elem + 0x18u, kSlotStrings[i * 3u + 1u]);
        writeU32(elem + 0x1cu, kSlotStrings[i * 3u + 2u]);
    }
    for (u32 i = 0u; i < 8u; ++i) {
        u8* const elem = channelArr + i * 0x2cu;
        writeU32(elem + 0x24u, readGuestU32(0x102fc878u + i * 4u));
        writeU8(elem + 0x28u, static_cast<u8>(i));
        writeU8(elem + 0x29u, readGuestU8(0x102fc770u + i));
    }

    callVoid(0x0361f3d8u, self);
    callVoid(0x0361f488u, self);

    botw::GuestLocal<std::array<u8, 8>> lookupOut;
    writeU32(lookupOut.ptr()->data() + 0x00u, 0x102fc808u);
    writeU32(lookupOut.ptr()->data() + 0x04u, 0u);
    u8* const rtti = getGuardedRtti(0x10486df8u, 0x10495c28u, 0x102fc868u);
    if (callS32(0x03621b5cu, lookupOut.ptr()->data(), rtti) != 0) {
        writeU32(self + 0x690u, readU32(lookupOut.ptr()->data() + 0x04u));
    }
    return self;
}

u8 checkActorGroundSupport_035db858(u8* unused0, u8* actorLink, u8* sceneCtx, u8* unused1,
                                    u8* unused2, s32 skipFlag, s32 mode) {
    (void)unused0;
    (void)unused1;
    (void)unused2;

    if (actorLink == nullptr) {
        return 0u;
    }
    if (skipFlag != 0) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 224>> stackBuf;
    u8* const base = stackBuf.ptr()->data();
    u8* const vecStart = base + 0x00u;
    u8* const handleBuf = base + 0x0cu;
    u8* const queryFlag = base + 0x18u;
    u8* const layerList = base + 0x1cu;
    u8* const vecEnd = base + 0x2cu;
    u8* const raycastCtx = base + 0x38u;

    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    callVoid(0x031f9dc0u, handleBuf, actorLink);
    writeU8(handleBuf + 0x08u, 0u);

    u8* const modelInfo = callPtr(0x030e1470u, handleBuf);
    copyVec3(vecStart, 0x10549dd0u);
    u8* const actorState = callPtr(0x030e3a9cu, handleBuf);

    const f32 posX = readF32(actorState + 0x0cu);
    const f32 posZ = readF32(actorState + 0x2cu);
    f32 posY = (modelInfo != nullptr) ? readF32(modelInfo + 0x20u) : readGuestF32(0x102ed45cu);
    posY += readF32(actorState + 0x1cu);

    writeF32(vecStart + 0x00u, posX);
    writeF32(vecStart + 0x04u, posY);
    writeF32(vecStart + 0x08u, posZ);

    writeF32(vecEnd + 0x00u, posX);
    writeF32(vecEnd + 0x08u, posZ);
    const f32 deltaY = (mode == 0) ? readGuestF32(0x102ee43cu) : readGuestF32(0x102ee438u);
    writeF32(vecEnd + 0x04u, posY + deltaY);

    writeU32(queryFlag, 0u);
    u8* const world = callPtr(0x030e2cb4u, sceneCtx, 0u);
    callVoid(0x034cc1f8u, raycastCtx, world, queryFlag);

    writeU32(layerList + 0x00u, 2u);
    callVoid(0x034c9b4cu, raycastCtx, layerList + 0x00u);
    writeU32(layerList + 0x04u, 8u);
    callVoid(0x034c9b4cu, raycastCtx, layerList + 0x04u);
    writeU32(layerList + 0x08u, 10u);
    callVoid(0x034c9b4cu, raycastCtx, layerList + 0x08u);
    writeU32(layerList + 0x0cu, 12u);
    callVoid(0x034c9b4cu, raycastCtx, layerList + 0x0cu);

    callVoid(0x034c9df4u, raycastCtx, vecStart, vecEnd);
    const u8 hit = static_cast<u8>(callU32(0x034cc2ccu, raycastCtx, 0u) & 0xffu);
    callVoid(0x034cc278u, raycastCtx, 2u);
    callVoid(0x031f9d70u, handleBuf, 2u);
    return hit ^ 1u;
}

u8* constructResLoadEntry_031e8a9c(u8* self, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x124u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x120u, 0x10294674u);
    callVoid(0x031b7e4cu, self + 0x0cu);
    callVoid(0x037e5ec0u, self + 0x5cu);

    initFixedSafeString(self + 0x8cu, 0x20u, 0x10294130u, 0x10294160u);
    callVoid(0x037dda70u, self + 0xc0u);

    writeU16(self + 0x104u, 0u);
    writeU32(self + 0x10cu, 0u);

    u8* const delegateObj = self + 0x110u;
    writeU32(delegateObj + 0x00u, 0x10294290u);
    writePtr(delegateObj + 0x04u, self);
    writeU32(delegateObj + 0x08u, 0xffffu);
    writeU32(delegateObj + 0x0cu, 0x031ec7b8u);

    writePtr(self + 0xbcu, heap);
    writeU32(self + 0xfcu, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0xf4u, 0u);
    writeU32(self + 0xb8u, 0u);
    writeU32(self + 0xf0u, 0u);
    writeU32(self + 0xf8u, 0u);

    u8* const subNode = callPtr(0x0308e5a0u, 0x18u, heap, 4u);
    if (subNode != nullptr) {
        writeU32(subNode + 0x14u, 0x1029491cu);
        writeU32(subNode + 0x04u, 0u);
        writeU32(subNode + 0x00u, 0u);
        writeU32(subNode + 0x08u, 0u);
        writeU32(subNode + 0x0cu, 0u);
        writeU32(subNode + 0x10u, 0u);
    }

    writePtr(self + 0x08u, subNode);
    writeU8(self + 0x106u, 0u);
    writeU8(self + 0x107u, 0u);
    writeU32(self + 0x108u, 0u);
    writeU32(self + 0x10cu, 0u);
    writeU32(self + 0x100u, 0u);
    return self;
}

u8* constructShaderParamGroup_03776acc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2d0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> nameStr;
    writeU32(nameStr.ptr()->data() + 0x00u, 0x1031773cu);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03ad3140u, self, nameStr.ptr()->data(), 0u);

    writeU32(self + 0x20u, 0x103175c8u);
    writeU32(self + 0x190u, 0x1cu);
    writeU32(self + 0x18cu, 0x10317330u);
    initFixedSafeString(self + 0x194u, 0x80u, 0x10317340u, 0x10317370u);

    callVoid(0x037e591cu, self + 0x220u);
    writeU32(self + 0x20u, 0x10317760u);
    writeU32(self + 0x238u, 0x10317810u);
    writeU32(self + 0x18cu, 0x10317800u);
    writeU32(self + 0x220u, 0x10317820u);
    initZeroPair(self + 0x240u);

    callVoid(0x03ad417cu, self + 0x248u);
    writeU32(self + 0x268u, 0x10317580u);
    callVoid(0x03ad4ed0u, self + 0x26cu);
    writeU32(self + 0x284u, 0x10317638u);

    initParameterBase(self + 0x288u, 0x103174f0u);
    initParameterBase(self + 0x298u, 0x103174f0u);
    initParameterBase(self + 0x2a8u, 0x10317460u);
    initParameterBase(self + 0x2b8u, 0x10317460u);

    writeU8(self + 0x2c9u, 0u);
    writeU8(self + 0x2cau, 0u);
    writeU8(self + 0x2c8u, 0u);
    writeU8(self + 0x2cbu, 0u);
    writeU32(self + 0x2ccu, 0u);
    return self;
}

u8* constructRenderPipelineMgr_039a5c5c(u8* self, u8* param2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4840u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03999278u, self);
    callVoid(0x030a594cu, self + 0x84u);
    writeU32(self + 0x74u, 0x1034bf9cu);
    writeU32(self + 0x90u, 0x1034c23cu);
    writeU32(self + 0x94u, 0x1034c24cu);
    initZeroPair(self + 0x98u);

    writePtr(self + 0xa0u, param2);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xacu, 0u);

    callVoid(0x039be164u, self + 0xb0u);
    callVoid(0x039adb2cu, self + 0xcc8u);
    callVoid(0x039dbbb0u, self + 0x1240u);
    callVoid(0x039d9a70u, self + 0x2694u);
    callVoid(0x039cfdf8u, self + 0x28d8u);
    callVoid(0x039b0598u, self + 0x2b28u);
    callVoid(0x039d3dd0u, self + 0x3bd0u);
    callVoid(0x03a23880u, self + 0x40c0u);

    writeU32(self + 0x41e8u, 0u);
    writeU32(self + 0x41e4u, 0u);
    writeU32(self + 0x41f0u, 0u);
    writeU32(self + 0x41ecu, 0u);

    callVoid(0x03a93c04u, self + 0x41f4u);
    callVoid(0x03a96470u, self + 0x452cu);

    writeU32(self + 0x46d8u, 0u);
    writeU32(self + 0x46dcu, 0xa39u);
    writeU32(self + 0x46e0u, 0u);
    writeU32(self + 0x46e4u, 3u);
    writeU32(self + 0x46e8u, 0u);
    writeU32(self + 0x46ecu, 0xffffffffu);
    writeU32(self + 0x46f0u, 0u);
    writeU32(self + 0x46f4u, 0u);
    writeU8(self + 0x46f9u, 0u);
    writeU32(self + 0x470cu, 0u);
    const u32 defaultFloatBits = readGuestU32(0x1034bd64u);
    writeU32(self + 0x4708u, 0u);
    writeU32(self + 0x46fcu, defaultFloatBits);
    writeU8(self + 0x46f8u, 0u);
    writeU32(self + 0x4704u, 0u);
    writeU32(self + 0x4700u, defaultFloatBits);

    callVoid(0x030df404u, self + 0x4714u);
    initZeroPair(self + 0x4798u);
    callVoid(0x030bb49cu, self + 0x47a4u);
    callVoid(0x030bb49cu, self + 0x47e0u);
    writePtr(self + 0x2a0u, self);
    return self;
}

u8* constructPathDescEntry_031ce948(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x118u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x114u, 0x102917f4u);
    initFixedSafeString(self + 0x14u, 0x40u, 0x1029143cu, 0x1029146cu);
    initFixedSafeString(self + 0x60u, 0x80u, 0x102914a4u, 0x102914d4u);
    initFixedSafeString(self + 0xecu, 0x10u, 0x1029150cu, 0x1029153cu);
    writeU32(self + 0x10cu, 0u);
    u8* const sub = callPtr(0x031ce7f8u, self);
    callVoid(0x031ce858u, sub, 8u);
    return self;
}

void updateTerrainGridBounds_035a48b0(u8* self, const u8* pos) {
    callVoid(0x030bb668u, self);

    u8* const listA = readPtr(self + 0x898u);
    u8* const listB = readPtr(self + 0x894u);
    writePtr(self + 0x894u, listA);
    writePtr(self + 0x898u, listB);

    if (readS32(listA + 0x00u) > 0) {
        u8* tail = readPtr(listA + 0x0cu);
        const u8* const items = readPtr(listA + 0x08u);
        for (s32 i = 0; i < readS32(listA + 0x00u); ++i) {
            u8* const item = readPtr(items + static_cast<u32>(i) * 4u);
            writePtr(item + 0x00u, tail);
            writePtr(listA + 0x0cu, item);
            tail = item;
        }
    }
    writeS32(listA + 0x00u, 0);

    const f32 cZero = readGuestF32(0x102e9068u);
    const f32 cHalf = readGuestF32(0x102e906cu);
    const f32 prevX = readF32(self + 0x440u);
    const f32 prevZ = readF32(self + 0x448u);

    auto floorGrid = [cZero](f32 v) -> f32 {
        s32 iv = ppcFctiwz(v);
        if (static_cast<f32>(static_cast<f64>(iv)) != v && v < cZero) {
            iv -= 1;
        }
        return static_cast<f32>(static_cast<f64>(iv));
    };

    const f32 x0 = floorGrid(readF32(pos + 0x00u));
    const f32 y0 = floorGrid(readF32(pos + 0x04u));
    const f32 z0 = floorGrid(readF32(pos + 0x08u));

    const f32 scale = readF32(self + 0x44cu);
    const f32 halfScaled = scale * cHalf;
    writeF32(self + 0x440u, x0);
    writeF32(self + 0x450u, halfScaled);
    writeF32(self + 0x444u, y0);
    writeF32(self + 0x448u, z0);
    writeF32(self + 0x454u, halfScaled);
    writeF32(self + 0x458u, -std::fmaf(x0, halfScaled, -cHalf));
    writeF32(self + 0x45cu, -std::fmaf(z0, halfScaled, -cHalf));
    writeF32(self + 0x88cu, (x0 - prevX) * scale * cHalf);
    writeF32(self + 0x890u, (readF32(self + 0x448u) - prevZ) * scale * cHalf);

    callVoid(0x030bb69cu, self);
}

u8* allocAglParamGroup_03933e90(u8* heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0xe8u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x28u, 0x1033b0bcu);
    callVoid(0x03ad417cu, obj + 0x04u);
    writeU32(obj + 0x24u, 0x1033b4b0u);
    writeU32(obj + 0x28u, 0x1033b73cu);

    callVoid(0x03ad4ed0u, obj + 0x2cu);
    writeU32(obj + 0x44u, 0x1033b468u);

    initParameterBase(obj + 0x48u, 0x1033b348u);
    initParameterBase(obj + 0x58u, 0x1033b348u);
    initParameterBase(obj + 0x68u, 0x1033b348u);
    initParameterBase(obj + 0x78u, 0x1033b348u);
    initParameterBase(obj + 0x88u, 0x1033b348u);
    initParameterBase(obj + 0x98u, 0x1033b228u);
    initParameterBase(obj + 0xa8u, 0x1033b228u);
    initParameterBase(obj + 0xb8u, 0x1033b2b8u);
    initParameterBase(obj + 0xc8u, 0x1033b2b8u);
    initParameterBase(obj + 0xd8u, 0x1033b2b8u);
    return obj;
}

void computePackedBoxBounds_035bde54(const u8* packed, u8* outBounds) {
    const f32 cScale0 = readGuestF32(0x102e9328u);
    const f32 cScale1 = readGuestF32(0x102e932cu);
    const f32 bias = ((readU32(packed + 0x08u) & 0x220u) == 0u) ? readGuestF32(0x102e94d8u)
                                                                : readGuestF32(0x102e95ecu);

    const f32 x0 = static_cast<f32>(static_cast<s32>(readS16(packed + 0x00u)));
    const f32 z0 = static_cast<f32>(static_cast<s32>(readS16(packed + 0x04u)));
    const f32 x1 = static_cast<f32>(static_cast<s32>(readS16(packed + 0x00u)) + 3);
    const f32 z1 = static_cast<f32>(static_cast<s32>(readS16(packed + 0x04u)) + 3);

    const f32 yMinRatio = static_cast<f32>(static_cast<u32>(readU16(packed + 0x06u))) / cScale0;
    const f32 yMaxRatio = static_cast<f32>(static_cast<u32>(readU16(packed + 0x02u))) / cScale0;
    const f32 y0 = std::fmaf(yMinRatio, cScale1, bias);
    const f32 y1 = yMaxRatio * cScale1;

    if (x0 < x1) {
        writeF32(outBounds + 0x0cu, x1);
        writeF32(outBounds + 0x00u, x0);
    } else {
        writeF32(outBounds + 0x0cu, x0);
        writeF32(outBounds + 0x00u, x1);
    }

    if (y1 < y0) {
        writeF32(outBounds + 0x10u, y0);
        writeF32(outBounds + 0x04u, y1);
    } else {
        writeF32(outBounds + 0x10u, y1);
        writeF32(outBounds + 0x04u, y0);
    }

    if (z0 < z1) {
        writeF32(outBounds + 0x14u, z1);
        writeF32(outBounds + 0x08u, z0);
    } else {
        writeF32(outBounds + 0x08u, z1);
        writeF32(outBounds + 0x14u, z0);
    }
}

u8* constructColorParamObjA_0364dc68(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 cZeroBits = readGuestU32(0x1027b338u);
    const u32 cOneBits = readGuestU32(0x1027b334u);
    for (u32 off = 0u; off <= 0x1cu; off += 0x1cu) {
        initParameterBase(self + off, 0x102ff5d4u);
        writeU32(self + off + 0x0cu, cZeroBits);
        writeU32(self + off + 0x10u, cZeroBits);
        writeU32(self + off + 0x14u, cZeroBits);
        writeU32(self + off + 0x18u, cOneBits);
    }

    for (u32 off = 0x38u; off <= 0x98u; off += 0x10u) {
        initParameterBase(self + off, 0x102ff544u);
    }

    callVoid(0x03ad4ed0u, self + 0xa8u);
    writeU32(self + 0xc0u, 0x102ff664u);
    return self;
}

u8* constructColorParamObjB_0364da60(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xccu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initParameterBase(self + 0x00u, 0x102ff394u);
    initParameterBase(self + 0x10u, 0x102ff544u);
    initParameterBase(self + 0x20u, 0x102ff544u);
    for (u32 off = 0x30u; off <= 0xa0u; off += 0x10u) {
        initParameterBase(self + off, 0x102ff424u);
    }

    callVoid(0x03ad4ed0u, self + 0xb0u);
    writeU32(self + 0xc8u, 0x102ff664u);
    return self;
}

u8* constructActorSensorBox_0317890c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1028b370u);
    initZeroPair(self + 0x14u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0u);
    callVoid(0x030bb49cu, self + 0x24u);

    initZeroPair(self + 0x60u);
    writeU32(self + 0x68u, 0u);
    initZeroPair(self + 0x6cu);
    writeU32(self + 0x74u, 0u);

    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x80u, 0x1028b160u);

    initZeroBounds5(self + 0x84u);
    initZeroBounds5(self + 0x98u);
    initZeroBounds5(self + 0xacu);

    writeU8(self + 0xc0u, 0u);
    writeU32(self + 0xc4u, 0u);
    return self;
}

void initWorldSystemDefaults_0340bac0() {
    writeGuestU32(0x105530ccu, readGuestU32(0x102c0944u));
    writeGuestU32(0x105530d0u, readGuestU32(0x102c0948u));
    writeGuestU32(0x105530d4u, readGuestU32(0x102c0940u));
    writeGuestU32(0x105530dcu, 0x008004efu);
    writeGuestU32(0x105530c8u, 0u);
    writeGuestU32(0x10553278u, readGuestU32(0x102c0950u));
    writeGuestU32(0x105530d8u, readGuestU32(0x102c04d0u));

    callVoid(0x030c174cu, guestPtr(0x10553168u));
    callVoid(kGhsRegisterAtExitAddr, guestPtr(0x1046f410u));

    copyMatrix34FromGuest(guestPtr(0x10553220u), 0x10549864u);

    const u32 fZeroBits = readGuestU32(0x102bfd24u);
    writeGuestU32(0x10553254u, fZeroBits);
    writeGuestU32(0x10553258u, fZeroBits);
    writeGuestU32(0x1055325cu, readGuestU32(0x102c0350u));
    writeGuestU32(0x10553260u, fZeroBits);
    writeGuestU32(0x10553264u, fZeroBits);
    writeGuestU32(0x10553268u, fZeroBits);
    writeGuestU32(0x1055326cu, fZeroBits);
    writeGuestU32(0x10553270u, readGuestU32(0x102bfd3cu));
    writeGuestU32(0x10553274u, fZeroBits);
    writeGuestU32(0x10553250u, 0x1027b294u);

    callVoid(kGhsRegisterAtExitAddr, guestPtr(0x1046f41cu));

    writeGuestU32(0x10553108u, 0u);
    writeGuestU32(0x1055310cu, 0u);
    writeGuestU32(0x10553110u, 0x40u);
    writeGuestU32(0x10553114u, 0x20u);
    writeGuestU32(0x10553118u, 0x20u);
    writeGuestU8(0x1055313cu, 0u);
    writeGuestU32(0x1055311cu, 0x20u);
    writeGuestU32(0x10553120u, 8u);
    writeGuestU32(0x10553124u, 0x10000u);
    writeGuestU32(0x10553128u, 0x10000u);
    writeGuestU32(0x1055312cu, 0x10000u);
    writeGuestU32(0x10553130u, 0x400u);
    writeGuestU8(0x1055313du, 1u);
    writeGuestU8(0x1055313eu, 0u);
    writeGuestU8(0x1055313fu, 1u);
    writeGuestU8(0x10553140u, 0u);
    writeGuestU8(0x10553141u, 0u);
    writeGuestU8(0x10553160u, 7u);
    writeGuestU32(0x10553134u, 0x400u);
    writeGuestU32(0x10553138u, 0x400u);
    writeGuestU32(0x10553144u, 0x102bfe98u);
    writeGuestU8(0x10553161u, 9u);
    writeGuestU8(0x10553162u, 7u);
    writeGuestU8(0x10553163u, 5u);
    writeGuestU32(0x10553148u, 0u);
    writeGuestU32(0x1055314cu, 0u);
    writeGuestU32(0x10553150u, 0u);
    writeGuestU32(0x10553154u, 0u);
    writeGuestU32(0x10553158u, 0u);
    writeGuestU32(0x1055315cu, 4u);
    writeGuestU8(0x10553164u, 0x12u);
}

void updateCameraRig_03350028(u8* self, const u8* param2, const u8* param3, u32 param4, u32 a4,
                              f32 f1) {
    botw::GuestLocal<std::array<u8, 112>> stackBuf;
    u8* const base = stackBuf.ptr()->data();
    u8* const vecA = base + 0x00u;
    u8* const mtx = base + 0x0cu;
    u8* const ctx = base + 0x3cu;
    u8* const flagPtr = base + 0x48u;

    copyVec3(vecA, 0x10549dd0u);
    copyMatrix34FromGuest(mtx, 0x10549864u);

    writeU8(base + 0x65u, 0u);
    writeU32(base + 0x4cu, 0u);
    writeU8(flagPtr, 0u);
    writeU8(base + 0x64u, 0u);

    copyVec3(ctx, 0x10549de8u);
    writePtr(base + 0x50u, self + 0x78u);
    writePtr(base + 0x54u, self + 0x98u);
    writePtr(base + 0x58u, self + 0xb8u);
    writePtr(base + 0x5cu, self + 0xd8u);
    writePtr(base + 0x60u, self + 0x100u);

    callVoid(0x0334b26cu, self, vecA, param2, param3, a4, f1);
    callVoid(0x0334dd38u, self, mtx, ctx, vecA, param4, readU8(flagPtr));

    u8* const res = callPtr(0x0334e304u, self, mtx, vecA);
    u8* const res1 = callPtr(0x0334e454u, res, self + 0x128u, readGuestPtr(0x1046d8d8u), 0u);
    u8* const res2 = callPtr(0x0334e454u, res1, self + 0x138u, readGuestPtr(0x1046d8dcu), 0u);
    u8* const res3 = callPtr(0x0334e454u, res2, self + 0x148u, readPtr(self + 0x18u), 1u);

    callVoid(0x0334e554u, res3, self + 0xd8u, self + 0x128u);
    callVoid(0x0334e554u, self, self + 0x100u, self + 0x148u);
    callVoid(0x0334ea80u, self, mtx);
    callVoid(0x0334ec78u, self, mtx, vecA);
    callVoid(0x0334ef0cu, self, vecA);
    callVoid(0x0334f08cu, self, vecA);
    callVoid(0x0334f508u, self, vecA);
    callVoid(0x0334f790u, self, vecA);
}

u32 bindModelAnimation_031b3f24(u8* self, u8* mtx, u8* resHandle) {
    u8* const res = callPtr(0x037e61a8u, resHandle);
    u8* const rtti = getGuardedRtti(0x1049282cu, 0x10492830u, 0x1028eaf8u);
    if (res == nullptr || vcallAt<s32>(res, 0x00u, 0x0cu, rtti) == 0) {
        return 0u;
    }

    u8* const modelPtr = readPtr(res + 0x24u);
    if (modelPtr != nullptr) {
        callVoid(0x03c6fe5cu, mtx, modelPtr + 0x60u);
        writeU32(self + 0x280u, 0u);
        writePtr(self + 0x27cu, modelPtr);
        if (callS32(0x0318f9f4u, self + 0x27cu) < 1) {
            return 0u;
        }
        if (callS32(0x0318fa10u, self + 0x27cu, 0u) < 1) {
            return 0u;
        }
    } else {
        u8* const altModel = readPtr(res + 0x28u);
        if (altModel != nullptr) {
            u8* const target = readPtr(self + 0x284u);
            writePtr(target + 0x00u, altModel);
            writeU8(target + 0xf0u, 1u);

            botw::GuestLocal<std::array<u8, 48>> tmpMtx;
            copyMatrix34FromPtr(tmpMtx.ptr()->data(), mtx);
            callVoid(0x03c6fe5cu, tmpMtx.ptr()->data(), target + 0x08u);
            writeU32(self + 0x27cu, 0u);
            writePtr(self + 0x280u, readPtr(self + 0x284u));
        }
    }

    callVoid(0x0318f828u, readGuestF32(0x1028edb4u), self + 0x27cu, 0u, 0u);
    return 1u;
}

u32 copyActorHandlePosition_03176704(const u8* slot, u8* outPos) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x08u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x00u, 0u);

    if (readS32(slot + 0x08u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(slot + 0x04u));
    u8* actor =
        callPtr(0x0378d8dcu, readPtr(slot + 0x04u), readS32(slot + 0x08u), readU8(slot + 0x0cu));
    s32 valid = 0;
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x1028aeacu);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, rtti) == 0) {
            actor = nullptr;
        }
        valid = callS32(0x031f9dc0u, handle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (valid == 0) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    const u8* const posPtr = callPtr(0x030e3b74u, handle);
    copyVec3FromPtr(outPos, posPtr);
    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

s32 uploadShaderStageBuffers_03975968(u8* self, u8* param2, const u8* srcRange, s32 totalBytes) {
    s32 written = 0;
    if ((readU8(self + 0x790u) & 1u) != 1u) {
        const auto getStageCount = [self] {
            return static_cast<s32>(readU8(readPtr(self + 0x04u) + 0x17u));
        };
        if (getStageCount() > 0) {
            botw::GuestLocal<std::array<u8, 32>> stackBuf;
            u8* const base = stackBuf.ptr()->data();
            u8* const chunkDesc = base + 0x00u;
            u8* const lockCtx = base + 0x0cu;

            for (s32 i = 0; i < getStageCount(); ++i) {
                u8* const entry = readPtr(self + 0x788u) + static_cast<u32>(i) * 0x20u;
                callVoid(0x03a4d518u, lockCtx);
                callVoid(0x03a4d510u, lockCtx, entry);

                u32 chunkSize = static_cast<u32>(totalBytes - written);
                if (chunkSize > 0x400000u) {
                    chunkSize = 0x400000u;
                }
                writeU32(chunkDesc + 0x00u, readU32(srcRange + 0x00u));
                writeU32(chunkDesc + 0x04u, static_cast<u32>(written) + readU32(srcRange + 0x04u));
                writeU32(chunkDesc + 0x08u, readU32(srcRange + 0x08u));

                callVoid(0x03a74610u, entry, chunkDesc, chunkSize);
                callVoid(0x030c08e0u, readGuestPtr(0x1046c92cu));

                if (callS32(0x03a748a4u, entry) != 0) {
                    const u8* const curHdr = readPtr(self + 0x04u);
                    const s32 relOff = readS32(curHdr + 0x24u);
                    const u8* const tableElem =
                        (relOff != 0) ? (curHdr + 0x24u + relOff + static_cast<u32>(i) * 0x1cu)
                                      : guestPtr(static_cast<u32>(i) * 0x1cu);
                    callVoid(0x03c0b094u, tableElem, 0u, readU16(tableElem + 0x0cu), 1u);
                    callVoid(0x03a748fcu, entry);
                }

                written += static_cast<s32>((readU32(entry + 0x14u) + 0x1fu) & 0xffffffe0u);
                callVoid(0x030c0900u, readGuestPtr(0x1046c92cu));
                callVoid(0x03a4d5b0u, lockCtx, 2u);
            }
        }
    }

    const s32 extraSize = readS32(self + 0x7a0u);
    if (extraSize != 0) {
        writeU32(self + 0x794u, readU32(srcRange + 0x00u));
        writeU32(self + 0x798u, static_cast<u32>(written) + readU32(srcRange + 0x04u));
        writeU32(self + 0x79cu, readU32(srcRange + 0x08u));
        callVoid(0x03974aacu, self, param2);
        written += extraSize;
    }
    return written;
}

s32 sumActorSlotFlagsA_03290f84(const u8* self) { return sumActorSlotValues(self, 0x1054cc50u); }

s32 sumActorSlotFlagsB_0329129c(const u8* self) { return sumActorSlotValues(self, 0x1054cc60u); }

s32 sumActorSlotFlagsC_03291768(const u8* self) { return sumActorSlotValues(self, 0x1054cc70u); }

s32 sumActorSlotFlagsD_03291bfc(const u8* self) { return sumActorSlotValues(self, 0x1054cc80u); }

s32 sumActorSlotFlagsE_03291f14(const u8* self) { return sumActorSlotValues(self, 0x1054cc90u); }

s32 sumActorSlotFlagsF_032926f4(const u8* self) { return sumActorSlotValues(self, 0x1054ccd8u); }

void dispatchActorEffectAt_036322ec(const u8* self, const u8* pos) {
    botw::GuestLocal<std::array<u8, 64>> stackBuf;
    u8* const base = stackBuf.ptr()->data();
    u8* const handle = base + 0x00u;
    u8* const mtx = base + 0x0cu;

    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    if (readS32(self + 0x7c0u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(self + 0x7bcu));
        u8* actor = callPtr(0x0378d8dcu, readPtr(self + 0x7bcu), readS32(self + 0x7c0u),
                            readU8(self + 0x7c4u));
        if (actor != nullptr) {
            u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102fe728u);
            if (vcallAt<s32>(actor, 0xe8u, 0x0cu, rtti) == 0) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, handle, actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }

    copyMatrix34FromGuest(mtx, 0x10549864u);
    writeU32(mtx + 0x0cu, readU32(pos + 0x00u));
    writeU32(mtx + 0x1cu, readU32(pos + 0x04u));
    writeU32(mtx + 0x2cu, readU32(pos + 0x08u));

    callVoid(0x030e0e24u, handle, mtx, 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
    callVoid(0x031f9d70u, handle, 2u);
}

u8* createPhysicsShapeB_03497324(u8* body, u8* shapeDesc, u8* param3, const u8* layerCfg) {
    return initPhysicsShapeWithFlags(body, shapeDesc, param3, layerCfg, 0x10486fd4u, 0x104881e0u,
                                     0x034af530u, 0x03494338u);
}

u8* createPhysicsShapeD_0349874c(u8* body, u8* shapeDesc, u8* param3, const u8* layerCfg) {
    return initPhysicsShapeWithFlags(body, shapeDesc, param3, layerCfg, 0x1048ca90u, 0x1048ca8cu,
                                     0x034b27b4u, 0x03495c98u);
}

u8* getLinkedActorNameCStr_0336a09c(const u8* self) {
    const u8* const slot = readPtr(self + 0x04u);
    if (slot == nullptr) {
        u8* const fallback = readPtr(self + 0x00u);
        if (fallback != nullptr) {
            return fallback + 0x04u;
        }
        return guestPtr(0x10549fecu);
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x00u, 0u);
    writeU8(handle + 0x08u, 0u);

    resolveActorHandleBySlot(slot, handle, 0x102b5d9cu);
    if (readU32(handle + 0x04u) != 0u) {
        u8* const nameStr = callPtr(0x030e0578u, handle);
        callVoid(0x031f9d70u, handle, 2u);
        return nameStr;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return guestPtr(0x10549fecu);
}

u32 updateActorModelState_037a91ac(u8* self, u8* param2) {
    u8* const modelObj = readPtr(self + 0x3a0u);
    if (modelObj == nullptr) {
        return 0u;
    }

    const u32 flags = readU32(modelObj + 0x14u);
    if (callS32(0x037a8b30u, self) == 0) {
        writeU32(modelObj + 0x14u, flags & 0xffefffffu);
    } else {
        writeU32(modelObj + 0x14u, flags | 0x00100000u);
    }

    const s32 ok = callS32(0x034bf5b8u, readF32(self + 0x274u), readPtr(self + 0x3a0u),
                           readPtr(self + 0x330u), param2);
    if (ok == 0) {
        u8* const curModel = readPtr(self + 0x3a0u);
        if (curModel != nullptr) {
            vcallAt<void>(curModel, 0x00u, 0x14u, 3u);
        }
        writeU32(self + 0x3a0u, 0u);
        return 0u;
    }

    if (callS32(0x037966a8u, self) == 0 &&
        callS32(0x034c37f0u, readPtr(self + 0x3a0u), readPtr(self + 0x0f4u)) != 0 &&
        callS32(0x0348609cu, readPtr(self + 0x0f4u)) == 2) {
        callVoid(0x037978e4u, self, 3u);
    } else {
        callVoid(0x03799cd4u, self, 3u);
    }

    return (callS32(0x03127ba0u, self + 0x3a4u, self, param2) != 0) ? 1u : 0u;
}

u32 dispatchBymlFactory_0392d1b4(const u8* bymlNode) {
    botw::GuestLocal<std::array<u8, 20>> stackBuf;
    u8* const base = stackBuf.ptr()->data();
    u8* const subNodeSlot = base + 0x00u;
    u8* const outerKeyStr = base + 0x04u;
    u8* const innerKeyStr = base + 0x0cu;

    writeU32(outerKeyStr + 0x00u, readGuestU32(0x1047d064u));
    writeU32(outerKeyStr + 0x04u, kSafeStringVtblAddr);
    const u32 outerHash = callU32(0x03acfdbcu, outerKeyStr);
    s32 idx = callS32(0x03adf2c8u, bymlNode, outerHash);

    if (idx == -1) {
        writeU32(subNodeSlot, 0u);
    } else {
        const u8* const root = readPtr(bymlNode + 0x00u);
        const u32 entryOff =
            static_cast<u32>(readU16(root + 0x0au)) * 4u + static_cast<u32>(idx) * 8u;
        writePtr(subNodeSlot, root + entryOff);
    }

    writeU32(innerKeyStr + 0x00u, readGuestU32(0x1047d068u));
    writeU32(innerKeyStr + 0x04u, kSafeStringVtblAddr);
    const u32 innerHash = callU32(0x03acfdbcu, innerKeyStr);
    idx = callS32(0x03adea7cu, subNodeSlot, innerHash);
    if (idx == -1) {
        return 0u;
    }

    const u8* const subNode = readPtr(subNodeSlot);
    const u8* const itemNode =
        subNode + static_cast<u32>(readU16(subNode + 0x06u)) * 4u + static_cast<u32>(idx) * 8u;
    if (itemNode == nullptr) {
        return 0u;
    }

    const u32 typeIdx = readU32(itemNode + (readU32(itemNode + 0x04u) & 0xffffffu) * 4u);
    if (typeIdx > 0x6au) {
        return 0u;
    }

    const u8* tableEntry = readGuestPtr(0x10595368u);
    if (typeIdx < readGuestU32(0x10595364u)) {
        tableEntry += typeIdx * 0x10u;
    }
    return callU32(readU32(tableEntry + 0x04u), typeIdx, bymlNode);
}

void notifyActorSlotGroup_032934bc(const u8* self, u8* param2) {
    const u8* const slots = self + 0x08u;
    for (u32 i = 0u; i < 6u; ++i) {
        const u8* const slot = slots + i * 0x0cu;
        if (callS32(0x0378da88u, slot) == 0) {
            continue;
        }
        botw::GuestLocal<std::array<u8, 12>> handleBuf;
        u8* const handle = handleBuf.ptr()->data();
        writeU8(handle + 0x08u, 0u);
        writeU8(handle + 0x00u, 0u);
        writeU32(handle + 0x04u, 0u);

        resolveActorHandleBySlot(slot, handle, 0x102a22b0u);
        callVoid(0x030e0bd0u, handle, param2);
        callVoid(0x031f9d70u, handle, 2u);
    }
}

u32 resolvePrimaryActorHandle_0317df40(u8* self, u8* outHandle) {
    if (outHandle == nullptr || callS32(0x0378da88u, self + 0x18u) == 0 ||
        callS32(0x0378dbbcu, self + 0x18u, 0u) != 0) {
        return 0u;
    }

    if (readS32(self + 0x1cu) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(self + 0x18u));
    u8* actor =
        callPtr(0x0378d8dcu, readPtr(self + 0x18u), readS32(self + 0x1cu), readU8(self + 0x20u));
    s32 valid = 0;
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x1028b420u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, rtti) == 0) {
            actor = nullptr;
        }
        valid = callS32(0x031f9dc0u, outHandle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return (valid != 0) ? 1u : 0u;
}

u32 findMatchingActorInList_0328680c(u8* self, const u8* targetHandle, const u8* listIterSpec,
                                     const u8* endIter) {
    botw::GuestLocal<std::array<u8, 24>> stackBuf;
    u8* const iter = stackBuf.ptr()->data();
    u8* const matchedHandle = stackBuf.ptr()->data() + 0x08u;

    writePtr(iter + 0x00u, readPtr(listIterSpec + 0x00u));
    writePtr(iter + 0x04u, readPtr(listIterSpec + 0x04u));
    if (u8* const owner = readPtr(iter + 0x00u); owner != nullptr) {
        callVoid(0x030bb7f0u, owner + 0x08u);
    }

    while (readPtr(iter + 0x04u) != readPtr(endIter + 0x04u)) {
        if (vcallAt<s32>(self, 0x08u, 0x3cu, iter) != 0) {
            writeU8(matchedHandle + 0x00u, 0u);
            writeU32(matchedHandle + 0x04u, 0u);
            writeU8(matchedHandle + 0x08u, 0u);
            callVoid(0x032865b4u, self, iter, matchedHandle);
            if (readU32(targetHandle + 0x04u) == readU32(matchedHandle + 0x04u)) {
                callVoid(0x031f9d70u, matchedHandle, 2u);
                if (u8* const owner = readPtr(iter + 0x00u); owner != nullptr) {
                    callVoid(0x030bb7f8u, owner + 0x08u);
                }
                return 1u;
            }
            callVoid(0x031f9d70u, matchedHandle, 2u);
        }

        // The virtual function above may have moved the iterator.
        u8* const owner = readPtr(iter + 0x00u);
        const s32 nodeOff = readS32(owner + 0x5cu);
        u8* const nextNode = readPtr(readPtr(iter + 0x04u) + nodeOff + 0x04u);
        writePtr(iter + 0x04u, nextNode != owner + 0x50u ? nextNode - nodeOff : nullptr);
    }

    if (u8* const owner = readPtr(iter + 0x00u); owner != nullptr) {
        callVoid(0x030bb7f8u, owner + 0x08u);
    }
    return 0u;
}

f32 calcWeaponTrailOffset_032c5f38(u8* self) {
    const f32 fallbackVal = readGuestF32(0x102a7834u);
    const u8* const compTable = readPtr(readPtr(self + 0x00u) + 0x39cu);
    const u8* const weaponComp = readPtr(compTable + 0x78u);
    if (weaponComp == nullptr) {
        return fallbackVal;
    }

    const u8* entryPtr = readPtr(weaponComp + 0x244u);
    if (readU32(weaponComp + 0x240u) > 0x1eu) {
        entryPtr += 0x1eu * 4u;
    }
    const u8* const entry = readPtr(entryPtr);
    if (entry == nullptr) {
        return fallbackVal;
    }

    botw::GuestLocal<std::array<u8, 88>> stackBuf;
    u8* const base = stackBuf.ptr()->data();
    u8* const outVec = base + 0x00u;
    u8* const vec = base + 0x0cu;
    u8* const mtx = base + 0x18u;
    u8* const nameStr = base + 0x48u;
    u8* const outDist = base + 0x50u;

    writeF32(outDist, fallbackVal);
    copyVec3FromPtr(vec, entry + 0x80u);
    writeU32(nameStr + 0x04u, kSafeStringVtblAddr);
    u8* const boneName = readPtr(entry + 0xa8u);
    writePtr(nameStr + 0x00u, boneName);
    copyMatrix34FromPtr(mtx, self + 0x6cu);

    if (readU8(boneName) == readGuestU8(kNullCharAddr)) {
        const f32 res = callF32(0x032c5818u, self, mtx, vec);
        writeF32(self + 0x9cu, fallbackVal);
        writeF32(self + 0xa0u, fallbackVal);
        writeF32(self + 0xa4u, fallbackVal);
        return res;
    }

    callVoid(0x032c58bcu, outVec, self, mtx, vec, nameStr, outDist);
    writeF32(self + 0x9cu, readF32(outVec + 0x00u));
    writeF32(self + 0xa0u, readF32(outVec + 0x04u));
    writeF32(self + 0xa4u, readF32(outVec + 0x08u));
    return readF32(outDist);
}

u8* constructPhysicsPoseState_034a4078(u8* self, u8* param2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xacu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0349ebacu, self, param2);
    writeU32(self + 0x0cu, 0x102cb380u);
    callVoid(0x034a4010u, self + 0x10u);

    const u32 cZeroBits = readGuestU32(0x102cb33cu);
    copyVec3(self + 0x28u, 0x10549dd0u);
    writeU32(self + 0x34u, cZeroBits);
    copyVec3(self + 0x38u, 0x10549dd0u);
    writeU32(self + 0x44u, cZeroBits);
    copyVec3(self + 0x48u, 0x10549dd0u);
    writeU32(self + 0x54u, 0u);

    copyMatrix34FromGuest(self + 0x58u, 0x10549864u);

    writeU32(self + 0x88u, readGuestU32(0x102cb338u));
    copyVec3(self + 0x8cu, 0x10549dd0u);
    writeU32(self + 0x98u, readGuestU32(0x10549c08u));
    writeU32(self + 0x9cu, readGuestU32(0x10549c0cu));
    writeU32(self + 0xa0u, readGuestU32(0x10549c10u));
    writeU32(self + 0xa4u, readGuestU32(0x10549c14u));
    writeU32(self + 0xa8u, 0u);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x0361f4dc, &ksys::constructSoundParamMgr_0361f4dc);
BOTW_EXPORT(0x035db858, &ksys::checkActorGroundSupport_035db858);
BOTW_EXPORT(0x031e8a9c, &ksys::constructResLoadEntry_031e8a9c);
BOTW_EXPORT(0x03776acc, &ksys::constructShaderParamGroup_03776acc);
BOTW_EXPORT(0x039a5c5c, &ksys::constructRenderPipelineMgr_039a5c5c);
BOTW_EXPORT(0x031ce948, &ksys::constructPathDescEntry_031ce948);
BOTW_EXPORT(0x035a48b0, &ksys::updateTerrainGridBounds_035a48b0);
BOTW_EXPORT(0x03933e90, &ksys::allocAglParamGroup_03933e90);
BOTW_EXPORT(0x035bde54, &ksys::computePackedBoxBounds_035bde54);
BOTW_EXPORT(0x0364dc68, &ksys::constructColorParamObjA_0364dc68);
BOTW_EXPORT(0x0364da60, &ksys::constructColorParamObjB_0364da60);
BOTW_EXPORT(0x0317890c, &ksys::constructActorSensorBox_0317890c);
BOTW_EXPORT(0x0340bac0, &ksys::initWorldSystemDefaults_0340bac0);
BOTW_EXPORT(0x03350028, &ksys::updateCameraRig_03350028);
BOTW_EXPORT(0x031b3f24, &ksys::bindModelAnimation_031b3f24);
BOTW_EXPORT(0x03176704, &ksys::copyActorHandlePosition_03176704);
BOTW_EXPORT(0x03975968, &ksys::uploadShaderStageBuffers_03975968);
BOTW_EXPORT(0x03290f84, &ksys::sumActorSlotFlagsA_03290f84);
BOTW_EXPORT(0x0329129c, &ksys::sumActorSlotFlagsB_0329129c);
BOTW_EXPORT(0x03291768, &ksys::sumActorSlotFlagsC_03291768);
BOTW_EXPORT(0x03291bfc, &ksys::sumActorSlotFlagsD_03291bfc);
BOTW_EXPORT(0x03291f14, &ksys::sumActorSlotFlagsE_03291f14);
BOTW_EXPORT(0x032926f4, &ksys::sumActorSlotFlagsF_032926f4);
BOTW_EXPORT(0x036322ec, &ksys::dispatchActorEffectAt_036322ec);
BOTW_EXPORT(0x03497324, &ksys::createPhysicsShapeB_03497324);
BOTW_EXPORT(0x0349874c, &ksys::createPhysicsShapeD_0349874c);
BOTW_EXPORT(0x0336a09c, &ksys::getLinkedActorNameCStr_0336a09c);
BOTW_EXPORT(0x037a91ac, &ksys::updateActorModelState_037a91ac);
BOTW_EXPORT(0x0392d1b4, &ksys::dispatchBymlFactory_0392d1b4);
BOTW_EXPORT(0x032934bc, &ksys::notifyActorSlotGroup_032934bc);
BOTW_EXPORT(0x0317df40, &ksys::resolvePrimaryActorHandle_0317df40);
BOTW_EXPORT(0x0328680c, &ksys::findMatchingActorInList_0328680c);
BOTW_EXPORT(0x032c5f38, &ksys::calcWeaponTrailOffset_032c5f38);
BOTW_EXPORT(0x034a4078, &ksys::constructPhysicsPoseState_034a4078);
