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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline bool hasSubObj(const u8* self, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(self) + offset) != 0u;
#else
    return (self + offset) != nullptr;
#endif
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

[[maybe_unused]] inline u32 dispatchActorSubEvent(u8* self, u32 eventId) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101a9df8u);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u && actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> vecBuf;
            u8* vec = vecBuf.ptr()->data();
            writeU32(vec + 0x00u, readGuestU32(0x101a9de0u));
            writeU32(vec + 0x04u, readGuestU32(0x101a9de4u));
            return callU32(0x0370f324u, readPtr(actor + 0x394u), eventId, 0u, 0u, 0u, vec, 1u);
        }
    }
    return 0u;
}

[[maybe_unused]] inline u32 querySubActorStr(u8* self, const u8* name, u32 targetFnAddr) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101a8f60u);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u && actor != nullptr) {
            return callU32(targetFnAddr, actor, name, 0u);
        }
    }
    return 0u;
}

[[maybe_unused]] inline void sendActorNameMsg(u8* self, u32 ctorAddr, u32 dtorAddr,
                                              u32 paramNameAddr, u32 childNameAddr) {
    botw::GuestLocal<std::array<u8, 0x68cu>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* str = buf + 0x00u;
    u8* arr = buf + 0x08u;

    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, ctorAddr);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(str, paramNameAddr);
    u8* actorName = callPtr(0x0294e9e0u, readPtr(self));
    callVoid(0x030ec7dcu, arr, actorName, str, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(childNameAddr), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, dtorAddr, 0u, 0u);
}

[[maybe_unused]] inline void applyInverseGravity(u8* self, u32 vecOffset, u32 scalarOffset) {
    u8* body = callPtr(0x037966a8u, readPtr(self));
    if (body != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0cu>> vecBuf;
        u8* invDir = vecBuf.ptr()->data();
        writeF32(invDir + 0x00u, -readGuestF32(0x10549de8u));
        writeF32(invDir + 0x04u, -readGuestF32(0x10549decu));
        writeF32(invDir + 0x08u, -readGuestF32(0x10549df0u));
        callVoid(0x02b73c60u, static_cast<f64>(readF32(readPtr(self + vecOffset))), body, invDir);
        callVoid(0x02b744a0u, static_cast<f64>(readF32(readPtr(self + scalarOffset))), body);
    }
}

} // namespace

namespace uking {

void handleMessage02481d38(u8* self, u8* msg) {
    u8* msgType = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    const u32 typeId = readU32(msgType);
    if (typeId == 0x3000003u) {
        if (readU32(self + 0xe8cu) != 2u) {
            writeU32(self + 0xe90u, readU32(self + 0xe8cu));
            callVoid(0x02b54b50u, self);
        }
    } else if (typeId == 0x3000004u) {
        if (readU32(self + 0xe90u) != 2u) {
            callVoid(0x02b54a58u, self);
            writeU32(self + 0xe90u, 2u);
        }
    }
    callVoid(0x0201f0b4u, self, msg);
}

void requestMaterialMask029addcc(u8* self) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x10487320u) == 0u) {
        writeGuestU32(0x10487320u, 1u);
        writeGuestU32(0x10487324u, 0x101789b4u);
    }
    if (actor != nullptr && callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u &&
        actor != nullptr) {
        botw::GuestLocal<std::array<u8, 0x20u>> localBuf;
        u8* base = localBuf.ptr()->data();
        writeU32(base + 0x00u, 0x20u);
        writeU32(base + 0x04u, 0u);
        writeU32(base + 0x08u, 8u);
        callVoid(0x0333ba8cu, base + 0x0cu, base + 0x00u, guestPtr(0x101789dcu), base + 0x04u,
                 base + 0x08u);
        callVoid(0x03284834u, actor, base + 0x0cu);
        callVoid(0x0333bcecu, base + 0x0cu, 2u);
    }
}

u32 canExecuteFlagAction02ae34a4(u8* self) {
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x74u), self) != 0u) {
        const u16 flags = readU16(self);
        if (((flags >> 7u) & 1u) != 0u) {
            return (callU32(0x02ae333cu, self) ^ 1u) & 0xffu;
        }
        if (((flags >> 8u) & 1u) != 0u) {
            return (callU32(0x02ae1af0u, self) ^ 1u) & 0xffu;
        }
        if (((flags >> 10u) & 1u) != 0u) {
            return (callU32(0x02ae3464u, self) ^ 1u) & 0xffu;
        }
    }
    return 0u;
}

u32 dispatchActorSubEvent21_02aff0a0(u8* self) { return dispatchActorSubEvent(self, 0x21u); }

u32 dispatchActorSubEvent3_02aff16c(u8* self) { return dispatchActorSubEvent(self, 3u); }

u32 dispatchActorSubEvent5_02aff238(u8* self) { return dispatchActorSubEvent(self, 5u); }

u32 findTargetBoneIdx0281c5b4(u8* self) {
    u8* target = readPtr(readPtr(self + 0x20u));
    if (readGuestU32(0x10486fbcu) == 0u) {
        writeGuestU32(0x10486fbcu, 1u);
        writeGuestU32(0x1048712cu, 0x1013e068u);
    }
    if (target == nullptr || callU32(readU32(readPtr(target) + 0x0cu), target) == 0u) {
        target = nullptr;
    }
    if (target == nullptr) {
        return 0xffffffffu;
    }
    const u32 bone = callU32(0x02b482e0u, target, readPtr(self));
    return callU32(0x02b48fc0u, target, bone);
}

void forwardActorEvent029514b4(u8* self, u32 argA, u32 argB, u32 argC, u32 argD, u32 argE,
                               u32 argF) {
    callVoid(0x0344eaa8u, self, 1u);
    u8* target = callPtr(0x0344a280u, self);
    if (readGuestU32(0x10485e9cu) == 0u) {
        writeGuestU32(0x10485e9cu, 1u);
        writeGuestU32(0x10486518u, 0x1016d4a4u);
    }
    if (target != nullptr && callU32(readU32(readPtr(target) + 0x0cu), target) != 0u &&
        target != nullptr) {
        callVoid(0x029512f4u, target, argA, argB, argC, argD, argE, argF);
    }
}

u32 getRigidBodyTarget0249e93c(u8* self, u8* outHandle) {
    u8* body = readPtr(self + 0xf4u);
    if (body != nullptr) {
        if (readGuestU32(0x10486598u) == 0u) {
            writeGuestU32(0x10486598u, 1u);
            writeGuestU32(0x10486cb0u, 0x100c4d18u);
        }
        if (callU32(readU32(readPtr(body + 0x0cu) + 0x14u), body) != 0u && body != nullptr) {
            u8* res = callPtr(0x03492f78u, body);
            const u32 val = readU32(res);
            writeU32(outHandle + 0x04u, 0u);
            writeU32(outHandle + 0x00u, val);
            return 1u;
        }
    }
    return 0u;
}

u32 handleMessageGerudoHeroSoulGift0264ddf0(u8* self, u8* msg, u8* extra) {
    bool handled = false;
    u8* msgType = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(msgType) == 0x8000028u) {
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        writeSafeString(strBuf.ptr()->data(), 0x100ffd7cu);
        if (callU32(0x037b82e8u, self, strBuf.ptr()->data(), extra, 1u) != 0u) {
            handled = true;
        }
    }
    if (handled) {
        *(self + 0x6cu) = 1u;
        return 1u;
    }
    return 0u;
}

void setActorHoldFlag021f763c(u8* self, u32 enable) {
    u8* actor = readPtr(self);
    u8* sub = callPtr(readU32(readPtr(actor + 0xe8u) + 0x324u), actor);
    if (enable == 0u) {
        if (sub != nullptr) {
            *(sub + 0x1a4u) = static_cast<u8>(*(sub + 0x1a4u) & 0xfdu);
        }
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffffffdfu);
        callVoid(0x021f75c4u, self);
        return;
    }
    if (sub != nullptr) {
        *(sub + 0x1a4u) = static_cast<u8>(*(sub + 0x1a4u) | 2u);
    }
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x20u);
}

s32 getActorIntMetric0235d6a8(u8* self) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x104864c8u) == 0u) {
        writeGuestU32(0x104864c8u, 1u);
        writeGuestU32(0x104864ccu, 0x1008e81cu);
    }
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) == 0u ||
        actor == nullptr) {
        return callS32(0x024694e4u, self);
    }
    return ppcFloatToS32(readF32(actor + 0x8c4u));
}

void forwardSubActorEvent0295157c(u8* self, u32 argA, u32 argB, u32 argC, u32 argD, u32 argE,
                                  u32 argF) {
    callVoid(0x0348d20cu, self, 1u);
    u8* target = readPtr(self + 0x60u);
    if (readGuestU32(0x10485e9cu) == 0u) {
        writeGuestU32(0x10485e9cu, 1u);
        writeGuestU32(0x10486518u, 0x1016d4a4u);
    }
    if (target != nullptr && callU32(readU32(readPtr(target) + 0x0cu), target) != 0u &&
        target != nullptr) {
        callVoid(0x029512f4u, target, argA, argB, argC, argD, argE, argF);
    }
}

void readTargetFields02afac84(u8* self, u8* outA, u8* outB, u8* outC, u8* outD, u8* outE) {
    u8* target = readPtr(self + 0x04u);
    if (readGuestU32(0x10486250u) == 0u) {
        writeGuestU32(0x10486250u, 1u);
        writeGuestU32(0x10490294u, 0x101a97f0u);
    }
    if (target == nullptr || callU32(readU32(readPtr(target) + 0x0cu), target) == 0u) {
        target = nullptr;
    }
    if (target != nullptr) {
        writeU32(outA, readU32(target + 0x04u));
        writeU32(outB, readU32(target + 0x08u));
        writeU32(outD, readU32(target + 0x10u));
        writeU32(outE, readU32(target + 0x14u));
        writeU32(outC, readU32(target + 0x0cu));
    }
}

u32 queryActorFlag02afeabc(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101a9df8u);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u && actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> strBuf;
            writeSafeString(strBuf.ptr()->data(), 0x101a9e7cu);
            return callU32(0x0339f5c8u, actor, strBuf.ptr()->data(), 1u);
        }
    }
    return 0u;
}

void releaseActorHolder02a3e3a4(u8* self, u8* holder) {
    (void)self;
    u8* obj = readPtr(holder);
    u8* mgr = readGuestPtr(0x1047c318u);
    u8* ctx = mgr != nullptr ? readPtr(mgr + 0xfcu) : nullptr;
    if (readU32(obj + 0x14u) != 0u || readU32(obj + 0x10u) != 0u) {
        callVoid(0x036af270u, ctx, obj);
        obj = readPtr(holder);
    }
    callVoid(0x035c8434u, obj);
    callVoid(0x035c84f8u, readPtr(holder), 3u);
    u8* sub = readPtr(holder + 0x08u);
    writeU32(holder + 0x00u, 0u);
    if (sub != nullptr) {
        callVoid(readU32(readPtr(sub + 0x08u) + 0x0cu), sub, 3u);
        writeU32(holder + 0x08u, 0u);
        callVoid(0x037fc968u, readPtr(holder + 0x0cu));
        writeU32(holder + 0x0cu, 0u);
    }
}

void updateActorTarget0294e1d0(u8* actor, u8* argB, u8* argC, u8* argD) {
    if (readGuestU32(0x104867bcu) == 0u) {
        writeGuestU32(0x104867bcu, 1u);
        writeGuestU32(0x104867b8u, 0x1016d5bcu);
    }
    if (actor != nullptr && callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u &&
        actor != nullptr) {
        callVoid(0x024984f8u, actor + 0x840u, argB, argC, argD);
    }
}

void bindActorSlots02a0493c(u8* self, u8* actor) {
    if (readGuestU32(0x10486a90u) == 0u) {
        writeGuestU32(0x10486a90u, 1u);
        writeGuestU32(0x10486a94u, 0x10186300u);
    }
    if (actor != nullptr && callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u &&
        actor != nullptr) {
        callVoid(0x0378dce8u, self, actor, 0u);
        writePtr(actor + 0x4c0u, self + 0x648u);
        writePtr(actor + 0x53cu, self + 0x20u);
        callVoid(0x037978e4u, actor, 0x29u);
    }
}

u32 querySubActorStrA02af6c38(u8* self, const u8* name) {
    return querySubActorStr(self, name, 0x0339f5c8u);
}

u32 querySubActorStrB02af6cf0(u8* self, const u8* name) {
    return querySubActorStr(self, name, 0x0339f550u);
}

void destroyActorController0204f8d8(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x000u, 0x10009328u);
    writeU32(self + 0x0ecu, 0x10009350u);
    writeU32(self + 0x0f0u, 0x10009338u);
    if (hasSubObj(self, 0x7e4u)) {
        u8* sub = readPtr(self + 0x7ecu);
        writeU32(self + 0x7f4u, 0x100090acu);
        if (sub != nullptr) {
            callVoid(readU32(readPtr(sub + 0x1cu) + 0x64u), sub, self + 0x7e4u);
        }
    }
    callVoid(0x0378da14u, self + 0x7ccu);
    callVoid(0x02af3f8cu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 getActorConfigVal02469514(u8* self) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x104864c8u) == 0u) {
        writeGuestU32(0x104864c8u, 1u);
        writeGuestU32(0x104864ccu, 0x100bd468u);
    }
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) == 0u ||
        actor == nullptr) {
        return callU32(0x02182590u, self);
    }
    return readU32(readPtr(self + 0x68u));
}

u32 forwardMsgIfAlive0294dce4(u8* actor, u8* msg) {
    if (readGuestU32(0x10486330u) == 0u) {
        writeGuestU32(0x10486330u, 1u);
        writeGuestU32(0x10486334u, 0x1016d5acu);
    }
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) == 0u ||
        actor == nullptr) {
        return 0u;
    }
    return callU32(0x020082dcu, actor, msg);
}

u32 checkSubState02ae3570(u8* self, u32 mode) {
    u8* actor = readPtr(self + 0x04u);
    u8* obj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    if (obj != nullptr) {
        if (mode == 3u) {
            return ((readU32(obj + 0x80u) >> 9u) & 1u) ^ 1u;
        }
        if (mode == 4u) {
            return !(readF32(obj + 0x180u) > readGuestF32(0x101a8634u)) ? 1u : 0u;
        }
    }
    return 1u;
}

void mtxFromQuat02017754(u8* outMtx, const u8* quat) {
    const f32 x = readF32(quat + 0x00u);
    const f32 y = readF32(quat + 0x04u);
    const f32 z = readF32(quat + 0x08u);
    const f32 w = readF32(quat + 0x0cu);

    const f32 twoW = w + w;
    const f32 twoY = y + y;
    const f32 twoX = x + x;
    const f32 twoZ = z + z;

    const f32 one = readGuestF32(0x10003104u);
    const f32 zero = readGuestF32(0x100030d4u);

    const f32 yy2 = twoY * y;
    const f32 zz2 = twoZ * z;
    const f32 oneMinusYY2 = one - yy2;
    const f32 wx2 = twoW * x;
    const f32 oneMinusXX2 = -std::fma(twoX, x, -one);
    const f32 yz2 = twoY * z;
    const f32 wy2 = twoW * y;
    const f32 xz2 = twoX * z;
    const f32 xy2 = twoX * y;
    const f32 wz2 = twoW * z;

    writeF32(outMtx + 0x0cu, zero);
    writeF32(outMtx + 0x2cu, zero);
    writeF32(outMtx + 0x00u, oneMinusYY2 - zz2);
    writeF32(outMtx + 0x1cu, zero);
    writeF32(outMtx + 0x04u, xy2 - wz2);
    writeF32(outMtx + 0x10u, xy2 + wz2);
    writeF32(outMtx + 0x08u, xz2 + wy2);
    writeF32(outMtx + 0x14u, oneMinusXX2 - zz2);
    writeF32(outMtx + 0x20u, xz2 - wy2);
    writeF32(outMtx + 0x18u, yz2 - wx2);
    writeF32(outMtx + 0x24u, yz2 + wx2);
    writeF32(outMtx + 0x28u, oneMinusXX2 - yy2);
}

void updateTargetDistances02049fc0(u8* self) {
    callVoid(0x020492b0u, self);

    botw::GuestLocal<std::array<u8, 0x18u>> vecBuf;
    u8* baseVec = vecBuf.ptr()->data();
    u8* actorPos = baseVec + 0x0cu;

    callVoid(0x0379864cu, self, actorPos);
    writeU32(baseVec + 0x00u, readU32(self + 0x204u));
    writeU32(baseVec + 0x04u, readU32(self + 0x214u));
    writeU32(baseVec + 0x08u, readU32(self + 0x224u));
    writeF32(self + 0x1144u, callF32(0x03c6fcc8u, actorPos, baseVec));

    if (callU32(0x0378da88u, self + 0x844u) != 0u) {
        u8* refPos = self + 0x850u;
        writeF32(self + 0x114cu, callF32(0x03c6fcc8u, refPos, baseVec));
        writeF32(self + 0x1148u, callF32(0x03c6fcc8u, refPos, actorPos));
    } else {
        const f32 defVal = readGuestF32(0x100085c8u);
        writeF32(self + 0x114cu, defVal);
        writeF32(self + 0x1148u, defVal);
    }
}

u32 checkHeightAboveThreshold0240f400(u8* self) {
    u8* sub = callPtr(0x037966a8u, readPtr(self));
    if (callU32(0x02b16fe8u, sub) != 0u) {
        return 0u;
    }
    u8* actor = readPtr(self);
    const f32 threshold = readF32(readPtr(self + 0x114u));
    const f32 height = (*(actor + 0x437u) == 0u)
                           ? readGuestF32(0x100acf48u)
                           : (readF32(actor + 0x474u) - readF32(actor + 0x214u));
    return !(height < threshold) ? 1u : 0u;
}

u8* constructAi024741ac(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7e0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02af38f4u, self, initArg);
    const u32 initVal = readGuestU32(0x100bee44u);
    *(self + 0x7ddu) = 0u;
    writeU32(self + 0x7d8u, initVal);
    *(self + 0x7dcu) = 1u;
    writeU32(self + 0x7d0u, 0u);
    writeU32(self + 0x0ecu, 0x100bf3acu);
    writeU32(self + 0x7d4u, initVal);
    writeU32(self + 0x7ccu, 0u);
    writeU32(self + 0x0f0u, 0x100bf394u);
    writeU32(self + 0x000u, 0x100bf384u);
    writeU32(self + 0x0e8u, 0x100bee6cu);
    return self;
}

void setPosAndUpdateSub0248df14(u8* self, const u8* pos) {
    copyVec3(self + 0x0cu, pos);
    copyVec3(self + 0x00u, pos);
    u8* sub = readPtr(self + 0x18u);
    if (sub != nullptr) {
        if (readU32(sub + 0x68u) == 0u) {
            callVoid(0x03486fe8u, sub, readPtr(self + 0x20u));
            sub = readPtr(self + 0x18u);
        }
        callVoid(0x03485e4cu, sub);
        botw::GuestLocal<std::array<u8, 0x10u>> vecBuf;
        callVoid(0x03c6fdb4u, readPtr(self + 0x1cu) + 0x1f8u, pos, vecBuf.ptr()->data());
        callVoid(0x03486d80u, readPtr(self + 0x18u), vecBuf.ptr()->data(), 1u);
    }
}

u32 queryAndExecuteSub0249df4c(u8* param, u32 flag) {
    botw::GuestLocal<std::array<u8, 0x34u>> infoBuf;
    u8* info = infoBuf.ptr()->data();
    const u32 initFloat = readGuestU32(0x100c4f94u);

    *(info + 0x31u) = 0u;
    writeU32(info + 0x1cu, initFloat);
    *(info + 0x30u) = 0u;
    writeU32(info + 0x20u, initFloat);
    *(info + 0x25u) = 0u;
    writeU32(info + 0x28u, initFloat);
    *(info + 0x24u) = 0u;
    writeU32(info + 0x2cu, initFloat);
    writeU32(info + 0x0cu, 0u);
    writeU32(info + 0x00u, 0u);
    writeU32(info + 0x04u, 0u);
    writeU32(info + 0x14u, 0u);
    writeU32(info + 0x08u, 0u);
    writeU32(info + 0x18u, 0u);
    *(info + 0x10u) = 0u;

    const u32 handleRes = callU32(0x030e15b8u, param);
    if (callU32(0x0249db80u, info, handleRes) == 0u) {
        return 0u;
    }
    const u32 nameRes = callU32(0x030e0578u, param);
    return callU32(0x0249d5b4u, info, flag, nameRes);
}

void dispatchChildMsg026c2458(u8* self) {
    sendActorNameMsg(self, 0x026c2744u, 0x026c27e0u, 0x10110d74u, 0x10110d6cu);
}

void dispatchChildMsg026c2ab0(u8* self) {
    sendActorNameMsg(self, 0x026c2dccu, 0x026c2e68u, 0x10110f08u, 0x10110f00u);
}

void dispatchChildMsg026c3228(u8* self) {
    sendActorNameMsg(self, 0x026c3dd8u, 0x026c3e74u, 0x101110f0u, 0x101110fcu);
}

void pushNpcActions027d932c(u8* self) {
    u8* list = callPtr(0x037966a8u, readPtr(self));
    if (list != nullptr) {
        botw::GuestLocal<std::array<u8, 0x18u>> valsBuf;
        u8* vals = valsBuf.ptr()->data();
        static constexpr std::array<u32, 6> kActionCodes = {4u, 0xdu, 0u, 3u, 5u, 0xbu};
        for (u32 i = 0u; i < 6u; ++i) {
            writeU32(vals + i * 4u, kActionCodes[i]);
            callVoid(0x0344ba94u, list, vals + i * 4u);
        }
    }
}

void dispatchChildMsg0281c8dc(u8* self) {
    sendActorNameMsg(self, 0x0281cc1cu, 0x0281ccb8u, 0x1013e184u, 0x1013e190u);
}

u32 checkActorReachable0290fb38(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return 0u;
    }
    u8* pos = callPtr(0x0294e940u, actor);
    const f32 baseVal = readF32(readPtr(self + 0x48u));
    const f32 offsetVal = callF32(0x02b6bce4u, actor, readU32(readPtr(self + 0x24u)));
    const f32 sum = baseVal + offsetVal;
    return callU32(
        0x02b66f68u, static_cast<f64>(sum), static_cast<f64>(readF32(readPtr(self + 0x4cu))),
        static_cast<f64>(readF32(readPtr(self + 0x50u))),
        static_cast<f64>(readGuestF32(0x10162360u)), static_cast<f64>(readGuestF32(0x10162364u)),
        static_cast<f64>(readGuestF32(0x10162368u)), actor, pos, actor + 0x1f8u);
}

void serializeParams029c7048(u8* self, u8* writer) {
    if (writer != nullptr) {
        callVoid(0x0318df98u, writer, self + 0x00u);
        callVoid(0x0318e018u, writer, self + 0x04u);
        callVoid(0x0318de1cu, writer, self + 0x08u);
        callVoid(0x0318dedcu, writer, self + 0x0cu);
        callVoid(0x0318f55cu, writer, self + 0x10u);
        callVoid(0x0318f588u, writer, self + 0x14u);
        callVoid(0x0318f2f4u, writer, self + 0x1cu, 0u);
        callVoid(0x0318f42cu, writer, self + 0x20u, 0u);
        callVoid(0x0318f694u, writer);
        callVoid(0x0318f6f4u, writer);
    }
}

u32 tryQueryLocked02a10168(u8* self, u8* argA, u8* argB) {
    u8* lock = self + 0x1cu;
    callVoid(0x030bb668u, lock);
    if (callU32(0x02a10068u, self) == 0u) {
        const u32 res = callU32(0x02a0af94u, self + 0x294u, argA, argB);
        callVoid(0x030bb69cu, lock);
        return res;
    }
    callVoid(0x030bb69cu, lock);
    return 0u;
}

void destroyObj02a19240(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x000u, 0x101877e0u);
        callVoid(0x02a18e80u, self);
        callVoid(0x030bb614u, self + 0xa34u, 2u);
        callVoid(0x0378da14u, self + 0xa1cu);
        *(self + 0xa28u) = 1u;
        writeU32(self + 0xa2cu, 0u);
        callVoid(0x0378da14u, self + 0xa1cu);
        callVoid(0x0420cd64u, self + 0x1cu, 0x80u, 0x14u, 0x02a1adf0u, 0u, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

void applyInverseGravity0240f010(u8* self) { applyInverseGravity(self, 0x18u, 0x1cu); }

void applyInverseGravity024395e0(u8* self) { applyInverseGravity(self, 0x14u, 0x18u); }

void toggleSubState024873e8(u8* self, u32 enable) {
    const u32 cur = readU32(self + 0xf00u);
    writeU32(self + 0xf00u, enable == 0u ? (cur & 0xffffffdfu) : (cur | 0x20u));
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), 0x100c20e0u);
    u8* sub = callPtr(0x03799dd4u, self, strBuf.ptr()->data());
    if (sub != nullptr) {
        callVoid(0x03198230u, sub, (enable ^ 1u) & 0xffu);
        callVoid(0x031983c8u, sub, 0u);
    }
}

void startRandomWait0251e3dc(u8* self) {
    const s32 minVal = readS32(readPtr(self + 0x20u));
    const s32 maxVal = readS32(readPtr(self + 0x24u));
    const u32 rng = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    const u32 diff = static_cast<u32>(maxVal - minVal);
    const u32 mulHi = static_cast<u32>((static_cast<u64>(rng) * static_cast<u64>(diff)) >> 32u);
    const f32 time =
        ppcS32BiasToF32(static_cast<u32>(mulHi + static_cast<u32>(minVal)), 0x100d5da8u);
    const f32 zero = readGuestF32(0x100d5db0u);
    writeF32(self + 0x78u, time);
    writeF32(self + 0x7cu, time);
    writeF32(self + 0x80u, zero);
    callVoid(0x037b8284u, self, guestPtr(0x100d5de0u), nullptr);
}

} // namespace uking

BOTW_EXPORT(0x02481d38, &uking::handleMessage02481d38);
BOTW_EXPORT(0x029addcc, &uking::requestMaterialMask029addcc);
BOTW_EXPORT(0x02ae34a4, &uking::canExecuteFlagAction02ae34a4);
BOTW_EXPORT(0x02aff0a0, &uking::dispatchActorSubEvent21_02aff0a0);
BOTW_EXPORT(0x02aff16c, &uking::dispatchActorSubEvent3_02aff16c);
BOTW_EXPORT(0x02aff238, &uking::dispatchActorSubEvent5_02aff238);
BOTW_EXPORT(0x0281c5b4, &uking::findTargetBoneIdx0281c5b4);
BOTW_EXPORT(0x029514b4, &uking::forwardActorEvent029514b4);
BOTW_EXPORT(0x0249e93c, &uking::getRigidBodyTarget0249e93c);
BOTW_EXPORT(0x0264ddf0, &uking::handleMessageGerudoHeroSoulGift0264ddf0);
BOTW_EXPORT(0x021f763c, &uking::setActorHoldFlag021f763c);
BOTW_EXPORT(0x0235d6a8, &uking::getActorIntMetric0235d6a8);
BOTW_EXPORT(0x0295157c, &uking::forwardSubActorEvent0295157c);
BOTW_EXPORT(0x02afac84, &uking::readTargetFields02afac84);
BOTW_EXPORT(0x02afeabc, &uking::queryActorFlag02afeabc);
BOTW_EXPORT(0x02a3e3a4, &uking::releaseActorHolder02a3e3a4);
BOTW_EXPORT(0x0294e1d0, &uking::updateActorTarget0294e1d0);
BOTW_EXPORT(0x02a0493c, &uking::bindActorSlots02a0493c);
BOTW_EXPORT(0x02af6c38, &uking::querySubActorStrA02af6c38);
BOTW_EXPORT(0x02af6cf0, &uking::querySubActorStrB02af6cf0);
BOTW_EXPORT(0x0204f8d8, &uking::destroyActorController0204f8d8);
BOTW_EXPORT(0x02469514, &uking::getActorConfigVal02469514);
BOTW_EXPORT(0x0294dce4, &uking::forwardMsgIfAlive0294dce4);
BOTW_EXPORT(0x02ae3570, &uking::checkSubState02ae3570);
BOTW_EXPORT(0x02017754, &uking::mtxFromQuat02017754);
BOTW_EXPORT(0x02049fc0, &uking::updateTargetDistances02049fc0);
BOTW_EXPORT(0x0240f400, &uking::checkHeightAboveThreshold0240f400);
BOTW_EXPORT(0x024741ac, &uking::constructAi024741ac);
BOTW_EXPORT(0x0248df14, &uking::setPosAndUpdateSub0248df14);
BOTW_EXPORT(0x0249df4c, &uking::queryAndExecuteSub0249df4c);
BOTW_EXPORT(0x026c2458, &uking::dispatchChildMsg026c2458);
BOTW_EXPORT(0x026c2ab0, &uking::dispatchChildMsg026c2ab0);
BOTW_EXPORT(0x026c3228, &uking::dispatchChildMsg026c3228);
BOTW_EXPORT(0x027d932c, &uking::pushNpcActions027d932c);
BOTW_EXPORT(0x0281c8dc, &uking::dispatchChildMsg0281c8dc);
BOTW_EXPORT(0x0290fb38, &uking::checkActorReachable0290fb38);
BOTW_EXPORT(0x029c7048, &uking::serializeParams029c7048);
BOTW_EXPORT(0x02a10168, &uking::tryQueryLocked02a10168);
BOTW_EXPORT(0x02a19240, &uking::destroyObj02a19240);
BOTW_EXPORT(0x0240f010, &uking::applyInverseGravity0240f010);
BOTW_EXPORT(0x024395e0, &uking::applyInverseGravity024395e0);
BOTW_EXPORT(0x024873e8, &uking::toggleSubState024873e8);
BOTW_EXPORT(0x0251e3dc, &uking::startRandomWait0251e3dc);
