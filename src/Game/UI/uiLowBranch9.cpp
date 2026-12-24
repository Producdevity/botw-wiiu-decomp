#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;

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

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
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

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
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

[[maybe_unused]] inline void initBufferedSafeString(u8* slot, u32 bufSize) {
    u8* const bufImpl = memberSlotOrAlloc(slot, 0u, 0x0cu);
    if (bufImpl != nullptr) {
        u8* const strBase = memberSlotOrAlloc(bufImpl, 0u, 8u);
        if (strBase != nullptr) {
            writePtr(strBase + 0x00u, slot + 0x0cu);
            writeU32(strBase + 0x04u, kSafeStringVtblAddr);
        }
        writeU32(bufImpl + 0x08u, bufSize);
        writeU32(bufImpl + 0x04u, kBufferedSafeStringVtblAddr);
        callVoid(0x030b0fbcu, bufImpl);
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

[[maybe_unused]] inline u32 computeBamAtan2(f32 x, f32 y, f32 zero) {
    if (y == zero && x == zero) {
        return 0u;
    }
    if (y < zero) {
        if (x < zero) {
            if (x < y) {
                return 0xc0000000u - static_cast<u32>(callS32(0x030ab9a0u, y / x));
            }
            return static_cast<u32>(callS32(0x030ab9a0u, x / y)) + 0x80000000u;
        }
        if (-y < x) {
            return static_cast<u32>(callS32(0x030ab9a0u, -(y / x))) + 0x40000000u;
        }
        return 0x80000000u - static_cast<u32>(callS32(0x030ab9a0u, -(x / y)));
    }
    if (x < zero) {
        if (y < -x) {
            return static_cast<u32>(callS32(0x030ab9a0u, -(y / x))) + 0xc0000000u;
        }
        return 0u - static_cast<u32>(callS32(0x030ab9a0u, -(x / y)));
    }
    if (y < x) {
        return 0x40000000u - static_cast<u32>(callS32(0x030ab9a0u, y / x));
    }
    return static_cast<u32>(callS32(0x030ab9a0u, x / y));
}

[[maybe_unused]] inline f32 rsqrtStepF32(f32 val, f32 eps, f32 half, f32 three) {
    if (eps < val) {
        const f32 est = 1.0f / std::sqrt(val);
        return std::fmaf(-(est * est), val, three) * (est * half);
    }
    return eps;
}

[[maybe_unused]] inline u8* createFilterCtrlCommon(u8* heap, u32 kind, u32 initBaseAddr,
                                                   u32 initExtAddr, u32 baseVtbl, u32 strVtbl,
                                                   u32 outerVtbl) {
    if (kind == 0u) {
        u8* const obj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
        return (obj != nullptr) ? callPtr(initBaseAddr, obj) : nullptr;
    }
    if (kind < 3u) {
        u8* const obj = callPtr(0x0308e5a0u, 0x48u, heap, 4u);
        if (obj == nullptr) {
            return nullptr;
        }
        callVoid(initBaseAddr, obj);
        u8* const outer = memberSlotOrAlloc(obj, 0x1cu, 0x2cu);
        writeU32(obj + 0x18u, baseVtbl);
        if (outer != nullptr) {
            u8* const inner = memberSlotOrAlloc(outer, 0u, 0x2cu);
            if (inner != nullptr) {
                initBufferedSafeString(inner, 0x20u);
                writeU32(inner + 0x04u, strVtbl);
                writeU8(readPtr(inner + 0x00u), readGuestU8(0x10263a00u));
            }
            writeU32(outer + 0x04u, outerVtbl);
        }
        return obj;
    }
    if (kind == 3u) {
        u8* const obj = callPtr(0x0308e5a0u, 0xa0u, heap, 4u);
        if (obj == nullptr) {
            return nullptr;
        }
        return callPtr(initExtAddr, obj);
    }
    u8* const obj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    return (obj != nullptr) ? callPtr(initBaseAddr, obj) : nullptr;
}

[[maybe_unused]] inline bool checkModuleActive(u32 slotIndex, u32 guardAddr, u32 rttiSlotAddr,
                                               u32 guardTag) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    const u32 count = readU32(mgr + 0x14u);
    u8* entryPtr = readPtr(mgr + 0x18u);
    if (slotIndex < count) {
        entryPtr += slotIndex * 4u;
    }
    u8* const module = readPtr(entryPtr);
    if (readGuestS32(guardAddr) == 0) {
        writeGuestS32(guardAddr, 1);
        writeGuestU32(rttiSlotAddr, guardTag);
    }
    return module != nullptr && vcallAt<s32>(module, 0x0cu, 0x14u, guestPtr(rttiSlotAddr)) != 0;
}

} // namespace

namespace uking::ui {

void updateCompassHeading_03078f08() {
    if (callS32(0x03070fc4u) == 0) {
        return;
    }
    u8* const mgr = readGuestPtr(0x1046bdd8u);
    const f32 vx = readF32(mgr + 0x64u);
    const f32 vy = readF32(mgr + 0x68u);
    const f32 vz = readF32(mgr + 0x6cu);
    const f32 zero = readGuestF32(0x1025cf84u);
    if (vx == zero && vy == zero && vz == zero) {
        return;
    }

    const u32 bam = computeBamAtan2(vx, vz, zero);
    const f64 bias = readGuestF64(0x1025d040u);
    const f32 scale = readGuestF32(0x1025d048u);
    const f32 offset = readGuestF32(0x1025d04cu);
    const f32 angle = static_cast<f32>(
        std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(bam)) - bias);
    callVoid(0x03080be8u, std::fmaf(angle, scale, offset));
}

void clearUiInputMaskBits_02e5f354(u8* self) {
    u8* const ctrl = readPtr(self + 0x04u);
    writeU32(self + 0x38u, 0u);
    if (ctrl == nullptr) {
        return;
    }

    constexpr std::array<u32, 7> kMaskBits = {0u, 8u, 9u, 10u, 2u, 12u, 6u};
    for (const u32 bitId : kMaskBits) {
        botw::GuestLocal<botw::be<u32>> maskArg;
        botw::GuestLocal<botw::be<u32>> wordArg;
        *maskArg.ptr() = bitId;
        const u32 bitMask = callU32(0x0332ec0cu, maskArg.ptr());
        *wordArg.ptr() = bitId;
        const u32 wordIdx = callU32(0x0332ebe4u, wordArg.ptr());
        const u32 off = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;
        writeU32(ctrl + 0x0cu + off, readU32(ctrl + 0x0cu + off) | bitMask);
        writeU32(ctrl + 0x14u + off, readU32(ctrl + 0x14u + off) & ~bitMask);
    }
}

void updateTabBarNavigation_02e89f44(u8* self) {
    writeU16(self + 0x24u, 0u);
    const u32 tabCount = callU32(0x02e89a1cu, self);
    const u32 curTab = callU32(0x02e89ab4u, self);
    const u32 curSub = callU32(0x02e89b4cu, self);

    const u32 prevCount = readU32(self + 0x18u);
    if (prevCount < tabCount) {
        if (readU32(self + 0x1cu) == curTab) {
            writeU16(self + 0x24u, readU16(self + 0x24u) | 4u);
        }
    } else if (tabCount < prevCount) {
        if (callS32(0x03089af8u) == 0) {
            writeU16(self + 0x24u, readU16(self + 0x24u) | 2u);
        } else if (curTab == readU32(self + 0x1cu)) {
            const u16 flags = readU16(self + 0x24u);
            writeU16(self + 0x24u, flags | 2u);
            if ((tabCount & 3u) == 0u) {
                writeU16(self + 0x24u, flags | 0x1002u);
            }
        }
    }

    const u32 prevTab = readU32(self + 0x1cu);
    writeU32(self + 0x18u, tabCount);
    bool checkTabChanged = true;
    u32 tabBefore = prevTab;
    if (prevTab < curTab) {
        if (readU32(self + 0x20u) < curSub) {
            tabBefore = readU32(self + 0x1cu);
            writeU16(self + 0x24u, readU16(self + 0x24u) | 0x0820u);
        } else {
            tabBefore = readU32(self + 0x1cu);
            writeU16(self + 0x24u, readU16(self + 0x24u) | 8u);
        }
    } else if (curTab < prevTab) {
        u32 bitIdx = 4u;
        if (readU32(self + 0x20u) != 0u && (prevTab - readU32(self + 0x20u)) == (curTab - curSub)) {
            bitIdx = 5u;
            writeU32(self + 0x20u, curSub);
        }
        tabBefore = readU32(self + 0x1cu);
        writeU16(self + 0x24u, readU16(self + 0x24u) | static_cast<u16>(1u << bitIdx));
    } else {
        checkTabChanged = false;
    }

    if (checkTabChanged && tabBefore != curTab) {
        writeU32(self + 0x1cu, curTab);
        callVoid(0x02e89bf4u, self);
    }

    writeU32(self + 0x20u, curSub);
    if (3u < (readU32(self + 0x18u) - 1u) || readU32(self + 0x1cu) <= readU32(self + 0x18u)) {
        writeU8(self + 0x26u, 0u);
        return;
    }
    if (callS32(0x03089a30u) == 0) {
        writeU16(self + 0x24u, readU16(self + 0x24u) | 1u);
        return;
    }
    writeU8(self + 0x26u, 1u);
}

u8* initPictureBookScreen_02fd9c08(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1d7cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03008710u, self);
    writeU32(self + 0x0cu, 0x10247dccu);
    writeU32(self + 0xa8u, 0x102482acu);
    writeU32(self + 0x10u, 0x1024829cu);
    writeU32(self + 0xa4u, 0x102482c4u);
    callVoid(0x02e72e0cu, self + 0x1b68u);

    u8* const pairSlot = memberSlotOrAlloc(self, 0x1bd4u, 0x0cu);
    if (pairSlot != nullptr) {
        u8* const inner = memberSlotOrAlloc(pairSlot, 0u, 0x0cu);
        if (inner != nullptr) {
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, 0u);
            writeU32(inner + 0x08u, 0u);
        }
    }

    writeU32(self + 0x1be4u, 0u);
    writeU8(self + 0x1becu, 0u);
    writeU8(self + 0x1bedu, 0u);
    writeU32(self + 0x1be8u, 99u);
    writeU32(self + 0x1be0u, 3u);

    u8* const flagSlot = memberSlotOrAlloc(self, 0x1beeu, 1u);
    if (flagSlot != nullptr) {
        u8* const innerFlag = memberSlotOrAlloc(flagSlot, 0u, 1u);
        if (innerFlag != nullptr) {
            writeU8(innerFlag, 0u);
        }
    }

    writeU32(self + 0x1bf0u, 0u);

    u8* const delegateSlot = memberSlotOrAlloc(self, 0x1bf4u, 0x10u);
    if (delegateSlot != nullptr) {
        u8* const innerDelegate = memberSlotOrAlloc(delegateSlot, 0u, 0x10u);
        if (innerDelegate != nullptr) {
            writePtr(innerDelegate + 0x04u, self);
            writeU32(innerDelegate + 0x00u, 0x10247a44u);
            writeU16(innerDelegate + 0x08u, 0u);
            writeU16(innerDelegate + 0x0au, 0xffffu);
            writeU32(innerDelegate + 0x0cu, 0x02fdd1d0u);
        }
        writeU32(delegateSlot + 0x00u, 0x10247a5cu);
    }

    u8* const ptrSlot = memberSlotOrAlloc(self, 0x1c04u, 4u);
    if (ptrSlot != nullptr) {
        writeU32(ptrSlot, 0u);
    }
    callVoid(0x030616acu, self + 0x1c08u);
    return self;
}

u8* createPhotoFilterCtrl_03025244(u8* unusedMgr, u8* heap, u32 kind) {
    (void)unusedMgr;
    return createFilterCtrlCommon(heap, kind, 0x03023d50u, 0x03024344u, 0x10254d60u, 0x102544f8u,
                                  0x10254528u);
}

u8* createAlbumFilterCtrl_0302bbac(u8* unusedMgr, u8* heap, u32 kind) {
    (void)unusedMgr;
    return createFilterCtrlCommon(heap, kind, 0x0302a700u, 0x0302acf4u, 0x10255df8u, 0x10255378u,
                                  0x102553a8u);
}

u32 isAnyMainQuestActive_02c0ba30() {
    u8* const mgr = readGuestPtr(0x10463798u);
    if (mgr == nullptr) {
        return 0u;
    }

    constexpr std::array<u32, 5> kQuestIds = {2u, 3u, 4u, 6u, 7u};
    for (const u32 questId : kQuestIds) {
        if (((readU32(mgr + 0x4cu) >> 4) & 1u) != 0u && callS32(0x02a2d920u, mgr, questId) != 0) {
            return 1u;
        }
    }
    return 0u;
}

void updateQuestMarkerSlot_02bc2d7c(u8* self, u32 idx) {
    const u32 slotOff = (idx < 3u) ? (idx * 4u) : 0u;
    if (readS32(self + 0xb8u + slotOff) == 0) {
        return;
    }

    if (readS32(self + 0xacu + slotOff) == 2 && readS32(self + 0xb8u + slotOff) == 1) {
        const u32 linkOff = (idx < 3u) ? (idx * 0x0cu) : 0u;
        if (callS32(0x0378da88u, self + 0xc4u + linkOff) == 0) {
            writeS32(self + 0xacu + slotOff, 1);
        }
    }
    if (readS32(self + 0xacu + slotOff) == 1) {
        callVoid(0x02bc2988u, self, idx);
    }
    if (readS32(self + 0xacu + slotOff) != 1) {
        callVoid(0x02bc2b78u, self, idx);
    }
}

u32 getHeapAllocBlockSize_030a65bc(u8* heap, u8* ptr, s32 align) {
    if (ptr == nullptr) {
        return 0u;
    }
    if (vcallAt<s32>(heap, 0x0cu, 0x8cu, ptr) == 0) {
        return 0u;
    }
    if (((readU16(heap + 0x90u) >> 1) & 1u) != 0u) {
        return 0u;
    }

    u8* lock = nullptr;
    if ((readU16(heap + 0x90u) & 1u) != 0u) {
        lock = heap + 0x54u;
        callVoid(0x030bb668u, lock);
    }

    const u32 tag = readU32(ptr - 4);
    u8* block = ((tag & 1u) == 0u) ? (ptr - 0x10u) : guestPtr(tag - 1u);
    if (block == nullptr) {
        callVoid(0x030a6494u, heap);
        callVoid(0x030a6528u, heap);
    } else if (readU16(block + 0x08u) == readU16(heap + 0x92u)) {
        callVoid(0x0308e808u, block + readU32(heap + 0xb4u));
        writeU32(heap + 0xb0u, readU32(heap + 0xb0u) - 1u);
        const u16 pad = readU16(block + 0x0au);
        writeU16(block + 0x0au, 0u);
        writeU32(block + 0x0cu, readU32(block + 0x0cu) + static_cast<u32>(pad));
        u8* const merged = callPtr(0x030a6140u, heap, block);
        const s32 signMask = align >> 31;
        const s32 absAlign = (align ^ signMask) - signMask;
        const u32 blockSize = readU32(merged + 0x0cu);
        if (absAlign < 5) {
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return blockSize;
        }
        const u32 dataAddr =
            guestAddrOf(merged) + static_cast<u32>(readU16(merged + 0x0au)) + 0x10u;
        const u32 alignMask = static_cast<u32>(absAlign - 1);
        const u32 alignedAddr = (dataAddr + static_cast<u32>(absAlign) - 1u) & ~alignMask;
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        return (blockSize + dataAddr) - alignedAddr;
    }

    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return 0u;
}

void bindQuestActorName_02c0f898(u8* self, u8* actor) {
    if (actor == nullptr) {
        return;
    }
    if (readS32(actor + 0xfcu) == 0) {
        u8* const flagsPtr = readPtr(actor + 0x4fcu);
        if (flagsPtr == nullptr || ((readU32(flagsPtr) >> 17) & 1u) == 0u) {
            return;
        }
    }

    u8* const actorLink = callPtr(0x031f6990u, actor);
    if (callS32(0x0378da88u, actorLink) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101c011cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e005cu, actorHandle.ptr()->data(), self + 0x200u);
    u8* const strObj = callPtr(0x030e3a9cu, actorHandle.ptr()->data());
    if (callS32(0x037d1664u, strObj) == 0) {
        u8* const resolvedStr = callPtr(0x030e3a9cu, actorHandle.ptr()->data());
        callVoid(0x03c6fe5cu, resolvedStr, self + 0x2f0u);
    }
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
}

u32 canUseMasterCycle_02b62774() {
    u8* const uiState = readGuestPtr(0x1047c258u);
    if (uiState != nullptr &&
        readF32(readPtr(uiState + 0x4cu) + 0x04u) < readGuestF32(0x101afd08u)) {
        return 1u;
    }
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), playerMgr + 0x34u, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02d3cb08u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 resolvePlayerActorHandle_02fb5310(u8* unusedSelf, u8* outHandle) {
    (void)unusedSelf;
    u8* const playerMgr = readGuestPtr(0x10469a30u);
    if (playerMgr != nullptr) {
        u8* const actorLink = playerMgr + 0x100u;
        if (callS32(0x0378da88u, actorLink) != 0) {
            if (readS32(playerMgr + 0x104u) == -1) {
                callVoid(0x031f9dc0u, outHandle, nullptr);
                return 1u;
            }
            u8* const lock = callPtr(0x0378d87cu, readU32(actorLink));
            u8* actor = callPtr(0x0378d8dcu, readU32(actorLink), readU32(playerMgr + 0x104u),
                                readU8(playerMgr + 0x108u));
            if (actor != nullptr) {
                if (readGuestS32(0x10485cd8u) == 0) {
                    writeGuestS32(0x10485cd8u, 1);
                    writeGuestU32(0x10485cdcu, 0x10240ed8u);
                }
                if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                    actor = nullptr;
                }
                callVoid(0x031f9dc0u, outHandle, actor);
            }
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return 1u;
        }
    }

    u8* const fallbackMgr = readGuestPtr(0x1046ce48u);
    if (fallbackMgr == nullptr || callS32(0x03172cc0u, fallbackMgr, outHandle) == 0) {
        return 0u;
    }
    return 1u;
}

u32 assignActorToSlot_02b3322c(u8* self, u8* outSlot) {
    if (callS32(0x0378da88u, self) == 0) {
        return 0u;
    }
    if (callS32(0x0378af6cu, outSlot) != 0) {
        callVoid(0x0378b1f0u, outSlot, 0u);
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self, 0x101ace34u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e58b0u, actorHandle.ptr()->data(), outSlot, 0u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return 1u;
}

u32 startLayoutAnimEntry_02ec606c(u8* self, u8* unusedArg, u8* nameStr, u32 val_4, u32 val_5) {
    if (callS32(0x02ec5ce4u, self, unusedArg) == 0) {
        return 0u;
    }
    callVoid(0x0306d418u, self + 0x20u, nameStr);
    writeU32(self + 0x74u, val_4);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x6cu, 1u);
    writeU32(self + 0x7cu, callU32(0x02ec43c0u, self, self + 0x20u));
    writeU32(self + 0xb0u, val_5);
    callVoid(0x02ec47a8u, self);

    if (checkModuleActive(0x16u, 0x10491928u, 0x1049192cu, 0x1021bfb0u)) {
        u8* const mgr = readGuestPtr(0x1047e650u);
        u8* entryPtr = readPtr(mgr + 0x18u);
        if (0x16u < readU32(mgr + 0x14u)) {
            entryPtr += 0x16u * 4u;
        }
        if (callS32(0x03a3e4dcu, readPtr(entryPtr)) != 0) {
            writeU32(self + 0x94u, 4u);
            return 1u;
        }
        writeU32(self + 0x94u, 5u);
        return 1u;
    }
    writeU32(self + 0x94u, 4u);
    return 1u;
}

void enterPauseTabView_02f7d698(u8* self) {
    writeGuestU32(0x1046a580u, 6u);
    const s32 mode = readS32(self + 0x1b68u);
    u32 srcOff = 0x1b7cu;
    if (mode == 3 || mode == 7) {
        srcOff = 0x1b80u;
    } else if (mode == 5 || mode == 6) {
        srcOff = 0x1b84u;
    }
    const u32 anim = callU32(0x03a3faccu, self, readU32(self + srcOff));
    callVoid(0x03a40334u, self, anim);
    writeU32(self + 0x84u, 0u);

    if (checkModuleActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x10232b64u)) {
        u8* const mgr = readGuestPtr(0x1047e650u);
        u8* entryPtr = readPtr(mgr + 0x18u);
        if (0x2cu < readU32(mgr + 0x14u)) {
            entryPtr += 0x2cu * 4u;
        }
        callVoid(0x02f4d5d8u, readPtr(entryPtr));
    }
    callVoid(0x03a3fd18u, self);
}

void closePauseMenuView_02f615b8(u8* self) {
    if (checkModuleActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022f5d0u)) {
        u8* const mgr = readGuestPtr(0x1047e650u);
        u8* entryPtr = readPtr(mgr + 0x18u);
        if (0x2cu < readU32(mgr + 0x14u)) {
            entryPtr += 0x2cu * 4u;
        }
        callVoid(0x02f4df08u, readPtr(entryPtr), 1u, 0u);
        const u32 colorX = readGuestU32(0x10549db0u);
        const u32 colorY = readGuestU32(0x10549db4u);
        const u32 colorZ = readGuestU32(0x1022f87cu);
        u8* const pane = readPtr(readPtr(self + 0x18u) + 0x0cu);
        writeU8(pane + 0x44u, readU8(pane + 0x44u) | 0x10u);
        writeU32(pane + 0x20u, colorY);
        writeU32(pane + 0x1cu, colorX);
        writeU32(pane + 0x24u, colorZ);
    }

    callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10533f1cu));
    u8* const uiRoot = readGuestPtr(0x104698f8u);
    callVoid(0x02ea9d94u, uiRoot);
    callVoid(0x02ea4564u, uiRoot);
    callVoid(0x02e90bfcu, uiRoot + 0x648u);

    botw::GuestLocal<std::array<u8, 8u>> vecTemp;
    callVoid(0x02ea9178u, uiRoot, vecTemp.ptr()->data());
    callVoid(0x02e90c50u, uiRoot + 0x648u, vecTemp.ptr()->data());
    callVoid(0x02eaa154u, uiRoot, 0u);

    u8* tabCtrl = readPtr(self + 0x1b68u);
    if (tabCtrl != nullptr) {
        if ((readU8(tabCtrl + 0x870bu) & 1u) == 0u) {
            callVoid(0x02efdef4u, tabCtrl);
            tabCtrl = readPtr(self + 0x1b68u);
        }
        writeU32(tabCtrl + 0x86b0u, 0xffffffffu);
    }
}

void setWidgetVisibleState_02e7e9bc(u8* self, u32 visible) {
    const u32 curFlags = readU32(self + 0x18u);
    const u32 wasVisible = curFlags & 1u;
    if (wasVisible == visible) {
        return;
    }

    if (visible == 0u) {
        writeU32(self + 0x18u, curFlags & 0xfffffffeu);
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x24u, 0u);
        u8* const anim = readPtr(self + 0x2a0u);
        if (anim != nullptr) {
            if (readU8(anim + 0x04u) != 0u) {
                writeU8(anim + 0x04u, 0u);
                vcallAt<void>(anim, 0x08u, 0x4cu);
            }
            writeU32(self + 0x2a0u, 0u);
        }
        callVoid(0x02e7e28cu, self, 0u);
        callVoid(0x02e7b984u, self, 1u);
    } else {
        writeU32(self + 0x18u, curFlags | 1u);
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x24u, 0u);
        callVoid(0x02e7bcb8u, self);
        callVoid(0x02e7e28cu, self, visible);
        callVoid(0x02e7b984u, self, 1u);
        if (wasVisible == 0u) {
            callVoid(0x02e7c674u, self, readU32(self + 0x29cu));
        }
        return;
    }

    u8* const owner = readPtr(self + 0x3cu);
    if (readU32(owner + 0x84u) != 0u && callS32(0x02e7e874u, self, readU32(owner + 0x84u)) >= 0) {
        writeU32(owner + 0x84u, 0u);
    }
}

u32 stepCutsceneOverlay_02e85424(u8* self, u8* anim) {
    u32 state = 0u;
    if (anim == nullptr) {
        state = 4u;
        writeU32(self + 0xa0u, 4u);
    } else {
        state = readU32(self + 0xa0u);
        if (state == 0u) {
            if (callS32(0x02e851d4u, self, guestPtr(0x1052b364u)) != 0) {
                writeU32(self + 0xa0u, 1u);
            }
            return 0u;
        }
        if (state == 1u) {
            vcallAt<void>(anim, 0x14u, 0xacu, readGuestF32(0x10218290u));
            writeU32(self + 0xa0u, 2u);
        }
    }

    if (2u < state) {
        if (state != 3u) {
            return 1u;
        }
        if (callS32(0x02e851d4u, self, self + 0x98u) != 0) {
            writeU32(self + 0xa0u, 4u);
        }
        return 0u;
    }

    const u32 maxFrameInt = callU32(0x03c457dcu, anim);
    const f32 maxFrame = static_cast<f32>(
        std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(maxFrameInt)) -
        readGuestF64(0x10218300u));
    if (readF32(anim + 0x0cu) == maxFrame || (readU8(anim + 0x33u) & 1u) != 0u) {
        writeU32(self + 0xa0u, 3u);
    }
    return 0u;
}

u32 getBoundActorKind_02b7d284(u8* self) {
    if (readS32(self + 0x38u) != 2 || callS32(0x0378da88u, self + 0x24u) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self + 0x24u, 0x101b0918u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 kind = callU32(0x030e0f04u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return kind;
}

void updateAmiiboPaneState_02e6670c(u8* self) {
    if (!checkModuleActive(1u, 0x10490c20u, 0x104916c0u, 0x10216778u)) {
        return;
    }
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* entryPtr = readPtr(mgr + 0x18u);
    if (1u < readU32(mgr + 0x14u)) {
        entryPtr += 4u;
    }
    if (callS32(0x03040220u, readPtr(entryPtr)) == 0) {
        return;
    }

    u8* const gameData = readGuestPtr(0x1046cd60u);
    if (gameData != nullptr) {
        if ((readU8(gameData + 0x4a0u) & 2u) != 0u) {
            callVoid(0x03625e5cu, self + 0x18u, guestPtr(0x1052a410u));
            return;
        }
        const u32 dataFlags = readU32(gameData + 0x78u);
        const u32 globalFlags = callU32(0x02e1a430u, 0u);
        if ((globalFlags >> 8) < (dataFlags >> 8) && callS32(0x0308060cu) == 0) {
            callVoid(0x03625e5cu, self + 0x18u, guestPtr(0x1052a440u));
            return;
        }
    }
    callVoid(0x03625e5cu, self + 0x18u, guestPtr(0x1052a4a0u));
}

u32 getActiveWeaponSlot_02b57ff8(u8* self) {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), playerMgr + 0x34u, 0x101af784u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    if (callS32(0x02b57c4cu, self) == 0) {
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return 0u;
    }
    const u32 slot = callU32(0x02d3ec34u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return slot;
}

void setActorLinkActive_02e2bad4(u8* self, s32 active) {
    const u8 curFlags = readU8(self + 0x148u);
    writeU8(self + 0x148u, (active == 0) ? (curFlags & 0xdfu) : (curFlags | 0x20u));
    if (callS32(0x0378da88u, self + 0x2cu) == 0 || active == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self + 0x2cu, 0x1021310cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e0bd0u, actorHandle.ptr()->data(), 0u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
}

BOTW_EXPORT(0x03078f08, &uking::ui::updateCompassHeading_03078f08);
BOTW_EXPORT(0x02e5f354, &uking::ui::clearUiInputMaskBits_02e5f354);
BOTW_EXPORT(0x02e89f44, &uking::ui::updateTabBarNavigation_02e89f44);
BOTW_EXPORT(0x02fd9c08, &uking::ui::initPictureBookScreen_02fd9c08);
BOTW_EXPORT(0x03025244, &uking::ui::createPhotoFilterCtrl_03025244);
BOTW_EXPORT(0x0302bbac, &uking::ui::createAlbumFilterCtrl_0302bbac);
BOTW_EXPORT(0x02c0ba30, &uking::ui::isAnyMainQuestActive_02c0ba30);
BOTW_EXPORT(0x02bc2d7c, &uking::ui::updateQuestMarkerSlot_02bc2d7c);
BOTW_EXPORT(0x030a65bc, &uking::ui::getHeapAllocBlockSize_030a65bc);
BOTW_EXPORT(0x02c0f898, &uking::ui::bindQuestActorName_02c0f898);
BOTW_EXPORT(0x02b62774, &uking::ui::canUseMasterCycle_02b62774);
BOTW_EXPORT(0x02fb5310, &uking::ui::resolvePlayerActorHandle_02fb5310);
BOTW_EXPORT(0x02b3322c, &uking::ui::assignActorToSlot_02b3322c);
BOTW_EXPORT(0x02ec606c, &uking::ui::startLayoutAnimEntry_02ec606c);
BOTW_EXPORT(0x02f7d698, &uking::ui::enterPauseTabView_02f7d698);
BOTW_EXPORT(0x02f615b8, &uking::ui::closePauseMenuView_02f615b8);
BOTW_EXPORT(0x02e7e9bc, &uking::ui::setWidgetVisibleState_02e7e9bc);
BOTW_EXPORT(0x02e85424, &uking::ui::stepCutsceneOverlay_02e85424);
BOTW_EXPORT(0x02b7d284, &uking::ui::getBoundActorKind_02b7d284);
BOTW_EXPORT(0x02e6670c, &uking::ui::updateAmiiboPaneState_02e6670c);
BOTW_EXPORT(0x02b57ff8, &uking::ui::getActiveWeaponSlot_02b57ff8);
BOTW_EXPORT(0x02e2bad4, &uking::ui::setActorLinkActive_02e2bad4);

} // namespace uking::ui
