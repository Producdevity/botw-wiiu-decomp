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
[[maybe_unused]] constexpr u32 kZeroVec3Addr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kEmptySafeStringAddr = 0x10549fecu;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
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

[[maybe_unused]] inline bool checkVptrRttiUncond(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + vptrOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkVptrRttiIfNonNull(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    if (obj == nullptr) {
        return false;
    }
    const u8* rttiSlot = getRttiSlot(rtti);
    return callU32(readU32(readPtr(obj + vptrOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline u8* castActorRttiUncond(u8* actor, const RttiEntry& rtti) {
    return checkVptrRttiUncond(actor, 0xe8u, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline u8* castActorRttiIfNonNull(u8* actor, const RttiEntry& rtti) {
    return checkVptrRttiIfNonNull(actor, 0xe8u, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline u8* castActorPairFromSlot(u8* self, const RttiEntry& baseRtti,
                                                  const RttiEntry& derivedRtti) {
    u8* const baseActor = castActorRttiIfNonNull(readPtr(self + 0x04u), baseRtti);
    return castActorRttiUncond(baseActor, derivedRtti);
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline u32 checkAiActionActive(u8* aiObj, u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 8>> nameStr;
    writeSafeString(nameStr.ptr()->data(), nameAddr);
    return callU32(0x037b82e8u, aiObj, nameStr.ptr()->data());
}

[[maybe_unused]] inline u8* readIndexedEntryPtr(u8* actor, u32 index) {
    u8* const container = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* slot = readPtr(container + 0x244u);
    if (index < readU32(container + 0x240u)) {
        slot += index * 4u;
    }
    return readPtr(slot);
}

} // namespace

namespace uking {

void updateActorHandlePollState_02a404d0(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10488100u, 0x10488104u, 0x101892d8u};
    if (readU32(self + 0x20u) == 0u && readU8(self + 0x24u) == 0u) {
        return;
    }

    if (callU32(0x0378c788u, self + 0x20u) == 0u) {
        if (callU32(0x0378c7b0u, self + 0x20u) != 0u) {
            callVoid(0x0378c840u, self + 0x20u);
            writeU32(self + 0x40u, 3u);
        }
        return;
    }

    u8* const actor = castActorRttiUncond(callPtr(0x0378c980u, self + 0x20u), kActorRtti);
    if (actor != nullptr) {
        callVoid(0x02a40124u, self, actor);
        writeU32(self + 0x40u, 2u);
    }
}

void forwardSubActorSlotAction_02003d48(u8* self, u8* param2, u8* param3) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100011c0u};
    static constexpr RttiEntry kDerivedRtti{0x10486468u, 0x1048646cu, 0x100011e0u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        callVoid(0x02002a38u, actor, param2, param3);
    }
}

bool checkSubActorFlag0x709_02afedec(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101a9df8u};
    static constexpr RttiEntry kDerivedRtti{0x10485ce0u, 0x10485ce4u, 0x101a9e08u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return false;
    }
    return readU8(actor + 0x709u) != 0u;
}

u32 queryActorLineTraceHit_027495ec(u8* self) {
    const s32 mode = callS32(0x0294ee18u, readPtr(self + 0x00u));
    if (mode != 2 && mode != 5) {
        return 0u;
    }

    u8* const rayObj =
        callPtr(readU32(readPtr(readPtr(self + 0x00u) + 0xe8u) + 0x16cu), readPtr(self + 0x00u));
    bool hasTrace = false;
    bool hit = false;
    botw::GuestLocal<std::array<u8, 24>> traceBufs;
    u8* const hitInfo = traceBufs.ptr()->data() + 0x00u;
    u8* const hitVec = traceBufs.ptr()->data() + 0x0cu;
    if (rayObj != nullptr) {
        const u32 traceArg = callU32(0x0294e940u, readPtr(self + 0x00u));
        callVoid(0x034677b0u, rayObj, hitInfo, hitVec, traceArg, readGuestF32(0x10123334u));
        hasTrace = true;
        if (callU32(0x03473414u, hitInfo) != 0u) {
            hit = true;
        }
    }
    if (hasTrace) {
        callVoid(0x0347339cu, hitInfo, 2u);
    }
    return hit ? 1u : 0u;
}

void updateModelBoneAndBounds_0260d6e0(u8* self, u8* modelMgr) {
    if (modelMgr == nullptr) {
        return;
    }

    const s32 groupIdxSigned = readS16(self + 0x00u);
    const u32 groupIdx = static_cast<u32>(groupIdxSigned);
    if (groupIdx == 0xffffffffu || readS16(self + 0x02u) == -1) {
        return;
    }

    u8* slotA = nullptr;
    if (groupIdx < readU32(modelMgr + 0x1cu)) {
        slotA = readPtr(readPtr(modelMgr + 0x24u) + groupIdx * 4u);
    }
    u8* const modelA = readPtr(slotA);
    botw::GuestLocal<std::array<u8, 12>> tmpVec;
    callVoid(readU32(readPtr(modelA + 0x74u) + 0x64u), modelA, self + 0x7cu, tmpVec.ptr()->data());

    const s32 groupIdxB = readS16(self + 0x00u);
    u8* slotB = nullptr;
    if (static_cast<u32>(groupIdxB) < readU32(modelMgr + 0x1cu)) {
        slotB = readPtr(readPtr(modelMgr + 0x24u) + static_cast<u32>(groupIdxB) * 4u);
    }
    u8* const modelB = readPtr(slotB);
    callVoid(readU32(readPtr(modelB + 0x74u) + 0x74u), modelB, self + 0x4cu,
             static_cast<s32>(readS16(self + 0x02u)));

    const u32 defaultVal = readGuestU32(0x100f681cu);
    writeU32(self + 0xb0u, defaultVal);
    writeU32(self + 0xb4u, defaultVal);
    writeU32(self + 0xacu, defaultVal);

    botw::GuestLocal<std::array<u8, 12>> colVec;
    u8* const vec = colVec.ptr()->data();
    writeU32(vec + 0x00u, readU32(self + 0x88u));
    writeU32(vec + 0x04u, readU32(self + 0x98u));
    writeU32(vec + 0x08u, readU32(self + 0xa8u));
    writeF32(self + 0xc0u, callF32(0x03c6fcf0u, vec));
}

u16 checkSubActorFlag90cBit1_020060dc(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kDerivedRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return static_cast<u16>((readU16(actor + 0x90cu) >> 1u) & 1u);
}

u16 checkSubActorFlag90cBit8_020061d8(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kDerivedRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return static_cast<u16>((readU16(actor + 0x90cu) >> 8u) & 1u);
}

f32 readSubActorFloat8d8_020062d4(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kDerivedRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return readGuestF32(0x10001ae0u);
    }
    return readF32(actor + 0x8d8u);
}

u32 checkSubActorFlagB34Bit2_0202d128(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kDerivedRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0xb34u) >> 2u) & 1u;
}

u32 checkSubActorFlagB34Bit13_0202d224(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kDerivedRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0xb34u) >> 13u) & 1u;
}

u32 checkSubActorFlagB34Bit18_0202d534(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kDerivedRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0xb34u) >> 18u) & 1u;
}

u8* readSubActorVecBccOrZero_0202d734(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kDerivedRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return guestPtr(kZeroVec3Addr);
    }
    return actor + 0xbccu;
}

f32 readSubActorFloat8e8_0247a444(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100bfe84u};
    static constexpr RttiEntry kDerivedRtti{0x1048797cu, 0x10488f7cu, 0x100bfeb4u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return readGuestF32(0x100bff20u);
    }
    return readF32(actor + 0x8e8u);
}

u16 checkSubActorFlagEa4Bit9_0248a968(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c1d4cu};
    static constexpr RttiEntry kDerivedRtti{0x10487aa4u, 0x10487aa0u, 0x100c1e44u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return static_cast<u16>((readU16(actor + 0xea4u) >> 9u) & 1u);
}

u8* querySubActorNameStr_024b3074(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callPtr(0x02b660c8u, actor);
    }
    return guestPtr(kEmptySafeStringAddr);
}

f32 querySubActorFloat0249f5ec_024b4588(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callF32(0x0249f5ecu, actor);
    }
    return readGuestF32(0x100c4f90u);
}

u32 initActorSubSlotFromParam_0203fa4c(u8* self, u8* heap, u8* param) {
    static constexpr RttiEntry kParamRtti{0x10486bb8u, 0x10486bd8u, 0x10007ee4u};
    if (checkVptrRttiUncond(param, 0x00u, kParamRtti)) {
        u8* const created = callPtr(0x0203d830u, heap, param + 0x04u);
        writePtr(self + 0x0cu, created);
        if (created != nullptr) {
            const u32 defaultB = readGuestU32(0x10007f2cu);
            writeU32(created + 0x24u, readGuestU32(0x10007f28u));
            writeU32(created + 0x34u, defaultB);
            writeU32(created + 0x30u, defaultB);
            writeU32(self + 0x2cu, readU32(param + 0x2cu));
            return 1u;
        }
    }
    return 0u;
}

u8* resolveSubActionOrFallback_02249b20(u8* self, u32 mode) {
    static constexpr RttiEntry kActorRtti{0x104867bcu, 0x104867b8u, 0x10060a94u};
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kActorRtti);
    if (actor == nullptr) {
        return guestPtr(0x1057f3c4u);
    }
    if (mode == 0u) {
        return callPtr(0x0224ae74u, self, 0u);
    }
    return callPtr(0x031271f0u, actor + 0xbf0u, self + 0x60u);
}

void updateActorCountdownAction_02186844(u8* self) {
    if (callU32(0x0378db34u, readU32(self + 0x18u)) != 0u && readU8(self + 0x70u) == 0u) {
        if (readU8(self + 0x91u) == 0u) {
            return;
        }
        if (readU8(self + 0x90u) == 0u) {
            const s32 count = readS32(self + 0x88u);
            if (count > 0) {
                writeS32(self + 0x88u, count - 1);
                callVoid(readU32(readPtr(self + 0x0cu) + 0x104u), self);
                writeU8(self + 0x91u, 0u);
                return;
            }
        } else {
            if (readU8(self + 0x3cu) != 0u) {
                callVoid(0x030ea2ccu, self);
                return;
            }
            callVoid(0x0379241cu, self + 0x8cu, readGuestF32(0x10039370u));
            if (readF32(self + 0x8cu) > readGuestF32(0x10039360u)) {
                return;
            }
        }
    }
    callVoid(0x030ea2e0u, self);
}

void triggerDragonFlagAndAction_0257d094(u8* self, u8* param2) {
    static constexpr RttiEntry kActorRtti{0x104867c4u, 0x104867c0u, 0x100e3fd8u};
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kActorRtti);
    const f32 initVal = readGuestF32(0x100e4010u);
    if (actor != nullptr) {
        const u16 flags = readU16(self + 0x158u);
        if (((flags >> 5u) & 1u) == 0u && readU32(self + 0x15cu) == 0u &&
            readU8(self + 0x160u) == 0u && ((flags >> 8u) & 1u) == 0u) {
            writeU32(actor + 0x1804u, readU32(actor + 0x1804u) | 0x20000000u);
            writeF32(self + 0x148u, initVal);
            callVoid(0x0257c1acu, self, actor, param2, guestPtr(kZeroVec3Addr),
                     guestPtr(kZeroVec3Addr));
        }
    }
}

u8 readActorEntryByteAc_0289eb28(u8* self) {
    static constexpr RttiEntry kActorRtti{0x104867bcu, 0x104867b8u, 0x101527d0u};
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kActorRtti);
    if (actor != nullptr && ((readU32(actor + 0xa0cu) >> 25u) & 1u) == 0u) {
        if (readIndexedEntryPtr(actor, 3u) == nullptr) {
            return 0u;
        }
        return readU8(readIndexedEntryPtr(actor, 3u) + 0xacu);
    }
    return 0u;
}

void forwardSubActorSlot029517e8_02af78b8(u8* self, u8* actor, u32 slot) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101a8f60u};
    static constexpr RttiEntry kDerivedRtti{0x10485ce0u, 0x10485ce4u, 0x101a8fc0u};
    u8* const subActor = castActorRttiIfNonNull(readPtr(self + 0x04u), kBaseRtti);
    if (subActor != nullptr && checkVptrRttiUncond(subActor, 0xe8u, kDerivedRtti)) {
        callVoid(0x029517e8u, actor, subActor, slot);
    }
}

u8* readSubActorSlot7d8OrFallback_02005fe4(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kDerivedRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return callPtr(0x037b4dd0u);
    }
    return actor + 0x7d8u;
}

u32 querySubActor02019304_02020b40(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kDerivedRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x02019304u, actor);
    }
    return 0u;
}

u32 querySubActor0202c038_0202d320(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kDerivedRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0202c038u, actor);
    }
    return 0u;
}

u32 readSubActorStateE9c_0204d2c0(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000814cu};
    static constexpr RttiEntry kDerivedRtti{0x10486c00u, 0x10486bfcu, 0x1000823cu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return readU32(actor + 0xe9cu);
}

bool checkSubActorFlagB78Bit2_0247ae90(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c04ecu};
    static constexpr RttiEntry kDerivedRtti{0x10486d90u, 0x10486d94u, 0x100c050cu};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    return actor != nullptr && (readU32(actor + 0xb78u) & 4u) != 0u;
}

u32 querySubActor0249eafc_024b3274(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0249eafcu, actor);
    }
    return 0u;
}

u32 readSubActorState938_024b3850(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0xffffffffu;
    }
    return readU32(actor + 0x938u);
}

u8* readSubActorFieldAe0Ptr_024b3b50(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return nullptr;
    }
    return actor + 0xae0u;
}

u32 querySubActor0249f7c8_024b3d60(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0249f7c8u, actor);
    }
    return 0u;
}

u32 querySubActor0249ff24_024b3e58(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0249ff24u, actor);
    }
    return 0u;
}

u32 querySubActor0249f404_024b4054(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0249f404u, actor);
    }
    return 0u;
}

u32 querySubActor0339a2b4_024b4250(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0339a2b4u, actor);
    }
    return 0u;
}

u32 querySubActor0249f46c_024b4490(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        return callU32(0x0249f46cu, actor);
    }
    return 0u;
}

u32 readSubActorStateA18_02afecf4(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101a9df8u};
    static constexpr RttiEntry kDerivedRtti{0x104867bcu, 0x104867b8u, 0x101a9e58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor == nullptr) {
        return 0xffffffffu;
    }
    return readU32(actor + 0xa18u);
}

void releaseNamedActorLinkSlot_026a4af0(u8* self) {
    if (readU8(readPtr(self + 0x80u)) == readGuestU8(kEmptyStringAddr)) {
        return;
    }

    u8* const slot = self + 0x150u;
    if (slot != nullptr) {
        u8* const obj = readPtr(slot);
        if (obj != nullptr && readU32(obj + 0x0cu) == readU32(slot + 0x04u)) {
            u8* const objB = readPtr(slot);
            if (readU32(objB + 0x0cu) == readU32(slot + 0x04u)) {
                const u32 ctx = readU32(objB + 0x10u);
                callVoid(0x03b9f470u, ctx, guestPtr(0x1010d188u), readU32(readPtr(objB + 0x14u)));
                callVoid(0x03ba12a8u, ctx, readPtr(slot), guestPtr(0x1010d188u),
                         readU32(readPtr(readPtr(slot) + 0x14u)));
                callVoid(0x03b95524u, readPtr(slot));
            }
        }
    }

    callVoid(readU32(readPtr(self + 0x84u) + 0x1cu), self + 0x80u);
    callVoid(0x0383e968u, readPtr(self + 0x00u), readPtr(self + 0x80u), 2u, self + 0x150u);
}

s32 calcScaledActorValueA_023bdfb4(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x100a02d8u};
    const s32 baseVal = readS32(readPtr(self + 0x18u));
    s32 mult = callS32(0x02485dd8u);
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kEnemyRtti);
    if (actor != nullptr) {
        const u32 mode = readU32(actor + 0xedcu);
        if (mode - 4u < 4u) {
            return baseVal + readS32(readPtr(self + 0xe0u)) * 3;
        }
        if (mode - 8u < 4u) {
            mult = 4;
        }
    }
    return baseVal + mult * readS32(readPtr(self + 0xe0u));
}

s32 calcScaledActorValueB_023d7a80(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x10487aa4u, 0x10487aa0u, 0x100a3b80u};
    s32 mult = callS32(0x02485dd8u);
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kEnemyRtti);
    if (actor != nullptr) {
        const u32 mode = readU32(actor + 0xedcu);
        if (mode - 4u < 4u) {
            return readS32(readPtr(self + 0x14u)) + readS32(readPtr(self + 0x18u)) * 3;
        }
        if (mode - 8u < 4u) {
            mult = 4;
        }
    }
    return readS32(readPtr(self + 0x14u)) + mult * readS32(readPtr(self + 0x18u));
}

u32 checkActorAlertOrStateFlag_026fd298(u8* self) {
    u8* const subObj =
        callPtr(readU32(readPtr(readPtr(self + 0x00u) + 0xe8u) + 0x30cu), readPtr(self + 0x00u));
    if (subObj == nullptr) {
        return 0u;
    }
    if (callU32(0x026fcde0u, self) != 0u) {
        return 1u;
    }

    u8* const info = readPtr(subObj + 0x14u);
    u32 result = 1u;
    const u32 flags = readU32(info + 0x19cu);
    if (((flags >> 15u) & 1u) == 0u) {
        if (((((flags >> 8u) & 1u) == 0u || ((flags >> 3u) & 1u) == 0u) ||
             ((readU8(subObj + 0x86u) >> 2u) & 1u) == 1u) &&
            readF32(subObj + 0x180u) <= readGuestF32(0x1011a380u)) {
            result = 0u;
        }
    }
    return result;
}

u32 checkSubActorEntry9Byte9c_024b3470(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    u8* const actor = castActorRttiIfNonNull(readPtr(self + 0x04u), kBaseRtti);
    if (actor == nullptr) {
        return 0u;
    }
    if (readIndexedEntryPtr(actor, 9u) != nullptr &&
        readU8(readIndexedEntryPtr(actor, 9u) + 0x9cu) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkSubActorEntry9ByteBc_024b3564(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    u8* const actor = castActorRttiIfNonNull(readPtr(self + 0x04u), kBaseRtti);
    if (actor == nullptr) {
        return 0u;
    }
    if (readIndexedEntryPtr(actor, 9u) != nullptr &&
        readU8(readIndexedEntryPtr(actor, 9u) + 0xbcu) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkSubActorEntry9Byte7c_024b3658(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    u8* const actor = castActorRttiIfNonNull(readPtr(self + 0x04u), kBaseRtti);
    if (actor == nullptr) {
        return 0u;
    }
    if (readIndexedEntryPtr(actor, 9u) != nullptr &&
        readU8(readIndexedEntryPtr(actor, 9u) + 0x7cu) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 zoraHeroRelicBattleRidePlayerHandleMsg_029aadc0(u8* self, u8* msg) {
    if (readU8(self + 0x64u) == 0u && callU32(0x02b33cd4u, self + 0x48u, msg) != 0u) {
        callVoid(0x029aaa9cu, self, self + 0x6cu);
        writeU8(self + 0x64u, 0u);
        callVoid(0x0378da14u, self + 0x48u);
        callVoid(readU32(readPtr(self + 0x68u) + 0x1cu), self + 0x48u);
        return 1u;
    }

    u8* const idPtr = callPtr(readU32(readPtr(msg + 0x00u) + 0x24u), msg);
    if (readU32(idPtr) == 0x800006au) {
        writeU8(self + 0x7cu, 1u);
        return 1u;
    }
    return 0u;
}

u32 resolveActorTargetNode_0250b22c(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100d2e5cu};
    u8* const actor = castActorRttiUncond(callPtr(0x0378af4cu, readPtr(self + 0x00u)), kActorRtti);
    if (actor != nullptr && readU32(self + 0x90u) == readU32(actor + 0x50u)) {
        callVoid(readU32(readPtr(self + 0x38u) + 0x1cu), self + 0x34u);
        if (callPtr(0x037a7f44u, actor, guestPtr(0x100d2ea4u), readPtr(self + 0x34u)) != nullptr) {
            return 1u;
        }
    }
    return 0u;
}

u32 checkActorAnyActionActive_0285fc50(u8* self) {
    u8* const actor = readPtr(self + 0x00u);
    u8* const statePtr = callPtr(readU32(readPtr(actor + 0xe8u) + 0x2bcu), actor);
    if (statePtr != nullptr && readS32(statePtr) <= 0) {
        return 0u;
    }

    if (checkAiActionActive(self, 0x101486f4u) == 0u &&
        checkAiActionActive(self, 0x101486fcu) == 0u &&
        checkAiActionActive(self, 0x10148704u) == 0u) {
        return 0u;
    }
    return 1u;
}

u32 initWeakPointGuardState_02023988(u8* self, u32 param2, u8* nameRef, u8* strA, u8* strB,
                                     u8* strC, u8* param7, u8* actorLink) {
    if (readPtr(self + 0x00u) == nullptr || actorLink == nullptr) {
        return 0u;
    }

    writePtr(self + 0x48u, actorLink);
    callVoid(0x02b30de4u, actorLink, param2, param7);

    u8* const actor = readPtr(self + 0x00u);
    u8* const nameView = callPtr(0x02c19610u);
    callVoid(readU32(readPtr(nameView + 0x04u) + 0x1cu), nameView);
    callVoid(readU32(readPtr(nameRef + 0x04u) + 0x1cu), nameRef);

    u8* const found =
        callPtr(0x037a7f44u, actor, readPtr(nameView + 0x00u), readPtr(nameRef + 0x00u));
    writePtr(self + 0x44u, found);
    writeU32(self + 0x04u, param2);

    callVoid(0x030b0cb8u, self + 0x0cu, strA);
    callVoid(0x030b0cb8u, self + 0x14u, strB);
    callVoid(0x030b0cb8u, self + 0x1cu, strC);
    return 1u;
}

void flushActorEffectSlot_0240639c(u8* self) {
    static constexpr RttiEntry kSlotRtti{0x1048aa30u, 0x1048aa34u, 0x100ab768u};
    if (readU8(self + 0xecu) == 0u) {
        return;
    }

    writeU8(self + 0xecu, 0u);
    u8* const actor = readPtr(self + 0x00u);
    u8* const slotObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x4fcu), actor);
    if (checkVptrRttiUncond(slotObj, 0x0cu, kSlotRtti)) {
        if (readU8(readPtr(self + 0xe8u)) != 0u) {
            callVoid(0x02b0ec98u, slotObj, readU32(self + 0xf0u));
            return;
        }
        callVoid(0x02b0eb78u, slotObj, readU32(self + 0xf0u), readU32(self + 0xf4u));
    }
}

void forwardSubActor0247966c_0247a354(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100bfe84u};
    static constexpr RttiEntry kDerivedRtti{0x1048797cu, 0x10488f7cu, 0x100bfeb4u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        callVoid(0x0247966cu, actor, arg);
    }
}

u8* constructRailMoveRemainsChild_0284adcc(u8* self, u8* param2) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xacu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02848bdcu, self, param2);
    writeU32(self + 0x0cu, 0x10144bacu);

    u8* sub = self + 0x50u;
    if (sub == nullptr) {
        sub = callPtr(0x0308e578u, 0x14u);
    }
    if (sub != nullptr) {
        writeU32(sub + 0x00u, 0u);
        u8* strA = sub + 0x04u;
        if (strA == nullptr) {
            strA = callPtr(0x0308e578u, 0x08u);
        }
        if (strA != nullptr) {
            writeSafeString(strA, kEmptyStringAddr);
        }
        u8* strB = sub + 0x0cu;
        if (strB == nullptr) {
            strB = callPtr(0x0308e578u, 0x08u);
        }
        if (strB != nullptr) {
            writeSafeString(strB, kEmptyStringAddr);
        }
    }
    callVoid(0x033a5e34u, self + 0x64u);
    return self;
}

u32 checkTerrainOrActorSlotState_029f26a0(u8* self, u8* entry, u32 allowMode2) {
    if (readS8(entry + 0x15u) == -1) {
        return 0u;
    }
    const u32 idx = static_cast<u32>(static_cast<s32>(readS16(entry + 0x18u)));
    if (idx == 0xffffffffu) {
        return 0u;
    }

    u8* slot = readPtr(self + 0x7240u);
    if (idx < readU32(self + 0x723cu)) {
        slot += idx * 8u;
    }
    u8* const obj = readPtr(slot);
    if (obj == nullptr) {
        return 0u;
    }

    if (callU32(0x0313b6a8u, obj) == 0u &&
        (readU32(obj + 0x24u) != 0u || ((readU32(obj + 0x00u) >> 7u) & 1u) == 0u)) {
        if (allowMode2 == 0u || readS8(entry + 0x15u) != 2 || callU32(0x033a2bd0u) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

u32 querySubSlotHandleTag_0247bbc4(u8* self) {
    static constexpr RttiEntry kSlotRtti{0x10485e9cu, 0x10486518u, 0x100c0534u};
    u8* const slotObj = readPtr(self + 0x60u);
    if (!checkVptrRttiIfNonNull(slotObj, 0x00u, kSlotRtti)) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* const buf = handleBuf.ptr()->data();
    writeU8(buf + 0x08u, 0u);
    writeU8(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    callVoid(0x0312a6e4u, slotObj, buf);
    const u32 match = callU32(0x030e0790u, buf, 0x75ede21bu);
    callVoid(0x031f9d70u, buf, 2u);
    return match != 0u ? 1u : 0u;
}

void dragonIceRootEnter_0256fdb4(u8* self, u8* param) {
    static constexpr RttiEntry kActorRtti{0x104867c4u, 0x104867c0u, 0x100e2c70u};
    callVoid(0x025796c8u, self, param);
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kActorRtti);
    if (actor != nullptr && readU32(actor + 0x16dcu) == 3u) {
        if (callU32(0x030ea2f4u, self) != 0u) {
            callVoid(0x0256fc08u, self, 1u);
        }
        if (callU32(0x02013a90u, actor) != 0u) {
            botw::GuestLocal<std::array<u8, 8>> keyStr;
            writeSafeString(keyStr.ptr()->data(), 0x100e2e98u);
            callVoid(0x020140f0u, actor, keyStr.ptr()->data());
        }
    }
}

f32 readActorStateFloat_0218f820(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x1003abbcu};
    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kActorRtti);
    f32 result = readF32(readPtr(self + 0x48u));
    if (actor != nullptr) {
        const s32 mode = readS32(actor + 0x768u);
        u32 flags = 0u;
        if (mode == 6 || mode == 7) {
            flags = readU32(actor + 0x76cu);
        } else if (readU8(actor + 0x950u) == 0u) {
            flags = readU32(actor + 0x878u);
        } else {
            flags = readU32(actor + 0x93cu);
        }
        if ((flags & 6u) != 0u) {
            result = readF32(readPtr(self + 0x4cu));
        }
    }
    return result;
}

u32 resolveAndAssignActorString_02af23a8(u8* outStr, u8* actor, u8* key) {
    if (readPtr(actor + 0x390u) == nullptr ||
        callU32(0x0315b818u, readPtr(actor + 0x390u), outStr, key) == 0u) {
        botw::GuestLocal<std::array<u8, 12>> buf;
        u8* const foundCstr = buf.ptr()->data() + 0x00u;
        u8* const strView = buf.ptr()->data() + 0x04u;
        writeU32(foundCstr, 0u);
        if (callU32(0x03420f1cu, actor + 0x40cu, foundCstr, key) == 0u) {
            callVoid(readU32(readPtr(outStr + 0x04u) + 0x14u), outStr,
                     guestPtr(kEmptySafeStringAddr));
            return 0u;
        }
        writeSafeString(strView, readU32(foundCstr));
        callVoid(readU32(readPtr(outStr + 0x04u) + 0x14u), outStr, strView);
    }
    return 1u;
}

void dispatchActorTagActionOrFallback_02004e84(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    u8* const tagMgr = readPtr(readPtr(self + 0x39cu) + 0x68u);
    if (tagMgr != nullptr && callU32(0x0371b140u, tagMgr, 0x19f6c13au) != 0u) {
        u8* const target = castActorRttiUncond(callPtr(0x0378af6cu, self), kActorRtti);
        if (target != nullptr) {
            callVoid(readU32(readPtr(target + 0xe8u) + 0xfcu), target);
            return;
        }
    }
    callVoid(0x02af42ecu, self);
}

void writeSubActorState934_024b4ac8(u8* self, u32 value) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kDerivedRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};
    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kDerivedRtti);
    if (actor != nullptr) {
        writeU32(actor + 0x934u, value);
    }
}

u8 checkWorldPosAvailability_026d88f0(u8* self, u8* pos) {
    u8* const mgr = readGuestPtr(0x10463578u);
    u8 result = 1u;
    if (mgr != nullptr) {
        const s32 mode = readS32(readPtr(self + 0x20u));
        if (mode == 0) {
            bool found = true;
            if (callU32(0x029fc380u, mgr, pos, 0u) == 0u &&
                callU32(0x029fc3b4u, mgr, pos, 1u) == 0u) {
                found = false;
            }
            result = found ? 0u : 1u;
        } else if (mode == 1) {
            result = static_cast<u8>((callU32(0x029fc380u, mgr, pos, 0u) ^ 1u) & 0xffu);
        } else if (mode == 2) {
            result = static_cast<u8>((callU32(0x029fc3b4u, mgr, pos, 1u) ^ 1u) & 0xffu);
        }
    }
    return result;
}

u32 checkWorldSlotCondition_029f2158(u8* self, u8* entry, u8* pos) {
    u8* const mgr = readGuestPtr(0x10463578u);
    const s32 argVal = static_cast<s32>(readS8(readPtr(entry + 0x08u) + 0x99u));
    if (callU32(0x029f20dcu, self, pos, argVal, entry) == 0u) {
        const s8 state = readS8(self + 0x0au);
        if ((state == -1 || callU32(0x029fc53cu, mgr, pos) == 0u) &&
            callU32(0x029f12d0u, self, entry, argVal, pos) != 0u) {
            if (state == -1 || state == -2 ||
                callU32(0x029fcbfcu, readGuestPtr(0x10463578u), entry, pos) == 0u) {
                return 1u;
            }
        }
    }
    return 0u;
}

} // namespace uking

BOTW_EXPORT(0x02a404d0, &uking::updateActorHandlePollState_02a404d0);
BOTW_EXPORT(0x02003d48, &uking::forwardSubActorSlotAction_02003d48);
BOTW_EXPORT(0x02afedec, &uking::checkSubActorFlag0x709_02afedec);
BOTW_EXPORT(0x027495ec, &uking::queryActorLineTraceHit_027495ec);
BOTW_EXPORT(0x0260d6e0, &uking::updateModelBoneAndBounds_0260d6e0);
BOTW_EXPORT(0x020060dc, &uking::checkSubActorFlag90cBit1_020060dc);
BOTW_EXPORT(0x020061d8, &uking::checkSubActorFlag90cBit8_020061d8);
BOTW_EXPORT(0x020062d4, &uking::readSubActorFloat8d8_020062d4);
BOTW_EXPORT(0x0202d128, &uking::checkSubActorFlagB34Bit2_0202d128);
BOTW_EXPORT(0x0202d224, &uking::checkSubActorFlagB34Bit13_0202d224);
BOTW_EXPORT(0x0202d534, &uking::checkSubActorFlagB34Bit18_0202d534);
BOTW_EXPORT(0x0202d734, &uking::readSubActorVecBccOrZero_0202d734);
BOTW_EXPORT(0x0247a444, &uking::readSubActorFloat8e8_0247a444);
BOTW_EXPORT(0x0248a968, &uking::checkSubActorFlagEa4Bit9_0248a968);
BOTW_EXPORT(0x024b3074, &uking::querySubActorNameStr_024b3074);
BOTW_EXPORT(0x024b4588, &uking::querySubActorFloat0249f5ec_024b4588);
BOTW_EXPORT(0x0203fa4c, &uking::initActorSubSlotFromParam_0203fa4c);
BOTW_EXPORT(0x02249b20, &uking::resolveSubActionOrFallback_02249b20);
BOTW_EXPORT(0x02186844, &uking::updateActorCountdownAction_02186844);
BOTW_EXPORT(0x0257d094, &uking::triggerDragonFlagAndAction_0257d094);
BOTW_EXPORT(0x0289eb28, &uking::readActorEntryByteAc_0289eb28);
BOTW_EXPORT(0x02af78b8, &uking::forwardSubActorSlot029517e8_02af78b8);
BOTW_EXPORT(0x02005fe4, &uking::readSubActorSlot7d8OrFallback_02005fe4);
BOTW_EXPORT(0x02020b40, &uking::querySubActor02019304_02020b40);
BOTW_EXPORT(0x0202d320, &uking::querySubActor0202c038_0202d320);
BOTW_EXPORT(0x0204d2c0, &uking::readSubActorStateE9c_0204d2c0);
BOTW_EXPORT(0x0247ae90, &uking::checkSubActorFlagB78Bit2_0247ae90);
BOTW_EXPORT(0x024b3274, &uking::querySubActor0249eafc_024b3274);
BOTW_EXPORT(0x024b3850, &uking::readSubActorState938_024b3850);
BOTW_EXPORT(0x024b3b50, &uking::readSubActorFieldAe0Ptr_024b3b50);
BOTW_EXPORT(0x024b3d60, &uking::querySubActor0249f7c8_024b3d60);
BOTW_EXPORT(0x024b3e58, &uking::querySubActor0249ff24_024b3e58);
BOTW_EXPORT(0x024b4054, &uking::querySubActor0249f404_024b4054);
BOTW_EXPORT(0x024b4250, &uking::querySubActor0339a2b4_024b4250);
BOTW_EXPORT(0x024b4490, &uking::querySubActor0249f46c_024b4490);
BOTW_EXPORT(0x02afecf4, &uking::readSubActorStateA18_02afecf4);
BOTW_EXPORT(0x026a4af0, &uking::releaseNamedActorLinkSlot_026a4af0);
BOTW_EXPORT(0x023bdfb4, &uking::calcScaledActorValueA_023bdfb4);
BOTW_EXPORT(0x023d7a80, &uking::calcScaledActorValueB_023d7a80);
BOTW_EXPORT(0x026fd298, &uking::checkActorAlertOrStateFlag_026fd298);
BOTW_EXPORT(0x024b3470, &uking::checkSubActorEntry9Byte9c_024b3470);
BOTW_EXPORT(0x024b3564, &uking::checkSubActorEntry9ByteBc_024b3564);
BOTW_EXPORT(0x024b3658, &uking::checkSubActorEntry9Byte7c_024b3658);
BOTW_EXPORT(0x029aadc0, &uking::zoraHeroRelicBattleRidePlayerHandleMsg_029aadc0);
BOTW_EXPORT(0x0250b22c, &uking::resolveActorTargetNode_0250b22c);
BOTW_EXPORT(0x0285fc50, &uking::checkActorAnyActionActive_0285fc50);
BOTW_EXPORT(0x02023988, &uking::initWeakPointGuardState_02023988);
BOTW_EXPORT(0x0240639c, &uking::flushActorEffectSlot_0240639c);
BOTW_EXPORT(0x0247a354, &uking::forwardSubActor0247966c_0247a354);
BOTW_EXPORT(0x0284adcc, &uking::constructRailMoveRemainsChild_0284adcc);
BOTW_EXPORT(0x029f26a0, &uking::checkTerrainOrActorSlotState_029f26a0);
BOTW_EXPORT(0x0247bbc4, &uking::querySubSlotHandleTag_0247bbc4);
BOTW_EXPORT(0x0256fdb4, &uking::dragonIceRootEnter_0256fdb4);
BOTW_EXPORT(0x0218f820, &uking::readActorStateFloat_0218f820);
BOTW_EXPORT(0x02af23a8, &uking::resolveAndAssignActorString_02af23a8);
BOTW_EXPORT(0x02004e84, &uking::dispatchActorTagActionOrFallback_02004e84);
BOTW_EXPORT(0x024b4ac8, &uking::writeSubActorState934_024b4ac8);
BOTW_EXPORT(0x026d88f0, &uking::checkWorldPosAvailability_026d88f0);
BOTW_EXPORT(0x029f2158, &uking::checkWorldSlotCondition_029f2158);
