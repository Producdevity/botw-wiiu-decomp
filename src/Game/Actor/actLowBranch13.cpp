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
[[maybe_unused]] constexpr u32 kIdentityMtx34Addr = 0x10549860u;
[[maybe_unused]] constexpr u32 kZeroVec3Addr = 0x10549dd0u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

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

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyGuestBytes(u8* dst, u32 srcAddr, u32 size) {
    for (u32 i = 0; i < size; i += 4u) {
        writeU32(dst + i, readGuestU32(srcAddr + i));
    }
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
        if (!checkActorRtti(actor, rtti)) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 bufSize, u32 midVtbl, u32 finalVtbl) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kSafeStringVtable);
    writeU32(buf + 0x08u, bufSize);
    writeU32(buf + 0x04u, kBufferedSafeStringVtable);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, midVtbl);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(buf + 0x04u, finalVtbl);
}

[[maybe_unused]] inline void initEnemyHandleMonitor(u8* mon, u32 finalVtbl) {
    writeU32(mon + 0x20u, 0x100cf128u);
    callVoid(0x0378dca0u, mon);
    u8* slot = mon + 0x0cu;
    writeU32(slot + 0x08u, 0u);
    writeU32(slot + 0x0cu, 0u);
    writeU32(slot + 0x04u, 0xffffffffu);
    writeU32(slot + 0x00u, 0xffffffffu);
    writeU8(mon + 0x1cu, 0u);
    writeU32(mon + 0x20u, finalVtbl);
}

[[maybe_unused]] inline void initEnemyTimerSub(u8* sub, u32 finalVtbl) {
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x10u, 0x100cf148u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x14u, 0u);
    writeU32(sub + 0x10u, finalVtbl);
}

[[maybe_unused]] inline void formatIndexedVacuumName(u8* strSlot, s32 idx) {
    botw::GuestLocal<std::array<u8, 0x24u>> nameWorkBuf;
    u8* const work = nameWorkBuf.ptr()->data();
    botw::GuestLocal<std::array<u8, 0x24u>> fmtBuf;
    u8* const fmt = fmtBuf.ptr()->data();
    u8* const base = callPtr(0x030afd4cu, fmt, strSlot);
    u8* const sub = callPtr(0x030afc14u, base, guestPtr(0x1007eae8u));
    writeS32(work + 0x00u, idx);
    if (callU32(0x030af5b4u, sub, work + 0x04u) != 0u) {
        u8* const cstr = (readU8(work + 0x04u) == 0u) ? nullptr : (work + 0x04u);
        callVoid(0x030b06f8u, work + 0x00u, cstr, readU32(sub + 0x04u));
    }
    callVoid(0x030af868u, sub);
    callVoid(0x030af204u, fmt + 0x14u, 0u);
}

[[maybe_unused]] inline void releaseHandlePair(u8* slot, u32 tagA, u32 tagB) {
    u8* const h0 = readPtr(slot + 0x00u);
    if (h0 != nullptr && readU32(h0 + 0x0cu) == readU32(slot + 0x04u)) {
        u8* const owner = readPtr(h0 + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagA), readU32(readPtr(h0 + 0x14u)));
        u8* const cur0 = readPtr(slot + 0x00u);
        callVoid(0x03ba12a8u, owner, cur0, guestPtr(tagA), readU32(readPtr(cur0 + 0x14u)));
        callVoid(0x03b95524u, readPtr(slot + 0x00u));
    }
    u8* const h2 = readPtr(slot + 0x08u);
    if (h2 != nullptr && readU32(h2 + 0x0cu) == readU32(slot + 0x0cu)) {
        u8* const owner = readPtr(h2 + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagB), readU32(readPtr(h2 + 0x14u)));
        u8* const cur2 = readPtr(slot + 0x08u);
        callVoid(0x03ba12a8u, owner, cur2, guestPtr(tagB), readU32(readPtr(cur2 + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(slot + 0x08u), 0xffffffffu);
    }
}

} // namespace

namespace uking {

u8* constructMultiVacuumBase_023020bc(u8* self, u8* val_1) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x11cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0379468cu, self, val_1);
    writeU32(self + 0x0cu, 0x1007ebf8u);

    u8* const sub10 = self + 0x10u;
    for (u32 off = 0u; off < 0x30u; off += 4u) {
        writeU32(sub10 + off, 0u);
    }
    writeSafeString(sub10 + 0x30u, kEmptyStringAddr);
    writeSafeString(sub10 + 0x38u, kEmptyStringAddr);
    writeSafeString(sub10 + 0x40u, kEmptyStringAddr);
    writeU32(sub10 + 0x48u, 0u);

    u8* actor = readPtr(self + 0x00u);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x1007ead8u})) {
        actor = nullptr;
    }
    callVoid(0x02b7cf54u, self + 0x5cu, actor);
    callVoid(0x02b7d5b8u, self + 0x98u);

    initFixedSafeString(self + 0xb4u, 0x40u, 0x1007ea30u, 0x1007ea60u);

    writeU32(self + 0x100u, 0u);
    writeU32(self + 0x104u, 0u);
    const u32 vecInit = readGuestU32(0x1007eaf4u);
    writeU32(self + 0x108u, vecInit);
    writeU32(self + 0x10cu, vecInit);
    writeU32(self + 0x110u, vecInit);
    writeU8(self + 0x115u, 0u);
    writeU8(self + 0x114u, 0u);
    writeU32(self + 0x118u, 0u);
    return self;
}

u8* constructEnemySubAi_024f5b70(u8* self, u8* val_1) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1b4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x025e6eb4u, self, val_1);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x130u, 0u);
    writeU32(self + 0x0cu, 0x100cf350u);

    initEnemyHandleMonitor(self + 0x138u, 0x100cf1e0u);
    initEnemyHandleMonitor(self + 0x15cu, 0x100cf200u);

    writeU32(self + 0x180u, readGuestU32(0x100cf05cu));
    initEnemyTimerSub(self + 0x184u, 0x100cf4d0u);
    initEnemyTimerSub(self + 0x19cu, 0x100cf4f8u);
    return self;
}

void calcLinkedTargetWorldPos_024b9f6c(u8* outVec3, const u8* actor) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    const u32 ok =
        resolveActorBaseLink(link, actor + 0x844u, {0x10485cd8u, 0x10485cdcu, 0x100c5f54u});

    if (ok == 0u) {
        const u32 x = readU32(actor + 0x850u);
        const u32 y = readU32(actor + 0x854u);
        const u32 z = readU32(actor + 0x858u);
        callVoid(0x031f9d70u, link, 2u);
        writeU32(outVec3 + 0x00u, x);
        writeU32(outVec3 + 0x04u, y);
        writeU32(outVec3 + 0x08u, z);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorPosBuf;
    u8* const actorPos = actorPosBuf.ptr()->data();
    copyActorPos(actorPos, actor);

    botw::GuestLocal<std::array<u8, 0x0cu>> tmpVecBuf;
    u8* const tmpVec = tmpVecBuf.ptr()->data();
    u8* const mtx = callPtr(0x030e3a9cu, link);
    u8* const rot = callPtr(0x030e1f70u, link);
    callVoid(0x02b83d68u, tmpVec, mtx, rot, actorPos);

    const u32 rx = readU32(tmpVec + 0x00u);
    const u32 ry = readU32(tmpVec + 0x04u);
    const u32 rz = readU32(tmpVec + 0x08u);
    callVoid(0x031f9d70u, link, 2u);
    writeU32(outVec3 + 0x00u, rx);
    writeU32(outVec3 + 0x04u, ry);
    writeU32(outVec3 + 0x08u, rz);
}

u8* constructEnemyLookAi_02661fe0(u8* self, u8* val_1) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1ccu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x025e6eb4u, self, val_1);
    writeU32(self + 0x0cu, 0x101038a4u);

    u8* const block = self + 0x130u;
    writeU32(block + 0x08u, 0u);
    writeU32(block + 0x00u, 0u);
    writeU32(block + 0x0cu, 0u);
    writeU32(block + 0x04u, 0u);
    callVoid(0x0420cbd8u, block + 0x10u, 4u, 8u, 0x026643b4u);
    for (u32 i = 0u; i < 10u; ++i) {
        writeSafeString(block + 0x30u + i * 8u, kEmptyStringAddr);
    }

    writeSafeString(self + 0x1b0u, kEmptyStringAddr);
    writeU32(self + 0x1b8u, 0u);
    callVoid(0x02b322f4u, self + 0x1bcu);
    return self;
}

void updateLinkedTargetPredictedPos_0260b658(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    const u8* const handleSlot = readPtr(self + 0x38u);
    const u32 ok = resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100f6448u});

    if (ok == 0u) {
        callVoid(0x030ea2e0u, self);
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    u8* const mtx = callPtr(0x030e3a9cu, link);
    const f32 k = readGuestF32(0x100f6474u);
    const f32 dx = (readF32(self + 0x64u) - readF32(self + 0x58u)) * k;
    const f32 dz = (readF32(self + 0x7cu) - readF32(self + 0x70u)) * k;
    const f32 predY = readF32(mtx + 0x1cu) - std::fmaf(dx, k, dz * k);

    botw::GuestLocal<std::array<u8, 0x0cu>> vecBuf;
    u8* const vec = vecBuf.ptr()->data();
    writeU32(vec + 0x00u, readU32(mtx + 0x0cu));
    writeF32(vec + 0x04u, predY);
    writeU32(vec + 0x08u, readU32(mtx + 0x2cu));

    botw::GuestLocal<std::array<u8, 0x684u>> arrBuf;
    u8* const arr = arrBuf.ptr()->data();
    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x0260c9f4u);
    writeU32(arr + 0x680u, 0u);

    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    writeSafeString(keyStrBuf.ptr()->data(), 0x100f64b8u);
    callVoid(0x030ec7dcu, arr, vec, keyStrBuf.ptr()->data(), 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100f64b0u), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x0260ca90u, 0u, 0u);
    callVoid(0x031f9d70u, link, 2u);
}

void updateLinkedTargetPos_0260b444(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    const u8* const handleSlot = readPtr(self + 0x38u);
    const u32 ok = resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100f6448u});

    if (ok == 0u) {
        callVoid(0x030ea2e0u, self);
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    const u8* const actor = readPtr(self + 0x00u);
    const u32 ax = readU32(actor + 0x204u);
    const u32 ay = readU32(actor + 0x214u);
    const u32 az = readU32(actor + 0x224u);
    writeU32(self + 0x40u, ay);
    writeU32(self + 0x3cu, ax);
    writeU32(self + 0x44u, az);

    u8* const mtx = callPtr(0x030e3a9cu, link);
    botw::GuestLocal<std::array<u8, 0x0cu>> vecBuf;
    u8* const vec = vecBuf.ptr()->data();
    writeU32(vec + 0x00u, readU32(mtx + 0x0cu));
    writeU32(vec + 0x04u, readU32(mtx + 0x1cu));
    writeU32(vec + 0x08u, readU32(mtx + 0x2cu));

    botw::GuestLocal<std::array<u8, 0x684u>> arrBuf;
    u8* const arr = arrBuf.ptr()->data();
    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x0260c9f4u);
    writeU32(arr + 0x680u, 0u);

    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    writeSafeString(keyStrBuf.ptr()->data(), 0x100f648cu);
    callVoid(0x030ec7dcu, arr, vec, keyStrBuf.ptr()->data(), 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100f6498u), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x0260ca90u, 0u, 0u);
    callVoid(0x031f9d70u, link, 2u);
}

void notifyLinkedChildActors_024884fc(u8* actor, u8* sender) {
    if (actor == nullptr) {
        return;
    }

    u8* const head = actor + 0xbf0u;
    for (u8* node = readPtr(actor + 0xbf4u); node != head; node = readPtr(node + 0x04u)) {
        u8* const entry = readPtr(node + 0x08u);
        u8* const handleSlot = entry + 0x10u;
        if (callU32(0x0378da88u, handleSlot) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
            u8* const link = linkBuf.ptr()->data();
            resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100c1d4cu});

            botw::GuestLocal<botw::be<u32>> msgBuf;
            *msgBuf.ptr() = 0x0800002fu;
            u8* const id = callPtr(0x030e0414u, link);
            callVoid(0x03799f3cu, sender, id, msgBuf.ptr(), 0u, 1u);
            callVoid(0x031f9d70u, link, 2u);
        }
    }
}

void updateBoneAttachedEffect_02203f40(u8* self) {
    u8* const actor = readPtr(self + 0x00u);
    botw::GuestLocal<std::array<u8, 0x30u>> mtxBuf;
    u8* const mtx = mtxBuf.ptr()->data();
    const u8* const actorMtx = actor + 0x1f4u;
    for (u32 off = 0u; off < 0x30u; off += 4u) {
        writeU32(mtx + off, readU32(actorMtx + off));
    }

    if (readU8(readPtr(self + 0x28u)) != readGuestU8(kEmptyStringAddr)) {
        u8* const model = readPtr(actor + 0x330u);
        const u32 boneRes = callU32(0x03985f28u, model, self + 0x28u);
        const u32 modelIdx = boneRes >> 16u;
        const s16 boneIdx = static_cast<s16>(boneRes & 0xffffu);
        if (modelIdx != 0xffffffffu && boneIdx != -1) {
            u8* modelObj = nullptr;
            if (modelIdx < readU32(model + 0x1cu)) {
                modelObj = readPtr(readPtr(model + 0x24u) + modelIdx * 4u);
            }
            u8* const inner = readPtr(modelObj);
            callVoid(readU32(readPtr(inner + 0x74u) + 0x74u), inner, mtx,
                     static_cast<s32>(boneIdx));
        }
    }

    botw::GuestLocal<std::array<u8, 0x30u>> offsetMtxBuf;
    u8* const offsetMtx = offsetMtxBuf.ptr()->data();
    callVoid(0x02000afcu, offsetMtx, readPtr(self + 0x3cu), readPtr(self + 0x38u));
    callVoid(0x03c6fe90u, mtx, offsetMtx, offsetMtx);

    botw::GuestLocal<std::array<u8, 0x0cu>> posArgBuf;
    u8* const posArg = posArgBuf.ptr()->data();
    writeU32(posArg + 0x00u, readU32(offsetMtx + 0x0cu));
    writeU32(posArg + 0x04u, readU32(offsetMtx + 0x1cu));
    writeU32(posArg + 0x08u, readU32(offsetMtx + 0x2cu));

    botw::GuestLocal<std::array<u8, 0x0cu>> adjPosBuf;
    u8* const adjPos = adjPosBuf.ptr()->data();
    callVoid(0x02203ac0u, self, adjPos, posArg);

    botw::GuestLocal<std::array<u8, 0x0cu>> scaleBuf;
    u8* const scale = scaleBuf.ptr()->data();
    const u8* const scaleSrc = readPtr(self + 0x40u);
    writeU32(scale + 0x00u, readU32(scaleSrc + 0x00u));
    writeU32(scale + 0x04u, readU32(scaleSrc + 0x04u));
    writeU32(scale + 0x08u, readU32(scaleSrc + 0x08u));
    callVoid(0x03c6fe08u, mtx, scale, scale);

    callVoid(0x02b7db0cu, readPtr(self + 0x00u), self + 0x30u, offsetMtx, adjPos, scale,
             (readU8(readPtr(self + 0x24u)) ^ 1u) & 0xffu);
}

void updateAttackCandidateTargets_025a59d0(u8* self) {
    const f32 c284 = readGuestF32(0x100ea284u);
    const f32 c228 = readGuestF32(0x100ea228u);
    writeF32(self + 0x9b0u, c284);
    writeF32(self + 0x9b8u, c228);
    writeF32(self + 0x9b4u, c284);

    if (callU32(0x025a51d0u, self) != 0u) {
        callVoid(0x025a53c4u, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x158u>> listBuf;
    u8* const list = listBuf.ptr()->data();
    const u32 listGuest = toGuestAddr(list);
    const u32 poolGuest = listGuest + 0x18u;

    writeU32(list + 0x00u, listGuest);
    writeU32(list + 0x04u, listGuest);
    writeU32(list + 0x08u, 0u);
    writeU32(list + 0x0cu, poolGuest);
    for (u32 i = 0u; i < 15u; ++i) {
        writeU32(list + 0x18u + i * 0x14u, poolGuest + (i + 1u) * 0x14u);
    }
    writeU32(list + 0x18u + 15u * 0x14u, 0u);
    writeU32(list + 0x10u, poolGuest);
    writeU32(list + 0x14u, 0x10u);

    if (callU32(0x025a5814u, self, list) == 0u) {
        callVoid(0x025a51c0u, self);
        return;
    }

    bool notFound = false;
    botw::GuestLocal<std::array<u8, 8>> keyStrA;
    writeSafeString(keyStrA.ptr()->data(), 0x100ea288u);
    if (callU32(0x037b82e8u, self, keyStrA.ptr()->data()) == 0u) {
        botw::GuestLocal<std::array<u8, 8>> keyStrB;
        writeSafeString(keyStrB.ptr()->data(), 0x100ea298u);
        if (callU32(0x037b82e8u, self, keyStrB.ptr()->data()) == 0u) {
            notFound = true;
        }
    }

    if (notFound) {
        callVoid(0x025a51c0u, self);
    }
    callVoid(0x025a596cu, self, list);
}

u32 checkLinkedObjectExists_024c3d74(u8* self) {
    u8* const holder = callPtr(0x024c3cf0u, self);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();

    const u32 ok =
        resolveActorBaseLink(link, holder + 0x10u, {0x10485cd8u, 0x10485cdcu, 0x100c7e34u});
    if (ok == 0u) {
        callVoid(0x031f9d70u, link, 2u);
        return 0u;
    }

    const u32 exists = (readU32(link + 0x04u) != 0u) ? 1u : 0u;
    callVoid(0x031f9d70u, link, 2u);
    return exists;
}

void broadcastMessageToHandles_020b7e0c(u8* self, u8* payload) {
    u32 count = readU32(self + 0x34u);
    if (static_cast<s32>(count) <= 0) {
        return;
    }

    u32 idx = 0u;
    u32 byteOff = 0u;
    do {
        const u8* handleSlot = readPtr(self + 0x38u);
        if (idx < count) {
            handleSlot += byteOff;
        }
        botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
        u8* const link = linkBuf.ptr()->data();
        const u32 ok =
            resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1001582cu});
        if (ok != 0u) {
            botw::GuestLocal<botw::be<u32>> msgBuf;
            *msgBuf.ptr() = 0x080000c8u;
            u8* const id = callPtr(0x030e0414u, link);
            callVoid(0x03799f3cu, readPtr(self + 0x00u), id, msgBuf.ptr(), payload, 0u);
        }
        callVoid(0x031f9d70u, link, 2u);

        count = readU32(self + 0x34u);
        ++idx;
        byteOff += 0x10u;
    } while (static_cast<s32>(idx) < static_cast<s32>(count));
}

u32 initActorControllerWrapper_02afbe74(u8* self, u8* heap, u8* actor) {
    if (actor == nullptr) {
        return 0u;
    }

    u8* const obj = callPtr(0x0308e5a0u, 0x88u, heap, 4u);
    if (obj == nullptr) {
        writePtr(self + 0x04u, nullptr);
        return 0u;
    }

    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x84u, 0x101a9ac0u);
    writePtr(obj + 0x08u, actor);
    writeU32(obj + 0x04u, 0x101a9af0u);
    writeU8(obj + 0x0cu, 0u);
    callVoid(0x031764d8u, obj + 0x10u, actor);

    writeU32(obj + 0x5cu, 0u);
    copyGuestBytes(obj + 0x60u, kZeroVec3Addr, 0x0cu);
    copyGuestBytes(obj + 0x6cu, kZeroVec3Addr, 0x0cu);
    writeU32(obj + 0x7cu, 0u);
    writeU32(obj + 0x78u, 0u);
    writeU8(obj + 0x80u, 0u);

    writePtr(self + 0x04u, obj);
    if (callU32(0x03177824u, obj, heap) == 0u) {
        return 0u;
    }

    writePtr(self + 0x00u, actor);
    callVoid(readU32(readPtr(self + 0x10u) + 0x1cu), self);
    return 1u;
}

void updateCharacterEquipmentState_020aae8c(u8* self) {
    callVoid(0x020a7dfcu, self);
    callVoid(0x02af5cd8u, self);

    u8* const sub1018 = readPtr(self + 0x1018u);
    callVoid(readU32(readPtr(sub1018 + 0x24u) + 0x34u), sub1018);

    u8* listBase = readPtr(self + 0x1000u);
    u32 byteOff = 0u;
    for (u32 i = 0u; i < 3u; ++i) {
        u8* elem = listBase + 0x10u;
        if (i < 3u) {
            elem += byteOff;
        }
        if (readU8(elem + 0x0du) != 0u && (readU32(readPtr(self + 0x1018u)) & 0xffu) == 0u) {
            listBase = readPtr(self + 0x1000u);
            writeU32(self + 0xb78u, readU32(self + 0xb78u) | 4u);
        }
        byteOff += 0x10u;
    }

    callVoid(0x02095690u, listBase);
    callVoid(0x02099578u, readPtr(self + 0x9dcu));
    callVoid(0x02099578u, readPtr(self + 0x9e0u));
    callVoid(0x020a7ed8u, self);
    callVoid(0x020aa8f0u, self);
    callVoid(0x020aa984u, self);

    u8* const gMgrA = readGuestPtr(0x1047c258u);
    const u32 slotA = readGuestU32(0x1054aba0u + callU32(0x020077c4u) * 4u);
    const u32 offA = (slotA < 3u) ? (slotA * 4u) : 0u;
    writeF32(self + 0xab8u, readF32(readPtr(gMgrA + 0xd8u + offA)));

    u8* const gMgrB = readGuestPtr(0x1047c258u);
    const u32 slotB = readGuestU32(0x1054aba0u + callU32(0x020077c4u) * 4u);
    const u32 offB = (slotB < 3u) ? (slotB * 4u) : 0u;
    writeF32(self + 0xabcu, readF32(readPtr(gMgrB + 0xc0u + offB)));
}

void resetPlayerClothAndSound_020af8f8(u8* self) {
    callVoid(0x032e9accu, self);
    if (callU32(0x032e5a18u, self) == 0u) {
        callVoid(0x02b0b1c8u, self + 0xa80u);
        if ((readU8(self + 0xc4cu) & 1u) != 0u) {
            callVoid(0x0310cf14u, self + 0x8e4u, self + 0xc30u);
            writeU8(self + 0xc4cu, readU8(self + 0xc4cu) & 0xfeu);
        }
        callVoid(0x0310cd14u, self + 0x8e4u);
        callVoid(0x02ae0a7cu, self + 0xb4cu);
    }

    writeU8(self + 0xc28u, 0u);
    writeU8(self + 0xc4cu, 0u);

    u8* const param78 = readPtr(readPtr(self + 0x39cu) + 0x78u);
    u8* slotPtr = readPtr(param78 + 0x244u);
    if (0x33u < readU32(param78 + 0x240u)) {
        slotPtr += 0x33u * 4u;
    }

    u8* sub3a0 = nullptr;
    if (readPtr(slotPtr) != nullptr) {
        if (callU32(0x032e59d0u, self) == 5u) {
            sub3a0 = readPtr(self + 0x3a0u);
            writeU8(self + 0xc28u, 0u);
            writeU32(self + 0xc2cu, 1u);
            writeF32(self + 0xc44u, readGuestF32(0x10014458u));
        } else {
            writeU8(self + 0xc28u, 1u);
            sub3a0 = readPtr(self + 0x3a0u);
            writeF32(self + 0xc44u, readGuestF32(0x10014458u));
        }
    } else {
        sub3a0 = readPtr(self + 0x3a0u);
        writeF32(self + 0xc44u, readGuestF32(0x10014458u));
    }

    if (sub3a0 == nullptr) {
        writeU32(self + 0xc48u, 0u);
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    writeSafeString(keyStrBuf.ptr()->data(), 0x1001446cu);
    const u32 res = callU32(0x034bcbbcu, sub3a0, keyStrBuf.ptr()->data());
    writeU32(self + 0xc48u, res);
    callVoid(0x034a9ae0u, res);
}

} // namespace uking

BOTW_EXPORT(0x023020bc, &uking::constructMultiVacuumBase_023020bc);
BOTW_EXPORT(0x024f5b70, &uking::constructEnemySubAi_024f5b70);
BOTW_EXPORT(0x024b9f6c, &uking::calcLinkedTargetWorldPos_024b9f6c);
BOTW_EXPORT(0x02661fe0, &uking::constructEnemyLookAi_02661fe0);
BOTW_EXPORT(0x0260b658, &uking::updateLinkedTargetPredictedPos_0260b658);
BOTW_EXPORT(0x0260b444, &uking::updateLinkedTargetPos_0260b444);
BOTW_EXPORT(0x024884fc, &uking::notifyLinkedChildActors_024884fc);
BOTW_EXPORT(0x02203f40, &uking::updateBoneAttachedEffect_02203f40);
BOTW_EXPORT(0x025a59d0, &uking::updateAttackCandidateTargets_025a59d0);
BOTW_EXPORT(0x024c3d74, &uking::checkLinkedObjectExists_024c3d74);
BOTW_EXPORT(0x020b7e0c, &uking::broadcastMessageToHandles_020b7e0c);
BOTW_EXPORT(0x02afbe74, &uking::initActorControllerWrapper_02afbe74);
BOTW_EXPORT(0x020aae8c, &uking::updateCharacterEquipmentState_020aae8c);
BOTW_EXPORT(0x020af8f8, &uking::resetPlayerClothAndSound_020af8f8);
