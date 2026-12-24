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
[[maybe_unused]] constexpr u32 kSafeStringFormatAddr = 0x030b0e10u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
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

[[maybe_unused]] inline bool memberNonNull(const u8* base, u32 off) {
    return (toGuestAddr(base) + off) != 0u;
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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline u8* resolveActorWithTwoRtti(u8* self, u32 rttiAddrA, u32 flagAddrB,
                                                    u32 rttiPtrAddrB, u32 rttiAddrB) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiAddrA);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }
    if (readGuestU32(flagAddrB) == 0u) {
        writeGuestU32(flagAddrB, 1u);
        writeGuestU32(rttiPtrAddrB, rttiAddrB);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(rttiPtrAddrB)) == 0) {
        return nullptr;
    }
    return actor;
}

[[maybe_unused]] inline u8* getActorParamSubEntry(u8* self, u32 rttiAddrA, u32 tableIdx) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor == nullptr) {
        return nullptr;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, rttiAddrA);
    }
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return nullptr;
    }
    u8* const comp = readPtr(actor + 0x39cu);
    u8* const data = readPtr(comp + 0x78u);
    if (data == nullptr) {
        return nullptr;
    }
    u8* entryPtr = readPtr(data + 0x244u);
    if (tableIdx < readU32(data + 0x240u)) {
        entryPtr += tableIdx * 4u;
    }
    return readPtr(entryPtr);
}

} // namespace

namespace ksys {

void updateStepPatternAndSubObject_03997288(u8* self, u8* context, u32 flags) {
    if ((flags & 0x10u) != 0u) {
        const u32 cur = static_cast<u32>(readU8(self + 0x80u) & 3u) + 1u;
        const u32 denom = static_cast<u32>(readU8(self + 0xc6u));
        const u8 rem = static_cast<u8>(denom != 0u ? (cur % denom) : cur);
        writeU8(self + 0x80u, static_cast<u8>((readU8(self + 0x80u) & 0xfcu) | rem));
        if (((readU32(context + 0x46dcu) >> 1) & 1u) == 0u && readS8(self + 0xc8u) != -1) {
            writeU8(self + 0xc7u, readU8(self + 0xc8u));
        } else {
            writeU8(self + 0xc7u, static_cast<u8>(rem & 3u));
        }
    }

    u8* const subObjA = readPtr(self + 0x1cu);
    if (subObjA != nullptr) {
        callVoid(0x039f2b30u, subObjA, static_cast<u32>((readU8(self + 0xc4u) >> 5) & 1u));
    }

    vcallAt<void>(self, 0x74u, 0x24cu);
    writeU8(self + 0xc4u, static_cast<u8>(readU8(self + 0xc4u) & 0xdfu));

    u8* const subObjB = readPtr(self + 0xd4u);
    if (subObjB != nullptr) {
        callVoid(0x0398f160u, subObjB, self, readF32(context + 0x4700u));
        if (readS32(readPtr(self + 0xd4u) + 0x08u) > 0) {
            writeU8(self + 0xc4u, static_cast<u8>(readU8(self + 0xc4u) | 0x40u));
        }
    }
}

void destroyHeapEntryWithBuffers_03474038(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x8cu, 0x102c934cu);
    callVoid(0x03473e18u, self);
    callVoid(0x030bb614u, self + 0x40u, 2u);

    if (memberNonNull(self, 0x14u)) {
        writeU32(self + 0x18u, 0u);
        const u32 capA = readU32(self + 0x1cu);
        if ((capA & 0x80000000u) == 0u) {
            vcallAt<void>(guestPtr(0x105baf54u), 0x00u, 0x2cu, readPtr(self + 0x14u), capA << 2);
        }
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x1cu, 0x80000000u);
    }

    if (memberNonNull(self, 0x08u)) {
        writeU32(self + 0x0cu, 0u);
        const u32 capB = readU32(self + 0x10u);
        if ((capB & 0x80000000u) == 0u) {
            vcallAt<void>(guestPtr(0x105baf54u), 0x00u, 0x2cu, readPtr(self + 0x08u), capB << 4);
        }
        writeU32(self + 0x08u, 0u);
        writeU32(self + 0x10u, 0x80000000u);
    }

    if ((deleteFlags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

u8* getLockedIndexedEntry_0312e568(u8* self, s32 index) {
    u8* const mutex = self + 0x2b8u;
    callVoid(0x030bb668u, mutex);
    u8* const entry = callPtr(0x037e61a8u, self + 0x120u);
    if (readGuestU32(0x10492644u) == 0u) {
        writeGuestU32(0x10492644u, 1u);
        writeGuestU32(0x10492640u, 0x10284628u);
    }
    if (entry == nullptr || vcallAt<s32>(entry, 0x00u, 0x0cu, guestPtr(0x10492640u)) == 0 ||
        entry == nullptr || readS32(entry + 0x40u) <= index) {
        callVoid(0x030bb69cu, mutex);
        return nullptr;
    }
    u8* const result = callPtr(0x034d29c8u, entry, index);
    callVoid(0x030bb69cu, mutex);
    return result;
}

void systemApplyEnvSetEnter_0338e2bc(u8* self) {
    u8* const mgr = readGuestPtr(0x1046f428u);
    if (mgr != nullptr) {
        u8* env = nullptr;
        if (readU32(mgr + 0xbcu) != 0u) {
            env = readPtr(readPtr(mgr + 0xc4u));
        }
        if (env != nullptr && memberNonNull(env, 0xb0u)) {
            u8* const envTable = env + 0xb0u;
            vcallAt<void>(self + 0x10u, 0x04u, 0x1cu);
            botw::GuestLocal<std::array<u8, 8>> nameStr{};
            writeU32(nameStr.ptr()->data() + 0x00u, readU32(self + 0x10u));
            writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
            const s32 foundIdx = callS32(0x039c61ecu, envTable, nameStr.ptr()->data(), 0u);
            if (foundIdx >= 0) {
                callVoid(0x039c5e68u, envTable, foundIdx, 1u, 0u);
                writeU32(env + 0x46dcu, readU32(env + 0x46dcu) | 2u);
                callVoid(0x030ea2ccu, self);
                return;
            }
        }
    }
    callVoid(0x030ea2e0u, self);
}

void resetBaseProcUnitWithLog_0378d114(u8* self, u8* nextUnit) {
    callVoid(0x030bb668u, self + 0x220u);
    u8* const prevUnit = readPtr(self + 0x08u);
    if (prevUnit != nextUnit && prevUnit != nullptr) {
        botw::GuestLocal<std::array<u8, 272>> msgBuf{};
        u8* const msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, toGuestAddr(msg + 0x0cu));
        writeU32(msg + 0x04u, 0x10263950u);
        writeU32(msg + 0x08u, 0x100u);
        callVoid(0x030b0fbcu, msg);
        writeU8(readPtr(msg + 0x00u), readGuestU8(kNullCharAddr));
        writeU32(msg + 0x04u, 0x10319a68u);
        u8* const selfName = readPtr(self + 0x04u);
        vcallAt<void>(nextUnit + 0x04u, 0x04u, 0x1cu);
        u8* const curPrev = readPtr(self + 0x08u);
        u8* const nextName = readPtr(nextUnit + 0x04u);
        vcallAt<void>(curPrev + 0x04u, 0x04u, 0x1cu);
        callVoid(kSafeStringFormatAddr, msg, guestPtr(0x10319b24u), self, selfName, nextName,
                 nextUnit, readPtr(curPrev + 0x04u), readPtr(self + 0x08u));
    }
    callVoid(0x0378cf00u, self);
    callVoid(0x030bb69cu, self + 0x220u);
}

u32 updateClampedVec3_0324cc44(u8* self, u8* targetVec) {
    botw::GuestLocal<std::array<u8, 24>> boundsBuf{};
    u8* const minVec = boundsBuf.ptr()->data();
    u8* const maxVec = boundsBuf.ptr()->data() + 0x0cu;

    u8* const boundsA = vcallAt<u8*>(self, 0x00u, 0x7cu);
    writeU32(minVec + 0x00u, readU32(boundsA + 0x0cu));
    writeU32(minVec + 0x04u, readU32(boundsA + 0x10u));
    writeU32(minVec + 0x08u, readU32(boundsA + 0x14u));

    u8* const boundsB = vcallAt<u8*>(self, 0x00u, 0x7cu);
    writeU32(maxVec + 0x00u, readU32(boundsB + 0x18u));
    writeU32(maxVec + 0x04u, readU32(boundsB + 0x1cu));
    writeU32(maxVec + 0x08u, readU32(boundsB + 0x20u));

    callVoid(0x0324d40cu, self, minVec, targetVec, maxVec);

    const f32 x = readF32(targetVec + 0x00u);
    const f32 y = readF32(targetVec + 0x04u);
    if (readF32(self + 0x2cu) == x && readF32(self + 0x30u) == y) {
        const f32 z = readF32(targetVec + 0x08u);
        if (readF32(self + 0x34u) == z) {
            return 0u;
        }
        writeF32(self + 0x30u, y);
        writeF32(self + 0x2cu, x);
        writeF32(self + 0x34u, z);
        return 1u;
    }
    const f32 z = readF32(targetVec + 0x08u);
    writeF32(self + 0x30u, y);
    writeF32(self + 0x2cu, x);
    writeF32(self + 0x34u, z);
    return 1u;
}

u32 requestActorActionOrQueue_0339f8dc(u8* actor, u8* argStr, u8 flag) {
    if (actor != nullptr && readPtr(actor + 0x394u) != nullptr) {
        if (readGuestU32(0x10486a90u) == 0u) {
            writeGuestU32(0x10486a90u, 1u);
            writeGuestU32(0x10486a94u, 0x102b9314u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486a94u)) == 0 || actor == nullptr) {
            if (callS32(0x0370ee34u, readPtr(actor + 0x394u), 0x37u, argStr, 0u) != 0) {
                return 1u;
            }
        } else {
            callVoid(0x030b0cb8u, actor + 0x588u, argStr);
            writeU8(actor + 0x590u, flag);
        }
    }
    return 0u;
}

void dispatchEventTriggerIfMatched_0368f740(u8* self, u8* eventWrap) {
    (void)self;
    u8* const mgr = readGuestPtr(0x1047bf14u);
    u8* const evt = readPtr(eventWrap + 0x00u);
    const s32 idx =
        callS32(0x036f36d0u, mgr, static_cast<u32>(readU8(readPtr(readPtr(evt + 0x00u) + 0x10u))));
    if (idx == -1) {
        return;
    }
    if (((readU32(readPtr(mgr + 0x940u) + 0x0cu) >> 5) & 1u) != 0u) {
        return;
    }

    u8* const sub = readPtr(readPtr(mgr + 0x2c0u) + 0x4a4cu);
    u8* const target = callPtr(0x036f3c28u, mgr);
    const u32 evtId = static_cast<u32>(readU16(readPtr(evt + 0x04u) + 0x08u));
    const u32 idA = vcallAt<u32>(sub + 0x31b8u, 0x04u, 0x1cu, 0x1au);
    if (idA == evtId) {
        callVoid(0x035cc084u, target, readPtr(eventWrap + 0x00u), 0u);
        return;
    }
    const u32 idB = vcallAt<u32>(sub + 0x31b8u, 0x04u, 0x1cu, 0x1bu);
    if (idB == evtId) {
        callVoid(0x035cc084u, target, readPtr(eventWrap + 0x00u), 1u);
    }
}

void handleMenuEvent_031dcd50(u8* self, s32 eventType, u8* ctx) {
    (void)self;
    if (eventType == 0) {
        u8* const val_0 = readPtr(ctx + 0x04u);
        callVoid(0x030eaaacu, readPtr(val_0 + 0x00u));
        writeU8(readPtr(ctx + 0x04u) + 0x04u, 0u);
        writeU32(ctx + 0x00u, 2u);
        return;
    }
    if (eventType == 2) {
        u8* const globalTbl = readGuestPtr(0x1047e650u);
        u8* entryPtr = readPtr(globalTbl + 0x18u);
        if (readU32(globalTbl + 0x14u) > 0x51u) {
            entryPtr += 0x51u * 4u;
        }
        u8* const obj = readPtr(entryPtr);
        if (readGuestU32(0x10486700u) == 0u) {
            writeGuestU32(0x10486700u, 1u);
            writeGuestU32(0x10486f80u, 0x10292bf0u);
        }
        if (obj != nullptr && vcallAt<s32>(obj, 0x0cu, 0x14u, guestPtr(0x10486f80u)) != 0 &&
            obj != nullptr) {
            vcallAt<void>(obj, 0x0cu, 0x264u);
        }
    }
    writeU32(ctx + 0x00u, 2u);
}

u32 getTypedActorState_03284d44(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102a0398u, 0x10486e3cu, 0x10487328u, 0x102a03a8u);
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x032847ccu, actor);
}

u32 getTypedActorIndex_0328cb04(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102a1808u, 0x10486328u, 0x1048632cu, 0x102a1818u);
    if (actor == nullptr) {
        return 0xffffffffu;
    }
    return readU32(actor + 0x54cu);
}

u8 getTypedActorFlagA_0338b1dc(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102b7190u, 0x10486b10u, 0x10486b0cu, 0x102b71a0u);
    if (actor == nullptr) {
        return 0u;
    }
    return readU8(actor + 0x5fau);
}

u8 getTypedActorFlagB_033bc344(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102ba8c8u, 0x10486348u, 0x104864bcu, 0x102ba8e8u);
    if (actor == nullptr) {
        return 0u;
    }
    return readU8(actor + 0x728u);
}

u32 resetActorLinkAndNotify_033b57fc(u8* self) {
    callVoid(0x030bb668u, self + 0x53cu);
    callVoid(0x0378da14u, self + 0x578u);
    writeU32(self + 0x5f4u, 0xffffffffu);
    writeU8(self + 0x5f8u, 1u);
    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        u8* const target = callPtr(0x0378de50u, self + 0x584u, 0u, 0u);
        if (readGuestU32(0x1048823cu) == 0u) {
            writeGuestU32(0x1048823cu, 1u);
            writeGuestU32(0x10488240u, 0x102ba8e8u);
        }
        if (target != nullptr && vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10488240u)) != 0 &&
            target != nullptr) {
            callVoid(0x033af364u, target);
        }
        callVoid(0x0378da14u, self + 0x584u);
    }
    callVoid(0x030bb69cu, self + 0x53cu);
    return 1u;
}

void wakeAndNotifyLinkedActor_031f85b4(u8* self, u8* msg) {
    u8* const actor = callPtr(0x0378df20u, self + 0x08u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x10295b2cu);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        actor != nullptr) {
        if (readU32(self + 0x00u) == 0u && readU8(self + 0x04u) == 0u) {
            callVoid(0x0378a540u, actor, 0u);
            callVoid(0x0379760cu, actor, msg, 0u);
        } else {
            callVoid(0x0378c980u, self);
            callVoid(0x0379760cu, actor, msg, 0u);
        }
    }
}

void reconfigureHeapRange_036d444c(u8* self, u8* provider) {
    botw::GuestLocal<std::array<u8, 16>> handleBuf{};
    if ((readU32(self + 0x428cu) & 0x10u) != 0u) {
        callVoid(0x03a4d9d8u, self + 0x4260u);
        writeU32(self + 0x4258u, 0u);
        writeU32(self + 0x425cu, 0u);
        writeU32(self + 0x428cu, readU32(self + 0x428cu) & 0xffffffefu);
    }
    if (provider != nullptr) {
        const u32 alignA = readGuestU32(0x10558e78u);
        const u32 rawStart = vcallAt<u32>(provider, 0x0cu, 0x64u);
        const u32 alignedStart = ((rawStart + alignA - 1u) / alignA) * alignA;
        writeU32(self + 0x4258u, alignedStart);

        const u32 alignB = readGuestU32(0x10558e7cu);
        const u32 rawEnd = vcallAt<u32>(provider, 0x0cu, 0x6cu);
        const u32 size = ((rawEnd - readU32(self + 0x4258u)) / alignB) * alignB;
        writeU32(self + 0x425cu, size);

        callVoid(0x03a4dc14u, self + 0x4260u, size, readU32(self + 0x4258u), self + 0x427cu, 8u);
        callVoid(0x03a4d844u, handleBuf.ptr()->data(), self + 0x4260u, 0u);
        writeU32(self + 0x428cu, readU32(self + 0x428cu) | 0x10u);
    }
}

void dispatchDualSlotEvent_03963704(u8* self, u8* val_1, u8* val_2, u8* val_3) {
    const u32 key = callU32(0x03718e6cu, self, val_3);
    u8* const pair = callPtr(0x0385de60u, val_2, key);

    const s32 idx0 = static_cast<s32>(readS8(pair + 0x00u));
    u8* table0 = readPtr(self + 0x08u);
    if (static_cast<u32>(idx0) < readU32(self + 0x04u)) {
        table0 += static_cast<u32>(idx0) * 4u;
    }
    u8* const obj0 = readPtr(table0);
    const u32 val0 = callU32(0x0394670cu, self, val_3);
    vcallAt<void>(obj0, 0x00u, 0xe4u, val_1, val_2, val0);

    const s32 idx1 = static_cast<s32>(readS8(pair + 0x01u));
    if (idx1 != -1) {
        u8* table1 = readPtr(self + 0x08u);
        if (static_cast<u32>(idx1) < readU32(self + 0x04u)) {
            table1 += static_cast<u32>(idx1) * 4u;
        }
        u8* const obj1 = readPtr(table1);
        const u32 val1 = callU32(0x0394670cu, self, val_3);
        vcallAt<void>(obj1, 0x00u, 0xe4u, val_1, val_2, val1);
    }
}

u8* constructTypedLinkEntry_0386946c(u8* self, u8* owner, u8* param, u8* target) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x10u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x039651a4u, self, owner, param, target);
    writeU32(self + 0x0cu, 0xffffffffu);
    writeU32(self + 0x00u, 0x10328fe4u);
    if (readGuestU32(0x10489e78u) == 0u) {
        writeGuestU32(0x10489e78u, 1u);
        writeGuestU32(0x10495dc0u, 0x10328fc0u);
    }
    if (target != nullptr && vcallAt<s32>(target, 0x54u, 0x0cu, guestPtr(0x10495dc0u)) != 0 &&
        target != nullptr) {
        writeU32(self + 0x0cu, callU32(0x03869050u, readPtr(owner + 0x0cu)));
    }
    return self;
}

u8* resolveAndValidateProcHandle_0384bca8(u8* self) {
    u8* const slot = self + 0x04u;
    if (callS32(0x0378c788u, slot) == 0) {
        if (callS32(0x0378c7b0u, slot) == 0) {
            if (readU32(self + 0x04u) != 0u || readU8(self + 0x08u) != 0u) {
                callVoid(0x0378c734u, slot);
            }
        } else {
            callVoid(0x0378c840u, slot);
        }
    } else {
        u8* const proc = callPtr(0x0378c980u, slot);
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x103265f8u);
        }
        if (proc != nullptr && vcallAt<s32>(proc, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
            return proc;
        }
    }
    return nullptr;
}

u8* getActorParamSubEntryOrDefault_0328afc4(u8* self) {
    u8* const entry = getActorParamSubEntry(self, 0x102a1808u, 0x1bu);
    if (entry != nullptr) {
        return entry + 0x54u;
    }
    return guestPtr(0x10549dd0u);
}

void tryAcquireAndAttachProc_0310bd9c(u8* self, u8* actor, u8* arg) {
    u8* const sub = vcallAt<u8*>(actor, 0xe8u, 0x434u);
    if (sub != nullptr && vcallAt<s32>(sub, 0x04u, 0x2cu) != 0) {
        return;
    }
    if (callS32(0x0379aa18u, actor) != 0) {
        return;
    }
    callVoid(0x0379aa68u, actor, 1u);
    u8* const node = callPtr(0x0310b2f4u, self, actor);
    if (node != nullptr) {
        callVoid(0x0384bd98u, node + 0x0cu, actor, arg);
        callVoid(0x0378da14u, node);
        return;
    }
    callVoid(0x0310bcd0u, self, actor, 0u);
}

void notifyTypedActor_033bc100(u8* self, u8* arg) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102ba8c8u, 0x10486348u, 0x104864bcu, 0x102ba8e8u);
    if (actor != nullptr) {
        callVoid(0x037aaa70u, actor, arg);
    }
}

void syncActorTransformAndPhysics_03283dfc(u8* self) {
    botw::GuestLocal<std::array<u8, 52>> mtxBuf{};
    callVoid(0x03283d28u, self);
    if (callS32(0x03283de8u, self) != 0) {
        writeU32(self + 0x164u, toGuestAddr(self));
        writeU16(self + 0x16au, 0xffffu);
        writeU32(self + 0x16cu, 0x037a7cb8u);
        writeU16(self + 0x168u, 0u);
    }
    if (readU8(self + 0x568u) == 4u) {
        if (callS32(0x03282ef8u, self) != 0) {
            callVoid(0x03488a84u, mtxBuf.ptr()->data());
            callVoid(0x03c6fe5cu, mtxBuf.ptr()->data(), self + 0x1f8u);
            callVoid(0x037b4ddcu, self);
        }
        return;
    }
    callVoid(0x037985e0u, self, mtxBuf.ptr()->data());
    callVoid(0x03c6fe5cu, mtxBuf.ptr()->data(), self + 0x1f8u);
    callVoid(0x037b4ddcu, self);
    u8* const body = readPtr(self + 0x53cu);
    if (body != nullptr && callS32(0x03485c18u, body) == 0) {
        callVoid(0x03486cd4u, readPtr(self + 0x53cu), self + 0x1f8u, 1u);
    }
}

void updateEffectIfInRange_03700a88(u8* self, u8* target, u8* flagsPtr, u8* originVec,
                                    s32 forceUpdate, u8* extraArg) {
    if ((readU32(flagsPtr + 0x00u) & 0x04000000u) == 0u) {
        return;
    }
    const f32 dz = readF32(target + 0x40u) - readF32(originVec + 0x08u);
    const f32 dx = readF32(target + 0x38u) - readF32(originVec + 0x00u);
    const f32 distSq = dx * dx + dz * dz;
    f32 dist = readGuestF32(0x1030a440u);
    if (dist < distSq) {
        dist = rsqrtFast(distSq, 0x1030a4f0u, 0x1030a4ecu) * distSq;
    }
    if (forceUpdate != 0 || (readF32(self + 0x10f8u) < dist && dist < readGuestF32(0x1030a5a4u))) {
        botw::GuestLocal<std::array<u8, 12>> posBuf{};
        u8* const pos = posBuf.ptr()->data();
        writeU32(pos + 0x08u, readU32(target + 0x40u));
        writeU32(pos + 0x04u, readU32(target + 0x3cu));
        writeU32(pos + 0x00u, readU32(target + 0x38u));
        callVoid(0x036ffaecu, self, pos, extraArg, readGuestF32(0x1030a4dcu));
    }
}

u32 computeDetailLevel_032e123c(u8* self, const u8* flagPtr) {
    s32 level = readS32(self + 0xf0u);
    const f32 zero = readGuestF32(0x102ab3e8u);
    if (readU32(flagPtr + 0x00u) == 0u) {
        if (readF32(self + 0xc0u) <= zero) {
            if (readF32(self + 0xc4u) > zero && level > 2) {
                level = 2;
            }
        } else if (level > 1) {
            level = 1;
        }
    }
    u32 valA = static_cast<u32>(readU8(self + 0x0du));
    u32 valB = static_cast<u32>(readU8(self + 0x0fu));
    if ((valA != valB || readU8(self + 0x0cu) != readU8(self + 0x0eu)) &&
        readF32(self + 0x10u) > zero) {
        if (valB != 0u) {
            valA = valB;
        }
        s32 res = static_cast<s32>(valA);
        if (res < level) {
            res = level;
        }
        return static_cast<u32>(res);
    }
    if (valB == 0u) {
        valB = valA;
    }
    s32 res = static_cast<s32>(valB) - 1;
    if (res < level) {
        res = level;
    }
    return static_cast<u32>(res);
}

u32 resolveResourceHandle_035f863c(u8* self) {
    if (readPtr(self + 0x24u) != nullptr) {
        return 1u;
    }
    u8* const handle = readPtr(self + 0x18u);
    if (callS32(0x037e72a8u, handle) == 0) {
        return 0u;
    }
    u8* res = callPtr(0x037e61a8u, readPtr(self + 0x18u));
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102f6890u);
    }
    if (res == nullptr || vcallAt<s32>(res, 0x00u, 0x0cu, guestPtr(0x104868ecu)) == 0) {
        res = nullptr;
    }
    writeU32(self + 0x24u, toGuestAddr(res));
    return 1u;
}

void updateSensorContactMask_033e4248(u8* self, u8* target, u16 mask, f32 threshold) {
    if (threshold > readGuestF32(0x102bdf40u)) {
        const s32 ok = vcallAt<s32>(target, 0x74u, 0x94u, static_cast<s32>(readS16(self + 0x28u)));
        if (ok != 0 && readU8(readPtr(self + 0x20u) + 0x30u) != 0u) {
            writeU16(self + 0x2cu, static_cast<u16>(readU16(target + 0x04u) & mask));
        } else {
            writeU16(self + 0x2cu, 0u);
        }
    }
    u32 active = 0u;
    if ((readU8(self + 0x1cu) & 1u) != 0u && readU16(self + 0x2cu) != 0u) {
        active = 1u;
    }
    callVoid(0x033e35bcu, self, active);
    u8* const sub = readPtr(self + 0x4cu);
    if (sub != nullptr) {
        writeU16(sub + 0x44u, readU16(self + 0x2cu));
        callVoid(0x033e369cu, readPtr(self + 0x20u), readPtr(self + 0x4cu), self, target);
    }
}

u8 getActorParamSubByte_03289e30(u8* self) {
    u8* const entry = getActorParamSubEntry(self, 0x102a1808u, 0x1bu);
    if (entry != nullptr) {
        return readU8(entry + 0x2cu);
    }
    return 0u;
}

void destroyPhysicsBodyBase_03485a50(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }
    const s32 state = readS32(self + 0x7cu);
    writeU32(self + 0x0cu, 0x102c9c5cu);
    writeU32(self + 0x10u, 0x102c9c4cu);
    if (state != 0 && state != 3 && state != 5) {
        callVoid(0x03f9c2c4u, readPtr(self + 0x5cu) + 0x78u, 0u);
        vcallAt<void>(readPtr(self + 0x5cu), 0x00u, 0x44u);
    }
    u8* const sub = readPtr(self + 0x80u);
    if (sub != nullptr) {
        vcallAt<void>(sub, 0x0cu, 0xa4u, 3u);
        writeU32(self + 0x80u, 0u);
    }
    callVoid(0x034aae84u, self + 0x70u, 2u);
    callVoid(0x030bb614u, self + 0x14u, 2u);
    callVoid(0x030a5ab4u, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

u32 getTypedActorBitFlag_032ef838(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102ab6b0u, 0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor != nullptr) {
        return (readU32(actor + 0x7b0u) >> 2) & 1u;
    }
    return 0u;
}

u8* getTypedActorSubDataOrDefault_032efba4(u8* self) {
    u8* const actor =
        resolveActorWithTwoRtti(self, 0x102ab6b0u, 0x1048688cu, 0x104868f0u, 0x102ab6c0u);
    if (actor != nullptr) {
        return actor + 0x838u;
    }
    return guestPtr(0x10549fecu);
}

u8* constructPhysicsShapeNode_03459318(u8* self, u8* val_1, u8* val_2, u8* val_3, u8* arg4Ptr,
                                       u8* val_5) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x7cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, toGuestAddr(val_1));
    writeU32(self + 0x78u, 0x102c8450u);
    writeU32(self + 0x08u, toGuestAddr(val_5));
    writeU32(self + 0x04u, readU32(arg4Ptr + 0x00u));
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);

    if (memberNonNull(self, 0x24u)) {
        writeU16(self + 0x24u, 0u);
    } else {
        u8* const tmpA = callPtr(kOperatorNewAddr, 2u);
        if (tmpA != nullptr) {
            writeU16(tmpA, 0u);
        }
    }

    if (memberNonNull(self, 0x26u)) {
        writeU16(self + 0x26u, 0u);
    } else {
        u8* const tmpB = callPtr(kOperatorNewAddr, 2u);
        if (tmpB != nullptr) {
            writeU16(tmpB, 0u);
        }
    }

    callVoid(0x030bb49cu, self + 0x28u);
    const f32 initVal = readGuestF32(0x102c844cu);
    writeU32(self + 0x6cu, 0u);
    writeF32(self + 0x68u, initVal);
    writeF32(self + 0x64u, initVal);
    callVoid(0x030bc5fcu, self + 0x70u);
    callVoid(0x03458da0u, self, val_2, val_3);
    return self;
}

void submitDebugForceOrReport_0348ca28(u8* self, u8* vec) {
    if (callS32(0x037ffec8u, readGuestPtr(0x1047c3d8u)) != 0) {
        return;
    }
    const u32 flags = readU32(self + 0x50u);
    if ((flags & 0x400u) != 0u || ((flags >> 6) & 1u) != 0u) {
        return;
    }
    const f32 x = readF32(vec + 0x00u);
    const f32 y = readF32(vec + 0x04u);
    const f32 z = readF32(vec + 0x08u);
    if (std::isnan(x) || std::isnan(y) || std::isnan(z)) {
        callVoid(0x03486d7cu, self, 0u, guestPtr(0x102c9c04u), guestPtr(0x102c9bfcu), vec);
        return;
    }
    if ((readU32(self + 0x50u) & 1u) == 0u) {
        u8* const target = callPtr(0x03486014u, self);
        callVoid(0x034a0358u, target, vec);
    }
}

void dispatchRangeBucketCallback_03559594(u8* self, u8* target, f32 value) {
    if (readPtr(self + 0x54u) == nullptr) {
        return;
    }
    u32 bucket = 0u;
    if (value > readGuestF32(0x10470220u)) {
        if (value <= readGuestF32(0x10470224u)) {
            bucket = 1u;
        } else if (value <= readGuestF32(0x10470228u)) {
            bucket = 2u;
        } else {
            bucket = 3u;
        }
    }
    u8* const mutex = self + 0x10u;
    callVoid(0x030bb668u, mutex);
    u8* entry = nullptr;
    if (bucket < readU32(self + 0x4cu)) {
        entry = readPtr(readPtr(self + 0x54u) + bucket * 4u);
    }
    if (entry != nullptr) {
        callVoid(0x03bd73a0u, entry, target != nullptr ? target + 0x0cu : nullptr);
    }
    callVoid(0x030bb69cu, mutex);
}

} // namespace ksys

BOTW_EXPORT(0x03997288, &ksys::updateStepPatternAndSubObject_03997288);
BOTW_EXPORT(0x03474038, &ksys::destroyHeapEntryWithBuffers_03474038);
BOTW_EXPORT(0x0312e568, &ksys::getLockedIndexedEntry_0312e568);
BOTW_EXPORT(0x0338e2bc, &ksys::systemApplyEnvSetEnter_0338e2bc);
BOTW_EXPORT(0x0378d114, &ksys::resetBaseProcUnitWithLog_0378d114);
BOTW_EXPORT(0x0324cc44, &ksys::updateClampedVec3_0324cc44);
BOTW_EXPORT(0x0339f8dc, &ksys::requestActorActionOrQueue_0339f8dc);
BOTW_EXPORT(0x0368f740, &ksys::dispatchEventTriggerIfMatched_0368f740);
BOTW_EXPORT(0x031dcd50, &ksys::handleMenuEvent_031dcd50);
BOTW_EXPORT(0x03284d44, &ksys::getTypedActorState_03284d44);
BOTW_EXPORT(0x0328cb04, &ksys::getTypedActorIndex_0328cb04);
BOTW_EXPORT(0x0338b1dc, &ksys::getTypedActorFlagA_0338b1dc);
BOTW_EXPORT(0x033bc344, &ksys::getTypedActorFlagB_033bc344);
BOTW_EXPORT(0x033b57fc, &ksys::resetActorLinkAndNotify_033b57fc);
BOTW_EXPORT(0x031f85b4, &ksys::wakeAndNotifyLinkedActor_031f85b4);
BOTW_EXPORT(0x036d444c, &ksys::reconfigureHeapRange_036d444c);
BOTW_EXPORT(0x03963704, &ksys::dispatchDualSlotEvent_03963704);
BOTW_EXPORT(0x0386946c, &ksys::constructTypedLinkEntry_0386946c);
BOTW_EXPORT(0x0384bca8, &ksys::resolveAndValidateProcHandle_0384bca8);
BOTW_EXPORT(0x0328afc4, &ksys::getActorParamSubEntryOrDefault_0328afc4);
BOTW_EXPORT(0x0310bd9c, &ksys::tryAcquireAndAttachProc_0310bd9c);
BOTW_EXPORT(0x033bc100, &ksys::notifyTypedActor_033bc100);
BOTW_EXPORT(0x03283dfc, &ksys::syncActorTransformAndPhysics_03283dfc);
BOTW_EXPORT(0x03700a88, &ksys::updateEffectIfInRange_03700a88);
BOTW_EXPORT(0x032e123c, &ksys::computeDetailLevel_032e123c);
BOTW_EXPORT(0x035f863c, &ksys::resolveResourceHandle_035f863c);
BOTW_EXPORT(0x033e4248, &ksys::updateSensorContactMask_033e4248);
BOTW_EXPORT(0x03289e30, &ksys::getActorParamSubByte_03289e30);
BOTW_EXPORT(0x03485a50, &ksys::destroyPhysicsBodyBase_03485a50);
BOTW_EXPORT(0x032ef838, &ksys::getTypedActorBitFlag_032ef838);
BOTW_EXPORT(0x032efba4, &ksys::getTypedActorSubDataOrDefault_032efba4);
BOTW_EXPORT(0x03459318, &ksys::constructPhysicsShapeNode_03459318);
BOTW_EXPORT(0x0348ca28, &ksys::submitDebugForceOrReport_0348ca28);
BOTW_EXPORT(0x03559594, &ksys::dispatchRangeBucketCallback_03559594);
