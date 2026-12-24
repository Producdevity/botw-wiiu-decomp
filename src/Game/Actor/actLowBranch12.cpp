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

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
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

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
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
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkObjRtti(u8* obj, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + 0x00u) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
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

[[maybe_unused]] inline void clearHandleSlot(u8* slot) {
    writeU32(slot + 0x0cu, 0u);
    writeU32(slot + 0x10u, 0u);
    writeU32(slot + 0x08u, 0xffffffffu);
    writeU32(slot + 0x04u, 0xffffffffu);
    callVoid(0x0378da14u, slot);
}

[[maybe_unused]] inline void releaseAndClearTrackedHandle(u8* handleSlot, u32 tagAddr) {
    u8* handle = readPtr(handleSlot + 0x00u);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot + 0x00u);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(handleSlot + 0x00u), 0xffffffffu);
        writeU32(handleSlot + 0x04u, 0u);
        writePtr(handleSlot + 0x00u, nullptr);
    }
}

[[maybe_unused]] inline void destroyActorSubCallback(u8* sub, u32 vtblAddr) {
    u8* obj = readPtr(sub + 0x08u);
    writeU32(sub + 0x10u, vtblAddr);
    if (obj != nullptr) {
        callVoid(readU32(readPtr(obj + 0x1cu) + 0x64u), obj, sub);
    }
}

[[maybe_unused]] inline void destroyActorBase(u8* self, u32 vecDeleteAddr, u32 dtorA, u32 dtorB,
                                              u32 dtorC) {
    writeU32(self + 0x00u, 0x100043a0u);
    writeU32(self + 0xf0u, 0x100043b0u);
    writeU32(self + 0xecu, 0x100043c8u);

    clearHandleSlot(self + 0xe60u);
    clearHandleSlot(self + 0xe34u);
    clearHandleSlot(self + 0xe08u);
    clearHandleSlot(self + 0xddcu);
    callVoid(0x0378da14u, self + 0xdc8u);

    callVoid(0x0333bcecu, self + 0xd90u, 2u);
    callVoid(0x0333bcecu, self + 0xd84u, 2u);

    clearHandleSlot(self + 0xcf8u);
    clearHandleSlot(self + 0xcd4u);
    callVoid(0x0378da14u, self + 0xc70u);
    callVoid(0x030bb614u, self + 0xc34u, 2u);
    callVoid(0x0378da14u, self + 0xc1cu);
    callVoid(0x03126a1cu, self + 0xbf0u, 2u);
    callVoid(0x0378da14u, self + 0xbd8u);

    callVoid(vecDeleteAddr, self + 0xab0u, 2u, 0x74u, dtorA, 0u, 0u);
    callVoid(vecDeleteAddr, self + 0xa24u, 8u, 0x0cu, dtorB, 0u, 0u);
    callVoid(0x0378da14u, self + 0x998u);
    callVoid(vecDeleteAddr, self + 0x938u, 6u, 0x10u, dtorC, 0u, 0u);

    callVoid(0x0378da14u, self + 0x908u);
    callVoid(0x0378da14u, self + 0x8fcu);
    clearHandleSlot(self + 0x8d8u);
    callVoid(0x02b3a4acu, self + 0x8b4u, 2u);
    callVoid(0x0378da14u, self + 0x898u);
    callVoid(0x0378da14u, self + 0x844u);

    callVoid(0x02007998u, self, 0u);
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

[[maybe_unused]] inline void updateCollisionMaskBit(u8* layerMaskObj, u32 layerId) {
    botw::GuestLocal<botw::be<u32>> idA;
    *idA.ptr() = layerId;
    const u32 bit = callU32(0x0332ec0cu, idA.ptr());
    botw::GuestLocal<botw::be<u32>> idB;
    *idB.ptr() = layerId;
    const u32 wordIdx = callU32(0x0332ebe4u, idB.ptr());
    const u32 offset = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;
    u8* const enablePtr = layerMaskObj + 0x0cu + offset;
    writeU32(enablePtr, readU32(enablePtr) | bit);
    u8* const disablePtr = layerMaskObj + 0x14u + offset;
    writeU32(disablePtr, readU32(disablePtr) & ~bit);
}

[[maybe_unused]] inline bool checkGlobalFlagAndMode(u8* mgr, u32 mode) {
    return ((readU32(mgr + 0x50u) >> 5u) & 1u) != 0u && ((readU32(mgr + 0x4cu) >> 4u) & 1u) != 0u &&
           callU32(0x02a2d920u, mgr, mode) != 0u;
}

} // namespace

namespace uking {

void initRigidBodyAndCollisionMasks_02536a10(u8* self, u8* param, u32 extraArg) {
    u8* const globalMgr = readGuestPtr(0x104636b0u);
    if (readU8(self + 0x4eu) == 0u && globalMgr != nullptr) {
        callVoid(0x02a0f7d0u, globalMgr, 1u, self + 0x54u);
        writeU8(self + 0x4eu, 1u);
    }
    if (readU8(self + 0x4du) == 0u) {
        callVoid(0x02a09aecu, self + 0x54u, param, extraArg);
        writeU8(self + 0x4du, 1u);
    }
    if (param != nullptr) {
        u8* const maskObj = readPtr(param + 0x64u);
        if (maskObj != nullptr) {
            static constexpr std::array<u32, 7> kLayerIds = {8u, 10u, 9u, 2u, 0u, 12u, 7u};
            for (const u32 layerId : kLayerIds) {
                updateCollisionMaskBit(maskObj, layerId);
            }
        }
    }
}

s32 evalLinkedActorScore_0274adc4(u8* self) {
    s32 total = 0;
    const u8* const handleSlot = callPtr(0x0294e3b8u, readPtr(self + 0x00u));
    if (handleSlot == nullptr) {
        return 0;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x101235a0u});

    const u32 linkOk = callU32(0x0274a5f8u, self, link);
    bool overrideMode = false;
    if (linkOk != 0u && callU32(0x0274a8ecu, self) == 0u) {
        total = readS32(readPtr(self + 0x44u));
        overrideMode = true;
    }

    if (callU32(0x0274a98cu, self, link) != 0u) {
        total += readS32(readPtr(self + 0x30u));
    }
    if (callU32(0x0274a9e4u, self, link) != 0u) {
        total += readS32(readPtr(self + 0x38u));
    }
    if (callU32(0x0274aa34u, self) != 0u) {
        total += readS32(readPtr(self + 0x48u));
    }
    if (callU32(0x0274ab6cu, self, link) != 0u) {
        total += readS32(readPtr(self + 0x28u));
    }
    if (callU32(0x0274ac5cu, self, link) != 0u && !overrideMode) {
        total += readS32(readPtr(self + 0x34u));
    }
    if (callU32(0x0274ac64u, self, link) != 0u) {
        if (!overrideMode) {
            total += readS32(readPtr(self + 0x3cu)) + callS32(0x0274a584u, self, link);
        }
    } else if (!overrideMode) {
        total += callS32(0x0274a584u, self, link);
    }
    if (callU32(0x0274ac6cu, self) != 0u) {
        total += readS32(readPtr(self + 0x5cu));
    }
    if (readU8(self + 0x80u) != 0u) {
        total += readS32(readPtr(self + 0x40u));
    }
    if (callU32(0x0274ad64u, self, link) != 0u) {
        total += readS32(readPtr(self + 0x4cu));
    }
    if (!overrideMode) {
        total += readS32(readPtr(self + 0x78u));
    }

    callVoid(0x031f9d70u, link, 2u);
    return total;
}

void updateTwinActorVisibility_02997104(u8* self) {
    u8* const globalHolder = readGuestPtr(0x10463f38u);
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();

    const u32 ok =
        resolveActorBaseLink(link, globalHolder + 0x34u, {0x10485cd8u, 0x10485cdcu, 0x10175f70u});
    if (ok != 0u && callU32(0x030e63ccu, link) != 0u) {
        callVoid(0x0339bd70u, readPtr(self + 0x00u));
        callVoid(0x031f9d70u, link, 2u);
        return;
    }

    const u32 state = readU32(self + 0x11cu);
    if (state != 3u && state != 10u && (state < 13u || state > 15u)) {
        u8* const listMgr = readPtr(readPtr(self + 0x00u) + 0x3d0u);
        u8* const itemA = callPtr(0x03171d60u, listMgr, 0u);
        u8* const itemB = callPtr(0x03171d60u, readPtr(readPtr(self + 0x00u) + 0x3d0u), 1u);
        if (itemA != nullptr && itemB != nullptr) {
            if (state == 12u || readU8(self + 0x90u) != 0u) {
                callVoid(0x031707d8u, itemA);
                callVoid(0x031707ccu, itemB);
            } else if (state != 12u || readU8(self + 0x64u) != 0u || readU8(self + 0xe4u) != 0u) {
                callVoid(0x031707ccu, itemA);
                callVoid(0x031707d8u, itemB);
            }
        }
    }

    callVoid(0x031f9d70u, link, 2u);
}

u8* constructDualStringHolder_028f9680(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x108u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeSafeString(self + 0x00u, kEmptyStringAddr);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0xffffffffu);

    initFixedSafeString(self + 0x10u, 0x40u, 0x1015e024u, 0x1015e054u);
    initFixedSafeString(self + 0x5cu, 0x40u, 0x1015e024u, 0x1015e054u);

    callVoid(0x02b5b700u, self + 0xa8u);
    return self;
}

s32 calcLodLevel_02aeccac(u8* self, s32 stepParam) {
    u8* const actor = readPtr(self + 0x08u);
    u8* const info = callPtr(0x02afabfcu, self);

    if (info == nullptr || (readU8(info + 0x384u) == 0u && readU8(info + 0x394u) != 0u)) {
        s32 q = (stepParam - 1) / 4;
        if (q < 0) {
            return 0;
        }
        if (q > 2) {
            q = 2;
        }
        return static_cast<s32>(static_cast<s8>(q));
    }

    s32 result = -1;
    if (readU8(info + 0x384u) != 0u) {
        u8* const sub = readPtr(actor + 0x488u);
        if (sub == nullptr || readS8(sub + 0x65u) < 0) {
            result = 0;
        } else {
            result = static_cast<s32>(readS8(sub + 0x65u));
        }
        if (sub != nullptr && ((readU8(sub + 0x64u) >> 2u) & 1u) != 0u) {
            return result;
        }
    }

    if (readU8(info + 0x394u) == 0u) {
        u8* const sub = readPtr(actor + 0x488u);
        const f32 threshold = (sub == nullptr) ? readGuestF32(0x101a8914u) : readF32(sub + 0x14u);
        const s32 alt = callS32(0x02aec8b0u, self, threshold);
        if (result < alt) {
            result = alt;
        }
        return static_cast<s32>(static_cast<s8>(result));
    }

    s32 q = (stepParam - 1) / 4;
    if (q < 0) {
        if (result < 0) {
            result = 0;
        }
        return static_cast<s32>(static_cast<s8>(result));
    }
    if (q > 2) {
        q = 2;
    }
    const s32 clamped = static_cast<s32>(static_cast<s8>(q));
    if (result < clamped) {
        result = clamped;
    }
    return static_cast<s32>(static_cast<s8>(result));
}

u8* constructPairNameHolder_02779e94(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);
    initFixedSafeString(self + 0x04u, 0x20u, 0x1012a650u, 0x1012a680u);
    initFixedSafeString(self + 0x30u, 0x20u, 0x1012a650u, 0x1012a680u);

    u8* const tail = self + 0x5cu;
    writeU32(tail + 0x04u, 0u);
    writeU32(tail + 0x08u, 0u);
    writeU32(tail + 0x00u, 0u);
    writeU32(tail + 0x0cu, 0u);
    return self;
}

u32 checkAnyGlobalModeActive_026db140() {
    u8* const mgr = readGuestPtr(0x10463798u);
    if (mgr == nullptr) {
        return 0u;
    }
    if (checkGlobalFlagAndMode(mgr, 3u) || checkGlobalFlagAndMode(mgr, 4u) ||
        checkGlobalFlagAndMode(mgr, 2u) || checkGlobalFlagAndMode(mgr, 6u) ||
        checkGlobalFlagAndMode(mgr, 7u)) {
        return 1u;
    }
    return 0u;
}

u32 getLinkedActorVec3OrSelfPos_027df7c0(u8* self, u8* outVec) {
    u8* const target = callPtr(0x0378af4cu, readPtr(self + 0x00u));
    if (!checkActorRtti(target, {0x10485cd8u, 0x10485cdcu, 0x10134e88u})) {
        if (outVec != nullptr) {
            callVoid(0x03c6fdb4u, readPtr(self + 0x00u) + 0x1f8u, guestPtr(0x10549df4u), outVec);
        }
        return 1u;
    }

    u8* const sub = callPtr(0x02c19788u, target);
    if (sub == nullptr) {
        return 0u;
    }
    if (outVec != nullptr) {
        const u8* const vec = callPtr(0x02b62a40u, sub);
        writeU32(outVec + 0x00u, readU32(vec + 0x00u));
        writeU32(outVec + 0x04u, readU32(vec + 0x04u));
        writeU32(outVec + 0x08u, readU32(vec + 0x08u));
    }
    return 1u;
}

void updateTrackedEffectIntensity_020eafcc(u8* self) {
    u8* link = readPtr(self + 0x40u);
    u32 gen = readU32(self + 0x44u);
    if (link == nullptr || readU32(link + 0x0cu) != gen) {
        callVoid(0x020ead68u, self);
        link = readPtr(self + 0x40u);
        if (link == nullptr) {
            return;
        }
        gen = readU32(self + 0x44u);
    }

    if (readU32(link + 0x0cu) != gen) {
        return;
    }

    u8* const objA = callPtr(0x03b8f1e0u, link);
    if (objA == nullptr) {
        return;
    }

    u8* const resB = callPtr(0x03baa330u, objA + 0x34u);
    if (resB == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> handleBuf;
    const u64 handleVal = callU64(0x03bad988u, resB);
    writeU64(handleBuf.ptr()->data(), handleVal);

    u8* const item = callPtr(0x03baa330u, handleBuf.ptr()->data());
    if (item == nullptr) {
        return;
    }

    if (readS32(item + 0x04u) < 3) {
        callVoid(0x03bad5f0u, item, readGuestF32(0x1001d4c0u));
    }

    u8* const sub = readPtr(item + 0xd4u);
    if (checkObjRtti(sub, {0x104876dcu, 0x104876d8u, 0x1001d41cu})) {
        callVoid(0x03bd79d4u, sub, readGuestF32(0x1001d4c4u));
    }
}

u32 resolveHandleSlotAndQuery_024777f4(u8* self, const u8* handleSlot) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100bf3dcu});
    const u32 res = callU32(0x0247742cu, self, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

u8* getSlotTransceiverId_02a39080(const u8* self, u32 idx) {
    const u8* handleSlot = self + 0x04u;
    if (idx < 3u) {
        handleSlot += idx * 0x1cu;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x10188cbcu});
    u8* const res = callPtr(0x030e0414u, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

bool checkHeightAboveRayHit_023bddb4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> hitPosBuf;
    u8* const hitPos = hitPosBuf.ptr()->data();
    callVoid(0x0379864cu, readPtr(self + 0x00u), hitPos);

    u8* const actor = readPtr(self + 0x00u);
    botw::GuestLocal<std::array<u8, 0x0cu>> actorPosBuf;
    u8* const actorPos = actorPosBuf.ptr()->data();
    copyActorPos(actorPos, actor);
    const f32 actorY = readF32(actorPos + 0x04u);

    const u32 isTargetType =
        checkActorRtti(actor, {0x10487aa4u, 0x10487aa0u, 0x100a02d8u}) ? 1u : 0u;
    const u32 inRange = (isTargetType != 0u && (readU32(actor + 0xedcu) - 4u) < 4u) ? 1u : 0u;

    const u32 hit = callU32(0x02486054u, readPtr(self + 0x00u), hitPos, actorPos,
                            readPtr(self + 0xe8u), readPtr(self + 0xecu), inRange);
    if ((hit & 0xffu) != 1u) {
        const f32 dy =
            readF32(readPtr(self + 0xecu) + 0x04u) - readF32(readPtr(self + 0xe8u) + 0x04u);
        return actorY < (dy + readF32(hitPos + 0x04u));
    }
    return false;
}

u32 handleActorMessageDispatch_02001648(u8* self, u8* msg) {
    const u8* const msgTypePtr = callPtr(readU32(readPtr(msg + 0x00u) + 0x24u), msg);
    const u32 msgId = readU32(msgTypePtr);

    if (msgId == 0x08000035u) {
        const u8* const mgr = callPtr(0x03289108u, self);
        if (mgr != nullptr) {
            const u8* const sub = readPtr(mgr + 0x4fcu);
            if (readU32(mgr + 0xfcu) != 0u ||
                (sub != nullptr && ((readU32(sub) >> 0x11u) & 1u) != 0u)) {
                callVoid(0x0379770cu, self);
                return 1u;
            }
        }
    } else if (msgId == 0x080000b9u) {
        botw::GuestLocal<botw::be<u32>> valBuf;
        *valBuf.ptr() = callU32(0x02e178d4u, 0u);
        callVoid(0x0328b648u, self, valBuf.ptr());
        return 1u;
    } else if (msgId == 0x080000bau) {
        callVoid(0x0328b648u, self, self + 0x550u);
        return 1u;
    }

    return 0u;
}

void mergeLodStateInfo_02af010c(u8* self, u8* other) {
    if (checkObjRtti(other, {0x1048625cu, 0x10490298u, 0x101a88c0u})) {
        writeU32(self + 0x18u, readU32(self + 0x18u) | readU32(other + 0x18u));
        callVoid(0x02afaf4cu, self, other);
        if (readU32(self + 0x14u) == readU32(other + 0x14u) && readU8(other + 0x2cu) != 0u) {
            writeU8(self + 0x2cu, readU8(other + 0x2cu));
            writeU32(self + 0x1cu, readU32(other + 0x1cu));
            writeU32(self + 0x20u, readU32(other + 0x20u));
            writeU32(self + 0x24u, readU32(other + 0x24u));
            writeU32(self + 0x28u, readU32(other + 0x28u));
        }
        return;
    }

    callVoid(0x02afaf4cu, self, other);
}

f32 calcWeaponDurabilityScale_024a6700(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x74cu), actor) == 0u ||
        ((readU8(readPtr(self + 0x00u) + 0x888u) >> 3u) & 1u) == 0u) {
        return ppcS32BiasToF32(readU32(readPtr(self + 0x04u) + 0x168u), 0x100c4fe0u);
    }

    actor = readPtr(self + 0x00u);
    u8* const holder = readPtr(actor + 0x970u);
    s32 val = 0;
    if (holder != nullptr) {
        val = static_cast<s32>(callF32(0x024a29ecu, holder));
    }

    const s32 divVal = val / 13;
    const f32 scaled = ppcS32BiasToF32(static_cast<u32>(divVal), 0x100c4fe0u);
    const f32 selfVal = readF32(self + 0x0cu);
    if (static_cast<s32>(selfVal / scaled) == 1) {
        return selfVal;
    }
    return scaled;
}

u32 checkSandwormActionCondition_0239409c(u8* self) {
    if (readU8(self + 0x34u) == 0u &&
        (readU8(readPtr(self + 0x24u)) == 0u || callU32(0x03794838u, self, 0u, 0u) != 0u)) {
        if (readU8(readPtr(self + 0x28u)) != 0u) {
            u8* const actor = readPtr(self + 0x00u);
            if (checkActorRtti(actor, {0x10488d50u, 0x1048a3b0u, 0x100978e4u}) &&
                readGuestF32(0x100978f8u) <
                    std::fabs(readF32(actor + 0xf28u) - readF32(actor + 0xf28u))) {
                return 0u;
            }
        }
        if (callU32(0x02c1b6c0u, readPtr(self + 0x00u), 0u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u32 checkLinkedActorAlive_0294c8ac(const u8* handleSlot) {
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1016d4b4u});
    const u32 res = callU32(0x0202d224u, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

u8* getLinkedTransceiverId_02a22a60(u8* self, const u8* handleSlot) {
    (void)self;
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* const link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x10187a54u});
    u8* const res = callPtr(0x030e0414u, link);
    callVoid(0x031f9d70u, link, 2u);
    return res;
}

void setRigidBodyContactEnabled_024763a0(u8* actor, u32 enable) {
    botw::GuestLocal<std::array<u8, 8>> nameBuf;
    writeSafeString(nameBuf.ptr()->data(), 0x100bf710u);

    u8* const body = callPtr(0x03799dd4u, actor, nameBuf.ptr()->data());
    if (body == nullptr) {
        return;
    }

    u8* const other = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    const u32 inv = (enable ^ 1u) & 0xffu;
    if (other != nullptr) {
        callVoid(0x03198230u, other, inv);
    }
    callVoid(0x03198230u, body, inv);
    callVoid(0x031983c8u, body, 0u);

    const u32 flags = readU32(actor + 0xea4u);
    if (enable == 0u) {
        writeU32(actor + 0xea4u, flags & ~0x100u);
    } else {
        writeU32(actor + 0xea4u, flags | 0x100u);
    }

    const u32 bodyFlags = readU32(readPtr(body + 0x14u) + 0x19cu);
    if ((bodyFlags & 1u) != 0u && (readU8(body + 0x86u) & 1u) == 0u && enable == 0u) {
        callVoid(0x031968e4u, body);
    }
}

} // namespace uking

BOTW_EXPORT(0x02536a10, &uking::initRigidBodyAndCollisionMasks_02536a10);
BOTW_EXPORT(0x0274adc4, &uking::evalLinkedActorScore_0274adc4);
BOTW_EXPORT(0x02997104, &uking::updateTwinActorVisibility_02997104);
BOTW_EXPORT(0x028f9680, &uking::constructDualStringHolder_028f9680);
BOTW_EXPORT(0x02aeccac, &uking::calcLodLevel_02aeccac);
BOTW_EXPORT(0x02779e94, &uking::constructPairNameHolder_02779e94);
BOTW_EXPORT(0x026db140, &uking::checkAnyGlobalModeActive_026db140);
BOTW_EXPORT(0x027df7c0, &uking::getLinkedActorVec3OrSelfPos_027df7c0);
BOTW_EXPORT(0x020eafcc, &uking::updateTrackedEffectIntensity_020eafcc);
BOTW_EXPORT(0x024777f4, &uking::resolveHandleSlotAndQuery_024777f4);
BOTW_EXPORT(0x02a39080, &uking::getSlotTransceiverId_02a39080);
BOTW_EXPORT(0x023bddb4, &uking::checkHeightAboveRayHit_023bddb4);
BOTW_EXPORT(0x02001648, &uking::handleActorMessageDispatch_02001648);
BOTW_EXPORT(0x02af010c, &uking::mergeLodStateInfo_02af010c);
BOTW_EXPORT(0x024a6700, &uking::calcWeaponDurabilityScale_024a6700);
BOTW_EXPORT(0x0239409c, &uking::checkSandwormActionCondition_0239409c);
BOTW_EXPORT(0x0294c8ac, &uking::checkLinkedActorAlive_0294c8ac);
BOTW_EXPORT(0x02a22a60, &uking::getLinkedTransceiverId_02a22a60);
BOTW_EXPORT(0x024763a0, &uking::setRigidBodyContactEnabled_024763a0);
