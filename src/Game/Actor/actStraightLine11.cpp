#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u16 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

constexpr u32 kSafeStringVtable = 0x10263910u;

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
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

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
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

[[maybe_unused]] inline u32 pickRandomInRange(u32 minVal, u32 maxVal) {
    if (minVal == maxVal) {
        return minVal;
    }
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline u32 pickRandomInRangeUnchecked(u32 minVal, u32 maxVal) {
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 range = maxVal - minVal;
    return static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(range)) >> 32) + minVal;
}

[[maybe_unused]] inline void ensureRttiInit(u32 guardAddr, u32 slotAddr, u32 rttiNameAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiNameAddr);
    }
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, u32 guardAddr, u32 slotAddr,
                                            u32 rttiNameAddr) {
    ensureRttiInit(guardAddr, slotAddr, rttiNameAddr);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, guestPtr(slotAddr)) != 0u;
}

[[maybe_unused]] inline void resolveActorLink(u8* linkOut, const u8* linkRef, u32 rttiNameAddr,
                                              u8** outHandle) {
    *(linkOut + 0x00u) = 0u;
    writeU32(linkOut + 0x04u, 0u);
    *(linkOut + 0x08u) = 0u;

    const u32 linkIdx = readU32(linkRef + 0x04u);
    if (linkIdx == 0xffffffffu) {
        callVoid(0x031f9dc0u, linkOut, nullptr);
        *outHandle = nullptr;
        return;
    }

    u8* handle = callPtr(0x0378d87cu, readPtr(linkRef));
    u8* target = callPtr(0x0378d8dcu, readPtr(linkRef), linkIdx, *(linkRef + 0x08u));
    if (target != nullptr) {
        if (!checkActorRtti(target, 0x10485cd8u, 0x10485cdcu, rttiNameAddr)) {
            target = nullptr;
        }
        callVoid(0x031f9dc0u, linkOut, target);
    }
    *outHandle = handle;
}

[[maybe_unused]] inline void emitGuardianBeamActionLog(u8* self, u32 stateKeyAddr,
                                                       u32 paramKeyAddr) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x027f94bcu);
    writeU32(buf + 0x690u, 0u);
    writeSafeString(buf + 0x08u, paramKeyAddr);
    callVoid(0x030ec7dcu, buf + 0x10u, self + 0x74u, buf + 0x08u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(stateKeyAddr), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
}

[[maybe_unused]] inline u32 tryEnterGuardianBeamAction(u8* self, u32 stateKeyAddr,
                                                       u32 paramKeyAddr) {
    if (*readPtr(self + 0x4cu) == 0u) {
        return callU32(0x027f1624u, self);
    }

    botw::GuestLocal<std::array<u8, 0x10>> keyBuf;
    u8* keys = keyBuf.ptr()->data();

    bool shouldEnter = true;
    writeSafeString(keys + 0x00u, stateKeyAddr);
    if (callU32(0x037b82e8u, self, keys + 0x00u) != 0u) {
        writeSafeString(keys + 0x08u, stateKeyAddr);
        if (callU32(0x037b82e8u, self, keys + 0x08u) != 0u) {
            u8* sub = callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
            if (callU32(readU32(readPtr(sub + 0x0cu) + 0x2cu), sub) == 0u &&
                callU32(readU32(readPtr(sub + 0x0cu) + 0x24u), sub) == 0u) {
                shouldEnter = false;
            }
        } else {
            shouldEnter = false;
        }
    }

    if (!shouldEnter) {
        return 0u;
    }

    callVoid(0x027f0e6cu, self, 1u, 1u, 0u);
    const u32 valA = readGuestU32(0x10138dc8u);
    const u32 valB = readGuestU32(0x10138d78u);
    writeU32(self + 0x258u, valA);
    writeU32(self + 0x25cu, valB);
    writeU32(self + 0x254u, valA);

    u8* actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x8000u);
    emitGuardianBeamActionLog(self, stateKeyAddr, paramKeyAddr);
    return 1u;
}

} // namespace

namespace uking {

void emitTargetLinkPosParams_02600fe8(u8* self) {
    const u32 chosen = pickRandomInRange(readU32(self + 0x58u), readU32(self + 0x5cu));
    writeF32(self + 0x54u, ppcS32BiasToF32(chosen, 0x100f4738u));

    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x2cu, 0x20u, 0x34u, 0x02602a10u);
    writeU32(buf + 0x6acu, 0u);

    writeSafeString(buf + 0x00u, 0x100f4748u);
    callVoid(0x030ec8d0u, buf + 0x2cu, readPtr(self + 0x4cu), buf + 0x00u, 0xffffffffu);

    u8* handle = nullptr;
    resolveActorLink(buf + 0x08u, readPtr(self + 0x4cu), 0x100f46b0u, &handle);
    if (handle != nullptr) {
        callVoid(0x030bb69cu, handle);
    }

    u8* posPtr = callPtr(0x030e3a9cu, buf + 0x08u);
    writeU32(buf + 0x20u, readU32(posPtr + 0x0cu));
    writeU32(buf + 0x24u, readU32(posPtr + 0x1cu));
    writeU32(buf + 0x28u, readU32(posPtr + 0x2cu));

    writeSafeString(buf + 0x00u, 0x100f4754u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x20u, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100f4740u), buf + 0x2cu);
    callVoid(0x031f9d70u, buf + 0x08u, 2u);
    callVoid(0x0420cd64u, buf + 0x2cu, 0x20u, 0x34u, 0x02602aacu, 0u, 0u);
}

void handleActorStateTransition_027d1174(u8* self) {
    u8* actor = readPtr(self);
    const u32 state = readU32(readPtr(actor + 0x390u) + 0xacu);
    if (state == 8u || state == 9u) {
        callVoid(0x027b8848u, self);

        botw::GuestLocal<std::array<u8, 0x694>> localBuf;
        u8* buf = localBuf.ptr()->data();

        callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x027d1418u);
        writeU32(buf + 0x688u, 0u);

        writeSafeString(buf + 0x00u, 0x1013317cu);
        callVoid(0x030ec860u, buf + 0x08u, 1u, buf + 0x00u, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x1013316cu), buf + 0x08u);
        *(self + 0x1a4u) = 1u;
        callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x027d14b4u, 0u, 0u);
        return;
    }

    u8* info = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);
    if (info != nullptr && (readU16(info + 0x18u) & 1u) != 0u) {
        callVoid(0x027b8848u, self);
        const u32 keyAddr = (*readPtr(self + 0x1a0u) == 0u) ? 0x10133174u : 0x101331a4u;
        callVoid(0x037b8284u, self, guestPtr(keyAddr), nullptr);
        return;
    }

    if (*(self + 0x1a4u) == 0u) {
        callVoid(0x027be138u, self);
        return;
    }

    callVoid(0x027b8848u, self);

    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0379864cu, readPtr(self), buf + 0x08u);
    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x027d1418u);
    writeU32(buf + 0x694u, 0u);

    writeSafeString(buf + 0x00u, 0x10133188u);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10133194u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x027d14b4u, 0u, 0u);
}

void startActorTargetChase_02790ce8(u8* self, u8* targetPos) {
    callVoid(0x0339c020u, readPtr(self), 0u);

    const u32 valA = readGuestU32(0x1012d7c8u);
    const u32 valB = readGuestU32(0x1012d7ccu);
    writeU32(self + 0x70u, valA);
    writeU32(self + 0x74u, valB);
    writeU32(self + 0x6cu, valA);

    botw::GuestLocal<std::array<u8, 0x69c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x10u, 0x1012d7d0u);
    callVoid(0x0370ee34u, readPtr(readPtr(self) + 0x394u), 0x3bu, buf + 0x10u, 0u);

    callVoid(0x0420cbd8u, buf + 0x18u, 0x20u, 0x34u, 0x02793878u);
    writeU32(buf + 0x698u, 0u);

    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, 0x104868f4u, 0x104868f8u, 0x1012d784u) ||
        ((readU32(actor + 0xb34u) >> 0x1b) & 1u) == 0u) {
        writeSafeString(buf + 0x08u, 0x1012d7e4u);
        callVoid(0x030ec7dcu, buf + 0x18u, targetPos, buf + 0x08u, 0xffffffffu);

        writeSafeString(buf + 0x08u, 0x1012d7f0u);
        callVoid(0x030ec7dcu, buf + 0x18u, readPtr(self + 0x40u), buf + 0x08u, 0xffffffffu);

        callVoid(0x037b8284u, self, guestPtr(0x1012d7dcu), buf + 0x18u);
        callVoid(0x0420cd64u, buf + 0x18u, 0x20u, 0x34u, 0x02793914u, 0u, 0u);
        return;
    }

    if (callU32(0x02790b68u, self) == 0u) {
        writeSafeString(buf + 0x00u, 0x1012d7e4u);
        callVoid(0x030ec7dcu, buf + 0x18u, targetPos, buf + 0x00u, 0xffffffffu);

        writeSafeString(buf + 0x00u, 0x1012d7f0u);
        callVoid(0x030ec7dcu, buf + 0x18u, readPtr(self + 0x40u), buf + 0x00u, 0xffffffffu);

        callVoid(0x037b8284u, self, guestPtr(0x1012d7fcu), buf + 0x18u);
        callVoid(0x0420cd64u, buf + 0x18u, 0x20u, 0x34u, 0x02793914u, 0u, 0u);
        return;
    }

    writeU32(actor + 0xb34u, readU32(actor + 0xb34u) | 0x10000000u);
    callVoid(0x037b8284u, self, guestPtr(0x1012d7d4u), nullptr);
    callVoid(0x0420cd64u, buf + 0x18u, 0x20u, 0x34u, 0x02793914u, 0u, 0u);
}

void enterTargetAction_024fa504(u8* self) {
    u8* actor = readPtr(self);
    callVoid(readU32(readPtr(actor + 0xe8u) + 0x2ecu), actor, 4u,
             static_cast<f64>(readGuestF32(0x100cff60u)));

    actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x02000000u);

    actor = readPtr(self);
    writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xfeffffffu);
    writeU32(self + 0x90u, readGuestU32(0x100cff78u));

    botw::GuestLocal<std::array<u8, 0x69c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* handle = nullptr;
    resolveActorLink(buf + 0x00u, self + 0x4cu, 0x100cff30u, &handle);
    if (handle != nullptr) {
        callVoid(0x030bb69cu, handle);
    }

    u8* targetPos = callPtr(0x030e3a9cu, buf + 0x00u);
    callVoid(0x0294e1d0u, readPtr(self), self + 0x4cu, targetPos, 0u);
    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x024fad04u);
    writeU32(buf + 0x694u, 0u);

    writeSafeString(buf + 0x0cu, 0x100cff7cu);
    callVoid(0x030ec7dcu, buf + 0x14u, self + 0x6cu, buf + 0x0cu, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100cff88u), buf + 0x14u);

    *(self + 0x44u) = 0u;
    callVoid(0x0378da14u, self + 0x28u);
    callVoid(readU32(readPtr(self + 0x48u) + 0x1cu), self + 0x28u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x024fada0u, 0u, 0u);
    callVoid(0x031f9d70u, buf + 0x00u, 2u);
}

void spawnActorFromNode_026850e8(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x108>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x3cu, 0u);
    writeU32(buf + 0x104u, 0x10108f00u);
    callVoid(0x031f9818u, buf + 0x40u);

    copyActorPos(buf + 0x30u, actor);
    writeSafeString(buf + 0x28u, 0x10108f28u);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x30u, buf + 0x28u, 0x0cu, 4u);

    u8* subA = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* arrA = readPtr(subA + 0x244u);
    if (8u < readU32(subA + 0x240u)) {
        arrA += 0x20u;
    }
    writeU32(buf + 0x24u, readU32(readPtr(arrA) + 0x2cu));
    writeSafeString(buf + 0x00u, 0x10108f2cu);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x24u, buf + 0x00u, 4u, 0u);

    writeSafeString(buf + 0x00u, 0x10108f38u);
    writeU32(buf + 0x1cu, readGuestU32(0x10108f18u));
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x1cu, buf + 0x00u, 4u, 2u);

    u8* subB = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* arrB = readPtr(subB + 0x244u);
    if (8u < readU32(subB + 0x240u)) {
        arrB += 0x20u;
    }
    writeU32(buf + 0x20u, readU32(readPtr(arrB) + 0x5cu));
    writeSafeString(buf + 0x00u, 0x10108f20u);
    callVoid(0x031f9870u, buf + 0x40u, buf + 0x20u, buf + 0x00u, 4u, 2u);

    callVoid(0x037b55a4u, buf + 0x3cu, static_cast<f64>(readGuestF32(0x10108f1cu)));

    writeSafeString(buf + 0x08u, 0x10263a00u);
    u8* subC = readPtr(readPtr(readPtr(self) + 0x39cu) + 0x78u);
    if (subC != nullptr) {
        u8* arrC = readPtr(subC + 0x244u);
        if (0x41u < readU32(subC + 0x240u)) {
            arrC += 0x41u * 4u;
        }
        if (readPtr(arrC) != nullptr) {
            callVoid(0x030b0cb8u, buf + 0x08u, readPtr(arrC) + 0x64u);
        }
    }

    callVoid(readU32(readPtr(buf + 0x0cu) + 0x1cu), buf + 0x08u);
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), readPtr(buf + 0x08u),
             readPtr(readGuestPtr(0x10463f6cu) + 0x10u), self + 0x54u, buf + 0x3cu, 0u, 1u);
}

void updateDistanceFlagAction_026317cc(u8* self, u32 modeFlag) {
    if (callU32(0x02488020u, self) == 0u) {
        callVoid(0x02631724u, self);
        return;
    }

    if (*(self + 0x38u) == 0u) {
        u8* actor = readPtr(self);
        u8* targetPos = readPtr(self + 0x28u);
        const f32 dz = readF32(actor + 0x224u) - readF32(targetPos + 0x08u);
        const f32 dx = readF32(actor + 0x204u) - readF32(targetPos + 0x00u);
        const f32 rad = readF32(readPtr(self + 0x20u));
        const f32 radSq = rad * rad;
        const f32 distSq = std::fmaf(dx, dx, dz * dz);

        bool triggered = (radSq <= distSq);
        if (!triggered && (radSq * readGuestF32(0x100fbb24u)) <= distSq) {
            const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
            if (static_cast<u32>((static_cast<u64>(randVal) * 100ull) >> 32) < 50u) {
                triggered = true;
            }
        }

        if (triggered) {
            *(self + 0x38u) = 1u;

            botw::GuestLocal<std::array<u8, 0x690>> localBuf;
            u8* buf = localBuf.ptr()->data();

            callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x026323a4u);
            writeU32(buf + 0x688u, 0u);
            writeSafeString(buf + 0x00u, 0x100fbb38u);
            callVoid(0x030ec7dcu, buf + 0x08u, targetPos, buf + 0x00u, 0xffffffffu);
            callVoid(0x037b8284u, self, guestPtr(0x100fbb28u), buf + 0x08u);
            callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x02632440u, 0u, 0u);
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 0x690>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x026323a4u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100fbb38u);
    callVoid(0x030ec7dcu, buf + 0x08u, readPtr(self + 0x28u), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100fbb44u);
    callVoid(0x030ec860u, buf + 0x08u, modeFlag, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100fbb50u);
    callVoid(0x030ec860u, buf + 0x08u, static_cast<u32>(*(self + 0x38u)), buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100fbb5cu), buf + 0x08u);
    *(self + 0x38u) = 0u;
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x02632440u, 0u, 0u);
}

u32 createNamedBalloonActor_02101040(u8* self) {
    writePtr(self + 0xa4u, nullptr);
    if (*readPtr(self + 0x98u) == readGuestU8(0x10263a00u)) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0xe8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x1cu, 0u);
    writeU32(buf + 0xe4u, 0x10021250u);
    callVoid(0x031f9818u, buf + 0x20u);

    copyActorPos(buf + 0x10u, readPtr(self));
    writeSafeString(buf + 0x00u, 0x10021274u);
    callVoid(0x031f9870u, buf + 0x20u, buf + 0x10u, buf + 0x00u, 0x0cu, 4u);

    writeU32(buf + 0x04u, readU32(readPtr(self + 0x94u)));
    writeU32(buf + 0x08u, readGuestU32(0x10021270u));
    writeU32(buf + 0x00u, readGuestU32(0x10021270u));
    writeSafeString(buf + 0x10u, 0x10021277u);
    callVoid(0x031f9870u, buf + 0x20u, buf + 0x00u, buf + 0x10u, 0x0cu, 4u);

    callVoid(readU32(readPtr(self + 0x9cu) + 0x1cu), self + 0x98u);

    u8* created = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(self + 0x98u),
                          readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x1cu, 1u, 0u);
    if (created == nullptr) {
        return 0u;
    }

    if (!checkActorRtti(created, 0x10486b10u, 0x10486b0cu, 0x10021260u)) {
        writePtr(self + 0xa4u, nullptr);
        callVoid(0x0378a374u, created, 0u);
        return 0u;
    }

    writePtr(self + 0xa4u, created);
    callVoid(0x0378dce8u, self + 0xa8u, created, 0u);
    return 1u;
}

void setupLinkedActorAim_026f55ac(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* handle = nullptr;
    resolveActorLink(buf + 0x00u, readPtr(self + 0x40u), 0x10119410u, &handle);
    if (handle != nullptr) {
        callVoid(0x030bb69cu, handle);
    }

    writeU32(buf + 0x20u, 0x08000001u);
    u8* linkActor = callPtr(0x030e0414u, buf + 0x00u);
    callVoid(0x030e9a28u, self, linkActor, buf + 0x20u, readPtr(self));

    u8* posPtr = callPtr(0x030e3a9cu, buf + 0x00u);
    writeU32(buf + 0x14u, readU32(posPtr + 0x0cu));
    writeU32(buf + 0x18u, readU32(posPtr + 0x1cu));
    writeU32(buf + 0x1cu, readU32(posPtr + 0x2cu));

    writeF32(self + 0x74u, callF32(0x02950a18u, readPtr(self)));
    writeF32(self + 0x78u, callF32(0x02950a5cu, readPtr(self)));

    callVoid(0x0420cbd8u, buf + 0x24u, 0x20u, 0x34u, 0x026f5ef0u);
    writeU32(buf + 0x6a4u, 0u);

    writeSafeString(buf + 0x0cu, 0x1011955cu);
    callVoid(0x030ec8d0u, buf + 0x24u, readPtr(self + 0x40u), buf + 0x0cu, 0xffffffffu);

    writeSafeString(buf + 0x0cu, 0x10119568u);
    callVoid(0x030ec7dcu, buf + 0x24u, buf + 0x14u, buf + 0x0cu, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10119574u), buf + 0x24u);
    callVoid(0x0420cd64u, buf + 0x24u, 0x20u, 0x34u, 0x026f5f8cu, 0u, 0u);
    callVoid(0x031f9d70u, buf + 0x00u, 2u);
}

void spawnAndAttachActor_02776b94(u8* self) {
    u8* owner = readPtr(self);

    botw::GuestLocal<std::array<u8, 0x120>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0378dca0u, buf + 0x08u);
    callVoid(0x0378dce8u, buf + 0x08u, owner, 0u);

    writeU32(buf + 0x50u, 0u);
    writeU32(buf + 0x118u, 0x1012a6d8u);
    callVoid(0x031f9818u, buf + 0x54u);

    copyActorPos(buf + 0x14u, readPtr(self));
    writeSafeString(buf + 0x00u, 0x1012a964u);
    callVoid(0x031f9870u, buf + 0x54u, buf + 0x14u, buf + 0x00u, 0x0cu, 4u);

    callVoid(0x037b55fcu, buf + 0x50u, readPtr(self));
    callVoid(readU32(readGuestPtr(0x104e3de0u) + 0x1cu), guestPtr(0x104e3ddcu));

    u8* spawned = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readGuestPtr(0x104e3ddcu),
                          readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x50u, 1u, 0u);
    if (checkActorRtti(spawned, 0x104867bcu, 0x104867b8u, 0x1012a718u) && spawned != nullptr) {
        u8* sub = readPtr(spawned + 0xa8cu);
        if (sub != nullptr) {
            callVoid(0x0378dce8u, sub, readPtr(self), 0u);
            callVoid(readU32(readPtr(sub + 0x14u) + 0x54u), sub, sub);
            writeU16(sub + 0x1eu, 0xffffu);
            writeU32(sub + 0x18u, 0x1012a95cu);
            writeU16(sub + 0x1cu, 0xffffu);

            const u8* rotSrc = readPtr(self + 0x58u);
            callVoid(0x03c7006cu, buf + 0x20u, static_cast<f64>(readF32(rotSrc + 0x00u)),
                     static_cast<f64>(readF32(rotSrc + 0x04u)),
                     static_cast<f64>(readF32(rotSrc + 0x08u)));
            callVoid(0x03c6fe5cu, buf + 0x20u, sub + 0x3cu);
        }
        writeU32(spawned + 0x364u, readU32(spawned + 0x364u) | 0x2000u);
        callVoid(0x0378b094u, spawned, owner, 0u);
        callVoid(0x0378dce8u, self + 0x214u, spawned, 0u);
    }

    callVoid(0x0378da14u, buf + 0x08u);
}

void emitLinkedActorCountParam_027a1704(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* actor = readPtr(self);
    u8* info = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);

    u8* handle = nullptr;
    resolveActorLink(buf + 0x00u, info + 0x08u, 0x1012ef6cu, &handle);
    if (handle != nullptr) {
        callVoid(0x030bb69cu, handle);
    }

    callVoid(0x027a1540u, self, self + 0xecu, 1u, 0u);
    callVoid(0x0420cbd8u, buf + 0x24u, 0x20u, 0x34u, 0x027a42ccu);
    writeU32(buf + 0x6a4u, 0u);

    const u32 count = callU32(0x030e7b28u, buf + 0x00u);
    writeSafeString(buf + 0x10u, 0x1012f008u);
    callVoid(0x030ec75cu, buf + 0x24u, buf + 0x10u, 0xffffffffu,
             static_cast<f64>(ppcS32BiasToF32(count, 0x1012f000u)));

    callVoid(0x037b8284u, self, guestPtr(0x1012f014u), buf + 0x24u);
    callVoid(0x0420cd64u, buf + 0x24u, 0x20u, 0x34u, 0x027a4368u, 0u, 0u);
    callVoid(0x031f9d70u, buf + 0x00u, 2u);
}

void enterPatrolOrReturn_026acce0(u8* self) {
    *(self + 0x2c4u) = 0u;
    const u32 chosen = pickRandomInRange(readU32(self + 0x2ccu), readU32(self + 0x2d0u));
    writeF32(self + 0x2c8u, ppcS32BiasToF32(chosen, 0x1010e788u));

    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x026ae3e8u);
    writeU32(buf + 0x690u, 0u);

    const u32 mode = callU32(0x0294e318u, readPtr(self));
    writeSafeString(buf + 0x08u, 0x1010e7a0u);
    u8* targetPos = (mode == 0u) ? callPtr(0x02b62a40u) : callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x10u, targetPos, buf + 0x08u, 0xffffffffu);
    callVoid(0x0294e288u, readPtr(self));
    callVoid(0x037b8284u, self, guestPtr(0x1010e790u), buf + 0x10u);

    if (*readPtr(self + 0x2b8u) != 0u) {
        u8* sub = readPtr(readPtr(self) + 0x38cu);
        if (sub != nullptr) {
            callVoid(0x0317f700u, sub, 0u);
        }
    }

    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x026ae484u, 0u, 0u);
}

u32 spawnHeadPropActor_02660cac(u8* self, u8* mapKey) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, 0x104867bcu, 0x104867b8u, 0x10103368u)) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0xf8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x04u, readU32(actor + 0x204u));
    writeF32(buf + 0x08u, readF32(actor + 0x214u) + readGuestF32(0x101033d4u));
    writeU32(buf + 0x0cu, readU32(actor + 0x224u));
    writeSafeString(buf + 0x10u, 0x101033a0u);

    u8* nameStr = callPtr(0x02660ad8u, self);
    if (*readPtr(nameStr) == readGuestU8(0x10263a00u)) {
        return 1u;
    }

    writeU32(buf + 0x28u, 0u);
    writeU32(buf + 0xf0u, 0x10103338u);
    callVoid(0x031f9818u, buf + 0x2cu);

    writeSafeString(buf + 0x18u, 0x101033dcu);
    callVoid(0x031f9870u, buf + 0x2cu, buf + 0x04u, buf + 0x18u, 0x0cu, 4u);

    callVoid(0x037b55fcu, buf + 0x28u, readPtr(self));

    writeSafeString(buf + 0x20u, 0x101033d8u);
    *(buf + 0x00u) = 1u;
    callVoid(0x031f9870u, buf + 0x2cu, buf + 0x00u, buf + 0x20u, 1u, 3u);

    callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);

    u8* created = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(nameStr),
                          readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x28u, 0u, 0u);
    if (created == nullptr) {
        return 0u;
    }

    callVoid(0x02660c34u, self, created);
    callVoid(0x03126af4u, actor + 0xbf0u, buf + 0x10u, mapKey);
    callVoid(0x03126e5cu, actor + 0xbf0u, buf + 0x10u, created);
    return 1u;
}

u32 createGanonChemicalPillarInit_0214d0e0(u8* self) {
    if (callU32(0x0294ba8cu, self) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0xe4>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x18u, 0u);
    writeU32(buf + 0xe0u, 0x1002e04cu);
    callVoid(0x031f9818u, buf + 0x1cu);

    writeU32(buf + 0x10u, readU32(readPtr(self + 0x10u)) + readU32(readPtr(self + 0x28u)));
    writeSafeString(buf + 0x00u, 0x1002e060u);
    callVoid(0x031f9870u, buf + 0x1cu, buf + 0x10u, buf + 0x00u, 4u, 0u);

    writeU32(buf + 0x0cu, readU32(readPtr(self + 0x18u)));
    writeSafeString(buf + 0x00u, 0x1002e078u);
    callVoid(0x031f9870u, buf + 0x1cu, buf + 0x0cu, buf + 0x00u, 4u, 2u);

    callVoid(0x037b55a4u, buf + 0x18u, static_cast<f64>(readGuestF32(0x1002e05cu)));

    writeU32(buf + 0x14u, readU32(readPtr(self + 0x14u)));
    writeSafeString(buf + 0x00u, 0x1002e06cu);
    callVoid(0x031f9870u, buf + 0x1cu, buf + 0x14u, buf + 0x00u, 4u, 0u);

    callVoid(readU32(readPtr(self + 0x24u) + 0x1cu), self + 0x20u);

    u8* created = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(self + 0x20u),
                          readPtr(readGuestPtr(0x10463f6cu) + 0x10u), buf + 0x18u, 1u, 0u);
    if (!checkActorRtti(created, 0x10485cd8u, 0x10485cdcu, 0x1002e02cu)) {
        return 0u;
    }

    writeU32(created + 0x364u, readU32(created + 0x364u) | 0x2000u);
    callVoid(0x0378dce8u, self + 0x2cu, created, 0u);
    return 1u;
}

void logTargetActorAndSetLayer_02575910(u8* self, u8* targetActor) {
    if (!checkActorRtti(targetActor, 0x104867c4u, 0x104867c0u, 0x100e3860u) ||
        targetActor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x6ac>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x2cu, 0x20u, 0x34u, 0x02576f08u);
    writeU32(buf + 0x6acu, 0u);

    callVoid(readU32(readPtr(targetActor + 0x180cu) + 0x1cu), targetActor + 0x1808u);
    writeSafeString(buf + 0x14u, readU32(targetActor + 0x1808u));
    writeSafeString(buf + 0x00u, 0x100e3898u);
    callVoid(readGuestU32(0x1026392cu), buf + 0x14u);
    callVoid(0x030ec604u, buf + 0x2cu, readPtr(buf + 0x14u), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100e388cu);
    callVoid(0x030ec7dcu, buf + 0x2cu, guestPtr(0x10549dd0u), buf + 0x00u, 0xffffffffu);

    writeU32(buf + 0x08u, readU32(targetActor + 0x1830u));
    writeU32(buf + 0x0cu, readU32(targetActor + 0x1840u));
    writeU32(buf + 0x10u, readU32(targetActor + 0x1850u));
    writeSafeString(buf + 0x00u, 0x100e3880u);
    copyVec3(buf + 0x20u, buf + 0x08u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x20u, buf + 0x00u, 0xffffffffu);

    writeU32(buf + 0x1cu, 0x28u);
    callVoid(0x034878b0u, readPtr(readPtr(self) + 0xf8u), buf + 0x1cu);
    callVoid(0x037b8284u, self, guestPtr(0x100e38a4u), buf + 0x2cu);
    callVoid(0x0420cd64u, buf + 0x2cu, 0x20u, 0x34u, 0x02576fa4u, 0u, 0u);
}

void updatePlayerSearchTimer_02592850(u8* self) {
    const u32 found = callU32(0x02591f08u, self);
    u32 flags = readU32(self + 0x7cu);
    if (found == 0u) {
        flags |= 2u;
    } else {
        flags &= 0xfffffffdu;
    }
    writeU32(self + 0x7cu, flags);

    if (((flags >> 2) & 1u) != 1u) {
        writeU32(self + 0x7cu, flags | 4u);
        const u32 rawLimit = readU32(readPtr(self + 0x3cu));
        if (static_cast<s32>(rawLimit) < 1) {
            writeU32(self + 0xacu, readGuestU32(0x100e7e04u));
        } else {
            writeF32(self + 0xacu, ppcS32BiasToF32(rawLimit, 0x100e7d98u));
        }
    }

    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, 0x100e7e08u);
    if (callU32(0x037b82e8u, self, buf + 0x00u) != 1u) {
        const u32 picked = pickRandomInRangeUnchecked(readU32(readPtr(self + 0x34u)),
                                                      readU32(readPtr(self + 0x38u)));
        writeF32(self + 0x78u, ppcS32BiasToF32(picked, 0x100e7d98u));
        callVoid(0x02591ffcu, self);
    }

    copyVec3(self + 0xb0u, callPtr(0x0294e940u, readPtr(self)));

    callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x02595fb0u);
    writeU32(buf + 0x690u, 0u);

    writeSafeString(buf + 0x00u, 0x100e7e10u);
    u8* targetPos = callPtr(0x0294e940u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x10u, targetPos, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100e7e08u), buf + 0x10u);
    callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x0259604cu, 0u, 0u);
}

void emitLinkedActorPosParam_02728fac(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* handle = nullptr;
    resolveActorLink(buf + 0x00u, readPtr(self + 0x28u), 0x1011e6d8u, &handle);
    if (handle != nullptr) {
        callVoid(0x030bb69cu, handle);
    }

    u8* posPtr = callPtr(0x030e3a9cu, buf + 0x00u);
    writeU32(buf + 0x0cu, readU32(posPtr + 0x0cu));
    writeU32(buf + 0x10u, readU32(posPtr + 0x1cu));
    writeU32(buf + 0x14u, readU32(posPtr + 0x2cu));

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x02729554u);
    writeU32(buf + 0x6a0u, 0u);

    writeSafeString(buf + 0x18u, 0x1011e718u);
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x0cu, buf + 0x18u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1011e710u), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x027295f0u, 0u, 0u);
    callVoid(0x031f9d70u, buf + 0x00u, 2u);
}

void logShopActorInfo_026da940(u8* self) {
    if (*(self + 0x40u) != 0u) {
        callVoid(0x026da844u, self);
        *(self + 0x40u) = 0u;
    }

    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* nameStr = buf + 0x08u;
    writeSafeString(nameStr, 0x10263a00u);

    u8* actor = readPtr(self);
    if (checkActorRtti(actor, 0x10486328u, 0x1048632cu, 0x101151bcu) && actor != nullptr) {
        u8* label = callPtr(0x0328abe4u, actor);
        callVoid(0x030b0cb8u, nameStr, label);
        callVoid(0x0328b324u, actor, buf + 0x10u);
        callVoid(0x0328b424u, actor, buf + 0x1cu);
    }

    callVoid(0x0420cbd8u, buf + 0x28u, 0x20u, 0x34u, 0x026db6f0u);
    writeU32(buf + 0x6a8u, 0u);

    writeSafeString(buf + 0x00u, 0x1011523cu);
    callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);
    callVoid(0x030ec604u, buf + 0x28u, readPtr(nameStr), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10115230u);
    callVoid(0x030ec7dcu, buf + 0x28u, buf + 0x10u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10115248u);
    callVoid(0x030ec7dcu, buf + 0x28u, buf + 0x1cu, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10115258u), buf + 0x28u);
    callVoid(0x0420cd64u, buf + 0x28u, 0x20u, 0x34u, 0x026db78cu, 0u, 0u);
}

u32 tryEnterGuardianBeamA_027f191c(u8* self) {
    return tryEnterGuardianBeamAction(self, 0x10138dd8u, 0x10138dccu);
}

u32 tryEnterGuardianBeamB_027f1c9c(u8* self) {
    return tryEnterGuardianBeamAction(self, 0x10138decu, 0x10138df4u);
}

void logMountEmptyFallback_0275ff7c(u8* self) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, 0x10486440u, 0x104864a4u, 0x101269f0u) || actor == nullptr) {
        return;
    }

    callVoid(0x0327b0a8u, self, 2u);

    botw::GuestLocal<std::array<u8, 0x6a8>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x20u, 0x20u, 0x34u, 0x027608bcu);
    writeU32(buf + 0x6a0u, 0u);

    u8* strObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x524u), actor);
    writeSafeString(buf + 0x00u, 0x10126a8cu);
    callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
    callVoid(0x030ec604u, buf + 0x20u, readPtr(strObj), buf + 0x00u, 0u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10126a80u);
    copyVec3(buf + 0x08u, guestPtr(0x10549dd0u));
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10126a74u);
    copyVec3(buf + 0x14u, guestPtr(0x10549dd0u));
    callVoid(0x030ec7dcu, buf + 0x20u, buf + 0x14u, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x10126a98u), buf + 0x20u);
    callVoid(0x0420cd64u, buf + 0x20u, 0x20u, 0x34u, 0x02760958u, 0u, 0u);
}

void remainElectricCannonBeamHeraldEnter_023748a4(u8* self) {
    writeF32(self + 0x18u, readF32(readPtr(self + 0x10u)));

    const u64 effectRes = callU64(0x031abb78u, readPtr(self), readGuestPtr(0x10463100u));
    u8* effectObj = guestPtr(static_cast<u32>(effectRes >> 32));
    const u32 effectId = static_cast<u32>(effectRes & 0xffffffffu);
    writePtr(self + 0x1cu, effectObj);
    writeU32(self + 0x20u, effectId);

    botw::GuestLocal<std::array<u8, 0x30>> localBuf;
    u8* buf = localBuf.ptr()->data();

    copyActorPos(buf + 0x24u, readPtr(self));
    if (effectObj != nullptr && readU32(effectObj + 0x0cu) == readU32(self + 0x20u)) {
        const u32 defaultScale = readGuestU32(0x1009285cu);
        writeU32(buf + 0x00u, defaultScale);
        writeU32(buf + 0x04u, defaultScale);
        writeU32(buf + 0x08u, defaultScale);
        copyVec3(effectObj + 0x64u, buf + 0x24u);
        copyVec3(effectObj + 0x70u, buf + 0x00u);
        writeU32(effectObj + 0x138u, readU32(effectObj + 0x138u) | 4u);
    }

    *(self + 0x6cu) = *(readPtr(self + 0x14u)) ^ 1u;
    callVoid(0x023744e0u, self + 0x24u, readPtr(self));

    u8* gameDataMgr = readGuestPtr(0x1046d5b0u);
    if (gameDataMgr != nullptr) {
        writeSafeString(buf + 0x0cu, 0x10092880u);
        callVoid(0x0320fa78u, readPtr(readPtr(gameDataMgr + 0x700u)), self + 0x70u, buf + 0x0cu,
                 *(gameDataMgr + 0x704u), 1u);
    }

    if (*(self + 0x70u) == 0u) {
        writeSafeString(buf + 0x14u, 0x10092874u);
        writeSafeString(buf + 0x1cu, 0x10092864u);
        callVoid(0x02b271d4u, self + 0x74u, readPtr(self), buf + 0x14u, buf + 0x1cu);
        callVoid(0x02b27414u, self + 0x74u);
        writeF32(self + 0x18u, readF32(self + 0x18u) + readGuestF32(0x10092860u));
    }

    *(self + 0x0bu) |= 4u;
}

void updateBoneWorldTransform_02439094(u8* self) {
    writeF32(self + 0x64u, callF32(0x03c6fcf0u, readPtr(self) + 0x268u));

    if (*readPtr(self + 0x1cu) == readGuestU8(0x10263a00u)) {
        copyVec3(self + 0x34u, guestPtr(0x10549dd0u));
        copyActorPos(self + 0x28u, readPtr(self));
        return;
    }

    if (*(self + 0x68u) != 0u) {
        callVoid(0x037988acu, readPtr(self), self + 0x68u);
    }

    u8* model = readPtr(readPtr(self) + 0x330u);
    const s32 packed = static_cast<s32>(callU32(0x03985f28u, model, self + 0x1cu));
    const s32 upper = packed >> 16;
    const s32 boneIdx = static_cast<s16>(packed & 0xffff);
    if (upper == -1 || boneIdx == -1) {
        copyVec3(self + 0x34u, guestPtr(0x10549dd0u));
        copyActorPos(self + 0x28u, readPtr(self));
        callVoid(0x0379888cu, readPtr(self), self + 0x68u, 0u);
        return;
    }

    u8* modelUnitPtr = nullptr;
    if (static_cast<u32>(upper) < readU32(model + 0x1cu)) {
        modelUnitPtr = readPtr(readPtr(model + 0x24u) + static_cast<u32>(upper) * 4u);
    }

    botw::GuestLocal<std::array<u8, 0x64>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* modelObj = readPtr(modelUnitPtr);
    callVoid(readU32(readPtr(modelObj + 0x74u) + 0x74u), modelObj, buf + 0x00u, boneIdx);

    writeU32(self + 0x28u, readU32(buf + 0x0cu));
    writeU32(self + 0x2cu, readU32(buf + 0x1cu));
    writeU32(self + 0x30u, readU32(buf + 0x2cu));

    callVoid(0x03c6ff74u, readPtr(self) + 0x1f8u, buf + 0x30u);
    callVoid(0x03c6fdb4u, buf + 0x30u, self + 0x28u, self + 0x34u);
    callVoid(0x0379888cu, readPtr(self), self + 0x68u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x02600fe8, &uking::emitTargetLinkPosParams_02600fe8);
BOTW_EXPORT(0x027d1174, &uking::handleActorStateTransition_027d1174);
BOTW_EXPORT(0x02790ce8, &uking::startActorTargetChase_02790ce8);
BOTW_EXPORT(0x024fa504, &uking::enterTargetAction_024fa504);
BOTW_EXPORT(0x026850e8, &uking::spawnActorFromNode_026850e8);
BOTW_EXPORT(0x026317cc, &uking::updateDistanceFlagAction_026317cc);
BOTW_EXPORT(0x02101040, &uking::createNamedBalloonActor_02101040);
BOTW_EXPORT(0x026f55ac, &uking::setupLinkedActorAim_026f55ac);
BOTW_EXPORT(0x02776b94, &uking::spawnAndAttachActor_02776b94);
BOTW_EXPORT(0x027a1704, &uking::emitLinkedActorCountParam_027a1704);
BOTW_EXPORT(0x026acce0, &uking::enterPatrolOrReturn_026acce0);
BOTW_EXPORT(0x02660cac, &uking::spawnHeadPropActor_02660cac);
BOTW_EXPORT(0x0214d0e0, &uking::createGanonChemicalPillarInit_0214d0e0);
BOTW_EXPORT(0x02575910, &uking::logTargetActorAndSetLayer_02575910);
BOTW_EXPORT(0x02592850, &uking::updatePlayerSearchTimer_02592850);
BOTW_EXPORT(0x02728fac, &uking::emitLinkedActorPosParam_02728fac);
BOTW_EXPORT(0x026da940, &uking::logShopActorInfo_026da940);
BOTW_EXPORT(0x027f191c, &uking::tryEnterGuardianBeamA_027f191c);
BOTW_EXPORT(0x027f1c9c, &uking::tryEnterGuardianBeamB_027f1c9c);
BOTW_EXPORT(0x0275ff7c, &uking::logMountEmptyFallback_0275ff7c);
BOTW_EXPORT(0x023748a4, &uking::remainElectricCannonBeamHeraldEnter_023748a4);
BOTW_EXPORT(0x02439094, &uking::updateBoneWorldTransform_02439094);
