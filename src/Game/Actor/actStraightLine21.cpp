#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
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

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyGuestVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline bool hasSubObj(const u8* self, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(self) + offset) != 0u;
#else
    return (self + offset) != nullptr;
#endif
}

[[maybe_unused]] inline s32 ppcFloatToS32(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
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

[[maybe_unused]] inline u8* getActorParamEntry(const u8* actor, u32 index) {
    const u8* paramPack = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(paramPack + 0x244u);
    if (index < readU32(paramPack + 0x240u)) {
        entries += index * 4u;
    }
    return readPtr(entries);
}

[[maybe_unused]] inline void releaseEffectSlot(u8* slot, u32 strAddr, bool withKillArg) {
    u8* handle = readPtr(slot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(strAddr), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(slot);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(strAddr),
                 readU32(readPtr(curHandle + 0x14u)));
        if (withKillArg) {
            callVoid(0x03b95ad8u, readPtr(slot), 0xffffffffu);
        } else {
            callVoid(0x03b95524u, readPtr(slot));
        }
    }
}

[[maybe_unused]] inline void copyTargetOrDefaultPos(u8* self, u8* outPos) {
    u8* actor = readPtr(self);
    if (actor != nullptr) {
        u8* link = callPtr(0x0294e3b8u, actor);
        u8* srcPos = nullptr;
        if (link == nullptr || callU32(0x0378da88u, link) == 0u ||
            callU32(0x03396390u, link) == 0u) {
            srcPos = callPtr(0x02b62a40u);
        } else {
            srcPos = callPtr(0x0294e940u, actor);
        }
        copyVec3(outPos, srcPos);
    }
}

} // namespace

namespace uking {

void setupWeaponAction020a4c68(u8* self) {
    const u32 valA = readU32(getActorParamEntry(self, 0x4eu) + 0x10cu);
    const u32 valB = readU32(getActorParamEntry(self, 0x4eu) + 0x10cu);
    writeU32(self + 0x9f4u, valA);
    writeU32(self + 0x9f8u, valB);
    callVoid(0x0209f954u, self);
    writeU32(self + 0xb0cu, 6u);
    writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xbcu));
    writeU32(self + 0xa84u, readU32(getActorParamEntry(self, 0x4eu) + 0xccu));
}

void dispatchAttack02442420(u8* self, u32 val_1, u32 val_2, u32 val_3, u32 val_4,
                            const u8* flagsPtr, u32 val_6) {
    botw::GuestLocal<std::array<u8, 4>> localFlags;
    u8* flagsBuf = localFlags.ptr()->data();
    *flagsBuf = *flagsPtr;
    if (*(self + 0x49u) != 0u) {
        *flagsBuf = static_cast<u8>(*flagsBuf | 0x20u);
    }
    if (*readPtr(self + 0x1cu) != 0u) {
        callVoid(0x0294d2d4u, val_1, val_2, val_3, val_4, flagsBuf, val_6);
        return;
    }
    const u32 param = readU32(readPtr(self + 0x28u));
    if (*readPtr(self + 0x20u) == 0u) {
        callVoid(0x0294d048u, val_1, val_2, val_3, val_4, flagsBuf, val_6, 1u, param);
        return;
    }
    callVoid(0x0294d18cu, val_1, val_2, val_3, val_4, flagsBuf, val_6, 1u, param);
}

void selectStepAnim0297233c(u8* self, u32 param) {
    u8* actor = readPtr(self);
    const u32 stateArg = callU32(0x02951000u, actor);
    const s32 state = static_cast<s32>(callU32(0x02950f58u, actor, stateArg));
    const u32 idx = callU32(0x029511c0u, readPtr(self), 0u);
    u32 nameAddr = 0u;
    if (state == 0) {
        if (idx < 4u) {
            nameAddr = readGuestU32(0x101716a8u + idx * 4u);
        } else {
            nameAddr = 0x101716a0u;
        }
    } else {
        nameAddr = (idx != 0u) ? 0x101716b8u : 0x101716c4u;
    }
    callVoid(0x037b8284u, self, guestPtr(nameAddr), param);
}

u32 getTargetPos0277fa68(u8* self, u8* outPos) {
    u8* handle = readPtr(self + 0x2cu);
    if (handle == nullptr) {
        return 0u;
    }
    u8* target = readPtr(handle);
    if (target == nullptr || readS32(handle + 0x04u) == -1) {
        return 0u;
    }
    callVoid(0x030bb668u, target + 0x198u);
    copyVec3(outPos, target + 0x15cu);
    callVoid(0x030bb69cu, target + 0x198u);
    return 1u;
}

u32 checkWaterOrTarget029376b8(u8* self) {
    u8* mgr = readGuestPtr(0x10463578u);
    if (mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
    copyActorPos(posBuf.ptr()->data(), readPtr(self));
    if (callU32(0x029fc3b4u, mgr, posBuf.ptr()->data(), 1u) == 0u) {
        u8* altPos = callPtr(0x0294e940u, readPtr(self));
        if (callU32(0x029fc3b4u, mgr, altPos, 1u) == 0u) {
            return 0u;
        }
    }
    return 1u;
}

void destroyAi020073e8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x000u, 0x1000212cu);
    writeU32(self + 0x0ecu, 0x10002154u);
    writeU32(self + 0x0f0u, 0x1000213cu);
    if (hasSubObj(self, 0x7fcu)) {
        callVoid(0x0378da14u, self + 0x844u);
        callVoid(0x030bb614u, self + 0x808u, 2u);
        callVoid(0x0378da14u, self + 0x7fcu);
    }
    callVoid(0x0378da14u, self + 0x7f0u);
    callVoid(0x0378da14u, self + 0x7e4u);
    callVoid(0x0378da14u, self + 0x7d8u);
    callVoid(0x0378da14u, self + 0x7ccu);
    callVoid(0x02af3f8cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* createSubObj0203d830(u8* heap, u32 param) {
    u8* mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
    if (mem == nullptr) {
        return nullptr;
    }
    u8* obj = callPtr(0x0203d604u, mem);
    if (obj == nullptr) {
        return nullptr;
    }
    if (callU32(0x0203d68cu, obj, param, heap) == 0u) {
        callVoid(0x0203d7d4u, obj, 3u);
        return nullptr;
    }
    return obj;
}

void sendHit0237aad8(u8* self, u8* target) {
    if (target == nullptr) {
        return;
    }
    const u32 atkId = callU32(0x021cd090u, self);
    u8* entry = getActorParamEntry(readPtr(self), 8u);
    callVoid(0x02c14f90u, target, 0x10u, atkId, readU32(readPtr(self + 0x4cu)),
             readU32(entry + 0x4cu), readU32(entry + 0x6cu), 0x1eu, 0xffffffffu,
             readGuestF32(0x10093574u), 0u, readU32(readPtr(self + 0x50u)), 0xffffffffu);
}

u32 copySubPos0247c810(u8* self, u8* dst) {
    const u32 state = readU32(self + 0x40u);
    if (state == 0u) {
        u8* sub = callPtr(0x02c1974cu, readPtr(self + 0x08u), 0u);
        if (sub == nullptr) {
            return 0u;
        }
        callVoid(0x03c6fe5cu, sub + 0x3cu, dst);
        return 1u;
    }
    if (state == 2u) {
        u8* link = readPtr(readPtr(self + 0x08u) + 0x488u);
        u8* src = (link != nullptr) ? (link + 0x24u) : guestPtr(0x10549864u);
        callVoid(0x03c6fe5cu, src, dst);
        return 1u;
    }
    callVoid(0x03c6fe5cu, guestPtr(0x10549864u), dst);
    return 0u;
}

void setActionFlagByMode025877f0(u8* self, u32 zeroMeansTrue) {
    static constexpr std::array<u32, 3> kFlagNames = {0x100e5b4cu, 0x100e5b6cu, 0x100e5b8cu};
    const u32 mode = readU32(readPtr(self + 0x20u));
    if (mode >= kFlagNames.size()) {
        return;
    }
    const u32 flag = (zeroMeansTrue == 0u) ? 1u : 0u;
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), kFlagNames[mode]);
    callVoid(0x02e1cb18u, flag, strBuf.ptr()->data(), 0u);
}

u32 checkCarriedType0276fd5c(u8* actor) {
    u8* mgr = readGuestPtr(0x1046ce48u);
    if (mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    *(handle + 0x00u) = 0u;
    writeU32(handle + 0x04u, 0u);
    *(handle + 0x08u) = 0u;
    u32 matched = 0u;
    if (callU32(0x03172cc0u, mgr, handle) != 0u && callU32(0x030dffacu, handle, actor) != 0u &&
        callU32(0x03172d3cu, mgr) == 0x01800027u) {
        matched = 1u;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return matched;
}

void playModelAnim027c4eb0(u8* self, u32 usePrimary, u32 useAlt) {
    u8* info = readPtr(readPtr(self) + 0x404u);
    if (info == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> nameBuf;
    u8* name = nameBuf.ptr()->data();
    writeSafeString(name, 0x10263a00u);
    u32 key = 0u;
    if (useAlt != 0u) {
        key = readU32(info + 0x108u);
    } else if (usePrimary != 0u) {
        key = readU32(info + 0x100u);
    } else {
        key = readU32(info + 0x104u);
    }
    u8* animName = callPtr(0x02b4166cu, key);
    callVoid(0x030b0cb8u, name, animName);
    callVoid(0x0370ee34u, readPtr(readPtr(self) + 0x394u), 0x3bu, name, 0u);
}

u32 checkWaterDepth029650a8(u8* self, f32 maxDist) {
    if (callU32(0x02965af4u, self, maxDist) != 0u) {
        return 1u;
    }
    u8* mgr = readGuestPtr(0x1046d688u);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> depthBuf;
        u8* depthPtr = depthBuf.ptr()->data();
        writeF32(depthPtr, readGuestF32(0x1016f198u));
        if (callU32(0x03294778u, mgr, depthPtr, 1u, readU32(self + 0x34u), readU32(self + 0x2cu)) !=
            0u) {
            return (readF32(depthPtr) * readGuestF32(0x1016f19cu) <= readF32(readPtr(self + 0x30u)))
                       ? 1u
                       : 0u;
        }
    }
    return 0u;
}

void destroyAi0200ba10(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x000u, 0x100028e4u);
    writeU32(self + 0x0f0u, 0x100028f4u);
    writeU32(self + 0x0ecu, 0x1000290cu);
    callVoid(0x0200bfecu, self + 0x82cu, 5u, 0x4cu, 0x0200b9fcu, 0u, 0u);
    writeU32(self + 0x000u, 0x100bf384u);
    writeU32(self + 0x0f0u, 0x100bf394u);
    writeU32(self + 0x0ecu, 0x100bf3acu);
    callVoid(0x02af3f8cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void enterDungeonRotate021754d4(u8* self) {
    callVoid(0x02176838u, self);
    const f32 angle = readF32(readPtr(self + 0x84u)) * readGuestF32(0x10036004u);
    writeF32(self + 0x88u, angle);
    const u32 dir = readU32(readPtr(self + 0x80u));
    const f32 threshold = readGuestF32(0x10036000u);
    const f32 twoPi = readGuestF32(0x10036008u);
    if (dir == 1u) {
        if (threshold < angle - readF32(self + 0x48u)) {
            writeF32(self + 0x88u, angle - twoPi);
        }
    } else if (dir == 2u) {
        if (angle - readF32(self + 0x48u) < threshold) {
            writeF32(self + 0x88u, angle + twoPi);
        }
    }
}

void updateSwimTimer025dd1d4(u8* self) {
    if (callU32(0x025dc808u, self) == 0u || callU32(0x025dc934u, self) != 0u) {
        const u32 rnd = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 scaled = static_cast<u32>((static_cast<u64>(rnd) * 0x0full) >> 32);
        const f32 dur = ppcS32BiasToF32(scaled + 0x0fu, 0x100f0138u);
        writeF32(self + 0x40u, dur);
        writeF32(self + 0x44u, dur);
        writeU32(self + 0x48u, readGuestU32(0x100f01c4u));
        return;
    }
    if (readGuestF32(0x100f0134u) < readF32(self + 0x40u)) {
        callVoid(0x037924b4u, self + 0x40u);
    }
}

u32 checkActorPos0290adcc(u8* self) {
    if (callU32(0x0294e454u, readPtr(self)) == 0u) {
        return 1u;
    }
    u8* actor = readPtr(self);
    const s32 mode = readS32(readPtr(actor + 0x3b0u) + 0x1cu);
    if (mode == 1 || mode == 0) {
        botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
        copyActorPos(posBuf.ptr()->data(), actor);
        return callU32(0x03191d34u, posBuf.ptr()->data(), readGuestF32(0x10161678u));
    }
    return 0u;
}

u8* constructAction022fc6e8(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0379468cu, self, param);
    writeU32(self + 0x0cu, 0x1007d5b0u);
    u8* sub = hasSubObj(self, 0x10u) ? (self + 0x10u) : callPtr(0x0308e578u, 0x0cu);
    if (sub != nullptr) {
        writeU32(sub + 0x00u, 0u);
        writeU32(sub + 0x08u, 0u);
        writeU32(sub + 0x04u, 0u);
    }
    copyGuestVec3(self + 0x1cu, 0x10549dd0u);
    copyGuestVec3(self + 0x28u, 0x10549dd0u);
    return self;
}

void destroyAi0200296c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x000u, 0x10001298u);
    writeU32(self + 0x0ecu, 0x100012c0u);
    writeU32(self + 0x0f0u, 0x100012a8u);
    callVoid(0x0378da14u, self + 0x850u);
    callVoid(0x0378da14u, self + 0x844u);
    if (hasSubObj(self, 0x7ccu)) {
        callVoid(0x039883bcu, self + 0x814u, 2u);
        callVoid(0x0378da14u, self + 0x808u);
        callVoid(0x030bb614u, self + 0x7ccu, 2u);
    }
    callVoid(0x02af3f8cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void cleanupAndLeave02374d88(u8* self) {
    releaseEffectSlot(self + 0x1cu, 0x10092804u, true);
    callVoid(0x02374bf0u, self + 0x24u, readPtr(self));
    if (readU32(self + 0x1e0u) != 0u) {
        callVoid(0x02b27174u, self + 0x74u);
    }
}

f32 getActorHeight0249fd34(u8* self) {
    if (callU32(0x033b1408u, self) != 0u && readPtr(self + 0x99cu) != nullptr) {
        botw::GuestLocal<std::array<u8, 0x18>> boundsBuf;
        u8* bounds = boundsBuf.ptr()->data();
        const f32 lo = readGuestF32(0x100c4ff4u);
        const f32 hi = readGuestF32(0x100c4ff8u);
        writeF32(bounds + 0x00u, lo);
        writeF32(bounds + 0x04u, lo);
        writeF32(bounds + 0x08u, lo);
        writeF32(bounds + 0x0cu, hi);
        writeF32(bounds + 0x10u, hi);
        writeF32(bounds + 0x14u, hi);
        callVoid(0x0348c6c4u, readPtr(self + 0x99cu), bounds);
        return readF32(bounds + 0x10u) - readF32(bounds + 0x04u);
    }
    u8* entry = getActorParamEntry(self, 8u);
    return readF32(entry + 0x5cu) * readF32(self + 0x998u);
}

void updateInWaterFlag024e7214(u8* self) {
    *(self + 0x59u) = 0u;
    u8* mgr = readGuestPtr(0x10463578u);
    if (mgr == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
    copyActorPos(posBuf.ptr()->data(), readPtr(self));
    if (callU32(0x029fc3b4u, mgr, posBuf.ptr()->data(), 1u) == 0u) {
        u8* altPos = callPtr(0x0294e940u, readPtr(self));
        if (callU32(0x029fc3b4u, mgr, altPos, 1u) == 0u) {
            return;
        }
    }
    *(self + 0x59u) = 1u;
}

u8* constructAi02000020(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7e0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af38f4u, self, param);
    writeU32(self + 0x0f0u, 0x1000058cu);
    writeU32(self + 0x0e8u, 0x10000064u);
    writeU32(self + 0x000u, 0x1000057cu);
    writeU32(self + 0x0ecu, 0x100005a4u);
    u8* link = hasSubObj(self, 0x7ccu) ? (self + 0x7ccu) : callPtr(0x0308e578u, 0x0cu);
    if (link != nullptr) {
        callVoid(0x0378dca0u, link);
    }
    writeU32(self + 0x7dcu, 0u);
    writeU32(self + 0x10cu, 1u);
    writeU32(self + 0x7d8u, 0u);
    return self;
}

void releaseEffect0206d028(u8* self) {
    releaseEffectSlot(readPtr(self + 0x38u), 0x1000b48cu, true);
}

void releaseEffect02173080(u8* self) {
    releaseEffectSlot(readPtr(self + 0x5cu), 0x10035854u, true);
}

void updateFadeState021c6e48(u8* self) {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (mgr == nullptr) {
        callVoid(0x030ea2e0u, self);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
        return;
    }
    if (callU32(0x021c6c48u, self) == 0u) {
        callVoid(0x030ea2e0u, self);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
        return;
    }
    const s32 type = readS32(readPtr(self + 0x10u));
    if (type >= 0) {
        callVoid(0x031ca378u, mgr, static_cast<u32>(type));
    }
}

void setModeFlags0248730c(u8* self, u32 enable, u32 setBit, u32 skipMask) {
    const u32 cur = readU32(self + 0xf00u);
    if (enable == 0u) {
        writeU32(self + 0xf00u, cur & 0xfffffffeu);
    } else {
        writeU32(self + 0xf00u, cur | 3u);
    }
    callVoid(0x02486de0u, self);
    if (skipMask == 0u) {
        const u16 mask = readU16(self + 0xea4u);
        if (setBit != 0u) {
            writeU16(self + 0xea4u, static_cast<u16>(mask | 0x10u));
        } else {
            writeU16(self + 0xea4u, static_cast<u16>(mask & 0xffefu));
        }
    }
}

void releaseEffect024876c4(u8* self) { releaseEffectSlot(self + 0x18f4u, 0x100c1e78u, true); }

f32 getParamRate024a760c(u8* self) {
    const u32 flags = readU32(self + 0xae0u);
    if ((flags & 0x80u) == 0u) {
        return readF32(getActorParamEntry(self, 0x10u) + 0x1b0u);
    }
    const f32 baseVal = readF32(getActorParamEntry(self, 0x10u) + 0x1b0u);
    const f32 num = ppcS32BiasToF32(readU32(self + 0xae4u), 0x100c4fe0u);
    return baseVal * (num / readGuestF32(0x100c4fd4u));
}

void clearActionFlagByMode0258791c(u8* self) {
    static constexpr std::array<u32, 3> kFlagNames = {0x100e5bb4u, 0x100e5bd4u, 0x100e5bf4u};
    const u32 mode = readU32(readPtr(self + 0x20u));
    if (mode >= kFlagNames.size()) {
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), kFlagNames[mode]);
    callVoid(0x02e1cb18u, 0u, strBuf.ptr()->data(), 0u);
}

void applyActorScale026e7440(u8* self) {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (mgr == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0x118>> buf;
    u8* info = buf.ptr()->data();
    callVoid(0x031cf5fcu, info, guestPtr(0x101178e0u), guestPtr(0x101178e0u),
             guestPtr(0x101178dcu));
    if (callU32(0x031c85e8u, mgr, info, readPtr(self), 0u) != 0u) {
        u8* actor = callPtr(0x037966a8u, readPtr(self));
        if (actor != nullptr) {
            callVoid(0x03448b44u, actor, readGuestF32(0x101178a4u));
            callVoid(0x0344afc8u, actor, guestPtr(0x10549dd0u));
        }
    }
    callVoid(0x031cf8d0u, info, 2u);
}

void releaseEffect026fc8b8(u8* self) {
    u8* slot = self + 0xfcu;
    if (callU32(0x0383f578u, slot, 0u) != 0u && hasSubObj(self, 0xfcu)) {
        releaseEffectSlot(slot, 0x1011a338u, true);
    }
}

void resetParamAndLeave020516f0(u8* self) {
    u8* actor = readPtr(self);
    u8* paramMgr = readPtr(actor + 0x3a0u);
    if (paramMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyBuf;
        writeSafeString(keyBuf.ptr()->data(), 0x10009294u);
        const s32 idx = static_cast<s32>(callU32(0x034bc874u, paramMgr, keyBuf.ptr()->data()));
        if (idx >= 0) {
            u8* entry = nullptr;
            if (static_cast<u32>(idx) < readU32(paramMgr + 0x3cu)) {
                entry = readPtr(readPtr(paramMgr + 0x44u) + static_cast<u32>(idx) * 4u);
            }
            if (entry != nullptr) {
                writeU32(entry + 0x3cu, 0u);
            }
        }
        actor = readPtr(self);
    }
    callVoid(0x0379884cu, actor, self + 0x08u);
}

void getTargetOrDefaultPos026346a0(u8* self, u8* outPos) { copyTargetOrDefaultPos(self, outPos); }

void getTargetOrDefaultPos0271d688(u8* self, u8* outPos) { copyTargetOrDefaultPos(self, outPos); }

void getTargetOrDefaultPos028b6890(u8* self, u8* outPos) { copyTargetOrDefaultPos(self, outPos); }

void getTargetOrDefaultPos028dddac(u8* self, u8* outPos) { copyTargetOrDefaultPos(self, outPos); }

u32 checkAnimActive0291488c(u8* self) {
    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x10>> strBuf;
    u8* strA = strBuf.ptr()->data() + 0x00u;
    writeSafeString(strA, 0x101634e8u);
    if (callU32(0x037b82e8u, self, strA) == 0u) {
        u8* strB = strBuf.ptr()->data() + 0x08u;
        writeSafeString(strB, 0x101634e0u);
        if (callU32(0x037b82e8u, self, strB) == 0u) {
            return 0u;
        }
    }
    return callU32(0x0339a0d0u, actor) != 0u ? 1u : 0u;
}

u32 checkAnimInactive02914940(u8* self) {
    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x10>> strBuf;
    u8* strA = strBuf.ptr()->data() + 0x00u;
    writeSafeString(strA, 0x10163500u);
    if (callU32(0x037b82e8u, self, strA) == 0u) {
        u8* strB = strBuf.ptr()->data() + 0x08u;
        writeSafeString(strB, 0x101634f8u);
        if (callU32(0x037b82e8u, self, strB) == 0u) {
            return 0u;
        }
    }
    return callU32(0x0339a0d0u, actor) == 0u ? 1u : 0u;
}

u8* getLockedEntry02a0855c(u8* self, u32 idx) {
    u8* mutex = self + 0x14u;
    callVoid(0x030bb668u, mutex);
    if (static_cast<s32>(idx) < 0 ||
        static_cast<s32>(callU32(0x02a07b98u, self)) <= static_cast<s32>(idx)) {
        callVoid(0x030bb69cu, mutex);
        return nullptr;
    }
    u8* entry = nullptr;
    if (idx < readU32(self + 0x4a4u)) {
        entry = readPtr(readPtr(self + 0x4acu) + idx * 4u);
    }
    callVoid(0x030bb69cu, mutex);
    return (entry != nullptr) ? (entry + 0x1cu) : guestPtr(0x1cu);
}

void updateModelAlpha02ae9120(u8* self) {
    u8* mgr = callPtr(0x02afabfcu, self);
    if (mgr == nullptr || *(mgr + 0x394u) != 0u) {
        return;
    }
    u8* actor = callPtr(0x037966a8u, readPtr(self + 0x08u));
    if (actor != nullptr) {
        const f32 base = callF32(0x02ae90d0u, mgr);
        callVoid(0x0344e908u, actor, base * readF32(self + 0x64u));
        return;
    }
    u8* sub = readPtr(readPtr(self + 0x08u) + 0xf4u);
    if (sub != nullptr) {
        const f32 base = callF32(0x02ae90d0u, mgr);
        callVoid(0x0348d05cu, sub, base * readF32(self + 0x64u));
    }
}

u32 queryDataEntry0249ce18(u8* outData, u8* keyStr) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> infoBuf;
    u8* info = infoBuf.ptr()->data();
    callVoid(0x0396bd98u, info);
    callVoid(readU32(readPtr(keyStr + 0x04u) + 0x1cu), keyStr);
    if (callU32(0x0310e564u, mgr, info, readPtr(keyStr), 1u) == 0u) {
        return 0u;
    }
    writeU32(outData + 0x00u, callU32(0x0310d530u, info));
    writeU32(outData + 0x04u, callU32(0x0310d544u, info));
    writeU32(outData + 0x08u, callU32(0x0310d558u, info));
    writeU32(outData + 0x0cu, callU32(0x0310d56cu, info));
    *(outData + 0x10u) = static_cast<u8>(callU32(0x0310d580u, info));
    writeU32(outData + 0x14u, callU32(0x0310d594u, info));
    writeU32(outData + 0x18u, callU32(0x0310d5a8u, info));
    return 1u;
}

void updateParamRange02835070(u8* self) {
    botw::GuestLocal<std::array<u8, 4>> outFloatBuf;
    u8* outFloat = outFloatBuf.ptr()->data();
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x12cu), self, outFloat) != 0u) {
        const f32 baseF = ppcS32BiasToF32(readU32(readPtr(self + 0x24u)), 0x101418d0u);
        const f32 maxF = baseF * readF32(readPtr(self + 0x30u));
        const f32 minF = baseF * readF32(readPtr(self + 0x2cu));
        const s32 minI = ppcFloatToS32(minF);
        const s32 maxI = ppcFloatToS32(maxF);
        const f32 ratio = (readF32(outFloat) * maxF) / maxF;
        const f32 minConv = ppcS32BiasToF32(static_cast<u32>(minI), 0x101418d0u);
        const f32 spanConv = ppcS32BiasToF32(static_cast<u32>(maxI - minI), 0x101418d0u);
        const f32 result = std::fmaf(spanConv, ratio, minConv);
        writeU32(readPtr(self + 0x20u), static_cast<u32>(ppcFloatToS32(result)));
    }
}

void finishAction0270f8a4(u8* self) {
    callVoid(0x0270ccc4u, self);
    u8* actor = readPtr(self);
    u8* sub = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    callVoid(0x03471628u, sub);
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* str = buf + 0x00u;
    u8* arr = buf + 0x08u;
    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x02711680u);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(str, 0x1011b0e4u);
    callVoid(0x030ec8d0u, arr, self + 0x98u, str, 0xffffffffu);
    writeSafeString(str, 0x1011b0f0u);
    u8* namePtr = callPtr(0x0294ef2cu, readPtr(self));
    callVoid(0x030ec7dcu, arr, namePtr, str, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1011b0fcu), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x0271171cu, 0u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x020a4c68, &uking::setupWeaponAction020a4c68);
BOTW_EXPORT(0x02442420, &uking::dispatchAttack02442420);
BOTW_EXPORT(0x0297233c, &uking::selectStepAnim0297233c);
BOTW_EXPORT(0x0277fa68, &uking::getTargetPos0277fa68);
BOTW_EXPORT(0x029376b8, &uking::checkWaterOrTarget029376b8);
BOTW_EXPORT(0x020073e8, &uking::destroyAi020073e8);
BOTW_EXPORT(0x0203d830, &uking::createSubObj0203d830);
BOTW_EXPORT(0x0237aad8, &uking::sendHit0237aad8);
BOTW_EXPORT(0x0247c810, &uking::copySubPos0247c810);
BOTW_EXPORT(0x025877f0, &uking::setActionFlagByMode025877f0);
BOTW_EXPORT(0x0276fd5c, &uking::checkCarriedType0276fd5c);
BOTW_EXPORT(0x027c4eb0, &uking::playModelAnim027c4eb0);
BOTW_EXPORT(0x029650a8, &uking::checkWaterDepth029650a8);
BOTW_EXPORT(0x0200ba10, &uking::destroyAi0200ba10);
BOTW_EXPORT(0x021754d4, &uking::enterDungeonRotate021754d4);
BOTW_EXPORT(0x025dd1d4, &uking::updateSwimTimer025dd1d4);
BOTW_EXPORT(0x0290adcc, &uking::checkActorPos0290adcc);
BOTW_EXPORT(0x022fc6e8, &uking::constructAction022fc6e8);
BOTW_EXPORT(0x0200296c, &uking::destroyAi0200296c);
BOTW_EXPORT(0x02374d88, &uking::cleanupAndLeave02374d88);
BOTW_EXPORT(0x0249fd34, &uking::getActorHeight0249fd34);
BOTW_EXPORT(0x024e7214, &uking::updateInWaterFlag024e7214);
BOTW_EXPORT(0x02000020, &uking::constructAi02000020);
BOTW_EXPORT(0x0206d028, &uking::releaseEffect0206d028);
BOTW_EXPORT(0x02173080, &uking::releaseEffect02173080);
BOTW_EXPORT(0x021c6e48, &uking::updateFadeState021c6e48);
BOTW_EXPORT(0x0248730c, &uking::setModeFlags0248730c);
BOTW_EXPORT(0x024876c4, &uking::releaseEffect024876c4);
BOTW_EXPORT(0x024a760c, &uking::getParamRate024a760c);
BOTW_EXPORT(0x0258791c, &uking::clearActionFlagByMode0258791c);
BOTW_EXPORT(0x026e7440, &uking::applyActorScale026e7440);
BOTW_EXPORT(0x026fc8b8, &uking::releaseEffect026fc8b8);
BOTW_EXPORT(0x020516f0, &uking::resetParamAndLeave020516f0);
BOTW_EXPORT(0x026346a0, &uking::getTargetOrDefaultPos026346a0);
BOTW_EXPORT(0x0271d688, &uking::getTargetOrDefaultPos0271d688);
BOTW_EXPORT(0x028b6890, &uking::getTargetOrDefaultPos028b6890);
BOTW_EXPORT(0x028dddac, &uking::getTargetOrDefaultPos028dddac);
BOTW_EXPORT(0x0291488c, &uking::checkAnimActive0291488c);
BOTW_EXPORT(0x02914940, &uking::checkAnimInactive02914940);
BOTW_EXPORT(0x02a0855c, &uking::getLockedEntry02a0855c);
BOTW_EXPORT(0x02ae9120, &uking::updateModelAlpha02ae9120);
BOTW_EXPORT(0x0249ce18, &uking::queryDataEntry0249ce18);
BOTW_EXPORT(0x02835070, &uking::updateParamRange02835070);
BOTW_EXPORT(0x0270f8a4, &uking::finishAction0270f8a4);
