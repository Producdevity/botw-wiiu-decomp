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
[[maybe_unused]] inline s16 readS16(const u8* p) { return *reinterpret_cast<const be<s16>*>(p); }
[[maybe_unused]] inline f32 readF32(const u8* p) { return *reinterpret_cast<const be<f32>*>(p); }

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;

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

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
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

[[maybe_unused]] inline void lookupAngleSinCos(u32 angle, u32 biasDoubleAddr, u32 scaleFloatAddr,
                                               f32& outSin, f32& outCos) {
    const u32 entryAddr = 0x10261368u + ((angle >> 20) & 0xff0u);
    const f32 frac =
        ppcU32BiasToF32(angle & 0x00ffffffu, biasDoubleAddr) * readGuestF32(scaleFloatAddr);
    outSin = std::fmaf(readGuestF32(entryAddr + 0x04u), frac, readGuestF32(entryAddr + 0x00u));
    outCos = std::fmaf(readGuestF32(entryAddr + 0x0cu), frac, readGuestF32(entryAddr + 0x08u));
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

} // namespace

namespace uking {

void updatePriestBossFlagAndSfx_027ff938(u8* self) {
    u8* audioMgr = readPtr(readPtr(self) + 0x394u);
    u8* curNamePtr = callPtr(0x0370e458u, audioMgr, 0u, 0u);
    if (*readPtr(curNamePtr) != readGuestU8(0x10263a00u)) {
        u8* curName = callPtr(0x0370e458u, audioMgr, 0u, 0u);
        if (callU32(0x0370d760u, audioMgr, curName) != 0u) {
            writeU32(self + 0x164u, readU32(self + 0x164u) | 8u);
            botw::GuestLocal<std::array<u8, 0x08>> tagBuf;
            u8* tag = tagBuf.ptr()->data();
            writeU32(tag + 0x00u, readGuestU32(0x1013a240u));
            writeU32(tag + 0x04u, readGuestU32(0x1013a244u));
            callVoid(0x03710444u, audioMgr, 0u, static_cast<u32>(readGuestU8(0x104632dcu)),
                     static_cast<u32>(readGuestU8(0x104632ddu)), tag, 3u);
            return;
        }
    }

    if ((readU32(self + 0x164u) & 8u) != 0u) {
        writeU32(self + 0x164u, readU32(self + 0x164u) & ~8u);
        botw::GuestLocal<std::array<u8, 0x10>> localBuf;
        u8* buf = localBuf.ptr()->data();

        writeU32(buf + 0x08u, readGuestU32(0x1013a240u));
        writeU32(buf + 0x0cu, readGuestU32(0x1013a244u));
        callVoid(0x03710444u, audioMgr, 1u, static_cast<u32>(readGuestU8(0x104632dcu)),
                 static_cast<u32>(readGuestU8(0x104632ddu)), buf + 0x08u, 3u);

        writeSafeString(buf + 0x00u, 0x1013a338u);
        const f32 vol = readGuestF32(0x1013a364u);
        callVoid(0x0370dcf8u, audioMgr, buf + 0x00u, static_cast<u32>(readGuestU8(0x104632dcu)),
                 static_cast<u32>(readGuestU8(0x104632ddu)), 1u, vol, vol);
    }
}

void startTargetAttackAndHitbox_02937c04(u8* self) {
    botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* actor = readPtr(self);
    writeSafeString(buf + 0x14u, 0x1016af1cu);
    callVoid(0x02c19ac4u, actor, buf + 0x14u, actor + 0x1f8u);

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self));
    u8* entry = getActorParamEntry(readPtr(self), 8u);
    callVoid(0x02c14f90u, atkMgr, 8u, 0xcu, readU32(readPtr(self + 0x28u)), readU32(entry + 0x4cu),
             0u, 1u, 0xffffffffu, readGuestF32(0x1016af18u), 0u, readU32(readPtr(self + 0x24u)),
             0xffffffffu);

    if (*readPtr(self + 0x20u) != 0u) {
        u8* actorObj = readPtr(self);
        u8* atkTag = callPtr(0x02c1960cu);
        callVoid(readU32(readPtr(atkTag + 0x04u) + 0x1cu), atkTag);
        u8* atkCtrl = callPtr(0x037a7f44u, actorObj, readPtr(atkTag), guestPtr(0x1016af1cu));
        if (atkCtrl != nullptr) {
            const std::array<u32, 5> shapeIds = {{0x20u, 0x24u, 0x26u, 0x32u, 0x25u}};
            for (u32 i = 0u; i < shapeIds.size(); ++i) {
                writeU32(buf + i * 4u, shapeIds[i]);
                callVoid(0x034878b0u, atkCtrl, buf + i * 4u);
            }
        }
    }
}

u32 checkNavMeshPointValid_027f7ddc(u8* self, u8* pos) {
    u8* actor = readPtr(self);
    u8* target = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    if (target == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x24>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0347d69cu, readGuestPtr(0x1046fe50u), buf + 0x00u, buf + 0x0cu, pos,
             readGuestF32(0x101391acu));
    if (callU32(0x03473414u, buf + 0x00u) == 0u) {
        callVoid(0x0347339cu, buf + 0x00u, 2u);
        return 0u;
    }

    const u8 flag = *(target + 0x194u);
    u8* listener = readPtr(target + 0x2cu);
    const u32 navHandle = callU32(0x03473bc0u, buf + 0x00u);
    u32 result = 0u;
    if (listener == nullptr) {
        writeU32(buf + 0x1cu, static_cast<u32>(flag));
        const f32 dist = callF32(0x03465f94u, buf + 0x1cu, navHandle);
        result = !(static_cast<f64>(readGuestF32(0x101391b0u)) < std::fabs(static_cast<f64>(dist)))
                     ? 1u
                     : 0u;
        callVoid(0x0347339cu, buf + 0x00u, 2u);
    } else {
        writeU32(buf + 0x20u, 0u);
        result = callU32(readU32(readPtr(listener) + 0x24u), listener, target, navHandle, 0u,
                         buf + 0x20u);
        callVoid(0x0347339cu, buf + 0x00u, 2u);
    }
    return result;
}

u32 emitActorPosActionIfInactive_027f10c0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeSafeString(buf + 0x00u, 0x10138d7cu);
    if (callU32(0x037b82e8u, self, buf + 0x00u) == 0u && callU32(0x027f109cu, self) != 0u) {
        u8* sub = readPtr(self + 0x6cu);
        writeU32(self + 0x118u, readU32(sub + 0x850u));
        writeU32(self + 0x11cu, readU32(sub + 0x854u));
        writeU32(self + 0x120u, readU32(sub + 0x858u));
        *(self + 0x1c0u) = *readPtr(self + 0x50u);
        callVoid(0x027f0e6cu, self, 0u, 1u, 0u);

        callVoid(0x0420cbd8u, buf + 0x10u, 0x20u, 0x34u, 0x027f94bcu);
        writeU32(buf + 0x690u, 0u);
        writeSafeString(buf + 0x08u, 0x10138d84u);
        callVoid(0x030ec7dcu, buf + 0x10u, readPtr(self + 0x6cu) + 0x850u, buf + 0x08u,
                 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x10138d7cu), buf + 0x10u);
        callVoid(0x0420cd64u, buf + 0x10u, 0x20u, 0x34u, 0x027f9558u, 0u, 0u);
        return 1u;
    }
    return 0u;
}

void computeAttachedBoneTransforms_020ab8c8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x94>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* modelList = readPtr(self + 0x330u);
    const s32 modelIdx = static_cast<s32>(readS16(self + 0xdc4u));
    u8* modelEntry = nullptr;
    if (static_cast<u32>(modelIdx) < readU32(modelList + 0x1cu)) {
        modelEntry = readPtr(readPtr(modelList + 0x24u) + static_cast<u32>(modelIdx) * 4u);
    }
    u8* model = readPtr(modelEntry);
    callVoid(readU32(readPtr(model + 0x74u) + 0x74u), model, buf + 0x60u,
             static_cast<s32>(readS16(self + 0xdc6u)));

    u8* entryA = getActorParamEntry(self, 0x4eu);
    const f32 offsetX = readF32(entryA + 0x17cu);
    const f32 offsetY = readF32(entryA + 0x180u);
    const f32 offsetZ = readF32(entryA + 0x184u);

    u8* entryB = getActorParamEntry(self, 0x4eu);
    const f32 rotX = readF32(entryB + 0x194u);
    const f32 rotY = readF32(entryB + 0x198u);
    const f32 rotZ = readF32(entryB + 0x19cu);

    writeF32(buf + 0x18u, offsetX);
    writeF32(buf + 0x1cu, offsetY);
    writeF32(buf + 0x20u, offsetZ);
    writeF32(buf + 0x24u, rotX);
    writeF32(buf + 0x28u, rotY);
    writeF32(buf + 0x2cu, rotZ);

    callVoid(0x02000afcu, buf + 0x30u, buf + 0x18u, buf + 0x24u);
    callVoid(0x03c6fe90u, buf + 0x60u, buf + 0x30u, self + 0xf3cu);

    const f32 mirrorY = readGuestF32(0x10013558u);
    writeF32(buf + 0x00u, offsetX);
    writeF32(buf + 0x04u, offsetY + mirrorY);
    writeF32(buf + 0x08u, mirrorY - offsetZ);
    writeF32(buf + 0x0cu, -rotX);
    writeF32(buf + 0x10u, rotY);
    writeF32(buf + 0x14u, rotZ);

    callVoid(0x02000afcu, buf + 0x30u, buf + 0x00u, buf + 0x0cu);
    callVoid(0x03c6fe90u, buf + 0x60u, buf + 0x30u, self + 0xf6cu);
}

u32 checkActorGroundClearance_027d964c(u8* self) {
    u8* actor = readPtr(self);
    u8* boneName = callPtr(0x033943e0u, actor, 0u);
    const u32 boneHandle = callU32(0x03985f28u, readPtr(actor + 0x330u), boneName);
    const s32 group = static_cast<s32>(boneHandle) >> 16;
    const s16 localIdx = static_cast<s16>(boneHandle & 0xffffu);
    if (group == -1 || localIdx == -1) {
        return 0u;
    }

    u8* modelList = readPtr(actor + 0x330u);
    u8* modelEntry = nullptr;
    if (static_cast<u32>(group) < readU32(modelList + 0x1cu)) {
        modelEntry = readPtr(readPtr(modelList + 0x24u) + static_cast<u32>(group) * 4u);
    }

    botw::GuestLocal<std::array<u8, 0x4c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* model = readPtr(modelEntry);
    callVoid(readU32(readPtr(model + 0x74u) + 0x74u), model, buf + 0x18u,
             static_cast<s32>(localIdx));

    writeU32(buf + 0x00u, readU32(buf + 0x24u));
    writeU32(buf + 0x04u, readU32(buf + 0x34u));
    writeU32(buf + 0x08u, readU32(buf + 0x44u));

    u8* curActor = readPtr(self);
    const f32 actorY = readF32(curActor + 0x214u);
    writeU32(buf + 0x0cu, readU32(curActor + 0x204u));
    writeF32(buf + 0x10u, actorY + readGuestF32(0x10134148u));
    writeU32(buf + 0x14u, readU32(curActor + 0x224u));

    const u32 hit = callU32(0x02b67a70u, buf + 0x00u, buf + 0x0cu, 2u, curActor, 0u, 0u, 0u,
                            readGuestF32(0x10134120u));
    return (hit & 0xffu) ^ 1u;
}

u32 getEnemyWeakPointPos_022026a4(u8* self, u8* outPos) {
    u8* actorA = readPtr(self);
    u8* tagA = callPtr(0x033a4318u);
    callVoid(readU32(readPtr(tagA + 0x04u) + 0x1cu), tagA);
    u8* tagNameA = readPtr(tagA);
    callVoid(readU32(readPtr(self + 0x68u) + 0x1cu), self + 0x64u);
    u8* subObj = callPtr(0x037a7f44u, actorA, tagNameA, readPtr(self + 0x64u));

    if (subObj == nullptr) {
        u8* actorB = readPtr(self);
        u8* tagB = callPtr(0x033a4330u);
        callVoid(readU32(readPtr(tagB + 0x04u) + 0x1cu), tagB);
        u8* tagNameB = readPtr(tagB);
        callVoid(readU32(readPtr(self + 0x68u) + 0x1cu), self + 0x64u);
        subObj = callPtr(0x037a7f44u, actorB, tagNameB, readPtr(self + 0x64u));
        if (subObj == nullptr) {
            return 0u;
        }
    }

    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (callU32(0x033a5b88u, subObj, 0u, buf + 0x00u, buf + 0x0cu, 0u, 0u, 0u) == 0u) {
        return 0u;
    }

    callVoid(0x037d02b4u, outPos, guestPtr(0x10549df4u), buf + 0x0cu, buf + 0x00u, 0u);
    return 1u;
}

u32 checkEnemySightAngleAndNotify_02595210(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return 0u;
    }

    u8* pos = callPtr(0x0294e940u, actor);
    const f32 sightRange = callF32(readU32(readPtr(self + 0x0cu) + 0x114u), self);

    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x00u, readU32(actor + 0x204u));
    writeU32(buf + 0x04u, readU32(actor + 0x214u));
    writeU32(buf + 0x08u, readU32(actor + 0x224u));

    writeU32(buf + 0x0cu, readU32(actor + 0x200u));
    writeU32(buf + 0x10u, readU32(actor + 0x210u));
    writeU32(buf + 0x14u, readU32(actor + 0x220u));

    const f32 angle = readF32(readPtr(self + 0x4cu));
    const f32 height = readF32(readPtr(self + 0x50u));
    const u32 inSight =
        callU32(0x02b66938u, pos, buf + 0x00u, buf + 0x0cu, sightRange, angle, height,
                readGuestF32(0x100e7e48u), readGuestF32(0x100e7e4cu), readGuestF32(0x100e7e50u));
    if (inSight != 0u && callU32(readU32(readPtr(self + 0x0cu) + 0x124u), self, 1u) != 0u) {
        return 1u;
    }
    return 0u;
}

void updateBowArrowCountFlagsA_02ae3768(u8* self) {
    if (callU32(0x02ae371cu, self) == 0u) {
        return;
    }

    const s32 count = static_cast<s32>(callU32(0x02ae36b4u, self));
    const u32 slot = callU32(0x02ae36e8u, self);

    botw::GuestLocal<std::array<u8, 0x28>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (count < 1) {
        writeU32(buf + 0x00u, 4u);
        writeU32(buf + 0x04u, slot);
        writeU32(buf + 0x08u, 4u);
        writeU32(buf + 0x0cu, 0x180u);
        writeU32(buf + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, self, buf + 0x00u);
        return;
    }

    if (callU32(0x0383f634u, self + 0xc8u) == 0u) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a8684u), 2u, self + 0xc8u);
    }

    writeU32(buf + 0x14u, 4u);
    writeU32(buf + 0x18u, slot);
    writeU32(buf + 0x1cu, 0u);
    writeU32(buf + 0x20u, 0x100u);
    writeU32(buf + 0x24u, 0xffffffffu);
    callVoid(0x02af8df4u, self, buf + 0x14u);

    writeU16(self + 0x84u, static_cast<u16>(readU16(self + 0x84u) | 0x10u));
    writeU16(self + 0x00u, static_cast<u16>(readU16(self + 0x00u) | 0x10u));
    writeF32(self + 0x28u, ppcS32BiasToF32(static_cast<u32>(count), 0x101a8640u));
}

void initGuardianBeamState_0209fb6c(u8* self) {
    u8* entryA = getActorParamEntry(self, 0x4eu);
    u8* entryB = getActorParamEntry(self, 0x4eu);
    writeU32(self + 0x9f4u, readU32(entryA + 0x11cu));
    writeU32(self + 0x9f8u, readU32(entryB + 0x11cu));

    callVoid(0x0209f954u, self);
    callVoid(0x0209a9d4u, self + 0x98cu, 1u, readGuestF32(0x100137b0u),
             readF32(self + 0xa54u) * readGuestF32(0x10013554u));

    writeU32(self + 0xb0cu, 5u);
    writeU32(self + 0xa7cu, readGuestU32(0x1001349cu));
    callVoid(0x0383e968u, self, readGuestPtr(0x10462ee0u), 0u, 0u);

    writeU32(self + 0xc34u, 4u);
    callVoid(0x0383e968u, self, readGuestPtr(0x10462ee4u), 2u, 0u);

    const f32 tableVal = readGuestF32(0x10013074u + readU32(self + 0xc34u) * 4u);
    callVoid(0x0209fafcu, self, tableVal);

    *(self + 0x979u) = 1u;
    u8* entryC = getActorParamEntry(self, 0x4eu);
    writeU32(self + 0xa84u, readU32(entryC + 0xccu));
    writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 8u);
}

void emitTargetPosOrFallback_028a2f98(u8* self) {
    u8* actor = readPtr(self);
    u8* target = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    if (target != nullptr && (readU32(target + 0x258u) & 0xffffu) == 0x17u) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x114u), self);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (callU32(0x028a2e40u, self, buf + 0x08u) == 0u) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x114u), self);
        return;
    }

    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x028a3ad4u);
    writeU32(buf + 0x694u, 0u);
    writeSafeString(buf + 0x00u, 0x1015377cu);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10153788u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x028a3b70u, 0u, 0u);
}

void emitThreeVectorActorAction_025111a8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x02510ef4u, self, buf + 0x14u);
    callVoid(0x02510f3cu, self, buf + 0x08u);
    callVoid(0x02510a58u, self, buf + 0x20u);

    callVoid(0x0420cbd8u, buf + 0x2cu, 0x20u, 0x34u, 0x02511df4u);
    writeU32(buf + 0x6acu, 0u);

    writeSafeString(buf + 0x00u, 0x100d4494u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100d44a0u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100d4488u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x14u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100d44b0u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x20u, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100d4478u), buf + 0x2cu);
    callVoid(0x0420cd64u, buf + 0x2cu, 0x20u, 0x34u, 0x02511e90u, 0u, 0u);
}

void emitThreeVectorBombAction_02553dcc(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x02553d08u, self, buf + 0x14u);
    callVoid(0x02553d50u, self, buf + 0x08u);
    callVoid(0x02553aacu, self, buf + 0x20u);

    callVoid(0x0420cbd8u, buf + 0x2cu, 0x20u, 0x34u, 0x02555120u);
    writeU32(buf + 0x6acu, 0u);

    writeSafeString(buf + 0x00u, 0x100dd814u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100dd820u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100dd808u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x14u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100dd830u);
    callVoid(0x030ec7dcu, buf + 0x2cu, buf + 0x20u, buf + 0x00u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100dd7f8u), buf + 0x2cu);
    callVoid(0x0420cd64u, buf + 0x2cu, 0x20u, 0x34u, 0x025551bcu, 0u, 0u);
}

void makeRotationMatrix33_02650b90(u8* outMtx, u32 angleX, u32 angleY, u32 angleZ) {
    f32 sinX = 0.0f;
    f32 cosX = 0.0f;
    f32 sinY = 0.0f;
    f32 cosY = 0.0f;
    f32 sinZ = 0.0f;
    f32 cosZ = 0.0f;
    lookupAngleSinCos(angleX, 0x100ffed0u, 0x100ffec8u, sinX, cosX);
    lookupAngleSinCos(angleY, 0x100ffed0u, 0x100ffec8u, sinY, cosY);
    lookupAngleSinCos(angleZ, 0x100ffed0u, 0x100ffec8u, sinZ, cosZ);

    const f32 sinXsinY = sinX * sinY;
    const f32 sinXsinZ = sinX * sinZ;
    const f32 cosXsinZ = cosX * sinZ;
    const f32 cosXcosZ = cosX * cosZ;
    const f32 sinXcosZ = sinX * cosZ;

    writeF32(outMtx + 0x00u, cosY * cosZ);
    writeF32(outMtx + 0x0cu, cosY * sinZ);
    writeF32(outMtx + 0x18u, -sinY);

    writeF32(outMtx + 0x04u, std::fmaf(sinXsinY, cosZ, -cosXsinZ));
    writeF32(outMtx + 0x10u, std::fmaf(sinXsinY, sinZ, cosXcosZ));
    writeF32(outMtx + 0x1cu, sinX * cosY);

    writeF32(outMtx + 0x08u, std::fmaf(cosXcosZ, sinY, sinXsinZ));
    writeF32(outMtx + 0x14u, std::fmaf(cosXsinZ, sinY, -sinXcosZ));
    writeF32(outMtx + 0x20u, cosX * cosY);
}

void emitActorMessageStrings_024e6084(u8* self) {
    callVoid(0x02550ce4u, self);

    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x024e6284u);
    writeU32(buf + 0x688u, 0u);

    writeSafeString(buf + 0x00u, 0x100ccbc4u);
    callVoid(0x030ec7dcu, buf + 0x08u, readPtr(self + 0x88u), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100ccba8u);
    callVoid(0x030ec7dcu, buf + 0x08u, readPtr(self + 0x8cu), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100ccbd0u);
    callVoid(0x030ec8d0u, buf + 0x08u, readPtr(self + 0x90u), buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x100ccbb4u);
    callVoid(readU32(readPtr(self + 0x98u) + 0x1cu), self + 0x94u);
    callVoid(0x030ec604u, buf + 0x08u, readPtr(self + 0x94u), buf + 0x00u, 0u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(0x100ccba0u), buf + 0x08u);
    callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x024e6320u, 0u, 0u);
}

bool isPlayerWithinDistanceXZ_0274aa34(u8* self) {
    u8* actor = readPtr(self);
    u8* mgr = readPtr(actor + 0x38cu);
    if (mgr == nullptr) {
        return false;
    }

    botw::GuestLocal<std::array<u8, 0x14>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x00u, 0xffffffffu);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, 0u);
    writeU32(buf + 0x0cu, 0u);
    writeU32(buf + 0x10u, 0x101b139cu);

    u8* target = callPtr(0x03180344u, mgr + 0x04u, buf);
    if (target == nullptr) {
        callVoid(0x03180688u, buf, 0u);
        return false;
    }

    u8* curActor = readPtr(self);
    const f32 dz = readF32(curActor + 0x224u) - readF32(target + 0x78u);
    const f32 dx = readF32(curActor + 0x204u) - readF32(target + 0x58u);
    const f32 distSq = std::fmaf(dx, dx, dz * dz);

    f32 invDist = readGuestF32(0x10123610u);
    if (distSq > invDist) {
        invDist = rsqrtFast(distSq, 0x10123618u, 0x10123614u);
    }

    const f32 maxDist = readF32(readPtr(self + 0x68u));
    const bool inRange = !((invDist * distSq) > maxDist);
    callVoid(0x03180688u, buf, 0u);
    return inRange;
}

void loadPhysicsMotionParams_0240ed58(u8* self) {
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf;
    u8* key = keyBuf.ptr()->data();

    const std::array<std::pair<u32, u32>, 6> f32Entries = {{
        {0x10u, 0x100acd78u},
        {0x14u, 0x100acd94u},
        {0x18u, 0x100acda0u},
        {0x1cu, 0x100acdb0u},
        {0x20u, 0x100acdc0u},
        {0x24u, 0x100acdd0u},
    }};
    for (const auto& [fieldOff, strAddr] : f32Entries) {
        writeSafeString(key, strAddr);
        callVoid(0x030e9be0u, self, self + fieldOff, key);
    }

    writeSafeString(key, 0x100acd84u);
    callVoid(0x030e9d18u, self, self + 0x28u, key);

    writeSafeString(key, 0x100acd80u);
    callVoid(0x030e9aa8u, self, self + 0x2cu, key);
}

void initPathPointAndEmitTarget_0261b1b4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* basePos = readPtr(self + 0x30u);
    const f32 x = readF32(basePos + 0x00u);
    const f32 y = readF32(basePos + 0x04u) + readF32(readPtr(self + 0x2cu));
    const f32 z = readF32(basePos + 0x08u);

    writeF32(buf + 0x00u, x);
    writeF32(buf + 0x04u, y);
    writeF32(buf + 0x08u, z);

    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x40u, 0u);

    const s32 capacity = static_cast<s32>(readU32(self + 0x38u));
    if (capacity > 0) {
        s32 idx = static_cast<s32>(readU32(self + 0x3cu));
        writeU32(self + 0x40u, 1u);
        if (idx >= capacity) {
            idx -= capacity;
        }
        u8* dst = readPtr(self + 0x34u) + idx * 0x0c;
        writeF32(dst + 0x00u, x);
        writeF32(dst + 0x04u, y);
        writeF32(dst + 0x08u, z);
    }

    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x0261c924u);
    writeU32(buf + 0x694u, 0u);
    writeSafeString(buf + 0x0cu, 0x100f81dcu);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x00u, buf + 0x0cu, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100f81e8u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x0261c9c0u, 0u, 0u);
}

u32 checkLineOfSightRange_02936408(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* actor = readPtr(self);
    u8* sub = readPtr(actor + 0x38cu);
    if (sub == nullptr) {
        writeU32(buf + 0x00u, readU32(actor + 0x200u));
        writeU32(buf + 0x04u, readU32(actor + 0x210u));
        writeU32(buf + 0x08u, readU32(actor + 0x220u));
        writeU32(buf + 0x0cu, readU32(actor + 0x204u));
        writeU32(buf + 0x10u, readU32(actor + 0x214u));
        writeU32(buf + 0x14u, readU32(actor + 0x224u));
    } else {
        writeU32(buf + 0x00u, readU32(sub + 0x19cu));
        writeU32(buf + 0x04u, readU32(sub + 0x1acu));
        writeU32(buf + 0x08u, readU32(sub + 0x1bcu));
        writeU32(buf + 0x0cu, readU32(sub + 0x208u));
        writeU32(buf + 0x10u, readU32(sub + 0x20cu));
        writeU32(buf + 0x14u, readU32(sub + 0x210u));
    }

    u8* ctx = callPtr(0x0294ecd8u, actor);
    const u32 blocked =
        callU32(0x02b66938u, ctx, buf + 0x0cu, buf + 0x00u, readF32(readPtr(self + 0x28u)),
                readF32(readPtr(self + 0x2cu)), readF32(readPtr(self + 0x30u)),
                readGuestF32(0x1016aa78u), readGuestF32(0x1016aa7cu), readGuestF32(0x1016aa30u));
    return (blocked & 0xffu) ^ 1u;
}

void updateBowArrowCountFlagsB_02afd26c(u8* self) {
    if (callU32(0x02afd23cu, self) == 0u) {
        return;
    }

    const s32 count = static_cast<s32>(callU32(0x02afd1d4u, self));
    const u32 slot = callU32(0x02afd208u, self);

    botw::GuestLocal<std::array<u8, 0x28>> localBuf;
    u8* buf = localBuf.ptr()->data();

    if (count < 1) {
        writeU32(buf + 0x00u, 4u);
        writeU32(buf + 0x04u, slot);
        writeU32(buf + 0x08u, 4u);
        writeU32(buf + 0x0cu, 0x80u);
        writeU32(buf + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, self, buf + 0x00u);
        return;
    }

    if (callU32(0x0383f634u, self + 0x14u) == 0u) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a9d20u), 2u, self + 0x14u);
    }

    writeU32(buf + 0x14u, 4u);
    writeU32(buf + 0x18u, slot);
    writeU32(buf + 0x1cu, 0u);
    writeU32(buf + 0x20u, 0u);
    writeU32(buf + 0x24u, 0xffffffffu);
    callVoid(0x02af8df4u, self, buf + 0x14u);

    writeU16(self + 0x00u, static_cast<u16>(readU16(self + 0x00u) | 0x10u));
    writeF32(self + 0x10u, ppcS32BiasToF32(static_cast<u32>(count), 0x101a9d18u));
}

void initActorEffectAndPosState_02030a34(u8* self) {
    callVoid(0x0201b6f4u, self);

    u8* entry = getActorParamEntry(self, 0x3du);
    u8* modelList = readPtr(self + 0x330u);
    callVoid(0x0398863cu, self + 0xf04u, modelList, entry + 0x60u);
    callVoid(0x0398863cu, self + 0xf44u, modelList, entry + 0x88u);
    callVoid(0x0398863cu, self + 0xf24u, modelList, entry + 0x74u);

    if (*readPtr(entry + 0x2cu) != readGuestU8(0x10263a00u)) {
        callVoid(0x037988acu, self, self + 0xe8cu);
        callVoid(0x03124a4cu, self + 0xe8cu, entry + 0x2cu);
        callVoid(0x0379888cu, self, self + 0xe8cu, 0u);
    }

    const u32 defaultF0 = readGuestU32(0x10006480u);
    const u32 defaultF4 = readGuestU32(0x10006484u);
    writeU32(self + 0xf68u, readU32(entry + 0xdcu));
    writeU32(self + 0xf6cu, readU32(entry + 0xecu));
    writeU32(self + 0xfa4u, defaultF0);
    writeU32(self + 0xf7cu, readU32(self + 0x224u));
    writeU32(self + 0xf74u, readU32(self + 0x204u));
    writeU32(self + 0xf78u, readU32(self + 0x214u));
    writeU32(self + 0xf84u, readU32(self + 0x214u));
    writeU32(self + 0xfacu, defaultF4);
    writeU32(self + 0xfa8u, defaultF0);
    writeU32(self + 0xf80u, readU32(self + 0xf74u));
    writeU32(self + 0xf70u, defaultF0);
    writeU32(self + 0xf88u, readU32(self + 0xf7cu));
}

void updateActorStateAndNotify_02ae8658(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, 0u);
    writeU32(buf + 0x0cu, 0xffffffffu);
    writeU32(buf + 0x10u, 0xffffffffu);
    writeU32(buf + 0x14u, 0u);

    if (callU32(0x02ae803cu, self, buf + 0x00u, buf + 0x04u, buf + 0x08u, buf + 0x0cu, buf + 0x10u,
                buf + 0x14u) == 0u) {
        writeU32(buf + 0x00u, 0u);
        writeU32(buf + 0x04u, 0u);
        writeU32(buf + 0x08u, 0u);
        writeU32(buf + 0x0cu, 0xffffffffu);
        writeU32(buf + 0x10u, 0xffffffffu);
        writeU32(buf + 0x14u, 0u);
    }

    callVoid(0x02ae83c0u, self, 3u, 1u, 1u, readU32(buf + 0x00u), readU32(buf + 0x04u),
             readU32(buf + 0x08u), readU32(buf + 0x0cu), readU32(buf + 0x10u),
             readU32(buf + 0x14u));
    *(self + 0x160u) = 0u;
    callVoid(0x0378da14u, self + 0x144u);
    callVoid(readU32(readPtr(self + 0x164u) + 0x1cu), self + 0x144u);
}

void triggerCollisionAttack_022290f4(u8* self, u8* hitObj, u8* hitTag) {
    callVoid(0x02228c2cu, self, hitObj, hitTag);

    u8* tag = callPtr(readU32(readPtr(self + 0x0cu) + 0x124u), self);
    u8* hitInfo = callPtr(0x0294d734u, readPtr(self), tag);
    if (hitInfo == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self));
    writeU32(buf + 0x00u, callU32(0x021f5fd0u, self));
    writeU32(buf + 0x04u, 4u);
    writeU32(buf + 0x08u, 4u);

    const u32 atkType = callU32(0x024a03dcu, hitInfo);
    const u32 atkAttr = callU32(0x024a03fcu, hitInfo, buf + 0x00u);
    const u32 atkPower = callU32(0x0249f908u, hitInfo, readPtr(self));
    const s32 atkDamage = static_cast<s32>(callF32(0x024a0578u, hitInfo, buf + 0x04u));
    const u32 atkFlag = callU32(0x024a0600u, hitInfo, buf + 0x08u);
    const u32 atkBodyId = callU32(0x02c1aa44u, hitTag);

    callVoid(0x02c14f90u, atkMgr, atkType, atkAttr, atkPower, static_cast<u32>(atkDamage), atkFlag,
             1u, atkBodyId, readGuestF32(0x1005bbe4u), 0u, 1u, 0xffffffffu);
    callVoid(0x02c19ac4u, readPtr(self), self + 0x3cu, 0u);
}

} // namespace uking

BOTW_EXPORT(0x027ff938, &uking::updatePriestBossFlagAndSfx_027ff938);
BOTW_EXPORT(0x02937c04, &uking::startTargetAttackAndHitbox_02937c04);
BOTW_EXPORT(0x027f7ddc, &uking::checkNavMeshPointValid_027f7ddc);
BOTW_EXPORT(0x027f10c0, &uking::emitActorPosActionIfInactive_027f10c0);
BOTW_EXPORT(0x020ab8c8, &uking::computeAttachedBoneTransforms_020ab8c8);
BOTW_EXPORT(0x027d964c, &uking::checkActorGroundClearance_027d964c);
BOTW_EXPORT(0x022026a4, &uking::getEnemyWeakPointPos_022026a4);
BOTW_EXPORT(0x02595210, &uking::checkEnemySightAngleAndNotify_02595210);
BOTW_EXPORT(0x02ae3768, &uking::updateBowArrowCountFlagsA_02ae3768);
BOTW_EXPORT(0x0209fb6c, &uking::initGuardianBeamState_0209fb6c);
BOTW_EXPORT(0x028a2f98, &uking::emitTargetPosOrFallback_028a2f98);
BOTW_EXPORT(0x025111a8, &uking::emitThreeVectorActorAction_025111a8);
BOTW_EXPORT(0x02553dcc, &uking::emitThreeVectorBombAction_02553dcc);
BOTW_EXPORT(0x02650b90, &uking::makeRotationMatrix33_02650b90);
BOTW_EXPORT(0x024e6084, &uking::emitActorMessageStrings_024e6084);
BOTW_EXPORT(0x0274aa34, &uking::isPlayerWithinDistanceXZ_0274aa34);
BOTW_EXPORT(0x0240ed58, &uking::loadPhysicsMotionParams_0240ed58);
BOTW_EXPORT(0x0261b1b4, &uking::initPathPointAndEmitTarget_0261b1b4);
BOTW_EXPORT(0x02936408, &uking::checkLineOfSightRange_02936408);
BOTW_EXPORT(0x02afd26c, &uking::updateBowArrowCountFlagsB_02afd26c);
BOTW_EXPORT(0x02030a34, &uking::initActorEffectAndPosState_02030a34);
BOTW_EXPORT(0x02ae8658, &uking::updateActorStateAndNotify_02ae8658);
BOTW_EXPORT(0x022290f4, &uking::triggerCollisionAttack_022290f4);
