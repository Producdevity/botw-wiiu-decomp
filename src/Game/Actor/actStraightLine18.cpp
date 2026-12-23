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

[[maybe_unused]] inline void emitPosValAction(u8* self, u32 ctorDbg, u32 dtorDbg, u32 posKeyAddr,
                                              u32 valKeyAddr, u32 valAddr, u32 actionNameAddr) {
    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* posVec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    copyActorPos(posVec, readPtr(self));
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, ctorDbg);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, posKeyAddr);
    callVoid(0x030ec7dcu, paramPack, posVec, keyStr, 0xffffffffu);

    writeSafeString(keyStr, valKeyAddr);
    callVoid(0x030ec75cu, readGuestF32(valAddr), paramPack, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), paramPack);
    callVoid(0x030ea2e0u, self);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, dtorDbg, 0u, 0u);
}

[[maybe_unused]] inline void applySpeedAndBackVec(u8* self, u8* target, f32 speedArg,
                                                  u32 rateAddr) {
    botw::GuestLocal<std::array<u8, 0x20>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeF32(buf + 0x00u, speedArg);
    callVoid(0x037941f0u, self + 0x7cu, buf + 0x00u, readGuestF32(rateAddr));
    callVoid(0x03793fccu, self + 0x7cu);
    callVoid(0x03448b44u, target, readF32(self + 0x7cu) * readGuestF32(0x1008145cu));

    u8* actor = readPtr(self);
    writeF32(buf + 0x04u, -readF32(actor + 0x200u));
    writeF32(buf + 0x08u, -readF32(actor + 0x210u));
    writeF32(buf + 0x0cu, -readF32(actor + 0x220u));
    callVoid(0x02b63230u, target, buf + 0x04u);
}

[[maybe_unused]] inline void sendItemMsgWithState(u8* self, u32 stateCode) {
    u8* actor = readPtr(self);
    u8* itemPtr = readPtr(readPtr(self + 0x18u));

    botw::GuestLocal<std::array<u8, 0x40>> msgBuf;
    u8* msg = msgBuf.ptr()->data();

    const u32 initF = readGuestU32(0x1001c740u);
    writeU32(msg + 0x04u, 0u);
    writeU32(msg + 0x08u, initF);
    writeU32(msg + 0x0cu, initF);
    writeU32(msg + 0x10u, initF);
    writeU32(msg + 0x14u, initF);
    writeU32(msg + 0x18u, initF);
    writeU32(msg + 0x1cu, initF);
    callVoid(0x0378dca0u, msg + 0x20u);

    const u32 tailF = readGuestU32(0x1001c744u);
    writeU32(msg + 0x2cu, tailF);
    writeU32(msg + 0x30u, tailF);
    writeU32(msg + 0x34u, 0xffffffffu);
    *(msg + 0x38u) = 0u;
    writeU32(msg + 0x3cu, 0u);
    writeU32(msg + 0x00u, stateCode);

    callVoid(0x0294caa0u, actor, itemPtr, msg);
    callVoid(0x0378da14u, msg + 0x20u);
}

[[maybe_unused]] inline u32 queryAndExecuteSubAction(u8* self, u8* param, u32 probeFn) {
    botw::GuestLocal<std::array<u8, 0x38>> ctxBuf;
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

    const u32 argA = callU32(0x030e15b8u, param);
    if (callU32(probeFn, ctx, argA) == 0u) {
        return 0u;
    }

    const u32 argB = callU32(0x030e0578u, param);
    if (callU32(0x0249d5b4u, ctx, 1u, argB) == 0u) {
        return 0u;
    }
    return callU32(0x0249d6ccu, self, ctx);
}

[[maybe_unused]] inline void initGlobalMatBlock(u32 baseAddr, u32 valA, u32 valB, u32 valC,
                                                u32 valD, u32 valE, u32 valF, u32 valG) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, valA);
    writeGuestU32(baseAddr + 0x08u, valB);
    writeGuestU32(baseAddr + 0x0cu, valC);
    writeGuestU32(baseAddr + 0x10u, valD);
    writeGuestU32(baseAddr + 0x14u, 0x008004efu);
    writeGuestU8(baseAddr + 0x18u, 0u);
    writeGuestU8(baseAddr + 0x19u, 0xfeu);

    writeGuestU32(baseAddr + 0x1cu, valE);
    writeGuestU32(baseAddr + 0x20u, valF);
    writeGuestU32(baseAddr + 0x24u, valF);
    writeGuestU32(baseAddr + 0x28u, valF);

    writeGuestU32(baseAddr + 0x2cu, valE);
    writeGuestU32(baseAddr + 0x30u, valF);
    writeGuestU32(baseAddr + 0x34u, valF);
    writeGuestU32(baseAddr + 0x38u, valF);

    writeGuestU32(baseAddr + 0x3cu, valE);
    writeGuestU32(baseAddr + 0x40u, valG);
    writeGuestU32(baseAddr + 0x44u, valF);
    writeGuestU32(baseAddr + 0x48u, valF);

    writeGuestU32(baseAddr + 0x4cu, valF);
    writeGuestU32(baseAddr + 0x50u, valG);
    writeGuestU32(baseAddr + 0x54u, valF);
    writeGuestU32(baseAddr + 0x58u, valF);

    writeGuestU32(baseAddr + 0x5cu, valF);
    writeGuestU32(baseAddr + 0x60u, valG);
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

} // namespace

namespace uking {

void formatAndSendStateLabel_020952b8(u8* self, u8* target) {
    botw::GuestLocal<std::array<u8, 0x110>> strBuf;
    u8* str = strBuf.ptr()->data();

    writePtr(str + 0x00u, str + 0x0cu);
    writeU32(str + 0x04u, 0x10263950u);
    writeU32(str + 0x08u, 0x100u);
    callVoid(0x030b0fbcu, str);
    *(readPtr(str + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(str + 0x04u, 0x10012e8cu);

    if (readF32(self + 0x00u) > readGuestF32(0x10012ad8u)) {
        const f32 val = callF32(0x0209524cu, self);
        callVoid(0x030b0e10u, str, guestPtr(0x10013510u), readU32(self + 0x0cu),
                 readF32(self + 0x18u), readF32(self + 0x10u), readF32(self + 0x14u), val);
    } else {
        callVoid(0x030b0e10u, str, guestPtr(0x10013508u));
    }
    callVoid(0x0247ba98u, target, str, guestPtr(0x1054a51cu));
}

void applyActorSoundOverride_02172b70(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* valBuf = buf + 0x08u;

    const u32 keyId = callU32(0x021727a0u, self);
    u8* mgr = readPtr(readGuestPtr(0x1047c390u) + 0x50u);
    u8* entry = callPtr(0x03596a28u, mgr, keyId);
    if (entry == nullptr) {
        writeU32(valBuf + 0x00u, 0u);
        writeU32(valBuf + 0x04u, 0u);
        callVoid(0x0359bb54u, readPtr(self), guestPtr(0x10035888u), valBuf);
        callVoid(0x0359bb54u, readPtr(self), guestPtr(0x10035890u), readPtr(self + 0x5cu));
        return;
    }

    writeU32(valBuf + 0x00u, 0u);
    writeU32(valBuf + 0x04u, 0u);
    writeSafeString(keyStr, 0x10035888u);
    callVoid(0x03595f64u, entry, keyStr, valBuf);
    writeSafeString(keyStr, 0x10035890u);
    callVoid(0x03595f64u, entry, keyStr, readPtr(self + 0x5cu));
}

void applyScaledSpeedAndBackVec_0230b26c(u8* self, u8* target) {
    const f32 speed = readF32(readPtr(self + 0x28u)) * readF32(readPtr(self + 0x10u));
    applySpeedAndBackVec(self, target, speed, 0x10081460u);
}

void emitPosValActionA_02511b88(u8* self) {
    emitPosValAction(self, 0x02511df4u, 0x02511e90u, 0x100d455cu, 0x100d4550u, 0x100d4544u,
                     0x100d4548u);
}

void emitPosValActionB_02554da4(u8* self) {
    emitPosValAction(self, 0x02555120u, 0x025551bcu, 0x100dd8bcu, 0x100dd8b0u, 0x100dd8a4u,
                     0x100dd8a8u);
}

void emitPosValActionC_026ef5a0(u8* self) {
    emitPosValAction(self, 0x026efb24u, 0x026efbc0u, 0x10118b80u, 0x10118b74u, 0x10118b68u,
                     0x10118b6cu);
}

void initGlobalMatTableA_029da96c() {
    const u32 valC0 = readGuestU32(0x101824c0u);
    const u32 valC4 = readGuestU32(0x101824c4u);
    const u32 valC8 = readGuestU32(0x101824c8u);

    writeGuestU32(0x104fa4a8u, readGuestU32(0x101824bcu));
    writeGuestU32(0x104fa4acu, readGuestU32(0x101824ccu));
    writeGuestU32(0x104fa4b0u, 0u);
    writeGuestU32(0x104fa4b4u, 0u);
    writeGuestU32(0x104fa4b8u, 0u);
    writeGuestU32(0x104fa4bcu, 0u);
    writeGuestU32(0x104fa4c0u, 0u);
    writeGuestU32(0x104fa4c4u, readGuestU32(0x101824d0u));
    writeGuestU32(0x104fa4c8u, readGuestU32(0x101824d4u));
    writeGuestU32(0x104fa4ccu, 0x008004efu);
    writeGuestU8(0x104fa4d0u, 0u);
    writeGuestU8(0x104fa4d1u, 0xfeu);

    writeGuestU32(0x104fa4d4u, valC0);
    writeGuestU32(0x104fa4d8u, valC4);
    writeGuestU32(0x104fa4dcu, valC4);
    writeGuestU32(0x104fa4e0u, valC4);

    writeGuestU32(0x104fa4e4u, valC0);
    writeGuestU32(0x104fa4e8u, valC4);
    writeGuestU32(0x104fa4ecu, valC4);
    writeGuestU32(0x104fa4f0u, valC4);

    writeGuestU32(0x104fa4f4u, valC0);
    writeGuestU32(0x104fa4f8u, valC8);
    writeGuestU32(0x104fa4fcu, valC4);
    writeGuestU32(0x104fa500u, valC4);

    writeGuestU32(0x104fa504u, valC4);
    writeGuestU32(0x104fa508u, valC8);
    writeGuestU32(0x104fa50cu, valC4);
    writeGuestU32(0x104fa510u, valC4);

    writeGuestU32(0x104fa514u, valC4);
    writeGuestU32(0x104fa518u, valC8);
}

void siteBossSpearBlownOffEnter_023d8b6c(u8* self, u8* enterParam) {
    u8* sub = callPtr(0x037966a8u, readPtr(self));
    if (sub != nullptr) {
        botw::GuestLocal<std::array<u8, 0x04>> flagBuf;
        writeU32(flagBuf.ptr()->data(), 3u);
        callVoid(0x0344a898u, sub, flagBuf.ptr()->data());
    }

    callVoid(0x023bda58u, self, enterParam);

    u8* actor = readPtr(self);
    const f32 vx = readF32(actor + 0x200u);
    const f32 vz = readF32(actor + 0x220u);
    const f32 xzSq = std::fmaf(vx, vx, vz * vz);
    f32 scale = readGuestF32(0x100a40d4u);
    if (xzSq > scale) {
        scale = rsqrtFast(xzSq, 0x100a40dcu, 0x100a40d8u);
    }

    const f32 vy = readF32(actor + 0x210u);
    const f32 angle = callF32(0x04210e90u, vy, scale * xzSq);
    callVoid(0x03713060u, readPtr(readPtr(self) + 0x394u), 9u, 0u,
             angle * readGuestF32(0x100a40e0u));
    callVoid(0x037946f0u, self, guestPtr(0x100a40e8u), 1u, 0u, 0u, readGuestF32(0x100a40e4u));
}

void emitRandomDelayNamedAction_025aa570(u8* self) {
    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 baseDelay = readU32(readPtr(self + 0x2cu));
    const u32 offset = static_cast<u32>((static_cast<u64>(rng) * 5ull) >> 32);
    writeF32(self + 0x60u, ppcS32BiasToF32(baseDelay + offset, 0x100eaac8u));

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x025ab360u);
    writeU32(paramPack + 0x680u, 0u);

    u8* actorName = callPtr(0x0294e940u, readPtr(self));
    writeSafeString(keyStr, 0x100eaaecu);
    callVoid(0x030ec7dcu, paramPack, actorName, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100eaae4u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x025ab3fcu, 0u, 0u);
}

void registerParamSetA_021f5edc(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x1004eff0u);
    callVoid(0x030e9b44u, self, self + 0x10u, keyStr);
    writeSafeString(keyStr, 0x1004f000u);
    callVoid(0x030e9d18u, self, self + 0x14u, keyStr);
    writeSafeString(keyStr, 0x1004f010u);
    callVoid(0x030e9d18u, self, self + 0x18u, keyStr);
    writeSafeString(keyStr, 0x1004f024u);
    callVoid(0x030e9d18u, self, self + 0x1cu, keyStr);
    writeSafeString(keyStr, 0x1004efe8u);
    callVoid(0x030e9d18u, self, self + 0x20u, keyStr);
    writeSafeString(keyStr, 0x1004f038u);
    callVoid(0x030e9d18u, self, self + 0x24u, keyStr);
}

void applyBaseSpeedAndBackVec_0230b368(u8* self, u8* target) {
    applySpeedAndBackVec(self, target, readF32(readPtr(self + 0x10u)), 0x10081464u);
}

void emitIndexedActorAction_024d50d0(u8* self, u32 actionIdx) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x024d5be4u);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, 0x100ca23cu);
    callVoid(0x030ec7dcu, paramPack, readPtr(self + 0x30u), keyStr, 0xffffffffu);

    if (actionIdx != 0u && actionIdx < 5u) {
        callVoid(0x037b8284u, self, readGuestPtr(0x100ca228u + actionIdx * 4u), paramPack);
    }

    *(self + 0x40u) = 1u;
    const u32 val = readU32(readPtr(self + 0x2cu));
    writeU32(self + 0x3cu, readGuestU32(0x100ca204u));
    writeU32(self + 0x38u, val);
    writeU32(self + 0x34u, val);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x024d5c80u, 0u, 0u);
}

void pickRandomDelayAndEmitAction_026de410(u8* self, u8* paramPack) {
    const u32 maxDelay = readU32(self + 0x64u);
    const u32 minDelay = readU32(self + 0x60u);
    u32 chosen = minDelay;
    if (minDelay != maxDelay) {
        const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        chosen +=
            static_cast<u32>((static_cast<u64>(rng) * static_cast<u32>(maxDelay - minDelay)) >> 32);
    }
    writeF32(self + 0x5cu, ppcS32BiasToF32(chosen, 0x10115cf8u));
    callVoid(0x037b8284u, self, guestPtr(0x10115d00u), paramPack);
}

u32 checkActorSlotAndCondition_02784ed8(u8* self, u8* other) {
    botw::GuestLocal<std::array<u8, 0x10>> handleBuf;
    u8* handle = handleBuf.ptr()->data();

    callVoid(0x0347d69cu, readGuestPtr(0x1046fe50u), handle, 0u, other, readGuestF32(0x1012bf3cu));
    if (callU32(0x03473414u, handle) == 0u) {
        callVoid(0x0347339cu, handle, 2u);
        return 0u;
    }

    if (callU32(0x03473bc0u, handle) == 6u) {
        const u32 blocked = callU32(0x02784e70u, self, other);
        callVoid(0x0347339cu, handle, 2u);
        return (blocked ^ 1u) & 0xffu;
    }

    callVoid(0x0347339cu, handle, 2u);
    return 1u;
}

void shootArrowAndSendItemMsg_020e0d3c(u8* self) {
    callVoid(0x023b0410u, self);
    if (callU32(0x02953498u, readPtr(self), 0x37u, 0u, 0u, 0u) != 0u) {
        sendItemMsgWithState(self, 4u);
    }
}

void rotateMatrixAroundOffset_02953a58(u8* outMat, const u8* srcActor, u8* rotParam) {
    botw::GuestLocal<std::array<u8, 0x64>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* rotMat = buf + 0x00u;
    u8* transMat = buf + 0x30u;

    callVoid(0x020225b4u, rotMat, rotParam);
    const f32 tx = readF32(srcActor + 0x238u);
    const f32 ty = readF32(srcActor + 0x248u);
    const f32 tz = readF32(srcActor + 0x258u);

    callVoid(0x03c7006cu, transMat, -tx, -ty, -tz);
    callVoid(0x03c6fe90u, rotMat, transMat, rotMat);
    callVoid(0x03c7006cu, transMat, tx, ty, tz);
    callVoid(0x03c6fe90u, transMat, rotMat, rotMat);
    if (outMat != nullptr) {
        callVoid(0x03c6fe5cu, rotMat, outMat);
    }
}

void calcActorBoundsCenter_021893a0(u8* self) {
    u8* boundsObj = readPtr(readPtr(self) + 0xf4u);
    if (boundsObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18>> aabbBuf;
    u8* aabb = aabbBuf.ptr()->data();

    const u32 initMin = readGuestU32(0x10039a60u);
    const u32 initMax = readGuestU32(0x10039a64u);
    writeU32(aabb + 0x00u, initMin);
    writeU32(aabb + 0x04u, initMin);
    writeU32(aabb + 0x08u, initMin);
    writeU32(aabb + 0x0cu, initMax);
    writeU32(aabb + 0x10u, initMax);
    writeU32(aabb + 0x14u, initMax);

    callVoid(0x0348c7d0u, boundsObj, aabb);

    const f32 half = readGuestF32(0x10039a68u);
    const f32 cx = (readF32(aabb + 0x00u) + readF32(aabb + 0x0cu)) * half;
    const f32 cy = (readF32(aabb + 0x04u) + readF32(aabb + 0x10u)) * half;
    const f32 cz = (readF32(aabb + 0x08u) + readF32(aabb + 0x14u)) * half;

    u8* outVec = readPtr(self + 0x10u);
    writeF32(outVec + 0x00u, cx);
    writeF32(outVec + 0x04u, cy);
    writeF32(outVec + 0x08u, cz);
}

u32 queryAndExecuteSubActionA_0249dbd8(u8* self, u8* param) {
    return queryAndExecuteSubAction(self, param, 0x0249db80u);
}

u32 queryAndExecuteSubActionB_0249de6c(u8* self, u8* param) {
    return queryAndExecuteSubAction(self, param, 0x0249dddcu);
}

void destroyActorSubController_02a2bc90(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x101883a8u);
    writeU32(self + 0x08u, 0x101883d8u);
    writeU32(self + 0x04u, 0x101883c0u);
    callVoid(0x02a2bc18u, self);
    callVoid(0x02a38c70u, self + 0x22cu, 2u);
    callVoid(0x030bb614u, self + 0x194u, 2u);
    callVoid(0x030bb614u, self + 0x154u, 2u);
    callVoid(0x030bb614u, self + 0x114u, 2u);
    callVoid(0x030bb614u, self + 0x0d4u, 2u);
    callVoid(0x030bb614u, self + 0x094u, 2u);
    callVoid(0x030bb614u, self + 0x054u, 2u);
    callVoid(0x036267e8u, self + 0x01cu, 2u);
    writeU32(self + 0x04u, 0x101880c0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void emitPosAndBoolAction_026f7a78(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* posVec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    callVoid(0x026f7924u, self, posVec);
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x026fa748u);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, 0x10119980u);
    callVoid(0x030ec7dcu, paramPack, posVec, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x10119974u);
    callVoid(0x030ec8d0u, paramPack, self + 0x104u, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x1011998cu), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x026fa7e4u, 0u, 0u);
}

void setupAndEmitTimedPosAction_02880f38(u8* self) {
    callVoid(0x02880238u, self, 1u);
    callVoid(0x028802acu, self);
    callVoid(0x02880b24u, self, readF32(self + 0x48u));
    callVoid(0x02880e8cu, self);

    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* posVec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    callVoid(0x02880a80u, self, posVec, readF32(self + 0x48u), readF32(self + 0x50u));
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x028821b8u);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, 0x1014cd38u);
    callVoid(0x030ec7dcu, paramPack, posVec, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x1014cd30u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x02882254u, 0u, 0u);
}

void emitDualPosAction_02893df4(u8* self) {
    callVoid(0x028937fcu, self, 0u);

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x02894518u);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, 0x1015044cu);
    callVoid(0x030ec7dcu, paramPack, self + 0x2cu, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x10150458u);
    callVoid(0x030ec7dcu, paramPack, self + 0x38u, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10150464u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x028945b4u, 0u, 0u);
}

void updateAttackDamageSlot_028c5dfc(u8* self, u8* actor) {
    u32 mult = callU32(0x02485dd8u, self, actor);
    const u32 slotType = readU32(actor + 0xedcu);
    if (slotType - 4u < 4u) {
        const u32 baseDmg = readU32(readPtr(self + 0x28u));
        const u32 stepDmg = readU32(readPtr(self + 0x30u));
        const u32 baseVal = readU32(readPtr(self + 0x2cu));
        const u32 stepVal = readU32(readPtr(self + 0x34u));
        writeU32(actor + 0xeacu, baseDmg + stepDmg * 3u);
        writeU32(actor + 0xeb4u, baseVal + stepVal * 3u);
        writeU32(actor + 0xeb8u, readGuestU32(0x104633ccu));
        return;
    }

    if (slotType - 8u < 4u) {
        mult = 4u;
    }
    const u32 baseDmg = readU32(readPtr(self + 0x28u));
    const u32 stepDmg = readU32(readPtr(self + 0x30u));
    const u32 baseVal = readU32(readPtr(self + 0x2cu));
    const u32 stepVal = readU32(readPtr(self + 0x34u));
    writeU32(actor + 0xeacu, baseDmg + mult * stepDmg);
    writeU32(actor + 0xeb4u, baseVal + mult * stepVal);
    writeU32(actor + 0xeb8u, readGuestU32(0x104633ccu));
}

void trySendItemMsgState5_020e0e20(u8* self) {
    if (callU32(0x0294d88cu, readPtr(self), readU32(readPtr(self + 0x18u))) != 0u) {
        sendItemMsgWithState(self, 5u);
    }
}

void initGlobalMatBlockA_021e9994() {
    initGlobalMatBlock(0x104aac9cu, readGuestU32(0x1004ca68u), readGuestU32(0x1004ca78u),
                       readGuestU32(0x1004ca60u), readGuestU32(0x1004ca64u),
                       readGuestU32(0x1004ca6cu), readGuestU32(0x1004ca70u),
                       readGuestU32(0x1004ca74u));
}

void initGlobalMatBlockB_022145cc() {
    initGlobalMatBlock(0x104acff0u, readGuestU32(0x100563f4u), readGuestU32(0x100563f8u),
                       readGuestU32(0x100563ecu), readGuestU32(0x100563f0u),
                       readGuestU32(0x100563d8u), readGuestU32(0x100563d0u),
                       readGuestU32(0x100563e0u));
}

void initGlobalMatBlockC_022146a4() {
    initGlobalMatBlock(0x104ad054u, readGuestU32(0x1005643cu), readGuestU32(0x10056444u),
                       readGuestU32(0x10056434u), readGuestU32(0x10056438u),
                       readGuestU32(0x10056430u), readGuestU32(0x100563fcu),
                       readGuestU32(0x10056440u));
}

void initGlobalMatBlockD_022153b8() {
    initGlobalMatBlock(0x104ad0f4u, readGuestU32(0x10056760u), readGuestU32(0x10056768u),
                       readGuestU32(0x10056758u), readGuestU32(0x1005675cu),
                       readGuestU32(0x10056754u), readGuestU32(0x10056750u),
                       readGuestU32(0x10056764u));
}

void initGlobalMatBlockE_022f7588() {
    initGlobalMatBlock(0x104b6054u, readGuestU32(0x1007c828u), readGuestU32(0x1007c834u),
                       readGuestU32(0x1007c820u), readGuestU32(0x1007c824u),
                       readGuestU32(0x1007c82cu), readGuestU32(0x1007c830u),
                       readGuestU32(0x1007c81cu));
}

void initGlobalMatBlockF_023686e0() {
    initGlobalMatBlock(0x104bc0bcu, readGuestU32(0x1009098cu), readGuestU32(0x10090998u),
                       readGuestU32(0x10090984u), readGuestU32(0x10090988u),
                       readGuestU32(0x10090990u), readGuestU32(0x10090980u),
                       readGuestU32(0x10090994u));
}

void emitOffsetPosAction_029a9f00(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* offsetVec = buf + 0x00u;
    u8* keyStr = buf + 0x0cu;
    u8* paramPack = buf + 0x14u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x029aaf14u);
    writeU32(paramPack + 0x680u, 0u);

    const u32 xzVal = readGuestU32(0x10177f30u);
    writeU32(offsetVec + 0x00u, xzVal);
    writeU32(offsetVec + 0x04u, xzVal);
    writeU32(offsetVec + 0x08u, readGuestU32(0x10177f34u));
    callVoid(0x03c6fdb4u, readPtr(self) + 0x1f8u, offsetVec, offsetVec);

    writeSafeString(keyStr, 0x10177f40u);
    callVoid(0x030ec7dcu, paramPack, offsetVec, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10177f38u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x029aafb0u, 0u, 0u);
}

void initGlobalMatBlockG_029af170() {
    initGlobalMatBlock(0x104f62a0u, readGuestU32(0x10178cf8u), readGuestU32(0x10178cfcu),
                       readGuestU32(0x10178cf0u), readGuestU32(0x10178cf4u),
                       readGuestU32(0x10178c94u), readGuestU32(0x10178c88u),
                       readGuestU32(0x10178c98u));
}

void initGlobalMatBlockH_029c4970() {
    initGlobalMatBlock(0x104f7ebcu, readGuestU32(0x1017d608u), readGuestU32(0x1017d618u),
                       readGuestU32(0x1017d600u), readGuestU32(0x1017d604u),
                       readGuestU32(0x1017d60cu), readGuestU32(0x1017d610u),
                       readGuestU32(0x1017d614u));
}

void registerParamSetB_021fd350(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* keyStr = keyBuf.ptr()->data();

    writeSafeString(keyStr, 0x10050c58u);
    callVoid(0x030e9b44u, self, self + 0x10u, keyStr);
    writeSafeString(keyStr, 0x10050c64u);
    callVoid(0x030e9be0u, self, self + 0x14u, keyStr);
    writeSafeString(keyStr, 0x10050c84u);
    callVoid(0x030e9be0u, self, self + 0x18u, keyStr);
    writeSafeString(keyStr, 0x10050c98u);
    callVoid(0x030e9be0u, self, self + 0x1cu, keyStr);
    writeSafeString(keyStr, 0x10050c78u);
    callVoid(0x030e9d18u, self, self + 0x20u, keyStr);
}

u32 tryFindBoneAndTransformPos_02343338(u8* self, u8* outVec) {
    u8* boneContainer = readPtr(readPtr(readPtr(self) + 0x39cu) + 0xacu);
    if (boneContainer == nullptr ||
        static_cast<s32>(callU32(0x035e777cu, boneContainer, self + 0x58u)) < 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
    u8* posVec = posBuf.ptr()->data();
    copyActorPos(posVec, readPtr(self));

    u8* mtx = callPtr(0x035e71d8u, boneContainer);
    callVoid(0x033a0380u, outVec, mtx, posVec);
    return 1u;
}

f32 calcClampedInvRatioA_02472d28(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> posBuf;
    u8* actorPos = posBuf.ptr()->data() + 0x00u;
    u8* targetPos = posBuf.ptr()->data() + 0x0cu;

    callVoid(0x02470aa8u, self, targetPos);
    copyActorPos(actorPos, readPtr(self));
    const f32 dist = callF32(0x03c6fd44u, actorPos, targetPos);

    const f32 minD = readF32(readPtr(self + 0xb0u));
    const f32 maxD = readF32(readPtr(self + 0xb4u));
    f32 t = (dist - minD) / (maxD - minD);

    const f32 minT = readGuestF32(0x100be9ccu);
    const f32 maxT = readGuestF32(0x100be9d4u);
    const f32 scale = readGuestF32(0x100beb00u);
    if (t < minT) {
        return scale * (maxT - minT);
    }
    if (t > maxT) {
        t = maxT;
    }
    return scale * (maxT - t);
}

void initSubMotionAndParams_02481e04(u8* self) {
    callVoid(0x0201aee4u, self);
    writeU32(self + 0xf98u, 0u);
    writeU32(self + 0xf94u, 0u);

    u8* holder = readPtr(readPtr(self + 0x39cu) + 0x78u);
    u8* entries = readPtr(holder + 0x244u);
    if (readU32(holder + 0x240u) > 0xbu) {
        entries += 0x2cu;
    }
    u8* entry = readPtr(entries);

    callVoid(0x02b5a6e4u, self + 0xe94u, entry + 0x190u, readF32(entry + 0x1a8u));
    callVoid(0x02b5afd0u, self + 0xe94u, 1u);
    callVoid(0x02b5af70u, self + 0xe94u, entry + 0x8cu);
    *(self + 0xf90u) = 0u;

    const u32 valA = readGuestU32(0x100c1394u);
    const u32 valB = readGuestU32(0x100c12ccu);
    writeU32(self + 0xf1cu, valB);
    writeU32(self + 0xf20u, valB);
    writeU32(self + 0xf28u, valA);
    writeU32(self + 0xf3cu, valA);
    writeU32(self + 0xf38u, valB);
    writeU32(self + 0xf2cu, readU32(entry + 0x7cu));
    writeU32(self + 0xf30u, valB);
    writeU32(self + 0xf34u, valB);
    callVoid(0x0379864cu, self, self + 0xf9cu);
}

void cleanupActorStateAndEffect_029e60c4(u8* self) {
    callVoid(0x0383f67cu, self + 0x68u);
    writeU32(self + 0x64u, 0u);
    *(self + 0xc8u) &= 0xfdu;

    writeU32(self + 0x4cu, readGuestU32(0x10549dd0u));
    writeU32(self + 0x50u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x54u, readGuestU32(0x10549dd8u));

    releaseEffectSlot(self + 0x200u, 0x101849e0u);
}

u8* allocAndInitSubObj_0203c03c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0203bf88u, self);
    writeU32(self + 0x00u, 0x10007cf0u);

    const u32 vecA0 = readGuestU32(0x10549dd0u);
    const u32 vecA1 = readGuestU32(0x10549dd4u);
    const u32 vecA2 = readGuestU32(0x10549dd8u);
    writeU32(self + 0x0cu, vecA0);
    writeU32(self + 0x10u, vecA1);
    writeU32(self + 0x14u, vecA2);
    writeU32(self + 0x18u, vecA0);
    writeU32(self + 0x1cu, vecA1);
    writeU32(self + 0x20u, vecA2);

    writeU32(self + 0x24u, readGuestU32(0x10549de8u));
    writeU32(self + 0x28u, readGuestU32(0x10549decu));
    writeU32(self + 0x2cu, readGuestU32(0x10549df0u));

    writeU32(self + 0x40u, readGuestU32(0x10007c60u));
    const u32 defaultF = readGuestU32(0x10007c54u);
    writeU32(self + 0x3cu, defaultF);
    writeU32(self + 0x44u, defaultF);
    *(self + 0x38u) = 0u;
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x34u, 0u);
    return self;
}

void emitSubStateIntParam_02681724(u8* self, u8* paramPack) {
    if (paramPack == nullptr) {
        return;
    }

    callVoid(0x0267e3d4u, self);
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x6cu)));
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x70u)));
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x74u)));

    botw::GuestLocal<std::array<u8, 0x14>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* outA = buf + 0x00u;
    u8* outC = buf + 0x04u;
    u8* outB = buf + 0x08u;
    u8* keyStr = buf + 0x0cu;

    writeU32(outC, 0xffffffffu);
    callVoid(0x02b32b50u, readPtr(self), outA, outB, outC);
    callVoid(0x02680294u, self, readU32(outA), readU32(outB), readU32(outC), 0u);
    writeSafeString(keyStr, 0x10108688u);
    callVoid(0x030ec67cu, paramPack, readU32(outA), keyStr, 0xffffffffu);
}

f32 calcClampedInvRatioB_026ef218(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> posBuf;
    u8* actorPos = posBuf.ptr()->data() + 0x00u;
    u8* targetPos = posBuf.ptr()->data() + 0x0cu;

    callVoid(0x026ee968u, self, targetPos);
    copyActorPos(actorPos, readPtr(self));
    const f32 dist = callF32(0x03c6fd44u, actorPos, targetPos);

    const f32 minD = readF32(readPtr(self + 0x20u));
    const f32 maxD = readF32(readPtr(self + 0x24u));
    f32 t = (dist - minD) / (maxD - minD);

    const f32 minT = readGuestF32(0x101189f8u);
    const f32 maxT = readGuestF32(0x10118b58u);
    const f32 scale = readF32(readPtr(self + 0x2cu));
    if (t < minT) {
        return scale * (maxT - minT);
    }
    if (t > maxT) {
        t = maxT;
    }
    return scale * (maxT - t);
}

u32 castRayAndCheckMinDist_0273bd9c(u8* self, u8* outPos, u8* originPos, u8* dirVec) {
    botw::GuestLocal<std::array<u8, 0x0c>> hitBuf;
    u8* hitPos = hitBuf.ptr()->data();

    const f32 zeroF = readGuestF32(0x101213f0u);
    const f32 rayLen = readF32(readPtr(self + 0x24u));
    if (callU32(0x02b685a0u, readPtr(self), originPos, dirVec, hitPos, 0xffffffffu, rayLen, zeroF,
                zeroF, zeroF) == 0u) {
        const f32 dist = callF32(0x03c6fd44u, hitPos, originPos);
        if (!(dist > readF32(readPtr(self + 0x20u)))) {
            return 0u;
        }
    }

    copyVec3(outPos, hitPos);
    return 1u;
}

} // namespace uking

BOTW_EXPORT(0x020952b8, &uking::formatAndSendStateLabel_020952b8);
BOTW_EXPORT(0x02172b70, &uking::applyActorSoundOverride_02172b70);
BOTW_EXPORT(0x0230b26c, &uking::applyScaledSpeedAndBackVec_0230b26c);
BOTW_EXPORT(0x02511b88, &uking::emitPosValActionA_02511b88);
BOTW_EXPORT(0x02554da4, &uking::emitPosValActionB_02554da4);
BOTW_EXPORT(0x026ef5a0, &uking::emitPosValActionC_026ef5a0);
BOTW_EXPORT(0x029da96c, &uking::initGlobalMatTableA_029da96c);
BOTW_EXPORT(0x023d8b6c, &uking::siteBossSpearBlownOffEnter_023d8b6c);
BOTW_EXPORT(0x025aa570, &uking::emitRandomDelayNamedAction_025aa570);
BOTW_EXPORT(0x021f5edc, &uking::registerParamSetA_021f5edc);
BOTW_EXPORT(0x0230b368, &uking::applyBaseSpeedAndBackVec_0230b368);
BOTW_EXPORT(0x024d50d0, &uking::emitIndexedActorAction_024d50d0);
BOTW_EXPORT(0x026de410, &uking::pickRandomDelayAndEmitAction_026de410);
BOTW_EXPORT(0x02784ed8, &uking::checkActorSlotAndCondition_02784ed8);
BOTW_EXPORT(0x020e0d3c, &uking::shootArrowAndSendItemMsg_020e0d3c);
BOTW_EXPORT(0x02953a58, &uking::rotateMatrixAroundOffset_02953a58);
BOTW_EXPORT(0x021893a0, &uking::calcActorBoundsCenter_021893a0);
BOTW_EXPORT(0x0249dbd8, &uking::queryAndExecuteSubActionA_0249dbd8);
BOTW_EXPORT(0x0249de6c, &uking::queryAndExecuteSubActionB_0249de6c);
BOTW_EXPORT(0x02a2bc90, &uking::destroyActorSubController_02a2bc90);
BOTW_EXPORT(0x026f7a78, &uking::emitPosAndBoolAction_026f7a78);
BOTW_EXPORT(0x02880f38, &uking::setupAndEmitTimedPosAction_02880f38);
BOTW_EXPORT(0x02893df4, &uking::emitDualPosAction_02893df4);
BOTW_EXPORT(0x028c5dfc, &uking::updateAttackDamageSlot_028c5dfc);
BOTW_EXPORT(0x020e0e20, &uking::trySendItemMsgState5_020e0e20);
BOTW_EXPORT(0x021e9994, &uking::initGlobalMatBlockA_021e9994);
BOTW_EXPORT(0x022145cc, &uking::initGlobalMatBlockB_022145cc);
BOTW_EXPORT(0x022146a4, &uking::initGlobalMatBlockC_022146a4);
BOTW_EXPORT(0x022153b8, &uking::initGlobalMatBlockD_022153b8);
BOTW_EXPORT(0x022f7588, &uking::initGlobalMatBlockE_022f7588);
BOTW_EXPORT(0x023686e0, &uking::initGlobalMatBlockF_023686e0);
BOTW_EXPORT(0x029a9f00, &uking::emitOffsetPosAction_029a9f00);
BOTW_EXPORT(0x029af170, &uking::initGlobalMatBlockG_029af170);
BOTW_EXPORT(0x029c4970, &uking::initGlobalMatBlockH_029c4970);
BOTW_EXPORT(0x021fd350, &uking::registerParamSetB_021fd350);
BOTW_EXPORT(0x02343338, &uking::tryFindBoneAndTransformPos_02343338);
BOTW_EXPORT(0x02472d28, &uking::calcClampedInvRatioA_02472d28);
BOTW_EXPORT(0x02481e04, &uking::initSubMotionAndParams_02481e04);
BOTW_EXPORT(0x029e60c4, &uking::cleanupActorStateAndEffect_029e60c4);
BOTW_EXPORT(0x0203c03c, &uking::allocAndInitSubObj_0203c03c);
BOTW_EXPORT(0x02681724, &uking::emitSubStateIntParam_02681724);
BOTW_EXPORT(0x026ef218, &uking::calcClampedInvRatioB_026ef218);
BOTW_EXPORT(0x0273bd9c, &uking::castRayAndCheckMinDist_0273bd9c);
