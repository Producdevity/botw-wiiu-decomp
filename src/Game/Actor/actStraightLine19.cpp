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
[[maybe_unused]] constexpr u32 kFixedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kOSGetTimeAddr = 0x040050a8u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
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

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline void emitVec3ParamPackAction(u8* self, u32 ctorDbg, u32 dtorDbg,
                                                     u32 keyStrAddr, const u8* vecPtr,
                                                     u32 actionNameAddr) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, ctorDbg);
    writeU32(paramPack + 0x680u, 0u);
    writeSafeString(keyStr, keyStrAddr);
    callVoid(0x030ec7dcu, paramPack, vecPtr, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, dtorDbg, 0u, 0u);
}

[[maybe_unused]] inline void initGlobalMatEntries18(u32 baseAddr, u32 valE, u32 valF, u32 valG) {
    writeGuestU32(baseAddr + 0x00u, valE);
    writeGuestU32(baseAddr + 0x04u, valF);
    writeGuestU32(baseAddr + 0x08u, valF);
    writeGuestU32(baseAddr + 0x0cu, valF);
    writeGuestU32(baseAddr + 0x10u, valE);
    writeGuestU32(baseAddr + 0x14u, valF);
    writeGuestU32(baseAddr + 0x18u, valF);
    writeGuestU32(baseAddr + 0x1cu, valF);
    writeGuestU32(baseAddr + 0x20u, valE);
    writeGuestU32(baseAddr + 0x24u, valG);
    writeGuestU32(baseAddr + 0x28u, valF);
    writeGuestU32(baseAddr + 0x2cu, valF);
    writeGuestU32(baseAddr + 0x30u, valF);
    writeGuestU32(baseAddr + 0x34u, valG);
    writeGuestU32(baseAddr + 0x38u, valF);
    writeGuestU32(baseAddr + 0x3cu, valF);
    writeGuestU32(baseAddr + 0x40u, valF);
    writeGuestU32(baseAddr + 0x44u, valG);
}

[[maybe_unused]] inline void initGlobalMatTable24(u32 baseAddr, u32 hdr4, u32 hdr8, u32 hdrC,
                                                  u32 hdr10, u32 valE, u32 valF, u32 valG) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, hdr4);
    writeGuestU32(baseAddr + 0x08u, hdr8);
    writeGuestU32(baseAddr + 0x0cu, hdrC);
    writeGuestU32(baseAddr + 0x10u, hdr10);
    writeGuestU32(baseAddr + 0x14u, 0x008004efu);
    initGlobalMatEntries18(baseAddr + 0x18u, valE, valF, valG);
}

[[maybe_unused]] inline void releaseEffectSlot(u8* slot, u32 strAddr) {
    u8* handle = readPtr(slot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(strAddr), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(slot);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(strAddr),
                 readU32(readPtr(curHandle + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(slot), 0xffffffffu);
    }
}

[[maybe_unused]] inline u32 queryAndApplySubSlot(u8* self, u32 probeFn) {
    if (readGuestU32(0x1046ca84u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x34>> ctxBuf;
    u8* ctx = ctxBuf.ptr()->data();

    const u32 defaultF = readGuestU32(0x100c4f94u);
    writeU32(ctx + 0x00u, 0u);
    writeU32(ctx + 0x04u, 0u);
    writeU32(ctx + 0x08u, 0u);
    writeU32(ctx + 0x0cu, 0u);
    *(ctx + 0x10u) = 0u;
    writeU32(ctx + 0x14u, 0u);
    writeU32(ctx + 0x18u, 0u);
    writeU32(ctx + 0x1cu, defaultF);
    writeU32(ctx + 0x20u, defaultF);
    *(ctx + 0x24u) = 0u;
    *(ctx + 0x25u) = 0u;
    writeU32(ctx + 0x28u, defaultF);
    writeU32(ctx + 0x2cu, defaultF);
    *(ctx + 0x30u) = 0u;
    *(ctx + 0x31u) = 0u;

    if (callU32(probeFn, ctx) == 0u) {
        return 0u;
    }
    return callU32(0x0249d0ccu, self, ctx);
}

[[maybe_unused]] inline void formatNamedAnimAndEmitAction(u8* self, u32 strVtable, u32 fmtAddr,
                                                          u32 actionNameAddr) {
    botw::GuestLocal<std::array<u8, 0x1c>> strBuf;
    u8* str = strBuf.ptr()->data();

    writePtr(str + 0x00u, str + 0x0cu);
    writeU32(str + 0x04u, kFixedSafeStringVtable);
    writeU32(str + 0x08u, 0x10u);
    callVoid(0x030b0fbcu, str);
    *(readPtr(str + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(str + 0x04u, strVtable);

    const u32 animArg = callU32(0x0281c5b4u, self);
    callVoid(0x030b0e10u, str, guestPtr(fmtAddr), animArg);
    callVoid(0x0370ee34u, readPtr(readPtr(self) + 0x394u), 0x2fu, str, 0u);
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), 0u);
}

[[maybe_unused]] inline u32 pickRandomScaledInRange(u32 minVal, u32 maxVal) {
    if (minVal == maxVal) {
        return maxVal;
    }
    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 delta = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(delta)) >> 32) + minVal;
}

} // namespace

namespace uking {

u32 checkTargetInCylinderRange_0210a508(u8* self) {
    u8* actor = readPtr(self);
    const f32 actorX = readF32(actor + 0x204u);
    const f32 actorY = readF32(actor + 0x214u);
    const f32 actorZ = readF32(actor + 0x224u);

    botw::GuestLocal<std::array<u8, 0x0c>> targetPosBuf;
    u8* targetPos = targetPosBuf.ptr()->data();

    u8* paramHolder = callPtr(0x0210a4ccu, self, targetPos);
    const f32 dx = readF32(targetPos + 0x00u) - actorX;
    const f32 dz = readF32(targetPos + 0x08u) - actorZ;
    const f32 sqDist = std::fmaf(dx, dx, dz * dz);

    f32 invLen = readGuestF32(0x10022e68u);
    if (sqDist > invLen) {
        invLen = rsqrtFast(sqDist, 0x10022e70u, 0x10022e6cu);
    }

    if (invLen * sqDist > readF32(readPtr(paramHolder + 0x1cu))) {
        return 0u;
    }
    return !(std::fabs(readF32(targetPos + 0x04u) - actorY) > readF32(readPtr(paramHolder + 0x20u)))
               ? 1u
               : 0u;
}

void enterActionSetAngleAndTimer_023e93c0(u8* self) {
    u8* actor = readPtr(self);
    callVoid(0x02b7f998u, self + 0x28u, actor);

    const f32 angle = callF32(0x03c6fcf0u, actor + 0x268u);
    writeF32(self + 0x50u, angle);

    s32 mode = static_cast<s32>(static_cast<s8>(*(readPtr(self + 0x20u) + 0x03u)));
    writeU32(self + 0x4cu, static_cast<u32>(mode));
    if (mode == 0) {
        const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        mode = static_cast<s32>(static_cast<s8>((rnd & 2u) - 1u));
        writeU32(self + 0x4cu, static_cast<u32>(mode));
    }

    const f32 scaled =
        ppcS32BiasToF32(static_cast<u32>(mode), 0x100a6da0u) * readGuestF32(0x100a6da8u);
    callVoid(0x03713060u, readPtr(actor + 0x394u), 9u, 0u, scaled);
    *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
}

u32 checkActorSubSlotInactive_025d0070(u8* self) {
    u8* actor = readPtr(self);
    u8* sub = readPtr(actor + 0x38cu);
    if (sub == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x20>> ctxBuf;
    u8* ctx = ctxBuf.ptr()->data();

    writeU32(ctx + 0x00u, 0xffffffffu);
    writeU32(ctx + 0x04u, 0u);
    writeU32(ctx + 0x08u, 0u);
    writeU32(ctx + 0x0cu, 0u);
    writeU32(ctx + 0x10u, 0x101b132cu);
    writePtr(ctx + 0x14u, actor);
    *(ctx + 0x18u) = 0u;
    writeU32(ctx + 0x1cu, 0u);

    u8* handle = readPtr(sub + 0x1c8u);
    if (handle == nullptr) {
        callVoid(0x03180688u, ctx, 0u);
        return 1u;
    }

    const u32 active = callU32(0x03180344u, handle, ctx);
    callVoid(0x03180688u, ctx, 0u);
    return active == 0u ? 1u : 0u;
}

void emitGuardianTargetPosAction_0268a1ac(u8* self) {
    callVoid(0x0379864cu, readPtr(self), self + 0x68u);
    writeU32(self + 0x6cu, readU32(readPtr(self) + 0x214u));

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x0268b234u);
    writeU32(paramPack + 0x680u, 0u);
    writeSafeString(keyStr, 0x10109a80u);
    u8* targetPos = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, paramPack, targetPos, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10109a8cu), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x0268b2d0u, 0u, 0u);
}

void startSubHitboxAttack_02842378(u8* self, u8* hitboxParam) {
    u8* actor = readPtr(self);
    callVoid(0x02c19ac4u, actor, hitboxParam, actor + 0x1f8u);

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self));
    const f32 scale = ppcS32BiasToF32(readU32(readPtr(self + 0x34u)), 0x10143998u);
    callVoid(0x02c14f90u, atkMgr, readU32(readPtr(self + 0x28u)), readU32(readPtr(self + 0x24u)),
             readU32(readPtr(self + 0x3cu)), readU32(readPtr(self + 0x38u)),
             readU32(readPtr(self + 0x30u)), readU32(readPtr(self + 0x2cu)),
             readU32(readPtr(self + 0x20u)), scale, 0u, 1u, 0xffffffffu);
}

void initGlobalMatTableB_029b9e2c() {
    initGlobalMatTable24(0x104f723cu, readGuestU32(0x1017bb40u), readGuestU32(0x1017bb50u),
                         readGuestU32(0x1017bb38u), readGuestU32(0x1017bb3cu),
                         readGuestU32(0x1017bb44u), readGuestU32(0x1017bb48u),
                         readGuestU32(0x1017bb4cu));
}

void initGlobalMatTableC_029c6a48() {
    initGlobalMatTable24(0x104f822cu, readGuestU32(0x1017dc10u), readGuestU32(0x1017dc20u),
                         readGuestU32(0x1017dc08u), readGuestU32(0x1017dc0cu),
                         readGuestU32(0x1017dc14u), readGuestU32(0x1017dc18u),
                         readGuestU32(0x1017dc1cu));
}

void initGlobalMatTableD_029c72ac() {
    writeGuestU32(0x104f828cu, readGuestU32(0x1017dd18u));
    writeGuestU32(0x104f8290u, readGuestU32(0x1017dd24u));
    writeGuestU32(0x104f8294u, 0u);
    writeGuestU32(0x104f8298u, readGuestU32(0x1017dd10u));
    writeGuestU32(0x104f829cu, readGuestU32(0x1017dd14u));
    writeGuestU32(0x104f82a0u, 0x008004efu);
    initGlobalMatEntries18(0x104f82a4u, readGuestU32(0x1017dd1cu), readGuestU32(0x1017dca4u),
                           readGuestU32(0x1017dd20u));
}

void initGlobalMatTableE_029d4454() {
    initGlobalMatTable24(0x104f9ba0u, readGuestU32(0x10180844u), readGuestU32(0x10180854u),
                         readGuestU32(0x1018083cu), readGuestU32(0x10180840u),
                         readGuestU32(0x10180848u), readGuestU32(0x1018084cu),
                         readGuestU32(0x10180850u));
}

void initGlobalMatTableF_029d6e48() {
    initGlobalMatTable24(0x104f9e24u, readGuestU32(0x10181588u), readGuestU32(0x10181594u),
                         readGuestU32(0x10181580u), readGuestU32(0x10181584u),
                         readGuestU32(0x10181570u), readGuestU32(0x1018158cu),
                         readGuestU32(0x10181590u));
}

u32 tryRandomChanceOrResetTimer_024e9408(u8* self) {
    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unitRand = std::bit_cast<f32>((rnd >> 9) | 0x3f800000u) - readGuestF32(0x100cd2bcu);
    if (unitRand * readGuestF32(0x100cd2c0u) < readF32(readPtr(self + 0x58u))) {
        callVoid(0x024e9358u, self);
        return 1u;
    }

    writeF32(self + 0x60u, ppcS32BiasToF32(readU32(readPtr(self + 0x4cu)), 0x100cd298u));
    return 0u;
}

u32 isPlayerFurtherThanMinHorizDist_02625fa8(u8* self) {
    u8* actor = readPtr(self);
    const f32 actorX = readF32(actor + 0x204u);
    const f32 actorZ = readF32(actor + 0x224u);

    const u8* playerPos = callPtr(0x02b62a40u);
    const f32 dz = readF32(playerPos + 0x08u) - actorZ;
    const f32 dx = readF32(playerPos + 0x00u) - actorX;
    const f32 sqDist = std::fmaf(dx, dx, dz * dz);

    f32 invLen = readGuestF32(0x100f9f14u);
    if (sqDist > invLen) {
        invLen = rsqrtFast(sqDist, 0x100f9f1cu, 0x100f9f18u);
    }
    return (invLen * sqDist > readGuestF32(0x100f9f20u)) ? 1u : 0u;
}

void dispatchCarryBoxSubAction_02a097dc(u8* self, u8* argA, u8* argB, u32 flags) {
    if (callU32(0x02a086c8u, self) != 0u) {
        callVoid(0x02a08da0u, self, argA, argB, flags);
        return;
    }

    if (((readU32(self + 0x50u) >> 1) & 1u) == 0u) {
        callVoid(0x02a094a0u, self, argA, argB, flags);
        return;
    }
    callVoid(0x02a07c2cu, self, argA, argB, flags);
}

void loadDungeonMoveExtraParams_0207709c(u8* self) {
    callVoid(0x02173138u, self);

    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x1000d234u);
    callVoid(0x030e9d18u, self, self + 0x60u, keyStr);
    writeSafeString(keyStr, 0x1000d248u);
    callVoid(0x030e9ff4u, self, self + 0x64u, keyStr);
    writeSafeString(keyStr, 0x1000d21cu);
    callVoid(0x030ea03cu, self, self + 0x68u, keyStr);
    writeSafeString(keyStr, 0x1000d228u);
    callVoid(0x030ea03cu, self, self + 0x6cu, keyStr);
}

void enterActionResetSpeedAndTimer_024302c4(u8* self) {
    callVoid(0x0243020cu, self);

    u8* body = callPtr(0x037966a8u, readPtr(self));
    if (body != nullptr) {
        callVoid(0x0344afc8u, body, guestPtr(0x10549dd0u));
    }

    const u32 initVal = readU32(readPtr(self + 0xb8u));
    writeU32(self + 0x54u, readGuestU32(0x100b3c04u));
    writeU32(self + 0x50u, initVal);
    writeU32(self + 0x4cu, initVal);

    callVoid(0x0243022cu, self, guestPtr(0x104c6d50u));
    callVoid(0x02430234u, self);

    if (callU32(0x0294df04u, readPtr(self)) == 0u) {
        writeF32(self + 0xd4u, readF32(self + 0xd4u) + readGuestF32(0x100b3c28u));
        callVoid(0x0294dac4u, readPtr(self), self + 0xd0u, 0u, 0u, 0u, 0u);
    }
}

u32 checkNavMeshAreaAndHandle_027850d8(u8* self, u8* pos) {
    botw::GuestLocal<std::array<u8, 0x10>> navBuf;
    u8* navHandle = navBuf.ptr()->data();

    callVoid(0x0347d69cu, readGuestPtr(0x1046fe50u), navHandle, 0u, pos, readGuestF32(0x1012bf3cu));
    if (callU32(0x03473414u, navHandle) == 0u || callU32(0x03473bc0u, navHandle) != 6u) {
        callVoid(0x0347339cu, navHandle, 2u);
        return 0u;
    }

    const u32 result = callU32(0x02784e70u, self, pos);
    callVoid(0x0347339cu, navHandle, 2u);
    return result;
}

void triggerNPCAnimAndResetFlag_027be138(u8* self) {
    const u8* stateStr = callPtr(0x03712fd0u, readPtr(readPtr(self) + 0x394u), 0x3bu, 1u);
    u32 flag = 0u;
    if (*stateStr == readGuestU8(0x10263a00u) && *(self + 0x179u) != 0u) {
        flag = 1u;
    }

    callVoid(0x03713120u, readPtr(readPtr(self) + 0x394u), 0x42u, 0x23u, flag, 0u);
    callVoid(0x037b8284u, self, guestPtr(0x101313b0u), 0u);
    *(self + 0x179u) = 0u;
    callVoid(0x03713120u, readPtr(readPtr(self) + 0x394u), 0x42u, 0x23u, 0u, 0u);
}

u32 checkActorASEvent3Or16_0294feec(u8* actor, u8* outArg, u32 paramA, u32 paramB, u32 mode) {
    botw::GuestLocal<std::array<u8, 0x10>> predBuf;
    u8* predA = predBuf.ptr()->data() + 0x00u;
    u8* predB = predBuf.ptr()->data() + 0x08u;

    const u32 fnHi = readGuestU32(0x1016d3acu);
    const u32 fnLo = readGuestU32(0x1016d3b0u);

    writeU32(predA + 0x00u, fnHi);
    writeU32(predA + 0x04u, fnLo);
    if (callU32(0x0370f324u, readPtr(actor + 0x394u), 3u, outArg, paramA, paramB, predA, mode) !=
        0u) {
        return 1u;
    }

    writeU32(predB + 0x00u, fnHi);
    writeU32(predB + 0x04u, fnLo);
    if (callU32(0x0370f324u, readPtr(actor + 0x394u), 0x10u, outArg, paramA, paramB, predB, mode) !=
        0u) {
        return 1u;
    }
    return 0u;
}

void calcRandomWaitDuration_0249649c(u8* self) {
    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 unitRand = std::bit_cast<f32>((rnd >> 9) | 0x3f800000u) - readGuestF32(0x100c37b8u);
    const f32 baseMax = readGuestF32(0x100c37bcu);
    const f32 randTerm = std::fmaf(unitRand, readGuestF32(0x100c37c0u), readGuestF32(0x100c37c4u));
    f32 dur = (baseMax - readF32(self + 0xb4u)) + randTerm;

    const f32 minDur = readGuestF32(0x100c37c8u);
    const f32 scale = readGuestF32(0x100c37ccu);
    if (dur < minDur) {
        writeF32(self + 0xb8u, minDur * scale);
        return;
    }
    if (dur > baseMax) {
        dur = baseMax;
    }
    writeF32(self + 0xb8u, dur * scale);
}

u32 checkActorHeightAndDistSq_02630328(u8* self, u8* targetPos) {
    u8* actor = readPtr(self);

    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* actorPos = localBuf.ptr()->data() + 0x00u;
    u8* groundPos = localBuf.ptr()->data() + 0x0cu;

    copyActorPos(actorPos, actor);
    callVoid(0x0379864cu, actor, groundPos);
    if (readF32(actorPos + 0x04u) < readF32(groundPos + 0x04u) + readGuestF32(0x100fb8b4u)) {
        return 0u;
    }

    const f32 sqDist = callF32(0x03c6fcc8u, actorPos, targetPos);
    const f32 radius = readF32(readPtr(self + 0x2cu));
    return !(sqDist > radius * radius) ? 1u : 0u;
}

void cleanupGoronCannonSub_02650074(u8* self) {
    callVoid(0x0339a0c4u, readPtr(self));
    releaseEffectSlot(self + 0x24u, 0x10100000u);
    callVoid(0x03364334u, readPtr(self + 0x50u));
    callVoid(0x0378b19cu, readPtr(self), 0u);
}

void guardianUpdateBeamMode_02698764(u8* self) {
    const u32 tailVal = readGuestU32(0x1010b4bcu);
    if (readU32(readPtr(self + 0xe8u)) == 1u) {
        const s32 count = static_cast<s32>(readU32(readPtr(self + 0x108u)));
        if (count > 0) {
            const f32 duration = ppcS32BiasToF32(static_cast<u32>(count), 0x1010b510u);
            writeF32(self + 0x148u, duration);
            writeF32(self + 0x14cu, duration);
            writeU32(self + 0x150u, tailVal);
            callVoid(0x02694664u, self);
        } else {
            callVoid(0x02695460u, self);
        }
    } else {
        callVoid(0x02694664u, self);
    }
    callVoid(0x0294f828u, readPtr(self), self + 0x1d0u);
}

void startSubSoundTrack_029f053c(u8* self, u8* nameStr, s32 fadeFrames) {
    callVoid(0x029ef7e4u, self, 0u);

    u8* track = readPtr(self + 0x1cu);
    const u32 isDefault = (static_cast<s8>(*(self + 0x0au)) == -1) ? 1u : 0u;
    u8* res = callPtr(0x029f9b74u, readGuestPtr(0x104634e0u), nameStr, isDefault);
    if (res == nullptr) {
        *(self + 0x0du) = 0u;
        return;
    }

    callVoid(0x030b0cb8u, track, nameStr);
    writePtr(track + 0x08u, res);
    s32 clamped = fadeFrames;
    if (clamped > 0xff) {
        clamped = 0xff;
    }
    writeU16(track + 0x12u, 0u);
    *(track + 0x0cu) = static_cast<u8>(clamped);
    writeU16(track + 0x10u, static_cast<u16>(static_cast<s16>(clamped * 30)));
    *(track + 0x0du) = 0u;
    callVoid(0x029efdc4u, track);
    *(self + 0x08u) = 0u;
    *(self + 0x0du) = 1u;
}

u8* createActorSubParamA_0204ff94(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0204ff44u, self, initArg);
    writeU32(self + 0x04u, 0x10009900u);

    const u32 vecX = readGuestU32(0x10549dd0u);
    const u32 vecY = readGuestU32(0x10549dd4u);
    const u32 vecZ = readGuestU32(0x10549dd8u);
    const u32 valA = readGuestU32(0x10009208u);
    const u32 valB = readGuestU32(0x10009244u);

    writeU32(self + 0x08u, vecX);
    writeU32(self + 0x0cu, vecY);
    writeU32(self + 0x10u, vecZ);
    writeU32(self + 0x14u, valA);
    writeU32(self + 0x18u, vecX);
    writeU32(self + 0x1cu, vecY);
    writeU32(self + 0x20u, vecZ);
    writeU32(self + 0x24u, valA);
    writeU32(self + 0x28u, valB);
    return self;
}

u8* createActorSubParamB_020501e0(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x84u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0204ff44u, self, initArg);
    writeU32(self + 0x08u, 0xffffffffu);
    writeU32(self + 0x04u, 0x10009b08u);
    callVoid(0x039886b4u, self + 0x0cu);
    callVoid(0x039886b4u, self + 0x2cu);
    callVoid(0x039886b4u, self + 0x4cu);

    const u32 zeroF = readGuestU32(0x10009208u);
    writeU32(self + 0x6cu, zeroF);
    writeU32(self + 0x70u, zeroF);
    writeU32(self + 0x74u, readGuestU32(0x10549de8u));
    writeU32(self + 0x78u, readGuestU32(0x10549decu));
    writeU32(self + 0x7cu, readGuestU32(0x10549df0u));
    writeU32(self + 0x80u, zeroF);
    return self;
}

void getActorSubMatrixPos_0209c67c(u8* outVec, const u8* actor) {
    u8* sub = readPtr(actor + 0x7f4u);
    if (sub == nullptr) {
        const u32 zeroF = readGuestU32(0x10012ad8u);
        const u32 yF = readGuestU32(0x1001344cu);
        writeU32(outVec + 0x00u, zeroF);
        writeU32(outVec + 0x04u, yF);
        writeU32(outVec + 0x08u, zeroF);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30>> mtxBuf;
    u8* mtx = mtxBuf.ptr()->data();
    callVoid(0x03488a84u, mtx, sub);

    writeU32(outVec + 0x00u, readU32(mtx + 0x04u));
    writeU32(outVec + 0x04u, readU32(mtx + 0x14u));
    writeU32(outVec + 0x08u, readU32(mtx + 0x24u));
}

void loadActionFourParams_02444be8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x100b6854u);
    callVoid(0x02440ec4u, self, self + 0x0cu, keyStr);
    writeSafeString(keyStr, 0x100b6860u);
    callVoid(0x02440ec4u, self, self + 0x10u, keyStr);
    writeSafeString(keyStr, 0x100b6848u);
    callVoid(0x0244102cu, self, self + 0x18u, keyStr);
    writeSafeString(keyStr, 0x100b6840u);
    callVoid(0x02440eccu, self, self + 0x14u, keyStr);
}

u32 querySubSlotAndApplyA_0249d300(u8* self) { return queryAndApplySubSlot(self, 0x0249ce18u); }

u32 querySubSlotAndApplyB_0249d500(u8* self) { return queryAndApplySubSlot(self, 0x0249d3b4u); }

void updateOrResetRandomTimer_025dd120(u8* self) {
    if (callU32(0x025dcff4u, self) != 0u) {
        if (readF32(self + 0x4cu) > readGuestF32(0x100f0134u)) {
            callVoid(0x037924b4u, self + 0x4cu);
        }
        return;
    }

    const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 scaled = static_cast<u32>((static_cast<u64>(rnd) * 7ull) >> 32) + 4u;
    const f32 dur = ppcS32BiasToF32(scaled, 0x100f0138u);
    writeF32(self + 0x4cu, dur);
    writeF32(self + 0x50u, dur);
    writeU32(self + 0x54u, readGuestU32(0x100f01c4u));
}

void clearFlagAndEmitPosAction_02674034(u8* self) {
    writeU32(self + 0x28cu, readU32(self + 0x28cu) & 0xfffffff7u);
    emitVec3ParamPackAction(self, 0x026743bcu, 0x02674458u, 0x1010611cu, self + 0x2ccu,
                            0x10106128u);
}

void loadFourFloatParamsA_026c3b9c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x10111140u);
    callVoid(0x030e9be0u, self, self + 0x20u, keyStr);
    writeSafeString(keyStr, 0x10111134u);
    callVoid(0x030e9be0u, self, self + 0x24u, keyStr);
    writeSafeString(keyStr, 0x10111150u);
    callVoid(0x030e9be0u, self, self + 0x28u, keyStr);
    writeSafeString(keyStr, 0x1011112cu);
    callVoid(0x030e9be0u, self, self + 0x2cu, keyStr);
}

void loadFourMixedParams_026ef164(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x10118b48u);
    callVoid(0x030e9be0u, self, self + 0x20u, keyStr);
    writeSafeString(keyStr, 0x10118b2cu);
    callVoid(0x030e9be0u, self, self + 0x24u, keyStr);
    writeSafeString(keyStr, 0x10118b14u);
    callVoid(0x030e9d18u, self, self + 0x28u, keyStr);
    writeSafeString(keyStr, 0x10118b38u);
    callVoid(0x030ea03cu, self, self + 0x2cu, keyStr);
}

void initGlobalMatAndTimeBlock_02715608() {
    writeGuestU32(0x104e0514u, readGuestU32(0x1011bc98u));
    writeGuestU32(0x104e0510u, 0u);
    writeGuestU32(0x104e051cu, 0x008004efu);
    writeGuestU32(0x104e0518u, readGuestU32(0x1011bc9cu));
    writeGuestU64(0x104e0500u, callU64(kOSGetTimeAddr));
    writeGuestU32(0x104e050cu, 0u);
    writeGuestU32(0x104e0508u, 0u);
    writeGuestU8(0x104e0530u, 0u);
    writeGuestU32(0x104e0524u, 0u);
    writeGuestU32(0x104e0520u, 0u);
    writeGuestU32(0x104e052cu, 0u);
    writeGuestU8(0x104e0531u, 0xfeu);
    writeGuestU32(0x104e0528u, 0u);
}

void formatNamedAnimAndEmitActionA_0282c5f0(u8* self) {
    formatNamedAnimAndEmitAction(self, 0x10140220u, 0x101402ecu, 0x101402f0u);
}

void formatNamedAnimAndEmitActionB_0282d654(u8* self) {
    formatNamedAnimAndEmitAction(self, 0x101404ecu, 0x101405a0u, 0x101405a4u);
}

void setFlagAndEmitPtrPosAction_028738cc(u8* self) {
    *(readPtr(self + 0x28u)) = 1u;
    emitVec3ParamPackAction(self, 0x02873edcu, 0x02873f78u, 0x1014add4u, readPtr(self + 0x20u),
                            0x1014adccu);
}

void initGlobalDebugStateBlock_029349b4() {
    writeGuestU32(0x104f24f8u, 0u);
    writeGuestU32(0x104f24e8u, readGuestU32(0x1016a3a4u));
    writeGuestU32(0x104f2504u, 0u);
    writeGuestU32(0x104f2500u, 0u);
    writeGuestU32(0x104f24e4u, 0x008004efu);
    writeGuestU32(0x104f24ecu, readGuestU32(0x1016a3a8u));
    writeGuestU32(0x104f24dcu, readGuestU32(0x1016a39cu));
    writeGuestU32(0x104f24f0u, readGuestU32(0x1016a3acu));
    writeGuestU32(0x104f24d8u, 0u);
    writeGuestU8(0x104f2509u, 0xfeu);
    writeGuestU32(0x104f24fcu, 0u);
    writeGuestU32(0x104f24f4u, readGuestU32(0x1016a3b0u));
    writeGuestU8(0x104f2508u, 0u);
    writeGuestU32(0x104f24e0u, readGuestU32(0x1016a3a0u));
}

void loadFourParamBindingsA_029c61d8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x1017da8cu);
    callVoid(0x030ff810u, self, self + 0x14u, keyStr);
    writeSafeString(keyStr, 0x1017da94u);
    callVoid(0x030ff810u, self, self + 0x18u, keyStr);
    writeSafeString(keyStr, 0x1017da9cu);
    callVoid(0x030ff810u, self, self + 0x1cu, keyStr);
    writeSafeString(keyStr, 0x1017daacu);
    callVoid(0x030ff740u, self, self + 0x20u, keyStr);
}

void loadFourParamBindingsB_029df368(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x101835b8u);
    callVoid(0x030ff7a8u, self, self + 0x14u, keyStr);
    writeSafeString(keyStr, 0x101835c0u);
    callVoid(0x030ff7a8u, self, self + 0x18u, keyStr);
    writeSafeString(keyStr, 0x101835ccu);
    callVoid(0x030ff7a8u, self, self + 0x1cu, keyStr);
    writeSafeString(keyStr, 0x101835d8u);
    callVoid(0x030ff810u, self, self + 0x20u, keyStr);
}

void registerSevenSubTypes_029e6198(u8* self, u8* registry) {
    (void)self;

    botw::GuestLocal<std::array<u8, 0x1c>> idsBuf;
    u8* ids = idsBuf.ptr()->data();

    const std::array<u32, 7> typeIds = {{2u, 12u, 6u, 7u, 8u, 9u, 10u}};
    for (u32 i = 0u; i < typeIds.size(); ++i) {
        u8* slot = ids + i * 4u;
        writeU32(slot, typeIds[i]);
        callVoid(0x034c9b4cu, registry, slot);
    }
}

void setRandomDurationByMode_025b1f10(u8* self, u32 mode) {
    u32 rawTicks = 0u;
    if (mode == 0u) {
        const u32 maxVal = readU32(readPtr(self + 0x10u));
        const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        rawTicks = static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(maxVal)) >> 32);
    } else if (mode == 1u) {
        rawTicks =
            pickRandomScaledInRange(readU32(readPtr(self + 0x14u)), readU32(readPtr(self + 0x18u)));
    } else {
        rawTicks =
            pickRandomScaledInRange(readU32(readPtr(self + 0x08u)), readU32(readPtr(self + 0x0cu)));
    }
    writeF32(self + 0x268u, ppcS32BiasToF32(rawTicks, 0x100eb6e0u));
}

void emitTargetPosAndStartAttack_028828b8(u8* self) {
    u8* actor = readPtr(self);
    const u8* targetPos = callPtr(0x0294e940u, actor);

    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* posVec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    copyVec3(posVec, targetPos);
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x02883430u);
    writeU32(paramPack + 0x680u, 0u);
    writeSafeString(keyStr, 0x1014cf38u);
    callVoid(0x030ec7dcu, paramPack, posVec, keyStr, 0xffffffffu);

    u8* atkMgr = callPtr(0x02c199c0u, actor);
    if (atkMgr != nullptr) {
        auto readHolderEntry = [](u8* holder) -> u8* {
            u8* entries = readPtr(holder + 0x244u);
            if (readU32(holder + 0x240u) > 8u) {
                entries += 8u * 4u;
            }
            return readPtr(entries);
        };

        u8* holderA = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        u8* entryA = readHolderEntry(holderA);
        u8* entryB = readHolderEntry(holderA);
        u8* holderB = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        u8* entryC = readHolderEntry(holderB);

        callVoid(0x02c14f90u, atkMgr, 0x2000u, 0xcu, readU32(entryA + 0x2cu),
                 readU32(entryB + 0x4cu), 0u, readU32(entryC + 0x6cu), 0xffffffffu,
                 readGuestF32(0x1014cf28u), 0u, 1u, 0xffffffffu);
    }

    callVoid(0x037b8284u, self, guestPtr(0x1014cf30u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x028834ccu, 0u, 0u);
}

u32 tryStartTrackAction_027f4b00(u8* self) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* checkStr = buf + 0x00u;
    u8* keyStr = buf + 0x08u;
    u8* paramPack = buf + 0x10u;

    writeSafeString(checkStr, 0x10138ed0u);
    bool shouldStart = false;
    if (callU32(0x037b82e8u, self, checkStr) == 0u && callU32(0x0378da88u, self + 0xfcu) != 0u &&
        callU32(0x02a188a4u, readGuestPtr(0x1046378cu) + 0x674u, 1u, self + 0xfcu,
                readGuestF32(0x10138ec0u)) != 0u) {
        shouldStart = true;
    }

    if (!shouldStart) {
        return 0u;
    }

    callVoid(0x027f0e6cu, self, 0u, 0u, 0u);
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x027f94bcu);
    writeU32(paramPack + 0x680u, 0u);
    writeSafeString(keyStr, 0x10138ec4u);
    callVoid(0x030ec8d0u, paramPack, self + 0xfcu, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10138ed0u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
    return 1u;
}

} // namespace uking

BOTW_EXPORT(0x0210a508, &uking::checkTargetInCylinderRange_0210a508);
BOTW_EXPORT(0x023e93c0, &uking::enterActionSetAngleAndTimer_023e93c0);
BOTW_EXPORT(0x025d0070, &uking::checkActorSubSlotInactive_025d0070);
BOTW_EXPORT(0x0268a1ac, &uking::emitGuardianTargetPosAction_0268a1ac);
BOTW_EXPORT(0x02842378, &uking::startSubHitboxAttack_02842378);
BOTW_EXPORT(0x029b9e2c, &uking::initGlobalMatTableB_029b9e2c);
BOTW_EXPORT(0x029c6a48, &uking::initGlobalMatTableC_029c6a48);
BOTW_EXPORT(0x029c72ac, &uking::initGlobalMatTableD_029c72ac);
BOTW_EXPORT(0x029d4454, &uking::initGlobalMatTableE_029d4454);
BOTW_EXPORT(0x029d6e48, &uking::initGlobalMatTableF_029d6e48);
BOTW_EXPORT(0x024e9408, &uking::tryRandomChanceOrResetTimer_024e9408);
BOTW_EXPORT(0x02625fa8, &uking::isPlayerFurtherThanMinHorizDist_02625fa8);
BOTW_EXPORT(0x02a097dc, &uking::dispatchCarryBoxSubAction_02a097dc);
BOTW_EXPORT(0x0207709c, &uking::loadDungeonMoveExtraParams_0207709c);
BOTW_EXPORT(0x024302c4, &uking::enterActionResetSpeedAndTimer_024302c4);
BOTW_EXPORT(0x027850d8, &uking::checkNavMeshAreaAndHandle_027850d8);
BOTW_EXPORT(0x027be138, &uking::triggerNPCAnimAndResetFlag_027be138);
BOTW_EXPORT(0x0294feec, &uking::checkActorASEvent3Or16_0294feec);
BOTW_EXPORT(0x0249649c, &uking::calcRandomWaitDuration_0249649c);
BOTW_EXPORT(0x02630328, &uking::checkActorHeightAndDistSq_02630328);
BOTW_EXPORT(0x02650074, &uking::cleanupGoronCannonSub_02650074);
BOTW_EXPORT(0x02698764, &uking::guardianUpdateBeamMode_02698764);
BOTW_EXPORT(0x029f053c, &uking::startSubSoundTrack_029f053c);
BOTW_EXPORT(0x0204ff94, &uking::createActorSubParamA_0204ff94);
BOTW_EXPORT(0x020501e0, &uking::createActorSubParamB_020501e0);
BOTW_EXPORT(0x0209c67c, &uking::getActorSubMatrixPos_0209c67c);
BOTW_EXPORT(0x02444be8, &uking::loadActionFourParams_02444be8);
BOTW_EXPORT(0x0249d300, &uking::querySubSlotAndApplyA_0249d300);
BOTW_EXPORT(0x0249d500, &uking::querySubSlotAndApplyB_0249d500);
BOTW_EXPORT(0x025dd120, &uking::updateOrResetRandomTimer_025dd120);
BOTW_EXPORT(0x02674034, &uking::clearFlagAndEmitPosAction_02674034);
BOTW_EXPORT(0x026c3b9c, &uking::loadFourFloatParamsA_026c3b9c);
BOTW_EXPORT(0x026ef164, &uking::loadFourMixedParams_026ef164);
BOTW_EXPORT(0x02715608, &uking::initGlobalMatAndTimeBlock_02715608);
BOTW_EXPORT(0x0282c5f0, &uking::formatNamedAnimAndEmitActionA_0282c5f0);
BOTW_EXPORT(0x0282d654, &uking::formatNamedAnimAndEmitActionB_0282d654);
BOTW_EXPORT(0x028738cc, &uking::setFlagAndEmitPtrPosAction_028738cc);
BOTW_EXPORT(0x029349b4, &uking::initGlobalDebugStateBlock_029349b4);
BOTW_EXPORT(0x029c61d8, &uking::loadFourParamBindingsA_029c61d8);
BOTW_EXPORT(0x029df368, &uking::loadFourParamBindingsB_029df368);
BOTW_EXPORT(0x029e6198, &uking::registerSevenSubTypes_029e6198);
BOTW_EXPORT(0x025b1f10, &uking::setRandomDurationByMode_025b1f10);
BOTW_EXPORT(0x028828b8, &uking::emitTargetPosAndStartAttack_028828b8);
BOTW_EXPORT(0x027f4b00, &uking::tryStartTrackAction_027f4b00);
