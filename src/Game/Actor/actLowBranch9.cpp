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
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}
[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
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
[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU8(u8* p, u8 val) { *p = val; }
[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
}
[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(p) = val;
}
[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(p) = val;
}
[[maybe_unused]] inline void writePtr(u8* p, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = val;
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

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f64 ppcU32ToDouble(u32 val, u32 magicDoubleAddr) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(magicDoubleAddr);
}

[[maybe_unused]] inline f32 invSqrtNormLenSq(f32 lenSq, f32 threshold, f32 halfConst,
                                             f32 threeConst) {
    if (threshold < lenSq) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(lenSq));
        const f32 estSq = static_cast<f32>(est * est);
        const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
        const f32 corr = static_cast<f32>(-std::fma(
            static_cast<f64>(estSq), static_cast<f64>(lenSq), -static_cast<f64>(threeConst)));
        return corr * halfEst;
    }
    return threshold;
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
    static u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u;
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    initActorBaseLink(linkBuf);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    u32 ok = 0u;
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (actor != nullptr) {
        const u8* rttiSlot = getRttiSlot(rtti);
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

[[maybe_unused]] inline void dispatchSlotActorAction(u8* self, u32 slotIdx, u32 actionFnAddr) {
    const u8* baseSlot = self + 0x12cu;
    const u8* checkSlot = slotIdx < 20u ? (baseSlot + slotIdx * 0x0cu) : baseSlot;
    if (callU32(0x0378da88u, checkSlot) == 0u) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, checkSlot, {0x10485cd8u, 0x10485cdcu, 0x101878b0u});
    callVoid(actionFnAddr, link, 0u);
    callVoid(0x031f9d70u, link, 2u);
}

[[maybe_unused]] inline u32 acquireSharedHolder(u8* self, u32 holderPtrOff, u32 activeSlotOff,
                                                u8* heap, u32 rttiVtblAddr, u32 outerVtblAddr,
                                                u32 activeVtblAddr, u32 innerVtblSourceAddr,
                                                bool returnOneOnFail) {
    u8* holderSlot = readPtr(self + holderPtrOff);
    writePtr(self + activeSlotOff, nullptr);
    if (holderSlot == nullptr) {
        return returnOneOnFail ? 1u : 0u;
    }

    u8* holder = readPtr(holderSlot);
    if (holder == nullptr) {
        u8* allocated = callPtr(0x0308e5a0u, 0x18u, heap, 4u);
        if (allocated == nullptr) {
            return returnOneOnFail ? 1u : 0u;
        }
        writeU32(allocated + 0x00u, outerVtblAddr);
        u8* inner = allocated + 0x04u;
        writeU32(inner + 0x00u, readGuestU32(innerVtblSourceAddr));
        writeU32(inner + 0x04u, 0u);
        writeU32(inner + 0x08u, 0xffffffffu);
        writeU8(inner + 0x0cu, 0u);
        writeU32(allocated + 0x14u, 1u);
        writeU32(allocated + 0x00u, activeVtblAddr);
        writePtr(holderSlot, allocated);
        writePtr(self + activeSlotOff, holderSlot);
        return 1u;
    }

    const u8* rttiSlot = getRttiSlot({0x10488980u, 0x10488984u, rttiVtblAddr});
    if (callU32(readU32(readPtr(holder) + 0x0cu), holder, rttiSlot) == 0u) {
        return returnOneOnFail ? 1u : 0u;
    }

    writeU32(holder + 0x14u, readU32(holder + 0x14u) + 1u);
    writePtr(self + activeSlotOff, holderSlot);
    return 1u;
}

} // namespace

namespace uking {

u32 isLinkedActorStopped_02a38cec(u8* self, u32 slotIdx) {
    const u8* baseSlot = self + 0x04u;
    const u8* slot = slotIdx < 3u ? (baseSlot + slotIdx * 0x1cu) : baseSlot;
    if (callU32(0x0378da88u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x10188cbcu});
    const u32 active = callU32(0x030e1110u, link) & 0xffu;
    callVoid(0x031f9d70u, link, 2u);
    return active ^ 1u;
}

void updateLinkedVelocityNorm_0299107c(u8* self) {
    const u8* handleSlot = readPtr(self + 0x64u);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, link, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    const u32 ok = resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x10175688u});
    if (ok != 0u) {
        const u8* vel = callPtr(0x030e4334u, link);
        const f32 x = readF32(vel + 0x00u);
        const f32 z = readF32(vel + 0x08u);
        const f32 lenSq = x * x + z * z;
        const f32 threshold = readGuestF32(0x101756d8u);
        const f32 invLen = invSqrtNormLenSq(lenSq, threshold, readGuestF32(0x101756e4u),
                                            readGuestF32(0x101756e8u));
        writeF32(self + 0x100u, invLen * lenSq);
    }
    callVoid(0x031f9d70u, link, 2u);
}

void dispatchLinkedActorMessage_027d9448(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (callU32(0x0378af4cu, actor) != 0u) {
        return;
    }
    u8* slot = self + 0x24u;
    if (callU32(0x0378da88u, slot) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* link = base + 0x00u;
    u8* msgTag = base + 0x0cu;
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x10134110u});
    if (callU32(0x030e0f04u, link) != 0u) {
        writeU32(msgTag, 0x08000001u);
        u8* targetId = callPtr(0x030e0414u, link);
        callVoid(0x030e9a28u, self, targetId, msgTag, actor);
        callVoid(0x030e5958u, link, readPtr(self + 0x00u), 0u);
    }
    callVoid(0x031f9d70u, link, 2u);
}

void updateGlobalLinkedActor_02909a04(u8* self) {
    u8* globalObj = readGuestPtr(0x10463f38u);
    if (globalObj != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
        u8* link = linkBuf.ptr()->data();
        resolveActorBaseLink(link, globalObj + 0x34u, {0x10485cd8u, 0x10485cdcu, 0x1016102cu});
        if (readPtr(link + 0x04u) != nullptr && callU32(0x02d3e344u, link) != 0u &&
            callU32(0x02d39294u, link, readPtr(self + 0x00u)) != 0u) {
            callVoid(0x02909120u, self);
            callVoid(0x031f9d70u, link, 2u);
            return;
        }
        callVoid(0x031f9d70u, link, 2u);
    }
    callVoid(0x027fc0f0u, self);
}

void releaseEffectHandles_029cca04(u8* self) {
    if (readU8(readPtr(self + 0x14u)) == 0u) {
        if (readU8(readPtr(self + 0x18u)) != 0u) {
            callVoid(0x0383f67cu, self + 0x2cu);
        }
    } else {
        u8* handleA = readPtr(self + 0x2cu);
        if (handleA != nullptr && readU32(handleA + 0x0cu) == readU32(self + 0x30u)) {
            u8* owner = readPtr(handleA + 0x10u);
            callVoid(0x03b9f470u, owner, guestPtr(0x1017ee4cu), readU32(readPtr(handleA + 0x14u)));
            u8* curA = readPtr(self + 0x2cu);
            callVoid(0x03ba12a8u, owner, curA, guestPtr(0x1017ee4cu),
                     readU32(readPtr(curA + 0x14u)));
            callVoid(0x03b95524u, readPtr(self + 0x2cu));
        }

        u8* handleB = readPtr(self + 0x34u);
        if (handleB != nullptr && readU32(handleB + 0x0cu) == readU32(self + 0x38u)) {
            u8* owner = readPtr(handleB + 0x10u);
            callVoid(0x03b9f470u, owner, guestPtr(0x1017ee64u), readU32(readPtr(handleB + 0x14u)));
            u8* curB = readPtr(self + 0x34u);
            callVoid(0x03ba12a8u, owner, curB, guestPtr(0x1017ee64u),
                     readU32(readPtr(curB + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(self + 0x34u), 0xffffffffu);
        }
    }

    if (readU8(readPtr(self + 0x24u)) == readGuestU8(kEmptyStringAddr)) {
        return;
    }
    callVoid(readU32(readPtr(self + 0x28u) + 0x1cu), self + 0x24u);
    callVoid(0x0383e968u, readPtr(self + 0x00u), readPtr(self + 0x24u), 2u, 0u);
}

void sendResetMessageAndClear_02a3c8f4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* link = base + 0x00u;
    u8* msgTag = base + 0x0cu;
    resolveActorBaseLink(link, self + 0x2fbcu, {0x10485cd8u, 0x10485cdcu, 0x10188e78u});
    writeU32(self + 0x3104u, 0u);
    writeU32(msgTag, 0x03000006u);
    u8* targetId = callPtr(0x030e0414u, link);
    callVoid(0x03626870u, self + 0x2fc8u, targetId, msgTag, 0u, 1u);
    callVoid(0x0378da14u, self + 0x2fbcu);
    callVoid(0x031f9d70u, link, 2u);
}

u32 checkLinkedActorPositive_0298c850(u8* self) {
    u8* slot = readPtr(self + 0x38u) + 0x844u;
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);
    if (callU32(0x0378da88u, slot) != 0u) {
        if (readS32(slot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, link, 0u);
            callVoid(0x031f9d70u, link, 2u);
            return 0u;
        }
        const u32 ok = resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x10174f98u});
        if (ok != 0u && static_cast<s32>(callU32(0x030e7854u, link)) > 0) {
            callVoid(0x031f9d70u, link, 2u);
            return 1u;
        }
    }
    callVoid(0x031f9d70u, link, 2u);
    return 0u;
}

void finalizeTimedSlotActor_02a0409c(u8* self) {
    u8* slot = self + 0x12048u;
    if (callU32(0x0378c788u, slot) == 0u && callU32(0x0378c7b0u, slot) == 0u) {
        return;
    }

    const f32 val = readGuestF32(0x10186840u);
    const f32 halfMax = readGuestF32(0x101868acu);
    u32 intVal = 0u;
    if (val < halfMax) {
        intVal = static_cast<u32>(ppcFctiwz(static_cast<f64>(val)));
    } else {
        intVal = static_cast<u32>(ppcFctiwz(static_cast<f64>(val - halfMax))) + 0x80000000u;
    }
    writeU32(self + 0x12058u, intVal);

    if (callU32(0x0378c788u, slot) == 0u) {
        callVoid(0x0378c840u, slot);
    } else {
        u8* actor = callPtr(0x0378c87cu, slot);
        if (checkActorRtti(actor, {0x104868f4u, 0x104868f8u, 0x10186328u})) {
            callVoid(0x0378c980u, slot);
            u8* obj = readPtr(slot + 0x08u);
            if (obj != nullptr) {
                writeU16(obj + 0x634u, static_cast<u16>(readU16(obj + 0x634u) | 1u));
            }
        }
        callVoid(0x0378c734u, slot);
    }

    u8* obj = readPtr(slot + 0x08u);
    if (obj != nullptr) {
        writeU16(obj + 0x634u, static_cast<u16>(readU16(obj + 0x634u) & ~0x10u));
        writePtr(slot + 0x08u, nullptr);
    }
}

u32 checkResolvedPartnerReady_024cdf04(u8* self) {
    u8* slot = callPtr(0x0294bf4cu, readPtr(self + 0x00u));
    if (callU32(0x03396670u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);
    if (readS32(slot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, link, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return 0u;
    }

    const u32 ok = resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x100c9444u});
    if (ok != 0u && callU32(0x0202d224u, link) != 0u) {
        callVoid(0x031f9d70u, link, 2u);
        return 1u;
    }
    callVoid(0x031f9d70u, link, 2u);
    return 0u;
}

void updateBehaviorTransition_028a595c(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    u8* partner = callPtr(0x0378af6cu, actor);
    const bool valid = checkActorRtti(partner, {0x10485cd8u, 0x10485cdcu, 0x10153d64u});
    if (!valid) {
        partner = nullptr;
    } else if (((readU32(actor + 0x364u) >> 30) & 1u) != 0u) {
        callVoid(0x028a58b8u, self);
        return;
    }

    u8* stateMgr = readPtr(actor + 0x390u);
    const s32 state = readS32(stateMgr + 0xacu);
    if (state == 2) {
        callVoid(0x028a593cu, self);
        return;
    }

    if (state == 5 || partner == nullptr || callU32(0x02951ac0u, actor) == 0u) {
        if (readU32(actor + 0x4fcu) == 0u && readPtr(actor + 0xf4u) != nullptr) {
            callVoid(0x03489294u, readPtr(actor + 0xf4u), 0u);
        }
        callVoid(0x028a594cu, self);
        return;
    }

    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x40000000u);
    callVoid(0x028a58b8u, self);
}

u32 getLinkedActorPos_02a3431c(u8* self, u8* outPos) {
    u8* slot = self + 0x14u;
    if (callU32(0x0378da88u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x101885a0u});
    callVoid(0x030e5178u, link, outPos);
    callVoid(0x031f9d70u, link, 2u);
    return 1u;
}

void getPartnerOrDefaultVec_029b9a28(u8* self, u8* outVec) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    const u8* slot = callPtr(0x0294bf4cu, readPtr(self + 0x00u));
    const u32 ok = resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x1017ba84u});
    const u8* srcVec =
        (ok != 0u) ? callPtr(0x030e3c50u, link) : callPtr(0x0294ecd8u, readPtr(self + 0x00u));
    copyVec3(outVec, srcVec);
    callVoid(0x031f9d70u, link, 2u);
}

void destroyBalloonBase_02100ed4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x100212b4u);
    u8* slot = self + 0xa8u;
    if (callU32(0x0378da88u, slot) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
        u8* link = linkBuf.ptr()->data();
        initActorBaseLink(link);
        if (readS32(slot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, link, 0u);
            callVoid(0x031f9d70u, link, 2u);
        } else {
            const u32 ok =
                resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x10021220u});
            if (ok != 0u) {
                callVoid(0x030e0984u, link, 0u);
            }
            callVoid(0x031f9d70u, link, 2u);
        }
    }

    writeU32(self + 0xa4u, 0u);
    callVoid(0x0378da14u, slot);
    callVoid(0x0210187cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 checkRandomChanceEntry_026728d8(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x10105e10u}) ||
        (readU32(actor + 0xa0cu) & 1u) != 0u) {
        return 0u;
    }

    if (callU32(0x030e9a80u, self, 1u) != 0u) {
        return 1u;
    }

    const u8* packHolder = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(packHolder + 0x244u);
    if (readU32(packHolder + 0x240u) > 3u) {
        entries += 3u * 4u;
    }
    if (readPtr(entries) == nullptr) {
        callU32(0x030c499cu, readPtr(guestPtr(0x1046c948u)));
        return 0u;
    }

    const u8* packHolder2 = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries2 = readPtr(packHolder2 + 0x244u);
    if (readU32(packHolder2 + 0x240u) > 3u) {
        entries2 += 3u * 4u;
    }
    const s32 threshold = readS32(readPtr(entries2) + 0xccu);
    const u32 randVal = callU32(0x030c499cu, readPtr(guestPtr(0x1046c948u)));
    const s32 scaled = static_cast<s32>((static_cast<u64>(randVal) * 100ull) >> 32);
    return scaled < threshold ? 1u : 0u;
}

void updateCoreTimedBehavior_0291563c(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    const u32 ready = callU32(0x0339a0d0u, actor);
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* str = strBuf.ptr()->data();

    if (ready == 0u) {
        writeU32(self + 0x24u, readGuestU32(0x101638f0u));
        writeSafeString(str, 0x1016390cu);
        if (callU32(0x037b82e8u, self, str) != 1u) {
            callVoid(0x02915620u, self);
        }
        return;
    }

    const u8* globalMgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 idx = readGuestU32(0x1054aba0u + coreId * 4u);
    const u8* table = globalMgr + 0xc0u;
    if (idx < 3u) {
        table += idx * 4u;
    }

    const f32 curVal = readF32(readPtr(self + 0x20u));
    const f32 maxVal = readF32(readPtr(table));
    const u32 stepOk = callU32(0x02034490u, self + 0x24u, curVal, maxVal) & 0xffu;
    if (stepOk == 0u) {
        callVoid(readU32(readPtr(actor + 0xe8u) + 0x35cu), actor);
    }

    writeSafeString(str, 0x10163904u);
    if (callU32(0x037b82e8u, self, str) == 0u && stepOk != 0u) {
        callVoid(0x02915604u, self);
    }
}

u32 handleControlMessage_0265016c(u8* self, u8* msg) {
    const u8* res = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    const u32 msgId = readU32(res);

    if (msgId < 0x0800008eu) {
        if (msgId > 0x08000084u) {
            if (msgId < 0x0800008du) {
                writeU32(self + 0xc8u, msgId);
                writeU8(self + 0xc4u, 1u);
                return 1u;
            }
            u8* obj = readPtr(self + 0x50u);
            if (obj != nullptr) {
                callVoid(0x03364430u, obj);
            }
        }
    } else if (msgId < 0x0800008fu) {
        u8* obj = readPtr(self + 0x50u);
        if (obj != nullptr) {
            writeU16(obj + 0x44u, static_cast<u16>(readU16(obj + 0x44u) | 0x10u));
        }
    } else if (msgId == 0x0800008fu) {
        u8* obj = readPtr(self + 0x50u);
        if (obj != nullptr) {
            callVoid(0x03364320u, obj);
        }
    } else if (msgId == 0x08000090u) {
        if (readU8(self + 0x54u) != 0u) {
            writeU8(self + 0x54u, 0u);
        }
        if (readU8(self + 0x55u) != 0u) {
            callVoid(0x03364334u, readPtr(self + 0x50u));
            writeU8(self + 0x55u, 0u);
        }
        if (callU32(0x0378da88u, self + 0x38u) != 0u) {
            callVoid(0x0378da14u, self + 0x38u);
        }
    }
    return 0u;
}

u8* getLinkedPartnerName_0294e9e0() {
    const u8* slot = callPtr(0x0294bf4cu);
    if (callU32(0x0378da88u, slot) == 0u) {
        return guestPtr(0x10549dd0u);
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x1016d4b4u});
    u8* namePtr = callPtr(0x030e3fb0u, link);
    callVoid(0x031f9d70u, link, 2u);
    return namePtr;
}

void triggerActorLookAt_02a0e7c0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);
    if (readS32(self + 0x20u) == -1) {
        callVoid(0x031f9dc0u, link, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    const u32 ok =
        resolveActorBaseLink(link, self + 0x1cu, {0x10485cd8u, 0x10485cdcu, 0x10186c50u});
    if (ok != 0u && callU32(0x030e0f04u, link) != 0u) {
        u8* mtx = callPtr(0x030e3a9cu, link);
        callVoid(0x030e0d40u, link, 0u, mtx, 0u, 0u, 0u, 0u, 3u, 0xffffffffu);
    }
    callVoid(0x031f9d70u, link, 2u);
}

u32 copySlotActorTransform_02a11778(u8* self, u8* outMtx) {
    u8* slot = self + 0x284u;
    if (callU32(0x0378da88u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x10186e60u});
    u8* mtx = callPtr(0x030e3a9cu, link);
    callVoid(0x03c6fe5cu, mtx, outMtx);
    callVoid(0x031f9d70u, link, 2u);
    return 1u;
}

void finishActorAction_023bfae4(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x10487aa4u, 0x10487aa0u, 0x100a0a50u})) {
        return;
    }

    callVoid(0x0248730cu, actor, 1u, readU8(readPtr(self + 0x1cu)), 0u);
    if (readU8(readPtr(self + 0x18u)) != 0u) {
        callVoid(0x02a1f5dcu, actor + 0xf04u, 0u);
    }

    const s32 state = readS32(actor + 0xedcu);
    if (state == 1 || state == 5 || state == 9) {
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        u8* str = strBuf.ptr()->data();
        writeSafeString(str, 0x100a0a64u);
        callVoid(0x024887f4u, actor, readPtr(self + 0x00u), str);
    }

    callVoid(0x024884fcu, actor, readPtr(self + 0x00u));
    if (readU8(readPtr(self + 0x20u)) != readGuestU8(kEmptyStringAddr)) {
        callVoid(0x037946f0u, self, guestPtr(0x100a0a70u), 0u, 3u, 0u, readGuestF32(0x100a0a60u));
    }
    writeU16(actor + 0xea4u, static_cast<u16>(readU16(actor + 0xea4u) & ~0x400u));
}

void sendGlobalPartnerFlagMessage_0293ae60(u8* self) {
    if (callU32(0x02939fe8u, self) == 0u) {
        return;
    }

    u8* globalObj = readGuestPtr(0x10463f38u);
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* link = base + 0x00u;
    u8* msgTag = base + 0x0cu;
    initActorBaseLink(link);
    writeU32(msgTag, 0x08000027u);
    if (globalObj != nullptr) {
        resolveActorBaseLink(link, globalObj + 0x34u, {0x10485cd8u, 0x10485cdcu, 0x1016b334u});
        if (readPtr(link + 0x04u) != nullptr) {
            u8* targetId = callPtr(0x030e0414u, link);
            callVoid(0x037d6ab8u, self + 0xb0u, targetId, msgTag, 0u, 1u);
        }
    }
    callVoid(0x031f9d70u, link, 2u);
}

u32 checkLinkedPartnerMatch_0294bfec(u32 param) {
    const u8* slot = callPtr(0x0294bf4cu);
    if (callU32(0x0378da88u, slot) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, slot, {0x10485cd8u, 0x10485cdcu, 0x1016d4b4u});
    const u32 result = callU32(0x0200a534u, link, param);
    callVoid(0x031f9d70u, link, 2u);
    return result;
}

u32 acquireSharedHolderA_029dc130(u8* self, u8* heap) {
    return acquireSharedHolder(self, 0x40u, 0x44u, heap, 0x101829c0u, 0x101829e0u, 0x10182a00u,
                               0x10182a20u, false);
}

u32 applyParamAndDispatch_024aa0d0(u8* mgr, u8* param) {
    if (callU32(0x0378c788u, mgr) == 0u) {
        return 0u;
    }

    u8* actor = callPtr(0x0378c980u, mgr);
    if (!checkActorRtti(actor, {0x10485cd8u, 0x10485cdcu, 0x100c4bf8u})) {
        return 0u;
    }

    u8* pack = readPtr(actor + 0x390u) + 0xd4u;
    botw::GuestLocal<std::array<u8, 0x14u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* keyStr = base + 0x00u;
    u8* scaleVec = base + 0x08u;

    const u32 val3c = readU32(param + 0x3cu);
    writeSafeString(keyStr, 0x100c5158u);
    u8* ptrA = callPtr(0x030ec10cu, pack, keyStr, 1u, 1u);
    if (ptrA != nullptr) {
        writeU32(ptrA, val3c);
    }

    const s32 intVal = ppcFctiwz(static_cast<f64>(readF32(param + 0x30u)));
    writeSafeString(keyStr, 0x100c514cu);
    u8* ptrB = callPtr(0x030ec10cu, pack, keyStr, 1u, 1u);
    if (ptrB != nullptr) {
        writeS32(ptrB, intVal);
    }

    const u32 scale = readU32(param + 0x38u);
    writeU32(scaleVec + 0x00u, scale);
    writeU32(scaleVec + 0x04u, scale);
    writeU32(scaleVec + 0x08u, scale);
    callVoid(0x03798ae8u, actor, param, scaleVec);
    return 1u;
}

void leaveDragonRoot_02570e0c(u8* self) {
    callVoid(0x0257a32cu, self);
    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x104867c4u, 0x104867c0u, 0x100e2c70u})) {
        return;
    }

    if (readS32(actor + 0x16dcu) == 3) {
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        u8* str = strBuf.ptr()->data();
        writeSafeString(str, 0x100e3068u);
        if (callU32(0x020132acu, actor, str, 0xffffffffu) != 0u) {
            writeSafeString(str, 0x100e3048u);
            callVoid(0x0200c13cu, actor, 1u, str, 0xffffffffu);
            writeSafeString(str, 0x100e3054u);
            callVoid(0x0200c13cu, actor, 0u, str, 0xffffffffu);
        }
    }

    u8* handle = readPtr(self + 0x228u);
    if (handle != nullptr) {
        u8* mgr = readGuestPtr(0x1046d3acu);
        if (mgr != nullptr) {
            u8* sub = readPtr(mgr + 0x175c4u);
            if (sub != nullptr) {
                callVoid(0x031e28f0u, sub, handle);
                writePtr(self + 0x228u, nullptr);
            }
        }
    }
    callVoid(0x0383f67cu, self + 0x204u);
}

u32 evaluateLinkedPos_0294f5c4(u8* handleSlot) {
    botw::GuestLocal<std::array<u8, 0x18u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* link = base + 0x00u;
    u8* pos = base + 0x0cu;
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1016d4b4u});
    const u8* mtx = callPtr(0x030e3a9cu, link);
    writeU32(pos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(pos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(pos + 0x08u, readU32(mtx + 0x2cu));
    const u32 result = callU32(0x0294f564u, pos);
    callVoid(0x031f9d70u, link, 2u);
    return result;
}

void triggerSlotActionA_02a1f2c8(u8* self, u32 slotIdx) {
    dispatchSlotActorAction(self, slotIdx, 0x030e0bd0u);
}

void triggerSlotActionB_02a1f424(u8* self, u32 slotIdx) {
    dispatchSlotActorAction(self, slotIdx, 0x030e0984u);
}

void updateClampedActorState_021c6cf0(u8* self) {
    if (readGuestPtr(0x1046d3acu) == nullptr) {
        callVoid(0x030ea2e0u, self);
        writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        return;
    }

    u8* target = callPtr(0x021c6c48u, self);
    if (target == nullptr) {
        callVoid(0x030ea2e0u, self);
        writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        return;
    }

    const u32 mode = readU32(readPtr(self + 0x14u));
    if (mode > 1u) {
        callVoid(0x030ea2e0u, self);
        writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        return;
    }

    callVoid(0x035f2888u, target, mode == 0u ? 1u : 0u);
    const f32 valA = readF32(readPtr(self + 0x1cu));
    const f32 valB = readF32(readPtr(self + 0x18u));
    const u32 fnAddr = readU32(readPtr(target + 0x0cu) + 0x24cu);
    const f32 clamped = (valA <= valB) ? valA : valB;
    callVoid(fnAddr, target, clamped);
}

u32 queryGlobalLinkedPartner_0291de44(u8* self) {
    u8* ctx = callPtr(0x0294e3b8u, readPtr(self + 0x00u));
    if (ctx == nullptr || callU32(0x03396390u, ctx) == 0u) {
        return 0u;
    }

    u8* globalObj = readGuestPtr(0x10463f38u);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, globalObj + 0x34u, {0x10485cd8u, 0x10485cdcu, 0x101655acu});
    const u32 result = callU32(0x02d3ef30u, link);
    callVoid(0x031f9d70u, link, 2u);
    return result;
}

u32 acquireSharedHolderB_021f6398(u8* self, u8* heap) {
    return acquireSharedHolder(self, 0x10u, 0x14u, heap, 0x1004f180u, 0x1004f1a0u, 0x1004f1c0u,
                               0x1004f1e0u, true);
}

void triggerBoneAttack_025f6af4(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (actor == nullptr) {
        return;
    }
    u8* model = readPtr(actor + 0x330u);
    if (model == nullptr) {
        return;
    }

    u8* bodyKey = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(bodyKey + 0x04u) + 0x1cu), bodyKey);
    u8* body = callPtr(0x037a7f44u, actor, readPtr(bodyKey + 0x00u), guestPtr(0x100f2c58u));
    if (body == nullptr) {
        return;
    }

    const s32 bonePair = static_cast<s32>(callU32(0x03985f28u, model, self + 0x48u));
    if ((bonePair >> 16) == -1 || static_cast<s16>(bonePair) == -1) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> mtxBuf;
    u8* mtx = mtxBuf.ptr()->data();
    callVoid(0x025f6a1cu, self, mtx);
    callVoid(0x03486cd4u, body, mtx, 1u);
    callVoid(0x02c199ecu, body, 0u);
    callVoid(0x02c1a140u, body, 0u);

    u8* atkMgr = callPtr(0x02c199c0u, readPtr(self + 0x00u));
    const u8* packHolder = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entriesA = readPtr(packHolder + 0x244u);
    if (readU32(packHolder + 0x240u) > 8u) {
        entriesA += 8u * 4u;
    }
    const u8* entriesB = readPtr(packHolder + 0x244u);
    if (readU32(packHolder + 0x240u) > 8u) {
        entriesB += 8u * 4u;
    }
    callVoid(0x02c14f90u, atkMgr, 0x2000u, 0x4000u, readU32(readPtr(entriesA) + 0x2cu),
             readU32(readPtr(entriesB) + 0x3cu), 0u, 1u, 0xffffffffu, readGuestF32(0x100f2c40u));
}

} // namespace uking

BOTW_EXPORT(0x02a38cec, &uking::isLinkedActorStopped_02a38cec);
BOTW_EXPORT(0x0299107c, &uking::updateLinkedVelocityNorm_0299107c);
BOTW_EXPORT(0x027d9448, &uking::dispatchLinkedActorMessage_027d9448);
BOTW_EXPORT(0x02909a04, &uking::updateGlobalLinkedActor_02909a04);
BOTW_EXPORT(0x029cca04, &uking::releaseEffectHandles_029cca04);
BOTW_EXPORT(0x02a3c8f4, &uking::sendResetMessageAndClear_02a3c8f4);
BOTW_EXPORT(0x0298c850, &uking::checkLinkedActorPositive_0298c850);
BOTW_EXPORT(0x02a0409c, &uking::finalizeTimedSlotActor_02a0409c);
BOTW_EXPORT(0x024cdf04, &uking::checkResolvedPartnerReady_024cdf04);
BOTW_EXPORT(0x028a595c, &uking::updateBehaviorTransition_028a595c);
BOTW_EXPORT(0x02a3431c, &uking::getLinkedActorPos_02a3431c);
BOTW_EXPORT(0x029b9a28, &uking::getPartnerOrDefaultVec_029b9a28);
BOTW_EXPORT(0x02100ed4, &uking::destroyBalloonBase_02100ed4);
BOTW_EXPORT(0x026728d8, &uking::checkRandomChanceEntry_026728d8);
BOTW_EXPORT(0x0291563c, &uking::updateCoreTimedBehavior_0291563c);
BOTW_EXPORT(0x0265016c, &uking::handleControlMessage_0265016c);
BOTW_EXPORT(0x0294e9e0, &uking::getLinkedPartnerName_0294e9e0);
BOTW_EXPORT(0x02a0e7c0, &uking::triggerActorLookAt_02a0e7c0);
BOTW_EXPORT(0x02a11778, &uking::copySlotActorTransform_02a11778);
BOTW_EXPORT(0x023bfae4, &uking::finishActorAction_023bfae4);
BOTW_EXPORT(0x0293ae60, &uking::sendGlobalPartnerFlagMessage_0293ae60);
BOTW_EXPORT(0x0294bfec, &uking::checkLinkedPartnerMatch_0294bfec);
BOTW_EXPORT(0x029dc130, &uking::acquireSharedHolderA_029dc130);
BOTW_EXPORT(0x024aa0d0, &uking::applyParamAndDispatch_024aa0d0);
BOTW_EXPORT(0x02570e0c, &uking::leaveDragonRoot_02570e0c);
BOTW_EXPORT(0x0294f5c4, &uking::evaluateLinkedPos_0294f5c4);
BOTW_EXPORT(0x02a1f2c8, &uking::triggerSlotActionA_02a1f2c8);
BOTW_EXPORT(0x02a1f424, &uking::triggerSlotActionB_02a1f424);
BOTW_EXPORT(0x021c6cf0, &uking::updateClampedActorState_021c6cf0);
BOTW_EXPORT(0x0291de44, &uking::queryGlobalLinkedPartner_0291de44);
BOTW_EXPORT(0x021f6398, &uking::acquireSharedHolderB_021f6398);
BOTW_EXPORT(0x025f6af4, &uking::triggerBoneAttack_025f6af4);
