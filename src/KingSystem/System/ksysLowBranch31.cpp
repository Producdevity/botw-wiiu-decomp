#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;
[[maybe_unused]] constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
[[maybe_unused]] constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
[[maybe_unused]] constexpr u32 kSafeStringFormatAddr = 0x030b0e10u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline u8* resolveTwoStageActorLink(u8* self, u32 flag1Addr, u32 ptr1Addr,
                                                     u32 rtti1Addr, u32 flag2Addr, u32 ptr2Addr,
                                                     u32 rtti2Addr) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(flag1Addr) == 0u) {
            writeGuestU32(flag1Addr, 1u);
            writeGuestU32(ptr1Addr, rtti1Addr);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(ptr1Addr)) == 0) {
            actor = nullptr;
        }
    }
    if (readGuestU32(flag2Addr) == 0u) {
        writeGuestU32(flag2Addr, 1u);
        writeGuestU32(ptr2Addr, rtti2Addr);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(ptr2Addr)) == 0) {
        actor = nullptr;
    }
    return actor;
}

[[maybe_unused]] inline u8* getDispatchElement(const u8* self, s8 signedIdx) {
    const u32 idx = static_cast<u32>(static_cast<s32>(signedIdx));
    u8* arr = readPtr(self + 0x08u);
    if (idx < readU32(self + 0x04u)) {
        arr += idx * 4u;
    }
    return readPtr(arr);
}

[[maybe_unused]] inline u8* getActorParamTableSlot(u8* self, u32 rttiAddr, u32 slotIdx,
                                                   u32 fallbackAddr) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiAddr);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
            u8* const comp = readPtr(actor + 0x39cu);
            u8* const data = readPtr(comp + 0x78u);
            if (data != nullptr) {
                u8* entryPtr = readPtr(data + 0x244u);
                if (slotIdx < readU32(data + 0x240u)) {
                    entryPtr += slotIdx * 4u;
                }
                if (readPtr(entryPtr) != nullptr) {
                    u8* const data2 = readPtr(comp + 0x78u);
                    u8* entryPtr2 = readPtr(data2 + 0x244u);
                    if (slotIdx < readU32(data2 + 0x240u)) {
                        entryPtr2 += slotIdx * 4u;
                    }
                    return readPtr(entryPtr2) + 0x3cu;
                }
            }
        }
    }
    return guestPtr(fallbackAddr);
}

} // namespace

namespace ksys {

u32 queryLinkedActorState_032eff94(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ab6b0u,
                                               0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x032e4260u, actor);
}

void resetTargetActorAndCamera_03364334(u8* self) {
    writeU16(self + 0x44u, static_cast<u16>(readU16(self + 0x44u) & 0xfffeu));
    if (readPtr(self + 0x04u) != nullptr) {
        u8* const actor = callPtr(0x0378af4cu, readPtr(self + 0x04u));
        if (readGuestU32(0x10486b10u) == 0u) {
            writeGuestU32(0x10486b10u, 1u);
            writeGuestU32(0x10486b0cu, 0x102b4fb0u);
        }
        if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486b0cu)) != 0) {
            callVoid(0x0337ccccu, actor);
            callVoid(0x0378a24cu, actor, 0u);
        }
    }
    callVoid(0x03364320u, self);
    callVoid(0x0348cd68u, readPtr(self + 0x08u), self + 0x30u);
    callVoid(0x0348ce64u, readPtr(self + 0x08u), readF32(self + 0x3cu));
    callVoid(0x03485f68u, readPtr(self + 0x08u));

    botw::GuestLocal<std::array<u8, 4>> localArg;
    writeU32(localArg.ptr()->data(), 0u);
    writeU32(self + 0x18u, 0u);
    callVoid(0x0344a898u, readPtr(self + 0x0cu), localArg.ptr()->data());
}

void updateTransformAndNotify_034a30c8(u8* self, const u8* vec3) {
    if (callS32(0x0349ec4cu, self, 0x20u) != 0) {
        u8* const vtbl = readPtr(self + 0x0cu);
        const u32 fnAddr = readU32(vtbl + 0x3cu);
        callVoid(fnAddr, self, self + 0x58u);
    }
    writeF32(self + 0x64u, readF32(vec3 + 0x00u));
    writeF32(self + 0x74u, readF32(vec3 + 0x04u));
    writeF32(self + 0x84u, readF32(vec3 + 0x08u));
    if (callS32(0x03485c18u, readPtr(self + 0x00u)) == 0) {
        botw::GuestLocal<std::array<u8, 68>> msgBuf;
        callVoid(0x034a2a6cu, msgBuf.ptr()->data(), self + 0x58u);
        u8* const sub = readPtr(readPtr(self + 0x00u) + 0x5cu);
        vcallAt<void>(sub + 0xe0u, 0x00u, 0x9cu, msgBuf.ptr()->data());
        return;
    }
    callVoid(0x0349ec2cu, self, 0x20u);
}

u32 clampAndUpdateVec3_03231c28(u8* self, const u8* vec3) {
    u8* const boundsA = vcallAt<u8*>(self, 0x00u, 0x7cu);
    botw::GuestLocal<std::array<u8, 12>> minVec;
    writeF32(minVec.ptr()->data() + 0x00u, readF32(boundsA + 0x0cu));
    writeF32(minVec.ptr()->data() + 0x04u, readF32(boundsA + 0x10u));
    writeF32(minVec.ptr()->data() + 0x08u, readF32(boundsA + 0x14u));

    u8* const boundsB = vcallAt<u8*>(self, 0x00u, 0x7cu);
    botw::GuestLocal<std::array<u8, 12>> maxVec;
    writeF32(maxVec.ptr()->data() + 0x00u, readF32(boundsB + 0x18u));
    writeF32(maxVec.ptr()->data() + 0x04u, readF32(boundsB + 0x1cu));
    writeF32(maxVec.ptr()->data() + 0x08u, readF32(boundsB + 0x20u));

    callVoid(0x0324d40cu, self, minVec.ptr()->data(), vec3, maxVec.ptr()->data());

    const f32 x = readF32(vec3 + 0x00u);
    const f32 y = readF32(vec3 + 0x04u);
    if (readF32(self + 0x08u) == x && readF32(self + 0x0cu) == y) {
        const f32 z = readF32(vec3 + 0x08u);
        if (readF32(self + 0x10u) == z) {
            return 0u;
        }
    }
    const f32 z = readF32(vec3 + 0x08u);
    writeF32(self + 0x0cu, y);
    writeF32(self + 0x08u, x);
    writeF32(self + 0x10u, z);
    return 1u;
}

u32 queryLinkedActorSubValue_032e6060(u8* self, u32 arg) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ab6b0u,
                                               0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x032e615cu, actor, arg);
}

void updateNearestMatchingActor_03392aa4(u8* self, u8* actor) {
    if (readPtr(self + 0x28u) == nullptr || actor == nullptr) {
        return;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102b9044u);
    }
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return;
    }
    u8* const baseActor = readPtr(self + 0x24u);
    if (baseActor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> posA;
    botw::GuestLocal<std::array<u8, 12>> posB;
    writeF32(posA.ptr()->data() + 0x00u, readF32(baseActor + 0x204u));
    writeF32(posA.ptr()->data() + 0x04u, readF32(baseActor + 0x214u));
    writeF32(posA.ptr()->data() + 0x08u, readF32(baseActor + 0x224u));
    writeF32(posB.ptr()->data() + 0x00u, readF32(actor + 0x204u));
    writeF32(posB.ptr()->data() + 0x04u, readF32(actor + 0x214u));
    writeF32(posB.ptr()->data() + 0x08u, readF32(actor + 0x224u));

    const f64 dist = callF64(0x03c6fd44u, posA.ptr()->data(), posB.ptr()->data());
    if (dist < static_cast<f64>(readF32(self + 0x0cu))) {
        writePtr(readPtr(self + 0x28u), actor);
        writeF32(self + 0x0cu, static_cast<f32>(dist));
    }
}

u32 closeLinkedUiState_031aa35c(u8* self) {
    if (readU32(self + 0x50u) != 0u) {
        return 0u;
    }
    callVoid(0x034ebca0u, self + 0x2dcu);
    if (readS32(self + 0x2d8u) != -1) {
        u8* const mgr = readGuestPtr(0x1046f428u);
        u8* target = nullptr;
        if (readU32(mgr + 0xbcu) != 0u) {
            target = readPtr(readPtr(mgr + 0xc4u));
        }
        if (callS32(0x03a01090u, readU32(target + 0x2b14u)) == 0) {
            botw::GuestLocal<std::array<u8, 140>> bufA;
            botw::GuestLocal<std::array<u8, 272>> bufB;
            vcallAt<void>(self + 0x04u, 0x04u, 0x1cu);
            callVoid(0x031ab4bcu, bufA.ptr()->data(), guestPtr(0x1028d8dcu), readPtr(self + 0x04u));
            vcallAt<void>(self + 0x04u, 0x04u, 0x1cu);
            callVoid(0x031ab324u, bufB.ptr()->data(), guestPtr(0x1028d8fcu), readPtr(self + 0x04u));
        }
    }
    writeU8(self + 0x01u, 0u);
    writeU8(self + 0x00u, 0u);
    return 1u;
}

u32 checkDualIndexDispatch_0396360c(u8* self, u8* ctxA, u8* ctxB) {
    const u32 subId = callU32(0x03718e6cu, self, ctxB);
    u8* const pair = callPtr(0x0385de60u, ctxA, subId);

    u8* const target0 = getDispatchElement(self, readS8(pair + 0x00u));
    const u32 val0 = callU32(0x0394670cu, self, ctxB);
    u32 res = vcallAt<u32>(target0, 0x00u, 0xdcu, ctxA, val0) & 1u;

    const s8 idx1 = readS8(pair + 0x01u);
    if (res != 0u && static_cast<s32>(idx1) != -1) {
        u8* const target1 = getDispatchElement(self, idx1);
        const u32 val1 = callU32(0x0394670cu, self, ctxB);
        res &= vcallAt<u32>(target1, 0x00u, 0xdcu, ctxA, val1);
    }
    return res;
}

u32 invokeResourcePredicate_03591efc(u8* resHandle, u8* val_1, u32 val_2) {
    if (callS32(0x037e6128u, resHandle) != 0) {
        u8* const res = callPtr(0x037e61a8u, resHandle);
        if (readGuestU32(0x10486c60u) == 0u) {
            writeGuestU32(0x10486c60u, 1u);
            writeGuestU32(0x10495410u, 0x102e6a7cu);
        }
        if (res != nullptr && vcallAt<s32>(res, 0x00u, 0x0cu, guestPtr(0x10495410u)) != 0 &&
            vcallAt<s32>(res, 0x00u, 0x74u, val_1, val_2) != 0) {
            return 1u;
        }
    }
    return 0u;
}

u8* resolveActorHandleChecked_031e0740(u8* self) {
    u8* actor = callPtr(0x0378de50u, self + 0x04u, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x102932b8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x102932b8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }
    return actor;
}

u32 queryLinkedActorActionFlag_03284e3c(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102a0398u,
                                               0x10486e3cu, 0x10487328u, 0x102a03a8u);
    if (actor != nullptr) {
        return callU32(0x032847d4u, actor);
    }
    return 0u;
}

void dispatchLinkedActorCommand_032e63bc(u8* self, u32 arg) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ab6b0u,
                                               0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor != nullptr) {
        callVoid(0x032e64b4u, actor, arg);
    }
}

u8* getLinkedActorSubStruct_033bbe14(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ba8c8u,
                                               0x10486348u, 0x104864bcu, 0x102ba8e8u);
    if (actor == nullptr) {
        return nullptr;
    }
    return actor + 0x6b0u;
}

u32 hasLinkedActorSubEntry_033bbf0c(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ba8c8u,
                                               0x10486348u, 0x104864bcu, 0x102ba8e8u);
    if (actor != nullptr && readU32(actor + 0x328u) != 0u) {
        return 1u;
    }
    return 0u;
}

void updateEntryActiveByMode_03445ce8(u8* self, u8* val_1, u8* entry, u8* val_3) {
    const u32 mode = readU32(entry + 0x240u);
    if (mode == 0u || (mode >= 4u && mode < 7u)) {
        if (mode == 4u) {
            callVoid(0x038cbb1cu, self, val_1, entry, val_3);
            u8* const strObj = vcallAt<u8*>(self, 0x00u, 0x0cu);
            if (readU8(readPtr(strObj + 0x00u)) == readGuestU8(kNullCharAddr)) {
                return;
            }
            writeU8(self + 0x9cu, 1u);
            return;
        }
        callVoid(0x038cbb1cu, self, val_1, entry, val_3);
        callVoid(0x038cbf18u, self, val_1, entry, val_3);
        writeU8(self + 0x9cu, 1u);
        return;
    }
    writeU8(self + 0x9cu, 0u);
}

void releaseSubResourcesAndEvents_0362e3c0(u8* self) {
    u8* const obj = readPtr(self + 0x00u);
    if (obj != nullptr) {
        vcallAt<void>(obj, 0x08u, 0xe4u, 3u);
        writeU32(self + 0x00u, 0u);
    }
    u8* const sub = readPtr(self + 0x04u);
    if (sub != nullptr && (callS32(0x03485c18u, sub) != 0 || callS32(0x03486c10u, sub) != 0)) {
        callVoid(0x03485f68u, sub);
    }
    u8* const eventNode = readPtr(self + 0x18u);
    if (eventNode != nullptr && readU32(eventNode + 0x0cu) == readU32(self + 0x1cu)) {
        u8* const mgr = readPtr(eventNode + 0x10u);
        callVoid(0x03b9f470u, mgr, guestPtr(0x102fd50cu), readPtr(readPtr(eventNode + 0x14u)));
        u8* const eventNode2 = readPtr(self + 0x18u);
        callVoid(0x03ba12a8u, mgr, eventNode2, guestPtr(0x102fd50cu),
                 readPtr(readPtr(eventNode2 + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x18u), 0xffffffffu);
    }
}

void dispatchDualIndexSlot7C_039630b4(u8* self, u8* ctxA, u8* ctxB, u8* ctxC) {
    const u32 subId = callU32(0x03718e6cu, self, ctxC);
    u8* const pair = callPtr(0x0385de60u, ctxA, subId);

    u8* const target0 = getDispatchElement(self, readS8(pair + 0x00u));
    const u32 val0 = callU32(0x0394670cu, self, ctxC);
    vcallAt<void>(target0, 0x00u, 0x7cu, ctxA, ctxB, val0);

    const s8 idx1 = readS8(pair + 0x01u);
    if (static_cast<s32>(idx1) != -1) {
        u8* const target1 = getDispatchElement(self, idx1);
        const u32 val1 = callU32(0x0394670cu, self, ctxC);
        vcallAt<void>(target1, 0x00u, 0x7cu, ctxA, ctxB, val1);
    }
}

void dispatchDualIndexSlotEC_039637f8(u8* self, u8* ctxA, u8* ctxB, u8* ctxC) {
    const u32 subId = callU32(0x03718e6cu, self, ctxC);
    u8* const pair = callPtr(0x0385de60u, ctxB, subId);

    u8* const target0 = getDispatchElement(self, readS8(pair + 0x00u));
    const u32 val0 = callU32(0x0394670cu, self, ctxC);
    vcallAt<void>(target0, 0x00u, 0xecu, ctxA, ctxB, val0);

    const s8 idx1 = readS8(pair + 0x01u);
    if (static_cast<s32>(idx1) != -1) {
        u8* const target1 = getDispatchElement(self, idx1);
        const u32 val1 = callU32(0x0394670cu, self, ctxC);
        vcallAt<void>(target1, 0x00u, 0xecu, ctxA, ctxB, val1);
    }
}

void clearActorLinkUnderLock_033b5e20(u8* self) {
    callVoid(0x030bb668u, self + 0x53cu);
    callVoid(0x0378da14u, self + 0x578u);
    writeS32(self + 0x5f4u, -1);
    writeU8(self + 0x5f8u, 3u);
    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        u8* const actor = callPtr(0x0378de50u, self + 0x584u, 0u, 0u);
        if (readGuestU32(0x1048823cu) == 0u) {
            writeGuestU32(0x1048823cu, 1u);
            writeGuestU32(0x10488240u, 0x102ba8e8u);
        }
        if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10488240u)) != 0) {
            callVoid(0x033af364u, actor);
        }
        callVoid(0x0378da14u, self + 0x584u);
    }
    callVoid(0x030bb69cu, self + 0x53cu);
}

u8* getActorParamTableSlot1B_0328ac88(u8* self) {
    return getActorParamTableSlot(self, 0x102a1808u, 0x1bu, 0x10549dd0u);
}

u32 invokeMemberFnByDescriptor_0370f40c(u8* param1, u8* param2, u8* param3, u8* param4, u8* param5,
                                        const u8* pmfDesc, u8* param7) {
    writeU32(param2 + 0x100u, 0u);
    u8* const obj = callPtr(0x0370d85cu, param1, param4, param5);
    if (obj == nullptr) {
        return 0u;
    }
    const s16 thisOff = readS16(pmfDesc + 0x00u);
    const s16 vtblIdx = readS16(pmfDesc + 0x02u);
    u8* const adjusted = obj + thisOff;
    if (vtblIdx < 0) {
        const u32 fnAddr = readU32(pmfDesc + 0x04u);
        return callU32(fnAddr, adjusted, param2, param3, param7);
    }
    const s16 vptrOff = readS16(pmfDesc + 0x06u);
    const u32 vtbl = readU32(adjusted + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + static_cast<u32>(static_cast<s32>(vtblIdx) * 8 + 4));
    return callU32(fnAddr, adjusted, param2, param3, param7);
}

u8* constructSoundParamState_0316e9cc(u8* self) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    const f32 initValB = readGuestF32(0x1028aaa8u);
    const f32 initValA = readGuestF32(0x1028aaa0u);
    writeU32(self + 0x20u, 0u);
    writeF32(self + 0x0cu, initValA);
    writeF32(self + 0x10u, initValA);
    writeF32(self + 0x14u, initValB);
    writeU32(self + 0x08u, 3u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeF32(self + 0x18u, initValA);

    u8* subA = self + 0x24u;
    if (toGuestAddr(self) + 0x24u == 0u) {
        subA = callPtr(kOperatorNewAddr, 8u);
    }
    if (subA != nullptr) {
        writeU32(subA + 0x04u, 0u);
        writeU32(subA + 0x00u, 0u);
    }
    if (toGuestAddr(self) + 0x2cu == 0u) {
        callVoid(kOperatorNewAddr, 0x0cu);
    }

    callVoid(0x0420cbd8u, self + 0x38u, 2u, 4u, 0x03170b58u);
    writeU8(self + 0x46u, 0u);
    writeU8(self + 0x45u, 0u);
    writeU8(self + 0x44u, 1u);
    writeU32(self + 0x40u, 0u);
    writeF32(self + 0x18u, callF32(0x0316e8b8u, self));
    return self;
}

u8* appendNamedTimingEntry_0385d494(u8* self, u8* bankArray, u8* strArg, f32 valA, f32 valB) {
    if (readU8(self + 0x84u) == readU8(self + 0x85u)) {
        const u32 bankIdx = static_cast<u32>(static_cast<s32>(readS8(self + 0x86u)));
        u8* bank = bankArray;
        if (bankIdx < 2u) {
            bank += bankIdx * 0x144u;
        }
        const s32 count = readS32(bank + 0x140u);
        if (count < 16) {
            u8* entry = bank;
            if (static_cast<u32>(count) < 16u) {
                entry += static_cast<u32>(count) * 20u;
            }
            const f32 minVal = readGuestF32(0x1032826cu);
            const f32 clampedB = (valB < minVal) ? minVal : valB;
            writeF32(entry + 0x00u, clampedB);
            writeF32(entry + 0x04u, valA);
            callVoid(kSafeStringAssignAddr, entry + 0x08u, strArg);
            writeS32(bank + 0x140u, readS32(bank + 0x140u) + 1);
            return entry;
        }
    }
    return nullptr;
}

void mapButtonKeyGlyph_0360f99c(u8* self, u8* outCode, u8* outType, u32 keyId) {
    writeU16(outType, 2u);
    if (keyId < 0x10u) {
        if (keyId < 0x0cu) {
            writeU16(outCode, readGuestU16(0x102faa68u + keyId * 2u));
            return;
        }
        if (keyId != 0x0cu) {
            writeU16(outCode, readGuestU16(0x102faa46u + keyId * 2u));
            return;
        }
        if (callS32(0x0360f92cu, self) != 0) {
            writeU16(outCode, 0xe041u);
            return;
        }
        writeU16(outCode, 0xe042u);
        return;
    }
    if (keyId < 0x14u) {
        if (callS32(0x0360f92cu, self) == 0) {
            writeU16(outCode, 0xe041u);
            return;
        }
        writeU16(outCode, 0xe042u);
        return;
    }
    if (keyId < 0x25u) {
        writeU16(outCode, readGuestU16(0x102faa58u + keyId * 2u));
        return;
    }
    if (keyId == 0x25u) {
        if (callS32(0x0360f92cu, self) != 0) {
            writeU16(outCode, 0xe041u);
            return;
        }
        writeU16(outCode, 0xe042u);
        return;
    }
    if (keyId != 0x26u) {
        writeU16(outCode, 0u);
        return;
    }
    writeU16(outCode, 0xe042u);
}

void updateBoundsTriggerState_0360a0dc(u8* self, const u8* boundVec2, const u8* posVec2) {
    const s32 state = readS32(self + 0x24u);
    if (state == 1 || state == 5 || state == 6) {
        return;
    }
    const f32 bx = readF32(boundVec2 + 0x00u);
    const f32 px = readF32(posVec2 + 0x00u);
    if (readU8(self + 0x34u) == 0u) {
        const f32 by = readF32(boundVec2 + 0x04u);
        const f32 py = readF32(posVec2 + 0x04u);
        if (px < -bx || bx < px || py < -by || by < py) {
            callVoid(0x03a31b10u, readPtr(self + 0x00u), 0u, 0u);
            writeU8(self + 0x34u, 1u);
        }
    } else {
        if (-bx < px && px < bx) {
            const f32 by = readF32(boundVec2 + 0x04u);
            const f32 py = readF32(posVec2 + 0x04u);
            if (-by < py && py < by) {
                callVoid(0x03a31898u, readPtr(self + 0x00u), 0u, 0u, 1u);
                writeU8(self + 0x34u, 0u);
            }
        }
    }
}

u32 isLinkedActorBit0Set_032efab8(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ab6b0u,
                                               0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor == nullptr) {
        return 0u;
    }
    return readU32(actor + 0x7b0u) & 1u;
}

u32 isLinkedActorBit10Set_032f0094(u8* self) {
    u8* const actor = resolveTwoStageActorLink(self, 0x10485cd8u, 0x10485cdcu, 0x102ab6b0u,
                                               0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0x7b0u) >> 10u) & 1u;
}

void syncPhysicsSlotUnderLock_034a573c(u8* self, u32 slotIdx, s32 flag) {
    u8* const lockBase = self + 0xd8u;
    if (slotIdx < 2u) {
        callVoid(0x030bb668u, lockBase + slotIdx * 0x3cu);
        callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u), slotIdx, 0u, 0u, 0u);
    } else {
        callVoid(0x030bb668u, lockBase);
        callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u), slotIdx, 0u, 0u, 0u);
    }
    if (flag == 0 && slotIdx == 0u) {
        callVoid(0x034a561cu, self);
    }
    callVoid(0x034a56a4u, self, slotIdx);
    callVoid(0x037fef40u, readGuestPtr(0x1047c3d8u), slotIdx, 0u, 0u, 0u);
    callVoid(0x030bb69cu, (slotIdx < 2u) ? (lockBase + slotIdx * 0x3cu) : lockBase);
}

u8* constructActorSearchQuery_033927c8(u8* self, u8* strPtr, u32 val_2, u32 val_3, const u8* vec3) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x2cu, 0x102b9054u);
    writeU32(self + 0x00u, readU32(vec3 + 0x00u));
    const f32 initDist = readGuestF32(0x102b9068u);
    writeU32(self + 0x04u, readU32(vec3 + 0x04u));
    writeU32(self + 0x08u, readU32(vec3 + 0x08u));
    writeF32(self + 0x0cu, initDist);
    writeU32(self + 0x10u, 0u);

    u8* subA = self + 0x14u;
    if (toGuestAddr(self) + 0x14u == 0u) {
        subA = callPtr(kOperatorNewAddr, 8u);
    }
    if (subA != nullptr) {
        writeU32(subA + 0x04u, kSafeStringVtblAddr);
        writeU32(subA + 0x00u, kNullCharAddr);
    }

    u8* subB = self + 0x1cu;
    if (toGuestAddr(self) + 0x1cu == 0u) {
        subB = callPtr(kOperatorNewAddr, 8u);
    }
    if (subB != nullptr) {
        writePtr(subB + 0x00u, strPtr);
        writeU32(subB + 0x04u, kSafeStringVtblAddr);
    }

    writeU32(self + 0x24u, val_2);
    writeU32(self + 0x28u, val_3);
    callVoid(0x033926f0u, self);
    return self;
}

void triggerDualSoundPair_0339bf38(u8* self) {
    if (self == nullptr || readPtr(self + 0x3d0u) == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    u8* const s = safeStr.ptr()->data();
    writeU32(s + 0x04u, kSafeStringVtblAddr);
    writeU32(s + 0x00u, 0x102b9970u);
    u8* const objA = callPtr(0x03171cd8u, readPtr(self + 0x3d0u), s);

    writeU32(s + 0x04u, kSafeStringVtblAddr);
    writeU32(s + 0x00u, 0x102b9978u);
    u8* const objB = callPtr(0x03171cd8u, readPtr(self + 0x3d0u), s);

    u8* sub = nullptr;
    if (readPtr(self + 0x404u) != nullptr) {
        sub = callPtr(0x030f1b34u, readPtr(self + 0x404u));
    }
    if (objA != nullptr) {
        callVoid(0x031707d8u, objA);
        if (sub != nullptr) {
            callVoid(0x031707ccu, objA);
        }
        if (objB != nullptr) {
            callVoid(0x031707d8u, objB);
            if (sub != nullptr) {
                callVoid(0x031707ccu, objB);
            }
        }
    }
}

} // namespace ksys

BOTW_EXPORT(0x032eff94, &ksys::queryLinkedActorState_032eff94);
BOTW_EXPORT(0x03364334, &ksys::resetTargetActorAndCamera_03364334);
BOTW_EXPORT(0x034a30c8, &ksys::updateTransformAndNotify_034a30c8);
BOTW_EXPORT(0x03231c28, &ksys::clampAndUpdateVec3_03231c28);
BOTW_EXPORT(0x032e6060, &ksys::queryLinkedActorSubValue_032e6060);
BOTW_EXPORT(0x03392aa4, &ksys::updateNearestMatchingActor_03392aa4);
BOTW_EXPORT(0x031aa35c, &ksys::closeLinkedUiState_031aa35c);
BOTW_EXPORT(0x0396360c, &ksys::checkDualIndexDispatch_0396360c);
BOTW_EXPORT(0x03591efc, &ksys::invokeResourcePredicate_03591efc);
BOTW_EXPORT(0x031e0740, &ksys::resolveActorHandleChecked_031e0740);
BOTW_EXPORT(0x03284e3c, &ksys::queryLinkedActorActionFlag_03284e3c);
BOTW_EXPORT(0x032e63bc, &ksys::dispatchLinkedActorCommand_032e63bc);
BOTW_EXPORT(0x033bbe14, &ksys::getLinkedActorSubStruct_033bbe14);
BOTW_EXPORT(0x033bbf0c, &ksys::hasLinkedActorSubEntry_033bbf0c);
BOTW_EXPORT(0x03445ce8, &ksys::updateEntryActiveByMode_03445ce8);
BOTW_EXPORT(0x0362e3c0, &ksys::releaseSubResourcesAndEvents_0362e3c0);
BOTW_EXPORT(0x039630b4, &ksys::dispatchDualIndexSlot7C_039630b4);
BOTW_EXPORT(0x039637f8, &ksys::dispatchDualIndexSlotEC_039637f8);
BOTW_EXPORT(0x033b5e20, &ksys::clearActorLinkUnderLock_033b5e20);
BOTW_EXPORT(0x0328ac88, &ksys::getActorParamTableSlot1B_0328ac88);
BOTW_EXPORT(0x0370f40c, &ksys::invokeMemberFnByDescriptor_0370f40c);
BOTW_EXPORT(0x0316e9cc, &ksys::constructSoundParamState_0316e9cc);
BOTW_EXPORT(0x0385d494, &ksys::appendNamedTimingEntry_0385d494);
BOTW_EXPORT(0x0360f99c, &ksys::mapButtonKeyGlyph_0360f99c);
BOTW_EXPORT(0x0360a0dc, &ksys::updateBoundsTriggerState_0360a0dc);
BOTW_EXPORT(0x032efab8, &ksys::isLinkedActorBit0Set_032efab8);
BOTW_EXPORT(0x032f0094, &ksys::isLinkedActorBit10Set_032f0094);
BOTW_EXPORT(0x034a573c, &ksys::syncPhysicsSlotUnderLock_034a573c);
BOTW_EXPORT(0x033927c8, &ksys::constructActorSearchQuery_033927c8);
BOTW_EXPORT(0x0339bf38, &ksys::triggerDualSoundPair_0339bf38);
