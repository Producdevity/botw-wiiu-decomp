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
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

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

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<be<s32>*>(ptr) = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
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

[[maybe_unused]] inline f32 ppcU24ToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal & 0x00ffffffu);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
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

[[maybe_unused]] inline void logSubNodeAndReset(u8* self, u32 nodeOffset, u32 tagOffset,
                                                u32 fmtAddr, u32 resetVal) {
    u8* node = readPtr(self + nodeOffset);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(self + tagOffset)) {
        u8* stream = readPtr(node + 0x10u);
        callVoid(0x03b9f470u, stream, guestPtr(fmtAddr), readU32(readPtr(node + 0x14u)));
        u8* curNode = readPtr(self + nodeOffset);
        callVoid(0x03ba12a8u, stream, curNode, guestPtr(fmtAddr),
                 readU32(readPtr(curNode + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + nodeOffset), resetVal);
    }
}

[[maybe_unused]] inline void loadTypedParam(u8* self, u32 fieldOffset, u32 keyAddr,
                                            u32 loaderAddr) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), keyAddr);
    callVoid(loaderAddr, self, self + fieldOffset, strBuf.ptr()->data());
}

} // namespace

namespace uking {

void updateProgress02052bec(u8* self, u8* owner, u32 stepCount) {
    writeU32(self + 0x08u, stepCount);
    const u32 total = callU32(0x02041b24u, owner);
    if (total == 0u) {
        writeU32(self + 0x70u, readGuestU32(0x10009208u));
    } else {
        const f32 num = ppcS32BiasToF32(stepCount, 0x10009210u);
        const f32 den = ppcS32BiasToF32(total, 0x10009210u);
        writeF32(self + 0x70u, (num * readGuestF32(0x10462d1cu)) / den);
    }
}

void setStateFlags0209c2a0(u8* self, u32 mode) {
    const u32 flags = readU32(self + 0xb7cu);
    const u32 prevState = readU32(self + 0xb78u);
    if ((flags & 0x300u) != 0u) {
        return;
    }
    if (mode == 0u) {
        writeU32(self + 0xb7cu, (flags & 0xfffffeffu) | 1u);
        writeU32(self + 0xb78u, prevState);
        return;
    }
    if (((mode ^ 1u) & 0xffu) == 0u) {
        writeU32(self + 0xb7cu, (flags | 0x100u) & 0xfffffffeu);
    } else {
        writeU32(self + 0xb7cu, flags | 0x101u);
    }
    writeU32(self + 0xb78u, prevState);
    u8* sub = readPtr(self + 0x450u);
    if (sub == nullptr) {
        return;
    }
    *(sub + 0x62u) = static_cast<u8>(*(sub + 0x62u) | 3u);
}

void buildShapeParams020ad024(u8* self, u8* outParams) {
    writeU32(outParams + 0x18u, readGuestU32(0x1001349cu));
    writeU32(outParams + 0x1cu, readGuestU32(0x100134a4u));
    writeU32(outParams + 0x20u, 0u);
    const f32 valA = callF32(0x03488c2cu, readPtr(self + 0x7f4u));
    writeF32(outParams + 0x28u, valA + readGuestF32(0x1001344cu));
    const f32 valB = callF32(0x03488c2cu, readPtr(self + 0x7f4u));
    writeU32(outParams + 0x50u, 1u);
    writeU32(outParams + 0x30u, readGuestU32(0x10013568u));
    writeU32(outParams + 0x2cu, readGuestU32(0x100134a8u));
    writeF32(outParams + 0x24u, valB);
    writeU32(outParams + 0x34u, readGuestU32(0x100134c8u));
}

void rollChanceAction0261e7b4(u8* self) {
    if (*(self + 0x34u) != 0u) {
        callVoid(0x0261e56cu, self, 1u);
        return;
    }
    *(self + 0x34u) = 1u;
    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const s32 roll = static_cast<s32>((static_cast<u64>(rng) * 100ull) >> 32u);
    const s32 threshold = callS32(0x0261e54cu, self);
    if (roll > threshold) {
        callVoid(0x0261e56cu, self, 0u);
        return;
    }
    callVoid(0x0261e6ccu, self);
}

void updateSkeletonBonePair02732c60(u8* self) {
    u8* actor = readPtr(self);
    u8* subA = readPtr(actor + 0x398u);
    u8* subB = (subA != nullptr) ? readPtr(subA + 0x44u) : nullptr;
    if (subB == nullptr) {
        *(self + 0x1bau) = 0u;
        return;
    }
    callVoid(0x03b91130u, subB, guestPtr(0x101203d0u));
    const u64 pairVal = callU64(0x03b91130u, subB, guestPtr(0x101203d8u));
    writeU32(self + 0x1bcu, static_cast<u32>(pairVal >> 32u));
    writeU32(self + 0x1c0u, static_cast<u32>(pairVal & 0xffffffffu));
}

u32 checkActorForwardPlane0277f05c(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x18u>> vecBuf;
    u8* fwd = vecBuf.ptr()->data();
    u8* pos = fwd + 0x0cu;

    writeU32(fwd + 0x00u, readU32(actor + 0x200u));
    writeU32(fwd + 0x04u, readU32(actor + 0x210u));
    writeU32(fwd + 0x08u, readU32(actor + 0x220u));
    writeU32(pos + 0x00u, readU32(actor + 0x204u));
    writeU32(pos + 0x04u, readU32(actor + 0x214u));
    writeU32(pos + 0x08u, readU32(actor + 0x224u));

    const u32 res = callU32(0x02b66774u, static_cast<f64>(readF32(readPtr(self + 0x28u))),
                            self + 0x30u, pos, fwd);
    return (res ^ 1u) & 0xffu;
}

f32 selectConditionalParam0285ad7c(const u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> localBuf;
    u8* flag = localBuf.ptr()->data();
    u8* str = flag + 0x04u;
    *flag = 0u;

    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr != nullptr) {
        writeSafeString(str, 0x101479d4u);
        callVoid(0x0320fa14u, readPtr(readPtr(mgr + 0x710u)), flag, str,
                 static_cast<u32>(*(mgr + 0x714u)), 1u);
        if (*flag != 0u) {
            return readF32(readPtr(self + 0x20u));
        }
    }
    return readF32(readPtr(self + 0x3cu));
}

void resetSubNodeLog0296d228(u8* self) {
    callVoid(0x0296d1a8u, self, self + 0x28u);
    logSubNodeAndReset(self, 0x28u, 0x2cu, 0x1017073cu, 0xffffffffu);
}

u8* getLockedSubEntry02a0f604(u8* self, u32 key) {
    u8* lock = self + 0x1cu;
    callVoid(0x030bb668u, lock);
    if (callU32(0x0378da88u, self + 0x284u) == 0u || readPtr(self + 0x290u) == nullptr) {
        callVoid(0x030bb69cu, lock);
        return nullptr;
    }
    u8* entry = callPtr(0x02a0855cu, readPtr(self + 0x290u), key);
    callVoid(0x030bb69cu, lock);
    return entry;
}

s32 computeScaledTicks02ae10f8(const u8* self) {
    u8* target = readPtr(self + 0x04u);
    if (callU32(0x02af8fd8u, self) == 0u) {
        return 0;
    }
    const u32 raw = callU32(0x03394534u, target, readU32(self + 0x1cu));
    return ppcFloatToS32(ppcS32BiasToF32(raw, 0x101a8640u) * readF32(self + 0x90u));
}

void resetActorLogA020033d8(u8* self) {
    callVoid(0x02af6428u, self);
    logSubNodeAndReset(self, 0x864u, 0x868u, 0x10001238u, 0u);
}

void resetActorLogB02003478(u8* self) {
    callVoid(0x0379bda8u, self);
    logSubNodeAndReset(self, 0x864u, 0x868u, 0x10001238u, 0u);
}

void destroyActorController02035968(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x100070ccu);
        writeU32(self + 0xecu, 0x100070f4u);
        writeU32(self + 0xf0u, 0x100070dcu);
        callVoid(0x0378da14u, self + 0x818u);
        callVoid(0x0378da14u, self + 0x808u);
        callVoid(0x030bb614u, self + 0x7ccu, 2u);
        callVoid(0x02af3f8cu, self, 0u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u8* constructSensorBox0203f958(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
    }
    if (self != nullptr) {
        callVoid(0x0203bf88u, self);
        writeU32(self + 0x0cu, 0u);
        writeU32(self + 0x00u, 0x10007f38u);
        copyVec3(self + 0x10u, guestPtr(0x10549dd0u));
        copyVec3(self + 0x1cu, guestPtr(0x10549dd0u));
        *(self + 0x28u) = 0u;
        writeU32(self + 0x2cu, readGuestU32(0x10007f24u));
    }
    return self;
}

f32 wrapCycleF32_0204ee68(f32 val) {
    const f32 scaled = val * readGuestF32(0x100085ccu);
    s32 truncIdx = ppcFloatToS32(scaled);
    const f32 truncF = ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x100085d0u);
    const f32 zero = readGuestF32(0x100085c0u);
    if (truncF != scaled && scaled < zero) {
        truncIdx -= 1;
    }
    const f32 period = readGuestF32(0x100085d8u);
    const f32 floorF = ppcS32BiasToF32(static_cast<u32>(truncIdx), 0x100085d0u);
    const f32 wrapped = -std::fmaf(period, floorF, -val);
    const f32 diff = wrapped - period;
    return (diff >= 0.0f) ? zero : wrapped;
}

f32 calcActorFacingDot0209a444(const u8* self) {
    if (*(self + 0x129u) == 0u) {
        return readGuestF32(0x10012ad8u);
    }
    botw::GuestLocal<std::array<u8, 0x28u>> localBuf;
    u8* dir = localBuf.ptr()->data();
    u8* target = dir + 0x0cu;
    u8* tmpOut = dir + 0x18u;

    callVoid(0x03488b40u, dir, readPtr(self));
    writeU32(target + 0x00u, readU32(self + 0x18u));
    writeU32(target + 0x04u, readU32(self + 0x28u));
    writeU32(target + 0x08u, readU32(self + 0x38u));
    return -callF32(0x0247b984u, tmpOut, dir, target);
}

u8* constructStateObj024993a8(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x55cu);
    }
    if (self != nullptr) {
        callVoid(0x03322208u, self, param);
        writeU32(self + 0x000u, 0x100c3de4u);
        writeU32(self + 0x0e8u, 0x100c393cu);
        writeU32(self + 0x0ecu, 0x100c3e0cu);
        writeU32(self + 0x0f0u, 0x100c3df4u);
        writeU32(self + 0x10cu, 3u);
        writeU32(self + 0x550u, 0u);
        writeU32(self + 0x558u, 0u);
        writeU32(self + 0x554u, 0u);
    }
    return self;
}

void syncSubActorPos024b2bf8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x1cu>> localBuf;
    u8* link = localBuf.ptr()->data();
    u8* pos = link + 0x0cu;
    *(link + 0x00u) = 0u;
    writeU32(link + 0x04u, 0u);
    callVoid(0x031f9dc0u, link, self);
    *(link + 0x08u) = 0u;

    u8* sub = readPtr(self + 0x4fcu);
    if (sub == nullptr || callU32(0x0339aa80u, sub) == 0u) {
        u8* srcPos = callPtr(0x030e3c50u, link);
        copyVec3(pos, srcPos);
        callVoid(0x031ac034u, pos, 1u);
    }
    callVoid(0x031f9d70u, link, 2u);
}

u32 checkTargetInRange0284f240(u8* self) {
    if (callU32(0x02851c14u, self) == 0u) {
        u8* actor = readPtr(self);
        botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
        u8* pos = posBuf.ptr()->data();
        writeU32(pos + 0x00u, readU32(actor + 0x204u));
        writeU32(pos + 0x04u, readU32(actor + 0x214u));
        writeU32(pos + 0x08u, readU32(actor + 0x224u));
        callVoid(0x02850bacu, self);
        if (callU32(0x02b67f54u, actor, pos, readU32(self + 0x2cu), 0u, 0xffffffffu) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

void finishTimerPhase02ae2ac0(u8* self) {
    const u32 raw = callU32(0x02ae2048u, self);
    writeF32(self + 0x2cu, ppcS32BiasToF32(raw, 0x101a8640u));
    if (callU32(0x02ae2a90u, self) != 0u) {
        botw::GuestLocal<std::array<u8, 0x14u>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, 9u);
        writeU32(msg + 0x04u, 0u);
        writeU32(msg + 0x08u, 0u);
        writeU32(msg + 0x0cu, 2u);
        writeU32(msg + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, self, msg);
    }
    writeU16(self, static_cast<u16>(readU16(self) | 0x200u));
}

void applyActorOffset0200fc80(u8* self, u32 param) {
    u8* sub = callPtr(0x037966a8u, self);
    if (sub != nullptr) {
        botw::GuestLocal<std::array<u8, 0x40u>> localBuf;
        u8* vec = localBuf.ptr()->data();
        u8* mtx = vec + 0x0cu;
        callVoid(0x0200fa5cu, mtx, param);
        callVoid(0x02b1e2e8u, self + 0xe8cu, mtx);
        writeU32(vec + 0x00u, readU32(mtx + 0x0cu));
        writeU32(vec + 0x04u, readU32(mtx + 0x1cu));
        writeU32(vec + 0x08u, readU32(mtx + 0x2cu));
        callVoid(0x0344b168u, sub, vec);
    }
}

void calcYawDirection02065b18(u8* outVec, u32 argA, u32 argB) {
    const u32 idx = callU32(0x02065b08u, argA, argB);
    const u32 off = (idx >> 20u) & 0xff0u;
    const f32 sinSlope = readGuestF32(0x1026136cu + off);
    const f32 cosSlope = readGuestF32(0x10261374u + off);
    const f32 frac = ppcU24ToF32(idx & 0xffffffu, 0x1000a4a8u) * readGuestF32(0x1000a4b0u);
    const f32 cosBase = readGuestF32(0x10261370u + off);
    const f32 sinBase = readGuestF32(0x10261368u + off);

    writeF32(outVec + 0x04u, readGuestF32(0x1000a4b4u));
    writeF32(outVec + 0x08u, std::fmaf(sinSlope, frac, sinBase));
    writeF32(outVec + 0x00u, -std::fmaf(cosSlope, frac, cosBase));
}

void enterTimedState020f51fc(u8* self) {
    const u32 zeroBits = readGuestU32(0x1001f3d0u);
    u8* actor = readPtr(self);
    writeU32(self + 0x2cu, zeroBits);
    writeU32(self + 0x30u, zeroBits);
    writeU32(self + 0x34u, zeroBits);
    callVoid(0x02b816e8u, self + 0x38u, actor);

    f32 dist = callF32(0x03c6fcf0u, actor + 0x268u);
    const f32 maxDist = readF32(readPtr(self + 0x18u));
    if (maxDist < dist) {
        dist = maxDist;
    }
    writeF32(self + 0x5cu, dist);
    *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);

    const u32 valD8 = readGuestU32(0x1001f3d8u);
    writeU32(self + 0x60u, valD8);
    writeU32(self + 0x64u, valD8);
    writeU32(self + 0x68u, readGuestU32(0x1001f3d4u));
}

void loadParamsA0215f6e8(u8* self) {
    callVoid(0x02176d44u, self);
    loadTypedParam(self, 0x80u, 0x1003182cu, 0x030ea03cu);
    loadTypedParam(self, 0x84u, 0x10031818u, 0x030ea0ccu);
    loadTypedParam(self, 0x88u, 0x10031838u, 0x030ea1acu);
}

void loadParamsB02177d3c(u8* self) {
    callVoid(0x02176d44u, self);
    loadTypedParam(self, 0x80u, 0x10036488u, 0x030e9ff4u);
    loadTypedParam(self, 0x84u, 0x10036494u, 0x030ea03cu);
    loadTypedParam(self, 0x88u, 0x100364a0u, 0x030ea23cu);
}

void loadFloatParams02412c54(u8* self) {
    callVoid(0x0245cc9cu, self);
    loadTypedParam(self, 0x34u, 0x100ad96cu, 0x030e9be0u);
    loadTypedParam(self, 0x38u, 0x100ad97cu, 0x030e9be0u);
    loadTypedParam(self, 0x3cu, 0x100ad988u, 0x030e9be0u);
}

void startRandomTimer0244694c(u8* self) {
    callVoid(0x023fe95cu, self);
    const u32 span = readU32(readPtr(self + 0x1cu));
    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const s32 baseVal = readS32(readPtr(self + 0x18u));
    const u32 randOff = static_cast<u32>((static_cast<u64>(rng) * static_cast<u64>(span)) >> 32u);
    const f32 timeVal = ppcS32BiasToF32(static_cast<u32>(baseVal) + randOff, 0x100b7090u);
    *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
    writeF32(self + 0x20u, timeVal);
    writeF32(self + 0x24u, timeVal);
    writeU32(self + 0x28u, readGuestU32(0x100b7074u));
}

u8* constructSubController0296c9d0(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
    }
    if (self != nullptr) {
        callVoid(0x037b7cf0u, self, param);
        writeU32(self + 0x20u, 0u);
        writeU32(self + 0x0cu, 0x101707bcu);
        writeU32(self + 0x34u, 0u);
        writeU32(self + 0x30u, 0u);
        writeU32(self + 0x2cu, 0u);
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x24u, 0u);
        copyVec3(self + 0x38u, guestPtr(0x10549dd0u));
    }
    return self;
}

u32 initEventChannels029cf318(u8* self) {
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* ids = localBuf.ptr()->data();
    writeU32(ids + 0x00u, 0x0fu);
    u8* mgr = callPtr(0x034cc2f8u, nullptr, ids + 0x00u);
    writePtr(self + 0x14u, mgr);
    if (mgr == nullptr) {
        return 0u;
    }
    writeU32(ids + 0x04u, 8u);
    callVoid(0x034c9b4cu, mgr, ids + 0x04u);
    writeU32(ids + 0x08u, 9u);
    callVoid(0x034c9b4cu, readPtr(self + 0x14u), ids + 0x08u);
    writeU32(ids + 0x0cu, 6u);
    callVoid(0x034c9b4cu, readPtr(self + 0x14u), ids + 0x0cu);
    return 1u;
}

void destroySubContainer02a14fd0(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x101874a0u);
        callVoid(0x036293f4u, self + 0x48u);
        callVoid(0x0420cd64u, self + 0x4cu, 6u, 0x5cu, 0x02a16a7cu, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x14u, 6u, 8u, 0x02a16968u, 0u, 0u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

void triggerTimeoutEvent02ae2e0c(u8* self) {
    const u32 raw = callU32(0x02ae2468u, self);
    const f32 timeVal = ppcS32BiasToF32(raw, 0x101a8640u);
    writeU16(self, static_cast<u16>(readU16(self) | 0x800u));
    writeF32(self + 0x30u, timeVal);
    const s32 count = callS32(0x02ae2dd8u, self);
    if (count > 0) {
        botw::GuestLocal<std::array<u8, 0x14u>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, 0x0bu);
        writeS32(msg + 0x04u, count);
        writeU32(msg + 0x08u, 0u);
        writeU32(msg + 0x0cu, 0u);
        writeU32(msg + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, self, msg);
    }
}

u8* constructController02023f44(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7d0u);
    }
    if (self != nullptr) {
        callVoid(0x02af38f4u, self, param);
        writeU32(self + 0x0e8u, 0x10004ce0u);
        writeU32(self + 0x0f0u, 0x10005208u);
        writeU32(self + 0x000u, 0x100051f8u);
        writeU32(self + 0x0ecu, 0x10005220u);
        writeU32(self + 0x7ccu, 0u);
        writeU32(self + 0x10cu, 3u);
    }
    return self;
}

u32 bindActorToSlot02037034(u8* self, u32 slot, u8* actor) {
    if (slot > 4u) {
        return 0u;
    }
    u8* entry = self + 0x04u;
    if (slot < 4u) {
        entry += slot * 0x0cu;
    }
    callVoid(0x0378dce8u, entry, actor, 0u);
    return callU32(0x02036328u, actor, readU32(self), slot);
}

u32 testDualRanges02040590(u8* self, u8* target, const u8* rangePair) {
    const u32 rangeVal = readU32(self + 0x24u);
    if (callU32(0x0203c018u, self + 0x28u, target, readU32(rangePair + 0x00u), rangeVal) == 0u) {
        return 0u;
    }
    if (callU32(0x0203c018u, self + 0x58u, target, readU32(rangePair + 0x04u),
                readU32(self + 0x24u)) == 0u) {
        return 0u;
    }
    return 1u;
}

u8* constructHelper020500b4(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
    }
    if (self != nullptr) {
        callVoid(0x0204ff44u, self, param);
        writeU32(self + 0x04u, 0x10009aa0u);
        callVoid(0x0200c00cu, self + 0x08u, 4u, 4u, 0x0205452cu);
        writeU32(self + 0x20u, 0u);
        writeU32(self + 0x28u, 0xffffffffu);
        writeU32(self + 0x24u, 0u);
        writeU32(self + 0x1cu, 0u);
        writeU32(self + 0x18u, 0u);
    }
    return self;
}

u32 ensureSubNode0205140c(u8* self, u8* heap) {
    if (readPtr(self + 0x08u) == nullptr) {
        u8* mem = callPtr(0x0308e5a0u, 0x70u, heap, 4u);
        u8* obj = (mem != nullptr) ? callPtr(0x0312534cu, mem) : nullptr;
        writePtr(self + 0x08u, obj);
        writeU32(obj + 0x18u, 0x10009278u);
        writeU16(obj + 0x1cu, 0xffffu);
        writeU16(obj + 0x1eu, 0xffffu);
        u8* created = readPtr(self + 0x08u);
        callVoid(0x03c6fe5cu, guestPtr(0x10549864u), created + 0x3cu);
        writeU32(readPtr(self + 0x08u) + 0x6cu, 3u);
        callVoid(0x03798804u, readPtr(self), readPtr(self + 0x08u));
    }
    return 1u;
}

u32 isWithinTargetRadius0210ae08(u8* self) {
    u8* actor = readPtr(self);
    const f32 az = readF32(actor + 0x224u);
    const f32 ax = readF32(actor + 0x204u);

    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    u8* paramEntry = callPtr(0x0210a4ccu, self, pos);

    const f32 dz = readF32(pos + 0x08u) - az;
    const f32 dx = readF32(pos + 0x00u) - ax;
    const f32 lenSq = std::fmaf(dx, dx, dz * dz);
    f32 invLen = readGuestF32(0x10022e68u);
    if (lenSq > invLen) {
        invLen = rsqrtFast(lenSq, 0x10022e70u, 0x10022e6cu);
    }
    const f32 dist = invLen * lenSq;
    const f32 radius = readF32(readPtr(paramEntry + 0x1cu));
    return !(dist > radius) ? 1u : 0u;
}

void destroyMaterialMaskActor024795c4(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        writeU32(self + 0x000u, 0x100bff64u);
        writeU32(self + 0x0ecu, 0x100bff8cu);
        writeU32(self + 0x0f0u, 0x100bff74u);
        callVoid(0x0378da14u, self + 0x918u);
        callVoid(0x0333bcecu, self + 0x8dcu, 2u);
        callVoid(0x030bb614u, self + 0x884u, 2u);
        callVoid(0x0200296cu, self, 0u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

void dispatchNamedOrDefaultPos025cf618(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18u>> localBuf;
    u8* str = localBuf.ptr()->data();
    u8* pos = str + 0x08u;
    writeSafeString(str, 0x100ee8f8u);
    if (callU32(0x037b82e8u, self, str) == 1u) {
        copyVec3(pos, readPtr(self + 0x20u));
        callVoid(0x02950718u, readPtr(self), pos);
        return;
    }
    callVoid(0x02950880u, readPtr(self));
}

void calcSwitchTimer02914e44(u8* self) {
    const u8* limitPtr = readPtr(self + 0x20u);
    *(self + 0x28u) = 0u;
    u8* worldMgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slot = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* framePtr = worldMgr + 0xc0u + (slot < 3u ? slot * 4u : 0u);
    const f32 delta = readF32(readPtr(framePtr));
    const u8 done = static_cast<u8>(callU32(0x02034490u, static_cast<f64>(readF32(limitPtr)),
                                            static_cast<f64>(delta), self + 0x24u));
    *(self + 0x28u) = done;
    callVoid(0x029129e8u, self);
}

void destroyHolder02a0eca8(u8* self, u32 destroyFlags) {
    if (self != nullptr) {
        writeU32(self + 0x04u, 0x101871b0u);
        writeU32(self + 0x08u, 0x101871c8u);
        callVoid(0x02a07650u, self + 0x294u, 2u);
        callVoid(0x0378da14u, self + 0x284u);
        callVoid(0x036267e8u, self + 0x58u, 2u);
        callVoid(0x030bb614u, self + 0x1cu, 2u);
        writeU32(self + 0x04u, 0x10186de0u);
        if ((destroyFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

} // namespace uking

BOTW_EXPORT(0x02052bec, &uking::updateProgress02052bec);
BOTW_EXPORT(0x0209c2a0, &uking::setStateFlags0209c2a0);
BOTW_EXPORT(0x020ad024, &uking::buildShapeParams020ad024);
BOTW_EXPORT(0x0261e7b4, &uking::rollChanceAction0261e7b4);
BOTW_EXPORT(0x02732c60, &uking::updateSkeletonBonePair02732c60);
BOTW_EXPORT(0x0277f05c, &uking::checkActorForwardPlane0277f05c);
BOTW_EXPORT(0x0285ad7c, &uking::selectConditionalParam0285ad7c);
BOTW_EXPORT(0x0296d228, &uking::resetSubNodeLog0296d228);
BOTW_EXPORT(0x02a0f604, &uking::getLockedSubEntry02a0f604);
BOTW_EXPORT(0x02ae10f8, &uking::computeScaledTicks02ae10f8);
BOTW_EXPORT(0x020033d8, &uking::resetActorLogA020033d8);
BOTW_EXPORT(0x02003478, &uking::resetActorLogB02003478);
BOTW_EXPORT(0x02035968, &uking::destroyActorController02035968);
BOTW_EXPORT(0x0203f958, &uking::constructSensorBox0203f958);
BOTW_EXPORT(0x0204ee68, &uking::wrapCycleF32_0204ee68);
BOTW_EXPORT(0x0209a444, &uking::calcActorFacingDot0209a444);
BOTW_EXPORT(0x024993a8, &uking::constructStateObj024993a8);
BOTW_EXPORT(0x024b2bf8, &uking::syncSubActorPos024b2bf8);
BOTW_EXPORT(0x0284f240, &uking::checkTargetInRange0284f240);
BOTW_EXPORT(0x02ae2ac0, &uking::finishTimerPhase02ae2ac0);
BOTW_EXPORT(0x0200fc80, &uking::applyActorOffset0200fc80);
BOTW_EXPORT(0x02065b18, &uking::calcYawDirection02065b18);
BOTW_EXPORT(0x020f51fc, &uking::enterTimedState020f51fc);
BOTW_EXPORT(0x0215f6e8, &uking::loadParamsA0215f6e8);
BOTW_EXPORT(0x02177d3c, &uking::loadParamsB02177d3c);
BOTW_EXPORT(0x02412c54, &uking::loadFloatParams02412c54);
BOTW_EXPORT(0x0244694c, &uking::startRandomTimer0244694c);
BOTW_EXPORT(0x0296c9d0, &uking::constructSubController0296c9d0);
BOTW_EXPORT(0x029cf318, &uking::initEventChannels029cf318);
BOTW_EXPORT(0x02a14fd0, &uking::destroySubContainer02a14fd0);
BOTW_EXPORT(0x02ae2e0c, &uking::triggerTimeoutEvent02ae2e0c);
BOTW_EXPORT(0x02023f44, &uking::constructController02023f44);
BOTW_EXPORT(0x02037034, &uking::bindActorToSlot02037034);
BOTW_EXPORT(0x02040590, &uking::testDualRanges02040590);
BOTW_EXPORT(0x020500b4, &uking::constructHelper020500b4);
BOTW_EXPORT(0x0205140c, &uking::ensureSubNode0205140c);
BOTW_EXPORT(0x0210ae08, &uking::isWithinTargetRadius0210ae08);
BOTW_EXPORT(0x024795c4, &uking::destroyMaterialMaskActor024795c4);
BOTW_EXPORT(0x025cf618, &uking::dispatchNamedOrDefaultPos025cf618);
BOTW_EXPORT(0x02914e44, &uking::calcSwitchTimer02914e44);
BOTW_EXPORT(0x02a0eca8, &uking::destroyHolder02a0eca8);
