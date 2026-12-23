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

[[maybe_unused]] inline f32 ppcU32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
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

[[maybe_unused]] inline void copyMessageVec4(u8* dst, u8* msg) {
    u8* payload = callPtr(readU32(readPtr(msg) + 0x14u), msg);
    writeU32(dst + 0x00u, readU32(payload + 0x00u));
    writeU32(dst + 0x04u, readU32(payload + 0x04u));
    writeU32(dst + 0x08u, readU32(payload + 0x08u));
    writeU32(dst + 0x0cu, readU32(payload + 0x0cu));
}

[[maybe_unused]] inline void lookupAnimSlot(u8* dst, u32 tableAddr, u32 cstrAddr, u32 lookupAddr) {
    u8* table = readGuestPtr(tableAddr);
    botw::GuestLocal<std::array<u8, 0x08>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeSafeString(str, cstrAddr);
    callVoid(readGuestU32(0x1026392cu), str);
    const u32 hash = callU32(0x030c5d30u, readPtr(str));
    const u32 slot = callU32(lookupAddr, readPtr(table + 0x70cu), hash);
    writeU32(dst, (readU32(table + 0x740u) << 24) | slot);
}

[[maybe_unused]] inline void lookupAnimSlotWithPrep(u8* dst, u32 tableAddr, u32 vtblAddr,
                                                    u32 cstrAddr, u32 lookupAddr) {
    u8* table = readGuestPtr(tableAddr);
    callVoid(readU32(readGuestPtr(vtblAddr) + 0x1cu), guestPtr(cstrAddr));
    const u32 hash = callU32(0x030c5d30u, readGuestPtr(cstrAddr));
    const u32 slot = callU32(lookupAddr, readPtr(table + 0x70cu), hash);
    writeU32(dst, (readU32(table + 0x740u) << 24) | slot);
}

[[maybe_unused]] inline void emitWaitPosWithSubState(u8* self, u32 subOff, u32 paramOff,
                                                     u32 ctorDbgAddr, u32 dtorDbgAddr,
                                                     u32 defaultValAddr, u32 valKeyAddr,
                                                     u32 posKeyAddr, u32 actionNameAddr) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* posVec = buf + 0x08u;
    u8* paramPack = buf + 0x18u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, ctorDbgAddr);
    writeU32(paramPack + 0x680u, 0u);

    copyActorPos(posVec, readPtr(self));

    f32 val = readGuestF32(defaultValAddr);
    u8* sub = readPtr(self + subOff);
    if (sub != nullptr) {
        const f32 paramVal = readF32(self + paramOff);
        callVoid(0x0314e2f8u, paramVal, sub, posVec);
        val = callF32(0x033aa804u, sub, static_cast<s32>(readF32(self + paramOff)));
    }

    writeSafeString(keyStr, valKeyAddr);
    callVoid(0x030ec75cu, val, paramPack, keyStr, 0xffffffffu);

    writeSafeString(keyStr, posKeyAddr);
    callVoid(0x030ec7dcu, paramPack, posVec, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, dtorDbgAddr, 0u, 0u);
}

} // namespace

namespace uking {

void createAndInitActionSub_0205590c(u8* self, u8* heap) {
    callVoid(readU32(readPtr(self + 0x50u) + 0x3cu), self);

    botw::GuestLocal<std::array<u8, 0x70>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* argVal = buf + 0x00u;
    u8* params = buf + 0x04u;

    writeU32(params + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(params + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(params + 0x08u, readGuestU32(0x10549dd8u));
    writeU32(params + 0x0cu, readGuestU32(0x10549df4u));
    writeU32(params + 0x10u, readGuestU32(0x10549df8u));
    writeU32(params + 0x14u, readGuestU32(0x10549dfcu));
    writeU32(params + 0x18u, readGuestU32(0x10009cc0u));
    writeU32(params + 0x1cu, readGuestU32(0x10009cc4u));
    writeU32(params + 0x20u, 0x10u);
    writeU32(params + 0x24u, readGuestU32(0x10009b78u));
    writeU32(params + 0x28u, readGuestU32(0x10009b78u));
    writeU32(params + 0x2cu, readGuestU32(0x102c8ce0u));
    writeU32(params + 0x30u, readGuestU32(0x102c8ce0u));
    writeU32(params + 0x34u, readGuestU32(0x102c8ce0u));
    writeU32(params + 0x38u, readGuestU32(0x10009cc0u));
    writeU32(params + 0x3cu, readGuestU32(0x10009cc0u));
    writeU32(params + 0x40u, readGuestU32(0x10009cc8u));
    writeU32(params + 0x44u, readGuestU32(0x10009cc0u));
    writeU32(params + 0x48u, readGuestU32(0x10009cccu));
    writeU32(params + 0x4cu, 0u);
    writeU32(params + 0x50u, 4u);
    writeU32(params + 0x54u, 0u);
    *(params + 0x58u) = 0u;
    *(params + 0x59u) = 0u;

    callVoid(readU32(readPtr(self + 0x50u) + 0x34u), self, params);
    writeU32(argVal, readU32(params + 0x50u));
    callVoid(0x034729a0u, params, argVal);

    u8* mem = callPtr(0x0308e5a0u, 0x298u, heap, 4u);
    if (mem == nullptr) {
        writePtr(self + 0x1cu, nullptr);
    } else {
        writePtr(self + 0x1cu, callPtr(0x034662d8u, mem, readPtr(self) + 4u));
    }
    callVoid(0x0346710cu, readPtr(self + 0x1cu), params, heap, readGuestPtr(0x1046fe50u));
    callVoid(0x03467784u, readGuestF32(0x10462d2cu), readPtr(self + 0x1cu));
}

void emitPosTargetAction_027a9b3c(u8* self, u8* targetPos) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* valStr = buf + 0x08u;
    u8* posVec = buf + 0x10u;
    u8* posCopy = buf + 0x1cu;
    u8* paramPack = buf + 0x28u;

    if (*(self + 0x35u) == 0u && *(self + 0x36u) == 0u) {
        writeSafeString(valStr, 0x1012f9ecu);
    } else {
        writeSafeString(valStr, readU32(self + 0x118u));
    }
    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x027b0760u);
    writeU32(paramPack + 0x680u, 0u);

    copyActorPos(posVec, readPtr(self));
    copyVec3(posCopy, posVec);

    writeSafeString(keyStr, 0x1012f9f4u);
    callVoid(0x030ec7dcu, paramPack, posCopy, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x1012fa00u);
    callVoid(0x030ec7dcu, paramPack, targetPos, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x1012fa0cu);
    callVoid(readU32(readPtr(valStr + 0x04u) + 0x1cu), valStr);
    callVoid(0x030ec604u, paramPack, readPtr(valStr), keyStr, 0u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x1012fa18u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x027b07fcu, 0u, 0u);
}

void emitEventStateAction_0263edb4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x02641954u);
    writeU32(paramPack + 0x680u, 0u);

    writeSafeString(keyStr, 0x100fdc40u);
    const u32 stateId = callU32(readU32(readPtr(self + 0x0cu) + 0x1bcu), self);
    callVoid(0x030ec860u, paramPack, stateId, keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x100fdc28u);
    callVoid(0x030ec67cu, paramPack, readU32(readPtr(self + 0x48u)), keyStr, 0xffffffffu);

    writeSafeString(keyStr, 0x100fdc34u);
    callVoid(0x030ec67cu, paramPack, readU32(readPtr(self + 0x4cu)), keyStr, 0xffffffffu);

    if (*(self + 0x81u) == 0u) {
        *(self + 0x81u) = 1u;
        callVoid(0x037b8284u, self, guestPtr(0x100fdc18u), paramPack);
    } else {
        callVoid(0x037b8284u, self, guestPtr(0x100fdc10u), paramPack);
    }
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x026419f0u, 0u, 0u);
}

void emitWaitPosAction_024ef56c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* vec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    const u32 minT = readU32(self + 0x38u);
    const u32 maxT = readU32(self + 0x3cu);
    u32 chosen = minT;
    if (minT != maxT) {
        const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        chosen += static_cast<u32>((static_cast<u64>(rng) * static_cast<u32>(maxT - minT)) >> 32);
    }
    writeF32(self + 0x34u, ppcS32BiasToF32(chosen, 0x100ce018u));

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x024efd30u);
    writeU32(paramPack + 0x680u, 0u);

    callVoid(0x024ef340u, self, vec);
    writeSafeString(keyStr, 0x100ce020u);
    callVoid(0x030ec7dcu, paramPack, vec, keyStr, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100ce02cu), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x024efdccu, 0u, 0u);
}

void decodePackedRotationMatrix_0252bc3c(u8* outMat, u32 rx, u32 ry, u32 rz) {
    const u32 xOff = (rx >> 20) & 0xff0u;
    const f32 xFrac = ppcU32BiasToF32(rx & 0xffffffu, 0x100d6a08u) * readGuestF32(0x100d6a00u);
    const f32 sx =
        std::fmaf(readGuestF32(0x1026136cu + xOff), xFrac, readGuestF32(0x10261368u + xOff));
    const f32 cx =
        std::fmaf(readGuestF32(0x10261374u + xOff), xFrac, readGuestF32(0x10261370u + xOff));

    const u32 yOff = (ry >> 20) & 0xff0u;
    const f32 yFrac = ppcU32BiasToF32(ry & 0xffffffu, 0x100d6a08u) * readGuestF32(0x100d6a00u);
    const f32 cy =
        std::fmaf(readGuestF32(0x10261374u + yOff), yFrac, readGuestF32(0x10261370u + yOff));
    const f32 sy =
        std::fmaf(readGuestF32(0x1026136cu + yOff), yFrac, readGuestF32(0x10261368u + yOff));

    const u32 zOff = (rz >> 20) & 0xff0u;
    const f32 zFrac = ppcU32BiasToF32(rz & 0xffffffu, 0x100d6a08u) * readGuestF32(0x100d6a00u);
    const f32 sz =
        std::fmaf(readGuestF32(0x1026136cu + zOff), zFrac, readGuestF32(0x10261368u + zOff));
    const f32 cz =
        std::fmaf(readGuestF32(0x10261374u + zOff), zFrac, readGuestF32(0x10261370u + zOff));

    const f32 cySz = cy * sz;
    const f32 syCz = sy * cz;
    const f32 cyCz = cy * cz;
    const f32 sySz = sy * sz;

    writeF32(outMat + 0x0cu, cx * sz);
    writeF32(outMat + 0x18u, std::fmaf(sx, cySz, -syCz));
    writeF32(outMat + 0x04u, std::fmaf(sx, syCz, -cySz));
    writeF32(outMat + 0x10u, cx * cz);
    writeF32(outMat + 0x1cu, std::fmaf(sx, cyCz, sySz));
    writeF32(outMat + 0x08u, cx * sy);
    writeF32(outMat + 0x00u, std::fmaf(sx, sySz, cyCz));
    writeF32(outMat + 0x14u, -sx);
    writeF32(outMat + 0x20u, cx * cy);
}

void finishSubActionIfDone_0299ad78(u8* self) {
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x11cu), self) != 0u) {
        return;
    }

    u8* sub = callPtr(0x02b62bc8u, readPtr(self));
    if (sub != nullptr) {
        callVoid(readU32(readPtr(sub + 0x1cu) + 0x3cu), sub);
        callVoid(readU32(readPtr(sub + 0x1cu) + 0x44u), sub);
    }

    botw::GuestLocal<std::array<u8, 0x8c>> strBuf;
    u8* buf = strBuf.ptr()->data();

    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);

    u8* actor = readPtr(self);
    writeU32(buf + 0x04u, 0x10176428u);
    callVoid(readU32(readPtr(actor + 0x08u) + 0x1cu), actor + 0x04u);
    callVoid(0x030b0e10u, buf, guestPtr(0x10176500u), readPtr(actor + 0x04u));

    callVoid(0x030ea2e0u, self);
    callVoid(0x037b8284u, self, guestPtr(0x101764f0u), nullptr);
}

s32 calcScaledFrameCount_02217d50(u8* self) {
    if (*readPtr(self + 0x34u) == 0u) {
        s32 count = static_cast<s32>(callU32(0x02b71800u, readPtr(self)));
        if (count < 1) {
            count = 1;
        }
        return static_cast<s32>(ppcS32BiasToF32(static_cast<u32>(count), 0x10057218u) *
                                readF32(readPtr(self + 0x2cu)));
    }

    u8* holder = readPtr(readPtr(readPtr(self) + 0x39cu) + 0x78u);
    u8* entries = readPtr(holder + 0x244u);
    if (readU32(holder + 0x240u) > 8u) {
        entries += 0x20u;
    }
    const u32 rawCount = readU32(readPtr(entries) + 0x2cu);
    return static_cast<s32>(ppcS32BiasToF32(rawCount, 0x10057218u) *
                            readF32(readPtr(self + 0x2cu)));
}

f32 calcTargetDistance2DOr3D_027549e4(u8* self) {
    u8* actor = readPtr(self);
    if (*readPtr(self + 0x28u) == 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
        u8* posVec = posBuf.ptr()->data();
        copyActorPos(posVec, actor);
        return callF32(0x03c6fd44u, posVec, readPtr(self + 0x2cu));
    }

    u8* target = readPtr(self + 0x2cu);
    const f32 dz = readF32(actor + 0x224u) - readF32(target + 0x08u);
    const f32 dx = readF32(actor + 0x204u) - readF32(target + 0x00u);
    const f32 distSq = std::fmaf(dx, dx, dz * dz);

    f32 scale = readGuestF32(0x10124744u);
    if (scale < distSq) {
        scale = rsqrtFast(distSq, 0x1012474cu, 0x10124748u);
    }
    return scale * distSq;
}

u32 tryEnterShieldSurfOrAction_027f36fc(u8* self) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* paramPack = buf + 0x08u;

    writeSafeString(keyStr, 0x10138e28u);
    const u32 found = callU32(0x037b82e8u, self, keyStr);
    if (found == 0u && ((readU32(readPtr(self) + 0x364u) >> 27) & 1u) == 0u) {
        callVoid(0x027f0e6cu, self, 0u, 1u, 0u);
        callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x027f94bcu);
        writeU32(paramPack + 0x680u, 0u);
        callVoid(0x037b8284u, self, guestPtr(0x10138e28u), paramPack);
        callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
        return 1u;
    }
    return 0u;
}

} // namespace uking

BOTW_EXPORT(0x0205590c, &uking::createAndInitActionSub_0205590c);
BOTW_EXPORT(0x027a9b3c, &uking::emitPosTargetAction_027a9b3c);
BOTW_EXPORT(0x0263edb4, &uking::emitEventStateAction_0263edb4);
BOTW_EXPORT(0x024ef56c, &uking::emitWaitPosAction_024ef56c);
BOTW_EXPORT(0x0252bc3c, &uking::decodePackedRotationMatrix_0252bc3c);
BOTW_EXPORT(0x0299ad78, &uking::finishSubActionIfDone_0299ad78);
BOTW_EXPORT(0x02217d50, &uking::calcScaledFrameCount_02217d50);
BOTW_EXPORT(0x027549e4, &uking::calcTargetDistance2DOr3D_027549e4);
BOTW_EXPORT(0x027f36fc, &uking::tryEnterShieldSurfOrAction_027f36fc);
