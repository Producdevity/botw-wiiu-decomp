#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<s32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, guestAddrOf(val)); }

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

template <typename... Args> [[maybe_unused]] inline u32 tailCallU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline u8* memberSlotOrAlloc(u8* base, u32 offset, u32 size) {
    if (guestAddrOf(base) + offset != 0u) {
        return base + offset;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline void initNullSafeString(u8* base, u32 offset) {
    u8* const slot = memberSlotOrAlloc(base, offset, 8u);
    if (slot != nullptr) {
        writeU32(slot + 0x00u, kNullCharAddr);
        writeU32(slot + 0x04u, kSafeStringVtblAddr);
    }
}

[[maybe_unused]] inline void initBufferedSafeStringSlot(u8* base, u32 offset, u32 allocSize,
                                                        u32 capacity, u32 innerVtbl,
                                                        u32 outerVtbl) {
    u8* const outer = memberSlotOrAlloc(base, offset, allocSize);
    if (outer != nullptr) {
        u8* const inner = memberSlotOrAlloc(outer, 0u, allocSize);
        if (inner != nullptr) {
            u8* const strBase = memberSlotOrAlloc(inner, 0u, 0x0cu);
            if (strBase != nullptr) {
                u8* const safeStr = memberSlotOrAlloc(strBase, 0u, 8u);
                if (safeStr != nullptr) {
                    writePtr(safeStr + 0x00u, inner + 0x0cu);
                    writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
                }
                writeU32(strBase + 0x08u, capacity);
                writeU32(strBase + 0x04u, kBufferedSafeStringVtblAddr);
                callVoid(0x030b0fbcu, strBase);
            }
            writeU32(inner + 0x04u, innerVtbl);
            writeU8(readPtr(inner + 0x00u), readGuestU8(kNullCharAddr));
        }
        writeU32(outer + 0x04u, outerVtbl);
    }
}

[[maybe_unused]] inline u8* resolveActorHandle(u8* actorHandle, const u8* actorLink, u32 rttiAddr,
                                               u8** outLock) {
    u8* result = nullptr;
    if (readS32(actorLink + 0x04u) == -1) {
        result = callPtr(0x031f9dc0u, actorHandle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readU32(actorLink + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readU32(actorLink + 0x00u), readU32(actorLink + 0x04u),
                            readU8(actorLink + 0x08u));
        if (actor != nullptr) {
            if (readGuestS32(0x10485cd8u) == 0) {
                writeGuestS32(0x10485cd8u, 1);
                writeGuestU32(0x10485cdcu, rttiAddr);
            }
            if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
            result = callPtr(0x031f9dc0u, actorHandle, actor);
        }
        if (lock != nullptr) {
            *outLock = lock;
        }
    }
    return result;
}

[[maybe_unused]] inline u32 queryActorLinkU32(const u8* actorLink, u32 rttiAddr, u32 targetFn) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, rttiAddr, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(targetFn, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

[[maybe_unused]] inline u32 queryActorLinkWithArgU32(const u8* actorLink, u32 arg, u32 rttiAddr,
                                                     u32 targetFn) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, rttiAddr, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(targetFn, actorHandle.ptr()->data(), arg);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

[[maybe_unused]] inline u8* getModuleEntryIfActive(u32 index, u32 initFlagAddr, u32 rttiSlotAddr,
                                                   u32 rttiValueAddr) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* entryPtr = readPtr(mgr + 0x18u);
    if (index < readU32(mgr + 0x14u)) {
        entryPtr += index * 4u;
    }
    u8* const module = readPtr(entryPtr);
    if (readGuestS32(initFlagAddr) == 0) {
        writeGuestS32(initFlagAddr, 1);
        writeGuestU32(rttiSlotAddr, rttiValueAddr);
    }
    if (module != nullptr && vcallAt<s32>(module, 0x0cu, 0x14u) != 0) {
        return module;
    }
    return nullptr;
}

[[maybe_unused]] inline s32 ppcDivW(s32 dividend, s32 divisor) {
    if (divisor == 0) {
        return (dividend < 0) ? -1 : 0;
    }
    if (dividend == std::numeric_limits<s32>::min() && divisor == -1) {
        return -1;
    }
    return dividend / divisor;
}

[[maybe_unused]] inline f32 ppcIntToF32(s32 val) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) |
                     static_cast<u64>(static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(0x10217c10u));
}

} // namespace

namespace uking::ui {

u32 dispatchFlagLookup_02e179c8(u8* key, u32 flagId, u32 checkMask) {
    return tailCallU32(0x02e178f4u, key, readGuestPtr(0x1046476cu), flagId, checkMask);
}

u8* initScreenPageControl_02c51324(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x650u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x64cu, 0x101c6c04u);
    writeU8(self + 0x00u, 0u);
    initNullSafeString(self, 0x04u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    callVoid(0x030c3ef8u, self + 0x14u);
    writeU32(self + 0x2cu, 0u);
    callVoid(0x037d2d50u, self + 0x30u);
    callVoid(0x037d2464u, self + 0x254u);

    u8* const ptrArray = memberSlotOrAlloc(self, 0x264u, 0x8cu);
    if (ptrArray != nullptr) {
        u8* const arrayHdr = memberSlotOrAlloc(ptrArray, 0u, 0x0cu);
        if (arrayHdr != nullptr) {
            writeU32(arrayHdr + 0x04u, 0u);
            writeU32(arrayHdr + 0x00u, 0u);
            writeU32(arrayHdr + 0x08u, 0u);
        }
        callVoid(0x0308ea24u, ptrArray, 0x20u, ptrArray + 0x0cu);
    }

    u8* const subNode = memberSlotOrAlloc(self, 0x2f0u, 0x60u);
    if (subNode != nullptr) {
        callVoid(0x037d3c28u, subNode);
        writeU32(subNode + 0x14u, 0x101c652cu);
        callVoid(0x037d3d78u, subNode, 1u, subNode + 0x18u);
    }

    u8* const stateVec = memberSlotOrAlloc(self, 0x350u, 0x14u);
    if (stateVec != nullptr) {
        writeU32(stateVec + 0x10u, 0u);
        writeU32(stateVec + 0x00u, 0u);
        writeU32(stateVec + 0x08u, 0u);
        writeU32(stateVec + 0x0cu, 0u);
        writeU32(stateVec + 0x04u, 0u);
    }

    initBufferedSafeStringSlot(self, 0x364u, 0x10cu, 0x100u, 0x101c646cu, 0x101c649cu);

    callVoid(0x037e5ec0u, self + 0x470u);
    callVoid(0x037e5ec0u, self + 0x4a0u);
    writeU32(self + 0x4dcu, 0x101c6374u);
    writeU32(self + 0x4d8u, 0x101c6374u);
    writeU32(self + 0x4d4u, 0x101c6374u);
    writeU32(self + 0x4d0u, 0x101c6374u);
    writeU32(self + 0x4e0u, 0x101c6374u);
    callVoid(0x02c56538u, self + 0x4e4u, guestPtr(0x101c6948u));
    callVoid(0x02c56538u, self + 0x510u, guestPtr(0x101c6928u));
    callVoid(0x02c566a8u, self + 0x53cu, guestPtr(0x101c6938u));
    callVoid(0x02c56538u, self + 0x5c8u, guestPtr(0x101c6920u));
    callVoid(0x02c56538u, self + 0x5f4u, guestPtr(0x101c691cu));
    callVoid(0x02c56538u, self + 0x620u, guestPtr(0x101c695cu));
    return self;
}

u8* lookupActionDispatchEntry_02b4d2e8(u8* unusedCtx, const u8* indexPtr) {
    (void)unusedCtx;
    const u32 index = readU32(indexPtr);
    if (readGuestS32(0x1050bb48u) == 0) {
        writeGuestS32(0x1050bb48u, 1);

        struct TableEntryInit {
            u32 fnAddr;
            u32 argA;
            u32 argB;
            u8 flagC;
            u8 flagD;
        };
        static constexpr std::array<TableEntryInit, 9> kEntries = {{
            {0x02b4cfe0u, 0u, 0u, 1u, 0u},
            {0x02b4cfe0u, 1u, 2u, 1u, 0u},
            {0x02b4cfe0u, 2u, 3u, 1u, 0u},
            {0x02b4d114u, 0u, 4u, 0u, 0u},
            {0x02b4cfe0u, 3u, 5u, 1u, 0u},
            {0x02b4cfe0u, 0u, 6u, 1u, 0u},
            {0x02b4cfe0u, 4u, 7u, 1u, 0u},
            {0x02b4cfe0u, 0u, 0u, 1u, 1u},
            {0x02b4cfe0u, 0u, 0u, 0u, 1u},
        }};

        u32 baseAddr = 0x1050bab8u;
        for (const auto& entry : kEntries) {
            u8* const slot = guestPtr(baseAddr);
            writeU32(slot + 0x00u, entry.fnAddr);
            writeU32(slot + 0x04u, entry.argA);
            writeU32(slot + 0x08u, entry.argB);
            writeU8(slot + 0x0cu, entry.flagC);
            writeU8(slot + 0x0du, entry.flagD);
            baseAddr += 0x10u;
        }
    }
    if (index < 9u) {
        return guestPtr(0x1050bab8u + index * 0x10u);
    }
    return guestPtr(0x1050bab8u);
}

u8* initActorCaptureWidget_02db0a90(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x59cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x00u, 0x101e9c30u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x037e5ec0u, self + 0x10u);
    callVoid(0x037e5ec0u, self + 0x40u);

    initBufferedSafeStringSlot(self, 0x70u, 0x4cu, 0x40u, 0x101e9a88u, 0x101e9ab8u);
    initBufferedSafeStringSlot(self, 0xbcu, 0x10cu, 0x100u, 0x101e9af0u, 0x101e9b20u);

    callVoid(0x035d46b8u, self + 0x1c8u);
    writeU8(self + 0x57eu, 0u);
    writeU8(self + 0x57cu, 0u);
    writeU32(self + 0x584u, 0xffffffffu);
    writeU8(self + 0x580u, 0u);
    writeU32(self + 0x58cu, 0u);
    writeU32(self + 0x588u, 0u);
    writeU8(self + 0x57du, 0u);
    writeU8(self + 0x57fu, 0u);

    u8* const vecSlot = memberSlotOrAlloc(self, 0x590u, 0x0cu);
    if (vecSlot != nullptr) {
        const u32 initVal = readGuestU32(0x101e9ef8u);
        writeU32(vecSlot + 0x00u, initVal);
        writeU32(vecSlot + 0x08u, initVal);
        writeU32(vecSlot + 0x04u, initVal);
    }

    callVoid(0x035d5248u, self + 0x1c8u);

    const u32 valA = readGuestU32(0x101e9efcu);
    const u32 valB = readGuestU32(0x101e9f00u);
    writeU32(self + 0x590u, valA);
    writeU32(self + 0x598u, valB);
    writeU32(self + 0x594u, valA);
    return self;
}

u8* initSubScreenEventHelper_02b13314(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 initFloat = readGuestU32(0x101ab500u);
    writePtr(self + 0x08u, owner);
    writeU32(self + 0x00u, initFloat);
    writeU32(self + 0x04u, initFloat);
    writeU32(self + 0x0cu, readGuestU32(0x10549dd0u));
    writeU32(self + 0x10u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x14u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x18u, readGuestU32(0x10549df4u));
    writeU32(self + 0x1cu, readGuestU32(0x10549df8u));
    writeU32(self + 0x20u, readGuestU32(0x10549dfcu));

    initBufferedSafeStringSlot(self, 0x24u, 0x4cu, 0x40u, 0x101ab514u, 0x101ab544u);

    u8* const flagWord = memberSlotOrAlloc(self, 0x70u, 4u);
    if (flagWord != nullptr) {
        writeU32(flagWord, 0u);
    }

    u8* const cbOuterA = memberSlotOrAlloc(self, 0x74u, 0x10u);
    if (cbOuterA != nullptr) {
        u8* const cbInnerA = memberSlotOrAlloc(cbOuterA, 0u, 0x10u);
        if (cbInnerA != nullptr) {
            writeU32(cbInnerA + 0x0cu, 0x101ab58cu);
            writeU8(cbInnerA + 0x08u, 0u);
            writeU32(cbInnerA + 0x04u, 0x08000038u);
            writePtr(cbInnerA + 0x00u, owner + 0x3d4u);
        }
        writeU32(cbOuterA + 0x0cu, 0x101ab5e4u);
    }

    u8* const cbOuterB = memberSlotOrAlloc(self, 0x84u, 0x10u);
    if (cbOuterB != nullptr) {
        u8* const cbInnerB = memberSlotOrAlloc(cbOuterB, 0u, 0x10u);
        if (cbInnerB != nullptr) {
            writeU32(cbInnerB + 0x0cu, 0x101ab58cu);
            writeU8(cbInnerB + 0x08u, 0u);
            writeU32(cbInnerB + 0x04u, 0x08000039u);
            writePtr(cbInnerB + 0x00u, owner + 0x3d4u);
        }
        writeU32(cbOuterB + 0x0cu, 0x101ab5fcu);
    }

    writeU8(self + 0x94u, 0u);
    return self;
}

u8* initMenuLabelInfo_02f34ecc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1022a4b0u);
    initBufferedSafeStringSlot(self, 0x04u, 0x4cu, 0x40u, 0x1022a2e0u, 0x1022a310u);
    initBufferedSafeStringSlot(self, 0x50u, 0x4cu, 0x40u, 0x1022a2e0u, 0x1022a310u);
    initNullSafeString(self, 0x9cu);

    writeU32(self + 0xa4u, 8u);
    writeU8(self + 0xa9u, 0u);
    writeU32(self + 0xacu, 100u);
    writeU8(self + 0xa8u, 0u);
    return self;
}

u8* initScreenDataEntry_02c57f80(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x368u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x10u, 0u);
    initBufferedSafeStringSlot(self, 0x18u, 0x10cu, 0x100u, 0x101c6ee8u, 0x101c6f18u);

    [[maybe_unused]] u8* const unusedSlot = memberSlotOrAlloc(self, 0x124u, 0x30u);

    writeU32(self + 0x158u, 0u);
    writeU8(self + 0x155u, 0u);
    writeU8(self + 0x156u, 0u);
    writeU8(self + 0x154u, 0u);
    initBufferedSafeStringSlot(self, 0x15cu, 0x20cu, 0x200u, 0x101c6f50u, 0x101c6f80u);
    return self;
}

void updateGridScrollerState_02e77ac8(u8* self) {
    if (readPtr(self + 0x00u) == nullptr) {
        return;
    }

    u8* const animA = readPtr(self + 0x268u);
    if (animA != nullptr) {
        if (readU8(self + 0x311u) != 0u) {
            callVoid(0x02ece40cu, animA, 1u);
            return;
        }
        if (callS32(0x02ece428u, animA) == 0) {
            if (callS32(0x02ece428u, readPtr(self + 0x268u)) == 0 && readS32(self + 0x278u) < 1) {
                callVoid(0x02ece40cu, readPtr(self + 0x268u), 1u);
            }
        } else if (readS32(self + 0x278u) > 0) {
            callVoid(0x02ece40cu, readPtr(self + 0x268u), 0u);
        }
        if (callS32(0x02ece428u, readPtr(self + 0x268u)) != 0) {
            return;
        }
    }

    u8* const animB = readPtr(self + 0x26cu);
    if (animB != nullptr) {
        u8* const root = readPtr(self + 0x00u);
        if (readU32(root + 0x274u) == readU32(self + 0x274u)) {
            callVoid(0x02e71300u, animB, readU32(root + 0x27cu));
        } else {
            callVoid(0x02e71408u, animB);
        }
    }

    u8* const animA2 = readPtr(self + 0x268u);
    if (animA2 != nullptr) {
        if (callS32(0x02ece3e4u, animA2) == 0) {
            if (readU32(readPtr(self + 0x00u) + 0x274u) == readU32(self + 0x274u)) {
                callVoid(0x02ece3d4u, readPtr(self + 0x268u), 1u);
            }
        } else if (callS32(0x02ece3e4u, readPtr(self + 0x268u)) != 0 &&
                   readU32(readPtr(self + 0x00u) + 0x274u) != readU32(self + 0x274u)) {
            callVoid(0x02ece3d4u, readPtr(self + 0x268u), 0u);
        }
        if (callS32(0x02ece3e4u, readPtr(self + 0x268u)) == 0) {
            return;
        }
    }

    u8* const animC = readPtr(self + 0x270u);
    if (animC != nullptr) {
        u8* const root = readPtr(self + 0x00u);
        u32 flagA = 0u;
        u32 flagB = 0u;
        if (root != nullptr) {
            const u32 bits = readU32(root + 0x1cu);
            flagB = (bits >> 3) & 1u;
            flagA = (bits >> 2) & 1u;
        }
        callVoid(0x02e715e0u, animC, flagA, flagB);
    }
}

u8* createLayoutAnimNode_03009c58(u8* self, u8* heap, u32 insertMode, u8* parentPane,
                                  u8* nameSafeStr, u8* listHead, s32 runSetupA, s32 runSetupB) {
    if (parentPane == nullptr || listHead == nullptr) {
        return nullptr;
    }

    u8* const mem = callPtr(0x0308e5a0u, 0x58u, heap, 4u);
    if (mem == nullptr) {
        return nullptr;
    }

    vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);
    u8* const node = callPtr(0x03a2fbc4u, mem, parentPane, readPtr(nameSafeStr + 0x00u), 0u);
    if (node != nullptr) {
        if (insertMode == 0u) {
            if (readPtr(listHead + 0x0cu) != nullptr) {
                callVoid(0x03c49e80u, readPtr(listHead + 0x0cu), listHead, readPtr(node + 0x0cu));
            }
        } else if (insertMode == 1u) {
            u8* const subList = readPtr(listHead + 0x0cu);
            if (subList != nullptr) {
                u8* const headItem = readPtr(listHead + 0x00u);
                if (headItem == subList + 0x14u || headItem == nullptr) {
                    callVoid(0x03c49e20u, subList, readPtr(node + 0x0cu));
                } else {
                    callVoid(0x03c49e80u, subList, headItem, readPtr(node + 0x0cu));
                }
            }
        } else if (insertMode < 3u) {
            callVoid(0x03c49e50u, listHead, readPtr(node + 0x0cu));
        } else if (insertMode == 3u) {
            callVoid(0x03c49e20u, listHead, readPtr(node + 0x0cu));
        }

        if (runSetupA != 0) {
            callVoid(0x03009724u, self, heap, parentPane, node);
        }
        if (runSetupB != 0) {
            callVoid(0x030098f0u, self, heap, parentPane, node);
        }
    }
    return node;
}

u32 lookupSaveFlagValue_03085a40(u8* keySafeStr) {
    u8* const flagMgr = readGuestPtr(0x1046ca84u);
    if (flagMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0cu>> outHandle;
        u8* const queryCtx = outHandle.ptr()->data() + 0x04u;
        callVoid(0x0396bd98u, queryCtx);
        vcallAt<void>(keySafeStr, 0x04u, 0x1cu);
        if (callS32(0x0310e564u, flagMgr, queryCtx, readPtr(keySafeStr + 0x00u), 1u) != 0 &&
            callS32(0x0310e678u, flagMgr, queryCtx, 0xf535e420u) != 0 &&
            callS32(0x0310e678u, flagMgr, queryCtx, 0x14185415u) != 0) {
            writeU32(outHandle.ptr()->data() + 0x00u, callU32(0x0310da64u, queryCtx));
            u8* const observer = readGuestPtr(0x1046ce34u);
            if (observer != nullptr && (readU32(observer + 0x18u) & 1u) != 0u &&
                (readU32(observer + 0x14u) & 2u) != 0u) {
                callVoid(0x0316bc80u, observer, outHandle.ptr()->data() + 0x00u);
            }
            return readU32(outHandle.ptr()->data() + 0x00u);
        }
    }
    return 0u;
}

void updatePauseMenuOverlay_02ea6288(u8* self) {
    if (readU8(self + 0x14u) == 0u) {
        return;
    }

    u8* const module = getModuleEntryIfActive(0x2au, 0x10486710u, 0x104917f0u, 0x10219004u);
    if (module != nullptr && callS32(0x03a3e8e8u, module) == 0) {
        writeGuestU8(0x1046991cu, static_cast<u8>(callU32(0x02ea3f34u, self, 0u)));
        writeGuestU8(0x1046991du, static_cast<u8>(callU32(0x02ea3f6cu, self)));
    }
    if (readS32(self + 0x4e8u) >= 0) {
        writeS32(self + 0x4e8u, readS32(self + 0x4e8u) - 1);
    }
    callVoid(0x02ea3f7cu, self);
    callVoid(0x02ea5f6cu, self);
    if (readU8(self + 0x4ecu) != 0u && callS32(0x03060e78u, self + 0x4f0u) != 0) {
        callVoid(0x02f04040u, readGuestPtr(0x10469908u));
        writeU8(self + 0x4ecu, 0u);
    }
}

u32 dispatchShopButtonAction_02b4cde0(u8* self) {
    if (callS32(0x02b36664u, self + 0x110u) == 0) {
        return 0u;
    }

    u8* const actionPtr = self + 0x134u;
    const u32 slotState = callU32(0x02b4836cu, readU32(self + 0x94u), self + 0x138u);
    u8* targetSlot = self;
    if (slotState - 2u < 9u) {
        targetSlot = self + slotState * 0x10u - 0x20u;
    }
    if (readS32(actionPtr) == 5) {
        writeU32(self + 0x148u, readU32(self + 0x148u) | 4u);
    } else {
        botw::GuestLocal<botw::be<u32>> keyWord;
        *keyWord.ptr() = readU32(targetSlot + 0x00u);
        u8* const res = vcallAt<u8*>(self, 0x150u, 0x5cu, keyWord.ptr());
        if (readU32(res + 0x04u) == readU32(actionPtr)) {
            writeU32(targetSlot + 0x04u, readU32(actionPtr));
        }
        if (readS32(actionPtr) == 2) {
            writeU32(self + 0x148u, readU32(self + 0x148u) & 0xfffffffeu);
        }
    }
    return 1u;
}

void updateBoundActorStatus_02b86014(u8* self) {
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x0cu, readGuestU32(0x101b0e08u));
    if (callS32(0x02b85cf0u, self) != 0) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
        writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
        writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
        writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

        u8* lock = nullptr;
        resolveActorHandle(actorHandle.ptr()->data(), self, 0x101b0de8u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        callVoid(0x030e0bd0u, actorHandle.ptr()->data(), 0u);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    }
}

u32 queryActorLinkMetricA_02b70d04(const u8* actorLink, u32 param) {
    return queryActorLinkWithArgU32(actorLink, param, 0x101afe98u, 0x02b70c9cu);
}

u32 queryActorLinkMetricB_02b71cf8(const u8* actorLink, u32 param) {
    return queryActorLinkWithArgU32(actorLink, param, 0x101afe98u, 0x02b71c84u);
}

u32 queryActorLinkMetricC_02b722a4(const u8* actorLink, u32 param) {
    return queryActorLinkWithArgU32(actorLink, param, 0x101afe98u, 0x02af6cf0u);
}

void refreshPlayerActorState_02b5794c(u8* self) {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr != nullptr) {
        writeU32(self + 0x230u, queryActorLinkU32(playerMgr + 0x34u, 0x101af784u, 0x030e7854u));
    }
}

u32 dispatchActorLinkAction_02e5a870(const u8* actorLink, u32 actionArg) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e4160u, actorHandle.ptr()->data(), actionArg);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return 1u;
}

void triggerShopTabTransition_02fed9a0(u8* self) {
    botw::GuestLocal<botw::be<u32>> msgId;
    *msgId.ptr() = 0x07800001u;
    callVoid(0x0300a114u, self, msgId.ptr(), 0u);

    if (readS32(self + 0x1bbcu) == 0) {
        const u32 tabIdx = readU8(self + 0x1dc8u);
        u8* const baseTabPtr = self + 0x1dbcu;
        if (readPtr((tabIdx < 3u) ? (baseTabPtr + tabIdx * 4u) : baseTabPtr) != nullptr) {
            callVoid(0x02f06960u, readPtr((tabIdx < 3u) ? (baseTabPtr + tabIdx * 4u) : baseTabPtr),
                     1u);
        }
    } else {
        u8* const subCtrl = callPtr(0x03a28768u, readPtr(self + 0x1cu), readU32(self + 0x1ec0u));
        if (subCtrl != nullptr) {
            vcallAt<void>(subCtrl, 0x10u, 0x64u, 1u);
        }
    }

    callVoid(0x03a403fcu, self, readU32(self + 0x1ec0u));
    if (callS32(0x030806a4u) == 0 && callS32(0x02a10068u, readGuestPtr(0x104636b0u)) == 0) {
        callVoid(0x02fed884u, self, 0u, 0u);
        callVoid(0x02fed884u, self, 1u, 0u);
    }
}

void broadcastUiSoundEvent_02b4179c(u8* self) {
    if (self == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x8cu>> scratch;
    u8* const safeStr = scratch.ptr()->data() + 0x00u;
    u8* const bufStr = scratch.ptr()->data() + 0x08u;

    writeU32(safeStr + 0x00u, readU32(self + 0x04u));
    writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
    callVoid(0x0339c4b4u, safeStr);

    writePtr(bufStr + 0x00u, bufStr + 0x0cu);
    writeU32(bufStr + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(bufStr + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, bufStr);

    writeU8(readPtr(bufStr + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(bufStr + 0x04u, 0x101adf60u);
    vcallAt<void>(safeStr, 0x04u, 0x1cu);
    callVoid(0x030b0e10u, bufStr, guestPtr(0x101ae1ecu), readU32(safeStr + 0x00u));

    u8* const sndMgr = readGuestPtr(0x1046d5b0u);
    if (((readU32(sndMgr + 0x730u) >> 0x12) & 1u) == 0u && readU8(sndMgr + 0x716u) == 0u &&
        callS32(0x032163ccu, readPtr(readPtr(sndMgr + 0x70cu)), 1u, bufStr, readU8(sndMgr + 0x714u),
                0u, 0u) != 0 &&
        readU8(sndMgr + 0x715u) != 0u) {
        callVoid(0x032163ccu, readPtr(readPtr(sndMgr + 0x710u)), 1u, bufStr,
                 readU8(sndMgr + 0x714u), 0u, 0u);
    }
}

bool acquirePlayerActorHandle_02d41c94(u8* outActorHandle) {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return false;
    }

    if (readS32(playerMgr + 0x38u) == -1) {
        callVoid(0x031f9dc0u, outActorHandle, nullptr);
    } else {
        u8* lock = nullptr;
        resolveActorHandle(outActorHandle, playerMgr + 0x34u, 0x101e28d4u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }
    return readU32(outActorHandle + 0x04u) != 0u;
}

u8* acquireSecondaryPlayerHandle_02e5b7d8(u8* outActorHandle) {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return nullptr;
    }

    u8* result = nullptr;
    if (readS32(playerMgr + 0x44u) == -1) {
        callVoid(0x031f9dc0u, outActorHandle, nullptr);
    } else {
        u8* lock = nullptr;
        result = resolveActorHandle(outActorHandle, playerMgr + 0x40u, 0x102161d8u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }
    return result;
}

u8* initActorWatchEntry_02c1934c(u8* self, u8* actor) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0312a644u, self, actor);
    writeU32(self + 0x00u, 0x101c06bcu);

    u8* const flagsSlot = memberSlotOrAlloc(self, 0x10u, 4u);
    if (flagsSlot != nullptr) {
        writeU32(flagsSlot, 0x1f01fu);
    }

    u8* const idSlot = memberSlotOrAlloc(self, 0x14u, 2u);
    if (idSlot != nullptr) {
        writeU16(idSlot, 0xffffu);
    }

    u8* const listOuter = memberSlotOrAlloc(self, 0x18u, 0x0cu);
    if (listOuter != nullptr) {
        u8* const listInner = memberSlotOrAlloc(listOuter, 0u, 0x0cu);
        if (listInner != nullptr) {
            writePtr(listInner + 0x04u, listInner);
            writeU32(listInner + 0x08u, 0u);
            writePtr(listInner + 0x00u, listInner);
        }
    }

    writeU8(self + 0x24u, 0u);
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x30cu) != 0) {
        writeU32(self + 0x10u, readU32(self + 0x10u) | 0x800u);
    }
    return self;
}

void updateTargetLockMarkerPos_02bd6bf4(u8* self) {
    botw::GuestLocal<std::array<u8, 0x10u>> actorSet;
    callVoid(0x0378dca0u, actorSet.ptr()->data());
    callVoid(0x02bd6b08u, self, actorSet.ptr()->data());

    if (callS32(0x0378da88u, actorSet.ptr()->data()) != 0) {
        u8* const actor = callPtr(0x0378de50u, actorSet.ptr()->data(), 0u, 0u);
        if (readGuestS32(0x10485cd8u) == 0) {
            writeGuestS32(0x10485cd8u, 1);
            writeGuestU32(0x10485cdcu, 0x101ba810u);
        }
        if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
            const u32 boneIdx = callU32(0x02e5b520u);
            if (callS32(0x0378da58u, actorSet.ptr()->data(), boneIdx) != 0) {
                u8* const posVec = callPtr(0x037988bcu, actor);
                writeU32(self + 0x11cu, readU32(posVec + 0x00u));
                writeU32(self + 0x120u, readU32(posVec + 0x04u));
                writeU32(self + 0x124u, readU32(posVec + 0x08u));
                callVoid(0x0378da14u, actorSet.ptr()->data());
                return;
            }
            writeU32(self + 0x11cu, readU32(actor + 0x204u));
            writeU32(self + 0x120u, readU32(actor + 0x214u));
            writeU32(self + 0x124u, readU32(actor + 0x224u));
        }
    }
    callVoid(0x0378da14u, actorSet.ptr()->data());
}

u32 tryCloseMenuAndNotify_02e8f52c(u8* self) {
    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x10218d18u);
    if ((module == nullptr ||
         (callS32(0x03a3e880u, module) == 0 && callS32(0x03a3e8acu, module) == 0)) &&
        callS32(0x03089a58u) == 0) {
        writeU32(self + 0x10u, 1u);
        callVoid(0x02f74348u, 0u);
        callVoid(0x02f40838u, 0u, 0xffffffffu, guestPtr(0x10549fecu));
        writeU32(self + 0x2cu, 0u);
        return 1u;
    }
    return 0u;
}

u32 queryPlayerLinkStatusA_02b6d3f0(const u8* actorLink) {
    return queryActorLinkU32(actorLink, 0x101afe98u, 0x02b6d310u);
}

u32 queryPlayerLinkStatusB_02b7a720(const u8* actorLink) {
    return queryActorLinkU32(actorLink, 0x101afe98u, 0x030e1c50u);
}

void updateAudioFadeSwitch_02e9908c(u8* self) {
    u8* const audioState = readPtr(readPtr(readGuestPtr(0x1046d5b0u) + 0x710u));
    if (readS32(audioState + 0xf4u) == 0 && readS32(audioState + 0x108u) == 0) {
        return;
    }

    const s32 onFlag = readS32(self + 0x40u);
    u32 active = 0u;
    if (onFlag != -1 && readS32(self + 0x30u) != -1) {
        const s32 mode = readS32(self + 0x44u);
        if (mode == 0) {
            if (callS32(0x02e141ccu, onFlag, 0u) != 0) {
                active = 1u;
            }
        } else if (mode == 1 && callS32(0x02e146a4u, onFlag, 0u) > 0) {
            active = 1u;
        }
    }

    const s32 offFlag = readS32(self + 0x48u);
    if (offFlag != -1 && readS32(self + 0x30u) != -1) {
        const s32 mode = readS32(self + 0x4cu);
        if (mode == 0) {
            if (callS32(0x02e141ccu, offFlag, 0u) != 0) {
                active = 0u;
            }
        } else if (mode == 1 && callS32(0x02e146a4u, offFlag, 0u) > 0) {
            active = 0u;
        }
    }

    vcallAt<void>(self, 0x3cu, 0xccu, active);
}

void finalizePauseScreenExit_02f58f80(u8* self) {
    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022e50cu);
    if (module != nullptr) {
        callVoid(0x02f4df08u, module, 1u, 0u);
        const u32 paramA = readGuestU32(0x10549db0u);
        const u32 paramB = readGuestU32(0x10549db4u);
        const u32 paramC = readGuestU32(0x1022e774u);
        u8* const subObj = readPtr(readPtr(self + 0x18u) + 0x0cu);
        writeU32(subObj + 0x1cu, paramA);
        writeU32(subObj + 0x24u, paramC);
        writeU8(subObj + 0x44u, readU8(subObj + 0x44u) | 0x10u);
        writeU32(subObj + 0x20u, paramB);
    }

    callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x105327bcu));
    writeGuestU8(0x1046a05cu, 0u);
    writeGuestU16(0x10533088u, readGuestU16(0x10533088u) & 0xfffeu);
}

BOTW_EXPORT(0x02e179c8, &uking::ui::dispatchFlagLookup_02e179c8);
BOTW_EXPORT(0x02c51324, &uking::ui::initScreenPageControl_02c51324);
BOTW_EXPORT(0x02b4d2e8, &uking::ui::lookupActionDispatchEntry_02b4d2e8);
BOTW_EXPORT(0x02db0a90, &uking::ui::initActorCaptureWidget_02db0a90);
BOTW_EXPORT(0x02b13314, &uking::ui::initSubScreenEventHelper_02b13314);
BOTW_EXPORT(0x02f34ecc, &uking::ui::initMenuLabelInfo_02f34ecc);
BOTW_EXPORT(0x02c57f80, &uking::ui::initScreenDataEntry_02c57f80);
BOTW_EXPORT(0x02e77ac8, &uking::ui::updateGridScrollerState_02e77ac8);
BOTW_EXPORT(0x03009c58, &uking::ui::createLayoutAnimNode_03009c58);
BOTW_EXPORT(0x03085a40, &uking::ui::lookupSaveFlagValue_03085a40);
BOTW_EXPORT(0x02ea6288, &uking::ui::updatePauseMenuOverlay_02ea6288);
BOTW_EXPORT(0x02b4cde0, &uking::ui::dispatchShopButtonAction_02b4cde0);
BOTW_EXPORT(0x02b86014, &uking::ui::updateBoundActorStatus_02b86014);
BOTW_EXPORT(0x02b70d04, &uking::ui::queryActorLinkMetricA_02b70d04);
BOTW_EXPORT(0x02b71cf8, &uking::ui::queryActorLinkMetricB_02b71cf8);
BOTW_EXPORT(0x02b722a4, &uking::ui::queryActorLinkMetricC_02b722a4);
BOTW_EXPORT(0x02b5794c, &uking::ui::refreshPlayerActorState_02b5794c);
BOTW_EXPORT(0x02e5a870, &uking::ui::dispatchActorLinkAction_02e5a870);
BOTW_EXPORT(0x02fed9a0, &uking::ui::triggerShopTabTransition_02fed9a0);
BOTW_EXPORT(0x02b4179c, &uking::ui::broadcastUiSoundEvent_02b4179c);
BOTW_EXPORT(0x02d41c94, &uking::ui::acquirePlayerActorHandle_02d41c94);
BOTW_EXPORT(0x02e5b7d8, &uking::ui::acquireSecondaryPlayerHandle_02e5b7d8);
BOTW_EXPORT(0x02c1934c, &uking::ui::initActorWatchEntry_02c1934c);
BOTW_EXPORT(0x02bd6bf4, &uking::ui::updateTargetLockMarkerPos_02bd6bf4);
BOTW_EXPORT(0x02e8f52c, &uking::ui::tryCloseMenuAndNotify_02e8f52c);
BOTW_EXPORT(0x02b6d3f0, &uking::ui::queryPlayerLinkStatusA_02b6d3f0);
BOTW_EXPORT(0x02b7a720, &uking::ui::queryPlayerLinkStatusB_02b7a720);
BOTW_EXPORT(0x02e9908c, &uking::ui::updateAudioFadeSwitch_02e9908c);
BOTW_EXPORT(0x02f58f80, &uking::ui::finalizePauseScreenExit_02f58f80);

} // namespace uking::ui
