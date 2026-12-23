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

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) { writeU32(p, guestAddrOf(val)); }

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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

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

[[maybe_unused]] inline bool initFixedSafeString(u8* self, u32 offset, u32 totalSize, u32 bufSize,
                                                 u32 baseVtbl, u32 derivedVtbl) {
    u8* const outer = memberSlotOrAlloc(self, offset, totalSize);
    if (outer == nullptr) {
        return false;
    }
    u8* const inner = memberSlotOrAlloc(outer, 0u, totalSize);
    if (inner != nullptr) {
        u8* const bufImpl = memberSlotOrAlloc(inner, 0u, 0xcu);
        if (bufImpl != nullptr) {
            u8* const strBase = memberSlotOrAlloc(bufImpl, 0u, 8u);
            if (strBase != nullptr) {
                writePtr(strBase + 0x00u, inner + 0x0cu);
                writeU32(strBase + 0x04u, kSafeStringVtblAddr);
            }
            writeU32(bufImpl + 0x08u, bufSize);
            writeU32(bufImpl + 0x04u, kBufferedSafeStringVtblAddr);
            callVoid(0x030b0fbcu, bufImpl);
        }
        writeU32(inner + 0x04u, baseVtbl);
        writeU8(readPtr(inner + 0x00u), readGuestU8(0x10263a00u));
    }
    writeU32(outer + 0x04u, derivedVtbl);
    return true;
}

[[maybe_unused]] inline void initOffsetList(u8* self, u32 offset) {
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

[[maybe_unused]] inline void initZeroPair(u8* self, u32 offset) {
    u8* const pair = memberSlotOrAlloc(self, offset, 8u);
    if (pair != nullptr) {
        writeU32(pair + 0x04u, 0u);
        writeU32(pair + 0x00u, 0u);
    }
}

[[maybe_unused]] inline u32 readIndexedLayoutEntry(u32 index) {
    const u8* const arr = readGuestPtr(0x1047e650u);
    const u32 count = readU32(arr + 0x14u);
    const u8* ptr = readPtr(arr + 0x18u);
    if (index < count) {
        ptr += index * 4u;
    }
    return readU32(ptr);
}

[[maybe_unused]] inline void resetSaveSlotRingEntry(u8* ring) {
    writeU32(ring + 0x10u, 0u);
    writeU32(ring + 0x0cu, 0u);
    const s32 cap = readS32(ring + 0x08u);
    u8* entry = guestPtr(0u);
    if (cap >= 1) {
        s32 idx = cap - 1;
        writeS32(ring + 0x0cu, idx);
        writeS32(ring + 0x10u, readS32(ring + 0x10u) + 1);
        if (cap <= idx) {
            idx -= cap;
        }
        entry = readPtr(ring + 0x04u) + idx * 0xe480;
    }
    writeU8(entry + 0x02u, 0u);
    writeU32(entry + 0x08u, 0u);
    writeU16(entry + 0x04u, 0u);
    writeU8(entry + 0x01u, 0u);
    writeU8(entry + 0x00u, 0u);
    writeU32(ring + 0x18u, 1u);
}

[[maybe_unused]] inline void populatePaneFromTable(u8* self, u32 tableIndex, u32 paneCStrAddr,
                                                   u8* tmpBuf) {
    const u32 count = readGuestU32(0x10543864u);
    u8* entry = readGuestPtr(0x10543868u);
    if (tableIndex < count) {
        entry += tableIndex * 0xcu;
    }
    callVoid(0x03082c70u, guestPtr(0x10543854u), entry, tmpBuf);
    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = paneCStrAddr;
    paneName->vtable = kSafeStringVtblAddr;
    callVoid(0x03082d88u, readPtr(self + 0x18u), paneName.ptr(), tmpBuf);
}

[[maybe_unused]] inline void clearPaneText(u8* self, u32 paneCStrAddr) {
    botw::GuestLocal<GuestSafeString> paneName;
    paneName->cstr = paneCStrAddr;
    paneName->vtable = kSafeStringVtblAddr;
    callVoid(0x03082e18u, readPtr(self + 0x18u), paneName.ptr(), guestPtr(0x10549fecu));
}

} // namespace

namespace uking::ui {

u8* initActorPageCtrl_02ddcdc4(u8* self, u32 val_1, u32 val_2) {
    self = allocIfNull(self, 0x1acu);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x02dccff4u, self, val_1, val_2);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x04u, 0x101edbfcu);
    initFixedSafeString(self, 0x1cu, 0x18cu, 0x180u, 0x101ed86cu, 0x101ed89cu);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU8(self + 0x1a8u, 0u);
    return self;
}

u8* initQuestSlotEntry_02ead4f8(u8* self) {
    self = allocIfNull(self, 0x98u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x94u, 0x10218f64u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, readGuestU32(0x1021952cu));
    initFixedSafeString(self, 0x08u, 0x8cu, 0x80u, 0x10218eacu, 0x10218edcu);
    return self;
}

u8* initGamePadMessageCtx_02e6cd94(u8* self) {
    self = allocIfNull(self, 0x118u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0xffffffffu);
    initFixedSafeString(self, 0x04u, 0x10cu, 0x100u, 0x10217524u, 0x10217554u);
    writeU32(self + 0x110u, 0x1eu);
    writeU32(self + 0x114u, 0xffffffffu);
    return self;
}

u8* initShopScreenCtrl_02f9935c(u8* self) {
    self = allocIfNull(self, 0x1ba0u);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x03008710u, self);
    writeU32(self + 0x10u, 0x1023a5fcu);
    writeU32(self + 0x0cu, 0x1023a12cu);
    writeU32(self + 0xa8u, 0x1023a60cu);
    writeU32(self + 0xa4u, 0x1023a624u);
    writeU32(self + 0x1b6cu, 0u);
    writeU32(self + 0x1b68u, 0u);
    u8* const arrayBuf = memberSlotOrAlloc(self, 0x1b70u, 0x1cu);
    if (arrayBuf != nullptr) {
        u8* const vec = memberSlotOrAlloc(arrayBuf, 0u, 0xcu);
        if (vec != nullptr) {
            writeU32(vec + 0x04u, 0u);
            writeU32(vec + 0x00u, 0u);
            writeU32(vec + 0x08u, 0u);
        }
        callVoid(0x0308ea24u, arrayBuf, 4u, arrayBuf + 0x0cu);
    }
    writeU32(self + 0x1b8cu, 0u);
    initZeroPair(self, 0x1b90u);
    initZeroPair(self, 0x1b98u);
    return self;
}

u8* initGuideTextEntry_0305ce80(u8* self) {
    self = allocIfNull(self, 0x54u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0x10259e78u);
    initFixedSafeString(self, 0x04u, 0x4cu, 0x40u, 0x10259ba8u, 0x10259bd8u);
    writeU32(self + 0x50u, 0xffffffffu);
    return self;
}

u8* initActorIconModel_02c14e70(u8* self, u32 arg) {
    self = allocIfNull(self, 0x44u);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x0312a644u, self, arg);
    writeU32(self + 0x00u, 0x101c0454u);
    u8* const sub = memberSlotOrAlloc(self, 0x10u, 0x2cu);
    if (sub != nullptr) {
        u8* const f0 = memberSlotOrAlloc(sub, 0x00u, 4u);
        if (f0 != nullptr) {
            writeU32(f0, 0u);
        }
        u8* const f1 = memberSlotOrAlloc(sub, 0x04u, 4u);
        if (f1 != nullptr) {
            writeU32(f1, 0u);
        }
        u8* const f2 = memberSlotOrAlloc(sub, 0x08u, 4u);
        if (f2 != nullptr) {
            writeU32(f2, 0xffffffffu);
        }
        writeU32(sub + 0x18u, 0u);
        writeU32(sub + 0x0cu, 0u);
        writeU32(sub + 0x28u, 0xffffffffu);
        writeU32(sub + 0x20u, 0xffffffffu);
        writeU32(sub + 0x1cu, 1u);
        writeU32(sub + 0x14u, readGuestU32(0x101c04acu));
        writeU32(sub + 0x10u, 0u);
        writeU32(sub + 0x24u, 1u);
    }
    writeU8(self + 0x40u, 0u);
    writeU8(self + 0x41u, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU8(self + 0x42u, 0u);
    return self;
}

u8* initInventoryFilterEntry_02e9d144(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x4cu, 0x1021b4b0u);
    if (!initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x10218dccu, 0x10218dfcu)) {
        return nullptr;
    }
    return self;
}

u8* initFadeMessageEntry_02e499fc(u8* self) {
    self = allocIfNull(self, 0x110u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x10cu, 0x100u, 0x10214f60u, 0x10214f90u);
    writeU8(self + 0x10cu, 0u);
    return self;
}

u8* initPorchItemKeyA_02ec27a8(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x1021b4f4u, 0x1021b524u);
    writeU32(self + 0x4cu, 1u);
    return self;
}

u8* initPorchItemKeyB_02fb871c(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x10240da0u, 0x10240dd0u);
    writeU32(self + 0x4cu, 1u);
    return self;
}

u8* initPorchItemKeyC_0301ff00(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x10252ca4u, 0x10252cd4u);
    writeU32(self + 0x4cu, 1u);
    return self;
}

u8* initPorchItemKeyD_0306ec04(u8* self) {
    self = allocIfNull(self, 0x50u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x1025c5e4u, 0x1025c614u);
    writeU32(self + 0x4cu, 1u);
    return self;
}

u8* initHeapListGroup_030bcba0(u8* self, u32 arg) {
    self = allocIfNull(self, 0x15cu);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x030bceacu, self, 0x1cu, 0x14u, 0x18u, 0xfu);
    writeU32(self + 0x138u, arg);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x130u, 0x1027ae3cu);
    initOffsetList(self, 0x13cu);
    initOffsetList(self, 0x14cu);
    writeU32(self + 0x148u, 0u);
    writeU32(self + 0x158u, 0x14cu);
    return self;
}

void updateSavePreviewState_02e3b4fc(u8* self) {
    u8* const saveMgr = readGuestPtr(0x1046d618u);
    if (saveMgr == nullptr || readGuestPtr(0x1046d5b0u) == nullptr) {
        return;
    }
    if (callS32(0x02e3b4d0u, self) == 0) {
        return;
    }
    u16 flags = 0u;
    if (callS32(0x02e3b23cu, self) == 0) {
        if (callS32(0x02e3b39cu, self) == 0) {
            return;
        }
        flags = readU16(self + 0x1970u);
        if (((flags >> 7) & 1u) != 0u) {
            writeU32(self + 0x28u, 2u);
            return;
        }
    } else {
        flags = readU16(self + 0x1970u);
        if (((flags >> 7) & 1u) != 0u) {
            writeU32(self + 0x28u, 2u);
            return;
        }
        if (((flags >> 8) & 1u) == 0u) {
            const u32 slotVal = callU32(0x0307cb7cu);
            const u32 idx = readU32(self + 0x1cu);
            u8* entry = self + 0x30u;
            if (idx < 8u) {
                entry += idx * 0x2f0u;
            }
            writeU32(entry + 0x2e0u, slotVal);
            const u32 argVal = callU32(0x0307cb7cu);
            callVoid(0x0324fdd8u, saveMgr, argVal);
            flags = readU16(self + 0x1970u);
            if (((flags >> 7) & 1u) != 0u) {
                writeU32(self + 0x28u, 2u);
                return;
            }
        }
    }
    if (((flags >> 8) & 1u) != 0u) {
        callVoid(0x0324f234u, saveMgr, 0u);
        writeU32(self + 0x28u, 2u);
        return;
    }
    callVoid(0x0324f2ccu, saveMgr, readU32(self + 0x1cu));
    writeU32(self + 0x28u, 2u);
}

u8* initShortNameEntry_030ff130(u8* self) {
    self = allocIfNull(self, 0x20u);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x04u, 0x1cu, 0x10u, 0x1027e2e4u, 0x1027e314u);
    return self;
}

u8* initHeapTrackerNode_030bda38(u8* self, u8* parent) {
    self = allocIfNull(self, 0xe8u);
    if (self == nullptr) {
        return nullptr;
    }
    callVoid(0x0309d500u, self, parent, guestPtr(0x1027af0cu));
    writeU8(self + 0xc8u, 0u);
    writeU32(self + 0x70u, 0x1027af20u);
    writeU32(self + 0x20u, 0x1027afd8u);
    initOffsetList(self, 0xccu);
    u8* const vec = memberSlotOrAlloc(self, 0xdcu, 0xcu);
    if (vec != nullptr) {
        u8* const innerVec = memberSlotOrAlloc(vec, 0u, 0xcu);
        if (innerVec != nullptr) {
            writeU32(innerVec + 0x04u, 0u);
            writeU32(innerVec + 0x00u, 0u);
            writeU32(innerVec + 0x08u, 0u);
        }
    }
    writeU32(self + 0xd8u, 0u);
    return self;
}

u32 tryStartPlayerActionOrNotify_02d5afdc(u8* actor) {
    u8* const slotA = actor + 0x132cu;
    u32 result = 1u;
    if (callS32(0x03177ba0u, slotA) == 0) {
        u8* const slotB = actor + 0x13b4u;
        if (callS32(0x03177ba0u, slotB) == 0) {
            u8* const ptrA = readPtr(slotA);
            u8* const ptrB = readPtr(slotB);
            if ((ptrA == nullptr || callS32(0x03485c18u, ptrA) == 0) &&
                (ptrB == nullptr || callS32(0x03485c18u, ptrB) == 0) &&
                callS32(0x02009608u, actor) != 0) {
                goto notify;
            }
        } else if (readPtr(actor + 0x388u) != nullptr) {
            callVoid(0x03177734u, readPtr(actor + 0x388u), slotB);
        }
    } else if (readPtr(actor + 0x388u) != nullptr) {
        callVoid(0x03177734u, readPtr(actor + 0x388u), slotA);
    }
    result = 0u;
notify:
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr != nullptr) {
        callVoid(0x02d49794u, playerMgr, actor);
    }
    return result;
}

u8* initActorSubHandle_02d7818c(u8* self, u8* owner) {
    self = allocIfNull(self, 0x24u);
    if (self == nullptr) {
        return nullptr;
    }
    u8* const base = memberSlotOrAlloc(self, 0u, 0x10u);
    if (base != nullptr) {
        writeU8(base + 0x08u, 0u);
        writeU32(base + 0x00u, guestAddrOf(owner) + 0x3d4u);
        writeU32(base + 0x0cu, 0x101e4e70u);
        writeU32(base + 0x04u, 0x0800001du);
    }
    writeU32(self + 0x0cu, 0x101e4f10u);
    u8* const timer = memberSlotOrAlloc(self, 0x10u, 0x14u);
    if (timer == nullptr) {
        return self;
    }
    u8* const list = memberSlotOrAlloc(timer, 0u, 0xcu);
    if (list != nullptr) {
        callVoid(0x0378dca0u, list);
    }
    writeU32(timer + 0x0cu, readGuestU32(0x101e5360u));
    u8* const tail = memberSlotOrAlloc(timer, 0x10u, 4u);
    if (tail != nullptr) {
        writeU32(tail, 0u);
    }
    return self;
}

u32 checkButtonInputMask_02e7f6f4(u8* self, u8* outMask, u32 buttonMask, u32 channelMask) {
    if ((readU32(self + 0x24u) & channelMask) != 0u) {
        const u8* mgrA = readPtr(self + 0x3cu);
        const u32 masked = buttonMask & readU32(self + 0x28u);
        if (((readU16(mgrA + 0x182u) >> 6) & 1u) != 0u && callS32(0x03605df8u, mgrA) != 0) {
            const u8* const padA = readPtr(mgrA + 0x38u);
            if (padA != nullptr && (masked & readU32(padA)) != 0u) {
                writeU32(outMask, readU32(outMask) | channelMask);
                return 1u;
            }
        }
        if (readU8(self + 0x210u) != 0u) {
            const u8* mgrB = readPtr(self + 0x3cu);
            if (((readU16(mgrB + 0x182u) >> 6) & 1u) != 0u && callS32(0x03605df8u, mgrB) != 0) {
                const u8* const padB = readPtr(mgrB + 0x38u);
                if (padB != nullptr && (masked & readU32(padB + 0x08u)) != 0u) {
                    writeU32(outMask, readU32(outMask) | channelMask);
                    return 1u;
                }
            }
        }
    }
    return 0u;
}

u32 canShowActorLockOn_02d72d38(u8* actor) {
    if (((readU32(actor + 0x840u) >> 4) & 1u) == 0u) {
        const u8* const lockInfo = callPtr(0x037966a8u, actor);
        if ((lockInfo == nullptr || ((readU16(lockInfo + 0xe6u) >> 4) & 1u) == 0u) &&
            callS32(0x02e26d08u, readGuestPtr(0x10467bd8u)) == 0 && readU8(actor + 0x901u) == 0u &&
            callS32(0x02d8a680u, actor) == 0 &&
            (((readU32(actor + 0x840u) >> 8) & 1u) == 0u || readU8(actor + 0x901u) != 0u)) {
            botw::GuestLocal<GuestSafeString> keyName;
            keyName->cstr = 0x101e5b14u;
            keyName->vtable = kSafeStringVtblAddr;
            if (callS32(0x037b83f0u, readPtr(actor + 0x390u), keyName.ptr()) != 0 ||
                callS32(0x02d8f970u, actor) == 0) {
                return 1u;
            }
        }
    }
    return 0u;
}

void updateMenuTabLabels_02fe3944(u8* self, u32 tabIdx) {
    botw::GuestLocal<std::array<u8, 8>> tmpBuf;
    u32 leftIdx = 3u;
    u32 rightIdx = 3u;
    if (tabIdx == 0u) {
        rightIdx = 1u;
        leftIdx = 2u;
        callVoid(0x03a38bf4u, tmpBuf.ptr()->data());
    } else if (tabIdx == 1u) {
        leftIdx = 0u;
        callVoid(0x03a38bf4u, tmpBuf.ptr()->data());
    } else {
        rightIdx = 0u;
        callVoid(0x03a38bf4u, tmpBuf.ptr()->data());
    }
    populatePaneFromTable(self, tabIdx, 0x10249408u, tmpBuf.ptr()->data());
    if (leftIdx == 3u || (callS32(0x030806a4u) != 0 && tabIdx == 0u) ||
        callS32(0x02a10068u, readGuestPtr(0x104636b0u)) != 0) {
        clearPaneText(self, 0x102493f8u);
    } else {
        populatePaneFromTable(self, leftIdx, 0x102493f8u, tmpBuf.ptr()->data());
    }
    if (rightIdx == 3u || callS32(0x02a10068u, readGuestPtr(0x104636b0u)) != 0) {
        clearPaneText(self, 0x10249414u);
        return;
    }
    populatePaneFromTable(self, rightIdx, 0x10249414u, tmpBuf.ptr()->data());
}

u8* initPorchSlotWidget_02ec2c38(u8* self) {
    self = allocIfNull(self, 0x138u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0x1021c02cu);
    writeU32(self + 0x04u, 0x1021c03cu);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    callVoid(0x02ec2b04u, self + 0x20u);
    writeU8(self + 0xa0u, 0u);
    writeU8(self + 0x98u, 0u);
    writeU8(self + 0xa1u, 0u);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0x90u, 0u);
    writeU8(self + 0x9au, 0u);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU8(self + 0x8cu, 0u);
    writeU32(self + 0x88u, 0xffffffffu);
    writeU8(self + 0x99u, 0u);
    writeU8(self + 0x9bu, 0u);
    writeU32(self + 0x94u, 3u);
    writeU32(self + 0xb0u, 0xffffffffu);
    writeU32(self + 0x9cu, readGuestU32(0x1021bfc0u));
    initFixedSafeString(self, 0xb4u, 0x4cu, 0x40u, 0x1021bf08u, 0x1021bf38u);
    u8* const timer = memberSlotOrAlloc(self, 0x100u, 0xcu);
    if (timer != nullptr) {
        callVoid(0x0378dca0u, timer);
    }
    callVoid(0x037d6948u, self + 0x10cu, self + 0x04u);
    return self;
}

u8* resizeExpHeapBlockFront_030aad88(u8* heap, u8* blockPtr, u32 newSize) {
    u8* lock = nullptr;
    if ((readU16(heap + 0x90u) & 1u) != 0u) {
        lock = heap + 0x54u;
        callVoid(0x030bb668u, lock);
    }
    u8* const block = callPtr(0x030aacb0u, heap, blockPtr);
    if (block != nullptr) {
        const u32 oldSize = readU32(block + 0x04u);
        if (newSize < oldSize) {
            writeU32(block + 0x04u, newSize);
            const u32 newAddr = readU32(block + 0x00u) + (oldSize - newSize);
            writeU32(block + 0x00u, newAddr);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(newAddr);
        }
        if (newSize <= oldSize) {
            const u32 curAddr = readU32(block + 0x00u);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(curAddr);
        }
        const u32 prevNodeAddr = readU32(block + 0x08u);
        const u32 newAddr = readU32(block + 0x00u) + (oldSize - newSize);
        bool ok = false;
        if (prevNodeAddr == guestAddrOf(heap) + 0x94u || prevNodeAddr - 8u == 0u) {
            ok = readU32(heap + 0x1cu) <= newAddr;
        } else {
            const u8* const prevBlock = guestPtr(prevNodeAddr - 8u);
            ok = (readU32(prevBlock + 0x00u) + readU32(prevBlock + 0x04u)) <= newAddr;
        }
        if (ok) {
            writeU32(block + 0x00u, newAddr);
            writeU32(block + 0x04u, newSize);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(newAddr);
        }
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return nullptr;
}

u8* resizeExpHeapBlockBack_030aaf34(u8* heap, u8* blockPtr, u32 newSize) {
    u8* lock = nullptr;
    if ((readU16(heap + 0x90u) & 1u) != 0u) {
        lock = heap + 0x54u;
        callVoid(0x030bb668u, lock);
    }
    u8* const block = callPtr(0x030aacb0u, heap, blockPtr);
    if (block != nullptr) {
        const u32 oldSize = readU32(block + 0x04u);
        if (newSize < oldSize) {
            writeU32(block + 0x04u, newSize);
            const u32 curAddr = readU32(block + 0x00u);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(curAddr);
        }
        if (newSize <= oldSize) {
            const u32 curAddr = readU32(block + 0x00u);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(curAddr);
        }
        const u32 nextNodeAddr = readU32(block + 0x0cu);
        const u32 curAddr = readU32(block + 0x00u);
        bool ok = false;
        if (nextNodeAddr == guestAddrOf(heap) + 0x94u || nextNodeAddr - 8u == 0u) {
            ok = curAddr + newSize <= (readU32(heap + 0x1cu) + readU32(heap + 0x20u));
        } else {
            const u8* const nextBlock = guestPtr(nextNodeAddr - 8u);
            ok = curAddr + newSize <= readU32(nextBlock + 0x00u);
        }
        if (ok) {
            writeU32(block + 0x04u, newSize);
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            return guestPtr(curAddr);
        }
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return nullptr;
}

u8* initCompassMarkerCtrl_02c42e60(u8* self) {
    self = allocIfNull(self, 0x240u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0x101c4bc8u);
    writeU32(self + 0x04u, 0x101c4bb0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x08u, 0x101c4c60u);
    writeU8(self + 0x18u, 0u);
    writeU32(self + 0x10u, 0u);
    initFixedSafeString(self, 0x1cu, 0x10cu, 0xffu, 0x101c4834u, 0x101c4864u);
    writeU32(self + 0x128u, 0u);
    writeU32(self + 0x12cu, 0u);
    u8* const timer = memberSlotOrAlloc(self, 0x130u, 0xcu);
    if (timer != nullptr) {
        callVoid(0x0378dca0u, timer);
    }
    writeU32(self + 0x13cu, 0u);
    botw::GuestLocal<GuestSafeString> defaultName;
    defaultName->cstr = 0x101c48c0u;
    defaultName->vtable = kSafeStringVtblAddr;
    callVoid(0x0362291cu, self + 0x140u, defaultName.ptr(), 2u);
    writeU32(self + 0x238u, 5u);
    return self;
}

u8* initGameOverScreenCtrl_02e6622c(u8* self) {
    self = allocIfNull(self, 0x210u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x20cu, 0x10216ad8u);
    u8* const outer = memberSlotOrAlloc(self, 0u, 0x30u);
    if (outer != nullptr) {
        writeU32(outer + 0x2cu, 0x10216788u);
        u8* const mid = memberSlotOrAlloc(outer, 0u, 0x2cu);
        if (mid != nullptr) {
            writeU32(mid + 0x00u, 0x102168d0u);
            u8* const cbWrap = memberSlotOrAlloc(mid, 0x04u, 0x14u);
            if (cbWrap != nullptr) {
                writeU32(cbWrap + 0x00u, 0x102167a8u);
                u8* const cb = memberSlotOrAlloc(cbWrap, 0x04u, 0x10u);
                if (cb != nullptr) {
                    writePtr(cb + 0x04u, self);
                    writeU32(cb + 0x0cu, 0u);
                    writeU32(cb + 0x00u, 0x10216880u);
                    writeU32(cb + 0x08u, 0u);
                }
            }
            callVoid(0x03625d84u, mid + 0x18u, mid + 0x04u, guestPtr(0x1052a3b0u));
        }
        writeU32(outer + 0x00u, 0x10216940u);
    }
    u8* const state = memberSlotOrAlloc(self, 0x30u, 0x60u);
    if (state != nullptr) {
        callVoid(0x037d3c28u, state);
        writeU32(state + 0x14u, 0x10216798u);
        callVoid(0x037d3d78u, state, 1u, state + 0x18u);
    }
    writeU32(self + 0x90u, 0x10216720u);
    callVoid(0x030616acu, self + 0x94u);
    writeU32(self + 0x208u, 0u);
    return self;
}

void updateHudTimerAnim_02b05e3c(u8* self) {
    u8* const ctrl = readPtr(self + 0x04u);
    const u16 flags = readU16(self + 0x00u);
    if (readU8(ctrl + 0x437u) == 0u && (flags & 0x780u) == 0u) {
        return;
    }
    if (callS32(0x02af8700u, ctrl) != 0) {
        if (callS32(0x02b05a1cu, self) != 0 && ((flags >> 8) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02b05a44u, self);
        }
        return;
    }
    if (callS32(0x02af8824u, readPtr(self + 0x04u)) != 0) {
        if (callS32(0x02b05ae8u, self) != 0 && ((flags >> 9) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02b05b10u, self);
        }
        return;
    }
    if (callS32(0x02b05b80u, self) != 0 && callS32(0x02b05bb0u, self) != 0) {
        if (((flags >> 10) & 1u) == 0u) {
            callVoid(0x02af8f60u, self);
            callVoid(0x02b05d90u, self);
            return;
        }
        if (callS32(0x02b05bf0u, self) != 0) {
            callVoid(0x02b05cd4u, self);
        }
        return;
    }
    callVoid(0x02af8f60u, self);
}

u8* initSaveIconArray_02e38674(u8* self) {
    self = allocIfNull(self, 0x24cu);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x248u, 0x10213f50u);
    u8* const head = memberSlotOrAlloc(self, 0u, 4u);
    if (head != nullptr) {
        writeU32(head, 0u);
    }
    callVoid(0x0420cbd8u, self + 0x04u, 0x20u, 0x10u, 0x02e38a20u);
    const u32 defaultX = readGuestU32(0x10549db0u);
    const u32 defaultY = readGuestU32(0x10549db4u);
    writeU32(self + 0x204u, defaultX);
    writeU32(self + 0x208u, defaultY);
    writeU32(self + 0x20cu, defaultX);
    writeU32(self + 0x210u, defaultY);
    u8* const slotA = memberSlotOrAlloc(self, 0x214u, 0x10u);
    if (slotA != nullptr) {
        writeU32(slotA + 0x04u, 1u);
        writeU32(slotA + 0x00u, 0x10213f20u);
    }
    u8* const slotB = memberSlotOrAlloc(self, 0x224u, 0xcu);
    if (slotB != nullptr) {
        writeU8(slotB + 0x00u, 0u);
        writeU8(slotB + 0x01u, 0u);
        writeU32(slotB + 0x04u, defaultX);
        writeU32(slotB + 0x08u, defaultY);
    }
    u8* const slotC = memberSlotOrAlloc(self, 0x230u, 0x10u);
    if (slotC != nullptr) {
        writeU32(slotC + 0x04u, 1u);
        writeU32(slotC + 0x00u, 0x10213f38u);
    }
    writeU32(self + 0x244u, 0u);
    writeU32(self + 0x240u, 0u);
    return self;
}

u8* initActionNameEntry_02c0324c(u8* self) {
    self = allocIfNull(self, 0x5cu);
    if (self == nullptr) {
        return nullptr;
    }
    initFixedSafeString(self, 0x00u, 0x4cu, 0x40u, 0x101bf468u, 0x101bf498u);
    writeU32(self + 0x4cu, 0xffffffffu);
    u8* const timer = memberSlotOrAlloc(self, 0x50u, 0xcu);
    if (timer != nullptr) {
        callVoid(0x0378dca0u, timer);
    }
    return self;
}

u32 stepScrollIndexWrap_02e80068(u8* self, u8* indexPtr, u32 callbackArg, u32 modeArg, s32 delta,
                                 s32 pageSpan, s32 totalCount) {
    const s32 nextIdx = readS32(indexPtr) + delta;
    writeS32(indexPtr, nextIdx);
    s32 minIdx = 0;
    s32 maxBound = pageSpan;
    if (callS32(0x02e7fcb4u, self, readPtr(self + 0x8cu), modeArg) != 0) {
        minIdx = totalCount - pageSpan;
        maxBound = totalCount;
    }
    const s32 reversed = callS32(0x02e7ff9cu, self);
    const bool hitPrev = (reversed == 0) ? (nextIdx < minIdx) : (nextIdx > maxBound - 1);
    const bool hitNext = (reversed == 0) ? (nextIdx > maxBound - 1) : (nextIdx < minIdx);
    u32 wrapped = 0u;
    if (hitPrev) {
        writeS32(indexPtr, (reversed == 0) ? (totalCount - 1) : 0);
        callVoid(0x02e7d404u, self, callbackArg);
        wrapped = 1u;
    }
    if (hitNext) {
        writeS32(indexPtr, (reversed != 0) ? (totalCount - 1) : 0);
        callVoid(0x02e7d32cu, self, callbackArg);
        wrapped = 1u;
    }
    return wrapped;
}

u32 canOpenQuickMenu_02e859fc(u8* self) {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr != nullptr && callS32(0x02d497c4u, playerMgr) != 0) {
        u8* const uiState = readGuestPtr(0x10463798u);
        if ((((readU32(uiState + 0x4cu) >> 4) & 1u) == 0u ||
             callS32(0x02a2d920u, uiState, 5u) == 0) &&
            ((readU32(readGuestPtr(0x10463798u) + 0x4cu) >> 5) & 1u) == 0u) {
            const f32 threshold = readGuestF32(0x1021828cu);
            if (threshold < readF32(self + 0x58u) || threshold < readF32(self + 0x54u) ||
                callS32(0x02e840bcu, self) == 0 || readU8(self + 0x64u) != 0u) {
                if (callS32(0x03089a58u) != 0) {
                    return readGuestU8(0x10469875u);
                }
                if (callS32(0x02e84c5cu, self) == 0 && readU8(self + 0x65u) == 0u) {
                    return 1u;
                }
            }
        }
    }
    return 0u;
}

u8* initActorGaugeBar_02c1285c(u8* self, u8* owner) {
    self = allocIfNull(self, 0x40u);
    if (self == nullptr) {
        return nullptr;
    }
    writePtr(self + 0x00u, owner);
    writeU32(self + 0x04u, 0x101c032cu);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, 0x101c039cu);
    initZeroPair(self, 0x10u);
    initZeroPair(self, 0x18u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, 0u);
    initZeroPair(self, 0x28u);
    initZeroPair(self, 0x30u);
    writeU32(self + 0x38u, 0u);
    u8* const flag = memberSlotOrAlloc(self, 0x3cu, 1u);
    if (flag != nullptr) {
        writeU8(flag, 0u);
    }
    return self;
}

u8* initInputHoldTimer_02e866dc(u8* self) {
    self = allocIfNull(self, 0x48u);
    if (self == nullptr) {
        return nullptr;
    }
    writeU32(self + 0x00u, 0xffffffffu);
    writeU32(self + 0x44u, 0x102184d8u);
    u8* const vecSlot = memberSlotOrAlloc(self, 0x04u, 0xcu);
    if (vecSlot != nullptr) {
        u8* const vec = memberSlotOrAlloc(vecSlot, 0u, 0xcu);
        if (vec != nullptr) {
            const f32 initVal = readGuestF32(0x102186e4u);
            writeF32(vec + 0x00u, initVal);
            writeF32(vec + 0x08u, initVal);
            writeF32(vec + 0x04u, initVal);
        }
    }
    u8* const timer = memberSlotOrAlloc(self, 0x10u, 0xcu);
    if (timer != nullptr) {
        callVoid(0x0378dca0u, timer);
    }
    callVoid(0x04211384u, self + 0x1cu, 0x28u);
    u8* const arr = memberSlotOrAlloc(self, 0x1cu, 0x28u);
    if (arr != nullptr) {
        if (guestAddrOf(arr) + 0x08u == 0u) {
            callPtr(0x0308e578u, 0xcu);
        }
        if (guestAddrOf(arr) + 0x14u == 0u) {
            callPtr(0x0308e578u, 0xcu);
        }
    }
    callVoid(0x02e86698u, self);
    return self;
}

BOTW_EXPORT(0x02ddcdc4, &uking::ui::initActorPageCtrl_02ddcdc4);
BOTW_EXPORT(0x02ead4f8, &uking::ui::initQuestSlotEntry_02ead4f8);
BOTW_EXPORT(0x02e6cd94, &uking::ui::initGamePadMessageCtx_02e6cd94);
BOTW_EXPORT(0x02f9935c, &uking::ui::initShopScreenCtrl_02f9935c);
BOTW_EXPORT(0x0305ce80, &uking::ui::initGuideTextEntry_0305ce80);
BOTW_EXPORT(0x02c14e70, &uking::ui::initActorIconModel_02c14e70);
BOTW_EXPORT(0x02e9d144, &uking::ui::initInventoryFilterEntry_02e9d144);
BOTW_EXPORT(0x02e499fc, &uking::ui::initFadeMessageEntry_02e499fc);
BOTW_EXPORT(0x02ec27a8, &uking::ui::initPorchItemKeyA_02ec27a8);
BOTW_EXPORT(0x02fb871c, &uking::ui::initPorchItemKeyB_02fb871c);
BOTW_EXPORT(0x0301ff00, &uking::ui::initPorchItemKeyC_0301ff00);
BOTW_EXPORT(0x0306ec04, &uking::ui::initPorchItemKeyD_0306ec04);
BOTW_EXPORT(0x030bcba0, &uking::ui::initHeapListGroup_030bcba0);
BOTW_EXPORT(0x02e3b4fc, &uking::ui::updateSavePreviewState_02e3b4fc);
BOTW_EXPORT(0x030ff130, &uking::ui::initShortNameEntry_030ff130);
BOTW_EXPORT(0x030bda38, &uking::ui::initHeapTrackerNode_030bda38);
BOTW_EXPORT(0x02d5afdc, &uking::ui::tryStartPlayerActionOrNotify_02d5afdc);
BOTW_EXPORT(0x02d7818c, &uking::ui::initActorSubHandle_02d7818c);
BOTW_EXPORT(0x02e7f6f4, &uking::ui::checkButtonInputMask_02e7f6f4);
BOTW_EXPORT(0x02d72d38, &uking::ui::canShowActorLockOn_02d72d38);
BOTW_EXPORT(0x02fe3944, &uking::ui::updateMenuTabLabels_02fe3944);
BOTW_EXPORT(0x02ec2c38, &uking::ui::initPorchSlotWidget_02ec2c38);
BOTW_EXPORT(0x030aad88, &uking::ui::resizeExpHeapBlockFront_030aad88);
BOTW_EXPORT(0x030aaf34, &uking::ui::resizeExpHeapBlockBack_030aaf34);
BOTW_EXPORT(0x02c42e60, &uking::ui::initCompassMarkerCtrl_02c42e60);
BOTW_EXPORT(0x02e6622c, &uking::ui::initGameOverScreenCtrl_02e6622c);
BOTW_EXPORT(0x02b05e3c, &uking::ui::updateHudTimerAnim_02b05e3c);
BOTW_EXPORT(0x02e38674, &uking::ui::initSaveIconArray_02e38674);
BOTW_EXPORT(0x02c0324c, &uking::ui::initActionNameEntry_02c0324c);
BOTW_EXPORT(0x02e80068, &uking::ui::stepScrollIndexWrap_02e80068);
BOTW_EXPORT(0x02e859fc, &uking::ui::canOpenQuickMenu_02e859fc);
BOTW_EXPORT(0x02c1285c, &uking::ui::initActorGaugeBar_02c1285c);
BOTW_EXPORT(0x02e866dc, &uking::ui::initInputHoldTimer_02e866dc);

} // namespace uking::ui
