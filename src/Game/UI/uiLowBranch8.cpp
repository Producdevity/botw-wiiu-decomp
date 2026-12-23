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

[[maybe_unused]] constexpr u32 kCafeOsGetTimeAddr = 0x040050a8u;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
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

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u64>*>(ptr) = val;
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

[[maybe_unused]] inline f32 s32ToF32ViaBias(s32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) |
                     static_cast<u64>(static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

[[maybe_unused]] inline u8* allocIfNull(u8* ptr, u32 size) {
    if (ptr != nullptr) {
        return ptr;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline u8* memberSlotOrAlloc(u8* base, u32 offset, u32 size) {
    if (guestAddrOf(base) + offset != 0u) {
        return base + offset;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline void initZeroPair(u8* self, u32 offset) {
    u8* const pair = memberSlotOrAlloc(self, offset, 8u);
    if (pair != nullptr) {
        writeU32(pair + 0x04u, 0u);
        writeU32(pair + 0x00u, 0u);
    }
}

[[maybe_unused]] inline void initSafeStringSlot(u8* self, u32 offset, u32 cstrAddr) {
    u8* const slot = memberSlotOrAlloc(self, offset, 8u);
    if (slot != nullptr) {
        u8* const inner = memberSlotOrAlloc(slot, 0u, 8u);
        if (inner != nullptr) {
            writeU32(inner + 0x00u, cstrAddr);
            writeU32(inner + 0x04u, kSafeStringVtblAddr);
        }
    }
}

[[maybe_unused]] inline void initBufferedSafeString(u8* slot, u32 bufSize) {
    u8* const bufImpl = memberSlotOrAlloc(slot, 0u, 0xcu);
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

[[maybe_unused]] inline bool initFixedSafeString(u8* self, u32 offset, u32 totalSize, u32 bufSize,
                                                 u32 baseVtbl, u32 derivedVtbl) {
    u8* const outer = memberSlotOrAlloc(self, offset, totalSize);
    if (outer == nullptr) {
        return false;
    }
    u8* const inner = memberSlotOrAlloc(outer, 0u, totalSize);
    if (inner != nullptr) {
        initBufferedSafeString(inner, bufSize);
        writeU32(inner + 0x04u, baseVtbl);
        writeU8(readPtr(inner + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(outer + 0x04u, derivedVtbl);
    return true;
}

[[maybe_unused]] inline void initListHeadPair(u8* self, u32 offset) {
    u8* const list = memberSlotOrAlloc(self, offset, 0x10u);
    if (list != nullptr) {
        u8* const impl = memberSlotOrAlloc(list, 0u, 0xcu);
        if (impl != nullptr) {
            writePtr(impl + 0x04u, impl);
            writeU32(impl + 0x08u, 0u);
            writePtr(impl + 0x00u, impl);
        }
        writeU32(list + 0x0cu, 0xffffffffu);
    }
}

[[maybe_unused]] inline void initVec3FromGuest(u8* self, u32 offset, u32 valAddr) {
    u8* const slot = memberSlotOrAlloc(self, offset, 0xcu);
    if (slot != nullptr) {
        u8* const vec = memberSlotOrAlloc(slot, 0u, 0xcu);
        if (vec != nullptr) {
            const u32 val = readGuestU32(valAddr);
            writeU32(vec + 0x00u, val);
            writeU32(vec + 0x08u, val);
            writeU32(vec + 0x04u, val);
        }
    }
}

[[maybe_unused]] inline u8* initItemEntryStringCtrl(u8* self, u32 vtbl0, u32 vtbl1, u32 vtbl2,
                                                    u32 vtbl3) {
    self = allocIfNull(self, 0x9cu);
    if (self == nullptr) {
        return nullptr;
    }
    u8* const header = memberSlotOrAlloc(self, 0u, 0x10u);
    if (header != nullptr) {
        u8* const inner = memberSlotOrAlloc(header, 0u, 0x10u);
        if (inner != nullptr) {
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, vtbl0);
            writeU16(inner + 0x0au, 0u);
            writeU32(inner + 0x0cu, 0u);
            writeU16(inner + 0x08u, 0u);
        }
        writeU32(header + 0x00u, vtbl1);
    }
    initFixedSafeString(self, 0x10u, 0x8cu, 0x80u, vtbl2, vtbl3);
    return self;
}

struct [[maybe_unused]] ScreenCtrlConfig {
    u32 allocSize;
    u32 vtblA;
    u32 vtblB;
    u32 baseOff;
    u32 strVtbl;
    u32 flagOff;
    u32 delegateVtbl0;
    u32 delegateVtbl1;
    u16 delegateWord0;
    u16 delegateWord1;
    u32 delegateVal;
    u32 nameAddr;
    u32 stateVal;
};

[[maybe_unused]] inline u8* initScreenCtrlCommon(u8* self, const ScreenCtrlConfig& cfg) {
    self = allocIfNull(self, cfg.allocSize);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x03979160u, self);
    writeU32(self + 0x0cu, cfg.vtblA);
    writeU32(self + 0x10u, cfg.vtblB);
    if (cfg.flagOff != 0u) {
        writeU32(self + cfg.flagOff, 0xffffffffu);
    }
    u8* const base = memberSlotOrAlloc(self, cfg.baseOff, 0x44u);
    if (base != nullptr) {
        callVoid(0x030a594cu, base);
        initSafeStringSlot(base, 0x10u, cfg.strVtbl);
        writeU32(base + 0x1cu, 0u);
        writeU32(base + 0x18u, 0u);
        writeU32(base + 0x0cu, 0x1036d95cu);
        u8* const flagPtr = memberSlotOrAlloc(base, 0x20u, 4u);
        if (flagPtr != nullptr) {
            writeU32(flagPtr, 1u);
        }
        u8* const innerSlot = memberSlotOrAlloc(base, 0x24u, 0x10u);
        if (innerSlot != nullptr) {
            u8* const inner = memberSlotOrAlloc(innerSlot, 0u, 0x10u);
            if (inner != nullptr) {
                writeU32(inner + 0x0cu, 0u);
                writeU32(inner + 0x00u, cfg.delegateVtbl0);
                writeU16(inner + 0x08u, 0u);
                writeU16(inner + 0x0au, 0u);
                writeU32(inner + 0x04u, 0u);
            }
            writeU32(innerSlot, cfg.delegateVtbl1);
        }
    }
    writeU32(self + cfg.baseOff + 0x1cu, 0xffffff9cu);
    botw::GuestLocal<std::array<u8, 8u>> nameStr;
    writeU32(nameStr.ptr()->data() + 0x00u, cfg.nameAddr);
    writeU32(nameStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    u8* const actionSlot = memberSlotOrAlloc(self, cfg.baseOff + 0x24u, 0x10u);
    if (actionSlot != nullptr) {
        u8* const inner = memberSlotOrAlloc(actionSlot, 0u, 0x10u);
        if (inner != nullptr) {
            writePtr(inner + 0x04u, self);
            writeU32(inner + 0x00u, cfg.delegateVtbl0);
            writeU16(inner + 0x08u, cfg.delegateWord0);
            writeU16(inner + 0x0au, cfg.delegateWord1);
            writeU32(inner + 0x0cu, cfg.delegateVal);
        }
        writeU32(actionSlot, cfg.delegateVtbl1 + 0x28u);
    }
    callVoid(0x030b0cb8u, self + cfg.baseOff + 0x10u, nameStr.ptr()->data());
    writeU32(self + cfg.baseOff + 0x18u, cfg.stateVal);
    return self;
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
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, rttiAddr);
            }
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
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

[[maybe_unused]] inline bool checkDialogVariant(u8* entry, u32 variantId) {
    botw::GuestLocal<std::array<u8, 8u>> keyStr;
    writeU32(keyStr.ptr()->data() + 0x00u, callU32(0x02b5bb20u, variantId));
    writeU32(keyStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    u8* const flagObj = callPtr(0x031271f0u, entry + 0xbf0u, keyStr.ptr()->data());
    return callU32(0x0378da88u, flagObj) != 0u;
}

[[maybe_unused]] inline void pushMotionSample(u8* self, f32 x, f32 y) {
    s32 writeIdx = readS32(self + 0x1e0u) - 1;
    writeS32(self + 0x1e0u, writeIdx);
    const s32 count = readS32(self + 0x1e4u);
    if (writeIdx < 0) {
        writeS32(self + 0x1e0u, readS32(self + 0x1dcu) - 1);
    }
    const s32 cap = readS32(self + 0x1dcu);
    writeS32(self + 0x1e4u, count + 1);
    s32 idx = readS32(self + 0x1e0u);
    if (cap <= idx) {
        idx -= cap;
    }
    u8* const elem = readPtr(self + 0x1d8u) + idx * 8;
    writeF32(elem + 0x00u, x);
    writeF32(elem + 0x04u, y);
}

[[maybe_unused]] inline u32 getItemSortTier(const u8* item) {
    if (callS32(0x02f0cb58u, item) != 0) {
        return 0u;
    }
    return (callS32(0x02f0cb68u, item) != 0) ? 1u : 2u;
}

[[maybe_unused]] inline u32 getItemSubSortTier(const u8* item) {
    if (callS32(0x02f0cbdcu, item) != 0) {
        return 2u;
    }
    return callU32(0x02f0cbbcu, item) & 0xffu;
}

[[maybe_unused]] inline void formatAndResetPairItem(u8* item, u32 fmtAddr, bool clearItem) {
    u8* const target = readPtr(item + 0x10u);
    const u32 arg = readU32(readPtr(item + 0x14u));
    callVoid(0x03b9f470u, target, guestPtr(fmtAddr), arg);
    callVoid(0x03ba12a8u, target, item, guestPtr(fmtAddr), arg);
    if (clearItem) {
        callVoid(0x03b95524u, item);
    } else {
        callVoid(0x03b95ad8u, item, 0xffffffffu);
    }
}

[[maybe_unused]] inline u32 readActorLinkStatus(u8* self, u32 arrOff, u32 idxOff, u8 byteIdx) {
    u8* const arr = self + arrOff;
    const u32 elemIdx = readU32(self + idxOff);
    u8* elem = (byteIdx < 3u) ? readPtr(arr + byteIdx * 4u) : readPtr(arr);
    if (elem == nullptr) {
        return 0u;
    }
    u8* slot = readPtr(arr + ((byteIdx < 3u) ? byteIdx * 4u : 0u)) + 0xacu;
    if (elemIdx < 0x14u) {
        slot += elemIdx * 0x48u;
    }
    return callU32(0x02ed08f0u, slot);
}

[[maybe_unused]] inline void triggerActorLinkAnim(u8* self, u32 arrOff, u32 idxOff, u8 byteIdx) {
    u8* const arr = self + arrOff;
    const u32 elemIdx = readU32(self + idxOff);
    u8* const elem = (byteIdx < 3u) ? readPtr(arr + byteIdx * 4u) : readPtr(arr);
    if (elem != nullptr) {
        u8* slot = readPtr(arr + ((byteIdx < 3u) ? byteIdx * 4u : 0u)) + 0xacu;
        if (elemIdx < 0x14u) {
            slot += elemIdx * 0x48u;
        }
        callVoid(0x02ed08ccu, slot);
    }
}

} // namespace

namespace uking::ui {

u32 selectRandomDialogVariant_02b5eabc(u8* mgr) {
    u32 selected = 7u;
    if (callS32(0x02b5d8d0u) == 0) {
        return selected;
    }
    u8* const entry = callPtr(0x02b5c17cu, mgr);
    if (entry == nullptr) {
        return selected;
    }

    std::array<u32, 6> candidates{};
    u32 count = 0u;
    if (checkDialogVariant(entry, 3u)) {
        candidates[0] = 3u;
        count = 1u;
    }
    for (u32 variant = 4u; variant <= 6u; ++variant) {
        if (checkDialogVariant(entry, variant)) {
            candidates[(count < 5u) ? count : 0u] = variant;
            ++count;
        }
    }

    if (count == 0u) {
        if (checkDialogVariant(entry, 2u)) {
            return 2u;
        }
        if (checkDialogVariant(entry, 1u)) {
            return 1u;
        }
        return selected;
    }

    const u32 rnd = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const u32 masked = rnd & 0x7fffffffu;
    const u32 idx = masked - (masked / count) * count;
    return candidates[(idx < 5u) ? idx : 0u];
}

void logOrClearLayoutPair_02b1cbe0(u8* mgr, u32 key, s32 mode) {
    callVoid(0x030bb668u, mgr + 0x24u);
    if (callS32(0x0378da88u, mgr + 0x14u) != 0) {
        u8* const pair = callPtr(0x02b1c92cu, mgr, key);
        if (pair != nullptr) {
            u8* const first = readPtr(pair + 0x00u);
            if (first != nullptr) {
                const u32 firstId = readU32(pair + 0x04u);
                if (readU32(first + 0x0cu) == firstId) {
                    formatAndResetPairItem(first, (mode == 0) ? 0x101abcfcu : 0x101abce4u,
                                           mode == 0);
                }
            }
            if (guestAddrOf(pair) + 8u != 0u) {
                u8* const second = readPtr(pair + 0x08u);
                if (second != nullptr) {
                    const u32 secondId = readU32(pair + 0x0cu);
                    if (readU32(second + 0x0cu) == secondId) {
                        formatAndResetPairItem(second, 0x101abd14u, false);
                    }
                }
            }
        }
    }
    callVoid(0x030bb69cu, mgr + 0x24u);
}

u8* initScreenCtrlA_02e377d8(u8* self) {
    constexpr ScreenCtrlConfig kCfg{
        0xbccu,      0x10213cd4u, 0x10213d94u, 0xb88u,      0x10213c34u, 0xb84u, 0x10213c58u,
        0x10213c70u, 0u,          0xffffu,     0x02e37a80u, 0x10213cb0u, 2u,
    };
    return initScreenCtrlCommon(self, kCfg);
}

u8* initScreenCtrlB_02de5fc4(u8* self) {
    constexpr ScreenCtrlConfig kCfg{
        0xbc8u,      0x101ee7ecu, 0x101ee8b4u, 0xb84u, 0x101ee750u, 0u, 0x101ee774u,
        0x101ee78cu, 0u,          0x18u,       0xcu,   0x101ee7ccu, 1u,
    };
    return initScreenCtrlCommon(self, kCfg);
}

void updateAmiiboMenuState_02c20f5c(u8* self) {
    if (readU8(self + 0x229u) == 0u) {
        return;
    }

    s32 state = readS32(self + 0x218u);
    if (state == 1 || state == 2) {
        botw::GuestLocal<botw::be<u32>> queryArg;
        *queryArg.ptr() = 7u;
        if (callS32(0x02e35b78u, readGuestPtr(0x10467c34u), queryArg.ptr()) == 0 &&
            callS32(0x02c33370u) == 0) {
            botw::GuestLocal<botw::be<u32>> setArg;
            *setArg.ptr() = 7u;
            callVoid(0x02e34e28u, readGuestPtr(0x10467c34u), setArg.ptr(), 1u);
        }
        state = readS32(self + 0x218u);
    } else if (state == 0) {
        botw::GuestLocal<botw::be<u32>> queryArg;
        *queryArg.ptr() = 7u;
        if (callS32(0x02e35b78u, readGuestPtr(0x10467c34u), queryArg.ptr()) != 0) {
            botw::GuestLocal<botw::be<u32>> setArg;
            *setArg.ptr() = 7u;
            callVoid(0x02e34e28u, readGuestPtr(0x10467c34u), setArg.ptr(), 0u);
        }
        state = readS32(self + 0x218u);
    }

    switch (state) {
    case 0:
        callVoid(0x02c20548u, self);
        break;
    case 1:
        callVoid(0x02c207f8u, self);
        break;
    case 2:
        callVoid(0x02c20a3cu, self);
        break;
    case 3:
        callVoid(0x02c20b0cu, self);
        break;
    case 4:
        callVoid(0x02c20d78u, self);
        break;
    case 5:
        callVoid(0x02c20f0cu, self);
        break;
    default:
        break;
    }
}

void updateCursorInputState_02e89ce0(u8* self) {
    if ((readU8(self + 0x4du) & 2u) != 0u) {
        return;
    }
    writeU16(self + 0x24u, 0u);
    if ((readU8(self + 0x4du) & 8u) != 0u) {
        return;
    }

    const u32 activeCount = callU32(0x02e89a1cu, self);
    if ((readU8(self + 0x4du) & 1u) != 0u) {
        writeU16(self + 0x24u, static_cast<u16>(readU16(self + 0x24u) | 4u));
        writeU8(self + 0x4du, static_cast<u8>(readU8(self + 0x4du) & 0xfeu));
    }

    writeU32(self + 0x18u, activeCount);
    if (readU8(self + 0x4du) == 0u) {
        writeU32(self + 0x18u, activeCount + readU32(self + 0x44u));
    }

    u32 heldMask = callU32(0x02e89ab4u, self);
    if (readU8(self + 0x4du) == 0u) {
        heldMask += readU32(self + 0x48u);
    }
    if (readU32(self + 0x1cu) != heldMask) {
        writeU32(self + 0x1cu, heldMask);
        writeU16(self + 0x24u, static_cast<u16>(readU16(self + 0x24u) | 0x40u));
        callVoid(0x02e89bf4u, self);
    }

    const u32 releaseMask = callU32(0x02e89b4cu, self);
    writeU32(self + 0x20u, releaseMask);
    if (readU8(self + 0x4du) == 0u) {
        writeU32(self + 0x20u, releaseMask + readU32(self + 0x48u));
    }

    u8 stateFlags = readU8(self + 0x4du);
    if (activeCount < 5u) {
        writeU16(self + 0x24u, static_cast<u16>(readU16(self + 0x24u) | 1u));
    } else {
        writeU8(self + 0x26u, 0u);
    }

    if (stateFlags == 0u) {
        if (readU32(self + 0x44u) != 0u) {
            const u16 prevMask = readU16(self + 0x24u);
            writeU16(self + 0x24u, static_cast<u16>(prevMask | 0x80u));
            if (readU8(self + 0x4cu) != 0u) {
                stateFlags = readU8(self + 0x4du);
                writeU16(self + 0x24u, static_cast<u16>(prevMask | 0x180u));
                writeU8(self + 0x4cu, 0u);
                if ((stateFlags & 4u) != 0u) {
                    writeU16(self + 0x24u, static_cast<u16>(readU16(self + 0x24u) | 0x400u));
                    if ((readU8(self + 0x4du) & 4u) != 0u) {
                        writeU8(self + 0x4du, static_cast<u8>((readU8(self + 0x4du) & 0xfbu) | 8u));
                    }
                }
                return;
            }
            writeU16(self + 0x24u, static_cast<u16>((prevMask & 0xfeffu) | 0x80u));
        }
        stateFlags = readU8(self + 0x4du);
        writeU8(self + 0x4cu, 0u);
    }

    if ((stateFlags & 4u) != 0u) {
        writeU16(self + 0x24u, static_cast<u16>(readU16(self + 0x24u) | 0x400u));
        if ((readU8(self + 0x4du) & 4u) != 0u) {
            writeU8(self + 0x4du, static_cast<u8>((readU8(self + 0x4du) & 0xfbu) | 8u));
        }
    }
}

u8* initResourceMgr_0308f114(u8* self) {
    self = allocIfNull(self, 0x1ccu);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x1c8u, 0x1025e884u);
    initListHeadPair(self, 0x00u);
    initListHeadPair(self, 0x10u);
    writeU32(self + 0x28u, 0u);
    writeU8(self + 0x25u, 0u);
    writeU8(self + 0x24u, 1u);
    writeU32(self + 0x20u, 0u);
    callVoid(0x030be108u, self + 0x2cu);
    writeU32(self + 0x1cu, 0x18u);
    writeU32(self + 0x0cu, 0x10u);
    writeU32(self + 0x1c4u, 0x10549628u);
    writeU32(self + 0x1c0u, 0u);

    u8* const heapMgr = readGuestPtr(0x1046c928u);
    if (heapMgr != nullptr && readS32(heapMgr + 0xdcu) > 0) {
        u32 firstHeap = 0u;
        if (readS32(heapMgr + 0xdcu) != 0) {
            firstHeap = readU32(readPtr(heapMgr + 0xe4u));
        }
        callVoid(0x030be68cu, self + 0x2cu, firstHeap, 1u);
    }

    callVoid(0x030be358u, self + 0x2cu, 6u, guestPtr(0x1025e87cu), 0u);
    callVoid(0x030bd0dcu, self + 0x2cu, 3u, 0u, 0u);
    callVoid(0x030bd0dcu, self + 0x2cu, 0x3cu, 0x1eu, 5u);
    callVoid(0x0308f090u, guestPtr(0x10549628u));
    return self;
}

void updateListScrollOffset_02e7dd28(u8* self, u8* ctx) {
    botw::GuestLocal<std::array<u8, 16u>> rangeOut;
    for (u32 i = 0u; i < 16u; i += 4u) {
        writeU32(rangeOut.ptr()->data() + i, 0u);
    }

    callVoid(0x02e7cb3cu, self, readU32(self + 0x29cu), rangeOut.ptr()->data() + 0x00u,
             rangeOut.ptr()->data() + 0x04u, rangeOut.ptr()->data() + 0x08u,
             rangeOut.ptr()->data() + 0x0cu);

    const u32 itemCount = readU32(self + 0x21cu);
    const u32 firstIdx = readU32(rangeOut.ptr()->data() + 0x00u);
    if (firstIdx >= itemCount) {
        return;
    }

    u8* const itemArr = readPtr(self + 0x224u);
    u8* const firstItem = readPtr(itemArr + firstIdx * 4u);
    if (firstItem == nullptr) {
        return;
    }

    const s32 axis = readS32(self + 0x8cu);
    const s32 delta = readS32(firstItem + 0x230u) - readS32(self + 0x29cu);
    if (axis == 0 && readS32(firstItem + 0x238u) < delta) {
        return;
    }
    if (axis == 1 && readS32(firstItem + 0x234u) < delta) {
        return;
    }

    const u32 focusIdx = readU32(self + 0x274u);
    u8* const focusItem = (focusIdx < itemCount) ? readPtr(itemArr + focusIdx * 4u) : nullptr;
    if (focusItem == nullptr) {
        return;
    }

    const f32 threshold = readGuestF32(0x10217bc0u);
    const f32 itemWidth = callF32(0x02e799f4u, focusItem);
    if (itemWidth < threshold) {
        return;
    }

    f32 targetOffset = threshold;
    if (axis == 0) {
        const f32 mul =
            (readF32(self + 0x25cu) < 0.0f) ? readGuestF32(0x10217bb4u) : readGuestF32(0x10217bb0u);
        targetOffset = -(mul * itemWidth);
    } else if (axis == 1) {
        const f32 mul =
            (readF32(self + 0x260u) < 0.0f) ? readGuestF32(0x10217bb4u) : readGuestF32(0x10217bb0u);
        targetOffset = -(mul * itemWidth);
    }

    const f32 prevOffset = callF32(0x02e7d8bcu, self, readS32(focusItem + 0x278u) - 1, focusIdx);
    callVoid(0x02e7dc68u, targetOffset - prevOffset, self, ctx);
}

u8* initItemNameCtrlA_02f4444c(u8* self) {
    return initItemEntryStringCtrl(self, 0x1022bba8u, 0x1022bbc0u, 0x1022bb10u, 0x1022bb40u);
}

u8* initItemNameCtrlB_02f7b530(u8* self) {
    return initItemEntryStringCtrl(self, 0x1023111cu, 0x10231134u, 0x10231024u, 0x10231054u);
}

u8* initItemNameCtrlC_02f8aec4(u8* self) {
    return initItemEntryStringCtrl(self, 0x102352fcu, 0x10235314u, 0x10235264u, 0x10235294u);
}

u8* initItemNameCtrlD_02f93524(u8* self) {
    return initItemEntryStringCtrl(self, 0x10237e3cu, 0x10237e54u, 0x10237d74u, 0x10237da4u);
}

u8* initItemNameCtrlE_03013afc(u8* self) {
    return initItemEntryStringCtrl(self, 0x10250d5cu, 0x10250d74u, 0x10250c94u, 0x10250cc4u);
}

u8* initHttpClientCtx_030cb670(u8* self) {
    self = allocIfNull(self, 0x68u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0x1027c200u);
    u8* const base = memberSlotOrAlloc(self, 0x04u, 0x3cu);
    if (base != nullptr) {
        callVoid(0x030a594cu, base);
        writeU32(base + 0x0cu, 0x1027c140u);
        u8* const slotA = memberSlotOrAlloc(base, 0x10u, 0x10u);
        if (slotA != nullptr) {
            writeU32(slotA + 0x04u, 0u);
            writePtr(slotA + 0x08u, base);
            writeU32(slotA + 0x00u, 0u);
            writeU32(slotA + 0x0cu, 0u);
        }
        writeU32(base + 0x20u, 0u);
        writeU8(base + 0x38u, 0u);
        u8* const callbackSlot = memberSlotOrAlloc(base, 0x24u, 0x10u);
        if (callbackSlot != nullptr) {
            u8* const inner = memberSlotOrAlloc(callbackSlot, 0u, 0x10u);
            if (inner != nullptr) {
                writePtr(inner + 0x04u, self);
                writeU32(inner + 0x00u, 0x1027c1b8u);
                writeU16(inner + 0x08u, 0u);
                writeU16(inner + 0x0au, 0xffffu);
                writeU32(inner + 0x0cu, 0x030cbdb0u);
            }
            writeU32(callbackSlot, 0x1027c1d0u);
        }
        writePtr(base + 0x20u, callbackSlot);
    }
    initZeroPair(self, 0x40u);
    initZeroPair(self, 0x48u);
    writeU8(self + 0x54u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU64(self + 0x60u, callU64(kCafeOsGetTimeAddr));
    return self;
}

u8* initTextArchiveEntry_0305d6b0(u8* self) {
    self = allocIfNull(self, 0x144u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x140u, 0x1025ac1cu);
    initZeroPair(self, 0x00u);
    u8* const table = memberSlotOrAlloc(self, 0x08u, 0xa8u);
    if (table != nullptr) {
        writeU16(table + 0x04u, 0u);
        writeU32(table + 0x00u, 0u);
        writeU16(table + 0x06u, 0u);
    }
    writeU32(self + 0xb0u, 0u);
    initFixedSafeString(self, 0xb4u, 0x8cu, 0x80u, 0x1025ab70u, 0x1025aba0u);
    return self;
}

void updateActorIdleCounter_02b164ac(u8* self) {
    bool isBusy = false;
    u8* const actorPtr = readPtr(self + 0x00u);
    u8* const subActor = callPtr(0x037966a8u, actorPtr);
    if (subActor == nullptr) {
        u8* const actionMgr = readPtr(actorPtr + 0xf4u);
        if (actionMgr != nullptr) {
            u8* const curAction = readPtr(actionMgr + 0x64u);
            u8* const nextAction = readPtr(actionMgr + 0x68u);
            if (nextAction != nullptr && readU32(nextAction + 0x58u) != 0u) {
                isBusy = true;
            }
            if (curAction != nullptr && readU32(curAction + 0x08u) != 0u) {
                botw::GuestLocal<std::array<u8, 0x0cu>> pairOut;
                callVoid(0x034cefacu, pairOut.ptr()->data(), curAction + 0x34u,
                         readU32(curAction + 0x08u));
                if (readU32(pairOut.ptr()->data() + 0x00u) !=
                    readU32(pairOut.ptr()->data() + 0x08u)) {
                    writeS32(self + 0x04u, 0);
                    return;
                }
            }
            if (isBusy) {
                writeS32(self + 0x04u, 0);
                return;
            }
        }
    } else {
        u8* const nextAction = callPtr(0x0344e770u, subActor);
        if (nextAction != nullptr && readU32(nextAction + 0x58u) != 0u) {
            isBusy = true;
        }
        u8* const curAction = callPtr(0x0344e750u, subActor);
        if (curAction != nullptr && readU32(curAction + 0x08u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x0cu>> pairOut;
            callVoid(0x034cefacu, pairOut.ptr()->data(), curAction + 0x34u,
                     readU32(curAction + 0x08u));
            if (readU32(pairOut.ptr()->data() + 0x00u) != readU32(pairOut.ptr()->data() + 0x08u)) {
                writeS32(self + 0x04u, 0);
                return;
            }
        }
        if (isBusy) {
            writeS32(self + 0x04u, 0);
            return;
        }
    }

    const s32 count = readS32(self + 0x04u);
    if (count < 10000) {
        writeS32(self + 0x04u, count + 1);
    }
}

void startFadeOrSoundCue_02b57030(u8* self, const u8* params) {
    u8* const soundMgr = readGuestPtr(0x1047b054u);
    if (readU8(self + 0x0cu) != 0u || readU32(params + 0x00u) == 0u ||
        readU32(params + 0x04u) == 0u || soundMgr == nullptr) {
        return;
    }

    const u32 type = readU32(params + 0x08u);
    writeU32(self + 0x08u, type);

    u32 cueMode = 1u;
    s32 subMode = 0;
    u32 durationWord = 0u;
    if (type == 0u) {
        writeF32(self + 0x00u, readGuestF32(0x101af688u));
        subMode = readS32(params + 0x0cu);
        durationWord = readU32(params + 0x14u);
        cueMode = 0u;
    } else if (type == 1u) {
        writeF32(self + 0x00u, readGuestF32(0x101af688u));
        subMode = readS32(params + 0x0cu);
        durationWord = readU32(params + 0x14u);
    } else if (type == 2u) {
        writeF32(self + 0x00u, s32ToF32ViaBias(readS32(params + 0x10u), readGuestF64(0x101af690u)));
        subMode = readS32(params + 0x0cu);
        durationWord = readU32(params + 0x14u);
    } else if (type == 3u) {
        writeF32(self + 0x00u, readGuestF32(0x101af688u));
        subMode = readS32(params + 0x0cu);
        durationWord = readU32(params + 0x14u);
        cueMode = 4u;
    } else {
        return;
    }

    const u32 flag = (subMode == 1 || subMode == 2) ? 1u : 0u;
    writeU32(self + 0x04u, durationWord);
    callVoid(0x035fdeacu, readGuestF32(0x101af698u), soundMgr, readU32(params + 0x00u),
             readU32(params + 0x04u), readU32(params + 0x14u), cueMode, flag, 0u);
}

u8* initIconLayoutNode_02b44c48(u8* self, u32 tag) {
    self = allocIfNull(self, 0xb8u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, tag);
    initSafeStringSlot(self, 0x04u, 0x10263a00u);
    initVec3FromGuest(self, 0x0cu, 0x101ae73cu);
    initVec3FromGuest(self, 0x18u, 0x101ae740u);
    if (guestAddrOf(self) + 0x24u == 0u) {
        callPtr(0x0308e578u, 0xcu);
    }
    callVoid(0x0312496cu, self + 0x30u);
    writeU32(self + 0xa8u, readGuestU32(0x101ae748u));
    writeU32(self + 0xacu, readGuestU32(0x101ae738u));
    writeU32(self + 0xb0u, readGuestU32(0x101ae74cu));
    writeU32(self + 0xa4u, readGuestU32(0x101ae744u));
    writeU8(self + 0xb4u, 0u);
    return self;
}

u8* initMessageLogEntry_02e6cb1c(u8* self) {
    self = allocIfNull(self, 0x12cu);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x128u, 0x102175b8u);
    initFixedSafeString(self, 0x04u, 0x10cu, 0x100u, 0x10217524u, 0x10217554u);
    writeU8(self + 0x110u, 0u);
    initZeroPair(self, 0x114u);
    initZeroPair(self, 0x11cu);
    writeU8(self + 0x125u, 0u);
    writeU8(self + 0x124u, 0u);
    return self;
}

void updateInputButtonFlags_02e961d0(u8* self) {
    callVoid(0x02e930ecu, self);
    u8* const ptrA = readGuestPtr(0x1046d5b0u);
    u8* const ptrB = readPtr(ptrA + 0x710u);
    u8* const ptrC = readPtr(ptrB + 0x00u);
    if (readU32(ptrC + 0xf4u) == 0u) {
        return;
    }

    const s32 keyA = readS32(self + 0x60u);
    if (keyA != -1) {
        const u32 pressed = callU32(0x02e141ccu, keyA, 0u);
        const u32 prevFlags = readU32(self + 0x2cu);
        if ((((prevFlags >> 17) & 1u) ^ pressed) & 0xffu) {
            if (pressed != 0u) {
                writeU32(self + 0x2cu, prevFlags | 0x60000u);
            } else {
                writeU32(self + 0x2cu, (prevFlags & 0xfffdffffu) | 0x40000u);
            }
        } else {
            writeU32(self + 0x2cu, prevFlags & 0xfffbffffu);
        }
    }

    const s32 keyB = readS32(self + 0x64u);
    if (keyB != -1) {
        const u32 pressed = callU32(0x02e141ccu, keyB, 0u);
        const u32 prevFlags = readU32(self + 0x2cu);
        if ((((prevFlags >> 19) & 1u) ^ pressed) & 0xffu) {
            if (pressed != 0u) {
                writeU32(self + 0x2cu, prevFlags | 0x180000u);
            } else {
                writeU32(self + 0x2cu, (prevFlags & 0xfff7ffffu) | 0x100000u);
            }
        } else {
            writeU32(self + 0x2cu, prevFlags & 0xffefffffu);
        }
    }
}

u8* readSaveBlockChunk_0306f3fc(u8* block, s32 sectorIdx, u8* outInfo) {
    const u32 totalSize = readU32(block + 0x08u);
    const u32 baseAddr = readU32(block + 0x04u);
    if (static_cast<s32>(totalSize) <= 0 || sectorIdx < 0 ||
        sectorIdx >= static_cast<s32>(totalSize >> 9)) {
        return nullptr;
    }

    u32 ptr = baseAddr + static_cast<u32>(sectorIdx) * 0x200u;
    if (ptr == 0u) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x14u>> readCtx;
    writeU32(readCtx.ptr()->data() + 0x00u, 0x10263a00u);
    writeU32(readCtx.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    writeU32(readCtx.ptr()->data() + 0x08u, 0u);
    writeU32(readCtx.ptr()->data() + 0x0cu, 0u);
    writeU32(readCtx.ptr()->data() + 0x10u, 0u);

    const s32 diffHi = (ptr < baseAddr) ? -1 : 0;
    const u32 diffLo = ptr - baseAddr;
    s32 readOk = 0;
    if (diffHi < 0) {
        readOk = callS32(0x0306eed4u, block, readCtx.ptr()->data(), ptr, totalSize);
    } else {
        const s32 totalHi = static_cast<s32>(totalSize) >> 31;
        u32 readSize = 0u;
        if (diffHi < totalHi || (diffHi == totalHi && diffLo <= totalSize)) {
            readSize = totalSize - diffLo;
        }
        readOk = callS32(0x0306eed4u, block, readCtx.ptr()->data(), ptr, readSize);
    }

    if (readOk == 0) {
        return nullptr;
    }

    ptr += 0x200u;
    const u32 endOff = ptr - baseAddr;
    const s32 endHi = (ptr < baseAddr) ? -1 : 0;
    if (endHi < 0 || (static_cast<s32>(endOff) >> 31) != endHi) {
        return nullptr;
    }

    if (outInfo != nullptr) {
        writeU32(outInfo + 0x00u, endOff);
        writeU32(outInfo + 0x04u, readU32(readCtx.ptr()->data() + 0x0cu));
    }
    return guestPtr(ptr);
}

void updateSubScreenState_02ff31e0(u8* self) {
    const s32 state = readS32(self + 0x1ee8u);
    if (state == 2) {
        if (readActorLinkStatus(self, 0x1dbcu, 0x1f04u, readU8(self + 0x1dc8u)) != 0u) {
            writeU32(self + 0x1ee8u, 3u);
        }
    } else if (state == 1 && callS32(0x03060e78u, self + 0x1eecu) != 0) {
        const u8 slotIdx = readU8(self + 0x1dc8u);
        writeU32(self + 0x1ee8u, 2u);
        triggerActorLinkAnim(self, 0x1dbcu, 0x1f04u, slotIdx);
    }
}

u8* initHttpReqParam_0309f2dc(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x0309ec00u, self);
    writeU32(self + 0x00u, 0x1026037cu);
    writeU32(self + 0x28u, 0u);
    initSafeStringSlot(self, 0x2cu, 0x102602f8u);
    initSafeStringSlot(self, 0x34u, 0x102602f8u);
    initSafeStringSlot(self, 0x3cu, 0x102602f8u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x4cu, 0x0309f2c4u);
    return self;
}

u8* initSaveSlotKey_030ff240(u8* self) {
    self = allocIfNull(self, 0x40u);
    if (self == nullptr) {
        return nullptr;
    }
    if (guestAddrOf(self) + 0x00u == 0u) {
        callPtr(0x0308e578u, 0xcu);
    }
    if (guestAddrOf(self) + 0x0cu == 0u) {
        callPtr(0x0308e578u, 0xcu);
    }
    if (guestAddrOf(self) + 0x18u == 0u) {
        callPtr(0x0308e578u, 0xcu);
    }
    initFixedSafeString(self, 0x24u, 0x1cu, 0x10u, 0x1027e2e4u, 0x1027e314u);
    return self;
}

u32 isAbilityEnabled_0307a00c(u32 abilityId) {
    u32 enabled = 1u;
    if (abilityId < 3u || abilityId == 8u || (abilityId > 9u && abilityId < 0xeu)) {
        enabled = (callS32(0x03089910u) == 0 && callS32(0x03089a30u) == 0) ? 1u : 0u;
    } else if (abilityId == 3u) {
        enabled =
            (callS32(0x0308987cu) == 0 && callS32(0x03089910u) == 0 && callS32(0x03089a30u) == 0)
                ? 1u
                : 0u;
    }

    const s32 activeIdx = readS32(readGuestPtr(0x1046bdd8u) + 0xa8u);
    if (activeIdx != -1) {
        u8* const activeEntry = readGuestPtr(0x1046c3d8u + static_cast<u32>(activeIdx) * 4u);
        if (abilityId == readU32(activeEntry + 0x00u)) {
            enabled = 0u;
        }
    }
    return enabled;
}

void cancelCurrentActionState_02e41848(u8* self) {
    s32 state = readS32(self + 0x28u);
    if (state == 0x1c || state == 0x1d || state == 0x0e || state == 0x0f || state == 0x14 ||
        state == 0x15) {
        return;
    }

    if (state == 0x0b || state == 2) {
        writeU32(self + 0x28u, 0x1cu);
        writeU8(self + 0x1963u, (state == 0x0b) ? 1u : 0u);
        return;
    }

    if (state == 0x0d) {
        callVoid(0x0307cb90u);
        callVoid(0x03617090u, 0u);
        state = readS32(self + 0x28u);
    }

    if (state != 0x0b && state != 2) {
        writeU8(self + 0x1964u, 0u);
        writeU32(self + 0x28u, 0u);
        u8* const mgrA = readGuestPtr(0x1046d618u);
        if (mgrA != nullptr) {
            callVoid(0x0324fe1cu, mgrA);
        }
        u8* const mgrB = readGuestPtr(0x1046d5b0u);
        if (mgrB != nullptr) {
            writeU32(mgrB + 0x730u, readU32(mgrB + 0x730u) & 0xffefffffu);
        }
        writeU16(self + 0x1970u, static_cast<u16>(readU16(self + 0x1970u) & 0xbe7fu));
    }
}

u32 resolveMapActorLink_02b7d3f0(u8* self) {
    if (callS32(0x02b38decu, self + 0x04u) == 0) {
        return 0u;
    }
    if (readU8(self + 0x0cu) == 0u) {
        writeU32(self + 0x38u, 3u);
        callVoid(0x0378da14u, self + 0x24u);
        return 1u;
    }

    writeU32(self + 0x38u, 2u);
    callVoid(0x03127004u, readPtr(self + 0x00u) + 0xbf0u, self + 0x30u, self + 0x24u);

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self + 0x24u, 0x101b0918u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e0bd0u, actorHandle.ptr()->data(), 0u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return 1u;
}

u32 initFontRenderResources_02e8cdc4(u8* self) {
    botw::GuestLocal<std::array<u8, 8u>> heapName;
    writeU32(heapName.ptr()->data() + 0x00u, 0x10218ad8u);
    writeU32(heapName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    u8* const parentHeap = callPtr(0x03046fb4u);
    u8* const heap =
        callPtr(0x030a5e24u, 0x32000u, heapName.ptr()->data(), parentHeap, 4u, 0xffffffffu, 0u);
    writePtr(self + 0x1cu, heap);
    if (heap == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10u>> bufArg;
    botw::GuestLocal<std::array<u8, 0x0cu>> samplerArg;
    callVoid(0x03987f08u, bufArg.ptr()->data());
    writeU32(bufArg.ptr()->data() + 0x04u, 2u);
    callVoid(0x0398b61cu, samplerArg.ptr()->data());
    writeU32(samplerArg.ptr()->data() + 0x04u, 4u);

    u8* const fileA = callPtr(0x037ddba0u, self + 0x28u);
    if (fileA != nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> strA;
        writeU32(strA.ptr()->data() + 0x00u, 0x10218ab0u);
        writeU32(strA.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        u8* const resA =
            callPtr(0x03984d84u, fileA, strA.ptr()->data(), bufArg.ptr()->data(), heap, 0u);
        writePtr(self + 0x20u, resA);
        if (resA != nullptr) {
            botw::GuestLocal<botw::be<u32>> fileSlot;
            *fileSlot.ptr() = guestAddrOf(fileA);
            callVoid(0x039852bcu, resA, fileSlot.ptr(), 1u, samplerArg.ptr()->data(), heap);
        }
    }

    u8* const fileB = callPtr(0x037ddba0u, self + 0x58u);
    if (fileB != nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> strB;
        writeU32(strB.ptr()->data() + 0x00u, 0x10218ac4u);
        writeU32(strB.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        u8* const resB =
            callPtr(0x03984d84u, fileB, strB.ptr()->data(), bufArg.ptr()->data(), heap, 0u);
        writePtr(self + 0x24u, resB);
        u8* const fileC = callPtr(0x037ddba0u, self + 0x88u);
        if (fileC != nullptr && resB != nullptr) {
            botw::GuestLocal<botw::be<u32>> fileSlot;
            *fileSlot.ptr() = guestAddrOf(fileC);
            callVoid(0x039852bcu, resB, fileSlot.ptr(), 1u, samplerArg.ptr()->data(), heap);
        }
    }

    vcallAt<void>(readPtr(self + 0x1cu), 0x0cu, 0x2cu);
    return (readPtr(self + 0x20u) != nullptr && readPtr(self + 0x24u) != nullptr) ? 1u : 0u;
}

u32 setupAlbumPreviewActor_02c09eec(u8* self) {
    writeU32(self + 0x10cu, 5u);
    u8* const customHeap = readPtr(readGuestPtr(0x10463f6cu) + 0x10u);
    u8* prevHeap = guestPtr(1u);
    if (customHeap != nullptr) {
        prevHeap = callPtr(0x030aa420u, readGuestPtr(0x1046c8b0u), customHeap);
    }

    u8* const actor = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x101bf9a0u),
                              customHeap, 0u, 0u, 0u);
    if (readGuestU32(0x1049054cu) == 0u) {
        writeGuestU32(0x1049054cu, 1u);
        writeGuestU32(0x10490550u, 0x101bf648u);
    }
    if (actor != nullptr && vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10490550u)) != 0u) {
        callVoid(0x02c02d08u, actor, self);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x2000u);
        callVoid(0x0378dce8u, self + 0x544u, actor, 0u);
    }

    if (prevHeap != guestPtr(1u)) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }

    writeU32(self + 0xcd4u, callU32(0x02e586e0u));

    botw::GuestLocal<std::array<u8, 0x14u>> camParams;
    writeU32(camParams.ptr()->data() + 0x00u, readGuestU32(0x101bf934u));
    writeU32(camParams.ptr()->data() + 0x04u, readGuestU32(0x101bf990u));
    writeU32(camParams.ptr()->data() + 0x08u, readGuestU32(0x101bf994u));
    writeU32(camParams.ptr()->data() + 0x0cu, readGuestU32(0x101bf998u));
    writeU32(camParams.ptr()->data() + 0x10u, readGuestU32(0x101bf99cu));
    callVoid(0x02e57b70u, self + 0xfd0u, camParams.ptr()->data());

    botw::GuestLocal<std::array<u8, 0x0cu>> mtxArg;
    callVoid(0x0382cc8cu, mtxArg.ptr()->data());
    writePtr(mtxArg.ptr()->data() + 0x00u, self + 0x1f8u);
    u8* const modelObj = readPtr(self + 0x398u);
    if (modelObj != nullptr) {
        callVoid(0x03828858u, modelObj, mtxArg.ptr()->data());
    }

    callVoid(0x03417d8cu, self + 0x53cu);
    u8* const previewCtrl = callPtr(0x02e57cacu);
    if (previewCtrl != nullptr) {
        callVoid(0x02e57dc0u, previewCtrl, self);
    }
    return 1u;
}

void updateActorNameDisplay_02b30174(u8* self) {
    callVoid(0x02a29184u, readGuestPtr(0x1046378cu) + 0xda0u, readPtr(self + 0x04u));
    if (callS32(0x0378da88u, self + 0x19cu) != 0) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
        writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
        writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
        writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

        u8* lock = nullptr;
        resolveActorHandle(actorHandle.ptr()->data(), self + 0x19cu, 0x101ac8dcu, &lock);
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }

        botw::GuestLocal<botw::be<u32>> colorArg;
        *colorArg.ptr() = 0x0300000du;
        u8* const namePtr = callPtr(0x030e0414u, actorHandle.ptr()->data());
        callVoid(0x03799f3cu, readPtr(self + 0x04u), namePtr, colorArg.ptr(), 0u, 0u);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    }

    if (readU32(self + 0x1a8u) != 0u || readU8(self + 0x1acu) != 0u) {
        callVoid(0x0378c734u, self + 0x1a8u);
    }
    u8* const iconNode = callPtr(0x02b2f48cu, self, 0u);
    if (iconNode != nullptr) {
        callVoid(0x0378a374u, iconNode, 0u);
    }
}

bool isActorWithinRange_02b85d00(const u8* actorLink, const u8* targetPos) {
    if (callS32(0x02b85cf0u) == 0) {
        return false;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101b0de8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    u8* const mtx = callPtr(0x030e3a9cu, actorHandle.ptr()->data());
    const f32 actorX = readF32(mtx + 0x0cu);
    const f32 actorZ = readF32(mtx + 0x2cu);
    const f32 dx = actorX - readF32(targetPos + 0x00u);
    const f32 dz = actorZ - readF32(targetPos + 0x08u);
    const f32 distSq = std::fmaf(dx, dx, dz * dz);

    f32 invScale = readGuestF32(0x101b0e08u);
    if (invScale < distSq) {
        const f32 est = 1.0f / std::sqrt(distSq);
        const f32 half = readGuestF32(0x101b0e0cu);
        const f32 three = readGuestF32(0x101b0e10u);
        invScale = std::fmaf(-(est * est), distSq, three) * (est * half);
    }
    const bool within = (invScale * distSq) < readGuestF32(0x10463d2cu);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return within;
}

void applyActorInfoToCaption_02b140d4(u8* self, s32 mode) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* const actorLink = callPtr(0x02b13538u);
    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101ab57cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    if (callS32(0x030e0facu, actorHandle.ptr()->data()) == 0) {
        callVoid(0x030e0e24u, actorHandle.ptr()->data(), readPtr(self + 0x08u) + 0x1f8u, 0u, 0u, 0u,
                 0u, 0u, 0xffffffffu);
    }

    u8* const textPtr = callPtr(0x030e0414u, actorHandle.ptr()->data());
    if (mode == 0) {
        callVoid(0x02b38984u, self + 0x74u, textPtr, 1u);
    } else {
        callVoid(0x02b38bb0u, self + 0x74u, textPtr, 1u);
    }
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
}

u32 hasRecipeIngredient_02e4cd6c(u8* itemNameSafeStr, s32 checkMain, s32 checkSub) {
    u8* const infoData = readGuestPtr(0x1046ca84u);
    u8* const pouchMgr = readGuestPtr(0x10469978u);
    if (infoData == nullptr || pouchMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0xf0u>> recipeInfo;
    u8* const buf = recipeInfo.ptr()->data();
    const u8 emptyChar = readGuestU8(0x10263a00u);
    for (u32 i = 0u; i < 3u; ++i) {
        u8* const slot = buf + 0x04u + i * 0x50u;
        initBufferedSafeString(slot, 0x40u);
        writeU8(readPtr(slot + 0x00u), emptyChar);
        writeU32(slot + 0x04u, 0x102155ccu);
    }

    vcallAt<void>(itemNameSafeStr, 0x04u, 0x1cu);
    callVoid(0x0310fcccu, infoData, readU32(itemNameSafeStr + 0x00u), buf);
    if (readS32(buf + 0x00u) <= 0) {
        return 0u;
    }

    u8* const slot0 = buf + 0x04u;
    if (checkMain != 0 && readU8(readPtr(slot0 + 0x00u)) != emptyChar &&
        callS32(0x02eb6b94u, pouchMgr, slot0) != 0) {
        return 1u;
    }
    if (checkSub == 0) {
        return 0u;
    }

    u8* const slot1 = buf + 0x54u;
    if (readU8(readPtr(slot1 + 0x00u)) != emptyChar && callS32(0x02eb6b94u, pouchMgr, slot1) != 0) {
        return 1u;
    }

    u8* const slot2 = buf + 0xa4u;
    if (readU8(readPtr(slot2 + 0x00u)) != emptyChar && callS32(0x02eb6b94u, pouchMgr, slot2) != 0) {
        return 1u;
    }

    return 0u;
}

void updateDebugFadeOverlay_030c7214(u8* self) {
    if (readGuestU32(0x1048a8dcu) == 0u) {
        writeGuestU32(0x1048a8dcu, 1u);
        callVoid(0x03c1d184u, guestPtr(0x10485740u));
        callVoid(0x0420ce6cu, guestPtr(0x1046c95cu));
    }

    f32 alpha = readGuestF32(0x10485764u);
    const s32 curFrame = readGuestS32(0x1048576cu);
    const s32 endFrame = readGuestS32(0x10485768u);
    if (curFrame < endFrame) {
        const f32 startAlpha = readGuestF32(0x10485760u);
        const f64 bias = readGuestF64(0x1027baf8u);
        const f32 curF = s32ToF32ViaBias(curFrame, bias);
        const f32 endF = s32ToF32ViaBias(endFrame, bias);
        alpha = startAlpha + ((alpha - startAlpha) * curF) / endF;
    }

    const f32 targetAlpha = readGuestF32(0x1027bb00u);
    if (readS32(self + 0x0cu) == 1 && alpha == targetAlpha) {
        writeS32(self + 0x0cu, 2);
        return;
    }

    if (readS32(self + 0x0cu) != 2 && readS32(self + 0x08u) == 1 && alpha == targetAlpha) {
        u8* const target = readPtr(readPtr(self + 0x00u) + 0x1cu);
        if (readGuestU32(0x1048f644u) == 0u) {
            writeGuestU32(0x1048f644u, 1u);
            writeGuestU32(0x104924ecu, 0x1027bae0u);
        }
        if (target == nullptr || vcallAt<u32>(target, 0x00u, 0x0cu, guestPtr(0x104924ecu)) == 0u) {
            callVoid(0x030c6764u, nullptr, 0u);
        } else {
            callVoid(0x030c6764u, target, 0u);
        }
        writeU32(self + 0x08u, 2u);
    }
}

u32 getEquippedWeaponInfo_02d33378(u8* unusedCtx, u8* outParam) {
    (void)unusedCtx;
    u8* const mgr = readGuestPtr(0x10463f38u);
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    u8* const bound =
        resolveActorHandle(actorHandle.ptr()->data(), mgr + 0x40u, 0x101e28d4u, &lock);
    if (readS32(mgr + 0x44u) == -1) {
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return 0u;
    }

    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (bound != nullptr && callS32(0x0247a920u, actorHandle.ptr()->data()) != 0) {
        const u32 result = callU32(0x0247ac44u, actorHandle.ptr()->data(), outParam);
        callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
        return result;
    }

    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return 0u;
}

BOTW_EXPORT(0x02b5eabc, &uking::ui::selectRandomDialogVariant_02b5eabc);
BOTW_EXPORT(0x02b1cbe0, &uking::ui::logOrClearLayoutPair_02b1cbe0);
BOTW_EXPORT(0x02e377d8, &uking::ui::initScreenCtrlA_02e377d8);
BOTW_EXPORT(0x02de5fc4, &uking::ui::initScreenCtrlB_02de5fc4);
BOTW_EXPORT(0x02c20f5c, &uking::ui::updateAmiiboMenuState_02c20f5c);
BOTW_EXPORT(0x02e89ce0, &uking::ui::updateCursorInputState_02e89ce0);
BOTW_EXPORT(0x0308f114, &uking::ui::initResourceMgr_0308f114);
BOTW_EXPORT(0x02e7dd28, &uking::ui::updateListScrollOffset_02e7dd28);
BOTW_EXPORT(0x02f4444c, &uking::ui::initItemNameCtrlA_02f4444c);
BOTW_EXPORT(0x02f7b530, &uking::ui::initItemNameCtrlB_02f7b530);
BOTW_EXPORT(0x02f8aec4, &uking::ui::initItemNameCtrlC_02f8aec4);
BOTW_EXPORT(0x02f93524, &uking::ui::initItemNameCtrlD_02f93524);
BOTW_EXPORT(0x03013afc, &uking::ui::initItemNameCtrlE_03013afc);
BOTW_EXPORT(0x030cb670, &uking::ui::initHttpClientCtx_030cb670);
BOTW_EXPORT(0x0305d6b0, &uking::ui::initTextArchiveEntry_0305d6b0);
BOTW_EXPORT(0x02b164ac, &uking::ui::updateActorIdleCounter_02b164ac);
BOTW_EXPORT(0x02b57030, &uking::ui::startFadeOrSoundCue_02b57030);
BOTW_EXPORT(0x02b44c48, &uking::ui::initIconLayoutNode_02b44c48);
BOTW_EXPORT(0x02e6cb1c, &uking::ui::initMessageLogEntry_02e6cb1c);
BOTW_EXPORT(0x02e961d0, &uking::ui::updateInputButtonFlags_02e961d0);
BOTW_EXPORT(0x0306f3fc, &uking::ui::readSaveBlockChunk_0306f3fc);
BOTW_EXPORT(0x02ff31e0, &uking::ui::updateSubScreenState_02ff31e0);
BOTW_EXPORT(0x0309f2dc, &uking::ui::initHttpReqParam_0309f2dc);
BOTW_EXPORT(0x030ff240, &uking::ui::initSaveSlotKey_030ff240);
BOTW_EXPORT(0x0307a00c, &uking::ui::isAbilityEnabled_0307a00c);
BOTW_EXPORT(0x02e41848, &uking::ui::cancelCurrentActionState_02e41848);
BOTW_EXPORT(0x02b7d3f0, &uking::ui::resolveMapActorLink_02b7d3f0);
BOTW_EXPORT(0x02e8cdc4, &uking::ui::initFontRenderResources_02e8cdc4);
BOTW_EXPORT(0x02c09eec, &uking::ui::setupAlbumPreviewActor_02c09eec);
BOTW_EXPORT(0x02b30174, &uking::ui::updateActorNameDisplay_02b30174);
BOTW_EXPORT(0x02b85d00, &uking::ui::isActorWithinRange_02b85d00);
BOTW_EXPORT(0x02b140d4, &uking::ui::applyActorInfoToCaption_02b140d4);
BOTW_EXPORT(0x02e4cd6c, &uking::ui::hasRecipeIngredient_02e4cd6c);
BOTW_EXPORT(0x030c7214, &uking::ui::updateDebugFadeOverlay_030c7214);
BOTW_EXPORT(0x02d33378, &uking::ui::getEquippedWeaponInfo_02d33378);

} // namespace uking::ui
