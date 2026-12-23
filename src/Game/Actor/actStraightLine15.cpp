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

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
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

template <std::size_t N>
[[maybe_unused]] inline void fillGuestU32(const std::array<u32, N>& addrs, u32 val) {
    for (u32 addr : addrs) {
        writeGuestU32(addr, val);
    }
}

[[maybe_unused]] inline u8* getActorParamEntry(u8* actor, u32 index) {
    u8* holder = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entries = readPtr(holder + 0x244u);
    if (readU32(holder + 0x240u) > index) {
        entries += index * 4u;
    }
    return readPtr(entries);
}

[[maybe_unused]] inline void copyMessageVec4(u8* dst, u8* msg) {
    u8* payload = callPtr(readU32(readPtr(msg) + 0x14u), msg);
    writeU32(dst + 0x00u, readU32(payload + 0x00u));
    writeU32(dst + 0x04u, readU32(payload + 0x04u));
    writeU32(dst + 0x08u, readU32(payload + 0x08u));
    writeU32(dst + 0x0cu, readU32(payload + 0x0cu));
}

[[maybe_unused]] inline void emitRailTargetAction(u8* self, u32 railOff, u32 paramOff,
                                                  u32 ctorDbgAddr, u32 dtorDbgAddr,
                                                  u32 defaultDistAddr, u32 distKeyAddr,
                                                  u32 posKeyAddr, u32 actionNameAddr) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, ctorDbgAddr);
    writeU32(buf + 0x6a0u, 0u);

    u8* actor = readPtr(self);
    writeU32(buf + 0x08u, readU32(actor + 0x204u));
    writeU32(buf + 0x0cu, readU32(actor + 0x214u));
    writeU32(buf + 0x10u, readU32(actor + 0x224u));

    f32 dist = readGuestF32(defaultDistAddr);
    u8* rail = readPtr(self + railOff);
    if (rail != nullptr) {
        callVoid(0x0314e2f8u, rail, buf + 0x08u, readF32(self + paramOff));
        const s32 index = static_cast<s32>(readF32(self + paramOff));
        dist = callF32(0x033aa804u, readPtr(self + railOff), index);
    }

    writeSafeString(buf + 0x00u, distKeyAddr);
    callVoid(0x030ec75cu, buf + 0x20u, buf + 0x00u, 0xffffffffu, dist);
    writeSafeString(buf + 0x00u, posKeyAddr);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x08u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, dtorDbgAddr, 0u, 0u);
}

[[maybe_unused]] inline u32 emitPatrolAction(u8* self, u32 actionNameAddr, u32 posKeyAddr,
                                             bool withSpeed) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, actionNameAddr);
    if (callU32(0x037b82e8u, self, buf + 0x00u) == 1u) {
        return 0u;
    }

    if (withSpeed) {
        const u32 speed = readU32(readPtr(self + 0x3cu));
        writeU32(self + 0xc4u, speed);
        writeU32(self + 0xc8u, readGuestU32(0x10138d78u));
        writeU32(self + 0xc0u, speed);
    }

    callVoid(0x027f0e6cu, self, 0u, 1u, 1u);
    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x027f94bcu);
    writeU32(buf + 0x690u, 0u);
    writeSafeString(buf + 0x08u, posKeyAddr);
    callVoid(0x030ec7dcu, buf + 0x10u, self + 0x74u, buf + 0x08u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
    return 1u;
}

} // namespace

namespace uking {

void emitActorActionIfUnset_024c6b30(u8* self, u8* targetKey) {
    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, readGuestU32(0x1046319cu));
    if (callU32(0x037b82e8u, self, buf + 0x00u) != 0u) {
        return;
    }

    writeSafeString(buf + 0x00u, readGuestU32(0x104631a4u));
    if (callU32(0x037b82e8u, self, buf + 0x00u) != 0u) {
        return;
    }

    u8* actor = readPtr(self);
    callVoid(readU32(readPtr(actor + 0xe8u) + 0x2ecu), actor, 0u, readGuestF32(0x100c8588u));
    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x024c9bacu);
    writeU32(buf + 0x688u, 0u);
    callVoid(0x024c6b10u, self, buf + 0x08u);
    writeSafeString(buf + 0x00u, 0x100c86ecu);
    callVoid(0x030ec860u, buf + 0x08u, targetKey, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, readGuestPtr(0x10463190u), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x024c9c48u, 0u, 0u);
}

u32 isPlayerInRangeWhenActive_02555d4c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();

    writeSafeString(key, 0x100ddd28u);
    if (callU32(0x037b82e8u, self, key) == 0u) {
        return 0u;
    }

    u8* playerPos = callPtr(0x02b62a40u);
    u8* actor = readPtr(self);
    const f32 dy = readF32(actor + 0x214u) - readF32(playerPos + 0x04u);
    if (!(std::fabs(static_cast<f64>(dy)) < static_cast<f64>(readGuestF32(0x100ddd18u)))) {
        return 0u;
    }

    const f32 dz = readF32(actor + 0x224u) - readF32(playerPos + 0x08u);
    const f32 dx = readF32(actor + 0x204u) - readF32(playerPos + 0x00u);
    const f32 distSq = std::fmaf(dx, dx, dz * dz);
    f32 invDist = readGuestF32(0x100ddcf8u);
    if (invDist < distSq) {
        invDist = rsqrtFast(distSq, 0x100ddd20u, 0x100ddd1cu);
    }
    return (invDist * distSq) < readGuestF32(0x100ddd24u) ? 1u : 0u;
}

void emitTimedSfx_02627e1c(u8* self, u8* pos, u8* scale) {
    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 randUnit = std::bit_cast<f32>((rng >> 9) | 0x3f800000u) - readGuestF32(0x100fa1c4u);
    const f32 threshold = randUnit * readGuestF32(0x100fa1c8u);
    const f32 limit = ppcS32BiasToF32(readU32(readPtr(self + 0x5cu)), 0x100fa1d0u);

    const u32 strOffset = !(threshold < limit) ? 0x64u : 0x4cu;
    callVoid(readU32(readPtr(self + strOffset + 0x04u) + 0x1cu), self + strOffset);
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), readPtr(self + strOffset),
             readU32(readGuestPtr(0x10463f6cu) + 0x10u), pos, scale, 0u, 1u);
}

u32 startPatrolActionWithSpeed_027f4084(u8* self) {
    return emitPatrolAction(self, 0x10138e74u, 0x10138e7cu, true);
}

void initEquipArrowState_02ae923c(u8* self) {
    callVoid(0x02afac1cu, self);
    callVoid(0x02ae7960u, self);

    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x50u, 0xffffffffu);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x68u, readU32(readPtr(self + 0x08u) + 0x214u));
    *(self + 0xe8u) = 0u;

    callVoid(0x0378da14u, self + 0xccu);
    callVoid(readU32(readPtr(self + 0xecu) + 0x1cu), self + 0xccu);
    *(self + 0x11cu) = 0u;
    callVoid(0x0378da14u, self + 0x100u);
    callVoid(readU32(readPtr(self + 0x120u) + 0x1cu), self + 0x100u);
    *(self + 0x160u) = 0u;
    callVoid(0x0378da14u, self + 0x144u);
    callVoid(readU32(readPtr(self + 0x164u) + 0x1cu), self + 0x144u);

    writeU16(self + 0x18au, 0u);
    writeU16(self + 0x18cu, 0u);

    u8* owner = readPtr(self + 0x08u);
    u16 flags = readU16(self + 0x18eu);
    if (callU32(0x02c1b300u, owner) == 0u || callU32(0x02c1b6c0u, owner, 0u) != 0u) {
        flags = static_cast<u16>((flags | 0x10u) & 0xff7fu);
    } else {
        flags = static_cast<u16>(flags & 0xff6fu);
    }
    *(self + 0x190u) = 0u;
    writeU16(self + 0x18eu, static_cast<u16>(flags & 0xfedfu));

    callVoid(0x02ae9120u, self);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x6cu, 0xffffffffu);
    writeU32(self + 0x198u, readGuestU32(0x101a8914u));
}

void registerAIParams_024422b8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();

    writeSafeString(key, 0x100b61d0u);
    callVoid(0x02440ec4u, self, self + 0x10u, key);
    writeSafeString(key, 0x100b6198u);
    callVoid(0x02440ec4u, self, self + 0x14u, key);
    writeSafeString(key, 0x100b61acu);
    callVoid(0x02440ec4u, self, self + 0x18u, key);
    writeSafeString(key, 0x100b61c0u);
    callVoid(0x02440ed4u, self, self + 0x1cu, key);
    writeSafeString(key, 0x100b61e0u);
    callVoid(0x02440ed4u, self, self + 0x20u, key);
    writeSafeString(key, 0x100b61f4u);
    callVoid(0x02440ed4u, self, self + 0x24u, key);
    writeSafeString(key, 0x100b6208u);
    callVoid(0x02440ebcu, self, self + 0x28u, key);

    callVoid(readU32(readPtr(self + 0x08u) + 0x6cu), self);
}

u32 handleActorSignalMessage_0248f988(u8* self, u8* msg) {
    u8* idPtrA = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(idPtrA) == 0x03000003u) {
        callU32(0x0201f0b4u, self, msg);
        *(self + 0xf7cu) = 1u;
        u8* listener = readPtr(readGuestPtr(0x1046cd00u) + 0x94u);
        if (listener != nullptr) {
            callVoid(readU32(readPtr(listener) + 0x14u), listener, self, 0x03000004u, 1u);
        }
        return 1u;
    }

    u8* idPtrB = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(idPtrB) == 0x03000004u) {
        callU32(0x0201f0b4u, self, msg);
        callVoid(0x03799cd4u, self, 9u);
        return 1u;
    }

    return callU32(0x0201f0b4u, self, msg);
}

void playIndexedSound_027cafb0(u8* self, u8* prefixStr, s32 index) {
    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* buf = strBuf.ptr()->data();

    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x04u, 0x10132580u);

    s32 chosenIdx = index;
    if (chosenIdx == -1) {
        const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        chosenIdx = static_cast<s32>((static_cast<u64>(rng) * 5ull) >> 32);
    }

    callVoid(readU32(readPtr(prefixStr + 0x04u) + 0x1cu), prefixStr);
    callVoid(0x030b0e10u, buf, guestPtr(0x101325c0u), readPtr(prefixStr + 0x00u),
             static_cast<u32>(chosenIdx));
    callVoid(0x02b5697cu, self + 0x48u, buf, readGuestF32(0x101325bcu));
}

u32 isLinkedActorWithinRange_0216a684(u8* self) {
    if (*(self + 0x894u) == 0u) {
        return 0u;
    }

    u8* target = callPtr(0x03125ad0u, self + 0x888u, readPtr(self));
    if (target == nullptr) {
        return 0u;
    }

    const f32 dz = readF32(target + 0x224u) - readF32(self + 0x904u);
    const f32 dx = readF32(target + 0x204u) - readF32(self + 0x8fcu);
    const f32 distSq = std::fmaf(dx, dx, dz * dz);
    f32 invDist = readGuestF32(0x100340a8u);
    if (invDist < distSq) {
        invDist = rsqrtFast(distSq, 0x100340b0u, 0x100340acu);
    }

    const f32 maxDist = ppcS32BiasToF32(readGuestU32(0x10463038u), 0x100340b8u);
    return !(maxDist < invDist * distSq) ? 1u : 0u;
}

u32 handleSeqNextMessage_02892a64(u8* self, u8* msg) {
    u8* idPtr = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(idPtr) != 0x080000a6u) {
        return 0u;
    }

    *(self + 0x4cu) = 1u;
    copyMessageVec4(self + 0x3cu, msg);

    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();
    writeSafeString(key, 0x1014ffacu);
    if (callU32(0x037b82e8u, self, key) == 0u) {
        *(self + 0x4cu) = 0u;
        callVoid(0x0378da14u, self + 0x30u);
        callVoid(readU32(readPtr(self + 0x50u) + 0x1cu), self + 0x30u);
        return 0u;
    }
    return 1u;
}

void raycastActorFloor_0203fb84(u8* self, u8* outHit, u32 downward) {
    u8* sub = readPtr(self + 0x0cu);
    const s32 boneIdx = static_cast<s32>(readU32(sub + 0x10u));

    botw::GuestLocal<std::array<u8, 0x54>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (boneIdx < 0) {
        callVoid(0x03c6fe90u, readPtr(sub + 0x00u) + 0x34u, guestPtr(0x10549864u), buf + 0x18u);
    } else {
        u8* arr = readPtr(sub + 0x04u);
        u8* elem = readPtr(arr + 0x08u);
        if (static_cast<u32>(boneIdx) < readU32(arr + 0x04u)) {
            elem += static_cast<u32>(boneIdx) * 0x8cu;
        }
        callVoid(0x03c6fe90u, readPtr(sub + 0x00u) + 0x34u, elem + 0x5cu, buf + 0x18u);
    }

    const f32 baseX = readF32(buf + 0x24u);
    const f32 baseY = readF32(buf + 0x34u);
    const f32 baseZ = readF32(buf + 0x44u);
    const f32 halfHeight = readF32(self + 0x2cu);

    writeF32(buf + 0x00u, baseX);
    writeF32(buf + 0x04u, baseY + halfHeight);
    writeF32(buf + 0x08u, baseZ);
    writeF32(buf + 0x0cu, baseX);
    writeF32(buf + 0x10u, (downward != 0u) ? (baseY - halfHeight) : baseY);
    writeF32(buf + 0x14u, baseZ);

    callVoid(0x02b67a70u, buf + 0x00u, buf + 0x0cu, 0u, readPtr(self + 0x04u), outHit, 0u, 0u,
             readGuestF32(0x10007f2cu));
}

void triggerAudioParamAndSound_0269b028(u8* self) {
    u8* audioMgr = readPtr(self + 0x394u);
    if (audioMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, 0x1010bdc8u);
    const f32 vol = readGuestF32(0x1010bdbcu);
    callVoid(0x0370dcf8u, audioMgr, buf + 0x00u, 0u, 2u, 1u, vol, vol);

    u8* entry = getActorParamEntry(self, 0x41u);
    if (entry != nullptr) {
        const f32 paramVal = ppcS32BiasToF32(readU32(entry + 0x2cu), 0x1010bdc0u);
        writeU32(buf + 0x08u, readGuestU32(0x1010bb70u));
        writeU32(buf + 0x0cu, readGuestU32(0x1010bb74u));
        callVoid(0x0370e720u, audioMgr, 0u, 2u, buf + 0x08u, paramVal);
    }

    writeU32(buf + 0x08u, readGuestU32(0x1010bb78u));
    writeU32(buf + 0x0cu, readGuestU32(0x1010bb7cu));
    callVoid(0x0370e720u, audioMgr, 0u, 2u, buf + 0x08u, readGuestF32(0x1010bd74u));
}

u32 raycastAndTransformHit_0203c398(u8* self, u8* outPos, u8* outNormal, u8* mtx, u8* basePos,
                                    u32 downward) {
    botw::GuestLocal<std::array<u8, 0x64>> localBuf;
    u8* buf = localBuf.ptr()->data();

    const f32 x = readF32(basePos + 0x00u);
    const f32 y = readF32(basePos + 0x04u);
    const f32 z = readF32(basePos + 0x08u);
    const f32 offset = readGuestF32(0x10007c70u);
    const f32 endY = (downward != 0u) ? (y - offset) : y;

    writeF32(buf + 0x00u, x);
    writeF32(buf + 0x04u, y + offset);
    writeF32(buf + 0x08u, z);
    writeF32(buf + 0x0cu, x);
    writeF32(buf + 0x10u, endY);
    writeF32(buf + 0x14u, z);

    const u32 hit = callU32(0x02b678a8u, buf + 0x00u, buf + 0x0cu, buf + 0x18u, buf + 0x24u, 0u,
                            readGuestF32(0x10007c54u));
    if (hit == 0u) {
        writeF32(buf + 0x18u, x);
        writeF32(buf + 0x1cu, endY);
        writeF32(buf + 0x20u, z);
        writeU32(buf + 0x24u, readGuestU32(0x10549de8u));
        writeU32(buf + 0x28u, readGuestU32(0x10549decu));
        writeU32(buf + 0x2cu, readGuestU32(0x10549df0u));
    }

    callVoid(0x03c6ff74u, mtx, buf + 0x30u);
    callVoid(0x03c6fdb4u, buf + 0x30u, buf + 0x18u, outPos);
    writeF32(outPos + 0x04u, readF32(outPos + 0x04u) + readF32(self + 0x3cu));
    callVoid(0x03c6fe08u, buf + 0x30u, buf + 0x24u, outNormal);
    return hit;
}

void emitTargetedAttack_020e3ad0(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return;
    }

    u8* tag = callPtr(0x02c1960cu);
    if (callU32(0x034bcbbcu, readPtr(actor + 0x3a0u), tag) == 0u) {
        return;
    }

    writeU32(self + 0x50u, readU32(readPtr(self + 0x44u)));
    writeU32(self + 0x54u, readU32(readPtr(self + 0x30u)));
    writeU32(self + 0x5cu, readU32(readPtr(self + 0x38u)));
    writeU32(self + 0x60u, readU32(readPtr(self + 0x3cu)));
    const u32 bodyId = readU32(readPtr(self + 0x48u));

    if (callU32(0x020e3a4cu, self) != 0u) {
        writeU32(self + 0x50u, 4u);
    }

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self));
    const s32 atkPower = static_cast<s32>(readF32(self + 0x54u));
    const s32 atkDamage = static_cast<s32>(readF32(self + 0x5cu));
    const s32 atkFlag = static_cast<s32>(readF32(self + 0x60u));
    callVoid(0x02c14f90u, atkMgr, 8u, readU32(self + 0x50u) | 0x80u, static_cast<u32>(atkPower),
             static_cast<u32>(atkDamage), static_cast<u32>(atkFlag), 1u, 0xffffffffu,
             readGuestF32(0x1001cbb0u), 0u, bodyId, 0xffffffffu);
    writeU32(self + 0x58u, readU32(readPtr(self + 0x34u)));
}

void registerDualBoneNodes_024878b0(u8* self, u8* prefixStr, u8* firstStr, u8* secondStr) {
    const u32 flags = readU32(self + 0xf00u);
    if (((flags >> 25) & 1u) == 1u) {
        return;
    }

    writeU32(self + 0xf00u, flags | 0x02000000u);

    botw::GuestLocal<std::array<u8, 0x240>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(readU32(readPtr(prefixStr + 0x04u) + 0x1cu), prefixStr);
    u8* prefixA = readPtr(prefixStr);
    callVoid(readU32(readPtr(firstStr + 0x04u) + 0x1cu), firstStr);
    callVoid(0x031cf5fcu, buf + 0x000u, prefixA, readPtr(firstStr), guestPtr(0x100c2120u));
    callVoid(0x02b272a0u, self + 0x1b64u, self, buf + 0x000u);
    callVoid(0x02b27414u, self + 0x1b64u);

    callVoid(readU32(readPtr(prefixStr + 0x04u) + 0x1cu), prefixStr);
    u8* prefixB = readPtr(prefixStr);
    callVoid(readU32(readPtr(secondStr + 0x04u) + 0x1cu), secondStr);
    callVoid(0x031cf5fcu, buf + 0x118u, prefixB, readPtr(secondStr), guestPtr(0x100c2120u));
    callVoid(0x02b272a0u, self + 0x1cd8u, self, buf + 0x118u);
    callVoid(0x02b27414u, self + 0x1cd8u);

    callVoid(0x031cf8d0u, buf + 0x118u, 2u);
    callVoid(0x031cf8d0u, buf + 0x000u, 2u);
}

void emitActorEffectWithRandomScale_0251c898(u8* self) {
    botw::GuestLocal<std::array<u8, 0xe8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x14u, 0u);
    writeU32(buf + 0xdcu, 0x100d5b60u);
    callVoid(0x031f9818u, buf + 0x18u);

    u8* actor = readPtr(self);
    writeU32(buf + 0x08u, readU32(actor + 0x204u));
    writeU32(buf + 0x0cu, readU32(actor + 0x214u));
    writeU32(buf + 0x10u, readU32(actor + 0x224u));
    writeSafeString(buf + 0x00u, 0x100d5b84u);
    callVoid(0x031f9870u, buf + 0x18u, buf + 0x08u, buf + 0x00u, 0x0cu, 4u);

    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const f32 randUnit = std::bit_cast<f32>((rng >> 9) | 0x3f800000u) - readGuestF32(0x100d5b78u);
    const f32 scale = std::fmaf(randUnit, readGuestF32(0x100d5b7cu), readGuestF32(0x100d5b80u));
    callVoid(0x037b55a4u, buf + 0x14u, scale);
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), guestPtr(0x100d5b88u),
             readU32(readGuestPtr(0x10463f6cu) + 0x10u), self + 0x38u, buf + 0x14u, 0u, 1u);
}

void updateRandomTimerAndClearFlags_0253564c(u8* self) {
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x124u), self) != 0u) {
        const u32 minVal = readU32(self + 0x88u);
        const u32 maxVal = readU32(self + 0x8cu);
        u32 chosen = minVal;
        if (minVal != maxVal) {
            const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
            chosen = static_cast<u32>((static_cast<u64>(rng) * static_cast<u64>(maxVal - minVal)) >>
                                      32) +
                     minVal;
        }
        writeF32(self + 0x84u, ppcS32BiasToF32(chosen, 0x100d81c8u));

        u8* sub = readPtr(readPtr(self) + 0x3b0u);
        writeU32(sub + 0x10u, readU32(sub + 0x10u) & 0xffffffbfu);

        u8* actor = readPtr(self);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffffdfffu);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffff7fffu);
    }

    callVoid(readU32(readPtr(self + 0x0cu) + 0x134u), self);
}

u32 tryFindAttackTargetOrFallback_026737b8(u8* self, u8* outResult) {
    botw::GuestLocal<std::array<u8, 0x24>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* mgr = callPtr(0x0294f338u, readPtr(self));
    if (mgr != nullptr) {
        u8* actor = readPtr(self);
        writeU32(buf + 0x00u, readU32(actor + 0x204u));
        writeU32(buf + 0x04u, readU32(actor + 0x214u));
        writeU32(buf + 0x08u, readU32(actor + 0x224u));
        u8* target = callPtr(0x02499158u, mgr, 0x80u, buf + 0x00u);
        if (callU32(0x0378db34u, target) != 0u) {
            *(outResult + 0x40u) = *(outResult + 0x40u) | 4u;
            callVoid(0x025c492cu, outResult, target);
            return 1u;
        }
    }

    writeU32(buf + 0x0cu, 0xffffffffu);
    writeU32(buf + 0x10u, 0u);
    writeU32(buf + 0x14u, 0u);
    writeU32(buf + 0x18u, 0u);
    writeU32(buf + 0x1cu, 0x101b1110u);
    const u32 result = callU32(0x0267366cu, self, buf + 0x0cu, outResult);
    callVoid(0x03180688u, buf + 0x0cu, 0u);
    return result;
}

void emitTargetPosOrClearAction_028e8648(u8* self) {
    if (*(self + 0x2du) != 0u) {
        u8* sub = readPtr(readPtr(self) + 0x38cu);
        if (sub != nullptr) {
            callVoid(0x0317f700u, sub, 0u);
        }
    }

    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (callU32(readU32(readPtr(self + 0x0cu) + 0x13cu), self, buf + 0x08u) == 0u) {
        callVoid(0x037b8284u, self, guestPtr(0x1015be08u), nullptr);
        return;
    }

    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x028e8b54u);
    writeU32(buf + 0x694u, 0u);
    writeSafeString(buf + 0x00u, 0x1015be10u);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1015be08u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x028e8bf0u, 0u, 0u);
}

void probeVerticalSurfaceHit_02034824(u8* self, u8* outPos, u8* outNormal, u8* mtx) {
    botw::GuestLocal<std::array<u8, 0x6c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x00u, readU32(self + 0x28u));
    writeU32(buf + 0x04u, readU32(self + 0x2cu));
    writeU32(buf + 0x08u, readU32(self + 0x30u));
    callVoid(0x03c6fdb4u, mtx, buf + 0x00u, buf + 0x00u);

    const f32 x = readF32(buf + 0x00u);
    const f32 y = readF32(buf + 0x04u);
    const f32 z = readF32(buf + 0x08u);
    const f32 offset = readGuestF32(0x10006b04u);

    writeF32(buf + 0x0cu, x);
    writeF32(buf + 0x10u, y + offset);
    writeF32(buf + 0x14u, z);
    writeF32(buf + 0x18u, x);
    writeF32(buf + 0x1cu, y - offset);
    writeF32(buf + 0x20u, z);

    if (callU32(0x02b678a8u, buf + 0x0cu, buf + 0x18u, buf + 0x24u, buf + 0x30u, 0u,
                readGuestF32(0x10006b08u)) == 0u) {
        writeF32(buf + 0x24u, x);
        writeF32(buf + 0x28u, y - offset);
        writeF32(buf + 0x2cu, z);
    }

    callVoid(0x03c6ff74u, mtx, buf + 0x3cu);
    callVoid(0x03c6fdb4u, buf + 0x3cu, buf + 0x24u, outPos);
    callVoid(0x03c6fe08u, buf + 0x3cu, buf + 0x30u, outNormal);
}

void initGlobalDamageConfig_0232b610() {
    const u32 val67a0 = readGuestU32(0x100867a0u);
    const u32 val6804 = readGuestU32(0x10086804u);
    const u32 val6830 = readGuestU32(0x10086830u);

    writeGuestU32(0x104b9598u, readGuestU32(0x100868d0u));
    writeGuestU32(0x104b9588u, 0u);
    writeGuestU32(0x104b958cu, readGuestU32(0x100868d4u));
    writeGuestU32(0x104b9594u, readGuestU32(0x100868ccu));
    writeGuestU32(0x104b959cu, 0x008004efu);
    writeGuestU32(0x104b9590u, readGuestU32(0x100868d8u));

    static constexpr std::array<u32, 3> kAddrs6830 = {
        0x104b95a4u,
        0x104b95b4u,
        0x104b95c4u,
    };
    static constexpr std::array<u32, 12> kAddrs67a0 = {
        0x104b95a8u, 0x104b95acu, 0x104b95b0u, 0x104b95b8u, 0x104b95bcu, 0x104b95c0u,
        0x104b95ccu, 0x104b95d0u, 0x104b95d4u, 0x104b95dcu, 0x104b95e0u, 0x104b95e4u,
    };
    static constexpr std::array<u32, 3> kAddrs6804 = {
        0x104b95c8u,
        0x104b95d8u,
        0x104b95e8u,
    };

    fillGuestU32(kAddrs6830, val6830);
    fillGuestU32(kAddrs67a0, val67a0);
    fillGuestU32(kAddrs6804, val6804);

    const u64 pairVal = callU64(0x0201762cu);
    writeGuestU32(0x104b9578u, static_cast<u32>(pairVal >> 32));
    writeGuestU32(0x104b957cu, static_cast<u32>(pairVal & 0xffffffffu));
    writeGuestU32(0x104b9584u, 0u);
    writeGuestU32(0x104b9580u, 0u);
    writeGuestU8(0x104b95a1u, 0xfeu);
    writeGuestU8(0x104b95a0u, 0u);
}

void initAIWaitStateAndEmit_0267e450(u8* self) {
    callVoid(0x0267e3d4u, self);
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x6cu)));
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x70u)));
    callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x74u)));
    writeU32(readPtr(self + 0xa0u), 0u);

    const f32 waitTime = ppcS32BiasToF32(readU32(readPtr(self + 0x98u)), 0x10108310u);
    writeF32(self + 0xf0u, waitTime);
    writeF32(self + 0xf4u, waitTime);
    writeU32(self + 0xf8u, readGuestU32(0x1010830cu));

    botw::GuestLocal<std::array<u8, 0x684>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf, 0x20u, 0x34u, 0x02681ddcu);
    writeU32(buf + 0x680u, 0u);
    callVoid(readU32(readPtr(self + 0x0cu) + 0x164u), self, buf);
    callVoid(0x037b8284u, self, guestPtr(0x10108318u), buf);
    callVoid(0x0420cd64u, buf, 0x20u, 0x34u, 0x02681e78u, 0u, 0u);
}

void incrementAndClampActorTimer_02019140(u8* self) {
    writeU32(self + 0xc30u, readU32(self + 0xc30u) + 1u);

    botw::GuestLocal<std::array<u8, 0x2c>> strBuf;
    u8* buf = strBuf.ptr()->data();

    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, 0x20u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x04u, 0x10003e04u);

    if (callU32(readU32(readPtr(self + 0xe8u) + 0x52cu), self, buf) != 0u) {
        callVoid(readU32(readPtr(buf + 0x04u) + 0x1cu), buf);
        const u32 maxCount = callU32(0x0310da28u, readGuestPtr(0x1046ca84u), readPtr(buf + 0x00u));
        f32 curF = ppcS32BiasToF32(readU32(self + 0xc30u), 0x10004120u);
        const f32 maxF = ppcS32BiasToF32(maxCount, 0x10004120u);
        if (maxF < curF) {
            curF = maxF;
        }
        writeU32(self + 0xc30u, static_cast<u32>(static_cast<s32>(curF)));
    }
}

void registerSequenceParams_022ad330(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();

    writeSafeString(key, 0x1007292cu);
    callVoid(0x030e9b44u, self, self + 0x10u, key);
    writeSafeString(key, 0x10072938u);
    callVoid(0x030e9b44u, self, self + 0x14u, key);
    writeSafeString(key, 0x1007291cu);
    callVoid(0x030e9b44u, self, self + 0x18u, key);
    writeSafeString(key, 0x1007294cu);
    callVoid(0x030e9b44u, self, self + 0x1cu, key);
    writeSafeString(key, 0x10072958u);
    callVoid(0x030e9be0u, self, self + 0x20u, key);
    writeSafeString(key, 0x1007296cu);
    callVoid(0x030e9d18u, self, self + 0x24u, key);
    writeSafeString(key, 0x10072924u);
    callVoid(0x030e9aa8u, self, self + 0x28u, key);
}

void startWaitTimerAndEmitPos_02519838(u8* self) {
    callVoid(0x0294f720u, readPtr(self), 4u, self + 0x68u);

    const f32 waitTime = ppcS32BiasToF32(readU32(readPtr(self + 0x38u)), 0x100d55d8u);
    writeF32(self + 0x8cu, waitTime);
    writeF32(self + 0x90u, waitTime);
    writeU32(self + 0x94u, readGuestU32(0x100d54bcu));

    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* posSrc = readPtr(self + 0x58u);
    writeU32(buf + 0x08u, readU32(posSrc + 0x00u));
    writeU32(buf + 0x0cu, readU32(posSrc + 0x04u));
    writeU32(buf + 0x10u, readU32(posSrc + 0x08u));

    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x0251a3c4u);
    writeU32(buf + 0x694u, 0u);
    writeSafeString(buf + 0x00u, 0x100d5624u);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100d561cu), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x0251a460u, 0u, 0u);
}

void setupActorHoldAnimations_02551418(u8* self) {
    u8* actor = readPtr(self);
    if (readPtr(actor + 0x43cu) != nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, 0x100dd384u);
    callVoid(0x0339bd18u, actor, buf + 0x00u);
    writeSafeString(buf + 0x00u, 0x100dd378u);
    callVoid(0x0339bd18u, actor, buf + 0x00u);

    if (callU32(0x0339aaa8u, actor) == 0u) {
        u8* nameStr = callPtr(readU32(readPtr(self + 0x0cu) + 0x124u), self);
        callVoid(0x0339bd18u, actor, nameStr);
        writeSafeString(buf + 0x10u, 0x100dd380u);
        callVoid(0x0339bd38u, actor, buf + 0x10u);
    } else {
        writeSafeString(buf + 0x08u, 0x100dd380u);
        callVoid(0x0339bd18u, actor, buf + 0x08u);
        u8* nameStr = callPtr(readU32(readPtr(self + 0x0cu) + 0x124u), self);
        callVoid(0x0339bd38u, actor, nameStr);
    }
}

void copyActorMotionState_020145c0(u8* self, u8* src) {
    u32 dstFlags = readU32(src + 0x1804u);
    if (((readU32(self + 0x1804u) >> 28) & 1u) == 0u) {
        dstFlags &= 0xefffffffu;
    } else {
        dstFlags |= 0x10000000u;
    }
    writeU32(self + 0x1804u, dstFlags & 0xbf7fffffu);

    writeU32(self + 0x16e0u, readU32(src + 0x16e0u));
    writeU32(self + 0x16e4u, readU32(src + 0x16e4u));
    writeU32(self + 0x16e8u, readU32(src + 0x16e8u));
    callVoid(0x03c6fe5cu, src + 0x16f8u, self + 0x16f8u);
    callVoid(0x03c6fe5cu, src + 0x1728u, self + 0x1728u);
    writeU32(self + 0x16ecu, readU32(src + 0x16ecu));
    writeU32(self + 0x16f0u, readU32(src + 0x16f0u));
    writeU32(self + 0x16f4u, readU32(src + 0x16f4u));

    callVoid(0x02012674u, self);
    callVoid(0x02010a48u, self);
    callVoid(readU32(readPtr(self + 0xe8u) + 0x2acu), self, src + 0x1f8u, 1u, 1u);
    callVoid(0x037b4ddcu, self);
    callVoid(0x02b1ddb0u, self + 0xe8cu, src + 0xe8cu);

    u8* sub = callPtr(0x037966a8u, self);
    if (sub != nullptr) {
        callVoid(0x0344b964u, sub, src + 0x1f8u);
    }
    callVoid(0x037123a4u, readPtr(self + 0x394u), readPtr(src + 0x394u));
}

u32 startPatrolAction_027f3e20(u8* self) {
    return emitPatrolAction(self, 0x10138e60u, 0x10138e68u, false);
}

u32 dispatchAttackToActor_0295a810(u8* actor, u8* bodyNameStr, u8* groupNameStr, u8* paramA,
                                   u8* paramB) {
    if (*readPtr(bodyNameStr) == readGuestU8(0x10263a00u)) {
        return 0u;
    }

    u8* tag = callPtr(0x02c1961cu);
    callVoid(readU32(readPtr(tag + 0x04u) + 0x1cu), tag);
    u8* tagName = readPtr(tag);
    callVoid(readU32(readPtr(bodyNameStr + 0x04u) + 0x1cu), bodyNameStr);
    u8* atkCtrl = callPtr(0x037a7f44u, actor, tagName, readPtr(bodyNameStr));
    if (atkCtrl == nullptr) {
        tag = callPtr(0x02c19614u);
        callVoid(readU32(readPtr(tag + 0x04u) + 0x1cu), tag);
        tagName = readPtr(tag);
        callVoid(readU32(readPtr(bodyNameStr + 0x04u) + 0x1cu), bodyNameStr);
        atkCtrl = callPtr(0x037a7f44u, actor, tagName, readPtr(bodyNameStr));
        if (atkCtrl == nullptr) {
            return 0u;
        }
    }

    return callU32(0x0295a3e4u, actor, atkCtrl, groupNameStr, paramA, paramB);
}

void emitTargetNameAndPosAction_02989548(u8* self) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x0298a41cu);
    writeU32(buf + 0x694u, 0u);
    writeSafeString(buf + 0x00u, 0x10174aacu);
    callVoid(0x030ec7dcu, buf + 0x14u, readPtr(self + 0x2cu), buf + 0x00u, 0xffffffffu);

    callVoid(0x02988ed0u, self, buf + 0x08u);
    writeSafeString(buf + 0x00u, 0x10174abcu);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    const u32 duration = readU32(readPtr(self + 0x28u));
    writeU32(self + 0x3cu, readGuestU32(0x10174a84u));
    writeU32(self + 0x38u, duration);
    writeU32(self + 0x34u, duration);

    u8* timerObj = readPtr(self + 0x48u);
    if (timerObj != nullptr) {
        writeU32(timerObj + 0x08u, 1u);
    }

    callVoid(0x037b8284u, self, guestPtr(0x10174ab4u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x0298a4b8u, 0u, 0u);
}

void finishActorGoalAndEmit_027fa068(u8* self) {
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
    writeU32(buf + 0x04u, 0x10139458u);
    callVoid(readU32(readPtr(actor + 0x08u) + 0x1cu), actor + 0x04u);
    callVoid(0x030b0e10u, buf, guestPtr(0x10139548u), readPtr(actor + 0x04u));

    callVoid(0x030ea2e0u, self);
    callVoid(0x037b8284u, self, guestPtr(0x10139538u), nullptr);
}

void emitActorOffsetPosAndTarget_02888410(u8* self) {
    callVoid(0x0288815cu, self);

    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x08u, readGuestU32(0x1014dec4u));
    writeU32(buf + 0x0cu, readGuestU32(0x1014dec4u));
    writeU32(buf + 0x10u, readGuestU32(0x1014defcu));
    callVoid(0x03c6fdb4u, readPtr(self) + 0x1f8u, buf + 0x08u, buf + 0x14u);

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x028887ccu);
    writeU32(buf + 0x6a0u, 0u);
    writeSafeString(buf + 0x00u, 0x1014df0cu);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x14u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x1014df00u);
    u8* targetActor = callPtr(0x037b4dd0u);
    callVoid(0x030ec8d0u, buf + 0x20u, targetActor, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1014df18u), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x02888868u, 0u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x024c6b30, &uking::emitActorActionIfUnset_024c6b30);
BOTW_EXPORT(0x02555d4c, &uking::isPlayerInRangeWhenActive_02555d4c);
BOTW_EXPORT(0x02627e1c, &uking::emitTimedSfx_02627e1c);
BOTW_EXPORT(0x027f4084, &uking::startPatrolActionWithSpeed_027f4084);
BOTW_EXPORT(0x02ae923c, &uking::initEquipArrowState_02ae923c);
BOTW_EXPORT(0x024422b8, &uking::registerAIParams_024422b8);
BOTW_EXPORT(0x0248f988, &uking::handleActorSignalMessage_0248f988);
BOTW_EXPORT(0x027cafb0, &uking::playIndexedSound_027cafb0);
BOTW_EXPORT(0x0216a684, &uking::isLinkedActorWithinRange_0216a684);
BOTW_EXPORT(0x02892a64, &uking::handleSeqNextMessage_02892a64);
BOTW_EXPORT(0x0203fb84, &uking::raycastActorFloor_0203fb84);
BOTW_EXPORT(0x0269b028, &uking::triggerAudioParamAndSound_0269b028);
BOTW_EXPORT(0x0203c398, &uking::raycastAndTransformHit_0203c398);
BOTW_EXPORT(0x020e3ad0, &uking::emitTargetedAttack_020e3ad0);
BOTW_EXPORT(0x024878b0, &uking::registerDualBoneNodes_024878b0);
BOTW_EXPORT(0x0251c898, &uking::emitActorEffectWithRandomScale_0251c898);
BOTW_EXPORT(0x0253564c, &uking::updateRandomTimerAndClearFlags_0253564c);
BOTW_EXPORT(0x026737b8, &uking::tryFindAttackTargetOrFallback_026737b8);
BOTW_EXPORT(0x028e8648, &uking::emitTargetPosOrClearAction_028e8648);
BOTW_EXPORT(0x02034824, &uking::probeVerticalSurfaceHit_02034824);
BOTW_EXPORT(0x0232b610, &uking::initGlobalDamageConfig_0232b610);
BOTW_EXPORT(0x0267e450, &uking::initAIWaitStateAndEmit_0267e450);
BOTW_EXPORT(0x02019140, &uking::incrementAndClampActorTimer_02019140);
BOTW_EXPORT(0x022ad330, &uking::registerSequenceParams_022ad330);
BOTW_EXPORT(0x02519838, &uking::startWaitTimerAndEmitPos_02519838);
BOTW_EXPORT(0x02551418, &uking::setupActorHoldAnimations_02551418);
BOTW_EXPORT(0x020145c0, &uking::copyActorMotionState_020145c0);
BOTW_EXPORT(0x027f3e20, &uking::startPatrolAction_027f3e20);
BOTW_EXPORT(0x0295a810, &uking::dispatchAttackToActor_0295a810);
BOTW_EXPORT(0x02989548, &uking::emitTargetNameAndPosAction_02989548);
BOTW_EXPORT(0x027fa068, &uking::finishActorGoalAndEmit_027fa068);
BOTW_EXPORT(0x02888410, &uking::emitActorOffsetPosAndTarget_02888410);
