#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;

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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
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

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroTriple(u8* triple) {
    writeU32(triple + 0x04u, 0u);
    writeU32(triple + 0x00u, 0u);
    writeU32(triple + 0x08u, 0u);
}

[[maybe_unused]] inline void initListHead(u8* head) {
    writePtr(head + 0x04u, head);
    writeU32(head + 0x08u, 0u);
    writePtr(head + 0x00u, head);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void initDelegateSlot(u8* slot, u8* owner, u32 baseVtbl, u32 fnAddr,
                                              u32 finalVtbl) {
    writePtr(slot + 0x04u, owner);
    writeU32(slot + 0x00u, baseVtbl);
    writeU16(slot + 0x08u, 0u);
    writeU16(slot + 0x0au, 0xffffu);
    writeU32(slot + 0x0cu, fnAddr);
    writeU32(slot + 0x00u, finalVtbl);
}

[[maybe_unused]] inline void movePendingHandle(const u8* self, u8* outPair) {
    u32 targetAddr = 0u;
    u8 pendingFlag = 0u;
    if (readU8(self + 0x70u) == 0u || readU32(self + 0x00u) == 0u) {
        pendingFlag = readGuestU8(0x1055822cu);
        targetAddr = readGuestU32(0x10558228u);
        writeGuestU8(0x1055822cu, 0u);
    }

    if (outPair == nullptr) {
        outPair = callPtr(0x0308e578u, 8u);
    }
    if (outPair != nullptr) {
        writeU8(outPair + 0x04u, pendingFlag);
        pendingFlag = 0u;
        writeU32(outPair + 0x00u, targetAddr);
    }
    if (targetAddr != 0u && pendingFlag != 0u) {
        writeU8(guestPtr(targetAddr) + 0x2cu, 1u);
    }
}

[[maybe_unused]] inline void notifyEntryIfActive(u8* entry) {
    if (callU32(0x031a3fbcu, readPtr(entry + 0x4cu), entry) != 0u) {
        u8* const mgr = readGuestPtr(0x1046d224u);
        if ((readU8(mgr + 0x64u) & 1u) != 0u) {
            callVoid(kOsGetThreadSpecificAddr, readU32(readGuestPtr(0x1046c920u) + 0x60u));
            u8* const curMgr = readGuestPtr(0x1046d224u);
            if (entry != curMgr) {
                writeU8(curMgr + 0x65u, 100u);
            }
        }
    }
}

} // namespace

namespace ksys {

u8* constructSoundChannel03515e3c(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x8cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102d4fd4u);
    callVoid(0x03511b58u, self + 0x04u);

    writeU32(self + 0x00u, 0x102d5054u);
    writeU8(self + 0x64u, 0u);
    writeU8(self + 0x65u, 0u);

    initDelegateSlot(self + 0x68u, self, 0x102d4fa4u, 0x035161a8u, 0x102d4fbcu);
    initDelegateSlot(self + 0x78u, self, 0x102d4fa4u, 0x03516250u, 0x102d4fbcu);

    writeU32(self + 0x88u, 0u);
    return self;
}

u8* constructEventMonitor03582880(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x468u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102e56ccu);
    initZeroTriple(self + 0x04u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x10u, 0u);

    callVoid(0x0420cbd8u, self + 0x18u, 3u, 0x84u, 0x03581efcu);
    callVoid(0x0420cbd8u, self + 0x1a4u, 3u, 0x84u, 0x03581efcu);
    callVoid(0x03581efcu, self + 0x330u);
    callVoid(0x03581efcu, self + 0x3b4u);

    writeU32(self + 0x43cu, 0u);
    writeU32(self + 0x440u, 0u);
    writeU32(self + 0x458u, 0u);
    writeU32(self + 0x444u, 0u);
    writeU32(self + 0x438u, 0u);
    writeU16(self + 0x45cu, 0u);
    writeU16(self + 0x45eu, 0u);

    const f32 initVal = readGuestF32(0x102e5514u);
    writeF32(self + 0x464u, initVal);
    writeF32(self + 0x460u, initVal);
    writeU16(self + 0x45eu, static_cast<u16>(readU16(self + 0x45eu) | 2u));
    return self;
}

u8* constructParamNode038e735c(u8* self, u32 paramArg) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x118u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x037d7818u, self, paramArg);
    writeU32(self + 0x70u, 0x103347acu);
    u8* const sub = self + 0x80u;
    writeU32(sub + 0x08u, 0xffffffffu);
    writeU8(sub + 0x04u, 0u);
    writeU32(sub + 0x00u, 0x10334714u);

    initFixedSafeString(sub + 0x0cu, 0x80u, 0x1033466cu, 0x1033469cu);
    return self;
}

u8* constructNamedResource038f3478(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x58u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x038f30b4u, self);
    writeU32(self + 0x08u, 0x10335e24u);
    initFixedSafeString(self + 0x0cu, 0x30u, 0x10335ba0u, 0x10335bd0u);

    u8* const refHolder = self + 0x48u;
    writeU8(refHolder + 0x04u, 0u);
    writeU32(refHolder + 0x00u, 0u);
    writeU32(refHolder + 0x08u, 0x10335b70u);
    writeU8(self + 0x54u, 0u);
    callVoid(0x038f3104u, self);
    return self;
}

f32 computeStepDistance0313ad04(u8* query) {
    u8* const mgr = readGuestPtr(0x1047c318u);
    u8* entry = readPtr(mgr + 0x11cu) + 0x2d0u;
    const u16 idx = readU16(query + 0x04u);
    if (idx < 6000u) {
        entry += static_cast<u32>(idx) * 0x124u;
    }

    const s32 mode = readS32(mgr + 0x14u);
    if (((readU32(query + 0x00u) >> 30u) & 1u) == 0u ||
        callU32(0x0313acc8u, query, readPtr(mgr + 0x11cu), 0x38u) != 0u) {
        if (mode != 1 || (readU32(entry + 0x04u) & 0x200000u) == 0u) {
            if ((mode != 2 || (readU32(entry + 0x04u) & 0x400000u) == 0u) &&
                callU32(0x03150f28u, readGuestPtr(0x1046cd00u), query) == 0u) {
                if (mode == 3 && (readU32(entry + 0x04u) & 0x800000u) != 0u) {
                    botw::GuestLocal<std::array<u8, 12>> posBuf{};
                    u8* const pos = posBuf.ptr()->data();
                    writeU32(pos + 0x08u, readU32(query + 0x40u));
                    writeU32(pos + 0x04u, readU32(query + 0x3cu));
                    writeU32(pos + 0x00u, readU32(query + 0x38u));
                    const f32 dist = callF32(0x03c6fcc8u, mgr + 0xc0u, pos);
                    if (dist < readGuestF32(0x10285224u)) {
                        return callF32(0x03137f38u, query, 0u, 0u);
                    }
                }
                u8* const sysBase = readPtr(readGuestPtr(0x1047c318u) + 0x11cu);
                if ((readU8(readPtr(sysBase + 0x88u) + 0x2caf8u) & 1u) == 0u) {
                    return readF32(entry + 0x98u);
                }
                return readGuestF32(0x10285228u);
            }
        }
    }

    return callF32(0x03137f38u, query, 0u, 0u);
}

s32 selectWeightedOutcome036651c4(u8* self, u32 contextArg) {
    u8* const mgr = readGuestPtr(0x1047be88u);
    const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    s32 roll = static_cast<s32>((static_cast<u64>(randVal) * 99ull) >> 32u) + 1;

    const s32 w0 = callS32(0x03679948u, mgr, contextArg);
    const s32 w1 = callS32(0x03679968u, mgr, contextArg);
    const s32 w2 = callS32(0x03679988u, mgr, contextArg);
    const s32 w3 = callS32(0x036799c8u, mgr, contextArg);

    s32 outcome = 7;
    u32 count = 0u;
    if (w0 < roll) {
        roll -= w0;
        if (w1 < roll) {
            roll -= w1;
            if (w2 < roll) {
                if (roll - w2 <= w3) {
                    outcome = 3;
                }
                count = readU32(mgr + 0x45cu);
            } else {
                count = readU32(mgr + 0x45cu);
                outcome = 2;
            }
        } else {
            count = readU32(mgr + 0x45cu);
            outcome = 1;
        }
    } else {
        count = readU32(mgr + 0x45cu);
        outcome = 0;
    }

    u8* subObj = nullptr;
    if (6u < count) {
        subObj = readPtr(readPtr(mgr + 0x464u) + 0x18u);
    }
    if (callU32(0x0364c1d4u, subObj, contextArg) != 0u) {
        outcome = 0;
    }
    if (callU32(0x03665108u, self) == 0u && outcome != 0 && outcome != 1) {
        outcome = 0;
    }
    return outcome;
}

u8* constructDualCallback03891140(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x34u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x30u, 0x1032dd68u);
    initZeroPair(self + 0x08u);
    initDelegateSlot(self + 0x10u, self, 0x1032dcdcu, 0x0389159cu, 0x1032dcf4u);
    initDelegateSlot(self + 0x20u, self, 0x1032dcdcu, 0x038915d0u, 0x1032dcf4u);
    return self;
}

u8* constructRingBufferObj039a29f4(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x200u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x1034b8b0u);
    writeU16(self + 0x14u, 0x400u);
    writeU16(self + 0x16u, 7u);
    writeU16(self + 0x18u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 1u);

    initListHead(self + 0x24u);
    writeU32(self + 0x30u, 0xffffffffu);

    callVoid(0x030bb49cu, self + 0x34u);

    const f32 valA = readGuestF32(0x1034b890u);
    writeF32(self + 0x74u, valA);
    writeF32(self + 0x7cu, valA);
    const f32 valB = readGuestF32(0x1034b894u);
    writeU32(self + 0x70u, 0u);
    writeF32(self + 0x78u, valB);

    callVoid(0x0420cbd8u, self + 0x80u, 8u, 0x30u, 0x039a40ecu);
    writeU32(self + 0x30u, 0x14u);
    return self;
}

u8* constructExtendedParamNode038e6fa8(u8* self, u32 paramArg) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x16cu)) == nullptr) {
        return nullptr;
    }

    callVoid(0x037d7818u, self, paramArg);
    writeU32(self + 0x70u, 0x10334734u);

    u8* const sub = self + 0x80u;
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0x103346d4u);
    writeU8(sub + 0x04u, 0u);

    initFixedSafeString(sub + 0x10u, 0x80u, 0x1033466cu, 0x1033469cu);
    callVoid(0x037e5bfcu, sub + 0x9cu);
    return self;
}

u8* constructNamedBuffer0359f440(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x9cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x98u, 0x102e903cu);

    u8* const inner = self + 0x08u;
    writeU32(inner + 0x00u, 0x102e904cu);
    initFixedSafeString(inner + 0x04u, 0x80u, 0x102e8b60u, 0x102e8b90u);
    return self;
}

u8* constructLabelHandle03788c90(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x94u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x0cu, 0u);

    initFixedSafeString(self + 0x18u, 0x40u, 0x10318b0cu, 0x10318b3cu);
    callVoid(0x037dda70u, self + 0x64u);
    return self;
}

u32 activateEntry031950c8(u8* entry) {
    u8 flags = readU8(entry + 0x04u);
    if (((flags >> 2u) & 1u) == 0u) {
        if (readU32(entry + 0x10u) != 0u) {
            notifyEntryIfActive(entry);
            flags = readU8(entry + 0x04u);
        }
        writeU8(entry + 0x04u, static_cast<u8>(flags | 4u));
        notifyEntryIfActive(entry);
    } else if (readU32(entry + 0x10u) != 0u) {
        notifyEntryIfActive(entry);
    }
    callVoid(0x031950b0u, entry);
    return 1u;
}

u8* constructStreamController03521f54(u8* self, const u8* specPtr) {
    const u32 specVal = readU32(specPtr);
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x180u)) == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 4>> specCopy{};
    writeU32(specCopy.ptr()->data(), specVal);
    callVoid(0x03548524u, self, specCopy.ptr()->data());

    writeU32(self + 0x12cu, 0u);
    writeU32(self + 0x128u, 0u);
    writeU32(self + 0x00u, 0x102d74fcu);
    initZeroTriple(self + 0x130u);

    writeU32(self + 0x150u, 0u);
    writeU32(self + 0x158u, 0u);
    const f32 initRate = readGuestF32(0x102d7408u);
    writeU32(self + 0x14cu, 0u);
    writeF32(self + 0x140u, initRate);
    writeU8(self + 0x148u, 1u);
    writeU32(self + 0x154u, 0u);
    writeU32(self + 0x13cu, 0u);
    writeF32(self + 0x144u, initRate);

    initZeroPair(self + 0x15cu);
    writeU32(self + 0x170u, 0u);
    writeU32(self + 0x168u, 0u);
    writeU32(self + 0x16cu, 0u);
    writeU32(self + 0x164u, 0u);
    initZeroTriple(self + 0x174u);
    return self;
}

void updateHazardLevelFlags0355a300(u8* self) {
    u8* const mgr = readGuestPtr(0x1047be88u);
    if (mgr == nullptr) {
        return;
    }

    u8* entry = nullptr;
    if (readU32(mgr + 0x45cu) != 0u) {
        entry = readPtr(readPtr(mgr + 0x464u));
    }
    if (entry == nullptr) {
        return;
    }

    f32 level = readF32(entry + 0x98u);
    u8* const overrideObj = readPtr(readGuestPtr(0x1047c390u) + 0x1cu);
    if (overrideObj != nullptr) {
        const f32 overrideVal = readF32(overrideObj + 0xe4u);
        if (!(overrideVal < readGuestF32(0x102e233cu))) {
            level = overrideVal;
        }
    }

    const f32 t358 = readGuestF32(0x102e2358u);
    const f32 t350 = readGuestF32(0x102e2350u);
    const f32 t344 = readGuestF32(0x102e2344u);
    const f32 t354 = readGuestF32(0x102e2354u);

    auto setBand0355a418 = [self]() {
        const u8 b = static_cast<u8>((readU8(self + 0x234u) | 1u) | 2u);
        writeU8(self + 0x234u, static_cast<u8>(b & 0xfbu));
    };
    auto setBand0355a434 = [self]() {
        writeU8(self + 0x234u, static_cast<u8>((readU8(self + 0x234u) & 0xfcu) | 4u));
    };

    if (!(level < t358)) {
        if (level < t354) {
            writeU8(self + 0x234u, static_cast<u8>((readU8(self + 0x234u) | 1u) & 0xf9u));
            return;
        }
    } else if (!(readGuestF32(0x102e235cu) > level)) {
        writeU8(self + 0x234u, static_cast<u8>((readU8(self + 0x234u) & 0xfdu) | 5u));
        return;
    } else if (!(t354 > level)) {
        if (level < t344) {
            setBand0355a418();
            return;
        }
    } else if (t344 > level) {
        if (t350 > level) {
            setBand0355a434();
            return;
        }
        if (level < readGuestF32(0x102e2360u)) {
            setBand0355a418();
            return;
        }
        setBand0355a434();
        return;
    }

    if (level < t350) {
        writeU8(self + 0x234u, static_cast<u8>((readU8(self + 0x234u) & 0xfeu) | 2u));
        return;
    }
    if (level < readGuestF32(0x102e2360u)) {
        setBand0355a418();
        return;
    }
    setBand0355a434();
}

u8* createMapObjectByType0314f358(u8* /*unusedMgr*/, u32 typeId, u8* paramPtr) {
    u8* const heapMgr = readGuestPtr(0x1046c8b0u);
    if (paramPtr == nullptr) {
        paramPtr = callPtr(0x030aa1acu, heapMgr);
    }

    u32 prevState = 1u;
    if (paramPtr != nullptr) {
        prevState = callU32(0x030aa420u, heapMgr, paramPtr);
    }

    u8* created = nullptr;
    if (readGuestU32(0x1054b41cu) == typeId) {
        u8* const mem = callPtr(0x0308e578u, 0x20u);
        if (mem != nullptr) {
            created = callPtr(0x0314e648u, mem);
        }
    } else if (readGuestU32(0x1054b428u) == typeId) {
        u8* const mem = callPtr(0x0308e578u, 0x24u);
        if (mem != nullptr) {
            created = callPtr(0x0314edd4u, mem);
        }
    } else if (readGuestU32(0x1054b420u) == typeId) {
        u8* const mem = callPtr(0x0308e578u, 0x20u);
        if (mem != nullptr) {
            created = callPtr(0x0314e804u, mem);
        }
    } else if (readGuestU32(0x1054b424u) == typeId) {
        u8* const mem = callPtr(0x0308e578u, 0x20u);
        if (mem != nullptr) {
            created = callPtr(0x0314eb84u, mem);
        }
    } else {
        u8* const mem = callPtr(0x0308e578u, 0x20u);
        if (mem != nullptr) {
            created = callPtr(0x0314d7b4u, mem);
        }
    }

    if (prevState != 1u) {
        callVoid(0x030aa420u, heapMgr, prevState);
    }
    return created;
}

u8* constructSoundBankGroup035bf3b4(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x348u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0u);
    callVoid(0x0420cbd8u, self + 0x04u, 5u, 0x84u, 0x035c1ec0u);
    initZeroPair(self + 0x298u);
    callVoid(0x03a75964u, self + 0x2a0u);
    callVoid(0x030c3ef8u, self + 0x2e0u);

    writeU32(self + 0x330u, 0x100u);
    writeU32(self + 0x338u, 8u);
    const f32 valA = readGuestF32(0x102e990cu);
    const f32 valB = readGuestF32(0x102e9910u);
    writeU32(self + 0x340u, 0u);
    writeF32(self + 0x33cu, valB);
    writeF32(self + 0x334u, valA);
    writeU32(self + 0x344u, 0u);
    return self;
}

u8* constructTrackerState038fac58(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x7cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10336a84u);
    initZeroPair(self + 0x04u);
    initZeroPair(self + 0x0cu);
    initListHead(self + 0x14u);
    writeU32(self + 0x20u, 0xffffffffu);

    callVoid(0x038fe39cu, self + 0x24u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, readGuestU32(0x10549c38u));
    writeU32(self + 0x3cu, readGuestU32(0x10549c3cu));
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x40u, 0u);
    callVoid(0x037e5ec0u, self + 0x48u);
    writeU8(self + 0x78u, 1u);
    writeU8(self + 0x79u, 1u);
    return self;
}

void movePendingHandle0326f0bc(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle033a4184(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void resetStageTarget03551ab0(u8* self) {
    u8* entry = nullptr;
    if (readU8(self + 0x180u) == 0u) {
        entry = callPtr(0x0354ed84u, self + 0x0cu, 0x105561b0u);
    } else {
        entry = callPtr(0x0354ed84u, self + 0x0cu, 0x105561b8u);
    }
    writePtr(self + 0x174u, entry);

    if (entry != nullptr && callU32(0x03510f04u, entry, self + 0x0cu) != 0u) {
        u8* const curEntry = readPtr(self + 0x174u);
        u8* const handle = readPtr(curEntry + 0x04u);
        if (handle != nullptr && readU32(handle + 0x0cu) == readU32(curEntry + 0x08u)) {
            u8* const mgr = callPtr(0x03b8f1e0u);
            if (mgr != nullptr) {
                u8* const target = mgr + 0x34u;
                if (callU32(0x03ba9c30u, target) != 0u) {
                    u8* const ctx = callPtr(0x03baa330u, target);
                    if (readU8(self + 0x180u) != 0u) {
                        callVoid(0x03bad778u, ctx, 0x03551a94u, self);
                    }
                    u8* const handleAfter = readPtr(curEntry + 0x04u);
                    if (handleAfter != nullptr &&
                        readU32(handleAfter + 0x0cu) == readU32(curEntry + 0x08u)) {
                        writeU32(handleAfter + 0x00u, readU32(handleAfter + 0x00u) & 0xfffffffdu);
                    }
                }
            }
        }
    }

    writeU8(self + 0x178u, 1u);
    writeU32(self + 0x17cu, 0xffffffffu);
}

void movePendingHandle035c91b4(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle035d642c(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle03688320(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle03693424(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle036b8534(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle036dd2f0(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle036efb98(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

void movePendingHandle03744558(const u8* self, u8* outPair) { movePendingHandle(self, outPair); }

u8* constructStringHolder031f304c(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x5cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x58u, 0x10295198u);
    initZeroPair(self + 0x00u);
    initFixedSafeString(self + 0x0cu, 0x40u, 0x10294ddcu, 0x10294e0cu);
    writeU8(self + 0x08u, 0u);
    return self;
}

u8* constructBoundingProxy0329df04(u8* self, u32 /*unusedArg*/, u32 ownerVal, s32 setFlag) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x2cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, ownerVal);
    writeU32(self + 0x08u, 0x1028c2e8u);
    writeU32(self + 0x08u, 0x102a3198u);
    writeU16(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    callVoid(0x0329ddd8u, self + 0x14u);

    const f32 vecInit = readGuestF32(0x102a307cu);
    writeF32(self + 0x1cu, vecInit);
    writeF32(self + 0x24u, vecInit);
    writeF32(self + 0x20u, vecInit);
    writeF32(self + 0x28u, readGuestF32(0x102a3078u));

    if (setFlag != 0) {
        writeU16(self + 0x0cu, static_cast<u16>(readU16(self + 0x0cu) | 8u));
    }
    writePtr(self + 0x18u, self);
    return self;
}

void advanceStageTransition034e92dc(u8* self, u32 eventArg) {
    if (readU8(self + 0x26u) == 0u) {
        u8* const gameMgr = readGuestPtr(0x1046d3acu);
        if (callU32(0x031ca674u, gameMgr) != 0u) {
            return;
        }
        if (readU32(readGuestPtr(0x1046d3acu) + 0x17698u) != 0u) {
            return;
        }
    }

    u8* const uiMgr = readGuestPtr(0x1046ff38u);
    if (callU32(0x034e3084u, uiMgr) != 0u) {
        return;
    }
    if (readU8(readGuestPtr(0x1046ff38u) + 0x44u) != 0u) {
        return;
    }

    const u32 state = readU32(self + 0x14u);
    if (state == 0u) {
        return;
    }
    if (state != 1u) {
        if (state < 3u) {
            callVoid(0x0339235cu, eventArg);
            writeU8(readGuestPtr(0x1046ff38u) + 0x47u, 1u);
            writeU32(self + 0x14u, 5u);
            return;
        }
        if (state == 3u) {
            callVoid(0x03392380u, eventArg);
            writeU8(readGuestPtr(0x1046ff38u) + 0x47u, 1u);
            writeU32(self + 0x14u, 5u);
            return;
        }
        if (state != 4u) {
            return;
        }
    }

    callVoid(0x03392338u, eventArg);
    writeU8(readGuestPtr(0x1046ff38u) + 0x47u, 1u);
    writeU32(self + 0x14u, (readU32(self + 0x14u) == 4u) ? 3u : 5u);
}

u32 resolveTargetBehavior03677250(u8* self, const u8* posPtr) {
    u32 behavior = 0u;
    if (readU8(self + 0x648u) != 0u) {
        s32 count = 0;
        const s32 mode = readS32(self + 0x530u);
        if (readU8(self + 0x651u) == 0u || mode != 1) {
            if (mode == 4 && readS32(self + 0x634u) == 2 && callU32(0x03677224u, self) == 0u) {
                behavior = 2u;
            }
            count = readS32(self + 0x628u);
        } else {
            const u32 idx = callU32(0x036728c0u, self, posPtr);
            u8* entry = readPtr(self + 0x1e8u);
            if (idx < readU32(self + 0x1e4u)) {
                entry += idx * 0x310u;
            }
            count = readS32(self + 0x628u);
            behavior = readU32(entry + 0x240u);
        }

        if (0 < count) {
            if (!(readF32(self + 0x5f0u) < readGuestF32(0x10303380u))) {
                botw::GuestLocal<std::array<u8, 12>> deltaBuf{};
                u8* const delta = deltaBuf.ptr()->data();
                writeU32(delta + 0x00u, readU32(posPtr + 0x00u));
                writeU32(delta + 0x04u, readU32(self + 0x5c4u));
                writeU32(delta + 0x08u, readU32(posPtr + 0x08u));
                const f32 dist = callF32(0x03c6fd44u, self + 0x5c0u, delta);
                if (dist > readF32(self + 0x5f0u)) {
                    return behavior;
                }
            }
            behavior = readU32(self + 0x62cu);
        }
    }
    return behavior;
}

u8* constructLabelEntry03788950(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x5cu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0xffffffffu);
    initFixedSafeString(self + 0x0cu, 0x40u, 0x10318b0cu, 0x10318b3cu);
    writeU32(self + 0x58u, 0u);
    return self;
}

u8* constructEmitterContainer037d4c90(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xc4u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x037d688cu, self);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0x1031d5dcu);
    callVoid(0x037d4c50u, self + 0x18u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0u);
    initZeroPair(self + 0x24u);

    u8* const listWrap = self + 0x2cu;
    initListHead(listWrap);
    writeU32(listWrap + 0x10u, 0u);
    writeU32(listWrap + 0x0cu, 0u);
    writeU32(listWrap + 0x14u, 0u);

    callVoid(0x030bb49cu, self + 0x44u);
    callVoid(0x03626c30u, self + 0x80u);
    writeU32(self + 0xc0u, 0u);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x03515e3c, &ksys::constructSoundChannel03515e3c);
BOTW_EXPORT(0x03582880, &ksys::constructEventMonitor03582880);
BOTW_EXPORT(0x038e735c, &ksys::constructParamNode038e735c);
BOTW_EXPORT(0x038f3478, &ksys::constructNamedResource038f3478);
BOTW_EXPORT(0x0313ad04, &ksys::computeStepDistance0313ad04);
BOTW_EXPORT(0x036651c4, &ksys::selectWeightedOutcome036651c4);
BOTW_EXPORT(0x03891140, &ksys::constructDualCallback03891140);
BOTW_EXPORT(0x039a29f4, &ksys::constructRingBufferObj039a29f4);
BOTW_EXPORT(0x038e6fa8, &ksys::constructExtendedParamNode038e6fa8);
BOTW_EXPORT(0x0359f440, &ksys::constructNamedBuffer0359f440);
BOTW_EXPORT(0x03788c90, &ksys::constructLabelHandle03788c90);
BOTW_EXPORT(0x031950c8, &ksys::activateEntry031950c8);
BOTW_EXPORT(0x03521f54, &ksys::constructStreamController03521f54);
BOTW_EXPORT(0x0355a300, &ksys::updateHazardLevelFlags0355a300);
BOTW_EXPORT(0x0314f358, &ksys::createMapObjectByType0314f358);
BOTW_EXPORT(0x035bf3b4, &ksys::constructSoundBankGroup035bf3b4);
BOTW_EXPORT(0x038fac58, &ksys::constructTrackerState038fac58);
BOTW_EXPORT(0x0326f0bc, &ksys::movePendingHandle0326f0bc);
BOTW_EXPORT(0x033a4184, &ksys::movePendingHandle033a4184);
BOTW_EXPORT(0x03551ab0, &ksys::resetStageTarget03551ab0);
BOTW_EXPORT(0x035c91b4, &ksys::movePendingHandle035c91b4);
BOTW_EXPORT(0x035d642c, &ksys::movePendingHandle035d642c);
BOTW_EXPORT(0x03688320, &ksys::movePendingHandle03688320);
BOTW_EXPORT(0x03693424, &ksys::movePendingHandle03693424);
BOTW_EXPORT(0x036b8534, &ksys::movePendingHandle036b8534);
BOTW_EXPORT(0x036dd2f0, &ksys::movePendingHandle036dd2f0);
BOTW_EXPORT(0x036efb98, &ksys::movePendingHandle036efb98);
BOTW_EXPORT(0x03744558, &ksys::movePendingHandle03744558);
BOTW_EXPORT(0x031f304c, &ksys::constructStringHolder031f304c);
BOTW_EXPORT(0x0329df04, &ksys::constructBoundingProxy0329df04);
BOTW_EXPORT(0x034e92dc, &ksys::advanceStageTransition034e92dc);
BOTW_EXPORT(0x03677250, &ksys::resolveTargetBehavior03677250);
BOTW_EXPORT(0x03788950, &ksys::constructLabelEntry03788950);
BOTW_EXPORT(0x037d4c90, &ksys::constructEmitterContainer037d4c90);
