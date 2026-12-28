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
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;

struct [[maybe_unused]] RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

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

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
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
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline s32 ppcFloatToU32Index(f32 value, f32 biasThreshold) {
    if (biasThreshold <= value) {
        return static_cast<s32>(value - biasThreshold) - static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline u32 ppcFloorF32AsU32(f32 value, f32 zeroVal, u32 biasDoubleAddr) {
    u32 truncated = static_cast<u32>(static_cast<s32>(value));
    if (ppcS32BiasToF32(truncated, biasDoubleAddr) != value && value < zeroVal) {
        truncated -= 1u;
    }
    return truncated;
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLinkLazy(u8* linkBuf, const u8* handleSlot,
                                                     u32 rttiVtblAddr) {
    initActorBaseLink(linkBuf);
    u32 ok = 0u;
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, nullptr);
        return 0u;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (actor != nullptr) {
        const RttiEntry rtti{0x10485cd8u, 0x10485cdcu, rttiVtblAddr};
        const u8* const rttiSlot = getRttiSlot(rtti);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline u8* resolveActorBaseLinkPtrLazy(u8* linkBuf, const u8* handleSlot,
                                                        u32 rttiVtblAddr) {
    initActorBaseLink(linkBuf);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, nullptr);
        return nullptr;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    u8* resolved = nullptr;
    if (actor != nullptr) {
        const RttiEntry rtti{0x10485cd8u, 0x10485cdcu, rttiVtblAddr};
        const u8* const rttiSlot = getRttiSlot(rtti);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
            actor = nullptr;
        }
        resolved = callPtr(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return resolved;
}

[[maybe_unused]] inline u8* getAsSlotPtr(u8* asCtrl, u32 slotIndex) {
    u32 slotAddr = readU32(asCtrl + 0x98u);
    if (slotIndex < readU32(asCtrl + 0x94u)) {
        slotAddr += slotIndex * 0x34u;
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline bool hasValidBonePair(const u8* bonePairBuf) {
    return readS16(bonePairBuf + 0x00u) != -1 && readS16(bonePairBuf + 0x02u) != -1;
}

} // namespace

namespace uking {

// 0x027cd2d0: uking::ai::NPCTravel::enter_

// 0x024bae68
void updateActorAreaCheck_024bae68(u8* self) {
    const f32 threshold = readGuestF32(0x100c603cu);
    if (threshold < readF32(self + 0xf24u)) {
        return;
    }
    if (threshold < readF32(self + 0xf30u)) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> posVec;
    copyActorPos(posVec.ptr()->data(), self);

    botw::GuestLocal<std::array<u8, 0x08>> areaMaskBuf;
    u8* const mgr = readGuestPtr(0x1046d688u);
    if ((readU32(mgr + 0xd0u) & 6u) == 6u &&
        callU32(0x032980c8u, mgr, areaMaskBuf.ptr()->data(), 1u, readU32(self + 0xfdcu),
                posVec.ptr()->data()) != 0u) {
        const f32 posX = readF32(posVec.ptr()->data() + 0x00u);
        const f32 posZ = readF32(posVec.ptr()->data() + 0x08u);
        const f32 minAbs = readGuestF32(0x100c60b4u);
        const f32 gridSize = readGuestF32(0x100c60b0u);
        const f32 zeroVal = readGuestF32(0x100c600cu);
        const f32 biasThresh = readGuestF32(0x100c60b8u);

        f32 scaledX = zeroVal;
        if (minAbs < std::fabs(posX)) {
            scaledX = posX / gridSize;
        }
        f32 scaledZ = zeroVal;
        if (minAbs < std::fabs(posZ)) {
            scaledZ = posZ / gridSize;
        }

        const u32 floorX = ppcFloorF32AsU32(scaledX, zeroVal, 0x100c6010u);
        const f32 fracX = (scaledX - ppcS32BiasToF32(floorX, 0x100c6010u)) * gridSize;
        const s32 cellX = ppcFloatToU32Index(fracX, biasThresh);

        const u32 floorZ = ppcFloorF32AsU32(scaledZ, zeroVal, 0x100c6010u);
        const f32 fracZ = (scaledZ - ppcS32BiasToF32(floorZ, 0x100c6010u)) * gridSize;
        const s32 cellZ = ppcFloatToU32Index(fracZ, biasThresh);

        const u32 bitShift = static_cast<u32>(cellX + cellZ * 5) & 0x3fu;
        const u32 bitMask = static_cast<u32>(static_cast<u64>(1u) << bitShift);
        if ((readU32(areaMaskBuf.ptr()->data()) & bitMask) == 0u) {
            return;
        }
    }

    u8* const param78 = readPtr(readPtr(self + 0x39cu) + 0x78u);
    u8* slotPtr = readPtr(param78 + 0x244u);
    if (0x49u < readU32(param78 + 0x240u)) {
        slotPtr += 0x49u * 4u;
    }

    if (readPtr(slotPtr) != nullptr && readU8(self + 0x437u) == 0u &&
        callU32(0x037966a8u, self) != 0u) {
        u8* const subObj = callPtr(0x037966a8u, self);
        if (callU32(0x0344a570u, subObj) != 0u) {
            writeU32(areaMaskBuf.ptr()->data() + 0x04u, 9u);
            callVoid(0x024b7c10u, self, areaMaskBuf.ptr()->data() + 0x04u);
            writeU32(self + 0xff4u, readU32(self + 0xfe8u));
            writeU32(self + 0xff8u, readU32(self + 0xfecu));
            writeU32(self + 0xffcu, readU32(self + 0xff0u));
            writeU32(self + 0xfe8u, readU32(posVec.ptr()->data() + 0x00u));
            writeU32(self + 0xfecu, readU32(posVec.ptr()->data() + 0x04u));
            writeU32(self + 0xff0u, readU32(posVec.ptr()->data() + 0x08u));
        }
    }
}

// 0x0269ff10

// 0x025fdcf8: uking::ai::EnemyVacuumWeaponTypeSelect::enter_
void enemyVacuumWeaponTypeSelectEnter_025fdcf8(u8* self, u8* params) {
    u8* const actor = readPtr(self);
    u8* const mgr = callPtr(readU32(readPtr(actor + 0xe8u) + 0x32cu), actor);
    if (mgr != nullptr) {
        u8* const handleSlot = callPtr(0x031271f0u, mgr, self + 0x20u);
        if (callU32(0x0378da88u, handleSlot) != 0u && callU32(0x033976b4u, handleSlot) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
            resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x100f4148u);

            u8* const linkedActor = callPtr(0x030e15b8u, linkBuf.ptr()->data());
            if (linkedActor != nullptr) {
                u8* slotPtr = readPtr(linkedActor + 0x244u);
                if (9u < readU32(linkedActor + 0x240u)) {
                    slotPtr += 9u * 4u;
                }
                if (readU8(readPtr(slotPtr) + 0x8cu) != 0u) {
                    callVoid(0x037b8284u, self, guestPtr(0x100f4174u), params);
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return;
                }
            }

            const u32 weaponType = callU32(0x024b3850u, linkBuf.ptr()->data());
            if (weaponType < 2u) {
                if (weaponType == 0u) {
                    callVoid(0x037b8284u, self, guestPtr(0x100f4164u), params);
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return;
                }
                if (weaponType == 1u) {
                    callVoid(0x037b8284u, self, guestPtr(0x100f416cu), params);
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return;
                }
            }
            if (weaponType < 3u) {
                callVoid(0x037b8284u, self, guestPtr(0x100f4158u), params);
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return;
            }
            if (weaponType == 3u) {
                callVoid(0x037b8284u, self, guestPtr(0x100f415cu), params);
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return;
            }
            if (weaponType == 4u) {
                callVoid(0x037b8284u, self, guestPtr(0x100f4160u), params);
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return;
            }

            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    callVoid(0x037b8284u, self, guestPtr(0x100f4184u), params);
}

// 0x02586cc4: uking::ai::DungeonRotateTag3D::calc_

// 0x024984f8

// 0x025b6424

// 0x0239adc0
void sendLinkStateMessage_0239adc0(u8* self) {
    u8* const actor = readPtr(self);
    const u32 mode = readU32(readPtr(self + 0x14u));
    if (mode == 0u) {
        if (callU32(0x0378da88u, self + 0x18u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
            resolveActorBaseLinkLazy(linkBuf.ptr()->data(), self + 0x18u, 0x10098d78u);
            if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr) {
                botw::GuestLocal<std::array<u8, 0x04>> msgId;
                writeU32(msgId.ptr()->data(), 0x08000004u);
                u8* const target = callPtr(0x030e0414u, linkBuf.ptr()->data());
                callVoid(0x03799f3cu, actor, target, msgId.ptr()->data(), nullptr, 1u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    } else if (mode == 2u) {
        if (callU32(0x0378da88u, self + 0x18u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
            resolveActorBaseLinkLazy(linkBuf.ptr()->data(), self + 0x18u, 0x10098d78u);
            if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr) {
                botw::GuestLocal<std::array<u8, 0x04>> msgId;
                writeU32(msgId.ptr()->data(), 0x08000046u);
                u8* const target = callPtr(0x030e0414u, linkBuf.ptr()->data());
                callVoid(0x03799f3cu, actor, target, msgId.ptr()->data(), nullptr, 1u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
}

// 0x026f9a44

// 0x02039c8c
u32 initEffectLinkPair_02039c8c(u8* self, u8* owner, u8* desc) {
    const RttiEntry descRtti{0x10486b6cu, 0x10486b94u, 0x100079dcu};
    const u8* const rttiSlot = getRttiSlot(descRtti);
    if (desc == nullptr || callU32(readU32(readPtr(desc + 0x10u) + 0x0cu), desc, rttiSlot) == 0u ||
        desc == nullptr) {
        return 0u;
    }

    if (callU32(0x0203c018u, self + 0x28u, owner, readU32(desc + 0x00u), readU32(self + 0x24u)) ==
        0u) {
        return 0u;
    }
    if (callU32(0x0203c018u, self + 0x70u, owner, readU32(desc + 0x04u), readU32(self + 0x24u)) ==
        0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> paramA;
    writeU32(paramA.ptr()->data() + 0x08u, readGuestU32(0x100079ecu));
    writeU32(paramA.ptr()->data() + 0x0cu, readGuestU32(0x100079f0u));
    writeU32(paramA.ptr()->data() + 0x04u, 0u);
    writeU32(paramA.ptr()->data() + 0x00u, readU32(desc + 0x08u));
    callVoid(readU32(readPtr(desc + 0x20u) + 0x1cu), desc + 0x1cu);
    writeU32(paramA.ptr()->data() + 0x04u, readU32(desc + 0x1cu));
    writeU32(paramA.ptr()->data() + 0x08u, readU32(desc + 0x14u));

    u8* const objA = callPtr(0x03462cecu, paramA.ptr()->data(), owner);
    writePtr(self + 0xb8u, objA);
    if (objA == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x30>> paramB;
    botw::GuestLocal<std::array<u8, 0x08>> tempStr;
    u8* const b = paramB.ptr()->data();

    writeU32(b + 0x00u, 0u);
    writeSafeString(b + 0x04u, kEmptyStringAddr);
    writeSafeString(b + 0x0cu, kEmptyStringAddr);
    writeSafeString(b + 0x14u, kEmptyStringAddr);
    writeU8(b + 0x20u, 1u);
    writeU32(b + 0x24u, readGuestU32(0x100079f4u));
    writeU32(b + 0x28u, readGuestU32(0x100079f8u));
    writeU32(b + 0x2cu, readGuestU32(0x100079fcu));
    writeU32(b + 0x1cu, readGuestU32(0x10007a00u));

    writeSafeString(tempStr.ptr()->data(), 0x10007a04u);
    callVoid(0x030b0cb8u, b + 0x0cu, tempStr.ptr()->data());
    writeSafeString(tempStr.ptr()->data(), 0x10007a0cu);
    callVoid(0x030b0cb8u, b + 0x14u, tempStr.ptr()->data());

    writeU32(b + 0x00u, readU32(desc + 0x08u));
    writeSafeString(tempStr.ptr()->data(), readU32(desc + 0x0cu));
    callVoid(0x030b0cb8u, b + 0x04u, tempStr.ptr()->data());
    writeU8(b + 0x20u, readU8(desc + 0x18u));

    u8* const objB = callPtr(0x0249b570u, owner, b);
    writePtr(self + 0xbcu, objB);
    return objB != nullptr ? 1u : 0u;
}

// 0x028d3c18: uking::ai::SiteBossSpearRoot::~SiteBossSpearRoot
void siteBossSpearRootDtor_028d3c18(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x10159cc8u);
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x10159b08u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor != nullptr &&
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u &&
        actor != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
        botw::GuestLocal<std::array<u8, 0x08>> keyStr;
        writeSafeString(keyStr.ptr()->data(), 0x10159b28u);
        u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr.ptr()->data());
        resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x10159ac8u);
        if (callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
            callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
        }
        writeSafeString(keyStr.ptr()->data(), 0x10159b28u);
        callVoid(0x03126cb0u, actor + 0xbf0u, keyStr.ptr()->data());
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    }

    const u32 selfGuest = toGuestAddr(self);
    if (selfGuest + 0x200u != 0u) {
        callVoid(0x039883bcu, self + 0x218u, 2u);
    }
    if (selfGuest + 0x18cu != 0u) {
        callVoid(0x039883bcu, self + 0x1a4u, 2u);
    }
    if (selfGuest + 0x118u != 0u) {
        callVoid(0x039883bcu, self + 0x130u, 2u);
    }
    if (selfGuest + 0x0a4u != 0u) {
        callVoid(0x039883bcu, self + 0x0bcu, 2u);
    }

    callVoid(0x028c5388u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

// 0x02709e60
u32 checkLinkedActorDist_02709e60(u8* self, u8* handleSlot) {
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x1011ae08u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x1011adb8u);

    u8* const targetMtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    botw::GuestLocal<std::array<u8, 0x0c>> targetPos;
    writeU32(targetPos.ptr()->data() + 0x00u, readU32(targetMtx + 0x0cu));
    writeU32(targetPos.ptr()->data() + 0x04u, readU32(targetMtx + 0x1cu));
    writeU32(targetPos.ptr()->data() + 0x08u, readU32(targetMtx + 0x2cu));

    botw::GuestLocal<std::array<u8, 0x0c>> selfPos;
    copyActorPos(selfPos.ptr()->data(), actor);

    u8* const targetInfo = callPtr(0x0294e940u, readPtr(self));
    const u32 result = callU32(0x02019bf8u, readF32(readPtr(self + 0x50u)), actor,
                               targetPos.ptr()->data(), selfPos.ptr()->data(), targetInfo);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

// 0x020a7bdc
void updatePlayerActions_020a7bdc(u8* self) {
    callVoid(0x02af5bd4u, self);
    if (callU32(0x03486e00u, readPtr(self + 0x7f4u)) != 0u) {
        callVoid(0x0209da34u, self);
        callVoid(0x0209e254u, self);
    }
    if (readU8(self + 0xb70u) != 0u) {
        writeU8(self + 0xb70u, 0u);
        callVoid(0x0209bcb0u, self);
    }
    const u32 flags = readU32(self + 0xb7cu);
    if ((flags & 0x100000u) == 0u && (flags & 0x400000u) == 0u) {
        botw::GuestLocal<std::array<u8, 0x08>> actionCtx;
        writeU32(actionCtx.ptr()->data() + 0x00u, 0u);
        writeU32(actionCtx.ptr()->data() + 0x04u, 0u);

        callVoid(0x0209f388u, self, actionCtx.ptr()->data());
        callVoid(0x0209f484u, self);
        callVoid(0x0209f78cu, self);
        callVoid(0x020a020cu, self);
        callVoid(0x020a0300u, self);
        callVoid(0x020a078cu, self);
        callVoid(0x020a0798u, self);
        callVoid(0x020a0cd4u, self);
        callVoid(0x020a1384u, self);
        callVoid(0x020a1714u, self);
        callVoid(0x020a17b0u, self);
        callVoid(0x020a1c2cu, self, actionCtx.ptr()->data());
        callVoid(0x020a2834u, self);
        callVoid(0x020a3440u, self);
        callVoid(0x020a37c4u, self);
        callVoid(0x020a4290u, self);
        callVoid(0x020a46a8u, self);
        callVoid(0x020a5a80u, self);
        callVoid(0x020a65dcu, self);
        callVoid(0x020a6628u, self);
        callVoid(0x020a6bc8u, self);
        callVoid(0x020a6c0cu, self);
        callVoid(0x020a6e2cu, self);
        callVoid(0x020a71e8u, self);
        if (callU32(0x0209c874u, self) != 0u) {
            callVoid(0x020a725cu, self);
        }

        u8* const ctrl = readPtr(self + 0x1018u);
        if ((readU32(ctrl + 0x08u) & 0x28u) == 0u) {
            writeU32(self + 0xb78u, readU32(self + 0xb78u) & 0xfffffeffu);
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu));
            callVoid(readU32(readPtr(ctrl + 0x24u) + 0x2cu), ctrl);
        } else {
            writeU32(self + 0xb78u, readU32(self + 0xb78u) | 0x100u);
            callVoid(readU32(readPtr(ctrl + 0x24u) + 0x2cu), ctrl);
        }

        const u32 postFlags = readU32(self + 0xb7cu);
        if ((postFlags & 1u) != 0u && (postFlags & 0x1000000u) == 0u) {
            callVoid(0x03488aecu, readPtr(self + 0x7f4u), self + 0xcd0u);
        }
        callVoid(0x020a7668u, self);
        callVoid(0x03467784u, readGuestF32(0x1001349cu), readPtr(self + 0x101cu));
    }
}

// 0x027f8788
u32 checkWeaponActorValid_027f8788(u8* self, u8* itemInfo) {
    const RttiEntry itemRtti{0x104865b4u, 0x10486c48u, 0x10138cc8u};
    const u8* const rttiSlot = getRttiSlot(itemRtti);
    if (itemInfo == nullptr ||
        callU32(readU32(readPtr(itemInfo) + 0x0cu), itemInfo, rttiSlot) == 0u ||
        itemInfo == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    u8* const handleSlot = itemInfo + 0x04u;
    u32 result = 0u;
    u32 linked = 0u;

    if (readS32(itemInfo + 0x08u) == -1) {
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), nullptr);
        result = (readU32(itemInfo + 0x34u) & 0x1c30u) != 0u ? 1u : 0u;
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return result;
    }

    const u32 mgrId = readU32(handleSlot);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor = callPtr(0x0378d8dcu, mgrId, readU32(itemInfo + 0x08u), readU8(itemInfo + 0x0cu));
    if (actor != nullptr) {
        const RttiEntry actorRtti{0x10485cd8u, 0x10485cdcu, 0x10138c50u};
        const u8* const actorRttiSlot = getRttiSlot(actorRtti);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, actorRttiSlot) == 0u) {
            actor = nullptr;
        }
        linked = callU32(0x031f9dc0u, linkBuf.ptr()->data(), actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    if (linked != 0u) {
        const u32 flagA = (callU32(0x0339395cu, linkBuf.ptr()->data()) ^ 1u) & 1u;
        u32 flagB = 0u;
        if (callU32(0x03394164u, linkBuf.ptr()->data()) != 0u &&
            callU32(0x03398348u, linkBuf.ptr()->data()) == 0u) {
            flagB = 1u;
        }
        const u32 flagC = (callU32(0x02b71eb0u, readPtr(self + 0x14u), handleSlot) ^ 1u) & 0xffu;
        result = flagA & ((flagB ^ 1u) & 0xffu) & flagC;
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return result;
    }

    result = (readU32(itemInfo + 0x34u) & 0x1c30u) != 0u ? 1u : 0u;
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

// 0x027f857c
u32 checkWeaponActorEquipable_027f857c(u8* self, u8* itemInfo) {
    (void)self;
    const RttiEntry itemRtti{0x104865b4u, 0x10486c48u, 0x10138cc8u};
    const u8* const rttiSlot = getRttiSlot(itemRtti);
    if (itemInfo == nullptr ||
        callU32(readU32(readPtr(itemInfo) + 0x0cu), itemInfo, rttiSlot) == 0u ||
        itemInfo == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    u8* const handleSlot = itemInfo + 0x04u;
    u32 linked = 0u;

    if (readS32(itemInfo + 0x08u) == -1) {
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), nullptr);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    const u32 mgrId = readU32(handleSlot);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor = callPtr(0x0378d8dcu, mgrId, readU32(itemInfo + 0x08u), readU8(itemInfo + 0x0cu));
    if (actor != nullptr) {
        const RttiEntry actorRtti{0x10485cd8u, 0x10485cdcu, 0x10138c50u};
        const u8* const actorRttiSlot = getRttiSlot(actorRtti);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, actorRttiSlot) == 0u) {
            actor = nullptr;
        }
        linked = callU32(0x031f9dc0u, linkBuf.ptr()->data(), actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    if (linked != 0u) {
        u32 result = 1u;
        if (callU32(0x03393850u, linkBuf.ptr()->data()) == 0u &&
            callU32(0x0339488cu, handleSlot, 0xf3a5f416u) == 0u) {
            result = 0u;
        }
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return result;
    }

    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

// 0x029cda64
void setAnimStateByMode_029cda64(u8* self, u32 mode) {
    const u8 emptyChar = readGuestU8(kEmptyStringAddr);
    if (mode == 3u) {
        if (readU8(readPtr(self + 0x24u)) != emptyChar) {
            u8* const actor = readPtr(self);
            callVoid(readU32(readPtr(actor + 0xe8u) + 0x35cu), actor);
        }
        if (static_cast<u32>(static_cast<s32>(readS8(self + 0x34u))) == 3u) {
            return;
        }
    } else {
        if (mode == 1u && readU8(readPtr(self + 0x2cu)) != emptyChar) {
            u8* const actor = readPtr(self);
            callVoid(readU32(readPtr(actor + 0xe8u) + 0x35cu), actor);
        }
        if (static_cast<u32>(static_cast<s32>(readS8(self + 0x34u))) == mode) {
            return;
        }
    }

    if (mode == 0u) {
        writeU8(self + 0x34u, 0u);
        return;
    }
    if (mode == 1u) {
        if (readU8(readPtr(self + 0x2cu)) != emptyChar) {
            writeU8(self + 0x34u, 1u);
            callVoid(0x029cda14u, self, self + 0x2cu);
            return;
        }
        writeU8(self + 0x34u, 2u);
        return;
    }
    if (2u < mode) {
        if (mode != 3u) {
            return;
        }
        if (readU8(readPtr(self + 0x24u)) != emptyChar) {
            writeU8(self + 0x34u, 3u);
            callVoid(0x029cda14u, self, self + 0x24u);
            return;
        }
        writeU8(self + 0x34u, 0u);
        return;
    }

    writeU8(self + 0x34u, 2u);
    if (readU8(readPtr(self + 0x1cu)) != emptyChar) {
        callVoid(0x029cda14u, self, self + 0x1cu);
    }
}

// 0x02488de4
u8* findEnemyLinkedActor_02488de4(u8* actor, u8* keyStr) {
    const RttiEntry enemyRtti{0x10487aa4u, 0x10487aa0u, 0x100c1e44u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return nullptr;
    }

    u8* const initialSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr);
    if (callU32(0x0378da88u, initialSlot) == 0u) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr);
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x100c1d4cu);
    u8* const result = callPtr(0x030e0facu, linkBuf.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

// 0x027e5e50
u32 checkWeaponInLinkRange_027e5e50(u8* self) {
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x10136480u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x20u);
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x10136450u);

    u32 result = 0u;
    if (callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u &&
        callU32(0x030e44e4u, linkBuf.ptr()->data(), 0x19u) != 0u) {
        result = 1u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

// 0x028afa18
void clearEnemyLinkedActor_028afa18(u8* self, u32 a1) {
    u8* const keyName = callPtr(0x028af9f0u, self, a1);
    u8* const actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x08>> keyStr;
    writePtr(keyStr.ptr()->data() + 0x00u, keyName);
    writeU32(keyStr.ptr()->data() + 0x04u, kSafeStringVtable);

    const RttiEntry enemyRtti{0x10487aa4u, 0x10487aa0u, 0x10155428u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return;
    }

    u8* const checkSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr.ptr()->data());
    if (callU32(0x0378da88u, checkSlot) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
        u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr.ptr()->data());
        resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x101553c8u);
        callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    }

    callVoid(0x03126cb0u, actor + 0xbf0u, keyStr.ptr()->data());
}

// 0x02994c50
u32 checkPlayerHoldTargetRange_02994c50(u8* self) {
    u8* const actor = readPtr(self);
    u8* const subObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    if (subObj == nullptr) {
        return 0u;
    }

    u8* const handleSlot = callPtr(0x02b62ba8u);
    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    u8* const resolved =
        resolveActorBaseLinkPtrLazy(linkBuf.ptr()->data(), handleSlot, 0x10175f70u);

    if (resolved == nullptr || (callU32(0x030e63ccu, linkBuf.ptr()->data()) == 0u &&
                                callU32(0x02b83104u, readF32(readPtr(self + 0x40u) + 0x13cu), 0u,
                                        subObj, self + 0x110u) == 0u)) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

// 0x02026ef0
void notifyOrCleanActorLink_02026ef0(u8* self) {
    if (((readU32(self + 0xb34u) >> 16u) & 1u) == 0u) {
        if (readS32(self + 0xaf0u) == -1) {
            botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
            initActorBaseLink(linkBuf.ptr()->data());
            callVoid(0x031f9dc0u, linkBuf.ptr()->data(), nullptr);
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        } else {
            botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
            const u32 ok =
                resolveActorBaseLinkLazy(linkBuf.ptr()->data(), self + 0xaecu, 0x1000537cu);
            if (ok != 0u) {
                callVoid(0x030e0a38u, linkBuf.ptr()->data(), 0u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    } else if (callU32(0x0378dbbcu, self + 0xac8u, readU32(self + 0xac0u)) == 0u) {
        u8* const target = callPtr(0x0378de50u, self + 0xac8u, 0u, readU32(self + 0xac0u));
        const RttiEntry targetRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
        const u8* const rttiSlot = getRttiSlot(targetRtti);
        if (target != nullptr &&
            callU32(readU32(readPtr(target + 0xe8u) + 0x0cu), target, rttiSlot) != 0u &&
            target != nullptr) {
            callVoid(0x03797a04u, target, 1u, 0u, 0u);
            callVoid(0x0379b0ccu, self);
            return;
        }
    }
    callVoid(0x0379b0ccu, self);
}

// 0x029e4c20
void getLinkedActorPosition_029e4c20(u8* self, u8* outPos) {
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x101845d0u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return;
    }

    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x3cu);
    if (callU32(0x0378db34u, handleSlot) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x101845a0u);
    u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

// 0x027a284c

// 0x02357db4: uking::action::PlayASForDemo::enter_
void playASForDemoEnter_02357db4(u8* self) {
    u8* actor = readPtr(self);
    if (readPtr(actor + 0x3a0u) != nullptr) {
        callVoid(0x034c044cu, readPtr(actor + 0x3a0u));
        actor = readPtr(self);
    }

    u8* const asCtrl = readPtr(actor + 0x394u);
    if (asCtrl == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    writeU8(self + 0x3cu, 0u);
    writeU8(self + 0x3du, 0u);
    if (readPtr(actor + 0x500u) != nullptr) {
        writeU8(self + 0x3cu, 1u);
    }

    callVoid(0x02357a98u, self);
    if (callU32(0x02357cdcu, self) != 0u) {
        callVoid(0x02357d14u, self);
    }
    callVoid(readU32(readPtr(self + 0x0cu) + 0x124u), self);

    const s32 maxSlots = callS32(0x0370d854u, asCtrl + 0x94u);
    const s32 slotIdx = readS32(self + 0x70u);
    u32 asRes = 0u;
    u32 cdcRes = 0u;
    if (slotIdx < maxSlots) {
        u8* const slotPtr = getAsSlotPtr(asCtrl, static_cast<u32>(slotIdx));
        asRes = callU32(0x03718c70u, slotPtr);
        writeU8(self + 0x74u, static_cast<u8>(asRes));
        cdcRes = callU32(0x02357cdcu, self);
    } else {
        writeU8(self + 0x74u, 0u);
        cdcRes = callU32(0x02357cdcu, self);
    }

    if (cdcRes != 0u && callU32(0x02357a90u, self) != 0u && asRes != 0u) {
        callVoid(0x02357d60u, self);
    }

    u8* const soundCtrl = readPtr(readPtr(self) + 0x3a0u);
    if (soundCtrl != nullptr) {
        callVoid(0x034bfb30u, soundCtrl);
        callVoid(0x034bfb5cu, soundCtrl, readU32(readPtr(self + 0x20u)));
        callVoid(0x034bfbd0u, soundCtrl);
    }

    const u32 vcallRes = callU32(readU32(readPtr(actor + 0xe8u) + 0x3bcu), actor);
    if (vcallRes != 0u) {
        callVoid(0x0333b198u, vcallRes);
    }
}

// 0x02226698
u32 checkEquippedArrowValid_02226698(u8* self) {
    if (readS32(readPtr(self + 0x48u)) < 0) {
        if (readU8(self + 0x4cu) != 0u) {
            return 0u;
        }
    } else if (readGuestF32(0x1005af70u) < readF32(self + 0x50u)) {
        return 0u;
    }

    u8* const handleSlot = callPtr(readU32(readPtr(self + 0x0cu) + 0x104u), self);
    if (callU32(0x0378da88u, handleSlot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleSlot, 0x1005af38u);
    if (callU32(0x030e0f04u, linkBuf.ptr()->data()) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

// 0x022ceb84
void resolveIndexedEnemyLink_022ceb84(u8* self, u32 index, u8* outLink) {
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x10077124u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x4c>> keyBuf;
    callVoid(0x022cf8e8u, keyBuf.ptr()->data(), guestPtr(0x10077194u), index);
    u8* const checkSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyBuf.ptr()->data());
    if (callU32(0x0378da88u, checkSlot) == 0u) {
        return;
    }

    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyBuf.ptr()->data());
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, outLink, nullptr);
        return;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* linkedActor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (linkedActor != nullptr) {
        const RttiEntry targetRtti{0x10485cd8u, 0x10485cdcu, 0x100770e4u};
        const u8* const targetRttiSlot = getRttiSlot(targetRtti);
        if (callU32(readU32(readPtr(linkedActor + 0xe8u) + 0x0cu), linkedActor, targetRttiSlot) ==
            0u) {
            linkedActor = nullptr;
        }
        callVoid(0x031f9dc0u, outLink, linkedActor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

// 0x0290dbb8

// 0x0245d8b4
void leaveWaterFloatAction_0245d8b4(u8* self) {
    callVoid(0x0245f134u, self);
    u8* const flagPtr = readPtr(self + 0x3cu);
    if (readU8(flagPtr) != 0u) {
        writeU8(flagPtr, 0u);
        return;
    }

    u8* actor = readPtr(self);
    const RttiEntry actorRtti{0x10486330u, 0x10486334u, 0x100bb25cu};
    const u8* const rttiSlot = getRttiSlot(actorRtti);
    if (actor != nullptr &&
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u &&
        actor != nullptr) {
        callVoid(readU32(readPtr(actor + 0xe8u) + 0x4acu), actor, 3u);
    }

    actor = readPtr(self);
    if (readPtr(actor + 0x394u) != nullptr) {
        botw::GuestLocal<std::array<u8, 0x08>> emptyStr;
        writeU32(emptyStr.ptr()->data() + 0x00u, readGuestU32(0x100bb1e4u));
        writeU32(emptyStr.ptr()->data() + 0x04u, readGuestU32(0x100bb1e8u));
        callVoid(0x0370e720u, readGuestF32(0x100bb270u), readPtr(actor + 0x394u), 0u, 0u,
                 emptyStr.ptr()->data());
        actor = readPtr(self);
    }

    u8* const soundCtrl = readPtr(actor + 0x3a0u);
    if (soundCtrl != nullptr) {
        writeU32(soundCtrl + 0x10u, readU32(soundCtrl + 0x10u) & 0xfffdffffu);
        callVoid(0x034c3e7cu, soundCtrl, 0u);
        actor = readPtr(self);
    }

    u8* const subObj = callPtr(0x037966a8u, actor);
    if (subObj != nullptr) {
        callVoid(0x0344f228u, subObj, 0u);
    }

    actor = readPtr(self);
    u8* const physCtrl = readPtr(actor + 0x398u);
    if (physCtrl != nullptr) {
        writeU32(physCtrl + 0x90u, readU32(physCtrl + 0x90u) & 0xfffff7ffu);
        actor = readPtr(self);
    }

    u8* const effCtrl = readPtr(actor + 0x3b4u);
    if (effCtrl != nullptr) {
        callVoid(0x031855ecu, effCtrl);
    }
}

// 0x020f9cb4: uking::action::BackseatKorokWait::enter_
void backseatKorokWaitEnter_020f9cb4(u8* self) {
    u8* actor = readPtr(self);
    if (readU8(actor + 0x54u) != 1u) {
        botw::GuestLocal<std::array<u8, 0x0c>> selfPos;
        botw::GuestLocal<std::array<u8, 0x0c>> playerPos;
        copyActorPos(selfPos.ptr()->data(), actor);
        u8* const playerPosPtr = callPtr(0x02b62a40u);
        copyVec3(playerPos.ptr()->data(), playerPosPtr);

        const f32 dist = callF32(0x03c6fd44u, selfPos.ptr()->data(), playerPos.ptr()->data());
        if (readF32(readPtr(self + 0x14u)) <= dist) {
            writeU8(self + 0x38u, 0u);
            actor = readPtr(self);
        } else {
            writeU8(self + 0x38u, 1u);
            u8* const curActor = readPtr(self);
            writeU32(curActor + 0x364u, readU32(curActor + 0x364u) | 0x20u);
            actor = readPtr(self);
        }

        const RttiEntry korokRtti{0x104868f4u, 0x104868f8u, 0x1001fd30u};
        const u8* const rttiSlot = getRttiSlot(korokRtti);
        if (actor != nullptr &&
            callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u &&
            actor != nullptr) {
            writeU32(actor + 0xb94u, 0u);
        }
    }

    callVoid(readU32(readPtr(self + 0x1cu) + 0x1cu), self + 0x18u);
    callVoid(0x037946f0u, readGuestF32(0x1001fd40u), self, readPtr(self + 0x18u), 0u, 0u, 0u);
}

// 0x027a1f90
void updateEquippedActorState_027a1f90(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    u8* const actor = readPtr(self);
    u8* const handleOwner = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);
    const u32 ok =
        resolveActorBaseLinkLazy(linkBuf.ptr()->data(), handleOwner + 0x08u, 0x1012ef6cu);

    if (readS32(handleOwner + 0x0cu) == -1) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    if (ok != 0u) {
        const s32 stateVal = callS32(0x030e7b28u, linkBuf.ptr()->data());
        if (2 < stateVal) {
            callVoid(0x0339c020u, readPtr(self), 0u);
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return;
        }
        callVoid(0x0339bf38u, readPtr(self));
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

// 0x027a2110

// 0x0294bdd4
void resetMountedHorseActor_0294bdd4(u8* actor) {
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x1016d5bcu};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> linkBuf;
    resolveActorBaseLinkLazy(linkBuf.ptr()->data(), actor + 0x998u, 0x1016d4b4u);
    callVoid(0x02d38a60u, linkBuf.ptr()->data(), actor);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

// 0x027a5548

// 0x027a4844

// 0x027a598c

// 0x02443dbc

// 0x02597930
u32 checkHeightAndSightTarget_02597930(u8* self) {
    u8* const actor = readPtr(self);
    const RttiEntry enemyRtti{0x104867bcu, 0x104867b8u, 0x100e82e0u};
    const u8* const rttiSlot = getRttiSlot(enemyRtti);
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        return 0u;
    }

    if (readGuestF32(0x100e8430u) < readF32(actor + 0x9f4u)) {
        return 0u;
    }

    u8* const worldMgr = readGuestPtr(0x1046378cu);
    if (worldMgr != nullptr && 1 < readS32(worldMgr + 0x478u)) {
        u8* const envMgr = readGuestPtr(0x1046ce48u);
        if (envMgr != nullptr && callU32(0x031724f4u, envMgr) == 0u) {
            u8* const curActor = readPtr(self);
            botw::GuestLocal<std::array<u8, 0x0c>> checkPos;
            writeU32(checkPos.ptr()->data() + 0x00u, readU32(curActor + 0x204u));
            writeF32(checkPos.ptr()->data() + 0x04u,
                     readF32(curActor + 0x214u) + readF32(readPtr(self + 0x3cu)));
            writeU32(checkPos.ptr()->data() + 0x08u, readU32(curActor + 0x224u));
            if (callU32(0x03191d34u, checkPos.ptr()->data(), readF32(readPtr(self + 0x3cu))) ==
                0u) {
                return 0u;
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x0c>> outDir;
    callVoid(readU32(readPtr(self + 0x0cu) + 0x124u), self, outDir.ptr()->data());
    return callU32(0x02b66890u, readF32(readPtr(self + 0x34u)), outDir.ptr()->data(),
                   readPtr(self) + 0x1f8u);
}

} // namespace uking

BOTW_EXPORT(0x024bae68, &uking::updateActorAreaCheck_024bae68);
BOTW_EXPORT(0x025fdcf8, &uking::enemyVacuumWeaponTypeSelectEnter_025fdcf8);
BOTW_EXPORT(0x0239adc0, &uking::sendLinkStateMessage_0239adc0);
BOTW_EXPORT(0x02039c8c, &uking::initEffectLinkPair_02039c8c);
BOTW_EXPORT(0x028d3c18, &uking::siteBossSpearRootDtor_028d3c18);
BOTW_EXPORT(0x02709e60, &uking::checkLinkedActorDist_02709e60);
BOTW_EXPORT(0x020a7bdc, &uking::updatePlayerActions_020a7bdc);
BOTW_EXPORT(0x027f8788, &uking::checkWeaponActorValid_027f8788);
BOTW_EXPORT(0x027f857c, &uking::checkWeaponActorEquipable_027f857c);
BOTW_EXPORT(0x029cda64, &uking::setAnimStateByMode_029cda64);
BOTW_EXPORT(0x02488de4, &uking::findEnemyLinkedActor_02488de4);
BOTW_EXPORT(0x027e5e50, &uking::checkWeaponInLinkRange_027e5e50);
BOTW_EXPORT(0x028afa18, &uking::clearEnemyLinkedActor_028afa18);
BOTW_EXPORT(0x02994c50, &uking::checkPlayerHoldTargetRange_02994c50);
BOTW_EXPORT(0x02026ef0, &uking::notifyOrCleanActorLink_02026ef0);
BOTW_EXPORT(0x029e4c20, &uking::getLinkedActorPosition_029e4c20);
BOTW_EXPORT(0x02357db4, &uking::playASForDemoEnter_02357db4);
BOTW_EXPORT(0x02226698, &uking::checkEquippedArrowValid_02226698);
BOTW_EXPORT(0x022ceb84, &uking::resolveIndexedEnemyLink_022ceb84);
BOTW_EXPORT(0x0245d8b4, &uking::leaveWaterFloatAction_0245d8b4);
BOTW_EXPORT(0x020f9cb4, &uking::backseatKorokWaitEnter_020f9cb4);
BOTW_EXPORT(0x027a1f90, &uking::updateEquippedActorState_027a1f90);
BOTW_EXPORT(0x0294bdd4, &uking::resetMountedHorseActor_0294bdd4);
BOTW_EXPORT(0x02597930, &uking::checkHeightAndSightTarget_02597930);
