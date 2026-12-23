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

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}
[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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
[[maybe_unused]] inline void writeU64(u8* p, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(p) = val;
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

[[maybe_unused]] inline void writeSafeStringPtr(u8* ptr, u8* cstr) {
    writePtr(ptr + 0x00u, cstr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline f32 s32ToFloat(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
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

[[maybe_unused]] inline void updateTimerActionCommon(u8* self, bool checkSubTimer) {
    if (callS32(0x026f3864u, self) == 0) {
        const u32 minVal = readU32(self + 0x6cu);
        const u32 maxVal = readU32(self + 0x70u);
        f32 val = 0.0f;
        if (minVal == maxVal) {
            val = s32ToFloat(minVal, 0x10119470u);
        } else {
            const u32 rng = callU32(0x030c499cu, readGuestU32(0x1046c948u));
            const u32 delta = maxVal - minVal;
            const u32 scaled =
                static_cast<u32>((static_cast<u64>(rng) * static_cast<u64>(delta)) >> 32u);
            val = s32ToFloat(scaled + minVal, 0x10119470u);
        }
        writeF32(self + 0x68u, val);
        if (!(readGuestF32(0x10119450u) < val)) {
            callVoid(0x026f3884u, self);
            return;
        }
    } else {
        callVoid(0x0379241cu, self + 0x68u, readGuestF32(0x10119454u));
        if (!(readGuestF32(0x10119450u) < readF32(self + 0x68u))) {
            callVoid(0x026f3884u, self);
            return;
        }
    }

    if (callS32(0x026f52d4u, self) == 0) {
        if (checkSubTimer) {
            callVoid(0x037924b4u, self + 0x50u);
            if (readF32(self + 0x50u) <= readGuestF32(0x10119580u)) {
                callVoid(readU32(readPtr(self + 0x0cu) + 0x12cu), self);
            }
        } else {
            callVoid(readU32(readPtr(self + 0x0cu) + 0x12cu), self);
        }
        return;
    }
    if (callS32(0x026f54fcu, self) == 0) {
        callVoid(0x026f55acu, self);
        return;
    }
    callVoid(0x026f5504u, self);
}

} // namespace

namespace uking {

void updateActionByState_026c0b58(u8* self, u32 param2) {
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* strPrimary = localBuf.ptr()->data() + 0x00u;
    u8* strFallback = localBuf.ptr()->data() + 0x08u;

    u8* actor = readPtr(self);
    u8* stateObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x42cu), actor);
    if (stateObj == nullptr) {
        writeSafeString(strFallback, 0x1011097cu);
        if (callS32(0x037b82e8u, self, strFallback) != 1) {
            callVoid(0x026c0b48u, self, param2);
        }
        return;
    }

    const u32 state = readU32(stateObj) & 0xffu;
    if (state == 1u) {
        writeSafeString(strPrimary, 0x1011094cu);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026c0b18u, self, param2);
        }
        return;
    }
    if (state != 0u && state < 3u) {
        writeSafeString(strPrimary, 0x10110970u);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026c0b38u, self, param2);
        }
        return;
    }
    if (state == 3u) {
        writeSafeString(strPrimary, 0x10110964u);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026c0b28u, self, param2);
        }
        return;
    }

    writeSafeString(strPrimary, 0x1011097cu);
    if (callS32(0x037b82e8u, self, strPrimary) != 1) {
        callVoid(0x026c0b48u, self, param2);
    }
}

void updateActionBySubState_026bd0ec(u8* self, u32 param2) {
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* strPrimary = localBuf.ptr()->data() + 0x00u;
    u8* strFallback = localBuf.ptr()->data() + 0x08u;

    u8* actor = readPtr(self);
    u8* stateObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x41cu), actor);
    if (stateObj == nullptr) {
        writeSafeString(strFallback, 0x10110308u);
        if (callS32(0x037b82e8u, self, strFallback) != 1) {
            callVoid(0x026bd0dcu, self, param2);
        }
        return;
    }

    const u32 state = readU32(stateObj + 0x104u);
    if (state == 1u) {
        writeSafeString(strPrimary, 0x101102d8u);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026bd0acu, self, param2);
        }
        return;
    }
    if (state != 0u && state < 3u) {
        writeSafeString(strPrimary, 0x101102fcu);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026bd0ccu, self, param2);
        }
        return;
    }
    if (state == 3u) {
        writeSafeString(strPrimary, 0x101102f0u);
        if (callS32(0x037b82e8u, self, strPrimary) != 1) {
            callVoid(0x026bd0bcu, self, param2);
        }
        return;
    }

    writeSafeString(strPrimary, 0x10110308u);
    if (callS32(0x037b82e8u, self, strPrimary) != 1) {
        callVoid(0x026bd0dcu, self, param2);
    }
}

void calcTargetLookPos_02717a38(u8* self, u8* outPos) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return;
    }

    u8* targetHandle = callPtr(0x0294e3b8u, actor);
    const u8* srcPos = nullptr;
    if (targetHandle == nullptr || callS32(0x0378da88u, targetHandle) == 0 ||
        callS32(0x03396390u, targetHandle) == 0) {
        srcPos = callPtr(0x02b62a40u);
    } else {
        srcPos = callPtr(0x0294e940u, actor);
    }

    writeU32(outPos + 0x00u, readU32(srcPos + 0x00u));
    const f32 baseY = readF32(srcPos + 0x04u);
    writeF32(outPos + 0x04u, baseY);
    writeU32(outPos + 0x08u, readU32(srcPos + 0x08u));
    writeF32(outPos + 0x04u, baseY + readGuestF32(0x1011c438u));

    botw::GuestLocal<std::array<u8, 0x48u>> localBuf;
    u8* mtx = localBuf.ptr()->data() + 0x00u;
    u8* startPos = localBuf.ptr()->data() + 0x30u;
    u8* hitPos = localBuf.ptr()->data() + 0x3cu;

    const s16 idx0 = readS16(self + 0xd0u);
    const s16 idx1 = readS16(self + 0xd2u);
    u8* listObj = readPtr(actor + 0x330u);
    if (idx0 == -1 || idx1 == -1 || listObj == nullptr) {
        writeU32(startPos + 0x00u, readU32(actor + 0x204u));
        writeU32(startPos + 0x04u, readU32(actor + 0x214u));
        writeU32(startPos + 0x08u, readU32(actor + 0x224u));
    } else {
        const u32 uIdx = static_cast<u32>(static_cast<s32>(idx0));
        u8* slotPtr = (uIdx < readU32(listObj + 0x1cu))
                          ? readPtr(readPtr(listObj + 0x24u) + uIdx * 4u)
                          : nullptr;
        u8* bone = readPtr(slotPtr);
        callVoid(readU32(readPtr(bone + 0x74u) + 0x74u), bone, mtx);
        writeU32(startPos + 0x00u, readU32(mtx + 0x0cu));
        writeU32(startPos + 0x04u, readU32(mtx + 0x1cu));
        writeU32(startPos + 0x08u, readU32(mtx + 0x2cu));
    }

    if (callS32(0x02b67a70u, startPos, outPos, 0u, actor, hitPos, 0u, 0u,
                readGuestF32(0x1011c3c0u)) != 0) {
        copyVec3(outPos, hitPos);
    }
}

u32 getHandleTargetPos_02a27c08(u8* self, u8* outPos) {
    u8* handleSlot = readPtr(self + 0x34u);
    if (handleSlot == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot + 0x08u,
                                        {0x10485cd8u, 0x10485cdcu, 0x10187d04u});
    if (ok != 0u) {
        u8* target = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
        writeU32(outPos + 0x00u, readU32(target + 0x0cu));
        writeU32(outPos + 0x04u, readU32(target + 0x1cu));
        writeU32(outPos + 0x08u, readU32(target + 0x2cu));
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 1u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

u32 checkTargetProp_027f6480(u8* self, u8* handleSlot) {
    if (readU8(readPtr(self + 0x50u)) == 0u) {
        return 1u;
    }
    if (callS32(0x02b71eb0u, readPtr(self), handleSlot) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot,
                                        {0x10485cd8u, 0x10485cdcu, 0x10138c50u});
    if (ok != 0u && callS32(0x030e44e4u, linkBuf.ptr()->data(), 0x1au) != 0) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 1u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

void sendActorAttachmentMsg_028754bc(u8* self) {
    if (readU8(self + 0x7cu) != 0u || callS32(0x0378da88u, self + 0x70u) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x70u,
                                        {0x10485cd8u, 0x10485cdcu, 0x1014b384u});
    if (ok != 0u) {
        if (callS32(0x030e0f04u, linkBuf.ptr()->data()) != 0) {
            callVoid(0x030e0e24u, linkBuf.ptr()->data(), readPtr(self) + 0x1f8u, 0u, 0u, 0u, 0u, 0u,
                     0xffffffffu);
            writeU8(self + 0x7cu, 1u);
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return;
        }
        if (callS32(0x030e0facu, linkBuf.ptr()->data()) != 0) {
            callVoid(0x030e0bd0u, linkBuf.ptr()->data(), 0u);
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 checkHandleAndActorCond_02a2a398(u8* handlePtr, u8* actorPtr) {
    if (handlePtr == nullptr && actorPtr == nullptr) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x24u>> localBuf;
    u8* linkBuf = localBuf.ptr()->data() + 0x00u;
    u8* posA = localBuf.ptr()->data() + 0x0cu;
    u8* posB = localBuf.ptr()->data() + 0x18u;

    u8* posAPtr = nullptr;
    if (handlePtr != nullptr) {
        resolveActorBaseLink(linkBuf, handlePtr, {0x10485cd8u, 0x10485cdcu, 0x10187d04u});
        u8* target = callPtr(0x030e3a9cu, linkBuf);
        writeU32(posA + 0x00u, readU32(target + 0x0cu));
        writeU32(posA + 0x04u, readU32(target + 0x1cu));
        writeU32(posA + 0x08u, readU32(target + 0x2cu));
        posAPtr = posA;
        callVoid(0x031f9d70u, linkBuf, 2u);
    }

    u8* posBPtr = nullptr;
    if (actorPtr != nullptr) {
        writeU32(posB + 0x00u, readU32(actorPtr + 0x204u));
        writeU32(posB + 0x04u, readU32(actorPtr + 0x214u));
        writeU32(posB + 0x08u, readU32(actorPtr + 0x224u));
        posBPtr = posB;
    }

    return callU32(0x02a2a270u, posAPtr, posBPtr);
}

u32 addTargetPosParam_0294c25c(u8* paramPack, u8* keyCstr) {
    u8* handleSlot = callPtr(0x02b62ba8u);

    botw::GuestLocal<std::array<u8, 0x28u>> localBuf;
    u8* linkBuf = localBuf.ptr()->data() + 0x00u;
    u8* posBuf = localBuf.ptr()->data() + 0x0cu;
    u8* keyStrA = localBuf.ptr()->data() + 0x18u;
    u8* keyStrB = localBuf.ptr()->data() + 0x20u;

    if (callS32(0x0378da88u, handleSlot) == 0) {
        writeSafeStringPtr(keyStrB, keyCstr);
        callVoid(0x030ec7dcu, paramPack, guestPtr(0x10549dd0u), keyStrB, 0xffffffffu);
        return 0u;
    }

    resolveActorBaseLink(linkBuf, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1016d4b4u});
    u8* target = callPtr(0x030e3a9cu, linkBuf);
    writeU32(posBuf + 0x00u, readU32(target + 0x0cu));
    writeU32(posBuf + 0x04u, readU32(target + 0x1cu));
    writeU32(posBuf + 0x08u, readU32(target + 0x2cu));
    writeSafeStringPtr(keyStrA, keyCstr);
    callVoid(0x030ec7dcu, paramPack, posBuf, keyStrA, 0xffffffffu);
    callVoid(0x031f9d70u, linkBuf, 2u);
    return 1u;
}

u32 getActorLinkPosOrBase_02005250(u8* self, u8* outPos) {
    if (((readU16(self + 0x90cu) >> 9u) & 1u) == 0u) {
        return callU32(0x03799e94u, self, outPos);
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x7d8u,
                         {0x10485cd8u, 0x10485cdcu, 0x10001a9cu});
    u8* target = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    writeU32(outPos + 0x00u, readU32(target + 0x0cu));
    writeU32(outPos + 0x04u, readU32(target + 0x1cu));
    writeU32(outPos + 0x08u, readU32(target + 0x2cu));
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

void updateStateAnimAndFlag_023d9c64(u8* self) {
    const u32 idx = readU32(readPtr(self + 0x10u));
    if (idx < 10u) {
        const u32 nameAddr = readGuestU32(0x100a4484u + idx * 4u);
        callVoid(0x037946f0u, self, guestPtr(nameAddr), 0u, 0u, 0u, readGuestF32(0x100a447cu));
    } else {
        callVoid(0x037946f0u, self, guestPtr(0x100a44b8u), 0u, 0u, 0u, readGuestF32(0x100a447cu));
    }

    const s32 state = readS32(readPtr(self + 0x10u));
    if (state != 4) {
        u8* obj = readPtr(readPtr(self + 0x14u));
        if (obj != nullptr) {
            const u8* rttiSlot = getRttiSlot({0x1048a7b0u, 0x1048a7b4u, 0x100a4454u});
            if (callS32(readU32(readPtr(obj) + 0x0cu), obj, rttiSlot) != 0) {
                if (readU8(obj + 0x04u) != 0u) {
                    writeU64(self + 0x18u,
                             callU64(0x031abb78u, readPtr(self), guestPtr(0x100a44ccu)));
                    u8* sub = readPtr(readPtr(self) + 0xf4u);
                    if (sub != nullptr) {
                        callVoid(0x03489708u, sub, guestPtr(0x10549dd0u),
                                 readGuestF32(0x100a4480u));
                    }
                    return;
                }
                if (readU8(obj + 0x05u) != 0u) {
                    writeU64(self + 0x20u,
                             callU64(0x031abb78u, readPtr(self), guestPtr(0x100a44acu)));
                }
            }
        }
    }

    u8* sub = readPtr(readPtr(self) + 0xf4u);
    if (sub != nullptr) {
        callVoid(0x03489708u, sub, guestPtr(0x10549dd0u), readGuestF32(0x100a4480u));
    }
}

void updateLookAtTarget_025cd2a0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x20u>> localBuf;
    u8* linkBuf = localBuf.ptr()->data() + 0x00u;
    u8* posBuf = localBuf.ptr()->data() + 0x0cu;
    u8* strBuf = localBuf.ptr()->data() + 0x18u;

    writeSafeString(strBuf, 0x100ee26cu);
    if (callS32(0x037b82e8u, self, strBuf) != 1) {
        callVoid(0x02950880u, readPtr(self));
        return;
    }

    resolveActorBaseLink(linkBuf, readPtr(self + 0x24u), {0x10485cd8u, 0x10485cdcu, 0x100ee1d8u});
    u8* target = callPtr(0x030e3a9cu, linkBuf);
    writeU32(posBuf + 0x00u, readU32(target + 0x0cu));
    writeU32(posBuf + 0x04u, readU32(target + 0x1cu));
    writeU32(posBuf + 0x08u, readU32(target + 0x2cu));
    callVoid(0x02950718u, readPtr(self), posBuf);
    callVoid(0x031f9d70u, linkBuf, 2u);
}

u32 getHandleTargetPos_02a34180(u8* self, u8* outPos) {
    if (callS32(0x0378da88u, self + 0x14u) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x14u,
                         {0x10485cd8u, 0x10485cdcu, 0x101885a0u});
    u8* target = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    writeU32(outPos + 0x00u, readU32(target + 0x0cu));
    writeU32(outPos + 0x04u, readU32(target + 0x1cu));
    writeU32(outPos + 0x08u, readU32(target + 0x2cu));
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

void cleanupObjLinks_02374bf0(u8* self, u8* actor) {
    u8* nodeA = readPtr(self + 0x14u);
    if (nodeA != nullptr && readU32(nodeA + 0x0cu) == readU32(self + 0x18u)) {
        u8* mgr = readPtr(nodeA + 0x10u);
        callVoid(0x03b9f470u, mgr, guestPtr(0x10092804u), readPtr(readPtr(nodeA + 0x14u)));
        callVoid(0x03ba12a8u, mgr, readPtr(self + 0x14u), guestPtr(0x10092804u),
                 readPtr(readPtr(readPtr(self + 0x14u) + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x14u), 0xffffffffu);
    }

    callVoid(0x0383f67cu, self + 0x1cu);
    callVoid(0x0383f67cu, self + 0x2cu);

    u8* nodeB = readPtr(self + 0x3cu);
    if (nodeB != nullptr && readU32(nodeB + 0x0cu) == readU32(self + 0x40u)) {
        u8* mgr = readPtr(nodeB + 0x10u);
        callVoid(0x03b9f470u, mgr, guestPtr(0x10092804u), readPtr(readPtr(nodeB + 0x14u)));
        callVoid(0x03ba12a8u, mgr, readPtr(self + 0x3cu), guestPtr(0x10092804u),
                 readPtr(readPtr(readPtr(self + 0x3cu) + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x3cu), 0xffffffffu);
    }

    const u8* rttiSlot = getRttiSlot({0x104867bcu, 0x104867b8u, 0x100927f4u});
    if (actor != nullptr &&
        callS32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0) {
        u8* refObj = readPtr(self + 0x0cu);
        if (refObj != nullptr) {
            writeU32(self + 0x0cu, 0u);
            callVoid(0x0308e808u, self);
            writeS32(refObj + 0x08u, readS32(refObj + 0x08u) - 1);
        }
    }
}

u32 getActorFromGlobalHandle_024c3ef0() {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* holder = callPtr(0x024c3cf0u);
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), holder + 0x10u,
                                        {0x10485cd8u, 0x10485cdcu, 0x100c7e34u});
    if (ok == 0u || readU32(linkBuf.ptr()->data() + 0x04u) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }
    const u32 res = callU32(0x030e6aecu, linkBuf.ptr()->data(), 0xffffffffu);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return res;
}

void enterActionReset_02701a90(u8* self) {
    const u32 val = callU32(0x027019e8u, self);
    const f32 fVal = s32ToFloat(val, 0x1011a400u);
    writeF32(self + 0x4cu, fVal);
    writeF32(self + 0x50u, fVal);
    writeF32(self + 0x54u, readGuestF32(0x1011a384u));

    u8* actor = readPtr(self);
    u8* comp = readPtr(actor + 0x3b0u);
    if (comp != nullptr) {
        writeU16(comp + 0x26u, readU16(comp + 0x26u) & 0xfffeu);
        actor = readPtr(self);
    }

    const u8* rttiSlot = getRttiSlot({0x104864c8u, 0x104864ccu, 0x1011a300u});
    if (actor != nullptr &&
        callS32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0) {
        writeU16(actor + 0x90cu, readU16(actor + 0x90cu) & 0xfeffu);
    }

    callVoid(0x0379c1b4u, readPtr(self), 0x2cu, 0u);
    callVoid(0x026fd4ecu, self, 0u);
    callVoid(0x026fcd0cu, self, 0u);
    callVoid(0x026fd3e0u, self, 0u);
    callVoid(0x026fc8b8u, self);
    callVoid(0x037b8284u, self, guestPtr(0x1011a688u), 0u);

    if (callS32(0x026fd298u, self) == 0 && readU8(self + 0x8du) == 0u) {
        callVoid(0x0339bd58u, readPtr(self));
        return;
    }
    writeU32(readPtr(self) + 0x364u, readU32(readPtr(self) + 0x364u) | 0x20u);
    callVoid(0x0339bd70u, readPtr(self));
}

void updateSubStateMachine_028e3d74(u8* self) {
    if (readU8(readPtr(self + 0x30u)) != 0u) {
        writeU32(self + 0x3cu, 0u);
        callVoid(0x028e3d50u, self);
        return;
    }

    const u32 state = readU32(self + 0x3cu);
    if (state == 0u) {
        callVoid(0x028e3d50u, self);
        return;
    }
    if (state == 1u) {
        callVoid(0x028e3d5cu, self);
        return;
    }
    if (state != 2u || readU8(readPtr(self + 0x20u)) != 0u) {
        writeU32(self + 0x3cu, 0u);
        callVoid(0x028e3d50u, self);
        return;
    }

    u8* actor = readPtr(self);
    const u8* rttiSlot = getRttiSlot({0x10487aa4u, 0x10487aa0u, 0x1015b2c0u});
    if (actor != nullptr &&
        callS32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0) {
        if (((readU16(actor + 0xea4u) >> 2u) & 1u) != 0u) {
            writeU32(self + 0x3cu, 0u);
            callVoid(0x028e3d50u, self);
            return;
        }
    }
    callVoid(0x028e3d68u, self);
}

void updateMountState_02a0dbb4(u8* self, s32 mountFlag) {
    callVoid(0x03485f68u, readPtr(self + 0x2cu));
    u8* holder = readPtr(self + 0x28u);
    u8* refObj = readPtr(holder + 0x0cu);
    if (refObj != nullptr) {
        writeU32(holder + 0x0cu, 0u);
        callVoid(0x0308e808u, holder);
        writeS32(refObj + 0x08u, readS32(refObj + 0x08u) - 1);
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x1cu,
                                        {0x10485cd8u, 0x10485cdcu, 0x10186c50u});
    if (ok != 0u) {
        if (mountFlag != 0) {
            callVoid(0x030e0a38u, linkBuf.ptr()->data());
        } else {
            callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
        }
    }
    writeU32(self + 0x18u, readU32(self + 0x18u) | 0x80u | 1u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void destroyActorDerived_020b0888(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x10014480u);
    writeU32(self + 0xecu, 0x100144a8u);
    writeU32(self + 0xf0u, 0x10014490u);

    u8* subA = readPtr(self + 0xc38u);
    writeU32(self + 0xc40u, 0x10014410u);
    if (subA != nullptr) {
        callVoid(readU32(readPtr(subA + 0x1cu) + 0x64u), subA, self + 0xc30u);
    }

    callVoid(0x02ae06f4u, self + 0xb4cu, 2u);
    writeU32(self + 0x904u, 0x101a8a6cu);
    callVoid(0x0378da14u, self + 0xa4cu);
    writeU32(self + 0xa3cu, 0u);
    writeU32(self + 0xa40u, 0u);
    writeU32(self + 0xa38u, 0xffffffffu);
    writeU32(self + 0xa34u, 0xffffffffu);
    callVoid(0x0378da14u, self + 0xa28u);
    callVoid(0x0378da14u, self + 0xa18u);
    writeU32(self + 0x9f8u, 0u);
    writeU32(self + 0x9fcu, 0u);
    writeU32(self + 0x9f4u, 0xffffffffu);
    writeU32(self + 0x9f0u, 0xffffffffu);
    callVoid(0x0378da14u, self + 0x9e4u);
    writeU32(self + 0x9c4u, 0u);
    writeU32(self + 0x9c8u, 0u);
    writeU32(self + 0x9c0u, 0xffffffffu);
    writeU32(self + 0x9bcu, 0xffffffffu);
    callVoid(0x0378da14u, self + 0x9b0u);
    writeU32(self + 0x904u, 0x101a9828u);
    writeU32(self + 0x888u, 0x101c039cu);
    callVoid(0x032e3750u, self, 0u);

    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void requestActorSpawn_0215ab20(u8* self, u8* outHandle, u8* actorName, u8* paramStr) {
    (void)self;

    u8* mgr = readGuestPtr(0x1047c244u);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0xb0u>> localBuf;
    u8* objBuf = localBuf.ptr()->data() + 0x00u;
    u8* handleBuf = localBuf.ptr()->data() + 0x8cu;
    u8* cbBuf = localBuf.ptr()->data() + 0x98u;
    u8* countBuf = localBuf.ptr()->data() + 0xa8u;

    if (readU8(readPtr(paramStr)) == readGuestU8(0x10263a00u)) {
        writeU32(countBuf, 8u);
        u8* actor = callPtr(0x0378f924u, mgr, actorName, countBuf);
        if (actor != nullptr) {
            const u8* rttiSlot = getRttiSlot({0x10485cd8u, 0x10485cdcu, 0x10030c8cu});
            if (callS32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0) {
                callVoid(0x0378dce8u, outHandle, actor, 0u);
                return;
            }
        }
        return;
    }

    callVoid(0x03392b9cu, objBuf, paramStr);
    writeU32(cbBuf + 0x00u, 0x10030cacu);
    writePtr(cbBuf + 0x04u, objBuf);
    writeU16(cbBuf + 0x08u, 0u);
    writeU16(cbBuf + 0x0au, 0xffffu);
    writeU32(cbBuf + 0x0cu, 0x03392d48u);
    writeU32(countBuf, 8u);
    callVoid(0x0378fb68u, mgr, actorName, cbBuf, countBuf);

    if (callS32(0x0378da88u, handleBuf) != 0) {
        callVoid(0x0378dc60u, outHandle, handleBuf);
    }
    callVoid(0x0378da14u, handleBuf);
}

void updateMaxTimer_0251e488(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* handleSlot = callPtr(0x02b62ba8u);
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot,
                         {0x10485cd8u, 0x10485cdcu, 0x100d5d78u});

    u8* actor = callPtr(0x02d3c760u, linkBuf.ptr()->data());
    if (callS32(0x0378da58u, actor, readPtr(self)) == 0) {
        callVoid(0x037924b4u, self + 0x6cu);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    const u32 rawVal = readU32(readPtr(self + 0x38u));
    const f32 newVal = s32ToFloat(rawVal, 0x100d5da8u);
    if (readF32(self + 0x6cu) < newVal) {
        writeF32(self + 0x6cu, newVal);
        writeF32(self + 0x70u, newVal);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 notifyLockedActor_02a09960(u8* self) {
    u8* mutex = self + 0x14u;
    callVoid(0x030bb668u, mutex);
    if (callS32(0x02a0989cu, self) == 0) {
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), self + 0x514u,
                                        {0x10485cd8u, 0x10485cdcu, 0x10186990u});
    if (ok != 0u) {
        callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

} // namespace uking

BOTW_EXPORT(0x026c0b58, &uking::updateActionByState_026c0b58);
BOTW_EXPORT(0x026bd0ec, &uking::updateActionBySubState_026bd0ec);
BOTW_EXPORT(0x02717a38, &uking::calcTargetLookPos_02717a38);
BOTW_EXPORT(0x02a27c08, &uking::getHandleTargetPos_02a27c08);
BOTW_EXPORT(0x027f6480, &uking::checkTargetProp_027f6480);
BOTW_EXPORT(0x028754bc, &uking::sendActorAttachmentMsg_028754bc);
BOTW_EXPORT(0x02a2a398, &uking::checkHandleAndActorCond_02a2a398);
BOTW_EXPORT(0x0294c25c, &uking::addTargetPosParam_0294c25c);
BOTW_EXPORT(0x02005250, &uking::getActorLinkPosOrBase_02005250);
BOTW_EXPORT(0x023d9c64, &uking::updateStateAnimAndFlag_023d9c64);
BOTW_EXPORT(0x025cd2a0, &uking::updateLookAtTarget_025cd2a0);
BOTW_EXPORT(0x02a34180, &uking::getHandleTargetPos_02a34180);
BOTW_EXPORT(0x02374bf0, &uking::cleanupObjLinks_02374bf0);
BOTW_EXPORT(0x024c3ef0, &uking::getActorFromGlobalHandle_024c3ef0);
BOTW_EXPORT(0x02701a90, &uking::enterActionReset_02701a90);
BOTW_EXPORT(0x028e3d74, &uking::updateSubStateMachine_028e3d74);
BOTW_EXPORT(0x02a0dbb4, &uking::updateMountState_02a0dbb4);
BOTW_EXPORT(0x020b0888, &uking::destroyActorDerived_020b0888);
BOTW_EXPORT(0x0215ab20, &uking::requestActorSpawn_0215ab20);
BOTW_EXPORT(0x0251e488, &uking::updateMaxTimer_0251e488);
BOTW_EXPORT(0x02a09960, &uking::notifyLockedActor_02a09960);
