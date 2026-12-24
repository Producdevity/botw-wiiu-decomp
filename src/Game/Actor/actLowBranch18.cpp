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
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kZeroVec3Addr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kEmptyStringFallbackAddr = 0x10549fecu;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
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
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkVptrRtti(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + vptrOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkVptrRtti(actor, 0xe8u, rtti);
}

[[maybe_unused]] inline u8* castActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkActorRtti(actor, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline u8* castVptrRtti(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    return checkVptrRtti(obj, vptrOff, rtti) ? obj : nullptr;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void writeSafeStringPtr(u8* ptr, u8* cstrPtr) {
    writePtr(ptr + 0x00u, cstrPtr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    u32 ok = 0u;
    if (actor != nullptr) {
        if (!checkActorRtti(actor, rtti)) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline f32 ppcU32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline void clearHandleSlot(u8* slot) {
    if (slot + 0x0cu != nullptr) {
        writeU32(slot + 0x14u, 0u);
        writeU32(slot + 0x18u, 0u);
        writeU32(slot + 0x10u, 0xffffffffu);
        writeU32(slot + 0x0cu, 0xffffffffu);
    }
    callVoid(0x0378da14u, slot);
}

[[maybe_unused]] inline void destroyActorSubCallback(u8* sub, u32 vtblAddr) {
    u8* const obj = readPtr(sub + 0x08u);
    writeU32(sub + 0x10u, vtblAddr);
    if (obj != nullptr) {
        callVoid(readU32(readPtr(obj + 0x1cu) + 0x64u), obj, sub);
    }
}

[[maybe_unused]] inline void destroyActorBase(u8* self, u32 vecDeleteAddr, u32 dtorA, u32 dtorB,
                                              u32 dtorC) {
    writeU32(self + 0x00u, 0x100043a0u);
    writeU32(self + 0xecu, 0x100043c8u);
    writeU32(self + 0xf0u, 0x100043b0u);

    if (self + 0xe60u != nullptr) {
        clearHandleSlot(self + 0xe60u);
    }
    if (self + 0xe34u != nullptr) {
        clearHandleSlot(self + 0xe34u);
    }
    if (self + 0xe08u != nullptr) {
        clearHandleSlot(self + 0xe08u);
    }
    if (self + 0xddcu != nullptr) {
        clearHandleSlot(self + 0xddcu);
    }
    callVoid(0x0378da14u, self + 0xdc8u);

    if (self + 0xd28u != nullptr) {
        callVoid(0x0333bcecu, self + 0xd90u, 2u);
        callVoid(0x0333bcecu, self + 0xd84u, 2u);
    }
    if (self + 0xcf8u != nullptr) {
        clearHandleSlot(self + 0xcf8u);
    }
    if (self + 0xcd4u != nullptr) {
        clearHandleSlot(self + 0xcd4u);
    }
    callVoid(0x0378da14u, self + 0xc70u);
    callVoid(0x030bb614u, self + 0xc34u, 2u);
    callVoid(0x0378da14u, self + 0xc1cu);
    callVoid(0x03126a1cu, self + 0xbf0u, 2u);
    callVoid(0x0378da14u, self + 0xbd8u);

    callVoid(vecDeleteAddr, self + 0xab0u, 2u, 0x74u, dtorA, 0u, 0u);
    callVoid(vecDeleteAddr, self + 0xa24u, 8u, 0x0cu, dtorB, 0u, 0u);
    callVoid(0x0378da14u, self + 0x998u);
    callVoid(vecDeleteAddr, self + 0x938u, 6u, 0x10u, dtorC, 0u, 0u);

    if (self + 0x840u != nullptr) {
        if (self + 0x8d8u != nullptr) {
            callVoid(0x0378da14u, self + 0x908u);
            callVoid(0x0378da14u, self + 0x8fcu);
            clearHandleSlot(self + 0x8d8u);
        }
        callVoid(0x02b3a4acu, self + 0x8b4u, 2u);
        callVoid(0x0378da14u, self + 0x898u);
        callVoid(0x0378da14u, self + 0x844u);
    }
    callVoid(0x02007998u, self, 0u);
}

[[maybe_unused]] inline void initFixedSafeString64(u8* buf, u32 midVtbl, u32 finalVtbl) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kSafeStringVtable);
    writeU32(buf + 0x08u, 0x40u);
    writeU32(buf + 0x04u, midVtbl);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(buf + 0x04u, finalVtbl);
}

[[maybe_unused]] inline u8* getGlobalTableEntry(u32 idx) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* entry = readPtr(mgr + 0x18u);
    if (idx < readU32(mgr + 0x14u)) {
        entry += idx * 4u;
    }
    return readPtr(entry);
}

[[maybe_unused]] inline u8* getActorSubNodeFromBoneOrSlot(u8* modelHolder, s32 packedId) {
    const s32 listIdx = packedId >> 16;
    const s16 boneIdx = static_cast<s16>(packedId);
    if (listIdx == -1 || boneIdx == -1) {
        return nullptr;
    }
    u8* modelEntry = nullptr;
    if (static_cast<u32>(listIdx) < readU32(modelHolder + 0x1cu)) {
        modelEntry = readPtr(readPtr(modelHolder + 0x24u) + static_cast<u32>(listIdx) * 4u);
    }
    return modelEntry;
}

} // namespace

namespace uking {

void destroyActorDerived_02040db4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0e8u, 0x10008a5cu);
    writeU32(self + 0x000u, 0x10008a04u);
    writeU32(self + 0x0f0u, 0x10008a14u);
    writeU32(self + 0x0ecu, 0x10008a2cu);

    u8* const globalReg = readGuestPtr(0x104637acu);
    if (globalReg != nullptr) {
        callVoid(0x02a2fb88u, globalReg, self);
    }
    callVoid(0x02a214dcu, self + 0x1150u, 2u);

    if (self + 0x112cu != nullptr) {
        destroyActorSubCallback(self + 0x112cu, 0x1000815cu);
    }
    if (self + 0x10ccu != nullptr) {
        callVoid(0x0378da14u, self + 0x10fcu);
        callVoid(0x0378da14u, self + 0x10f0u);
        clearHandleSlot(self + 0x10ccu);
    }
    if (self + 0x1088u != nullptr) {
        callVoid(0x0378da14u, self + 0x10a4u);
        callVoid(0x0378da14u, self + 0x1098u);
    }
    callVoid(0x0378da14u, self + 0x1078u);

    for (u32 offset = 0x1024u; offset >= 0xf64u; offset -= 0x20u) {
        callVoid(0x039883bcu, self + offset, 2u);
    }

    callVoid(0x0200bfecu, self + 0xee0u, 5u, 0x0cu, 0x0204ddccu, 0u, 0u);
    callVoid(0x0378da14u, self + 0xec4u);
    callVoid(0x0378da14u, self + 0xeb8u);

    destroyActorBase(self, 0x0200bfecu, 0x0204de1cu, 0x0204ddccu, 0x0204de70u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void spawnProjectileFromParams_02717630(u8* self) {
    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x1011c368u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        return;
    }
    if (callU32(0x0294ba8cu) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0xccu>> createArg;
    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    botw::GuestLocal<std::array<u8, 0x08u>> subKeyStr;
    botw::GuestLocal<std::array<u8, 0x08u>> ownerKeyStr;
    botw::GuestLocal<botw::be<u32>> dmgVal;
    botw::GuestLocal<botw::be<u32>> speedVal;
    botw::GuestLocal<botw::be<u32>> rangeVal;

    u8* const argPtr = createArg.ptr()->data();
    writeU32(argPtr + 0x00u, 0u);
    writeU32(argPtr + 0xc8u, 0x1011c338u);
    callVoid(0x031f9818u, argPtr + 0x04u);

    u32 mult = callU32(0x02485dd8u);
    u8* const checkedOwner = readPtr(self + 0x00u);
    const RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x1011c378u};
    u32 scaledStep = 0u;
    if (checkActorRtti(checkedOwner, kEnemyRtti) && checkedOwner != nullptr) {
        const u32 mode = readU32(checkedOwner + 0xedcu);
        if (mode - 4u < 4u) {
            scaledStep = readU32(readPtr(self + 0x2cu)) * 3u;
            *dmgVal.ptr() = readU32(readPtr(self + 0x24u)) + scaledStep;
        } else if (mode - 8u < 4u) {
            scaledStep = readU32(readPtr(self + 0x2cu)) * 4u;
            *dmgVal.ptr() = readU32(readPtr(self + 0x24u)) + scaledStep;
        } else {
            mult = callU32(0x024865a8u);
            scaledStep = mult * readU32(readPtr(self + 0x2cu));
            *dmgVal.ptr() = readU32(readPtr(self + 0x24u)) + scaledStep;
        }
    } else {
        mult = callU32(0x024865a8u);
        scaledStep = mult * readU32(readPtr(self + 0x2cu));
        *dmgVal.ptr() = readU32(readPtr(self + 0x24u)) + scaledStep;
    }

    writeSafeString(keyStr.ptr()->data(), 0x1011c3e4u);
    callVoid(0x031f9870u, argPtr + 0x04u, dmgVal.ptr(), keyStr.ptr()->data(), 4u, 0u);

    *speedVal.ptr() = readU32(readPtr(self + 0x28u));
    writeSafeString(keyStr.ptr()->data(), 0x1011c3f0u);
    callVoid(0x031f9870u, argPtr + 0x04u, speedVal.ptr(), keyStr.ptr()->data(), 4u, 0u);

    *rangeVal.ptr() = readU32(readPtr(self + 0x20u)) + scaledStep;
    writeSafeString(keyStr.ptr()->data(), 0x1011c408u);
    callVoid(0x031f9870u, argPtr + 0x04u, rangeVal.ptr(), keyStr.ptr()->data(), 4u, 0u);

    writeSafeString(keyStr.ptr()->data(), 0x1011c3fcu);
    callVoid(0x031f9870u, argPtr + 0x04u, readPtr(self + 0x60u), keyStr.ptr()->data(), 0x0cu, 4u);

    u8* const spawned = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x1011c420u),
                                readU32(readGuestPtr(0x10463f6cu) + 0x10u), argPtr, 1u, 0u);
    if (spawned != nullptr) {
        writeSafeString(subKeyStr.ptr()->data(), 0x1011c3dcu);
        callVoid(0x03126e5cu, owner + 0xbf0u, subKeyStr.ptr()->data(), spawned);
        callVoid(0x0378dce8u, self + 0xf0u, spawned, 0u);
        const RttiEntry kBulletRtti{0x10486468u, 0x1048646cu, 0x1011c358u};
        if (checkActorRtti(spawned, kBulletRtti)) {
            writeSafeString(ownerKeyStr.ptr()->data(), 0x1011c3d4u);
            callVoid(0x02002a38u, spawned, readPtr(self + 0x00u), ownerKeyStr.ptr()->data());
        }
    }
}

void reportLinkedActorPosition_02600bcc(u8* self, u32 forceReset) {
    writeU32(self + 0xc8u, 0u);
    u8* const linkPtr = readPtr(self + 0x4cu);
    if (callU32(0x03396390u, linkPtr) != 0u) {
        u8* const actor = readPtr(self + 0x00u);
        const u32 state = callU32(readU32(readPtr(actor + 0xe8u) + 0x2f4u), actor);
        if (forceReset != 0u || state == 2u || state == 3u || readU8(self + 0xccu) != 0u) {
            callVoid(readU32(readPtr(actor + 0xe8u) + 0x2ecu), actor, 4u,
                     readGuestF32(0x100f4710u));
            callVoid(0x02600b40u, self, readGuestF32(0x100f4714u));
        }
    }

    u8* const curActor = readPtr(self + 0x00u);
    writeU32(curActor + 0x364u, readU32(curActor + 0x364u) & 0xfeffffffu);

    botw::GuestLocal<std::array<u8, 0x684u>> paramPack;
    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;

    callVoid(0x0420cbd8u, paramPack.ptr()->data(), 0x20u, 0x34u, 0x02602a10u);
    writeU32(paramPack.ptr()->data() + 0x680u, 0u);

    writeSafeString(keyStr.ptr()->data(), 0x100f4720u);
    callVoid(0x030ec8d0u, paramPack.ptr()->data(), readPtr(self + 0x4cu), keyStr.ptr()->data(),
             0xffffffffu);

    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100f46b0u};
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), readPtr(self + 0x4cu), kActorRtti);

    u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    writeU32(posBuf.ptr()->data() + 0x00u, readU32(mtx + 0x0cu));
    writeU32(posBuf.ptr()->data() + 0x04u, readU32(mtx + 0x1cu));
    writeU32(posBuf.ptr()->data() + 0x08u, readU32(mtx + 0x2cu));

    writeSafeString(keyStr.ptr()->data(), 0x100f472cu);
    callVoid(0x030ec7dcu, paramPack.ptr()->data(), posBuf.ptr()->data(), keyStr.ptr()->data(),
             0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100f4718u), paramPack.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    callVoid(0x0420cd64u, paramPack.ptr()->data(), 0x20u, 0x34u, 0x02602aacu, 0u, 0u);
}

void queryActorSlotPositionInfo_0212c748(u8* self, u8* outInfo) {
    writeU8(outInfo + 0x00u, 0u);

    if (readU8(readPtr(self + 0x38u)) != 0u && readPtr(self + 0x44u) != nullptr) {
        u8* target = callPtr(0x0378de50u, readPtr(self + 0x44u), 0u, 0u);
        const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10028208u};
        target = castActorRtti(target, kActorRtti);
        const RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x10028248u};
        if (checkActorRtti(target, kEnemyRtti) && target != nullptr && target + 0xf04u != nullptr) {
            u8* const slot = callPtr(0x02a205f8u, target + 0xf04u, readU32(readPtr(self + 0x30u)));
            if (callU32(0x0378da88u, slot) != 0u) {
                botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
                initActorBaseLink(linkBuf.ptr()->data());
                resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);
                if (callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
                    u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
                    writeU32(outInfo + 0x10u, readU32(mtx + 0x0cu));
                    writeU32(outInfo + 0x14u, readU32(mtx + 0x1cu));
                    writeU32(outInfo + 0x18u, readU32(mtx + 0x2cu));
                    writeU8(outInfo + 0x00u, 1u);
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }

    u8* const owner = readPtr(self + 0x00u);
    writeU32(outInfo + 0x04u, readU32(owner + 0x204u));
    writeU32(outInfo + 0x08u, readU32(owner + 0x214u));
    writeU32(outInfo + 0x0cu, readU32(owner + 0x224u));

    u8* const basePos = readPtr(self + 0x3cu);
    writeU32(outInfo + 0x1cu, readU32(basePos + 0x00u));
    const f32 posY = readF32(basePos + 0x04u);
    writeF32(outInfo + 0x20u, posY);
    writeU32(outInfo + 0x24u, readU32(basePos + 0x08u));
    writeF32(outInfo + 0x20u, posY + readF32(readPtr(self + 0x18u)));
}

u32 findNextAvailableSlotPosition_021236b4(u8* self, u8* outPos) {
    u8* const linkPtr = readPtr(self + 0x58u);
    if (linkPtr == nullptr) {
        return 0u;
    }

    u8* target = callPtr(0x0378de50u, linkPtr, 0u, 0u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10027714u};
    target = castActorRtti(target, kActorRtti);
    const RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x10027754u};
    if (!checkActorRtti(target, kEnemyRtti) || target == nullptr || target + 0xf04u == nullptr) {
        return 0u;
    }

    const u32 dir = ((readU32(readPtr(self + 0x44u)) & 1u) == 0u) ? 1u : 0xffffffffu;
    const u32 nextIdx = callU32(0x02a206f8u, target + 0xf04u, readU32(self + 0x7cu), dir);
    writeU32(self + 0x7cu, nextIdx);

    u8* slot = target + 0x1030u;
    if (nextIdx < 0x14u) {
        slot += nextIdx * 0x0cu;
    }
    if (callU32(0x0378da88u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);

    if (callU32(0x030e0facu, linkBuf.ptr()->data()) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

void ganonThrowActorRootEnter_02647d90(u8* self) {
    writeU8(self + 0x54u, 0u);
    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x100ff060u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        callVoid(0x02647d70u, self);
        callVoid(0x030ea2e0u, self);
        return;
    }

    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, self + 0x44u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100ff020u};
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);

    if (readU32(linkBuf.ptr()->data() + 0x04u) == 0u ||
        callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
        callVoid(0x02647d70u, self);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    if (readU8(readPtr(self + 0x2cu)) == 0u) {
        callVoid(0x02647d80u, self);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    callVoid(readU32(readPtr(self + 0x0cu) + 0x124u), self);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void spawnSiteBossScaledActor_028ce490(u8* self, u32 spawnMode) {
    u8* const nameStr = readPtr(self + 0x78u);
    if (readU8(nameStr) == readGuestU8(kEmptyStringAddr)) {
        return;
    }

    u32 mult = callU32(0x02485dd8u);
    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x10158b9cu};

    botw::GuestLocal<std::array<u8, 0xccu>> createArg;
    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    botw::GuestLocal<botw::be<u32>> dmgVal;
    botw::GuestLocal<botw::be<u32>> speedVal;

    u8* const argPtr = createArg.ptr()->data();
    if (checkActorRtti(owner, kEnemyRtti) && owner != nullptr) {
        const u32 mode = readU32(owner + 0xedcu);
        if (mode - 4u < 4u) {
            mult = 3u;
        } else if (mode - 8u < 4u) {
            mult = 4u;
        }
    }

    writeU32(argPtr + 0x00u, 0u);
    writeU32(argPtr + 0xc8u, 0x10158b5cu);
    callVoid(0x031f9818u, argPtr + 0x04u);

    *dmgVal.ptr() = readU32(readPtr(self + 0x28u)) + mult * readU32(readPtr(self + 0x2cu));
    writeSafeString(keyStr.ptr()->data(), 0x10158efcu);
    callVoid(0x031f9870u, argPtr + 0x04u, dmgVal.ptr(), keyStr.ptr()->data(), 4u, 0u);

    *speedVal.ptr() = readU32(readPtr(self + 0x24u));
    writeSafeString(keyStr.ptr()->data(), 0x10158f08u);
    callVoid(0x031f9870u, argPtr + 0x04u, speedVal.ptr(), keyStr.ptr()->data(), 4u, 0u);

    writeSafeString(keyStr.ptr()->data(), 0x10158f14u);
    callVoid(0x031f9870u, argPtr + 0x04u, readPtr(self + 0x88u), keyStr.ptr()->data(), 0x0cu, 4u);

    callVoid(readU32(readPtr(self + 0x7cu) + 0x1cu), self + 0x78u);
    u8* const spawned = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), readPtr(self + 0x78u),
                                readU32(readGuestPtr(0x10463f6cu) + 0x10u), argPtr, 1u, 0u);
    if (spawned != nullptr) {
        writeU32(spawned + 0x364u, readU32(spawned + 0x364u) | 0x2000u);
        callVoid(readU32(readPtr(self + 0x0cu) + 0x194u), self, spawned, spawnMode);
    }
}

void eventCheckAndCreateEquipEnter_0219e784(u8* self) {
    u8* const equipMgr = readGuestPtr(0x1046ca84u);
    botw::GuestLocal<botw::be<u32>> foundAddr;
    botw::GuestLocal<std::array<u8, 0x08u>> itemInfo;
    botw::GuestLocal<std::array<u8, 0x08u>> safeStrA;
    botw::GuestLocal<std::array<u8, 0x08u>> safeStrB;
    botw::GuestLocal<std::array<u8, 0x4cu>> fixedStr;

    *foundAddr.ptr() = 0u;
    u32 result = 3u;

    callVoid(readU32(readPtr(self + 0x1cu) + 0x1cu), self + 0x18u);
    callVoid(0x0310f1a0u, equipMgr, foundAddr.ptr(), readPtr(self + 0x18u));

    if (static_cast<u32>(*foundAddr.ptr()) != 0u) {
        writeU32(safeStrA.ptr()->data() + 0x00u, static_cast<u32>(*foundAddr.ptr()));
        writeU32(safeStrA.ptr()->data() + 0x04u, kSafeStringVtable);
        result = callU32(0x0219e298u, self, safeStrA.ptr()->data());
    }

    if (result == 3u) {
        initFixedSafeString64(fixedStr.ptr()->data(), kBufferedSafeStringVtable, 0x1003cd6cu);
        if (callU32(0x0339c5c4u, fixedStr.ptr()->data(), self + 0x18u) != 0u) {
            *foundAddr.ptr() = 0u;
            callVoid(readU32(readPtr(fixedStr.ptr()->data() + 0x04u) + 0x1cu),
                     fixedStr.ptr()->data());
            callVoid(0x0310f1a0u, equipMgr, foundAddr.ptr(),
                     readPtr(fixedStr.ptr()->data() + 0x00u));
            if (static_cast<u32>(*foundAddr.ptr()) != 0u) {
                writeU32(safeStrB.ptr()->data() + 0x00u, static_cast<u32>(*foundAddr.ptr()));
                writeU32(safeStrB.ptr()->data() + 0x04u, kSafeStringVtable);
                result = callU32(0x0219e298u, self, safeStrB.ptr()->data());
            }
        }
    }

    writeU32(itemInfo.ptr()->data() + 0x00u, 0u);
    writeU32(itemInfo.ptr()->data() + 0x04u, 0u);
    callVoid(0x0249cd14u, itemInfo.ptr()->data(), readU32(readPtr(self + 0x14u)),
             readU32(readPtr(self + 0x10u)));

    callVoid(readU32(readPtr(self + 0x1cu) + 0x1cu), self + 0x18u);
    const u32 valA = callU32(0x02b7688cu, readPtr(self + 0x18u));
    const u32 valB = callU32(0x0249c7a8u, itemInfo.ptr()->data());
    u8* const factory = readGuestPtr(0x10463708u);
    if (factory == nullptr || result == 3u) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    if (callU32(0x0219e5f0u, self, result) == 0u) {
        callVoid(0x030ea2ccu, self);
        return;
    }

    callVoid(0x02eb5d38u, readGuestPtr(0x10469978u));
    callVoid(0x02a15bf4u, factory, self + 0x18u, valA + valB, itemInfo.ptr()->data(),
             guestPtr(kEmptyStringFallbackAddr));
    callVoid(0x0219e6b0u, self, result);
}

u32 checkLinkedTargetStateOrDistance_026f8484(u8* self) {
    if (callU32(0x0378db34u, self + 0x104u) == 0u) {
        return 0u;
    }

    bool condA = false;
    u8* const vtbl = readPtr(self + 0x0cu);
    const u32 flagA = callU32(readU32(vtbl + 0x1acu), self);
    if (callU32(0x0294fc84u, readPtr(self + 0x00u), flagA) != 0u &&
        callU32(0x0294fc84u, readPtr(self + 0x00u), readU32(readPtr(self + 0xc0u))) == 0u) {
        condA = true;
    }

    bool condB = false;
    const u32 flagB = callU32(readU32(vtbl + 0x1acu), self);
    if (callU32(0x0294fcb8u, readPtr(self + 0x00u), flagB) != 0u &&
        callU32(0x0294fcb8u, readPtr(self + 0x00u), readU32(readPtr(self + 0xc0u))) == 0u) {
        condB = true;
    }

    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x1011990cu};
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x104u, kActorRtti);

    if (condA && callU32(0x030e6aecu, linkBuf.ptr()->data(), 0xffffffffu) != 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 1u;
    }

    if (condB) {
        const f32 dist = callF32(0x030e6658u, linkBuf.ptr()->data());
        if (!(dist < readF32(readPtr(self + 0xd8u)))) {
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return 1u;
        }
    }

    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

u32 findMatchingTagSlotIndex_02afe550(u8* self, u32 tagA, u32 tagB) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor == nullptr) {
        return 0xffffffffu;
    }

    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x101a9df8u};
    if (!checkActorRtti(actor, kActorRtti) || ((tagB >> 0x1cu) & 1u) != 0u) {
        return 0xffffffffu;
    }

    u8* const subObj = callPtr(readU32(readPtr(actor + 0x0e8u) + 0x3fcu), actor);
    const RttiEntry kSubRtti{0x10486254u, 0x10486510u, 0x101a9e28u};
    if (!checkVptrRtti(subObj, 0x1cu, kSubRtti) || subObj == nullptr) {
        return 0xffffffffu;
    }

    botw::GuestLocal<botw::be<u32>> tagKey;
    botw::GuestLocal<botw::be<u32>> outIdx;
    botw::GuestLocal<std::array<u8, 0x08u>> strA;
    botw::GuestLocal<std::array<u8, 0x08u>> strB;
    botw::GuestLocal<botw::be<f32>> thresholdVal;

    writeSafeString(strA.ptr()->data(), kEmptyStringAddr);
    writeSafeString(strB.ptr()->data(), kEmptyStringAddr);

    *tagKey.ptr() = tagA;
    bool valid = false;
    if (callU32(0x02b7272cu, tagKey.ptr(), strA.ptr()->data()) != 0u) {
        *tagKey.ptr() = tagB;
        if (callU32(0x02b72accu, tagKey.ptr(), strB.ptr()->data()) != 0u) {
            valid = true;
        }
    }
    if (!valid) {
        return 0u;
    }

    *outIdx.ptr() = 0xffffffffu;
    *thresholdVal.ptr() = readGuestF32(0x101a9e78u);
    if (callU32(0x02aea04cu, thresholdVal.ptr(), outIdx.ptr(), actor, strA.ptr()->data(),
                strB.ptr()->data()) != 0u) {
        return static_cast<u32>(*outIdx.ptr());
    }
    return 0xffffffffu;
}

void updateNamedLinkPosition_021801e8(u8* self) {
    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x10037d88u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        return;
    }

    callVoid(readU32(readPtr(self + 0xecu) + 0x1cu), self + 0x0e8u);
    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    writeSafeStringPtr(keyStr.ptr()->data(), readPtr(self + 0x0e8u));
    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, keyStr.ptr()->data());

    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10037d18u};
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);
    callVoid(0x030e0e24u, linkBuf.ptr()->data(), owner + 0x1f8u, 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void enemyChaseShieldEnter_02599a8c(u8* self) {
    u8* const shieldInfo = callPtr(0x0295aac0u, readPtr(self + 0x00u));
    writePtr(self + 0x30u, shieldInfo);
    if (shieldInfo == nullptr) {
        callVoid(0x02598ff8u, self);
        callVoid(0x030ea2e0u, self);
        return;
    }

    if (readPtr(shieldInfo + 0x00u) != nullptr) {
        callVoid(0x03467784u, readPtr(shieldInfo + 0x00u), readGuestF32(0x100e8a74u));
    }

    if (readPtr(self + 0x20u) != nullptr) {
        u8* target = callPtr(0x0378de50u, readPtr(self + 0x20u), 0u, 0u);
        const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100e89b8u};
        target = castActorRtti(target, kActorRtti);
        const RttiEntry kEnemyRtti{0x10486440u, 0x104864a4u, 0x100e89d8u};
        if (checkActorRtti(target, kEnemyRtti) && target != nullptr &&
            callU32(readU32(readPtr(target + 0x0e8u) + 0x4b4u), target) == 0u) {
            if (callU32(0x02599308u, self) == 0u) {
                callVoid(0x02599860u, self);
                return;
            }
            callVoid(0x02598ff8u, self);
            return;
        }
    }

    callVoid(0x02598ff8u, self);
    callVoid(0x025992ccu, self);
}

void wakeOrReleaseLinkedActor_028aa898(u8* self, s32 mode) {
    if (mode == 0 || mode >= 5 || mode == 4) {
        return;
    }

    u8* target = callPtr(0x0378de50u, self + 0x34u, 0u, 0u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10154948u};
    if (!checkActorRtti(target, kActorRtti) || target == nullptr) {
        return;
    }

    u8* resolved = callPtr(0x0378de50u, self + 0x34u, 0u, 0u);
    resolved = castActorRtti(resolved, kActorRtti);
    const RttiEntry kEnemyRtti{0x10486440u, 0x104864a4u, 0x10154968u};
    resolved = castActorRtti(resolved, kEnemyRtti);

    if (callU32(0x0378c788u, self + 0x24u) == 0u) {
        if (resolved != nullptr) {
            callVoid(0x0378a540u, resolved, 0u);
        }
        callVoid(0x0294dd98u, readPtr(self + 0x00u), resolved, 0u);
    } else {
        callVoid(0x0378c980u, self + 0x24u);
        callVoid(0x0294dd98u, readPtr(self + 0x00u), resolved, 0u);
    }
}

void updateTargetLockFlagsAndIndicator_02af8b40(u8* self) {
    u8* const actor = readPtr(self + 0x04u);
    u8* const vtbl = readPtr(actor + 0x0e8u);
    if (callU32(readU32(vtbl + 0x194u), actor) == 0u) {
        writeU8(self + 0x02u, readU8(self + 0x02u) & 0xe7u);
    } else {
        writeU8(self + 0x02u, (readU8(self + 0x02u) & 0xefu) | 8u);
    }
    callVoid(0x02af89b0u, self);

    u8* const subObj = callPtr(readU32(vtbl + 0x30cu), actor);
    if (subObj != nullptr) {
        if ((readU32(subObj + 0x08u) & 1u) != 0u) {
            writeU8(self + 0x02u, readU8(self + 0x02u) | 0x20u);
        } else {
            writeU8(self + 0x02u, readU8(self + 0x02u) & 0xdfu);
        }
    }

    u8* const targetInfo = callPtr(0x02af8948u, self);
    if (targetInfo != nullptr && callU32(0x02ae9f38u, actor, targetInfo) == 0u) {
        const u32 flags = readU32(targetInfo + 0x18u);
        if ((flags & 1u) != 0u || ((flags >> 3u) & 1u) != 0u) {
            writeU8(self + 0x02u, readU8(self + 0x02u) | 0x10u);
        }
        if (callU32(0x02c17e84u, targetInfo, 0x800u) != 0u) {
            const u32 curFlags = readU32(targetInfo + 0x18u);
            if (((curFlags >> 1u) & 1u) == 0u) {
                if ((curFlags & 1u) != 0u || ((curFlags >> 3u) & 1u) != 0u) {
                    callVoid(0x02b6c54cu, actor, targetInfo + 0xbcu, readU32(targetInfo + 0xa4u),
                             1u, readU32(targetInfo + 0xc8u));
                } else {
                    callVoid(0x02b6c710u, actor, targetInfo + 0xbcu, readU32(targetInfo + 0xa4u),
                             0u, readU32(targetInfo + 0xc8u));
                }
            }
        }
    }
}

void triggerNamedLinkAction_025306a0(u8* self) {
    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x100d7578u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        return;
    }

    callVoid(readU32(readPtr(self + 0xb4u) + 0x1cu), self + 0xb0u);
    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    writeSafeStringPtr(keyStr.ptr()->data(), readPtr(self + 0xb0u));
    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, keyStr.ptr()->data());

    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100d7538u};
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);
    callVoid(0x030e0bd0u, linkBuf.ptr()->data(), 0u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 checkPairSlotsAndRegisterTarget_02040068(u8* self, u8* owner, u8* pairObj) {
    if (callU32(0x0203c018u, self + 0x28u, owner, readPtr(pairObj + 0x00u),
                readU32(self + 0x24u)) == 0u ||
        callU32(0x0203c018u, self + 0x58u, owner, readPtr(pairObj + 0x04u),
                readU32(self + 0x24u)) == 0u) {
        return 0u;
    }

    const RttiEntry kSlotRtti{0x10486bb8u, 0x10486bd8u, 0x10007ee4u};
    u8* const ptrA = castVptrRtti(readPtr(pairObj + 0x00u), 0x00u, kSlotRtti);
    u8* const ptrB = castVptrRtti(readPtr(pairObj + 0x04u), 0x00u, kSlotRtti);
    if (ptrA == nullptr || ptrB == nullptr) {
        return 0u;
    }

    const RttiEntry kContainerRtti{0x10486bc0u, 0x10486bdcu, 0x10007f14u};
    if (checkVptrRtti(pairObj, 0x10u, kContainerRtti) && pairObj != nullptr) {
        writePtr(self + 0x88u, callPtr(0x0249b570u, owner, pairObj + 0x14u));
    }
    return 1u;
}

void clearOrInspectOwnerLink_026d094c(u8* self, u8* outFlag) {
    if (readU8(self + 0x20u) == 0u) {
        writeU32(outFlag, 0u);
        return;
    }

    u8* const owner = readPtr(self + 0x08u);
    const RttiEntry kOwnerRtti{0x1048624cu, 0x104864acu, 0x10113138u};
    if (!checkVptrRtti(owner, 0x1cu, kOwnerRtti) || owner == nullptr) {
        return;
    }

    u8* const slot = callPtr(readU32(readPtr(owner + 0x1cu) + 0x124u), owner);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    if (callU32(0x0378da88u, slot) != 0u) {
        const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10113128u};
        resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 tryHandleLinkOrFallback_02af97dc(u8* self, u8* arg) {
    u8* const slot = callPtr(readU32(readPtr(self + 0x1cu) + 0x124u), self);
    if (callU32(0x0378da88u, slot) != 0u) {
        const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x101a97d0u};
        botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
        initActorBaseLink(linkBuf.ptr()->data());
        resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorRtti);
        const u32 handled = callU32(0x02af9670u, self, arg, linkBuf.ptr()->data());
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        if (handled != 0u) {
            return 1u;
        }
    }
    return callU32(readU32(readPtr(self + 0x1cu) + 0xe4u), self, arg);
}

void updateActorMountAndItemFlags_02435cf0(u8* self) {
    callVoid(0x022e78a8u, self);

    u8* const owner = readPtr(self + 0x00u);
    const RttiEntry kOwnerRtti{0x104868f4u, 0x104868f8u, 0x100b4794u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    writeU8(self + 0x84u, 0u);
    writeU8(self + 0x85u, 0u);

    const u32 actorFlags = readU32(owner + 0xb34u);
    if (((actorFlags >> 0x14u) & 1u) != 0u || ((actorFlags >> 0x0eu) & 1u) != 0u) {
        writeU8(self + 0x84u, 1u);
        if (readPtr(self + 0x28u) == nullptr) {
            callVoid(0x030ea2e0u, self);
        }
    }

    u8* const actorVtbl = readPtr(readPtr(self + 0x00u) + 0xe8u);
    if (callPtr(readU32(actorVtbl + 0x414u), readPtr(self + 0x00u)) != nullptr) {
        u8* const subObj = callPtr(readU32(readPtr(readPtr(self + 0x00u) + 0xe8u) + 0x414u),
                                   readPtr(self + 0x00u));
        if ((readU16(subObj + 0x18u) & 1u) != 0u) {
            writeU8(self + 0x84u, 1u);
            if (readPtr(self + 0x28u) == nullptr) {
                callVoid(0x030ea2e0u, self);
            }
        }
    }

    u8* const holder = readPtr(owner + 0x404u);
    if (holder != nullptr && readU8(readPtr(holder + 0x60u)) != readGuestU8(kEmptyStringAddr)) {
        if (readS32(self + 0x24u) == -1) {
            writeU32(owner + 0xb80u, 2u);
        } else {
            writeU32(owner + 0xb80u, 1u);
        }
    }
}

void attachEffectToActorSlot_022b8724(u8* self) {
    u8* const actor = readPtr(self + 0x00u);
    const RttiEntry kActorRtti{0x10486328u, 0x1048632cu, 0x10073888u};
    if (!checkActorRtti(actor, kActorRtti) || actor == nullptr) {
        return;
    }

    u8* const slot = actor + 0x5c4u;
    if (slot == nullptr) {
        return;
    }

    u8* const target = callPtr(0x022b86e8u, self);
    if (target == nullptr) {
        return;
    }

    callVoid(0x0378dc60u, slot, target);
    callVoid(readU32(readPtr(actor + 0x5d8u) + 0x54u), slot, slot);
    callVoid(readU32(readPtr(self + 0x3cu) + 0x1cu), self + 0x38u);

    writeU16(actor + 0x5e2u, 0xffffu);
    writeU16(actor + 0x5e0u, 0xffffu);
    writeU32(actor + 0x5dcu, readU32(self + 0x38u));

    botw::GuestLocal<std::array<u8, 0x0cu>> posVec;
    botw::GuestLocal<std::array<u8, 0x0cu>> rotVec;
    const f32 scale = readGuestF32(0x10073aa4u);
    writeF32(posVec.ptr()->data() + 0x00u, readF32(readPtr(self + 0x10u)) * scale);
    writeF32(posVec.ptr()->data() + 0x04u, readF32(readPtr(self + 0x14u)) * scale);
    writeF32(posVec.ptr()->data() + 0x08u, readF32(readPtr(self + 0x18u)) * scale);

    writeU32(rotVec.ptr()->data() + 0x00u, readU32(readPtr(self + 0x1cu)));
    writeU32(rotVec.ptr()->data() + 0x04u, readU32(readPtr(self + 0x20u)));
    writeU32(rotVec.ptr()->data() + 0x08u, readU32(readPtr(self + 0x24u)));

    callVoid(0x02000afcu, actor + 0x600u, posVec.ptr()->data(), rotVec.ptr()->data());
    if (readPtr(actor + 0x328u) == nullptr) {
        callVoid(0x03798804u, actor, slot);
    }
}

void setupActorModelAndFinish_0245ac58(u8* self) {
    u8* const modelObj = callPtr(0x037966a8u, readPtr(self + 0x00u));
    if (modelObj == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    u8* const asMgr = readPtr(readPtr(self + 0x00u) + 0x394u);
    botw::GuestLocal<std::array<u8, 0x08u>> animName;
    botw::GuestLocal<std::array<u8, 0x08u>> animParam;
    writeSafeString(animName.ptr()->data(), kEmptyStringAddr);

    if (callU32(0x02953354u, readPtr(self + 0x00u), 0x2fu, animName.ptr()->data(), 0u, 0u) != 0u) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x104u), self, animName.ptr()->data());
    }

    writeU32(animParam.ptr()->data() + 0x00u, readGuestU32(0x100ba920u));
    writeU32(animParam.ptr()->data() + 0x04u, readGuestU32(0x100ba924u));
    if (callU32(0x0370f324u, asMgr, 0x2fu, 0u, 0u, 0u, animParam.ptr()->data(), 1u) == 0u) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x114u), self, modelObj);
    } else {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x10cu), self, modelObj);
    }

    if (callU32(0x03794838u, self, 0u, 0u) != 0u) {
        callVoid(0x030ea2ccu, self);
    }
    callVoid(0x02b2586cu, self + 0x4cu, readPtr(self + 0x00u));
}

void checkAndResetStateFlag_027fd888(u8* self, u8* outFlag, u32 unused2, u32 unused3, u32 unused4,
                                     u8* stateIdxPtr, u8* extraObj) {
    (void)unused2;
    (void)unused3;
    (void)unused4;
    if (readS32(stateIdxPtr) == -1) {
        return;
    }

    u8* const owner = readPtr(self + 0x08u);
    const RttiEntry kOwnerRtti{0x1048624cu, 0x104864acu, 0x101397d4u};
    if (!checkVptrRtti(owner, 0x1cu, kOwnerRtti) || owner == nullptr) {
        return;
    }

    u8* const slot = callPtr(readU32(readPtr(owner + 0x1cu) + 0x124u), owner);
    if (callU32(0x0378da88u, slot) == 0u) {
        return;
    }

    if ((callU32(0x0339822cu, slot) != 0u && callU32(0x0339843cu, slot) == 0u) ||
        (callU32(0x033983e0u, readU32(self + 0x14u)) != 0u && callU32(0x0339843cu, slot) != 0u)) {
        writeU32(outFlag, 0u);
        writeU32(stateIdxPtr, 0xffffffffu);
        const RttiEntry kExtraRtti{0x10486258u, 0x10486b80u, 0x101397f4u};
        if (checkVptrRtti(extraObj, 0x00u, kExtraRtti) && extraObj != nullptr) {
            writeU32(extraObj + 0x04u, 0u);
        }
    }
}

u32 getRelatedDerivedValue_0226c88c(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (actor == nullptr) {
        return 0u;
    }

    const RttiEntry kDerivedRtti{0x10486c00u, 0x10486bfcu, 0x10067be4u};
    if (checkActorRtti(actor, kDerivedRtti)) {
        return readU32(actor + 0xf3cu);
    }

    u8* const related = callPtr(0x0378af6cu, actor);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10067ba4u};
    if (checkActorRtti(related, kActorRtti) && related != nullptr &&
        checkActorRtti(related, kDerivedRtti)) {
        return readU32(related + 0xf3cu);
    }
    return 0u;
}

void applyActorActionMode_02334c7c(u8* self) {
    if (readU8(self + 0x3du) != 0u) {
        return;
    }

    const s32 mode = readS32(self + 0x20u);
    const RttiEntry kActorRtti{0x104868f4u, 0x104868f8u, 0x100879a4u};
    if (mode == 1 || mode == 6) {
        u8* const actor = readPtr(self + 0x00u);
        if (checkActorRtti(actor, kActorRtti) && actor != nullptr) {
            callVoid(0x0202c208u, actor, 1u, 1u, guestPtr(kZeroVec3Addr), 0u,
                     guestPtr(kZeroVec3Addr));
            writeU8(self + 0x3du, 1u);
            return;
        }
    } else if (mode == 4 && readU8(self + 0x3cu) == 0u) {
        u8* const actor = readPtr(self + 0x00u);
        if (checkActorRtti(actor, kActorRtti) && actor != nullptr) {
            callVoid(0x0202c208u, actor, 1u, 2u, guestPtr(kZeroVec3Addr), self + 0x30u,
                     guestPtr(kZeroVec3Addr));
        }
    }
    writeU8(self + 0x3du, 1u);
}

u32 checkSubActorConditionNine_02194190(u8* self) {
    u8* const subObj = readPtr(readPtr(self + 0x38u));
    const RttiEntry kSubRtti{0x10488270u, 0x1048826cu, 0x1003b1a0u};
    if (!checkVptrRtti(subObj, 0x00u, kSubRtti) || subObj == nullptr || subObj + 0x04u == nullptr) {
        return 0u;
    }

    u8* actor = readPtr(self + 0x00u);
    const RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x1003b170u};
    actor = castActorRtti(actor, kActorRtti);

    if (callU32(0x0378c788u, subObj + 0x04u) != 0u && actor != nullptr &&
        readS32(actor + 0x768u) == 9 &&
        callU32(readU32(readPtr(actor + 0x0e8u) + 0x6b4u), actor) == 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkActorFlagAndName_020063d0(u8* self, u8* outParam) {
    u8* actor = readPtr(self + 0x04u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    if (actor != nullptr) {
        actor = castActorRtti(actor, kActorRtti);
    }

    const RttiEntry kFieldRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};
    if (checkActorRtti(actor, kFieldRtti) && actor != nullptr) {
        botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
        writeSafeString(keyStr.ptr()->data(), 0x10001af0u);
        callVoid(0x030e3a98u, self, 0u, keyStr.ptr()->data());
        if (((readU16(actor + 0x90cu) >> 7u) & 1u) != 0u) {
            return callU32(0x030dff10u, outParam, actor + 0x7d8u);
        }
    }
    return 0u;
}

void enemyTreeWeaponSearchOrBattleEnter_025fbde8(u8* self) {
    u8* const ownerInit = readPtr(self + 0x00u);
    if (callU32(readU32(readPtr(ownerInit + 0x0e8u) + 0x16cu), ownerInit) != 0u) {
        u8* const owner = readPtr(self + 0x00u);
        const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x100f39d8u};
        if (checkActorRtti(owner, kOwnerRtti) && owner != nullptr) {
            writeU8(self + 0x38u, 0u);
            writeU8(self + 0x39u, 0u);
            if (callU32(0x025fb5e8u, self) != 0u && callU32(0x025fb6d8u, self) != 0u) {
                if (readU8(self + 0x38u) != 0u) {
                    callVoid(0x025fbbe8u, self);
                    return;
                }
                if (readU8(self + 0x39u) != 0u) {
                    callVoid(0x025fbc90u, self);
                    return;
                }
            }
            callVoid(0x025fbd38u, self);
            return;
        }
    }
    callVoid(0x030ea2e0u, self);
}

u32 handleAlertAndWakeMessage_025b84a0(u8* self, u8* msg) {
    u8* const msgTypePtr = callPtr(readU32(readPtr(msg + 0x00u) + 0x24u), msg);
    if (readU32(msgTypePtr) != 0x8000002u) {
        return 0u;
    }

    u8* sender = callPtr(0x0378af6cu, readPtr(self + 0x00u));
    const RttiEntry kSenderRtti{0x10486320u, 0x10486324u, 0x100ec504u};
    sender = castActorRtti(sender, kSenderRtti);

    u8* const actor = readPtr(self + 0x00u);
    callVoid(0x0378b1f0u, actor, 0u);

    botw::GuestLocal<std::array<u8, 0x08u>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x100ec58cu);
    if (callU32(0x037b82e8u, self, keyStr.ptr()->data()) != 0u) {
        u8* const subObj = readPtr(actor + 0x3a0u);
        if (subObj != nullptr) {
            writeU32(subObj + 0x10u, readU32(subObj + 0x10u) | 0x800u);
        }
        callVoid(0x025b7c94u, self, guestPtr(kZeroVec3Addr), sender != nullptr ? 1u : 0u);
    }
    return 1u;
}

void createAndAttachSubProjectile_022bf96c(u8* self) {
    u8* const owner = readPtr(self + 0x00u);
    u8* const nameStr = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);

    u8* const spawned =
        callPtr(0x037a7f44u, owner, readPtr(nameStr + 0x00u), guestPtr(0x10074418u));
    if (spawned == nullptr) {
        return;
    }

    callVoid(0x03486cd4u, spawned, readPtr(self + 0x00u) + 0x1f8u, 1u);
    callVoid(0x02c199ecu, spawned, 0u);
    callVoid(0x02c19d74u, spawned, readPtr(self + 0x00u), 0u);
    const u32 boneHandle = callU32(0x02c199c0u, readPtr(self + 0x00u));

    u8* const paramContainer = readPtr(readPtr(readPtr(self + 0x00u) + 0x39cu) + 0x78u);
    const u32 count = readU32(paramContainer + 0x240u);
    u8* slotA = readPtr(paramContainer + 0x244u);
    if (count > 8u) {
        slotA += 8u * 4u;
    }
    u8* slotB = readPtr(paramContainer + 0x244u);
    if (readU32(paramContainer + 0x240u) > 8u) {
        slotB += 8u * 4u;
    }

    callVoid(0x02c14f90u, boneHandle, 0x2000u, 0x4001u, readU32(readPtr(slotA) + 0x2cu),
             readU32(readPtr(slotB) + 0x3cu), readGuestF32(0x1007438cu));

    u8* const curActor = readPtr(self + 0x00u);
    u8* const subObj = callPtr(readU32(readPtr(curActor + 0x0e8u) + 0x30cu), curActor);
    if (subObj != nullptr) {
        writeU8(self + 0x59u, static_cast<u8>((readU32(subObj + 0x08u) >> 6u) & 1u));
        callVoid(0x031983c8u, subObj, 1u);
    }
}

u8* getLinkedSubActor_0247f4c8(u8* self) {
    u8* const owner = readPtr(self + 0x04u);
    const RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x100c1014u};
    if (!checkActorRtti(owner, kOwnerRtti) || owner == nullptr) {
        return nullptr;
    }

    u8* subActor = callPtr(0x0378de50u, owner + 0xc1cu, 0u, 0u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100c0fe4u};
    subActor = castActorRtti(subActor, kActorRtti);
    const RttiEntry kSubRtti{0x10486894u, 0x10486890u, 0x100c0ff4u};
    if (checkActorRtti(subActor, kSubRtti)) {
        return subActor;
    }
    return nullptr;
}

u32 checkAttachedObjectFlag_024b4348(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    const RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    if (actor != nullptr) {
        actor = castActorRtti(actor, kActorRtti);
    }

    const RttiEntry kEnemyRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    if (checkActorRtti(actor, kEnemyRtti) && actor != nullptr) {
        u8* const subObj = callPtr(readU32(readPtr(actor + 0x0e8u) + 0x30cu), actor);
        if (subObj != nullptr) {
            u32 res = 0u;
            if (((readU32(readPtr(subObj + 0x14u) + 0x19cu) >> 3u) & 1u) != 0u &&
                ((readU8(subObj + 0x86u) >> 2u) & 1u) != 1u && callU32(0x031983b0u, subObj) == 0u) {
                res = 1u;
            }
            return res;
        }
    }
    return 0u;
}

} // namespace uking

BOTW_EXPORT(0x02040db4, &uking::destroyActorDerived_02040db4);
BOTW_EXPORT(0x02717630, &uking::spawnProjectileFromParams_02717630);
BOTW_EXPORT(0x02600bcc, &uking::reportLinkedActorPosition_02600bcc);
BOTW_EXPORT(0x0212c748, &uking::queryActorSlotPositionInfo_0212c748);
BOTW_EXPORT(0x021236b4, &uking::findNextAvailableSlotPosition_021236b4);
BOTW_EXPORT(0x02647d90, &uking::ganonThrowActorRootEnter_02647d90);
BOTW_EXPORT(0x028ce490, &uking::spawnSiteBossScaledActor_028ce490);
BOTW_EXPORT(0x0219e784, &uking::eventCheckAndCreateEquipEnter_0219e784);
BOTW_EXPORT(0x026f8484, &uking::checkLinkedTargetStateOrDistance_026f8484);
BOTW_EXPORT(0x02afe550, &uking::findMatchingTagSlotIndex_02afe550);
BOTW_EXPORT(0x021801e8, &uking::updateNamedLinkPosition_021801e8);
BOTW_EXPORT(0x02599a8c, &uking::enemyChaseShieldEnter_02599a8c);
BOTW_EXPORT(0x028aa898, &uking::wakeOrReleaseLinkedActor_028aa898);
BOTW_EXPORT(0x02af8b40, &uking::updateTargetLockFlagsAndIndicator_02af8b40);
BOTW_EXPORT(0x025306a0, &uking::triggerNamedLinkAction_025306a0);
BOTW_EXPORT(0x02040068, &uking::checkPairSlotsAndRegisterTarget_02040068);
BOTW_EXPORT(0x026d094c, &uking::clearOrInspectOwnerLink_026d094c);
BOTW_EXPORT(0x02af97dc, &uking::tryHandleLinkOrFallback_02af97dc);
BOTW_EXPORT(0x02435cf0, &uking::updateActorMountAndItemFlags_02435cf0);
BOTW_EXPORT(0x022b8724, &uking::attachEffectToActorSlot_022b8724);
BOTW_EXPORT(0x0245ac58, &uking::setupActorModelAndFinish_0245ac58);
BOTW_EXPORT(0x027fd888, &uking::checkAndResetStateFlag_027fd888);
BOTW_EXPORT(0x0226c88c, &uking::getRelatedDerivedValue_0226c88c);
BOTW_EXPORT(0x02334c7c, &uking::applyActorActionMode_02334c7c);
BOTW_EXPORT(0x02194190, &uking::checkSubActorConditionNine_02194190);
BOTW_EXPORT(0x020063d0, &uking::checkActorFlagAndName_020063d0);
BOTW_EXPORT(0x025fbde8, &uking::enemyTreeWeaponSearchOrBattleEnter_025fbde8);
BOTW_EXPORT(0x025b84a0, &uking::handleAlertAndWakeMessage_025b84a0);
BOTW_EXPORT(0x022bf96c, &uking::createAndAttachSubProjectile_022bf96c);
BOTW_EXPORT(0x0247f4c8, &uking::getLinkedSubActor_0247f4c8);
BOTW_EXPORT(0x024b4348, &uking::checkAttachedObjectFlag_024b4348);
