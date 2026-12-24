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

[[maybe_unused]] inline void initFixedSafeStringSlot(u8* base, u32 offset, u32 allocSize,
                                                     u32 bufSize, u32 innerVtbl, u32 outerVtbl) {
    u8* const outer = memberSlotOrAlloc(base, offset, allocSize);
    if (outer == nullptr) {
        return;
    }
    u8* const inner = memberSlotOrAlloc(outer, 0u, allocSize);
    if (inner != nullptr) {
        initBufferedSafeString(inner, bufSize);
        writeU32(inner + 0x04u, innerVtbl);
        writeU8(readPtr(inner + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(outer + 0x04u, outerVtbl);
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

[[maybe_unused]] inline u8* getCheckedModule(u32 slotIdx, u32 guardFlagAddr, u32 rttiSlotAddr,
                                             u32 guardTag) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* entryPtr = readPtr(mgr + 0x18u);
    if (slotIdx < readU32(mgr + 0x14u)) {
        entryPtr += slotIdx * 4u;
    }
    u8* const module = readPtr(entryPtr);
    if (readGuestS32(guardFlagAddr) == 0) {
        writeGuestS32(guardFlagAddr, 1);
        writeGuestU32(rttiSlotAddr, guardTag);
    }
    if (module == nullptr || vcallAt<s32>(module, 0x0cu, 0x14u, guestPtr(rttiSlotAddr)) == 0) {
        return nullptr;
    }
    return module;
}

[[maybe_unused]] inline void writeLayoutControlFlag(u8* self, u8* layout, u8* ctrl, u32 idx, u8 val,
                                                    u8 activeState) {
    u8* elemPtr = readPtr(layout + 0x164u);
    if (idx < readU32(layout + 0x160u)) {
        elemPtr += idx;
    }
    writeU8(elemPtr, val);
    writeU8(self + 0x14u, activeState);
    if (activeState != 0u && (readU32(ctrl + 0x2cu) & 0x100u) != 0u) {
        u8* const curLayout = readPtr(self + 0x04u);
        u8* clearPtr = readPtr(curLayout + 0x164u);
        if (idx < readU32(curLayout + 0x160u)) {
            clearPtr += idx;
        }
        writeU8(clearPtr, 0u);
        u8* const curCtrl = readPtr(self + 0x08u);
        writeU32(curCtrl + 0x2cu, readU32(curCtrl + 0x2cu) & 0xfffffeffu);
    }
}

[[maybe_unused]] inline void initMapCallbackSlot(u8* self, u32 offset, u32 innerVtbl, u32 outerVtbl,
                                                 u32 cbFn) {
    u8* const slot = memberSlotOrAlloc(self, offset, 0x10u);
    if (slot == nullptr) {
        return;
    }
    u8* const inner = memberSlotOrAlloc(slot, 0u, 0x10u);
    if (inner != nullptr) {
        writePtr(inner + 0x04u, self);
        writeU32(inner + 0x00u, innerVtbl);
        writeU16(inner + 0x08u, 0u);
        writeU16(inner + 0x0au, 0xffffu);
        writeU32(inner + 0x0cu, cbFn);
    }
    writeU32(slot + 0x00u, outerVtbl);
}

[[maybe_unused]] inline u32 resolveShopCategoryMode(u8* safeStr, s32 altFlag, bool useAltFlag,
                                                    bool* outValid) {
    *outValid = false;
    if (readU8(readPtr(safeStr)) == readGuestU8(0x10263a00u)) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 8>> key;
    callVoid(0x0396bd98u, key.ptr()->data());
    vcallAt<void>(safeStr, 0x04u, 0x1cu);
    if (callS32(0x0310e564u, readGuestPtr(0x1046ca84u), key.ptr()->data(), readPtr(safeStr), 1u) ==
        0) {
        return 0u;
    }

    u32 isSpecial = 1u;
    if (callS32(0x0310e678u, readGuestPtr(0x1046ca84u), key.ptr()->data(), 0x9b44906fu) != 0) {
        const u32 res = callU32(0x02eaf158u, readGuestPtr(0x10469978u), safeStr, 1u);
        isSpecial = (res | (res - 1u)) >> 31;
    }
    const s32 cat = callS32(0x02eae914u, safeStr, key.ptr()->data());
    *outValid = true;
    if (isSpecial == 0u) {
        return (useAltFlag && altFlag != 0) ? 7u : 6u;
    }
    if (cat == 0) {
        return 0u;
    }
    if (cat == 1) {
        return 2u;
    }
    if (cat == 3) {
        return 1u;
    }
    if (cat == 8) {
        return 4u;
    }
    if (callS32(0x03061290u) == 0) {
        *outValid = false;
        return 0u;
    }
    return 5u;
}

[[maybe_unused]] inline void updateStatusBitPair(u8* self, s32 flagId, u32 activeShift,
                                                 u32 activeMask, u32 changedMask) {
    if (flagId == -1) {
        return;
    }
    const u32 val = callU32(0x02e141ccu, flagId, 0u);
    const u32 flags = readU32(self + 0x2cu);
    if (((((flags >> activeShift) & 1u) ^ val) & 0xffu) == 0u) {
        writeU32(self + 0x2cu, flags & ~changedMask);
    } else if (val == 0u) {
        writeU32(self + 0x2cu, (flags & ~activeMask) | changedMask);
    } else {
        writeU32(self + 0x2cu, flags | activeMask | changedMask);
    }
}

} // namespace

namespace uking::ui {

void initUiScreenInputMask_02e59290(u8* self) {
    callVoid(0x034d00c4u, self);
    u8* const ctrl = readPtr(self + 0x04u);
    writeU32(self + 0x38u, 0u);
    if (ctrl == nullptr) {
        return;
    }

    constexpr std::array<u32, 8> kMaskBits = {0u, 4u, 5u, 8u, 9u, 2u, 12u, 6u};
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

u32 mapLayoutKindToAction_02ec12c8(u8* outVal, const u8* param) {
    const s32 kind = static_cast<s32>(readF32(param + 0x70u));
    const s32 val = static_cast<s32>(readF32(param + 0x74u));

    switch (kind) {
    case 1:
        writeS32(outVal, val);
        return 0u;
    case 2:
        writeS32(outVal, val);
        return 1u;
    case 0xe:
        writeS32(outVal, val);
        return 2u;
    case 0xf:
        writeS32(outVal, val);
        return 3u;
    case 0xd:
        writeS32(outVal, val);
        return 4u;
    case 0x10:
        writeS32(outVal, val);
        return 5u;
    case 5:
        writeS32(outVal, val);
        return 6u;
    case 4:
        writeS32(outVal, val);
        return 7u;
    case 6:
        writeS32(outVal, val);
        return 8u;
    case 10:
        writeS32(outVal, val);
        return 9u;
    case 0xb:
        writeS32(outVal, val);
        return 10u;
    case 0xc:
        writeS32(outVal, val);
        return 0xbu;
    default:
        break;
    }

    writeS32(outVal, 0);
    vcallAt<void>(param + 0x18u, 0x04u, 0x1cu);
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(param + 0x18u), 0x30a3552eu) == 0) {
        return 0xcu;
    }
    return 0u;
}

u8* constructUiResourceEntry_0309d500(u8* self, u8* val_1, u8* strPtr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 200u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x030a0970u, self, val_1, strPtr);
    writeU32(self + 0x70u, 0x1025ff70u);
    writeU32(self + 0x20u, 0x10260028u);

    u8* const sub = memberSlotOrAlloc(self, 0x74u, 0x54u);
    if (sub != nullptr) {
        u8* const node = memberSlotOrAlloc(sub, 0u, 0x14u);
        if (node != nullptr) {
            callVoid(0x0308ed04u, node);
            writePtr(node + 0x10u, sub);
        }
        u8* const strSlot = memberSlotOrAlloc(sub, 0x14u, 8u);
        if (strSlot != nullptr) {
            writeU32(strSlot + 0x04u, kSafeStringVtblAddr);
            writeU32(strSlot + 0x00u, 0x1025fec4u);
        }
        callVoid(0x030a594cu, sub + 0x1cu);
        writeU32(sub + 0x3cu, 0u);
        writeU32(sub + 0x50u, 0x1025fef0u);
        writeU32(sub + 0x28u, 0x1025ff10u);

        u8* const flagSlot = memberSlotOrAlloc(sub, 0x44u, 4u);
        if (flagSlot != nullptr) {
            writeU32(flagSlot, 0u);
        }
        writeU32(sub + 0x48u, 0u);
        writeU32(sub + 0x4cu, 0u);

        if (guestAddrOf(sub) + 0x2cu != 0u) {
            u8* const cbSlot = memberSlotOrAlloc(sub, 0x2cu, 0x10u);
            if (cbSlot != nullptr) {
                writeU32(cbSlot + 0x0cu, 0u);
                writeU32(cbSlot + 0x00u, 0x1025fec8u);
                writeU16(cbSlot + 0x08u, 0u);
                writeU16(cbSlot + 0x0au, 0u);
                writeU32(cbSlot + 0x04u, 0u);
            }
            writeU32(sub + 0x2cu, 0x1025ff20u);
        }
        writeU32(sub + 0x44u, 0u);
    }

    callVoid(0x0309f8acu, self + 0x74u);
    u8* const mgr = readPtr(self + 0xbcu);
    if (mgr != nullptr) {
        vcallAt<void>(mgr, 0u, 0x0cu, self + 0x74u, 3u);
    }
    writeU32(self + 0xb8u, 3u);
    callVoid(0x0309f8bcu, self + 0x74u);

    callVoid(0x0309f8acu, self + 0x74u);
    if (guestAddrOf(self) + 0xa0u != 0u) {
        u8* const cb2 = memberSlotOrAlloc(self, 0xa0u, 0x10u);
        if (cb2 != nullptr) {
            writePtr(cb2 + 0x04u, self);
            writeU32(cb2 + 0x00u, 0x1025fec8u);
            writeU16(cb2 + 0x08u, 0u);
            writeU16(cb2 + 0x0au, 0x16u);
            writeU32(cb2 + 0x0cu, 0x70u);
        }
        writeU32(self + 0xa0u, 0x1025ff58u);
    }
    callVoid(0x0309f8bcu, self + 0x74u);

    if (strPtr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> safeStr;
        writePtr(safeStr.ptr()->data() + 0x00u, strPtr);
        writeU32(safeStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030b0cb8u, self + 0x88u, safeStr.ptr()->data());
    }
    return self;
}

u8* constructUiMapManager_02f351b4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 700u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU8(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0u);

    u8* const arr = memberSlotOrAlloc(self, 0x14u, 0xa8u);
    if (arr != nullptr) {
        writeU16(arr + 0x04u, 0u);
        writeU32(arr + 0x00u, 0u);
        writeU16(arr + 0x06u, 0u);
    }

    writeU32(self + 0xbcu, 0u);
    u8* const sub = memberSlotOrAlloc(self, 0xc0u, 0x1ccu);
    if (sub != nullptr) {
        callVoid(0x030bb49cu, sub);
        callVoid(0x02f350acu, sub + 0x3cu);
    }

    initMapCallbackSlot(self, 0x28cu, 0x1022a358u, 0x1022a370u, 0x02f3611cu);
    initMapCallbackSlot(self, 0x29cu, 0x1022a388u, 0x1022a3a0u, 0x02f3667cu);
    initMapCallbackSlot(self, 0x2acu, 0x1022a3b8u, 0x1022a3d0u, 0x02f36a60u);
    return self;
}

void updateOptionPaneMode_02ff4400(u8* self) {
    const s32 mode = readS32(self + 0x1dd8u);
    const f32 threshold = readGuestF32(0x1024ae00u);
    s32 changed = 0;

    if (mode == 1) {
        if (callS32(0x02fedad0u, self, 1) != 0) {
            callVoid(0x02e7377cu, self + 0x1ddcu);
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        } else {
            if (callS32(0x02fedc24u, self, 0) != 0) {
                callVoid(0x02fedbe4u, self, 0);
                callVoid(0x02ff409cu, self, readU32(self + 0x1dd8u), 0);
            }
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        }
    } else if (mode == 2) {
        if (callS32(0x02fedad0u, self, 0) != 0) {
            callVoid(0x02fedbe4u, self, 1);
            callVoid(0x02ff409cu, self, readU32(self + 0x1dd8u), 0);
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        } else if (callS32(0x02fedc24u, self, 1) != 0) {
            callVoid(0x02e7377cu, self + 0x1ddcu);
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        } else {
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        }
    } else {
        if (callS32(0x02fedad0u, self, 0) != 0) {
            callVoid(0x02fedbe4u, self, 1);
            callVoid(0x02ff409cu, self, readU32(self + 0x1dd8u), 1);
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        } else if (callS32(0x030806a4u) != 0 && callS32(0x02fedc24u, self, 1) != 0) {
            callVoid(0x02e7377cu, self + 0x1ddcu);
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        } else {
            if (callS32(0x02fedc24u, self, 0) != 0) {
                callVoid(0x02fedbe4u, self, 0);
                callVoid(0x02ff409cu, self, readU32(self + 0x1dd8u), 2);
            }
            changed = callS32(0x02e733d0u, threshold, self + 0x1ddcu);
        }
    }

    if (changed != 0) {
        const s32 curMode = readS32(self + 0x1dd8u);
        writeS32(self + 0x1dd4u, curMode);
        u32 animAddr = 0x10543fc0u;
        if (curMode == 1) {
            animAddr = 0x10544110u;
        } else if (curMode == 2) {
            animAddr = 0x10544140u;
        }
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(animAddr));
    }
}

void setupMapOverlayResources_02e3e588(u8* self) {
    u8* const mgr = readGuestPtr(0x1046d618u);
    if (mgr == nullptr) {
        return;
    }
    u8* const sysMgr = readGuestPtr(0x1046d5b0u);
    if (sysMgr == nullptr) {
        return;
    }

    writeU32(sysMgr + 0x730u, readU32(sysMgr + 0x730u) & 0xfff7ffffu);
    callVoid(0x03204db4u, sysMgr);
    writeU16(self + 0x1970u, readU16(self + 0x1970u) & 0xffbfu);

    u8* const rootHeap = callPtr(0x03046fb4u);
    if (rootHeap != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> heapName;
        writeU32(heapName.ptr()->data() + 0x00u, 0x10214b70u);
        writeU32(heapName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        u8* const newHeap =
            callPtr(0x030a857cu, 0x45800u, heapName.ptr()->data(), rootHeap, 4u, -1, 0u);
        writePtr(self + 0x1934u, newHeap);
        if (newHeap != nullptr) {
            u8* const obj = callPtr(0x0308e5a0u, 0x2cu, newHeap, 4u);
            if (obj == nullptr) {
                writePtr(self + 0x1930u, nullptr);
            } else {
                writeU8(obj, 0u);
                constexpr std::array<u32, 5> kSlotOffsets = {0x04u, 0x0cu, 0x14u, 0x1cu, 0x24u};
                for (const u32 off : kSlotOffsets) {
                    u8* const slot = memberSlotOrAlloc(obj, off, 8u);
                    if (slot != nullptr) {
                        writeU32(slot + 0x04u, 0u);
                        writeU32(slot + 0x00u, 0u);
                    }
                }
                writePtr(self + 0x1930u, obj);
            }
        }
    }

    u8* const subObj = readPtr(self + 0x1930u);
    if (subObj != nullptr) {
        callVoid(0x02e370f4u, subObj);
    }
    if (readU32(mgr + 0x1cu) == 0u) {
        callVoid(0x0324f788u, mgr, readU32(self + 0x1cu));
        writeU32(self + 0x28u, 0x20u);
    } else {
        writeU32(self + 0x28u, 0x1fu);
    }
}

u8* constructUiParamTable_03091a60(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, 0x1025ecd0u);

    for (u32 i = 0u; i < 8u; ++i) {
        u8* const slot = memberSlotOrAlloc(self, 0x1cu + i * 0x14u, 0x14u);
        if (slot != nullptr) {
            writeU32(slot + 0x10u, 0u);
            writeU32(slot + 0x00u, 0u);
            writeU32(slot + 0x08u, 0u);
            writeU32(slot + 0x0cu, 0u);
            writeU32(slot + 0x04u, 0u);
        }
    }

    writeU32(self + 0xccu, 0u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xc4u, 0u);
    writeU32(self + 0xc8u, 0u);
    writeU32(self + 0xc0u, 0u);
    return self;
}

void tryBindWeaponIcon_02b6c54c(u8* self, u8* actorLink, u32 val_2, u32 val_3, u32 val_4) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    if (callS32(0x0378da88u, actorLink) != 0) {
        u8* lock = nullptr;
        resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101afe98u, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
        if (callS32(0x030e6498u, actorHandle.ptr()->data(), -1) == 0) {
            botw::GuestLocal<std::array<u8, 0x0cu>> equipHandle;
            writeU8(equipHandle.ptr()->data() + 0x00u, 0u);
            writeU32(equipHandle.ptr()->data() + 0x04u, 0u);
            writeU8(equipHandle.ptr()->data() + 0x08u, 0u);

            callVoid(0x02b6c310u, equipHandle.ptr()->data(), self);
            if (readU32(equipHandle.ptr()->data() + 0x04u) != 0u) {
                if (callS32(0x030dffacu, equipHandle.ptr()->data(), self) == 0) {
                    u8* const target = callPtr(0x030e8744u, equipHandle.ptr()->data());
                    if (target != nullptr) {
                        callVoid(0x030e5bd4u, actorHandle.ptr()->data(), target, val_3, val_4);
                    }
                } else {
                    u8* const target = callPtr(0x02b6c4ecu, self, val_2);
                    if (target != nullptr && callS32(0x031983b0u, target) == 0) {
                        callVoid(0x030e5bd4u, actorHandle.ptr()->data(), target, val_3, val_4);
                    }
                }
            }
            callVoid(0x031f9d70u, equipHandle.ptr()->data(), 2u);
        }
    }
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
}

u8* activateMapActorSlot_02e31248(u8* self, u32 slotIdx) {
    if (2 < static_cast<s32>(slotIdx)) {
        return nullptr;
    }

    u8* const slotPtr = (slotIdx < 3u) ? (self + 0x38u + slotIdx * 8u) : (self + 0x38u);
    if (callS32(0x0378c788u, slotPtr) == 0) {
        if (callS32(0x0378c7b0u, slotPtr) != 0) {
            callVoid(0x0378c840u, slotPtr);
        }
        return nullptr;
    }

    u8* const actor = callPtr(0x0378c980u, slotPtr);
    if (readGuestS32(0x10486440u) == 0) {
        writeGuestS32(0x10486440u, 1);
        writeGuestU32(0x104864a4u, 0x1021314cu);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104864a4u)) == 0) {
        callVoid(0x0378a374u, actor, 0u);
        return nullptr;
    }

    writeU32(actor + 0x934u, 2u);
    if (readPtr(actor + 0x330u) != nullptr) {
        callVoid(0x03985468u, readPtr(actor + 0x330u), readU32(self + 0x54u));
    }
    u8* const sub = readPtr(actor + 0x3b0u);
    if (sub != nullptr) {
        writeU16(sub + 0x26u, readU16(sub + 0x26u) | 1u);
    }
    writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x2000u);
    return actor;
}

u8* constructUiPairBuffers_02c59f8c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037e5ec0u, self + 0x10u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x48u, 3u);
    initFixedSafeStringSlot(self, 0x4cu, 0x2cu, 0x20u, 0x101c73b4u, 0x101c73e4u);
    initFixedSafeStringSlot(self, 0x78u, 0x2cu, 0x20u, 0x101c73b4u, 0x101c73e4u);
    return self;
}

u8* constructUiSaveFileStrings_02da7b68(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x16cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x168u, 0x101e8df8u);
    initFixedSafeStringSlot(self, 0x10u, 0x10cu, 0x100u, 0x101e8c54u, 0x101e8c84u);
    initFixedSafeStringSlot(self, 0x11cu, 0x4cu, 0x40u, 0x101e8bdcu, 0x101e8c0cu);
    return self;
}

void updateEquipShortcutSlots_02b0e814(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> link;
    botw::GuestLocal<botw::be<u32>> outSlot;
    writeU32(link.ptr()->data() + 0x00u, 0u);
    writeU32(link.ptr()->data() + 0x04u, 0u);
    writeS32(link.ptr()->data() + 0x08u, -1);

    if (callS32(0x02b0da48u, self) != 0 &&
        callS32(0x02b0e6a4u, self, link.ptr()->data(), 2u, outSlot.ptr()) != 0) {
        u8* const item = callPtr(0x02b0e680u, self, static_cast<u32>(*outSlot.ptr()));
        if (item != nullptr) {
            callVoid(0x031979fcu, item, 0u, 2u, 0u, 1u, 0u);
        }
        const u16 flags = readU16(self);
        if ((flags & 0x1cu) == 0u) {
            callVoid(0x02b0e0c4u, self, static_cast<u32>(*outSlot.ptr()));
        }
    }

    if (callS32(0x02b0da78u, self) != 0 &&
        callS32(0x02b0e6a4u, self, link.ptr()->data(), 3u, outSlot.ptr()) != 0) {
        u8* const item = callPtr(0x02b0e680u, self, static_cast<u32>(*outSlot.ptr()));
        if (item != nullptr) {
            callVoid(0x03197d24u, item);
        }
        const u16 flags = readU16(self);
        if ((flags & 0x1cu) == 0u) {
            callVoid(0x02b0e180u, self, static_cast<u32>(*outSlot.ptr()));
        }
    }

    if (callS32(0x02b0daa8u, self) != 0 &&
        callS32(0x02b0e6a4u, self, link.ptr()->data(), 4u, outSlot.ptr()) != 0) {
        u8* const item = callPtr(0x02b0e680u, self, static_cast<u32>(*outSlot.ptr()));
        if (item != nullptr) {
            writeU32(item + 0x17cu, readGuestU32(0x101ab234u));
        }
        const u16 flags = readU16(self);
        if ((flags & 0x1cu) == 0u) {
            callVoid(0x02b0e23cu, self, static_cast<u32>(*outSlot.ptr()));
        }
    }
}

void updateHudMapStatusFlags_02e9498c(u8* self) {
    callVoid(0x02e930ecu, self);
    u8* const sysMgr = readGuestPtr(0x1046d5b0u);
    if (readU32(readPtr(readPtr(sysMgr + 0x710u)) + 0xf4u) == 0u) {
        return;
    }

    updateStatusBitPair(self, readS32(self + 0x58u), 17u, 0x20000u, 0x40000u);
    updateStatusBitPair(self, readS32(self + 0x5cu), 19u, 0x80000u, 0x100000u);

    const s32 id3 = readS32(self + 0x60u);
    if (id3 != -1) {
        if (callS32(0x02e141ccu, id3, 0u) != 0) {
            writeU32(self + 0x2cu, readU32(self + 0x2cu) | 0x200000u);
        } else {
            writeU32(self + 0x2cu, readU32(self + 0x2cu) & 0xffdfffffu);
        }
    }
}

void destroyMapScreen_02f3ce4c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x0cu, 0x1022c5dcu);
    writeU32(self + 0x10u, 0x1022cb6cu);
    writeU32(self + 0xa8u, 0x1022cb7cu);
    writeU32(self + 0xa4u, 0x1022cb94u);

    u8* const module = getCheckedModule(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022bc18u);
    if (module != nullptr) {
        callVoid(0x02f4df08u, module, 2u, 0u);
    }

    callVoid(0x0420cd64u, self + 0x1d58u, 3u, 0x9cu, 0x02f43520u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x1b84u, 3u, 0x9cu, 0x02f43520u, 0u, 0u);
    callVoid(0x03008534u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* getPlayerActorName_02b62a60() {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return guestPtr(0x10549864u);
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
    u8* const name = callPtr(0x030e3a9cu, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return name;
}

void applySlotSoundParam_02b1c9b4(u8* self, u32 slotIdx) {
    callVoid(0x030bb668u, self + 0x24u);
    if (readPtr(self + 0x10u) != nullptr && callS32(0x0378da88u, self + 0x14u) != 0 &&
        callS32(0x02b1c92cu, self, slotIdx) != 0) {
        botw::GuestLocal<std::array<u8, 0x18u>> strArr;
        writeU32(strArr.ptr()->data() + 0x00u, 0x101abd54u);
        writeU32(strArr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

        u8* const slot1 = memberSlotOrAlloc(strArr.ptr()->data(), 0x08u, 8u);
        if (slot1 != nullptr) {
            writeU32(slot1 + 0x00u, 0x101abd3cu);
            writeU32(slot1 + 0x04u, kSafeStringVtblAddr);
        }
        u8* const slot2 = memberSlotOrAlloc(strArr.ptr()->data(), 0x10u, 8u);
        if (slot2 != nullptr) {
            writeU32(slot2 + 0x00u, 0x101abd6cu);
            writeU32(slot2 + 0x04u, kSafeStringVtblAddr);
        }

        u8* const selectedStr = strArr.ptr()->data() + ((slotIdx < 3u) ? (slotIdx * 8u) : 0u);
        vcallAt<void>(selectedStr, 0x04u, 0x1cu);

        u8* const param = self + 0x6cu + ((slotIdx < 3u) ? (slotIdx * 0x10u) : 0u);
        callVoid(0x0383e968u, readPtr(self + 0x10u), readPtr(selectedStr), 2u, param);
        callVoid(0x0420cd64u, strArr.ptr()->data(), 3u, 8u, 0x02b1d398u, 0u, 0u);
    }
    callVoid(0x030bb69cu, self + 0x24u);
}

void setLayoutTabIndex_02ec6f28(u8* self, u32 tabIdx) {
    if (readS32(self + 0x94u) == 2) {
        return;
    }
    if (readU8(self + 0x8cu) != 0u) {
        writeU8(self + 0x8cu, 0u);
        if (readU32(self + 0x88u) == tabIdx) {
            return;
        }
    }

    writeU32(self + 0x88u, tabIdx);
    callVoid(0x02ec61e8u, self, tabIdx, self + 0x20u);
    callVoid(0x02ec47a8u, self);

    s32 kind = readS32(self + 0x18u);
    if (kind == 9) {
        u8* const module = getCheckedModule(0x15u, 0x10491948u, 0x1049194cu, 0x1021bfb0u);
        if (module != nullptr) {
            callVoid(0x0300f1d4u, module, self + 0x20u);
            kind = readS32(self + 0x18u);
        }
    } else if (callS32(0x02ec4a94u, kind) == 0) {
        callVoid(0x02ec2f2cu, self, self + 0x20u);
        kind = readS32(self + 0x18u);
    }

    if (callS32(0x02ec435cu, kind) != 0) {
        writeU8(self + 0x9bu, 0u);
    }
}

u8* getBoundActorName_02d49f40(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self + 0x34u, 0x101e47f8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    botw::GuestLocal<std::array<u8, 8>> defaultName;
    writeU32(defaultName.ptr()->data() + 0x00u, 0x101e4834u);
    writeU32(defaultName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x030e3a98u, actorHandle.ptr()->data(), 1u, defaultName.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return self + 0x4cu;
}

u32 getPlayerHealthValue_02b62630() {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return 1u;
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
    const u32 val = callU32(0x02d3eb38u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return val;
}

u32 tryResolveTargetActorHandle_02d72e28(u8* self, u8* outHandle) {
    u8* const actorLink = self + 0x2364u;
    if (readS32(actorLink + 0x04u) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readU32(actorLink + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(actorLink + 0x00u), readU32(actorLink + 0x04u),
                        readU8(actorLink + 0x08u));
    u8* res = nullptr;
    if (actor != nullptr) {
        if (readGuestS32(0x10485cd8u) == 0) {
            writeGuestS32(0x10485cd8u, 1);
            writeGuestU32(0x10485cdcu, 0x101e4e08u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callPtr(0x031f9dc0u, outHandle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (res != nullptr && callS32(0x030e0facu, outHandle) != 0) {
        return 1u;
    }
    return 0u;
}

u32 checkTargetActorInBounds_02b75828(u8* self, const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u8* const sub = readPtr(readPtr(self + 0x39cu) + 0x78u);
    u8* entryPtr = readPtr(sub + 0x244u);
    if (4u < readU32(sub + 0x240u)) {
        entryPtr += 0x10u;
    }
    u8* const pane = readPtr(entryPtr);
    u8* const pos = callPtr(0x030e0578u, actorHandle.ptr()->data());
    const u32 result = callU32(0x036297a0u, pos, pane + 0x2c4u, 0x2cu);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 checkShopStockQuota_0308797c(u8* self) {
    const s32 kind = readS32(self + 0x08u);
    if (kind != 0 && kind != 1 && kind != 3) {
        return 0xffffffffu;
    }

    if (callS32(0x03084824u, self) == 0 || callS32(0x03084840u, self) != 1) {
        const s32 quota = readS32(self + 0x10u);
        const s32 current = callS32(0x0249e2e0u);
        if (quota <= current) {
            return 2u;
        }
        vcallAt<void>(self + 0x18u, 0x04u, 0x1cu);
        const u32 invCount = callU32(0x02b7688cu, readPtr(self + 0x18u));

        botw::GuestLocal<std::array<u8, 0x14u>> pouchArg;
        for (u32 off = 0u; off < 0x14u; off += 4u) {
            writeU32(pouchArg.ptr()->data() + off, 0u);
        }
        callVoid(0x03087758u, self, pouchArg.ptr()->data());
        const u32 pouchCount = callU32(0x0249c7a8u, pouchArg.ptr()->data() + 0x08u);
        if (static_cast<u32>(quota) == invCount + pouchCount) {
            return 0u;
        }
    }
    return 1u;
}

void setupMapScreenCamera_02e2c4b4(u8* self) {
    u8* const mgr = readGuestPtr(0x1047ec78u);
    u8* entryPtr = readPtr(mgr + 0x24u);
    if (10u < readU32(mgr + 0x20u)) {
        entryPtr += 0x28u;
    }
    u8* cam = readPtr(entryPtr);
    if (readGuestS32(0x10490b3cu) == 0) {
        writeGuestS32(0x10490b3cu, 1);
        writeGuestU32(0x10490b40u, 0x1021318cu);
    }
    if (cam == nullptr || vcallAt<s32>(cam, 0x0cu, 0x14u, guestPtr(0x10490b40u)) == 0) {
        cam = nullptr;
    }

    callVoid(0x0397a504u, cam, readU32(self + 0x54u));
    writeU32(cam + 0x48u, readU32(self + 0x58u));

    const f32 nearZ = readGuestF32(0x102131d8u);
    const f32 farZ = readGuestF32(0x102131e8u);
    const f32 fov = readGuestF32(0x102131ecu);
    const f32 aspect = (readF32(cam + 0x20u) - readF32(cam + 0x18u)) /
                       (readF32(cam + 0x24u) - readF32(cam + 0x1cu));
    u8* const proj = readPtr(self + 0x5cu);
    writePtr(cam + 0x4cu, proj);
    callVoid(0x030c18f0u, proj, nearZ, farZ, fov, aspect);

    u8* const src = readPtr(self + 0x58u);
    u8* const dst = readPtr(self + 0x5cu);
    writeU32(dst + 0xb0u, readU32(src + 0x6cu));
    writeU8(dst, 1u);
    writeU32(dst + 0xb4u, readU32(src + 0x70u));
    writeU16(cam + 0x998u, readU16(cam + 0x998u) | 4u);
    callVoid(0x03ae4760u, cam, 0u);
}

BOTW_EXPORT(0x02e59290, &uking::ui::initUiScreenInputMask_02e59290);
BOTW_EXPORT(0x02ec12c8, &uking::ui::mapLayoutKindToAction_02ec12c8);
BOTW_EXPORT(0x0309d500, &uking::ui::constructUiResourceEntry_0309d500);
BOTW_EXPORT(0x02f351b4, &uking::ui::constructUiMapManager_02f351b4);
BOTW_EXPORT(0x02ff4400, &uking::ui::updateOptionPaneMode_02ff4400);
BOTW_EXPORT(0x02e3e588, &uking::ui::setupMapOverlayResources_02e3e588);
BOTW_EXPORT(0x03091a60, &uking::ui::constructUiParamTable_03091a60);
BOTW_EXPORT(0x02b6c54c, &uking::ui::tryBindWeaponIcon_02b6c54c);
BOTW_EXPORT(0x02e31248, &uking::ui::activateMapActorSlot_02e31248);
BOTW_EXPORT(0x02c59f8c, &uking::ui::constructUiPairBuffers_02c59f8c);
BOTW_EXPORT(0x02da7b68, &uking::ui::constructUiSaveFileStrings_02da7b68);
BOTW_EXPORT(0x02b0e814, &uking::ui::updateEquipShortcutSlots_02b0e814);
BOTW_EXPORT(0x02e9498c, &uking::ui::updateHudMapStatusFlags_02e9498c);
BOTW_EXPORT(0x02f3ce4c, &uking::ui::destroyMapScreen_02f3ce4c);
BOTW_EXPORT(0x02b62a60, &uking::ui::getPlayerActorName_02b62a60);
BOTW_EXPORT(0x02b1c9b4, &uking::ui::applySlotSoundParam_02b1c9b4);
BOTW_EXPORT(0x02ec6f28, &uking::ui::setLayoutTabIndex_02ec6f28);
BOTW_EXPORT(0x02d49f40, &uking::ui::getBoundActorName_02d49f40);
BOTW_EXPORT(0x02b62630, &uking::ui::getPlayerHealthValue_02b62630);
BOTW_EXPORT(0x02d72e28, &uking::ui::tryResolveTargetActorHandle_02d72e28);
BOTW_EXPORT(0x02b75828, &uking::ui::checkTargetActorInBounds_02b75828);
BOTW_EXPORT(0x0308797c, &uking::ui::checkShopStockQuota_0308797c);
BOTW_EXPORT(0x02e2c4b4, &uking::ui::setupMapScreenCamera_02e2c4b4);

} // namespace uking::ui
