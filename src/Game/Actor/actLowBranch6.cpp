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
[[maybe_unused]] constexpr u32 kFixedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }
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

[[maybe_unused]] inline u8* initTripleStringAction(u8* self, u8* arg, u32 vtableAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0379468cu, self, arg);
    writeU32(self + 0x0cu, vtableAddr);
    writeSafeString(self + 0x10u, kEmptyStringAddr);
    writeSafeString(self + 0x18u, kEmptyStringAddr);
    writeSafeString(self + 0x20u, kEmptyStringAddr);
    return self;
}

[[maybe_unused]] inline s32 calcTierFromValue(f64 value) {
    const s32 iv = ppcFctiwz(value);
    const u32 shiftedRaw = static_cast<u32>(iv) - 1u;
    const s32 shiftedSigned = static_cast<s32>(shiftedRaw);
    s32 tier = (shiftedSigned >> 2) + ((shiftedSigned < 0 && (shiftedRaw & 3u) != 0u) ? 1 : 0);
    if (tier < 0) {
        tier = 0;
    } else if (tier > 2) {
        tier = 2;
    }
    return static_cast<s32>(static_cast<s8>(tier));
}

[[maybe_unused]] inline s32 calcLevelFromActor(u8* self, f64 value) {
    u8* actor = readPtr(self);
    u8* aiMgr = readPtr(actor + 0x39cu);
    if (aiMgr != nullptr) {
        u8* sub = readPtr(aiMgr + 0x78u);
        if (sub != nullptr) {
            u8* entryPtr = readPtr(sub + 0x244u);
            if (readU32(sub + 0x240u) > 0x1eu) {
                entryPtr += 0x78u;
            }
            u8* entry = readPtr(entryPtr);
            if (entry != nullptr) {
                if (readS32(entry + 0x188u) >= 0) {
                    return static_cast<s32>(static_cast<s8>(readU8(readPtr(self + 0x10u) + 3u)));
                }
                return calcTierFromValue(value);
            }
        }
    }
    const s32 paramVal = readS32(readPtr(self + 0x10u));
    if (paramVal < 0) {
        return calcTierFromValue(value);
    }
    return static_cast<s32>(static_cast<s8>(paramVal));
}

[[maybe_unused]] inline void resetHandleSlotRange(u8* slotBase) {
    writeU32(slotBase + 0x14u, 0u);
    writeU32(slotBase + 0x18u, 0u);
    writeU32(slotBase + 0x10u, 0xffffffffu);
    writeU32(slotBase + 0x0cu, 0xffffffffu);
}

[[maybe_unused]] inline void releaseTrackedHandle(u8* handleSlot, u32 tagAddr) {
    u8* handle = readPtr(handleSlot);
    u8* owner = readPtr(handle + 0x10u);
    callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
    u8* cur = readPtr(handleSlot);
    callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
    callVoid(0x03b95ad8u, readPtr(handleSlot), 0xffffffffu);
}

[[maybe_unused]] inline u32 checkTargetWithinRangeSq(u8* self, bool useDirectThreshold,
                                                     s32 marginMode) {
    botw::GuestLocal<std::array<u8, 12u>> linkBuf;
    const u8* handleSlot = readPtr(self + 0x3cu);
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot,
                                        {0x10485cd8u, 0x10485cdcu, 0x1011e90cu});
    if (ok == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    const u8* targetActor = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    const f32 targetX = readF32(targetActor + 0x0cu);
    const f32 targetZ = readF32(targetActor + 0x2cu);
    const u8* selfActor = readPtr(self);
    const f32 selfX = readF32(selfActor + 0x204u);
    const f32 selfZ = readF32(selfActor + 0x224u);

    if (useDirectThreshold) {
        const f32 dx = selfX - targetX;
        const f32 dz = selfZ - targetZ;
        const f32 distSq = dx * dx + dz * dz;
        const bool inRange =
            marginMode == 0 ? (distSq <= readF32(self + 0x54u)) : (readF32(self + 0x50u) <= distSq);
        if (inRange) {
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return 1u;
        }
    } else {
        const u8* refPos = readPtr(self + 0x38u);
        const f32 refX = readF32(refPos + 0x00u);
        const f32 refZ = readF32(refPos + 0x08u);
        const f32 dxTarget = refX - targetX;
        const f32 dzTarget = refZ - targetZ;
        const f32 dxSelf = refX - selfX;
        const f32 dzSelf = refZ - selfZ;
        f32 limitSq = dxSelf * dxSelf + dzSelf * dzSelf;
        const f32 margin = readGuestF32(0x104e18ccu);
        if (marginMode == 0) {
            limitSq = limitSq + margin + margin;
        } else {
            limitSq = limitSq - margin;
        }
        if (dxTarget * dxTarget + dzTarget * dzTarget < limitSq) {
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return 1u;
        }
    }

    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

[[maybe_unused]] inline void sendEffectPositionParam(u8* self, u8* paramB, u8* paramC) {
    botw::GuestLocal<std::array<u8, 0x130u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* keyBuf = base + 0x00u;
    u8* keyStrA = base + 0x08u;
    u8* keyStrB = base + 0x10u;
    u8* paramVal = base + 0x18u;
    u8* posVec = base + 0x1cu;
    u8* mtxBuf = base + 0x28u;
    u8* packetBuf = base + 0x58u;
    u8* packetInner = packetBuf + 0x04u;

    const u32 keyVal = callU32(0x028af9f0u, self, paramB);
    writeU32(keyBuf + 0x00u, keyVal);
    writeU32(keyBuf + 0x04u, kSafeStringVtable);
    writeU32(packetBuf + 0x00u, 0u);
    writeU32(packetBuf + 0xc8u, 0x101553e8u);
    callVoid(0x031f9818u, packetInner);
    callVoid(0x028afce4u, self, mtxBuf, keyBuf);
    callVoid(0x0379864cu, readPtr(self), posVec);
    callVoid(0x03c700b0u, mtxBuf, readF32(posVec + 0x00u), readF32(posVec + 0x04u),
             readF32(posVec + 0x08u));
    writeSafeString(keyStrA, 0x10155474u);
    callVoid(0x031f9870u, packetInner, mtxBuf, keyStrA, 0x30u, 7u);
    callVoid(0x037b55fcu, packetBuf, readPtr(self));
    writeSafeString(keyStrB, 0x1015546cu);
    writePtr(paramVal, paramB);
    callVoid(0x031f9870u, packetInner, paramVal, keyStrB, 4u, 0u);
    u8* targetActor = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x10155478u),
                              readPtr(readGuestPtr(0x10463f6cu) + 0x10u), packetBuf, 1u, 0u);
    if (targetActor != nullptr) {
        u8* selfActor = readPtr(self);
        const u8* rttiSlot = getRttiSlot({0x10487aa4u, 0x10487aa0u, 0x10155428u});
        if (selfActor != nullptr &&
            callU32(readU32(readPtr(selfActor + 0xe8u) + 0x0cu), selfActor, rttiSlot) != 0u &&
            selfActor != nullptr) {
            u8* targetSub = readPtr(targetActor + 0x3a0u);
            if (targetSub != nullptr) {
                u8* selfSub = readPtr(selfActor + 0x3a0u);
                if (selfSub != nullptr) {
                    callVoid(0x034c44a4u, targetSub, readU32(selfSub + 0xd8u));
                }
            }
            callVoid(0x03126af4u, selfActor + 0xbf0u, keyBuf, paramC);
            callVoid(0x03126e5cu, selfActor + 0xbf0u, keyBuf, targetActor);
            callVoid(0x02a1fc50u, selfActor + 0xf04u, targetActor, paramB);
        }
    }
}

[[maybe_unused]] inline s32 floorToIntForGrid(f32 val, f32 zeroVal) {
    s32 iv = ppcFctiwz(static_cast<f64>(val));
    if (static_cast<f32>(iv) != val && val < zeroVal) {
        iv -= 1;
    }
    return iv;
}

[[maybe_unused]] inline s32 floatToGridIndex(f32 scaledVal, f32 intLimit) {
    if (scaledVal >= intLimit) {
        return static_cast<s32>(
            static_cast<u32>(ppcFctiwz(static_cast<f64>(scaledVal - intLimit))) + 0x80000000u);
    }
    return ppcFctiwz(static_cast<f64>(scaledVal));
}

} // namespace

namespace uking {

u8* constructObj_02035804(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x838u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af38f4u, self, arg);
    writeU32(self + 0xe8u, 0x10006bb4u);
    writeU32(self + 0xf0u, 0x100070dcu);
    writeU32(self + 0x00u, 0x100070ccu);
    writeU32(self + 0xecu, 0x100070f4u);

    u8* sub = self + 0x7ccu;
    callVoid(0x030bb49cu, sub);
    callVoid(0x0378dca0u, sub + 0x3cu);
    writeU32(sub + 0x48u, 0xffffffffu);

    callVoid(0x0378dca0u, self + 0x818u);
    writePtr(self + 0x828u, self);
    writeU32(self + 0x824u, 0xffffffffu);
    writeU16(self + 0x82cu, 0u);
    writeU8(self + 0x834u, 0u);
    writeU32(self + 0x830u, 0u);
    return self;
}

u8* constructObj_020b0d58(u8* self, u8* arg) {
    return initTripleStringAction(self, arg, 0x10014a44u);
}

u8* constructObj_020b19e4(u8* self, u8* arg) {
    return initTripleStringAction(self, arg, 0x10014bc4u);
}

void updateGlideHeight_020a020c(u8* self) {
    if ((readU32(self + 0xb7cu) & 0x80u) == 0u) {
        return;
    }
    callVoid(0x0209fcacu, self);
    botw::GuestLocal<std::array<u8, 8u>> posBuf;
    callVoid(0x034895d0u, posBuf.ptr()->data(), readU32(self + 0x7f4u));
    const f32 curHeight = readF32(posBuf.ptr()->data() + 0x04u);

    u8* stateA = readPtr(self + 0x9dcu);
    f32 maxHeight = readF32(self + 0xa68u);
    if ((readU8(stateA + 0x129u) != 0u && readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u &&
         readU8(stateA + 0x12au) != 0u && readU8(readPtr(self + 0x9e0u) + 0x12au) != 0u) ||
        maxHeight < curHeight) {
        stateA = readPtr(self + 0x9dcu);
        writeF32(self + 0xa68u, curHeight);
        maxHeight = curHeight;
    }
    if (readU8(stateA + 0x129u) != 0u || readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u ||
        (readU32(self + 0xb78u) & 1u) != 0u || readF32(self + 0xa6cu) < curHeight) {
        maxHeight = readF32(self + 0xa68u);
        writeF32(self + 0xa6cu, curHeight);
    }
    callVoid(0x0383eb84u, self, 0x37u, 0u, maxHeight - curHeight);
}

u8* constructObj_022578e0(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x023fe8ecu, self, arg);
    writeU32(self + 0x0cu, 0x10063468u);
    writeU32(self + 0x18u, 0u);
    writeSafeString(self + 0x1cu, kEmptyStringAddr);
    writeSafeString(self + 0x24u, kEmptyStringAddr);
    writeSafeString(self + 0x2cu, kEmptyStringAddr);
    writeU32(self + 0x34u, 0u);
    return self;
}

s32 calcLevel_022a270c(u8* self, f64 value) { return calcLevelFromActor(self, value); }

s32 calcLevel_02425a48(u8* self, f64 value) { return calcLevelFromActor(self, value); }

u32 checkActorState_027145cc(u8* self) {
    u8* actor = readPtr(self);
    if (callU32(0x02c1b6c0u, actor, 0u) != 0u || callU32(0x02c1b5c4u, readPtr(self), 0u) != 0u ||
        readU8(readPtr(self) + 0x437u) != 0u) {
        return 1u;
    }
    if (readU8(readPtr(self + 0x38u)) != 0u) {
        u8* sub = readPtr(readPtr(self) + 0xf4u);
        if (sub != nullptr) {
            u8* subA = readPtr(sub + 0x68u);
            if (subA != nullptr && readU32(subA + 0x58u) != 0u) {
                return 1u;
            }
            u8* subB = readPtr(sub + 0x64u);
            if (subB != nullptr && readU32(subB + 0x08u) != 0u) {
                botw::GuestLocal<std::array<u8, 12u>> iterBuf;
                callVoid(0x034cefacu, iterBuf.ptr()->data(), subB + 0x34u, readU32(subB + 0x08u));
                if (readU32(iterBuf.ptr()->data() + 0x00u) !=
                    readU32(iterBuf.ptr()->data() + 0x08u)) {
                    return 1u;
                }
            }
        }
    }
    return 0u;
}

void updateTargetPos_029a12f8(u8* self) {
    u8* mgr = readGuestPtr(0x10463830u);
    const u32 mode = readU32(readPtr(self + 0x40u));
    if (mode == 0u) {
        copyVec3(self + 0x44u, readPtr(self + 0x68u) + 0xfe8u);
        return;
    }
    if (mode == 1u) {
        u8* sub = readPtr(self + 0x68u);
        if ((readU16(self + 0x74u) & 2u) == 0u) {
            copyVec3(self + 0x44u, sub + 0xfe8u);
        } else {
            copyVec3(self + 0x44u, sub + 0xff4u);
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 12u>> posBuf;
    if (mode < 3u) {
        if (callU32(0x029a0d64u, self, posBuf.ptr()->data()) == 0u) {
            writeU16(self + 0x74u, readU16(self + 0x74u) | 0x80u);
            copyVec3(self + 0x44u, posBuf.ptr()->data());
            return;
        }
    } else if (mode == 3u) {
        const f32 x = readF32(mgr + 0x34u);
        const f32 y = readF32(mgr + 0x38u);
        const f32 z = readF32(mgr + 0x3cu);
        const f32 sentinel = readGuestF32(0x101771d0u);
        if (x == sentinel && y == sentinel && z == sentinel) {
            copyVec3(self + 0x44u, readPtr(self + 0x68u) + 0xfe8u);
            return;
        }
        writeU32(mgr + 0x34u, readGuestU32(0x10549dd0u));
        writeU32(mgr + 0x38u, readGuestU32(0x10549dd4u));
        writeU32(mgr + 0x3cu, readGuestU32(0x10549dd8u));
        writeF32(self + 0x44u, x);
        writeF32(self + 0x48u, y);
        writeF32(self + 0x4cu, z);
        return;
    } else if (mode == 4u) {
        if (readGuestU32(0x10485d38u) == 0u) {
            writeGuestU32(0x10485d38u, 1u);
            writeGuestU32(0x10486b1cu, 0x7fc00000u);
        }
        const u32 nanBits = readGuestU32(0x10486b1cu);
        writeU16(self + 0x74u, readU16(self + 0x74u) | 0x100u);
        writeU32(posBuf.ptr()->data() + 0x00u, nanBits);
        writeU32(posBuf.ptr()->data() + 0x04u, nanBits);
        writeU32(posBuf.ptr()->data() + 0x08u, nanBits);
    }
    copyVec3(self + 0x44u, posBuf.ptr()->data());
}

void dispatchStateAction_02581c68(u8* self, u8* arg) {
    botw::GuestLocal<std::array<u8, 56u>> buf;
    u8* base = buf.ptr()->data();
    writeU32(base + 0x00u, 0u);
    callVoid(0x02581b1cu, self, base);
    const u32 flags = readU32(base + 0x00u);

    auto tryTransition = [&](u32 strOff, u32 strAddr, u32 fallbackFn) {
        writeSafeString(base + strOff, strAddr);
        if (callU32(0x037b82e8u, self, base + strOff) != 1u) {
            callVoid(fallbackFn, self, arg);
        }
    };

    if ((flags & 8u) != 0u) {
        tryTransition(0x04u, 0x100e49dcu, 0x02581c08u);
        return;
    }

    const bool clear10 = (flags & 0x10u) != 0u;
    if (clear10) {
        writeU32(base + 0x00u, flags & 0xffffffefu);
    }

    if ((flags & 1u) == 0u) {
        if ((flags & 2u) == 0u) {
            if ((flags & 4u) == 0u) {
                tryTransition(0x2cu, 0x100e49d4u, 0x02581c58u);
            } else {
                tryTransition(0x24u, 0x100e49f4u, 0x02581c48u);
            }
        } else {
            tryTransition(0x1cu, 0x100e4a10u, 0x02581c38u);
        }
    } else if (!clear10) {
        tryTransition(0x14u, 0x100e49e8u, 0x02581c28u);
    } else {
        tryTransition(0x0cu, 0x100e4a00u, 0x02581c18u);
    }
}

u8* constructObj_029ef1fc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7248u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU16(self + 0x00u, 0u);
    writeU8(self + 0x0au, 0u);
    writeU8(self + 0x04u, 0xffu);
    writeU8(self + 0x0du, 0u);
    writeU8(self + 0x09u, 0u);
    writeU16(self + 0x02u, 0xffffu);
    writeU8(self + 0x05u, 0xffu);
    writeU8(self + 0x0cu, 0u);
    writeU8(self + 0x08u, 2u);
    writeU8(self + 0x0bu, 0xffu);
    writeU16(self + 0x06u, 0u);
    writeU16(self + 0x0eu, 0u);
    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    callVoid(0x030bb49cu, self + 0x20u);
    callVoid(0x04211384u, self + 0x5cu, 0x7000u);
    callVoid(0x0420cbd8u, self + 0x5cu, 0x100u, 0x70u, 0x029f4d10u);
    writeSafeString(self + 0x705cu, kEmptyStringAddr);
    callVoid(0x029ef024u, self + 0x7064u, 0u);
    callVoid(0x029ef024u, self + 0x7100u, 0u);
    callVoid(0x029ef024u, self + 0x719cu, 1u);
    writePtr(self + 0x7238u, self + 0x7064u);
    writeU32(self + 0x7240u, 0u);
    writeU32(self + 0x723cu, 0u);
    writeU32(self + 0x7244u, 0u);
    return self;
}

void updatePlayerState_02863b90(u8* self) {
    botw::GuestLocal<std::array<u8, 12u>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    if (callU32(0x02d41c94u, linkBuf.ptr()->data()) != 0u) {
        const u8* player = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
        if (readGuestF32(0x10148f88u) < readF32(self + 0x3cu) &&
            readF32(player + 0x1cu) < readF32(self + 0x68u)) {
            writeU8(self + 0x6cu, 1u);
        }
        if (callU32(0x02d3f748u, linkBuf.ptr()->data()) == 0u) {
            if (readU8(self + 0x6du) != 0u && (callU32(0x02d3fc64u, linkBuf.ptr()->data()) != 0u ||
                                               callU32(0x02d3f130u, linkBuf.ptr()->data()) != 0u ||
                                               callU32(0x02d3ef30u, linkBuf.ptr()->data()) != 0u ||
                                               callU32(0x02af740cu, linkBuf.ptr()->data()) != 0u)) {
                writeU8(self + 0x6du, 0u);
                writeU8(self + 0x70u, 1u);
            }
        } else {
            writeU8(self + 0x6du, 1u);
        }

        if (callU32(0x02d3fb60u, linkBuf.ptr()->data()) == 0u) {
            const u32 marker = readGuestU32(0x10148f78u);
            if (readU8(self + 0x6fu) != 0u || readU8(self + 0x6eu) != 0u) {
                const u32 val = readU32(readPtr(self + 0x2cu));
                writeU8(self + 0x70u, 1u);
                writeU32(self + 0x5cu, val);
                writeU32(self + 0x64u, marker);
                writeU32(self + 0x60u, val);
            }
            writeU8(self + 0x6fu, 0u);
            writeU8(self + 0x6eu, 0u);
        } else {
            const u8 prev = readU8(self + 0x6eu);
            writeU8(self + 0x6eu, 1u);
            writeU8(self + 0x6fu, static_cast<u8>(prev ^ 1u));
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u8* constructObj_02857718(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x68u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x0cu, 0x101472d4u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    writeSafeString(self + 0x28u, kEmptyStringAddr);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x34u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x38u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x40u, readGuestU32(0x10147238u));
    writeU32(self + 0x3cu, readGuestU32(0x10549dd8u));

    u8* sub = self + 0x44u;
    writeU32(sub + 0x20u, 0x10147218u);
    callVoid(0x0378dca0u, sub);
    resetHandleSlotRange(sub);
    writeU8(sub + 0x1cu, 0u);
    writeU32(self + 0x64u, 0x101ad738u);
    return self;
}

void updateHandles_0287be14(u8* self) {
    u8* actor = readPtr(self);
    u8* handleA = readPtr(self + 0x24u);
    u32 idA = 0u;
    bool callSub = false;

    if (handleA == nullptr || (idA = readU32(self + 0x28u), readU32(handleA + 0x0cu) != idA)) {
        const u64 pair = callU64(0x0359baa8u, actor, guestPtr(0x1014c42cu), 0u);
        writeU64(self + 0x24u, pair);
        handleA = readPtr(self + 0x24u);
        if (handleA != nullptr) {
            idA = readU32(self + 0x28u);
            if (readU32(handleA + 0x0cu) == idA) {
                writeU32(handleA, readU32(handleA) & 0xfffffffdu);
                handleA = readPtr(self + 0x24u);
                if (handleA != nullptr) {
                    idA = readU32(self + 0x28u);
                    callSub = (readU32(handleA + 0x0cu) == idA);
                }
            } else {
                callSub = false;
            }
        }
    } else {
        callSub = true;
    }

    if (callSub) {
        callVoid(0x0287bd6cu, self, self + 0x24u);
    }

    u8* handleB = readPtr(self + 0x2cu);
    u32 idB = 0u;
    if (handleB == nullptr || (idB = readU32(self + 0x30u), readU32(handleB + 0x0cu) != idB)) {
        const u64 pair = callU64(0x0359baa8u, actor, guestPtr(0x1014c424u), 0u);
        writeU64(self + 0x2cu, pair);
        handleB = readPtr(self + 0x2cu);
        if (handleB == nullptr) {
            return;
        }
        idB = readU32(self + 0x30u);
    }

    if (readU32(handleB + 0x0cu) == idB) {
        copyVec3(handleB + 0x7cu, self + 0x34u);
        writeU16(handleB + 0x54u, readU16(handleB + 0x54u) | 0x100u);
        writeU16(handleB + 0x56u, readU16(handleB + 0x56u) | 0x100u);
    }
}

u8* constructObj_0298389c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x158u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writePtr(self + 0x00u, self + 0x0cu);
    writeU32(self + 0x04u, kSafeStringVtable);
    writeU32(self + 0x08u, 0x40u);
    writeU32(self + 0x04u, kFixedSafeStringVtable);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, 0x10173c58u);
    writeU8(readPtr(self + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(self + 0x04u, 0x10173c88u);

    u8* sub = self + 0x4cu;
    writeU32(sub + 0x00u, 0u);
    callVoid(0x0420cbd8u, sub + 0x04u, 0x10u, 8u, 0x02983270u);
    writeU32(sub + 0x84u, 0u);
    callVoid(0x0420cbd8u, sub + 0x88u, 0x10u, 8u, 0x02983270u);
    return self;
}

void updateEffects_02a34024(u8* self) {
    const s8 mode = static_cast<s8>(readU8(self + 0x103u));
    if (mode == 0) {
        u8* handle = readPtr(self + 0xf4u);
        if (handle == nullptr || readU32(handle + 0x0cu) != readU32(self + 0xf8u)) {
            botw::GuestLocal<std::array<u8, 8u>> strBuf;
            writeSafeString(strBuf.ptr()->data(), 0x1018878cu);
            callVoid(0x0359bd24u, strBuf.ptr()->data(), self + 0xf4u);
        }
    } else if (mode == 1 || mode == -1) {
        u8* handle = readPtr(self + 0xf4u);
        if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0xf8u)) {
            releaseTrackedHandle(self + 0xf4u, 0x10188660u);
            writeU32(self + 0xf8u, 0u);
            writeU32(self + 0xf4u, 0u);
        }
    }

    if (readU8(self + 0xfdu) != 0u) {
        if (readU8(self + 0xfeu) != 0u) {
            botw::GuestLocal<std::array<u8, 8u>> strBuf;
            writeSafeString(strBuf.ptr()->data(), 0x10188774u);
            callVoid(0x0359bd24u, strBuf.ptr()->data(), 0u);
        }
        writeU8(self + 0xfdu, 0u);
    }
}

u32 tryAction_0286726c(u8* self, s32 mode) {
    u8* info = callPtr(0x02864fd4u, self);
    if (info != nullptr && readS32(self + 0x210u) < 4) {
        if (mode == 0) {
            if (readU8(info + 0x17u) != 0u || readU8(info + 0x14u) == 0u) {
                return 0u;
            }
            if (callS32(0x028662c0u, self, 0u) > 0) {
                if (callU32(0x0286633cu, self, 0u) != 0u) {
                    callVoid(0x028665a4u, self);
                    return 1u;
                }
            } else {
                if (callU32(0x028662c0u, self, 1u) == 0u) {
                    callVoid(0x028671bcu, self);
                    return 1u;
                }
                if (callU32(0x0286633cu, self, 1u) != 0u) {
                    callVoid(0x02866628u, self);
                    return 1u;
                }
            }
        } else if (mode == 1) {
            if (callU32(0x028662c0u, self, 1u) == 0u) {
                callVoid(0x028671bcu, self);
                return 1u;
            }
            if (callU32(0x0286633cu, self, 1u) != 0u) {
                callVoid(0x02866628u, self);
                return 1u;
            }
        }
    }
    return 0u;
}

u8* constructObj_02441ec8(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writePtr(self + 0x00u, arg);
    writeU32(self + 0x08u, 0x100b612cu);
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0x100b6230u);
    for (u32 off = 0x0cu; off < 0x2cu; off += 4u) {
        writeU32(self + off, 0u);
    }
    writeU32(self + 0x2cu, 1u);

    u8* sub = self + 0x30u;
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x10u, 0x100b60f4u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0u);
    writeU8(sub + 0x14u, 0u);
    writeU32(sub + 0x10u, 0x101b21bcu);
    writeU8(self + 0x49u, 0u);
    writeU8(self + 0x48u, 0u);
    return self;
}

u8* constructObj_0281b668(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, 0u);
    const u32 actorAddr = readU32(self + 0x00u);
    writeU32(self + 0x0cu, 0x1013e1a8u);
    writeU32(self + 0x24u, 0xffffffffu);

    u8* sub = self + 0x2cu;
    writeU8(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, actorAddr + 0x3d4u);
    writeU32(sub + 0x0cu, 0x1013e050u);
    writeU32(sub + 0x04u, 0x080000d3u);
    writeU32(sub + 0x0cu, 0x1013e078u);

    u8* sub2 = sub + 0x10u;
    writeU32(sub2 + 0x00u, 0u);
    callVoid(0x0378dca0u, sub2 + 0x04u);
    writeU32(sub2 + 0x10u, 0u);
    return self;
}

u8* constructObj_02201184(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x64u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0379468cu, self, arg);
    writeU32(self + 0x0cu, 0x10051c44u);

    u8* sub = self + 0x10u;
    for (u32 off = 0x00u; off < 0x28u; off += 4u) {
        writeU32(sub + off, 0u);
    }
    writeSafeString(sub + 0x28u, kEmptyStringAddr);
    writeSafeString(sub + 0x30u, kEmptyStringAddr);
    writeU8(self + 0x48u, 0u);
    callVoid(0x0378dca0u, self + 0x4cu);

    const u32 fill = readGuestU32(0x10051ae0u);
    writeU32(self + 0x58u, fill);
    writeU32(self + 0x60u, fill);
    writeU32(self + 0x5cu, fill);
    return self;
}

u8* constructObj_02a2f67c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3c4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x1018843cu);
    callVoid(0x0378dca0u, self + 0x14u);
    callVoid(0x04211384u, self + 0x20u, 0x180u);
    callVoid(0x0420cbd8u, self + 0x20u, 0x20u, 0x0cu, 0x02a303acu);
    writeU32(self + 0x1a8u, 0u);
    writeU32(self + 0x1acu, 0u);
    writeU32(self + 0x1a4u, 0xffffffffu);
    writeU32(self + 0x1a0u, 0xffffffffu);
    callVoid(0x04211384u, self + 0x1b0u, 0x200u);
    callVoid(0x0420cbd8u, self + 0x1b0u, 0x20u, 0x10u, 0x02a30334u);
    callVoid(0x0378dca0u, self + 0x3b0u);
    writeU16(self + 0x3bcu, 0u);
    writeU32(self + 0x3c0u, 0u);
    return self;
}

u8* constructObj_0213128c(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0327f60cu, self, arg);
    const u32 actorAddr = readU32(self + 0x00u);
    writeU32(self + 0x0cu, 0x10028ce8u);
    writeU32(self + 0x18u, 0x10028e18u);

    u8* sub = self + 0x50u;
    writeU8(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, actorAddr + 0x3d4u);
    writeU32(sub + 0x0cu, 0x10028ca0u);
    writeU32(sub + 0x04u, 0x08000007u);
    writeU32(sub + 0x0cu, 0x10028cb8u);

    u8* sub2 = sub + 0x10u;
    callVoid(0x0378dca0u, sub2);
    writeU32(sub2 + 0x0cu, 0u);
    return self;
}

u8* constructObj_026c3064(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, arg);
    writeU32(self + 0x0cu, 0x10111164u);
    for (u32 off = 0x20u; off < 0x30u; off += 4u) {
        writeU32(self + off, 0u);
    }
    u8* sub = self + 0x30u;
    writeU32(sub + 0x20u, 0x101110b0u);
    callVoid(0x0378dca0u, sub);
    resetHandleSlotRange(sub);
    writeU8(sub + 0x1cu, 0u);
    writeU32(sub + 0x20u, 0x101110d0u);
    return self;
}

u8* constructObj_029dbf04(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x030ff6a0u, self, arg);
    writeU32(self + 0x10u, 0x10182ad4u);

    u8* sub = self + 0x14u;
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x0cu, 0u);
    writeSafeString(sub + 0x10u, kEmptyStringAddr);
    writeSafeString(sub + 0x18u, kEmptyStringAddr);

    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU8(self + 0x48u, 0u);
    return self;
}

u8* constructObj_02827424(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU8(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0x080000dau);
    writeU32(self + 0x0cu, 0x1013f650u);
    writeU32(self + 0x0cu, 0x1013f668u);

    u8* sub = self + 0x10u;
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x10u, 0u);
    writeU32(sub + 0x14u, 0u);
    callVoid(0x0378dca0u, sub + 0x18u);
    return self;
}

u32 collectFlags_029de600(u8* self) {
    u32 mask = 0u;
    for (u32 i = 0u; i < 12u; ++i) {
        if (readU8(readPtr(self + 0xacu + i * 4u)) != 0u) {
            mask |= (1u << i);
        }
    }
    return mask;
}

u32 sendPlayerParam_02995d34(u8* self) {
    u8* playerLink = callPtr(0x02b62ba8u);
    if (callU32(0x0378da88u, playerLink) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12u>> linkBuf;
    const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), playerLink,
                                        {0x10485cd8u, 0x10485cdcu, 0x10175f70u});
    if (ok == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x69cu>> localBuf;
    u8* keyA = localBuf.ptr()->data() + 0x00u;
    u8* keyB = localBuf.ptr()->data() + 0x08u;
    u8* keyC = localBuf.ptr()->data() + 0x10u;
    u8* packBuf = localBuf.ptr()->data() + 0x18u;

    callVoid(0x0420cbd8u, packBuf, 0x20u, 0x34u, 0x0299a4c4u);
    writeU32(packBuf + 0x680u, 0u);
    writeSafeString(keyA, 0x10176058u);
    callVoid(0x030ec75cu, packBuf, keyA, 0xffffffffu, readGuestF32(0x10176000u));

    if (callU32(0x030e63ccu, linkBuf.ptr()->data()) == 0u) {
        writeSafeString(keyC, 0x1017604cu);
        callVoid(0x030ec8d0u, packBuf, playerLink, keyC, 0xffffffffu);
    } else {
        writeSafeString(keyB, 0x1017604cu);
        callVoid(0x030ec8d0u, packBuf, readGuestPtr(0x10463f38u) + 0x40u, keyB, 0xffffffffu);
    }
    callVoid(0x037b8284u, self, guestPtr(0x10176044u), packBuf);
    callVoid(0x0420cd64u, packBuf, 0x20u, 0x34u, 0x0299a560u, 0u, 0u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

void initTimingAction_021cdeb4(u8* self) {
    const f32 startVal = readF32(readPtr(self + 0x14u));
    writeF32(self + 0x38u, startVal);
    f32 endVal = readF32(readPtr(self + 0x18u));
    writeF32(self + 0x3cu, endVal);

    const f32 period = readGuestF32(0x10045924u);
    f32 curStart = startVal;
    if (endVal < startVal) {
        endVal = startVal + period;
        curStart = readF32(self + 0x38u);
        writeF32(self + 0x3cu, endVal);
    }

    const f32 zeroVal = readGuestF32(0x10045920u);
    const bool isZero = (readF32(self + 0x38u) == zeroVal);
    writeF32(self + 0x34u, period / (endVal - curStart));
    writeS32(self + 0x44u, isZero ? 2 : 1);
    writeF32(self + 0x40u, zeroVal);

    if (readU32(readPtr(self + 0x10u)) == 0u) {
        u8* actor = readPtr(self);
        u8* model = readPtr(actor + 0x330u);
        if (model == nullptr) {
            callVoid(0x030ea2e0u, self);
            return;
        }
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffffffdfu);
        callVoid(0x03986efcu, model, 1u, 0xffffffffu);

        if (readU8(readPtr(self + 0x28u)) != 0u) {
            u8* curActor = readPtr(self);
            u8* keyObj = callPtr(0x033a4318u);
            callVoid(readU32(readPtr(keyObj + 0x04u) + 0x1cu), keyObj);
            u8* subA = callPtr(0x037a7ef0u, curActor, readU32(keyObj));
            u8* subB = callPtr(0x037966a8u, readPtr(self));
            if (subA != nullptr && subB != nullptr) {
                static constexpr std::array<u32, 5> kSeq = {{3u, 4u, 0xdu, 0u, 1u}};
                botw::GuestLocal<std::array<u8, 40u>> vals;
                for (u32 i = 0u; i < 5u; ++i) {
                    u8* slot = vals.ptr()->data() + i * 4u;
                    writeU32(slot, kSeq[i]);
                    callVoid(0x034a9f44u, subA, slot);
                }
                for (u32 i = 0u; i < 5u; ++i) {
                    u8* slot = vals.ptr()->data() + 20u + i * 4u;
                    writeU32(slot, kSeq[i]);
                    callVoid(0x0344baccu, subB, slot);
                }
                callVoid(0x02c1a484u, readPtr(self));
            }
        }

        if (readU8(readPtr(self + 0x24u)) != 0u) {
            botw::GuestLocal<std::array<u8, 4u>> flagBuf;
            writeU32(flagBuf.ptr()->data(), 1u);
            callVoid(0x03828af8u, readPtr(readPtr(self) + 0x398u), flagBuf.ptr()->data());
            u8* sub = readPtr(readPtr(self) + 0x398u);
            writeU32(sub + 0x90u, readU32(sub + 0x90u) | 4u);
        }
    }

    if (readU8(readPtr(self + 0x2cu)) != 0u) {
        callVoid(0x021cde48u, self);
    }
}

void enterHorseAction_023f01f0(u8* self) {
    u8* actor = readPtr(self);
    writeU8(self + 0xd6u, static_cast<u8>(callU32(0x02b5d8d0u, actor)));
    callVoid(0x0378da14u, self + 0x130u);
    callVoid(0x023ee508u, self);

    if (readPtr(actor + 0x3a0u) != nullptr) {
        const s32 idx = callS32(0x034c3a18u, readPtr(actor + 0x3a0u), self + 0x50u);
        if (idx >= 0) {
            writeS32(self + 0xc4u, idx);
        }
    }

    const u8* rttiSlot = getRttiSlot({0x10485ce0u, 0x10485ce4u, 0x100a80a0u});
    if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u &&
        actor != nullptr && readPtr(actor + 0x550u) != nullptr) {
        callVoid(0x02b0b674u, readPtr(actor + 0x550u));
    }

    callVoid(0x023ee554u, self, self + 0x58u);
    u8* model = callPtr(0x037966a8u, actor);
    if (model != nullptr) {
        callVoid(0x02b6157cu, self + 0x13cu, model);
        writeU8(self + 0x140u, 0xeu);
        callVoid(0x02b61700u, self + 0x13cu, model);
        callVoid(0x0344c45cu, model);
        callVoid(0x0344e9e0u, model, 0u);
        callVoid(0x0344f0b8u, model, 0u);
        writeU32(model + 0xe8u, readU32(model + 0xe8u) & 0xfffffff7u);
        if (readU8(self + 0xd6u) == 0u) {
            static constexpr std::array<u32, 3> kVals = {{3u, 0u, 1u}};
            botw::GuestLocal<std::array<u8, 12u>> valBuf;
            for (u32 i = 0u; i < 3u; ++i) {
                u8* slot = valBuf.ptr()->data() + i * 4u;
                writeU32(slot, kVals[i]);
                callVoid(0x0344ba94u, model, slot);
            }
        }
    }

    writeU8(self + 0xd5u, 0u);
    writeU8(self + 0xd4u, 1u);

    botw::GuestLocal<std::array<u8, 8u>> strBuf;
    writeSafeString(strBuf.ptr()->data(), 0x100a80fcu);
    callVoid(0x0339bd38u, actor, strBuf.ptr()->data());
    writeSafeString(strBuf.ptr()->data(), 0x100a8104u);
    callVoid(0x0339bd38u, actor, strBuf.ptr()->data());

    writeU32(self + 0x108u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x10cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x110u, readGuestU32(0x10549dd8u));
    const u32 c0 = readGuestU32(0x100a80f8u);
    writeU32(self + 0xa4u, c0);
    writeU32(self + 0xa8u, c0);
    writeU32(self + 0xacu, readGuestU32(0x100a80b4u));
    writeU32(self + 0xc0u, 0u);

    callVoid(0x023efa54u, self);
    callVoid(0x02b7f998u, self + 0xd8u, actor);
    callVoid(0x02c1a924u, actor);
    callVoid(0x023f00e8u, self, 0u, 0u);
}

void resolveSpawnActor_0285b464(u8* self, u8* outHandle, u8* name, u8* keyPtr) {
    u8* mgr = readGuestPtr(0x1047c244u);
    if (mgr == nullptr) {
        writeS32(self + 0x140u, readS32(self + 0x140u) + 1);
        return;
    }

    if (readU8(readPtr(keyPtr)) == readGuestU8(kEmptyStringAddr)) {
        botw::GuestLocal<std::array<u8, 16u>> tagBuf;
        u8* base = tagBuf.ptr()->data();
        writeU32(base + 0x00u, 8u);
        u8* found = callPtr(0x0378f924u, mgr, name, base + 0x00u);
        if (found != nullptr) {
            const u8* rttiSlot = getRttiSlot({0x10485cd8u, 0x10485cdcu, 0x10147b8cu});
            if (callU32(readU32(readPtr(found + 0xe8u) + 0x0cu), found, rttiSlot) != 0u &&
                found != nullptr) {
                callVoid(0x0378dce8u, outHandle, found, 0u);
                return;
            }
            writeS32(self + 0x140u, readS32(self + 0x140u) + 1);
            return;
        }
        const s32 count = readS32(self + 0x140u) + 1;
        writeS32(self + 0x140u, count);
        if (count > 15) {
            static constexpr std::array<u32, 3> kFallbackTags = {{0xcu, 0x48u, 9u}};
            for (u32 i = 0u; i < 3u; ++i) {
                u8* slot = base + 4u + i * 4u;
                writeU32(slot, kFallbackTags[i]);
                callVoid(0x0378f924u, mgr, name, slot);
            }
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 0xb0u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* optVal = base + 0x00u;
    u8* reqDesc = base + 0x04u;
    u8* strObj = base + 0x14u;
    u8* handleBuf = strObj + 0x8cu;

    callVoid(0x03392b9cu, strObj, keyPtr);
    writeU32(optVal, 8u);
    writeU32(reqDesc + 0x00u, 0x10147bacu);
    writePtr(reqDesc + 0x04u, strObj);
    writeU32(reqDesc + 0x08u, 0xffffu);
    writeU32(reqDesc + 0x0cu, 0x03392d48u);
    callVoid(0x0378fb68u, mgr, name, reqDesc, optVal);

    if (callU32(0x0378da88u, handleBuf) == 0u) {
        writeS32(self + 0x140u, readS32(self + 0x140u) + 1);
    } else {
        callVoid(0x0378dc60u, outHandle, handleBuf);
    }
    callVoid(0x0378da14u, handleBuf);
}

u32 checkTargetNearRef_02729f40(u8* self, s32 marginMode) {
    return checkTargetWithinRangeSq(self, false, marginMode);
}

void notifyActorFlag_02a3ca74(u8* self, u8* actor) {
    if (((readU32(actor + 0x364u) >> 6u) & 1u) == 0u) {
        if (readU8(self + 0x22u) == 0u && callU32(0x03395e80u, actor, 0u) != 0u) {
            botw::GuestLocal<std::array<u8, 4u>> codeBuf;
            writeU32(codeBuf.ptr()->data(), 0x03000003u);
            callVoid(0x03626870u, self + 0x2fc8u, readU32(actor + 0x3d8u), codeBuf.ptr()->data(),
                     0u, 1u);
        }
        return;
    }

    if (readU8(self + 0x22u) != 0u) {
        botw::GuestLocal<std::array<u8, 16u>> localBuf;
        u8* linkBuf = localBuf.ptr()->data() + 0x00u;
        u8* codeBuf = localBuf.ptr()->data() + 0x0cu;
        resolveActorBaseLink(linkBuf, self + 0x3cu, {0x10485cd8u, 0x10485cdcu, 0x10188e78u});
        writeU32(codeBuf, 0x03000004u);
        const u32 targetId = callU32(0x030e0414u, linkBuf);
        callVoid(0x03626870u, self + 0x2fc8u, targetId, codeBuf, 0u, 1u);
        callVoid(0x031f9d70u, linkBuf, 2u);
    }
}

void sendTargetPos_0260f910(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6b0u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* keyStr = base + 0x00u;
    u8* linkBuf = base + 0x08u;
    u8* vecBuf = base + 0x14u;
    u8* packBuf = base + 0x20u;

    writeSafeString(keyStr, 0x100f6978u);
    if (callU32(0x037b82e8u, self, keyStr) != 0u) {
        return;
    }

    const u32 ok =
        resolveActorBaseLink(linkBuf, self + 0xccu, {0x10485cd8u, 0x10485cdcu, 0x100f67b0u});
    if (ok != 0u) {
        callVoid(0x0420cbd8u, packBuf, 0x20u, 0x34u, 0x02612c50u);
        writeU32(packBuf + 0x680u, 0u);
        const u8* target = callPtr(0x030e3a9cu, linkBuf);
        writeU32(vecBuf + 0x00u, readU32(target + 0x0cu));
        writeU32(vecBuf + 0x04u, readU32(target + 0x1cu));
        writeU32(vecBuf + 0x08u, readU32(target + 0x2cu));
        writeSafeString(keyStr, 0x100f696cu);
        callVoid(0x030ec7dcu, packBuf, vecBuf, keyStr, 0xffffffffu);
        writeSafeString(keyStr, 0x100f6960u);
        callVoid(0x030ec8d0u, packBuf, self + 0xccu, keyStr, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x100f6978u), packBuf);
        callVoid(0x0420cd64u, packBuf, 0x20u, 0x34u, 0x02612cecu, 0u, 0u);
    }
    callVoid(0x031f9d70u, linkBuf, 2u);
}

bool isActorCloseToTarget_02949994(u8* self, u8* handleSlot) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return false;
    }
    if (callU32(0x02b74dacu, actor, handleSlot) != 0u) {
        return true;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* linkBuf = base + 0x00u;
    u8* targetPos = base + 0x0cu;
    u8* actorPos = base + 0x18u;

    resolveActorBaseLink(linkBuf, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1016cac8u});
    const u8* target = callPtr(0x030e3a9cu, linkBuf);
    writeU32(targetPos + 0x00u, readU32(target + 0x0cu));
    writeU32(targetPos + 0x04u, readU32(target + 0x1cu));
    writeU32(targetPos + 0x08u, readU32(target + 0x2cu));

    writeU32(actorPos + 0x00u, readU32(actor + 0x204u));
    writeU32(actorPos + 0x04u, readU32(actor + 0x214u));
    writeU32(actorPos + 0x08u, readU32(actor + 0x224u));

    const f32 dist = callF32(0x03c6fcc8u, targetPos, actorPos);
    const f32 limit = readGuestF32(0x1016cc94u);
    callVoid(0x031f9d70u, linkBuf, 2u);
    return dist < limit;
}

void sendTargetValidMsg_02729af0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a0u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* keyStr = base + 0x00u;
    u8* linkBuf = base + 0x08u;
    u8* packBuf = base + 0x14u;

    callVoid(0x0420cbd8u, packBuf, 0x20u, 0x34u, 0x0272acf0u);
    writeU32(packBuf + 0x680u, 0u);
    writeSafeString(keyStr, 0x1011e92cu);
    callVoid(0x030ec7dcu, packBuf, readPtr(self + 0x38u), keyStr, 0xffffffffu);

    const u32 ok = resolveActorBaseLink(linkBuf, readPtr(self + 0x3cu),
                                        {0x10485cd8u, 0x10485cdcu, 0x1011e90cu});
    if (ok != 0u) {
        const u32 msgAddr = callU32(0x030e63ccu, linkBuf) != 0u ? 0x1011e938u : 0x1011e924u;
        callVoid(0x037b8284u, self, guestPtr(msgAddr), packBuf);
    }
    callVoid(0x031f9d70u, linkBuf, 2u);
    callVoid(0x0420cd64u, packBuf, 0x20u, 0x34u, 0x0272ad8cu, 0u, 0u);
}

void sendRelativeTargetPos_02844eb0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6a8u>> localBuf;
    u8* base = localBuf.ptr()->data();
    u8* keyStr = base + 0x00u;
    u8* linkBuf = base + 0x08u;
    u8* relPos = base + 0x14u;
    u8* packBuf = base + 0x20u;

    callVoid(0x0420cbd8u, packBuf, 0x20u, 0x34u, 0x028459c4u);
    writeU32(packBuf + 0x680u, 0u);
    writeSafeString(keyStr, 0x10144020u);
    callVoid(0x030ec8d0u, packBuf, readPtr(self + 0x24u), keyStr, 0xffffffffu);

    resolveActorBaseLink(linkBuf, readPtr(self + 0x24u), {0x10485cd8u, 0x10485cdcu, 0x10143f70u});

    u8* globalMgr = readGuestPtr(0x1046d6d8u);
    u8* camData = globalMgr != nullptr ? readPtr(globalMgr + 0x14u) : nullptr;
    u8* camOffset = camData != nullptr ? (camData + 0x35cu) : guestPtr(0x35cu);
    u8* target = callPtr(0x030e3a9cu, linkBuf);
    callVoid(0x03c6fdb4u, target, camOffset, relPos);

    writeSafeString(keyStr, 0x1014402cu);
    callVoid(0x030ec7dcu, packBuf, relPos, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10144018u), packBuf);
    callVoid(0x031f9d70u, linkBuf, 2u);
    callVoid(0x0420cd64u, packBuf, 0x20u, 0x34u, 0x02845a60u, 0u, 0u);
}

u32 checkTargetCloseXZ_02729d68(u8* self) { return checkTargetWithinRangeSq(self, true, 0); }

u32 checkTargetFarXZ_0272a1d0(u8* self) { return checkTargetWithinRangeSq(self, true, 1); }

void sendEffectPosA_028afd94(u8* self, u8* paramB, u8* paramC) {
    sendEffectPositionParam(self, paramB, paramC);
}

void getTargetOrDefaultPos_025b8c28(u8* outPos, u8* self) {
    botw::GuestLocal<std::array<u8, 0x20u>> localBuf;
    u8* linkBuf = localBuf.ptr()->data() + 0x00u;
    u8* tmpPos = localBuf.ptr()->data() + 0x0cu;

    callVoid(0x03c6fdb4u, readPtr(self) + 0x1f8u, guestPtr(0x10549df4u), tmpPos);
    const u32 ok = resolveActorBaseLink(linkBuf, readPtr(self + 0x2cu),
                                        {0x10485cd8u, 0x10485cdcu, 0x100ec6e8u});
    if (ok != 0u) {
        copyVec3(tmpPos, callPtr(0x030e3b74u, linkBuf));
    }
    callVoid(0x031f9d70u, linkBuf, 2u);
    copyVec3(outPos, tmpPos);
}

} // namespace uking

BOTW_EXPORT(0x02035804, &uking::constructObj_02035804);
BOTW_EXPORT(0x020b0d58, &uking::constructObj_020b0d58);
BOTW_EXPORT(0x020b19e4, &uking::constructObj_020b19e4);
BOTW_EXPORT(0x020a020c, &uking::updateGlideHeight_020a020c);
BOTW_EXPORT(0x022578e0, &uking::constructObj_022578e0);
BOTW_EXPORT(0x022a270c, &uking::calcLevel_022a270c);
BOTW_EXPORT(0x02425a48, &uking::calcLevel_02425a48);
BOTW_EXPORT(0x027145cc, &uking::checkActorState_027145cc);
BOTW_EXPORT(0x029a12f8, &uking::updateTargetPos_029a12f8);
BOTW_EXPORT(0x02581c68, &uking::dispatchStateAction_02581c68);
BOTW_EXPORT(0x029ef1fc, &uking::constructObj_029ef1fc);
BOTW_EXPORT(0x02863b90, &uking::updatePlayerState_02863b90);
BOTW_EXPORT(0x02857718, &uking::constructObj_02857718);
BOTW_EXPORT(0x0287be14, &uking::updateHandles_0287be14);
BOTW_EXPORT(0x0298389c, &uking::constructObj_0298389c);
BOTW_EXPORT(0x02a34024, &uking::updateEffects_02a34024);
BOTW_EXPORT(0x0286726c, &uking::tryAction_0286726c);
BOTW_EXPORT(0x02441ec8, &uking::constructObj_02441ec8);
BOTW_EXPORT(0x0281b668, &uking::constructObj_0281b668);
BOTW_EXPORT(0x02201184, &uking::constructObj_02201184);
BOTW_EXPORT(0x02a2f67c, &uking::constructObj_02a2f67c);
BOTW_EXPORT(0x0213128c, &uking::constructObj_0213128c);
BOTW_EXPORT(0x026c3064, &uking::constructObj_026c3064);
BOTW_EXPORT(0x029dbf04, &uking::constructObj_029dbf04);
BOTW_EXPORT(0x02827424, &uking::constructObj_02827424);
BOTW_EXPORT(0x029de600, &uking::collectFlags_029de600);
BOTW_EXPORT(0x02995d34, &uking::sendPlayerParam_02995d34);
BOTW_EXPORT(0x021cdeb4, &uking::initTimingAction_021cdeb4);
BOTW_EXPORT(0x023f01f0, &uking::enterHorseAction_023f01f0);
BOTW_EXPORT(0x0285b464, &uking::resolveSpawnActor_0285b464);
BOTW_EXPORT(0x02729f40, &uking::checkTargetNearRef_02729f40);
BOTW_EXPORT(0x02a3ca74, &uking::notifyActorFlag_02a3ca74);
BOTW_EXPORT(0x0260f910, &uking::sendTargetPos_0260f910);
BOTW_EXPORT(0x02949994, &uking::isActorCloseToTarget_02949994);
BOTW_EXPORT(0x02729af0, &uking::sendTargetValidMsg_02729af0);
BOTW_EXPORT(0x02844eb0, &uking::sendRelativeTargetPos_02844eb0);
BOTW_EXPORT(0x02729d68, &uking::checkTargetCloseXZ_02729d68);
BOTW_EXPORT(0x0272a1d0, &uking::checkTargetFarXZ_0272a1d0);
BOTW_EXPORT(0x028afd94, &uking::sendEffectPosA_028afd94);
BOTW_EXPORT(0x025b8c28, &uking::getTargetOrDefaultPos_025b8c28);
