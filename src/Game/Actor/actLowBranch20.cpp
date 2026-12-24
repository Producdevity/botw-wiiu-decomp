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

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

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

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return ptr != nullptr ? 1u : 0u;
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

[[maybe_unused]] inline const u8* getRttiSlotValueFirst(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
        writeGuestU32(entry.guardAddr, 1u);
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

[[maybe_unused]] inline u32 readModelMeshKey(u8* modelMgr, u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 8>> nameStr;
    writeSafeString(nameStr.ptr()->data(), nameAddr);
    return callU32(0x039860ecu, modelMgr, nameStr.ptr()->data());
}

[[maybe_unused]] inline void setModelMeshVisible(u8* modelMgr, u32 packedKey, u32 visible) {
    const u32 groupIdx = static_cast<u32>(static_cast<s32>(packedKey) >> 16);
    const s32 meshIdx = static_cast<s32>(static_cast<s16>(packedKey & 0xffffu));
    if (groupIdx != 0xffffffffu && meshIdx != -1) {
        u8* slot = nullptr;
        if (groupIdx < readU32(modelMgr + 0x1cu)) {
            slot = readPtr(readPtr(modelMgr + 0x24u) + groupIdx * 4u);
        }
        u8* const mesh = readPtr(slot);
        callVoid(readU32(readPtr(mesh + 0x74u) + 0x1b4u), mesh, meshIdx, visible);
    }
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void releaseRefCountedField(u8* fieldPtr, const RttiEntry& rtti) {
    u8* obj = readPtr(fieldPtr);
    const u8* rttiSlot = getRttiSlot(rtti);
    if (obj == nullptr || callU32(readU32(readPtr(obj) + 0x0cu), obj, rttiSlot) == 0u) {
        obj = nullptr;
    }
    if (obj != nullptr) {
        const s32 refCount = readS32(obj + 0x14u);
        if (refCount > 0) {
            const s32 nextCount = refCount - 1;
            writeS32(obj + 0x14u, nextCount);
            if (nextCount < 1) {
                writeU32(fieldPtr, 0u);
                callVoid(readU32(readPtr(obj) + 0x1cu), obj, 3u);
            }
        }
    }
}

[[maybe_unused]] inline f32 readNanConst(u32 guardAddr, u32 valAddr) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(valAddr, 0x7fc00000u);
        writeGuestU32(guardAddr, 1u);
    }
    return readGuestF32(valAddr);
#else
    (void)guardAddr;
    (void)valAddr;
    return std::bit_cast<f32>(0x7fc00000u);
#endif
}

} // namespace

namespace uking {

u32 checkIndexedSlotAction_02018b70(u8* actor, u32 index);

void underWaterDepthSelectCalc_0294b1b8(u8* self) {
    if (readU8(readPtr(self + 0x24u)) != 0u) {
        return;
    }

    const u32 depthOk = callU32(0x0294b0a4u, self);
    if (readU8(readPtr(self + 0x28u)) != 0u && depthOk != 0u) {
        if (checkAiActionActive(self, 0x1016d058u) != 1u) {
            callVoid(0x037b8284u, self, guestPtr(0x1016d058u), 0u);
            return;
        }
    }

    u8* const child = callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
    if (callU32(readU32(readPtr(child + 0x0cu) + 0x34u), child) == 0u) {
        return;
    }

    const u32 actionNameAddr = (depthOk == 0u) ? 0x1016d060u : 0x1016d058u;
    if (checkAiActionActive(self, actionNameAddr) == 1u) {
        return;
    }
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), 0u);
}

u8* findHorseLinkedActor_02038a98(u8* unused, u8* actor, u8* slotArray) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x1000718cu};
    static constexpr RttiEntry kTargetRtti{0x10486b3cu, 0x10486b40u, 0x10007244u};
    (void)unused;

    if (actor == nullptr || readPtr(actor + 0xa4u) == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> nameBuf;
    callVoid(0x03485b3cu, readPtr(actor + 0xa4u), nameBuf.ptr()->data());
    const u32 slotIdx = callU32(0x020370ccu, slotArray, nameBuf.ptr()->data());

    u8* candidate = nullptr;
    if (slotIdx < 4u) {
        u8* const slot = slotArray + 4u + slotIdx * 0x0cu;
        candidate = castActorRttiUncond(callPtr(0x0378de50u, slot, 0u, 0u), kActorRtti);
    }
    return castActorRttiUncond(candidate, kTargetRtti);
}

void setActorHoldFlag_021d0f30(u8* self, u32 enabled) {
    writeU8(self + 0x18u, static_cast<u8>(enabled));

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x10046398u);

    if (enabled == 0u) {
        callVoid(0x0339bd38u, readPtr(self + 0x00u), keyStr.ptr()->data());
        callVoid(0x0339a0c4u, readPtr(self + 0x00u));
        if (readU8(readPtr(self + 0x1cu)) != 0u) {
            u8* const actor = readPtr(self + 0x00u);
            u8* const nameStr = callPtr(0x033a4318u);
            callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);
            u8* const node =
                callPtr(0x037a7f44u, actor, readPtr(nameStr + 0x00u), guestPtr(0x10046390u));
            if (node != nullptr) {
                callVoid(0x03485f68u, node);
            }
        }
        return;
    }

    callVoid(0x0339bd18u, readPtr(self + 0x00u), keyStr.ptr()->data());
    callVoid(0x0339a080u, readPtr(self + 0x00u));
    if (readU8(readPtr(self + 0x1cu)) != 0u) {
        u8* const actor = readPtr(self + 0x00u);
        u8* const nameStr = callPtr(0x033a4318u);
        callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);
        u8* const node =
            callPtr(0x037a7f44u, actor, readPtr(nameStr + 0x00u), guestPtr(0x10046390u));
        if (node != nullptr) {
            callVoid(0x03485e4cu, node);
        }
    }
}

void enableModelMeshVisibility_02957048(u8* actor) {
    u8* const modelMgr = readPtr(actor + 0x330u);
    if (modelMgr == nullptr) {
        return;
    }

    const u32 keyA = readModelMeshKey(modelMgr, 0x1016d71cu);
    const u32 groupA = static_cast<u32>(static_cast<s32>(keyA) >> 16);
    if (groupA != 0xffffffffu && static_cast<s16>(keyA & 0xffffu) != -1) {
        callVoid(0x03986184u, modelMgr, 0u);
        setModelMeshVisible(modelMgr, keyA, 1u);
    }

    const u32 keyB = readModelMeshKey(modelMgr, 0x1016d72cu);
    setModelMeshVisible(modelMgr, keyB, 1u);
}

void handleResetTargetPosMsg_020337a8(u8* actor, u8* msg) {
    const u32 msgIdA = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
    if (msgIdA == 0x3000003u) {
        const f32 nanA = readNanConst(0x10485d38u, 0x10486b1cu);
        writeF32(actor + 0xf8cu, nanA);
        writeF32(actor + 0xf90u, nanA);
        writeF32(actor + 0xf94u, nanA);
        const f32 nanB = readNanConst(0x10485d38u, 0x10486b1cu);
        writeF32(actor + 0xf98u, nanB);
        writeF32(actor + 0xf9cu, nanB);
        writeF32(actor + 0xfa0u, nanB);
    } else {
        const u32 msgIdB = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
        if (msgIdB == 0x3000004u) {
            const f32 nanA = readNanConst(0x10485d38u, 0x10486b1cu);
            writeF32(actor + 0xf8cu, nanA);
            writeF32(actor + 0xf90u, nanA);
            writeF32(actor + 0xf94u, nanA);
            const f32 nanB = readNanConst(0x10485d38u, 0x10486b1cu);
            writeF32(actor + 0xf98u, nanB);
            writeF32(actor + 0xfa0u, nanB);
            writeF32(actor + 0xf9cu, nanB);
        }
    }

    callVoid(0x0201f0b4u, actor, msg);
}

void dispatchActorParamPack_025e7714(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100f1424u};

    botw::GuestLocal<std::array<u8, 0x698>> storage;
    u8* const base = storage.ptr()->data();
    u8* const keyStr = base + 0x00u;
    u8* const paramPack = base + 0x08u;

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x025e9204u);
    writeU32(base + 0x688u, 0u);

    u8* const actor = readPtr(self + 0x00u);
    u8* const handleSlot = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);
    if (handleSlot != nullptr) {
        u8* const target = castActorRttiUncond(
            callPtr(0x0378de50u, handleSlot + 0x08u, 0u, readU32(handleSlot + 0x00u)), kActorRtti);
        writeSafeString(keyStr, 0x100f14f0u);
        callVoid(0x030ecec8u, paramPack, target, keyStr, 0xffffffffu);
    }

    callVoid(0x037b8284u, self, guestPtr(0x100f14f8u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x025e92a0u, 0u, 0u);
}

u32 checkSubActorFlagBit7_02006524(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kTargetRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x10001b00u);
    callVoid(0x030e3a98u, self, 0u, keyStr.ptr()->data());
    return (readU16(actor + 0x90cu) >> 7u) & 1u;
}

u32 querySubActorState_0200a8c0(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10002198u};
    static constexpr RttiEntry kTargetRtti{0x10486330u, 0x10486334u, 0x100021f8u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x10002254u);
    callVoid(0x030e3a98u, self, 0u, keyStr.ptr()->data());
    return callU32(0x02008648u, actor);
}

u32 readSubActorPosAndBit26_0247ac44(u8* self, u8* outVec3) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c04ecu};
    static constexpr RttiEntry kTargetRtti{0x10486d90u, 0x10486d94u, 0x100c050cu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }

    copyVec3(outVec3, actor + 0xcd0u);
    return (readU32(actor + 0xb7cu) & 0x04000000u) != 0u ? 1u : 0u;
}

u32 handleActorMsg0x8000071_02957474(u8* msg, u8* ctx, u8* actorA, u8* actorB) {
    const u32 msgId = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
    if (msgId != 0x8000071u) {
        return callU32(0x02b34e4cu, ctx, msg, actorA, actorB);
    }

    u8* const target = (actorB != nullptr) ? actorB : actorA;
    if (callU32(0x02b78530u, target) != 0u || callU32(0x02b78580u, target) != 0u) {
        writeU8(ctx + 0x2du, 0u);
        const u32 flag = (readU8(ctx + 0x28u) == 1u) ? 1u : 0u;
        if (callU32(0x02b783a0u, target, flag, 0u) != 0u) {
            writeU8(ctx + 0x2cu, 1u);
            return 1u;
        }
        writeU8(ctx + 0x1cu, 1u);
        const u8* const vec4 = callPtr(readU32(readPtr(msg) + 0x14u), msg);
        for (u32 i = 0u; i < 4u; ++i) {
            writeU32(ctx + 0x0cu + i * 4u, readU32(vec4 + i * 4u));
        }
    }
    return 1u;
}

u32 readSubActorBlackboardByte_02007008(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kTargetRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> storage;
    u8* const outPtrSlot = storage.ptr()->data() + 0x00u;
    u8* const keyStr = storage.ptr()->data() + 0x04u;
    writeSafeString(keyStr, 0x10001be0u);
    if (callU32(0x0315bc74u, readPtr(actor + 0x390u), outPtrSlot, keyStr) != 0u) {
        return readU8(readPtr(outPtrSlot));
    }
    return 0u;
}

void dispatchActorActionC_0294caa0(u8* actor, s32 index, u32 arg) {
    static constexpr RttiEntry kTypeA{0x10486330u, 0x10486334u, 0x1016d5acu};
    static constexpr RttiEntry kTypeB{0x104868f4u, 0x104868f8u, 0x1016d58cu};

    if (index < 0) {
        return;
    }
    if (checkVptrRttiUncond(actor, 0xe8u, kTypeA)) {
        callVoid(0x02007f90u, actor, index, arg);
        return;
    }
    if (checkVptrRttiUncond(actor, 0xe8u, kTypeB)) {
        callVoid(0x0202bbf0u, actor, index, arg);
    }
}

void dispatchActorActionD_0294cbcc(u8* actor, s32 index, u32 arg) {
    static constexpr RttiEntry kTypeA{0x10486330u, 0x10486334u, 0x1016d5acu};
    static constexpr RttiEntry kTypeB{0x104868f4u, 0x104868f8u, 0x1016d58cu};

    if (index < 0) {
        return;
    }
    if (checkVptrRttiUncond(actor, 0xe8u, kTypeA)) {
        callVoid(0x02008040u, actor, index, arg);
        return;
    }
    if (checkVptrRttiUncond(actor, 0xe8u, kTypeB)) {
        callVoid(0x0202bca0u, actor, index, arg);
    }
}

void destroyLargeActorSubSystem_029ef4c8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    if (readPtr(self + 0x1cu) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(self + 0x1cu));
        callVoid(readU32(readPtr(heap + 0x0cu) + 0x3cu), heap, readPtr(self + 0x1cu));
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x1cu, 0u);
    }

    callVoid(0x029ef388u, self);

    if (readPtr(self + 0x7240u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(self + 0x7240u));
        callVoid(readU32(readPtr(heap + 0x0cu) + 0x3cu), heap, readPtr(self + 0x7240u));
        writeU32(self + 0x723cu, 0u);
        writeU32(self + 0x7240u, 0u);
    }

    callVoid(0x029ef454u, self + 0x719cu, 2u);
    callVoid(0x029ef454u, self + 0x7100u, 2u);
    callVoid(0x029ef454u, self + 0x7064u, 2u);
    callVoid(0x0420cd64u, self + 0x5cu, 0x100u, 0x70u, 0x029f4e4cu, 0u, 0u);
    callVoid(0x030bb614u, self + 0x20u, 2u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void disableModelMeshVisibility_02956cb8(u8* actor) {
    u8* const modelMgr = readPtr(actor + 0x330u);
    if (modelMgr == nullptr) {
        return;
    }

    setModelMeshVisible(modelMgr, readModelMeshKey(modelMgr, 0x1016d6acu), 0u);
    setModelMeshVisible(modelMgr, readModelMeshKey(modelMgr, 0x1016d6c4u), 0u);
}

u32 readSubActorTransformCol3_0247aa08(u8* self, u8* outVec3) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c04ecu};
    static constexpr RttiEntry kTargetRtti{0x10486d90u, 0x10486d94u, 0x100c050cu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }

    writeU32(outVec3 + 0x00u, readU32(actor + 0x204u));
    writeU32(outVec3 + 0x04u, readU32(actor + 0x214u));
    writeU32(outVec3 + 0x08u, readU32(actor + 0x224u));
    return 1u;
}

u32 checkLinkedActorBit25_024a7224(u8* actor) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486320u, 0x10486324u, 0x100c4d58u};

    u8* const baseActor =
        castActorRttiUncond(callPtr(0x0378de50u, actor + 0x578u, 0u, 0u), kActorRtti);
    if (baseActor == nullptr || callU32(0x03396334u, baseActor) == 0u) {
        return 0u;
    }

    u8* const target = castActorRttiUncond(baseActor, kTargetRtti);
    if (target != nullptr && ((readU32(target + 0x844u) >> 0x19u) & 1u) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkIndexedSlotAction_02018b70(u8* actor, u32 index) {
    static constexpr RttiEntry kHorseRtti{0x10486440u, 0x104864a4u, 0x10003f24u};

    const u32 shift = index & 0x3fu;
    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
    if ((static_cast<u32>(readU8(actor + 0xa08u)) & (bit & 0xffu)) == 0u) {
        return 0u;
    }

    u8* slot = readPtr(actor + 0x83cu);
    if (index < readU32(actor + 0x838u)) {
        slot += index * 0x0cu;
    }

    u8* const horse = castActorRttiUncond(callPtr(0x0378de50u, slot, 0u, 0u), kHorseRtti);
    if (horse != nullptr) {
        u8* const vtable = readPtr(horse + 0xe8u);
        u8* const emptyLink = callPtr(0x02b62ba8u);
        if (callU32(readU32(vtable + 0x4c4u), horse, emptyLink) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

void dispatchByActorLink0x818_02652514(u8* self) {
    static constexpr RttiEntry kTargetRtti{0x10486b3cu, 0x10486b40u, 0x10100848u};
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10100828u};

    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kTargetRtti);
    if (actor != nullptr) {
        u8* const linked =
            castActorRttiUncond(callPtr(0x0378de50u, actor + 0x818u, 0u, 0u), kActorRtti);
        if (linked != nullptr) {
            callVoid(0x02652288u, self);
            return;
        }
    }
    callVoid(0x0265222cu, self);
}

u32 checkTargetDistanceAndAction_027f49e4(u8* self) {
    u8* const actor = readPtr(self + 0x00u);
    const f32 dz = readF32(self + 0x120u) - readF32(actor + 0x224u);
    const f32 dx = readF32(self + 0x118u) - readF32(actor + 0x204u);
    const f32 distSq = dx * dx + dz * dz;

    f32 invDist = readGuestF32(0x10138d58u);
    const f32 maxDist = readGuestF32(0x10138ebcu);
    if (invDist < distSq) {
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(distSq)));
        const f32 three = readGuestF32(0x10138d94u);
        const f32 half = readGuestF32(0x10138d90u);
        invDist = -(est * est * distSq - three) * (est * half);
    }
    const bool inRange = !((invDist * distSq) > maxDist);

    u8* const subResult =
        callPtr(readU32(readPtr(self + 0x0cu) + 0x13cu), self, readPtr(self + 0x6cu) + 0x850u);
    if (callU32(0x027f109cu, self) != 0u && inRange &&
        callU32(readU32(readPtr(self + 0x0cu) + 0x134u), self) != 0u && subResult == nullptr) {
        return 1u;
    }
    return 0u;
}

u32 fixableLiftableHandleMessage_0261503c(u8* self, u8* msg) {
    u8* const actor = readPtr(self + 0x00u);
    bool handled = false;
    const u32 msgIdA = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
    if (msgIdA == 0x3000004u) {
        u8* const sub = callPtr(0x02b62bc8u, actor);
        if (sub != nullptr && static_cast<s32>(callU32(0x02ae88e0u, sub)) > 0) {
            handled = true;
        }
    }

    const u32 msgIdB = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
    if (msgIdB != 0x3000014u && !handled) {
        return callU32(0x028a5080u, self, msg);
    }

    u8* const phys = readPtr(actor + 0xf4u);
    if (phys != nullptr && callU32(0x02614decu, self) != 0u) {
        callVoid(0x03489294u, phys, 0u);
    }
    return 1u;
}

u32 hasSubActorValidName_0202d418(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kTargetRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr || readPtr(actor + 0x404u) == nullptr) {
        return 0u;
    }
    return readU8(readPtr(readPtr(actor + 0x404u) + 0x60u)) != readGuestU8(kEmptyStringAddr) ? 1u
                                                                                             : 0u;
}

u32 checkSubActorSignedPair_024b4684(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    if (readU8(actor + 0x5f8u) == 0xffu && readU8(actor + 0x5f9u) == 0u) {
        return 0u;
    }
    return 1u;
}

u32 checkActorAlertRange_0276e6c8(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x10129800u};

    u8* const enemy = castActorRttiUncond(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr && !(readF32(enemy + 0x9f4u) > readGuestF32(0x1012984cu)) &&
        callU32(0x0276e428u, self) != 0u && callU32(0x0276e530u, self) != 0u &&
        callU32(0x0276e6acu, self) != 0u) {
        const u32 level = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        if (callU32(0x02a26484u, readGuestPtr(0x1046378cu) + 0x3d0u, readPtr(self + 0x00u),
                    (level >> 0x1cu) + 0x50u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u32 testSubActorFlagMask_020b051c(u8* self, u16 mask) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10014400u};
    static constexpr RttiEntry kTargetRtti{0x10487250u, 0x1048724cu, 0x10014448u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU16(actor + 0xb4cu) & mask) != 0u ? 1u : 0u;
}

u32 forwardToSubActor0x0209c910_0247ab2c(u8* self, u32 val) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c04ecu};
    static constexpr RttiEntry kTargetRtti{0x10486d90u, 0x10486d94u, 0x100c050cu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    callVoid(0x0209c910u, actor, val);
    return 1u;
}

u32 forwardToSubActorField7f4_0247ad78(u8* self, u32 val) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c04ecu};
    static constexpr RttiEntry kTargetRtti{0x10486d90u, 0x10486d94u, 0x100c050cu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    callVoid(0x03488aecu, readPtr(actor + 0x7f4u), val);
    return 1u;
}

u32 readSubActorTableEntry_0200403c(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100011c0u};
    static constexpr RttiEntry kTargetRtti{0x10486468u, 0x1048646cu, 0x100011e0u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0x1ffu;
    }

    u8* const sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryPtr = readPtr(sub + 0x244u);
    if (0x44u < readU32(sub + 0x240u)) {
        entryPtr += 0x44u * 4u;
    }
    return readU32(readPtr(entryPtr) + 0x2cu);
}

void destroyActorHolderA_021f6280(u8* self, u32 flags) {
    static constexpr RttiEntry kHolderRtti{0x10488980u, 0x10488984u, 0x1004f180u};

    if (self == nullptr) {
        return;
    }

    if (toGuestAddr(self) + 0x14u != 0u && readPtr(self + 0x14u) != nullptr) {
        releaseRefCountedField(readPtr(self + 0x14u), kHolderRtti);
        writeU32(self + 0x14u, 0u);
    }

    callVoid(0x030eb73cu, self + 0x04u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 checkSubActorBit9AndState_024b3c48(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    if (((readU16(actor + 0xa14u) >> 9u) & 1u) != 0u && callU32(0x024a0e18u, actor) != 0u) {
        return 1u;
    }
    return 0u;
}

void setStatusBitIfHandleValid_02833b88(u8* self, u32 unused2, u32 unused3, u32 unused4,
                                        u32 unused5, const u8* indexPtr, u8* statusObj) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x10141348u};
    static constexpr RttiEntry kStatusRtti{0x10486258u, 0x10486b80u, 0x10141328u};
    (void)unused2;
    (void)unused3;
    (void)unused4;
    (void)unused5;

    if (readS32(indexPtr) == -1) {
        return;
    }

    u8* const actor = castActorRttiUncond(readPtr(readPtr(self + 0x08u) + 0x08u), kEnemyRtti);
    if (actor == nullptr || readPtr(actor + 0x550u) == nullptr) {
        return;
    }
    if (callU32(0x02b0bd8cu, readPtr(actor + 0x550u)) == 0u) {
        return;
    }

    if (checkVptrRttiUncond(statusObj, 0x00u, kStatusRtti)) {
        writeU32(statusObj + 0x04u, readU32(statusObj + 0x04u) | 0x00200000u);
    }
}

void updateActorBoneAndTarget_022ffa94(u8* self) {
    u8* const actor = readPtr(self + 0x00u);
    if (callU32(0x03394870u, actor, 0xd4adbe71u) != 0u && readPtr(actor + 0xf4u) != nullptr) {
        callVoid(0x0348957cu, readPtr(actor + 0xf4u), self + 0x18u);
    }

    if (callU32(readU32(readPtr(self + 0x0cu) + 0x104u), self, self + 0x18u,
                readU32(self + 0x10u)) != 0u) {
        callVoid(0x030ea2ccu, self);
    }

    botw::GuestLocal<std::array<u8, 0x90>> mtxStorage;
    u8* const base = mtxStorage.ptr()->data();
    u8* const mtxA = base + 0x00u;
    u8* const mtxB = base + 0x30u;
    u8* const mtxC = base + 0x60u;

    callVoid(0x037985e0u, actor, mtxA);
    callVoid(0x03c7006cu, mtxB, readF32(self + 0x18u), readF32(self + 0x1cu),
             readF32(self + 0x20u));

    u8* const phys = readPtr(actor + 0xf4u);
    if (phys != nullptr) {
        u8* const worldMgr = readPtr(readGuestPtr(0x1047c3d8u) + 0xf0u);
        if (worldMgr != nullptr) {
            callVoid(0x034d3b80u, mtxC, worldMgr, actor + 0x3b8u, mtxB);
            callVoid(0x03c6fe5cu, mtxC, mtxB);
        }
        writeU32(mtxA + 0x0cu, readU32(mtxB + 0x0cu));
        writeU32(mtxA + 0x1cu, readU32(mtxB + 0x1cu));
        writeU32(mtxA + 0x2cu, readU32(mtxB + 0x2cu));
        callVoid(0x03489a80u, phys, mtxA, readGuestF32(0x1007de20u));
    }
}

u32 checkLinkedActorProximity_02599308(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x100e89b8u};

    u8* const handleSlot = readPtr(self + 0x20u);
    if (handleSlot == nullptr || callU32(0x0378da88u, handleSlot) == 0u) {
        return 0u;
    }

    u8* const target = castActorRttiUncond(callPtr(0x0378de50u, handleSlot, 0u, 0u), kActorRtti);
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* const pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(target + 0x204u));
    writeU32(pos + 0x04u, readU32(target + 0x214u));
    writeU32(pos + 0x08u, readU32(target + 0x224u));

    const f32 dist = readF32(readPtr(self + 0x28u));
    u8* const actor = readPtr(self + 0x00u);
    return callU32(0x02b66890u, pos, actor + 0x1f8u, dist) == 0u ? 1u : 0u;
}

u32 checkSubActorTableFlagA_02af6e64(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x101a8f60u};

    u8* const actor = castActorRttiIfNonNull(readPtr(self + 0x04u), kActorRtti);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const subA = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryPtrA = readPtr(subA + 0x244u);
    if (6u < readU32(subA + 0x240u)) {
        entryPtrA += 6u * 4u;
    }
    if (readU8(readPtr(entryPtrA) + 0x2cu) != 0u) {
        return 1u;
    }

    u8* const subB = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryPtrB = readPtr(subB + 0x244u);
    if (6u < readU32(subB + 0x240u)) {
        entryPtrB += 6u * 4u;
    }
    if (readU8(readPtr(entryPtrB) + 0x3cu) != 0u && callU32(0x0339a0d0u, actor) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 checkSubActorTableFlagB_02af6f78(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x101a8f60u};

    u8* const actor = castActorRttiIfNonNull(readPtr(self + 0x04u), kActorRtti);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const subA = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryPtrA = readPtr(subA + 0x244u);
    if (6u < readU32(subA + 0x240u)) {
        entryPtrA += 6u * 4u;
    }
    if (readU8(readPtr(entryPtrA) + 0x4cu) != 0u) {
        return 1u;
    }

    u8* const subB = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entryPtrB = readPtr(subB + 0x244u);
    if (6u < readU32(subB + 0x240u)) {
        entryPtrB += 6u * 4u;
    }
    if (readU8(readPtr(entryPtrB) + 0x3cu) != 0u && callU32(0x0339a0d0u, actor) == 0u) {
        return 1u;
    }
    return 0u;
}

u32 airOctaFlyUpHandleMessage_024c5324(u8* self, u8* msg) {
    const u32 msgId = readU32(callPtr(readU32(readPtr(msg) + 0x24u), msg));
    if (msgId != 0x80000c8u) {
        return 0u;
    }

    u8* const payload = callPtr(readU32(readPtr(msg) + 0x2cu), msg);
    const u32 ready = callU32(0x024c4b34u, self);
    if (payload != nullptr && ready != 0u) {
        const s32 kind = readS32(payload);
        if (kind == 3) {
            callVoid(0x037b8284u, self, guestPtr(0x100c80bcu), 0u);
        } else if (kind == 4) {
            callVoid(0x030ea2ccu, self);
        }
    }
    return 1u;
}

u32 testSubActorBitfieldA0c_02020c38(u8* self, u32 mask) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kTargetRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0xa0cu) & mask) != 0u ? 1u : 0u;
}

u32 querySubActorSlotBf0_0202107c(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kTargetRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    u8* const slot = callPtr(0x031271f0u, actor + 0xbf0u, arg);
    return callU32(0x0378da88u, slot);
}

u32 queryBehaviorActorFlag_0281f6f0(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1013e8d4u};
    static constexpr RttiEntry kNodeRtti{0x10486254u, 0x10486510u, 0x1013e8b4u};

    u8* const actor = castActorRttiUncond(readPtr(readPtr(self + 0x08u) + 0x08u), kEnemyRtti);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const node = readPtr(self + 0x08u);
    if (!checkVptrRttiUncond(node, 0x1cu, kNodeRtti)) {
        return 0u;
    }
    return callU32(0x02c1974cu, actor, readU32(node + 0x50u));
}

u32 checkSubActorBit840_022b85d4(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10486328u, 0x1048632cu, 0x10073888u};
    static constexpr RttiEntry kTargetRtti{0x10486320u, 0x10486324u, 0x100738a8u};

    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kBaseRtti);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const target = castActorRttiUncond(callPtr(0x03289108u, actor), kTargetRtti);
    if (target != nullptr && ((readU32(target + 0x840u) >> 0x10u) & 1u) != 0u) {
        return 1u;
    }
    return 0u;
}

void cleanupActorBaseLink_02a2fe38(u8* actor) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10188408u};

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    writeU8(link + 0x00u, 0u);
    writeU32(link + 0x04u, 0u);
    writeU8(link + 0x08u, 0u);

    if (readS32(actor + 0x3b4u) == -1) {
        callVoid(0x031f9dc0u, link, 0u);
    } else {
        const u32 mgrId = readU32(actor + 0x3b0u);
        u8* const lock = callPtr(0x0378d87cu, mgrId);
        u8* const raw =
            callPtr(0x0378d8dcu, mgrId, readU32(actor + 0x3b4u), readU8(actor + 0x3b8u));
        if (raw != nullptr) {
            u8* const resolved = castActorRttiUncond(raw, kActorRtti);
            callVoid(0x031f9dc0u, link, resolved);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }

    callVoid(0x0247942cu, link);
    callVoid(0x031f9d70u, link, 2u);
}

u32 checkEnemyAttackReady_025beffc(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x100ed21cu};

    if (readS32(readPtr(self + 0x44u)) < 0 || callU32(0x0294d734u, readPtr(self + 0x00u)) == 0u) {
        u8* const enemy = castActorRttiUncond(readPtr(self + 0x00u), kEnemyRtti);
        if (enemy != nullptr && ((readU16(enemy + 0xaa4u) >> 4u) & 1u) != 0u &&
            callU32(0x029511c0u, readPtr(self + 0x00u), readU32(readPtr(self + 0x28u))) == 0u &&
            static_cast<s32>(callU32(0x02951000u, readPtr(self + 0x00u))) < 0) {
            return 1u;
        }
    }
    return 0u;
}

u32 forwardToLinkedActor_02705534(u8* self, u32 val) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1011a2a8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x1011a2f0u};

    u8* const baseActor =
        castActorRttiUncond(callPtr(0x0378af6cu, readPtr(self + 0x00u)), kBaseRtti);
    u8* const target = castActorRttiUncond(baseActor, kTargetRtti);
    if (target == nullptr) {
        return 0u;
    }
    return callU32(0x024a1978u, target, val);
}

u32 querySubActorSlot844A_02020d4c(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kTargetRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x030dff10u, arg, actor + 0x844u);
}

u32 querySubActorSlot844B_02020e5c(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kTargetRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x0378daccu, arg, actor + 0x844u);
}

u32 querySubActorSlot844C_02020f6c(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};
    static constexpr RttiEntry kTargetRtti{0x104867bcu, 0x104867b8u, 0x10003f64u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x0378da58u, actor + 0x844u, arg);
}

u8* findSubActorWithSlot7fc_020067a0(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10001a9cu};
    static constexpr RttiEntry kTargetRtti{0x104864c8u, 0x104864ccu, 0x10001abcu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr || readU8(actor + 0x54u) != 2u ||
        callU32(0x0378da58u, actor + 0x7fcu, arg) == 0u) {
        return nullptr;
    }
    return actor;
}

u32 checkActorDistanceFromTarget_02390274(u8* self) {
    static constexpr RttiEntry kTargetRtti{0x104864c8u, 0x104864ccu, 0x10096c00u};

    u8* const actor = castActorRttiUncond(readPtr(self + 0x00u), kTargetRtti);
    if (actor == nullptr || ((readU16(actor + 0x90cu) >> 3u) & 1u) == 0u) {
        return 0u;
    }

    u8* const curActor = readPtr(self + 0x00u);
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* const pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(curActor + 0x204u));
    writeU32(pos + 0x04u, readU32(curActor + 0x214u));
    writeU32(pos + 0x08u, readU32(curActor + 0x224u));

    const f32 dist = callF32(0x03c6fd44u, self + 0x160u, pos);
    const f32 minDist = readF32(readPtr(self + 0x12cu));
    return !(dist < minDist) ? 1u : 0u;
}

u32 forwardToSubActor0x02007cc4_0200a534(u8* self, u32 arg) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10002198u};
    static constexpr RttiEntry kTargetRtti{0x10486330u, 0x10486334u, 0x100021f8u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x02007cc4u, actor, arg);
}

u8* getActorSubComponentPtr_0294f338(u8* actor) {
    static constexpr RttiEntry kTypeA{0x104867bcu, 0x104867b8u, 0x1016d5bcu};
    static constexpr RttiEntry kTypeB{0x104868f4u, 0x104868f8u, 0x1016d58cu};

    if (checkVptrRttiUncond(actor, 0xe8u, kTypeA)) {
        return actor + 0x934u;
    }
    if (checkVptrRttiUncond(actor, 0xe8u, kTypeB)) {
        return actor + 0xa5cu;
    }
    return nullptr;
}

void destroyActorHolderB_029dc024(u8* self, u32 flags) {
    static constexpr RttiEntry kHolderRtti{0x10488980u, 0x10488984u, 0x101829c0u};

    if (self == nullptr) {
        return;
    }

    if (toGuestAddr(self) + 0x44u != 0u && readPtr(self + 0x44u) != nullptr) {
        releaseRefCountedField(readPtr(self + 0x44u), kHolderRtti);
        writeU32(self + 0x44u, 0u);
    }

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 checkActorAlertThreshold_025d35f8(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x100ef1d8u};

    u8* const enemy = castActorRttiUncond(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr) {
        const f32 thresh = readGuestF32(0x100ef1e8u);
        const f32 val = readF32(enemy + 0x9f4u);
        if (readU8(readPtr(self + 0x20u)) != 0u) {
            return !(val > thresh) ? 1u : 0u;
        }
        if (val > thresh) {
            return 0u;
        }
    }
    return callU32(0x02a264dcu, readGuestPtr(0x1046378cu) + 0x3d0u, readPtr(self + 0x00u));
}

u32 checkActorSubStateOrFlag_02041c44(u8* actor) {
    static constexpr RttiEntry kSubRtti{0x10486c38u, 0x10486c34u, 0x10008284u};

    u8* const helper = callPtr(0x0204151cu, actor);
    if (readU32(helper + 0x3cu) == 0u) {
        return 0u;
    }

    u8* const sub = readPtr(actor + 0xf3cu);
    if (checkVptrRttiUncond(sub, 0x50u, kSubRtti)) {
        if (((readU32(actor + 0xe8cu) >> 0x10u) & 1u) == 0u &&
            ((readU32(sub + 0x13cu) >> 2u) & 1u) != 0u) {
            return 1u;
        }
        return 0u;
    }

    const u32 val = callU32(0x030ac2ecu, static_cast<u32>(readU16(actor + 0xe90u)));
    return (val | (val - 1u)) >> 31u;
}

void siteBossSpearLifeSelectorEnter_028d3394(u8* self) {
    static constexpr RttiEntry kBossRtti{0x10487aa4u, 0x10487aa0u, 0x1015978cu};

    if (readS32(self + 0x28u) == 0) {
        u8* const boss = castActorRttiUncond(readPtr(self + 0x00u), kBossRtti);
        if (boss != nullptr && ((readU32(boss + 0xf00u) >> 8u) & 1u) != 0u) {
            if (callU32(0x02b7a89cu, readPtr(self + 0x00u), readF32(readPtr(self + 0x24u))) == 0u) {
                s32 phase = 1;
                if (callU32(0x02b7a89cu, readPtr(self + 0x00u), readF32(readPtr(self + 0x20u))) !=
                    0u) {
                    phase = 2;
                }
                writeS32(self + 0x28u, phase);
                callVoid(0x028d2d80u, self);
            } else {
                writeS32(self + 0x28u, 3);
                callVoid(0x028d2d80u, self);
            }
        }
    }
    callVoid(0x028d31ecu, self);
}

u32 checkLinkedActorStateEq2_026fe28c(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1011a2a8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x1011a2f0u};

    u8* const baseActor =
        castActorRttiUncond(callPtr(0x0378af6cu, readPtr(self + 0x00u)), kBaseRtti);
    u8* const target = castActorRttiUncond(baseActor, kTargetRtti);
    if (target == nullptr) {
        return 0u;
    }
    return readS32(target + 0x988u) == 2 ? 1u : 0u;
}

u32 checkSubActorStateEq3_0202d630(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};
    static constexpr RttiEntry kTargetRtti{0x104868f4u, 0x104868f8u, 0x100053bcu};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return readS32(actor + 0xb7cu) == 3 ? 1u : 0u;
}

u32 checkSubActorEa0Eq1_024784f4(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100bf3dcu};
    static constexpr RttiEntry kTargetRtti{0x10488f34u, 0x10488f38u, 0x100bf4c4u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return readS32(actor + 0xea0u) == 1 ? 1u : 0u;
}

u32 checkSubActor938Eq4_024b336c(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return readS32(actor + 0x938u) == 4 ? 1u : 0u;
}

f32 readSubActorFloatA_024b3948(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return readGuestF32(0x100c4f94u);
    }
    return callF32(0x024a00e8u, actor);
}

f32 readSubActorFloatB_024b3a4c(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return readGuestF32(0x100c4f94u);
    }
    return callF32(0x024a0174u, actor);
}

u32 checkSubActorB3cLt5_024b3f50(u8* self) {
    static constexpr RttiEntry kBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c4c58u};

    u8* const actor = castActorPairFromSlot(self, kBaseRtti, kTargetRtti);
    if (actor == nullptr) {
        return 0u;
    }
    return readU8(actor + 0xb3cu) < 5u ? 1u : 0u;
}

void updateActorWeaponAndSub_02af5bd4(u8* actor) {
    u8* const weapon = callPtr(readU32(readPtr(actor + 0xe8u) + 0x4fcu), actor);
    if (weapon != nullptr) {
        const u32 val = callU32(0x03797790u, actor, 0x25u);
        callVoid(0x02af8cf0u, weapon, val);
    }

    callVoid(0x02af56ccu, actor);

    u8* const subObj = readPtr(actor + 0x700u);
    if (subObj != nullptr) {
        callVoid(readU32(readPtr(subObj + 0x10u) + 0x34u), subObj, 0u);
    }

    if (readU32(actor + 0x3b8u) != 0u) {
        u8* const phys = readPtr(actor + 0xf4u);
        if (phys != nullptr && callU32(0x0348609cu, phys) == 2u &&
            callU32(0x03394870u, actor, 0x7dd56981u) == 0u) {
            botw::GuestLocal<std::array<u8, 0x30>> mtxBuf;
            callVoid(0x037985e0u, actor, mtxBuf.ptr()->data());
            if (readPtr(actor + 0x3a0u) != nullptr &&
                callU32(0x034c37a4u, readPtr(actor + 0x3a0u), phys) == 0u) {
                callVoid(0x03489a80u, phys, mtxBuf.ptr()->data(), readGuestF32(0x101a90a8u));
            }
        }
    }
}

void updateActorWeaponState_024ae698(u8* actor) {
    if (readU8(actor + 0xacbu) != 0u) {
        return;
    }

    callVoid(0x033b9628u, actor);
    const u32 flag = callU32(readU32(readPtr(actor + 0xe8u) + 0x4ccu), actor);
    const s32 state = readS32(actor + 0x768u);

    const u16 prevFlags = readU16(actor + 0xa14u);
    writeU16(actor + 0xa14u, (flag == 0u) ? static_cast<u16>(prevFlags & 0xfffbu)
                                          : static_cast<u16>(prevFlags | 4u));

    if (state == 3) {
        writeS32(actor + 0x988u, 1);
    } else if (state == 4) {
        writeS32(actor + 0x988u, 2);
    } else if (state == 5 || state == 6 || state == 7) {
        writeS32(actor + 0x988u, 0);
    }

    writeU16(actor + 0xa16u, static_cast<u16>(readU16(actor + 0xa16u) & 0xfffeu));

    u8* const subObj = readPtr(actor + 0x9b0u);
    if (subObj != nullptr) {
        callVoid(readU32(readPtr(subObj) + 0x44u), subObj);
    }

    callVoid(0x024adf38u, actor);
    callVoid(0x024ae1c0u, actor);
    callVoid(0x024ae4b8u, actor);
}

void updateActorEffectAndVcall_02055ac8(u8* self) {
    if (readPtr(self + 0x1cu) != nullptr) {
        u8* const target = callPtr(0x02055abcu, self);
        if (target == nullptr) {
            return;
        }
        botw::GuestLocal<std::array<u8, 0x40>> mtxStorage;
        u8* const vecBuf = mtxStorage.ptr()->data() + 0x00u;
        u8* const mtxBuf = mtxStorage.ptr()->data() + 0x10u;
        callVoid(0x03488a30u, target, mtxBuf);

        writeU32(vecBuf + 0x00u, readU32(mtxBuf + 0x0cu));
        writeU32(vecBuf + 0x04u, readU32(mtxBuf + 0x1cu));
        writeU32(vecBuf + 0x08u, readU32(mtxBuf + 0x2cu));
        callVoid(0x03467c58u, readPtr(self + 0x1cu), vecBuf);

        writeU32(vecBuf + 0x00u, readU32(mtxBuf + 0x00u));
        writeU32(vecBuf + 0x04u, readU32(mtxBuf + 0x10u));
        writeU32(vecBuf + 0x08u, readU32(mtxBuf + 0x20u));
        callVoid(0x03467cfcu, readPtr(self + 0x1cu), vecBuf);
    }

    if (readPtr(self + 0x04u) != nullptr) {
        callVoid(0x03485e4cu, readPtr(self + 0x04u));
    }

    u8* const actor = readPtr(self + 0x00u);
    if (readPtr(actor + 0x3a0u) != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        writeSafeString(keyStr.ptr()->data(), 0x10009cd0u);
        u8* const found = callPtr(0x034bcbbcu, readPtr(actor + 0x3a0u), keyStr.ptr()->data());
        if (found != nullptr) {
            callVoid(0x034a9ae0u, found);
        }
    }

    writeF32(self + 0x4cu, readGuestF32(0x10009cc0u));
    callVoid(readU32(readPtr(self + 0x50u) + 0x44u), self);
}

} // namespace uking

BOTW_EXPORT(0x0294b1b8, &uking::underWaterDepthSelectCalc_0294b1b8);
BOTW_EXPORT(0x02038a98, &uking::findHorseLinkedActor_02038a98);
BOTW_EXPORT(0x021d0f30, &uking::setActorHoldFlag_021d0f30);
BOTW_EXPORT(0x02957048, &uking::enableModelMeshVisibility_02957048);
BOTW_EXPORT(0x020337a8, &uking::handleResetTargetPosMsg_020337a8);
BOTW_EXPORT(0x025e7714, &uking::dispatchActorParamPack_025e7714);
BOTW_EXPORT(0x02006524, &uking::checkSubActorFlagBit7_02006524);
BOTW_EXPORT(0x0200a8c0, &uking::querySubActorState_0200a8c0);
BOTW_EXPORT(0x0247ac44, &uking::readSubActorPosAndBit26_0247ac44);
BOTW_EXPORT(0x02957474, &uking::handleActorMsg0x8000071_02957474);
BOTW_EXPORT(0x02007008, &uking::readSubActorBlackboardByte_02007008);
BOTW_EXPORT(0x0294caa0, &uking::dispatchActorActionC_0294caa0);
BOTW_EXPORT(0x0294cbcc, &uking::dispatchActorActionD_0294cbcc);
BOTW_EXPORT(0x029ef4c8, &uking::destroyLargeActorSubSystem_029ef4c8);
BOTW_EXPORT(0x02956cb8, &uking::disableModelMeshVisibility_02956cb8);
BOTW_EXPORT(0x0247aa08, &uking::readSubActorTransformCol3_0247aa08);
BOTW_EXPORT(0x024a7224, &uking::checkLinkedActorBit25_024a7224);
BOTW_EXPORT(0x02018b70, &uking::checkIndexedSlotAction_02018b70);
BOTW_EXPORT(0x02652514, &uking::dispatchByActorLink0x818_02652514);
BOTW_EXPORT(0x027f49e4, &uking::checkTargetDistanceAndAction_027f49e4);
BOTW_EXPORT(0x0261503c, &uking::fixableLiftableHandleMessage_0261503c);
BOTW_EXPORT(0x0202d418, &uking::hasSubActorValidName_0202d418);
BOTW_EXPORT(0x024b4684, &uking::checkSubActorSignedPair_024b4684);
BOTW_EXPORT(0x0276e6c8, &uking::checkActorAlertRange_0276e6c8);
BOTW_EXPORT(0x020b051c, &uking::testSubActorFlagMask_020b051c);
BOTW_EXPORT(0x0247ab2c, &uking::forwardToSubActor0x0209c910_0247ab2c);
BOTW_EXPORT(0x0247ad78, &uking::forwardToSubActorField7f4_0247ad78);
BOTW_EXPORT(0x0200403c, &uking::readSubActorTableEntry_0200403c);
BOTW_EXPORT(0x021f6280, &uking::destroyActorHolderA_021f6280);
BOTW_EXPORT(0x024b3c48, &uking::checkSubActorBit9AndState_024b3c48);
BOTW_EXPORT(0x02833b88, &uking::setStatusBitIfHandleValid_02833b88);
BOTW_EXPORT(0x022ffa94, &uking::updateActorBoneAndTarget_022ffa94);
BOTW_EXPORT(0x02599308, &uking::checkLinkedActorProximity_02599308);
BOTW_EXPORT(0x02af6e64, &uking::checkSubActorTableFlagA_02af6e64);
BOTW_EXPORT(0x02af6f78, &uking::checkSubActorTableFlagB_02af6f78);
BOTW_EXPORT(0x024c5324, &uking::airOctaFlyUpHandleMessage_024c5324);
BOTW_EXPORT(0x02020c38, &uking::testSubActorBitfieldA0c_02020c38);
BOTW_EXPORT(0x0202107c, &uking::querySubActorSlotBf0_0202107c);
BOTW_EXPORT(0x0281f6f0, &uking::queryBehaviorActorFlag_0281f6f0);
BOTW_EXPORT(0x022b85d4, &uking::checkSubActorBit840_022b85d4);
BOTW_EXPORT(0x02a2fe38, &uking::cleanupActorBaseLink_02a2fe38);
BOTW_EXPORT(0x025beffc, &uking::checkEnemyAttackReady_025beffc);
BOTW_EXPORT(0x02705534, &uking::forwardToLinkedActor_02705534);
BOTW_EXPORT(0x02020d4c, &uking::querySubActorSlot844A_02020d4c);
BOTW_EXPORT(0x02020e5c, &uking::querySubActorSlot844B_02020e5c);
BOTW_EXPORT(0x02020f6c, &uking::querySubActorSlot844C_02020f6c);
BOTW_EXPORT(0x020067a0, &uking::findSubActorWithSlot7fc_020067a0);
BOTW_EXPORT(0x02390274, &uking::checkActorDistanceFromTarget_02390274);
BOTW_EXPORT(0x0200a534, &uking::forwardToSubActor0x02007cc4_0200a534);
BOTW_EXPORT(0x0294f338, &uking::getActorSubComponentPtr_0294f338);
BOTW_EXPORT(0x029dc024, &uking::destroyActorHolderB_029dc024);
BOTW_EXPORT(0x025d35f8, &uking::checkActorAlertThreshold_025d35f8);
BOTW_EXPORT(0x02041c44, &uking::checkActorSubStateOrFlag_02041c44);
BOTW_EXPORT(0x028d3394, &uking::siteBossSpearLifeSelectorEnter_028d3394);
BOTW_EXPORT(0x026fe28c, &uking::checkLinkedActorStateEq2_026fe28c);
BOTW_EXPORT(0x0202d630, &uking::checkSubActorStateEq3_0202d630);
BOTW_EXPORT(0x024784f4, &uking::checkSubActorEa0Eq1_024784f4);
BOTW_EXPORT(0x024b336c, &uking::checkSubActor938Eq4_024b336c);
BOTW_EXPORT(0x024b3948, &uking::readSubActorFloatA_024b3948);
BOTW_EXPORT(0x024b3a4c, &uking::readSubActorFloatB_024b3a4c);
BOTW_EXPORT(0x024b3f50, &uking::checkSubActorB3cLt5_024b3f50);
BOTW_EXPORT(0x02af5bd4, &uking::updateActorWeaponAndSub_02af5bd4);
BOTW_EXPORT(0x024ae698, &uking::updateActorWeaponState_024ae698);
BOTW_EXPORT(0x02055ac8, &uking::updateActorEffectAndVcall_02055ac8);
