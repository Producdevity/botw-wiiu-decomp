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

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return ptr != nullptr ? 1u : 0u;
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

[[maybe_unused]] inline bool checkVptrRtti(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + vptrOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkVptrRtti(actor, 0xe8u, rtti);
}

[[maybe_unused]] inline u8* castActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkActorRtti(actor, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline u8* castVptrRtti(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    return checkVptrRtti(obj, vptrOff, rtti) ? obj : nullptr;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline bool isAiActionActive(u8* aiObj, u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 8>> nameStr;
    writeSafeString(nameStr.ptr()->data(), nameAddr);
    return callU32(0x037b82e8u, aiObj, nameStr.ptr()->data()) != 0u;
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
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

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline u32 mulhwu(u32 a, u32 b) {
    return static_cast<u32>((static_cast<u64>(a) * static_cast<u64>(b)) >> 32u);
}

} // namespace

namespace uking {

void siteBossBowRootCalc_028b0c54(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10487aa4u, 0x10487aa0u, 0x10155428u};

    callVoid(0x028c5f84u, self);

    bool actionActive = false;
    if (callPtr(readU32(readPtr(self + 0x0cu) + 0xd4u), self) != nullptr) {
        if (isAiActionActive(self, 0x10155540u)) {
            actionActive = true;
        }
    }

    if (actionActive) {
        writeU8(self + 0xa8u, 1u);
        callVoid(0x02476efcu, readPtr(self + 0x00u), 1u, 1u);
        return;
    }

    const u32 state = readU32(self + 0xa4u);
    if (state == 0u) {
        u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
        if (actor != nullptr) {
            if (toGuestAddr(actor) + 0xf04u != 0u) {
                u8* const comp = actor + 0xf04u;
                callVoid(0x02a207e4u, comp, 0u);
                callVoid(0x02a207e4u, comp, 1u);
                callVoid(0x02a207e4u, comp, 2u);
                callVoid(0x02a207e4u, comp, 3u);
                callVoid(0x02a1e11cu, comp, 0u, 0u);
                callVoid(0x02a1e11cu, comp, 0u, 1u);
                callVoid(0x02a1e11cu, comp, 0u, 2u);
                callVoid(0x02a1e11cu, comp, 0u, 3u);
            }
            if (((readU32(actor + 0xf00u) >> 8u) & 1u) == 0u) {
                writeU32(actor + 0xf00u, readU32(actor + 0xf00u) | 0x20000u);
            }
        }
        writeU32(self + 0xa4u, 1u);
        return;
    }

    if (state == 1u) {
        u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
        if (actor != nullptr) {
            if (toGuestAddr(actor) + 0xf04u != 0u) {
                u8* const comp = actor + 0xf04u;
                callVoid(0x02a1e11cu, comp, 0u, 0u);
                callVoid(0x02a1e11cu, comp, 0u, 1u);
                callVoid(0x02a1e11cu, comp, 0u, 2u);
                callVoid(0x02a1e11cu, comp, 0u, 3u);
            }
            if (((readU32(actor + 0xf00u) >> 8u) & 1u) == 0u) {
                writeU32(actor + 0xf00u, readU32(actor + 0xf00u) | 0x20000u);
            }
        }
        writeU32(self + 0xa4u, 2u);
    }
}

void spawnEffectByActorLink_02157c24(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10485cd8u, 0x10485cdcu, 0x10030324u};

    u8* const actor = readPtr(self + 0x00u);
    u8* const handleSlot = callPtr(0x031f6990u, actor);
    if (callU32(0x0378db34u, handleSlot) == 0u) {
        return;
    }

    u8* const effectObj = callPtr(0x0339d56cu, actor, self + 0x18u, self + 0x10u);
    if (effectObj == nullptr) {
        botw::GuestLocal<std::array<u8, 0x90>> strStorage;
        u8* const bufStr = strStorage.ptr()->data();
        writePtr(bufStr + 0x00u, bufStr + 0x0cu);
        writeU32(bufStr + 0x04u, kBufferedSafeStringVtable);
        writeU32(bufStr + 0x08u, 0x80u);
        callVoid(0x030b0fbcu, bufStr);

        const u8 emptyChar = readGuestU8(kEmptyStringAddr);
        writeU8(readPtr(bufStr + 0x00u), emptyChar);
        writeU32(bufStr + 0x04u, 0x100302ecu);

        callVoid(readU32(readPtr(self + 0x1cu) + 0x1cu), self + 0x18u);
        callVoid(0x030b0f34u, bufStr, guestPtr(0x10030350u), readPtr(self + 0x18u));

        if (readU8(readPtr(self + 0x10u)) != emptyChar) {
            callVoid(readU32(readPtr(self + 0x14u) + 0x1cu), self + 0x10u);
            callVoid(0x030b0f34u, bufStr, guestPtr(0x10030354u), readPtr(self + 0x10u));
        }

        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        initActorBaseLink(linkBuf.ptr()->data());
        resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorRtti);
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> vecBuf;
    writeU32(vecBuf.ptr()->data() + 0x00u, readU32(effectObj + 0x38u));
    writeU32(vecBuf.ptr()->data() + 0x04u, readU32(effectObj + 0x3cu));
    writeU32(vecBuf.ptr()->data() + 0x08u, readU32(effectObj + 0x40u));

    callVoid(0x02e1a4e0u, vecBuf.ptr()->data(), 0u);
    callVoid(0x031380f0u, vecBuf.ptr()->data(), effectObj);
    const f32 scaledY = readF32(vecBuf.ptr()->data() + 0x04u) * readGuestF32(0x1003034cu);
    callVoid(0x02e1a500u, scaledY, 0u);
}

void sendTaggedMessageByName_0217edc8(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10037ac8u};
    static constexpr RttiEntry kSelfActorRtti{0x104867bcu, 0x104867b8u, 0x10037b08u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kSelfActorRtti);
    if (actor == nullptr) {
        return;
    }

    callVoid(readU32(readPtr(self + 0x50u) + 0x1cu), self + 0x4cu);
    botw::GuestLocal<std::array<u8, 8>> tagStr;
    writeSafeString(tagStr.ptr()->data(), readU32(self + 0x4cu));

    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, tagStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);

    const f32 val = ppcS32BiasToF32(readU32(readPtr(self + 0x38u)), 0x10037b40u);
    callVoid(0x02006c10u, val, linkBuf.ptr()->data(), actor);
    callVoid(0x030e0e24u, linkBuf.ptr()->data(), actor + 0x1f8u, 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 fillCaptureSlotParams_0248440c(u8* self, u8* out0, u8* out1, u8* out2, u8* out3, u8* out4,
                                   u8* out5) {
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100c1ad0u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c1a70u};

    u8* const actor = castActorRtti(readPtr(self + 0x08u), kTargetRtti);
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x4ecu), actor) == 0u ||
        callU32(0x02c19940u, actor) == 0u) {
        return 0u;
    }

    u8* const slotObj = callPtr(0x02c19904u, actor, 0u);
    if (slotObj == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), slotObj + 0x34u, kActorBaseRtti);
    const u32 ok = callU32(0x02af708cu, linkBuf.ptr()->data(), 0u);

    if ((ok == 0u && (readU32(slotObj + 0x18u) & 1u) == 0u) ||
        callU32(0x0339488cu, slotObj + 0x34u, 0x51e73965u) != 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    writeU32(out0, readU32(self + 0x58u));
    writeU32(out1, 0u);
    writeU32(out2, 0u);
    writeU32(out3, 5u);
    writeU32(out4, 0x0fu);
    writeU32(out5, 1u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

u32 transferRiderAndResetSlot_023fc95c(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100a99c0u};

    u8* const handleSlot = readPtr(self + 0x18u);
    if (handleSlot == nullptr || callU32(0x0378dbbcu, handleSlot, 0u) != 0u) {
        return 0u;
    }

    u8* const actor = castActorRtti(callPtr(0x0378de50u, handleSlot, 0u, 0u), kActorBaseRtti);
    if (actor == nullptr) {
        return 0u;
    }

    u8* const targetSlot = actor + 0x4a8u;
    if (callU32(0x0378da88u, targetSlot) == 0u || callU32(0x0378dbbcu, targetSlot, 0u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
    if (callU32(0x030e0facu, linkBuf.ptr()->data()) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    callVoid(0x0378dc60u, self + 0x6cu, targetSlot);
    callVoid(0x0378dce8u, self + 0x24u, 0u, 0u);
    callVoid(readU32(readPtr(self + 0x38u) + 0x54u), self + 0x24u, self + 0x24u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

u32 checkNamedLinkedSlotReady_02530c8c(u8* self) {
    static constexpr RttiEntry kSelfActorRtti{0x104867bcu, 0x104867b8u, 0x100d7578u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100d7538u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kSelfActorRtti);
    if (actor == nullptr) {
        return 0u;
    }

    callVoid(readU32(readPtr(self + 0xb4u) + 0x1cu), self + 0xb0u);
    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), readU32(self + 0xb0u));

    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, keyStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);

    const u32 ready = callU32(0x030e0facu, linkBuf.ptr()->data());
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return ready;
}

u32 copyAvailableIndexedSlot_025f20fc(u8* self, u8* outHandle) {
    static constexpr RttiEntry kSelfActorRtti{0x104867bcu, 0x104867b8u, 0x100f21e4u};
    static constexpr RttiEntry kTargetRtti{0x10486440u, 0x104864a4u, 0x100f21c4u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kSelfActorRtti);
    if (actor == nullptr) {
        return 0u;
    }

    const u32 idx = readU32(readPtr(self + 0x20u));
    if (callU32(0x02018b70u, actor, idx) != 0u || callU32(0x02018c90u, actor, idx) != 0u) {
        return 0u;
    }

    u8* slot = readPtr(actor + 0x83cu);
    if (idx < readU32(actor + 0x838u)) {
        slot += idx * 0x0cu;
    }

    u8* const target = castActorRtti(callPtr(0x0378de50u, slot, 0u, 0u), kTargetRtti);
    if (castActorRtti(target, kTargetRtti) != nullptr && callU32(0x0249f2d0u, target) == 0u) {
        if (outHandle != nullptr) {
            u8* copySlot = readPtr(actor + 0x83cu);
            const u32 copyIdx = readU32(readPtr(self + 0x20u));
            if (copyIdx < readU32(actor + 0x838u)) {
                copySlot += copyIdx * 0x0cu;
            }
            callVoid(0x0378dc60u, outHandle, copySlot);
        }
        return 1u;
    }
    return 0u;
}

void updateHoldItemASCalc_0220d124(u8* self) {
    static constexpr RttiEntry kHeldActorRtti{0x10485cd8u, 0x10485cdcu, 0x100543acu};

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeU32(keyStr.ptr()->data() + 0x00u, readGuestU32(0x10054374u));
    writeU32(keyStr.ptr()->data() + 0x04u, readGuestU32(0x10054378u));

    if (callU32(0x0370f324u, readPtr(readPtr(self + 0x00u) + 0x394u), 0x45u, 0u, 0u, 0u,
                keyStr.ptr()->data(), 1u) != 0u) {
        writeU8(self + 0x18u, 1u);
        u8* const held = castActorRtti(callPtr(0x0378af4cu, readPtr(self + 0x00u)), kHeldActorRtti);
        if (held != nullptr && callU32(readU32(readPtr(self + 0x0cu) + 0x104u), self) != 0u) {
            callVoid(0x029517e8u, readPtr(self + 0x00u), held, readU32(readPtr(self + 0x10u)));
        } else {
            callVoid(0x0378b19cu, readPtr(self + 0x00u), 1u);
        }
    }

    if (callU32(0x03794838u, self, 0u, 0u) != 0u) {
        u8* const held = callPtr(0x0378af4cu, readPtr(self + 0x00u));
        if (held == nullptr) {
            if (readU8(readPtr(self + 0x14u)) == 0u) {
                callVoid(0x030ea2e0u, self);
                return;
            }
        } else {
            u8* const heldChecked =
                castActorRtti(callPtr(0x0378af4cu, readPtr(self + 0x00u)), kHeldActorRtti);
            if (heldChecked != nullptr) {
                callVoid(0x02951a88u, heldChecked);
            }
        }
        callVoid(0x030ea2ccu, self);
    }
}

void equipActorAndRunSubEnter_024418b4(u8* self, u8* param2) {
    static constexpr RttiEntry kSelfActorRtti{0x10486330u, 0x10486334u, 0x100b6020u};
    static constexpr RttiEntry kEquipActorRtti{0x10486440u, 0x104864a4u, 0x100b6010u};

    u8* const actor = castActorRtti(readPtr(readPtr(self + 0x00u)), kSelfActorRtti);
    if (actor != nullptr) {
        const u32 slotIdx = readU32(readPtr(self + 0x0cu));
        u8* const slotTable = callPtr(readU32(readPtr(actor + 0xe8u) + 0x314u), actor);
        u8* const equipActor =
            castActorRtti(callPtr(0x033bccd8u, slotTable, slotIdx), kEquipActorRtti);
        if (equipActor != nullptr) {
            u8* const asCtrl = readPtr(readPtr(readPtr(self + 0x00u)) + 0x394u);
            u8* const equipName = callPtr(0x03798bf0u, equipActor);
            callVoid(0x0370ee34u, asCtrl, 0x2cu, equipName, 0u);

            u8* const targetActor = readPtr(readPtr(self + 0x00u));
            const u32 targetSlotIdx = readU32(readPtr(self + 0x0cu));

            botw::GuestLocal<std::array<u8, 0x40>> msgBuf;
            u8* const msg = msgBuf.ptr()->data();
            const f32 valA = readGuestF32(0x100b6030u);
            writeF32(msg + 0x08u, valA);
            writeF32(msg + 0x18u, valA);
            writeU32(msg + 0x00u, 0xffffffffu);
            writeF32(msg + 0x10u, valA);
            writeF32(msg + 0x14u, valA);
            writeF32(msg + 0x1cu, valA);
            writeU32(msg + 0x04u, 0u);
            writeF32(msg + 0x0cu, valA);
            callVoid(0x0378dca0u, msg + 0x20u);

            writeU32(msg + 0x3cu, 0u);
            const f32 valB = readGuestF32(0x100b6034u);
            writeU32(msg + 0x34u, 0xffffffffu);
            writeF32(msg + 0x2cu, valB);
            writeF32(msg + 0x30u, valB);
            writeU8(msg + 0x38u, 0u);
            writeU32(msg + 0x00u, 1u);

            callVoid(0x0294caa0u, targetActor, targetSlotIdx, msg);
            callVoid(0x0378da14u, msg + 0x20u);
        }
    }
    callVoid(0x02442014u, self, param2);
}

void triggerActorFinishEvent_029ab3f0(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1017812cu};

    u8* const actor = readPtr(self + 0x00u);
    callVoid(0x0339bd70u, actor);

    u8* const actorA = readPtr(self + 0x00u);
    u8* const nameStrA = callPtr(0x02c19610u);
    callVoid(readU32(readPtr(nameStrA + 0x04u) + 0x1cu), nameStrA);
    u8* const compA =
        callPtr(0x037a7f44u, actorA, readPtr(nameStrA + 0x00u), guestPtr(0x10178174u));
    if (compA != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> valBuf;
        writeU32(valBuf.ptr()->data(), 0x28u);
        callVoid(0x034878b0u, compA, valBuf.ptr()->data());
        writeU32(valBuf.ptr()->data(), 0x27u);
        callVoid(0x034878b0u, compA, valBuf.ptr()->data());
        writeU32(valBuf.ptr()->data(), 0x30u);
        callVoid(0x034878b0u, compA, valBuf.ptr()->data());
    }

    u8* const heldActor = castActorRtti(callPtr(0x0378af4cu, actor), kActorBaseRtti);
    if (heldActor != nullptr) {
        callVoid(0x02b74a50u, actor);
    }

    u8* const subComp = callPtr(0x037966a8u, readPtr(self + 0x00u));
    if (subComp != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> stateBuf;
        writeU32(stateBuf.ptr()->data(), 3u);
        callVoid(0x0344ba94u, subComp, stateBuf.ptr()->data());
    }

    callVoid(0x0339a080u, actor);
    u8* const nameStrB = callPtr(0x02c19614u);
    callVoid(readU32(readPtr(nameStrB + 0x04u) + 0x1cu), nameStrB);
    u8* const compB = callPtr(0x037a7f44u, actor, readPtr(nameStrB + 0x00u), guestPtr(0x10178188u));
    if (compB != nullptr) {
        callVoid(0x03485e4cu, compB);
    }

    callVoid(0x02e1af2cu, 1u, 0u);
    callVoid(0x029ab2dcu, self, 0u);
    callVoid(0x037b8284u, self, guestPtr(0x1017817cu), 0u);
}

void updateBehaviorLinkedActor_02820354(u8* self) {
    static constexpr RttiEntry kBehaviorOwnerRtti{0x10486254u, 0x10486510u, 0x1013e8b4u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1013e77cu};

    u8* const owner = castVptrRtti(readPtr(self + 0x08u), 0x1cu, kBehaviorOwnerRtti);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());

    if (owner != nullptr) {
        u8* const handleSlot = callPtr(readU32(readPtr(owner + 0x1cu) + 300u), owner);
        resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
        if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr) {
            const u32 ok = callU32(0x0282027cu, self, linkBuf.ptr()->data());
            writeU32(self + 0x14u, ok != 0u ? 1u : 0u);
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void clearTaggedActorLink_0217f290(u8* self) {
    static constexpr RttiEntry kSelfActorRtti{0x104867bcu, 0x104867b8u, 0x10037b08u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10037ac8u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kSelfActorRtti);
    if (actor == nullptr) {
        return;
    }

    callVoid(readU32(readPtr(self + 0x50u) + 0x1cu), self + 0x4cu);
    botw::GuestLocal<std::array<u8, 8>> tagStr;
    writeSafeString(tagStr.ptr()->data(), readU32(self + 0x4cu));

    u8* const handleSlot = callPtr(0x031271f0u, actor + 0xbf0u, tagStr.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);

    callVoid(0x030e0bd0u, linkBuf.ptr()->data(), 0u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void forkBombIgniteCarriedByPlayerEnter_021f789c(u8* self) {
    static constexpr RttiEntry kCarrierActorRtti{0x10485cd8u, 0x10485cdcu, 0x1004f654u};

    writeU8(self + 0x10u, 0u);
    u8* const actor = readPtr(self + 0x00u);
    if (readU8(readPtr(self + 0x1cu)) != 0u) {
        u8* const carrierA = castActorRtti(callPtr(0x0378af6cu, actor), kCarrierActorRtti);
        if (carrierA != nullptr) {
            u8* const carrierB = castActorRtti(callPtr(0x0378af6cu, actor), kCarrierActorRtti);
            if (callU32(0x03396334u, carrierB) != 0u && callU32(0x02951b44u, actor) == 0u) {
                if (readU8(readPtr(self + 0x14u)) != readGuestU8(kEmptyStringAddr)) {
                    callVoid(readU32(readPtr(self + 0x18u) + 0x1cu), self + 0x14u);
                    callVoid(0x037946f0u, readGuestF32(0x1004f670u), self, readPtr(self + 0x14u),
                             0u, 0u, 0u);
                }
                writeU8(self + 0x10u, 1u);
                callVoid(0x021f763cu, self);
                callVoid(0x021f76fcu, self, 1u);
                callVoid(0x021f780cu, self);
            }
        }
    }

    writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
    writeU8(readPtr(self + 0x1cu), 0u);
}

u32 attachActorToParent_02524978(u8* self, u8* targetActor) {
    static constexpr RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x100d66a0u};
    static constexpr RttiEntry kTargetRtti{0x104864c8u, 0x104864ccu, 0x100d6680u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
    if (actor == nullptr || castActorRtti(targetActor, kTargetRtti) == nullptr) {
        return 0u;
    }

    u8* const paramVal = callPtr(readU32(readPtr(actor + 0xe8u) + 0x4a4u), actor);
    callVoid(0x020050fcu, targetActor, paramVal);
    callVoid(0x0378af8cu, actor, targetActor, 1u);
    callVoid(0x03798ae8u, targetActor, actor + 0x1f8u, 0u);

    if (((readU32(actor + 0x364u) >> 9u) & 1u) != 0u) {
        writeU32(targetActor + 0x364u, readU32(targetActor + 0x364u) | 0x200u);
        u8* const modelComp = readPtr(targetActor + 0x330u);
        if (modelComp != nullptr) {
            u8* arg = nullptr;
            u8* const mgr = readGuestPtr(0x1046f428u);
            if (1u < readU32(mgr + 0xbcu)) {
                arg = readPtr(readPtr(mgr + 0xc4u) + 0x04u);
            }
            callVoid(0x03985468u, modelComp, arg);
        }
        u8* const subComp = readPtr(targetActor + 0x3b0u);
        if (subComp != nullptr) {
            writeU16(subComp + 0x26u, readU16(subComp + 0x26u) | 1u);
        }
    }
    return 1u;
}

u32 handleActorMsgRange_02050db8(u8* self, u8* msg) {
    const u32 msgId = readU32(callPtr(readU32(readPtr(msg + 0x00u) + 0x24u), msg));
    if (msgId < 0x03000003u) {
        return callU32(0x02af64f0u, self, msg);
    }
    if (msgId < 0x03000005u) {
        u8* const sub = callPtr(0x0204fa10u, self);
        if (sub != nullptr && callU32(0x02041e7cu, sub) != 0u) {
            u8* const mgr = readPtr(readGuestPtr(0x1046cd00u) + 0x94u);
            const u32 fnAddr = readU32(readPtr(mgr + 0x00u) + 0x14u);
            const u32 curMsgId = readU32(callPtr(readU32(readPtr(msg + 0x00u) + 0x24u), msg));
            callVoid(fnAddr, mgr, sub, curMsgId, 1u);
        }
        return 1u;
    }
    if (msgId == 0x03000005u) {
        writeU32(self + 0x7fcu, readU32(self + 0x7fcu) | 1u);
        return 1u;
    }
    if (msgId == 0x03000006u) {
        writeU32(self + 0x7fcu, readU32(self + 0x7fcu) & 0xfffffffeu);
        return 1u;
    }
    return callU32(0x02af64f0u, self, msg);
}

void updateChildActionFlag_0260e26c(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10486330u, 0x10486334u, 0x100f67f0u};
    static constexpr RttiEntry kCompRtti{0x10486794u, 0x104868c4u, 0x100f6800u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
    if (actor == nullptr) {
        return;
    }

    u8* const comp =
        castVptrRtti(callPtr(readU32(readPtr(actor + 0xe8u) + 0x4fcu), actor), 0x0cu, kCompRtti);
    if (comp != nullptr) {
        const bool active =
            isAiActionActive(self, 0x100f685cu) || isAiActionActive(self, 0x100f6854u);
        writeU8(comp + 0x48u, active ? 0u : 1u);
    }
}

u32 accumulateLinkedActorValue_028396d8(u8* self, u8* handleSlot) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101422c4u};

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    callVoid(0x0378dca0u, handleBuf.ptr()->data());
    callVoid(0x030e005cu, handleSlot, handleBuf.ptr()->data());

    if (callU32(0x0378da88u, handleBuf.ptr()->data()) != 0u) {
        u8* const target =
            castActorRtti(callPtr(0x0378de50u, handleBuf.ptr()->data(), 0u, 0u), kActorBaseRtti);
        if (target != nullptr) {
            u8* const sub = callPtr(readU32(readPtr(target + 0xe8u) + 0x3fcu), target);
            if (sub != nullptr) {
                const s32 val =
                    static_cast<s32>(callU32(readU32(readPtr(sub + 0x1cu) + 0x24u), sub));
                if (val != 0) {
                    if (readF32(readPtr(self + 0x60u)) <= readF32(self + 0xa8u) &&
                        (readU32(self + 0x8acu) & 4u) == 0u) {
                        writeS32(self + 0xacu, readS32(self + 0xacu) + val);
                    }
                    callVoid(0x0378da14u, handleBuf.ptr()->data());
                    return 1u;
                }
            }
        }
    }
    callVoid(0x0378da14u, handleBuf.ptr()->data());
    return 0u;
}

u32 readDerivedActorFieldF38_02674b30(u8* self) {
    static constexpr RttiEntry kDerivedRtti{0x10486c00u, 0x10486bfcu, 0x10106420u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101063e0u};

    u8* const rawActor = readPtr(self + 0x00u);
    if (rawActor != nullptr) {
        if (checkActorRtti(rawActor, kDerivedRtti)) {
            return readU32(rawActor + 0xf38u);
        }
        u8* const parent = castActorRtti(callPtr(0x0378af6cu, rawActor), kActorBaseRtti);
        if (parent != nullptr && checkActorRtti(parent, kDerivedRtti)) {
            return readU32(parent + 0xf38u);
        }
    }
    return 0u;
}

u32 dispatchActorActionA_0294d96c(u8* actor, u32 val_2, u32 val_3, u32 val_4, u32 val_5, u32 val_6,
                                  u32 val_7) {
    static constexpr RttiEntry kActorTypeA{0x10486330u, 0x10486334u, 0x1016d5acu};
    static constexpr RttiEntry kActorTypeB{0x104868f4u, 0x104868f8u, 0x1016d58cu};

    if (checkActorRtti(actor, kActorTypeA)) {
        return callU32(0x020081acu, actor, val_3, val_2, val_4, val_5, val_6, val_7);
    }
    if (checkActorRtti(actor, kActorTypeB)) {
        return callU32(0x0202bdccu, actor, val_3, val_2, val_4, val_5, val_6, val_7);
    }
    return 0u;
}

u32 checkReactionSubObjReady_02191660(u8* self) {
    static constexpr RttiEntry kObjRtti{0x10488270u, 0x1048826cu, 0x1003b1a0u};
    static constexpr RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x1003b170u};

    u8* const obj = castVptrRtti(readPtr(readPtr(self + 0x38u)), 0x00u, kObjRtti);
    if (obj != nullptr && (toGuestAddr(obj) + 4u != 0u)) {
        u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
        u32 result = 0u;
        if (callU32(0x0378c788u, obj + 0x04u) != 0u && actor != nullptr &&
            readS32(actor + 0x768u) == 9 &&
            callU32(readU32(readPtr(actor + 0xe8u) + 0x6b4u), actor) != 0u) {
            result = 1u;
        }
        return result;
    }
    return 0u;
}

void updateCapturedUiAndState_02528548(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x100d6b40u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100d6b20u};

    if (callU32(0x02a2bb94u, self) != 0u) {
        u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
        if (actor != nullptr) {
            botw::GuestLocal<std::array<u8, 80>> strBuf;
            callVoid(0x0252b468u, readF32(actor + 0x94cu), strBuf.ptr()->data(),
                     guestPtr(0x100d6ce0u));
        }
    }

    callVoid(0x02527ac4u, self, 1u);
    u8* const heldActor =
        castActorRtti(callPtr(0x0378af4cu, readPtr(self + 0x00u)), kActorBaseRtti);
    if (heldActor != nullptr) {
        callVoid(0x02527ea4u, self, heldActor + 0x04u, 1u);
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x100d6cd8u);
    callVoid(0x0252680cu, self, keyStr.ptr()->data());
}

u32 dispatchActorActionB_0294dac4(u8* actor, u32 val_2, u32 val_3, u32 val_4, u32 val_5,
                                  u32 val_6) {
    static constexpr RttiEntry kActorTypeA{0x10486330u, 0x10486334u, 0x1016d5acu};
    static constexpr RttiEntry kActorTypeB{0x104868f4u, 0x104868f8u, 0x1016d58cu};

    if (checkActorRtti(actor, kActorTypeA)) {
        return callU32(0x02008214u, actor, val_2, val_3, val_4, val_5, val_6);
    }
    if (checkActorRtti(actor, kActorTypeB)) {
        return callU32(0x0202be34u, actor, val_2, val_3, val_4, val_5, val_6);
    }
    return 0u;
}

void triggerActorASWithSpeed_02504258(u8* self) {
    static constexpr RttiEntry kActorRtti{0x10486440u, 0x104864a4u, 0x100d1b90u};

    u8* const actor = castActorRtti(readPtr(self + 0x00u), kActorRtti);
    if (actor == nullptr) {
        return;
    }

    u8* const asCtrl = readPtr(actor + 0x394u);
    if (asCtrl == nullptr) {
        return;
    }

    u8* const subA = callPtr(readU32(readPtr(actor + 0xe8u) + 0x4a4u), actor);
    if (subA != nullptr) {
        u8* const subB = callPtr(readU32(readPtr(subA + 0xe8u) + 0x30cu), subA);
        if (subB != nullptr && readU8(subB + 0x88u) == 1u) {
            botw::GuestLocal<std::array<u8, 8>> keyStr;
            writeU32(keyStr.ptr()->data() + 0x00u, readGuestU32(0x100d1b28u));
            writeU32(keyStr.ptr()->data() + 0x04u, readGuestU32(0x100d1b2cu));
            callVoid(0x0370e720u, readGuestF32(0x100d1ba0u), asCtrl, 0u, 0u, keyStr.ptr()->data());
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeU32(keyStr.ptr()->data() + 0x00u, readGuestU32(0x100d1b28u));
    writeU32(keyStr.ptr()->data() + 0x04u, readGuestU32(0x100d1b2cu));
    callVoid(0x0370e720u, readGuestF32(0x100d1ba4u), asCtrl, 0u, 0u, keyStr.ptr()->data());
}

} // namespace uking

BOTW_EXPORT(0x028b0c54, &uking::siteBossBowRootCalc_028b0c54);
BOTW_EXPORT(0x02157c24, &uking::spawnEffectByActorLink_02157c24);
BOTW_EXPORT(0x0217edc8, &uking::sendTaggedMessageByName_0217edc8);
BOTW_EXPORT(0x0248440c, &uking::fillCaptureSlotParams_0248440c);
BOTW_EXPORT(0x023fc95c, &uking::transferRiderAndResetSlot_023fc95c);
BOTW_EXPORT(0x02530c8c, &uking::checkNamedLinkedSlotReady_02530c8c);
BOTW_EXPORT(0x025f20fc, &uking::copyAvailableIndexedSlot_025f20fc);
BOTW_EXPORT(0x0220d124, &uking::updateHoldItemASCalc_0220d124);
BOTW_EXPORT(0x024418b4, &uking::equipActorAndRunSubEnter_024418b4);
BOTW_EXPORT(0x029ab3f0, &uking::triggerActorFinishEvent_029ab3f0);
BOTW_EXPORT(0x02820354, &uking::updateBehaviorLinkedActor_02820354);
BOTW_EXPORT(0x0217f290, &uking::clearTaggedActorLink_0217f290);
BOTW_EXPORT(0x021f789c, &uking::forkBombIgniteCarriedByPlayerEnter_021f789c);
BOTW_EXPORT(0x02524978, &uking::attachActorToParent_02524978);
BOTW_EXPORT(0x02050db8, &uking::handleActorMsgRange_02050db8);
BOTW_EXPORT(0x0260e26c, &uking::updateChildActionFlag_0260e26c);
BOTW_EXPORT(0x028396d8, &uking::accumulateLinkedActorValue_028396d8);
BOTW_EXPORT(0x02674b30, &uking::readDerivedActorFieldF38_02674b30);
BOTW_EXPORT(0x0294d96c, &uking::dispatchActorActionA_0294d96c);
BOTW_EXPORT(0x02191660, &uking::checkReactionSubObjReady_02191660);
BOTW_EXPORT(0x02528548, &uking::updateCapturedUiAndState_02528548);
BOTW_EXPORT(0x0294dac4, &uking::dispatchActorActionB_0294dac4);
BOTW_EXPORT(0x02504258, &uking::triggerActorASWithSpeed_02504258);
