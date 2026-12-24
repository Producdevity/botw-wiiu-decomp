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
[[maybe_unused]] constexpr u32 kZeroVec3Addr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kIdentityMtx34Addr = 0x10549864u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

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

[[maybe_unused]] inline u8* castActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkActorRtti(actor, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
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

[[maybe_unused]] inline u32 resolveActorBaseLinkStrict(u8* linkBuf, const u8* handleSlot,
                                                       const RttiEntry& rtti) {
    initActorBaseLink(linkBuf);
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    u32 ok = 0u;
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

[[maybe_unused]] inline void initArrowCheckArg(u8* argBuf, u8* strBuf, u32 keyAddr,
                                               u8* safeStrBuf) {
    writeSafeString(safeStrBuf, keyAddr);
    writeU32(argBuf + 0x00u, 0x1018e9e8u);
    writePtr(argBuf + 0x04u, strBuf);
    writeU32(argBuf + 0x08u, 0x0000ffffu);
    writeU32(argBuf + 0x0cu, 0x03392aa4u);
}

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 bufSize, u32 finalVtbl) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtable);
    writeU32(buf + 0x08u, bufSize);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(buf + 0x04u, finalVtbl);
}

} // namespace

namespace uking {

u32 forceRagdollOffFreezeInit_021df38c(u8* self, u8* heap) {
    static constexpr RttiEntry kFreezeDataRtti{0x10487b54u, 0x10488774u, 0x1004a078u};

    if (callU32(0x02231b00u, self, heap) == 0u) {
        return 0u;
    }

    u8* const slot = readPtr(self + 0x40u);
    writeU32(self + 0x44u, 0u);
    u8* obj = nullptr;
    if (slot == nullptr) {
        obj = readPtr(static_cast<const u8*>(nullptr));
    } else {
        u8* existing = readPtr(slot);
        if (existing == nullptr) {
            u8* const mem = callPtr(0x0308e5a0u, 0x84u, heap, 4u);
            if (mem != nullptr) {
                writeU32(mem + 0x00u, 0x1004a028u);
                u8* const inner = mem + 0x04u;
                callVoid(0x0312496cu, inner);
                writeU8(inner + 0x74u, 0u);
                writeU32(inner + 0x78u, 0u);
                writeU32(mem + 0x80u, 1u);
                writeU32(mem + 0x00u, 0x1004a058u);
                writePtr(slot, mem);
                writePtr(self + 0x44u, slot);
                obj = readPtr(slot);
            } else {
                obj = readPtr(readPtr(self + 0x44u));
            }
        } else {
            const u8* rttiSlot = getRttiSlot(kFreezeDataRtti);
            if (callU32(readU32(readPtr(existing) + 0x0cu), existing, rttiSlot) == 0u) {
                existing = nullptr;
            }
            if (existing != nullptr) {
                writeU32(existing + 0x80u, readU32(existing + 0x80u) + 1u);
                writePtr(self + 0x44u, slot);
                obj = readPtr(slot);
            } else {
                obj = readPtr(readPtr(self + 0x44u));
            }
        }
    }

    const u8* rttiSlot = getRttiSlot(kFreezeDataRtti);
    if (obj == nullptr || callU32(readU32(readPtr(obj) + 0x0cu), obj, rttiSlot) == 0u) {
        obj = nullptr;
    }

    if (obj != nullptr) {
        u8* const sub = obj + 0x04u;
        if ((readU8(sub + 0x74u) & 1u) == 0u) {
            botw::GuestLocal<std::array<u8, 8>> keyStr;
            writeSafeString(keyStr.ptr()->data(), 0x1004a088u);
            callVoid(0x03124a4cu, sub, keyStr.ptr()->data());
            callVoid(0x03c6fe5cu, guestPtr(kIdentityMtx34Addr), sub + 0x38u);
            writeU32(sub + 0x78u, 0u);
            writeU8(sub + 0x74u, static_cast<u8>(readU8(sub + 0x74u) | 1u));
        }
    }
    return 1u;
}

void startWaitAndChangeAnim_0272770c(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1011e444u};
    static constexpr RttiEntry kPlayerRtti{0x10487aa4u, 0x10487aa0u, 0x1011e454u};

    callVoid(0x027276f0u, self);

    u8* const enemy = castActorRtti(readPtr(self), kEnemyRtti);
    if (enemy != nullptr && readU32(enemy + 0xa18u) != 4u) {
        writeU32(enemy + 0xa18u, 4u);
        if (readU8(readPtr(self + 0x24u)) != 0u) {
            const s32 id = readS32(readPtr(self + 0x20u));
            u8* soundHandle = nullptr;
            if (id == -1) {
                soundHandle = callPtr(0x0351a350u);
            } else {
                botw::GuestLocal<std::array<u8, 4>> idBuf;
                writeS32(idBuf.ptr()->data(), id);
                soundHandle = callPtr(0x0351a11cu, idBuf.ptr()->data());
            }
            if (soundHandle != nullptr) {
                callVoid(0x0351c8ecu, soundHandle);
            }
        }
    }

    u8* const actor = castActorRtti(readPtr(self), kPlayerRtti);
    if (actor != nullptr) {
        u8* const sub4fc = readPtr(actor + 0x4fcu);
        if (readU32(actor + 0xfcu) == 0u &&
            (sub4fc == nullptr || ((readU32(sub4fc) >> 0x11u) & 1u) == 0u)) {
            if (readU8(actor + 0xee8u) != 0u) {
                callVoid(0x02b59960u, actor + 0x1918u, readGuestF32(0x1011e468u));
                writeU8(actor + 0xee8u, 0u);
            } else {
                writeU8(actor + 0x191cu, 1u);
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x688>> strArrayBuf;
    u8* const arr = strArrayBuf.ptr()->data();
    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x027285ccu);
    writeU32(arr + 0x680u, 0u);

    botw::GuestLocal<std::array<u8, 8>> suffixStr;
    writeSafeString(suffixStr.ptr()->data(), 0x1011e494u);
    u8* const baseName = callPtr(0x02b62a40u);
    callVoid(0x030ec7dcu, arr, baseName, suffixStr.ptr()->data(), 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1011e4a0u), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x02728668u, 0u, 0u);
}

void rideHorseEnter_0238b024(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10096440u};

    u8* const selfActor = readPtr(self);
    u8* const mountState = callPtr(readU32(readPtr(selfActor + 0xe8u) + 0x414u), selfActor);
    if (mountState == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }
    if ((readU16(mountState + 0x18u) & 1u) != 0u) {
        callVoid(0x030ea2ccu, self);
        return;
    }

    u8* const handleSlot = readPtr(self + 0x30u);
    if (callU32(0x0378da88u, handleSlot) == 0u) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
    if (callU32(0x032eee7cu, linkBuf.ptr()->data()) != 0u) {
        u8* const horse = callPtr(0x030e13c4u, linkBuf.ptr()->data());
        if (horse != nullptr) {
            const u32 canRide = callU32(0x0331e228u, horse + 0x100u);
            writeU8(self + 0x11cu, static_cast<u8>(canRide));
            if (canRide != 0u) {
                u8* const evtCtrl = callPtr(0x037966a8u, readPtr(self));
                if (evtCtrl != nullptr) {
                    botw::GuestLocal<std::array<u8, 4>> rideMode;
                    writeU32(rideMode.ptr()->data(), 4u);
                    callVoid(0x0344ba94u, evtCtrl, rideMode.ptr()->data());
                    callVoid(0x02b7f998u, self + 0x38u, readPtr(self));
                    callVoid(0x0238b000u, self);
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return;
                }
            }
        }
    }

    callVoid(0x030ea2e0u, self);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void releaseTwoActorHandles_0201e444(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};

    botw::GuestLocal<std::array<u8, 12>> linkA;
    if (readS32(self + 0xc20u) == -1) {
        initActorBaseLink(linkA.ptr()->data());
        callVoid(0x031f9dc0u, linkA.ptr()->data(), 0u);
    } else {
        const u32 ok =
            resolveActorBaseLinkStrict(linkA.ptr()->data(), self + 0xc1cu, kActorBaseRtti);
        if (ok != 0u) {
            callVoid(0x030e0984u, linkA.ptr()->data(), 0u);
        }
    }
    callVoid(0x0378da14u, self + 0xc1cu);

    botw::GuestLocal<std::array<u8, 12>> linkB;
    if (readS32(self + 0xbdcu) == -1) {
        initActorBaseLink(linkB.ptr()->data());
        callVoid(0x031f9dc0u, linkB.ptr()->data(), 0u);
    } else {
        const u32 ok =
            resolveActorBaseLinkStrict(linkB.ptr()->data(), self + 0xbd8u, kActorBaseRtti);
        if (ok != 0u) {
            callVoid(0x030e0984u, linkB.ptr()->data(), 0u);
        }
    }
    callVoid(0x0378da14u, self + 0xbd8u);

    callVoid(0x031f9d70u, linkB.ptr()->data(), 2u);
    callVoid(0x031f9d70u, linkA.ptr()->data(), 2u);
}

void cleanupActorAndLinks_0201ece8(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};

    callVoid(0x0379bda8u, self);
    if (readPtr(self + 0xc28u) != nullptr) {
        callVoid(0x032e35d4u, readPtr(self + 0xc28u));
    }

    botw::GuestLocal<std::array<u8, 12>> linkA;
    if (readS32(self + 0xc20u) == -1) {
        initActorBaseLink(linkA.ptr()->data());
        callVoid(0x031f9dc0u, linkA.ptr()->data(), 0u);
    } else {
        const u32 ok =
            resolveActorBaseLinkStrict(linkA.ptr()->data(), self + 0xc1cu, kActorBaseRtti);
        if (ok != 0u) {
            callVoid(0x030e0bd0u, linkA.ptr()->data(), 0u);
        }
    }

    botw::GuestLocal<std::array<u8, 12>> linkB;
    if (readS32(self + 0xbdcu) == -1) {
        initActorBaseLink(linkB.ptr()->data());
        callVoid(0x031f9dc0u, linkB.ptr()->data(), 0u);
    } else {
        const u32 ok =
            resolveActorBaseLinkStrict(linkB.ptr()->data(), self + 0xbd8u, kActorBaseRtti);
        if (ok != 0u) {
            callVoid(0x030e0bd0u, linkB.ptr()->data(), 0u);
        }
    }

    callVoid(0x031f9d70u, linkB.ptr()->data(), 2u);
    callVoid(0x031f9d70u, linkA.ptr()->data(), 2u);
}

void startActorSoundTrigger_02ae25f8(u8* self, u32 forceFlag) {
    u8* const actor = readPtr(self + 0x04u);
    if (callU32(0x02ae0e1cu, self) == 0u) {
        return;
    }

    u8* const info = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    if (info == nullptr || readU8(info + 0x88u) != 2u) {
        writeU16(self + 0x1cu, 0u);
        writeU16(self + 0x1eu, 3u);
    } else {
        writeU32(self + 0x1cu, static_cast<u32>(readU8(info + 0x14au)));
    }

    if (callU32(0x02ae0bbcu, self) != 0u) {
        botw::GuestLocal<std::array<u8, 0x14>> reqBuf;
        u8* const req = reqBuf.ptr()->data();
        writeU32(req + 0x00u, 2u);
        writeU32(req + 0x04u, 0u);
        writeU32(req + 0x08u, 0u);
        writeU32(req + 0x0cu, 0u);
        writeU32(req + 0x10u, 0xffffffffu);
        writeU32(req + 0x04u, callU32(readU32(readPtr(actor + 0xe8u) + 0xf4u), actor));
        writeU32(req + 0x0cu, readU32(req + 0x0cu) | 2u);
        callVoid(0x02af8df4u, self, req);
    } else {
        const u32 rawA = callU32(0x02ae146cu, self);
        writeF32(self + 0x14u, ppcS32BiasToF32(rawA, 0x101a8640u));
        if ((readU16(self) & 4u) == 0u) {
            const u32 rawB = callU32(0x02ae0b88u, self);
            writeF32(self + 0x18u, ppcS32BiasToF32(rawB, 0x101a8640u));
        }

        botw::GuestLocal<std::array<u8, 12>> queryBuf;
        writeU32(queryBuf.ptr()->data() + 0x00u, 0u);
        writeU32(queryBuf.ptr()->data() + 0x04u, 0u);
        writeU32(queryBuf.ptr()->data() + 0x08u, 0xffffffffu);
        if (callU32(0x02ae12b4u, self, queryBuf.ptr()->data(), 2u) == 0u) {
            const s32 count = static_cast<s32>(callU32(0x02ae10f8u, self));
            if (0 < count) {
                botw::GuestLocal<std::array<u8, 0x14>> reqBuf;
                u8* const req = reqBuf.ptr()->data();
                writeU32(req + 0x00u, 2u);
                writeU32(req + 0x04u, 0u);
                writeU32(req + 0x08u, 0u);
                writeU32(req + 0x0cu, 0u);
                writeU32(req + 0x10u, 0xffffffffu);
                if (callU32(0x02ae0bbcu, self) != 0u) {
                    writeU32(req + 0x0cu, readU32(req + 0x0cu) | 2u);
                }
                if (forceFlag != 0u) {
                    writeU32(req + 0x0cu, readU32(req + 0x0cu) | 0x40u);
                }
                callVoid(0x02af8df4u, self, req);
            }
        }
    }

    writeU16(self, static_cast<u16>(readU16(self) | 4u));
}

void switchTimerCalc_02915fa4(u8* self) {
    u8* const actor = readPtr(self);
    callVoid(readU32(readPtr(self + 0x0cu) + 0xd4u), self);
    callVoid(readU32(readPtr(actor + 0xe8u) + 0x35cu), actor);

    if (callU32(0x0339a0e0u, actor) != 0u && callU32(0x0339a0d0u, actor) == 0u) {
        writeU32(self + 0x24u, readGuestU32(0x10163be0u));
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        writeSafeString(keyStr.ptr()->data(), 0x10163c14u);
        if (callU32(0x037b82e8u, self, keyStr.ptr()->data()) == 1u) {
            return;
        }
    } else {
        u8* const globalMgr = readGuestPtr(0x1047c258u);
        const u32 coreId = callU32(kOSGetCoreIdAddr);
        const u32 idx = readGuestU32(0x1054aba0u + coreId * 4u);
        u8* table = globalMgr + 0xc0u;
        if (idx < 3u) {
            table += idx * 4u;
        }

        const f32 curVal = readF32(readPtr(self + 0x20u));
        const f32 maxVal = readF32(readPtr(table));
        if ((callU32(0x02034490u, self + 0x24u, curVal, maxVal) & 0xffu) == 0u) {
            return;
        }

        botw::GuestLocal<std::array<u8, 8>> keyStrA;
        botw::GuestLocal<std::array<u8, 8>> keyStrB;
        writeSafeString(keyStrA.ptr()->data(), 0x10163c24u);
        bool matched = callU32(0x037b82e8u, self, keyStrA.ptr()->data()) != 0u;
        if (!matched) {
            writeSafeString(keyStrB.ptr()->data(), 0x10163c14u);
            matched = callU32(0x037b82e8u, self, keyStrB.ptr()->data()) != 0u;
        }
        if (matched) {
            callVoid(0x02915f88u, self);
            return;
        }

        botw::GuestLocal<std::array<u8, 8>> keyStrC;
        botw::GuestLocal<std::array<u8, 8>> keyStrD;
        writeSafeString(keyStrC.ptr()->data(), 0x10163c34u);
        matched = callU32(0x037b82e8u, self, keyStrC.ptr()->data()) != 0u;
        if (!matched) {
            writeSafeString(keyStrD.ptr()->data(), 0x10163c1cu);
            matched = callU32(0x037b82e8u, self, keyStrD.ptr()->data()) != 0u;
        }
        if (!matched) {
            return;
        }
    }

    callVoid(0x02915f6cu, self);
}

void forkCatchWeaponCalc_021f8d48(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1004faa4u};
    static constexpr RttiEntry kWeaponRtti{0x10486440u, 0x104864a4u, 0x1004fac4u};

    u8* const animCtrl = readPtr(readPtr(self) + 0x394u);
    if (animCtrl == nullptr) {
        return;
    }

    u8* const target =
        castActorRtti(callPtr(0x0378de50u, readPtr(self + 0x18u), 0u, 0u), kActorBaseRtti);

    botw::GuestLocal<std::array<u8, 8>> triggerArg;
    writeU32(triggerArg.ptr()->data() + 0x00u, readGuestU32(0x1004fa6cu));
    writeU32(triggerArg.ptr()->data() + 0x04u, readGuestU32(0x1004fa70u));
    if (callU32(0x0370f324u, animCtrl, 0x45u, 0u, 0u, 0u, triggerArg.ptr()->data(), 1u) == 0u) {
        return;
    }

    if (target != nullptr && readU8(target + 0x54u) != 2u) {
        u8* const weapon = castActorRtti(target, kWeaponRtti);
        if (weapon != nullptr) {
            const f32 dist = readGuestF32(0x1004fad4u);
            const f32 angle = readGuestF32(0x1004fad8u);
            if (callU32(0x0295545cu, readPtr(self + 0x18u), readPtr(self), dist, dist, angle) ==
                    0u &&
                callU32(0x0294dd98u, readPtr(self), weapon, readU32(readPtr(self + 0x10u))) != 0u) {
                callVoid(0x030ea2ccu, self);
                return;
            }
        }
    }

    if (readU8(readPtr(self + 0x14u)) != 0u) {
        callVoid(0x030ea2ccu, self);
        return;
    }
    callVoid(0x030ea2e0u, self);
}

u32 checkLinkedSlotReady_027e665c(u8* self) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x10136668u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10136638u};

    u8* const owner = castActorRtti(readPtr(self), kOwnerRtti);
    if (owner == nullptr) {
        return 0u;
    }

    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, self + 0x20u);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    u32 result = 1u;
    if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr &&
        callU32(0x030e0f04u, linkBuf.ptr()->data()) == 0u) {
        result = 0u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result & 0xffu;
}

u32 isLinkedActorValid_02648924(u8* self) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x100ff060u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100ff020u};

    u8* const owner = castActorRtti(readPtr(self), kOwnerRtti);
    if (owner == nullptr) {
        return 0u;
    }

    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, self + 0x44u);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    u32 result = 0u;
    if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr &&
        callU32(0x030e0f04u, linkBuf.ptr()->data()) != 0u) {
        result = 1u;
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

u32 checkInventorySlotValid_0273cf04(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101215c0u};

    if (callU32(0x0273ce24u, self) == 0u) {
        return 0u;
    }
    u8* const selfActor = readPtr(self);
    u8* const map = callPtr(readU32(readPtr(selfActor + 0xe8u) + 0x32cu), selfActor);
    if (map == nullptr) {
        return 0u;
    }

    u8* const slot = callPtr(0x031271f0u, map, self + 0x4cu);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    if (readS32(slot + 0x04u) == -1) {
        initActorBaseLink(linkBuf.ptr()->data());
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    const u32 ok = resolveActorBaseLinkStrict(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    u32 result = 0u;
    if (ok != 0u) {
        result = callU32(0x030e0f04u, linkBuf.ptr()->data());
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

void deleteNamedLinkedActor_028b0eec(u8* self) {
    static constexpr RttiEntry kOwnerRtti{0x10487aa4u, 0x10487aa0u, 0x10155428u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101553c8u};

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), callU32(0x028af9f0u, self));

    u8* const owner = castActorRtti(readPtr(self), kOwnerRtti);
    if (owner == nullptr) {
        return;
    }
    u8* const slotCheck = callPtr(0x031271f0u, owner + 0xbf0u, keyStr.ptr()->data());
    if (callU32(0x0378da88u, slotCheck) == 0u) {
        return;
    }

    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, keyStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    if (callU32(0x030e0f04u, linkBuf.ptr()->data()) != 0u) {
        callVoid(0x030e0c88u, linkBuf.ptr()->data(), 0u);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void clearAndUnregisterLinkedActor_02662408(u8* self) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x101036a8u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10103658u};

    u8* const owner = castActorRtti(readPtr(self), kOwnerRtti);
    if (owner == nullptr) {
        return;
    }

    u8* const keyPtr = self + 0x160u;
    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, keyPtr);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
    callVoid(0x03126cb0u, owner + 0xbf0u, keyPtr);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void clearAndUnregisterNamedLink_026608a4(u8* self) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x10103368u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101032c8u};

    u8* const owner = castActorRtti(readPtr(self), kOwnerRtti);
    if (owner == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x101033a0u);
    u8* const slot = callPtr(0x031271f0u, owner + 0xbf0u, keyStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
    writeSafeString(keyStr.ptr()->data(), 0x101033a0u);
    callVoid(0x03126cb0u, owner + 0xbf0u, keyStr.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u8* getLinkedActorPos_0294eb44(u8* actor) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x1016d5bcu};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1016d4b4u};

    if (castActorRtti(actor, kOwnerRtti) == nullptr) {
        return guestPtr(kZeroVec3Addr);
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), actor + 0x844u, kActorBaseRtti);
    u8* const pos = callPtr(0x030e4334u, linkBuf.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return pos;
}

u32 getLinkedActorState_0294e49c(u8* actor) {
    static constexpr RttiEntry kOwnerRtti{0x104867bcu, 0x104867b8u, 0x1016d5bcu};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1016d4b4u};

    if (castActorRtti(actor, kOwnerRtti) == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), actor + 0x844u, kActorBaseRtti);
    const u32 state = callU32(0x030e63ccu, linkBuf.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return state;
}

void fromCDungeonToMainFieldEnter_0223301c(u8* self) {
    callVoid(0x021399ccu, self);
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x2cu), self) != 0u ||
        callU32(readU32(readPtr(self + 0x0cu) + 0x24u), self) != 0u) {
        return;
    }

    u8* const gameDataMgr = readGuestPtr(0x1046d3acu);
    if (((readU32(gameDataMgr + 0x175d0u) >> 5u) & 1u) != 0u) {
        callVoid(0x030ea2ccu, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x4c>> stageNameBuf;
    botw::GuestLocal<std::array<u8, 0x4c>> locatorNameBuf;
    u8* const stageName = stageNameBuf.ptr()->data();
    u8* const locatorName = locatorNameBuf.ptr()->data();
    initFixedSafeString(stageName, 0x40u, 0x1005d4e8u);
    initFixedSafeString(locatorName, 0x40u, 0x1005d4e8u);

    if (readGuestU8(0x10463ec5u) == 0u && readGuestU8(0x10463ec6u) != 0u) {
        callVoid(0x02c3e348u, readPtr(self + 0x24u), stageName, locatorName);
    } else {
        callVoid(0x02c3e08cu, readPtr(self + 0x24u), stageName, locatorName);
    }
    callVoid(0x02139db8u, self, stageName, locatorName);
}

void checkMountedActionTrigger_024f1408(u8* self, u8* outActive, u32 unusedA, u32 unusedB,
                                        const u8* statePtr, u8* outResult) {
    (void)unusedA;
    (void)unusedB;
    static constexpr RttiEntry kRiderRtti{0x1048624cu, 0x104864acu, 0x100ce458u};

    writeU8(self + 0x15u, 0u);
    if (readS32(outActive) <= 0 && readS32(outResult) == -1) {
        return;
    }

    u8* const rider = readPtr(self + 0x08u);
    const u8* rttiSlot = getRttiSlot(kRiderRtti);
    if (rider != nullptr &&
        callU32(readU32(readPtr(rider + 0x1cu) + 0x0cu), rider, rttiSlot) != 0u) {
        const u32 subState = callU32(readU32(readPtr(rider + 0x1cu) + 0x124u), rider);
        if (callU32(0x02b71f60u, subState) == 0u) {
            botw::GuestLocal<std::array<u8, 8>> triggerArg;
            writeU32(triggerArg.ptr()->data() + 0x00u, readGuestU32(0x100ce3b8u));
            writeU32(triggerArg.ptr()->data() + 0x04u, readGuestU32(0x100ce3bcu));
            u8* const animCtrl = readPtr(readPtr(rider + 0x08u) + 0x394u);
            if (callU32(0x0370f324u, animCtrl, 0x0eu, 0u, 0u, 0u, triggerArg.ptr()->data(), 1u) !=
                0u) {
                writeU32(outActive, 0u);
                if (readU32(statePtr) == 4u) {
                    writeU32(outActive, 0u);
                    writeS32(outResult, -1);
                    writeU8(self + 0x14u, 1u);
                    return;
                }
                writeU32(outResult, 0x0cu);
                if (readU32(statePtr) == 3u) {
                    writeU8(self + 0x15u, 1u);
                }
                return;
            }
        }
    }

    writeU32(outResult, 0x0fu);
}

void updateMountPassengerCount_027a50f4(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1012f29cu};

    u8* const selfActor = readPtr(self);
    u8* const mountState = callPtr(readU32(readPtr(selfActor + 0xe8u) + 0x414u), selfActor);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    if (readS32(mountState + 0x0cu) == -1) {
        initActorBaseLink(linkBuf.ptr()->data());
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    const u32 ok =
        resolveActorBaseLinkStrict(linkBuf.ptr()->data(), mountState + 0x08u, kActorBaseRtti);
    if (ok != 0u) {
        const s32 count = static_cast<s32>(callU32(0x030e7b28u, linkBuf.ptr()->data()));
        if (count < 3) {
            callVoid(0x0339bf38u, readPtr(self));
        } else {
            callVoid(0x0339c020u, readPtr(self), 0u);
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return;
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

f32 getMountSpeedMultiplier_02ae7a74(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101a87a0u};

    u8* const handleSlot = callPtr(readU32(readPtr(self + 0x1cu) + 0x12cu), self);
    if (callU32(0x0378da88u, handleSlot) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
        const bool match = callU32(0x024b3564u, linkBuf.ptr()->data()) != 0u ||
                           callU32(0x02b71c84u, linkBuf.ptr()->data(), 1u) != 0u;
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        if (match) {
            return readGuestF32(0x101a8930u);
        }
    }
    return readGuestF32(0x101a8910u);
}

void updateLinkedEquipState_024afd4c(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c4bf8u};

    u8* const equipComp = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    if (equipComp == nullptr) {
        return;
    }

    callVoid(0x03197fb8u, equipComp, 0u);
    if (callU32(0x0378da88u, actor + 0x610u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), actor + 0x610u, kActorBaseRtti);
    if (callU32(0x030e0790u, linkBuf.ptr()->data(), 0xf97d1393u) != 0u) {
        callVoid(0x03197fb8u, equipComp, 1u);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void registerNamedLinkedTarget_026612b8(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101032c8u};

    u8* const selfActor = readPtr(self);
    u8* const map = callPtr(readU32(readPtr(selfActor + 0xe8u) + 0x32cu), selfActor);
    if (map == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x101033a0u);
    u8* const slot = callPtr(0x031271f0u, map, keyStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    resolveActorBaseLink(linkBuf.ptr()->data(), slot, kActorBaseRtti);
    if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr) {
        u8* const target = callPtr(0x030e0414u, linkBuf.ptr()->data());
        callVoid(0x02b38984u, self + 0x208u, target, 1u);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

} // namespace uking

BOTW_EXPORT(0x021df38c, &uking::forceRagdollOffFreezeInit_021df38c);
BOTW_EXPORT(0x0272770c, &uking::startWaitAndChangeAnim_0272770c);
BOTW_EXPORT(0x0238b024, &uking::rideHorseEnter_0238b024);
BOTW_EXPORT(0x0201e444, &uking::releaseTwoActorHandles_0201e444);
BOTW_EXPORT(0x0201ece8, &uking::cleanupActorAndLinks_0201ece8);
BOTW_EXPORT(0x02ae25f8, &uking::startActorSoundTrigger_02ae25f8);
BOTW_EXPORT(0x02915fa4, &uking::switchTimerCalc_02915fa4);
BOTW_EXPORT(0x021f8d48, &uking::forkCatchWeaponCalc_021f8d48);
BOTW_EXPORT(0x027e665c, &uking::checkLinkedSlotReady_027e665c);
BOTW_EXPORT(0x02648924, &uking::isLinkedActorValid_02648924);
BOTW_EXPORT(0x0273cf04, &uking::checkInventorySlotValid_0273cf04);
BOTW_EXPORT(0x028b0eec, &uking::deleteNamedLinkedActor_028b0eec);
BOTW_EXPORT(0x02662408, &uking::clearAndUnregisterLinkedActor_02662408);
BOTW_EXPORT(0x026608a4, &uking::clearAndUnregisterNamedLink_026608a4);
BOTW_EXPORT(0x0294eb44, &uking::getLinkedActorPos_0294eb44);
BOTW_EXPORT(0x0294e49c, &uking::getLinkedActorState_0294e49c);
BOTW_EXPORT(0x0223301c, &uking::fromCDungeonToMainFieldEnter_0223301c);
BOTW_EXPORT(0x024f1408, &uking::checkMountedActionTrigger_024f1408);
BOTW_EXPORT(0x027a50f4, &uking::updateMountPassengerCount_027a50f4);
BOTW_EXPORT(0x02ae7a74, &uking::getMountSpeedMultiplier_02ae7a74);
BOTW_EXPORT(0x024afd4c, &uking::updateLinkedEquipState_024afd4c);
BOTW_EXPORT(0x026612b8, &uking::registerNamedLinkedTarget_026612b8);
