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
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kOSGetThreadSpecificAddr = 0x040050c0u;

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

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

template <u32 GuardAddr, u32 SlotAddr, u32 VtblAddr>
[[maybe_unused]] inline const u8* getGuardedTypeInfo() {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(GuardAddr) == 0u) {
        writeGuestU32(GuardAddr, 1u);
        writeGuestU32(SlotAddr, VtblAddr);
    }
    return guestPtr(SlotAddr);
#else
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

template <u32 Guard0, u32 Slot0, u32 Vtbl0, u32 Guard1, u32 Slot1, u32 Vtbl1, u32 Guard2, u32 Slot2,
          u32 Vtbl2, u32 Guard3, u32 Slot3, u32 Vtbl3>
[[maybe_unused]] inline bool checkDerivedTypeChain4(const u8* typeInfo) {
    if (typeInfo == getGuardedTypeInfo<Guard0, Slot0, Vtbl0>()) {
        return true;
    }
    if (typeInfo == getGuardedTypeInfo<Guard1, Slot1, Vtbl1>()) {
        return true;
    }
    if (typeInfo == getGuardedTypeInfo<Guard2, Slot2, Vtbl2>()) {
        return true;
    }
    return typeInfo == getGuardedTypeInfo<Guard3, Slot3, Vtbl3>();
}

[[maybe_unused]] inline void notifyCameraThreadFlag(u8* self) {
    if (callS32(0x031a3fbcu, readPtr(self + 0x4cu), self) != 0) {
        u8* mgr = readGuestPtr(0x1046d224u);
        if ((readU8(mgr + 0x64u) & 1u) != 0u) {
            callVoid(kOSGetThreadSpecificAddr, readGuestU32(readGuestU32(0x1046c920u) + 0x60u));
            u8* mgrAfter = readGuestPtr(0x1046d224u);
            if (self != mgrAfter) {
                writeU8(mgrAfter + 0x65u, 100u);
            }
        }
    }
}

[[maybe_unused]] inline void updateStateBitFlagPair(u8* self, u32 bitIdx, bool setSecondaryFlag) {
    u8* primary = readPtr(self + 0x540u);
    if (primary != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> idxA{};
        writeU32(idxA.ptr()->data(), bitIdx);
        const u32 mask = callU32(0x0332ec0cu, idxA.ptr()->data());
        botw::GuestLocal<std::array<u8, 4>> idxB{};
        writeU32(idxB.ptr()->data(), bitIdx);
        const u32 wordIdx = callU32(0x0332ebe4u, idxB.ptr()->data());
        if (wordIdx < 2u) {
            primary += wordIdx * 4u;
        }
        writeU32(primary, readU32(primary) | mask);
    }

    u8* secondary = readPtr(self + 0x544u);
    if (secondary != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> idxC{};
        writeU32(idxC.ptr()->data(), bitIdx);
        const u32 mask = callU32(0x0332ec0cu, idxC.ptr()->data());
        botw::GuestLocal<std::array<u8, 4>> idxD{};
        writeU32(idxD.ptr()->data(), bitIdx);
        const u32 wordIdx = callU32(0x0332ebe4u, idxD.ptr()->data());
        const u32 wordOff = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;
        u8* wordA = secondary + 0x0cu + wordOff;
        writeU32(wordA, readU32(wordA) | mask);
        u8* wordB = secondary + 0x14u + wordOff;
        writeU32(wordB, setSecondaryFlag ? (readU32(wordB) | mask) : (readU32(wordB) & ~mask));
    }
}

template <u32 VtblMain, u32 VtblSubA, u32 VtblSubB, u32 VtblSubC>
[[maybe_unused]] inline void destroyAnimNode(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x1cu, VtblMain);
    u8* sub = self + 0x58u;
    writeU32(sub + 0x18cu, VtblSubA);
    writeU32(sub + 0x238u, VtblSubB);
    writeU32(sub + 0x220u, VtblSubC);
    callVoid(0x037e58bcu, sub + 0x220u, 0u);
    writeU32(sub + 0x18cu, 0x1030beb8u);
    writeU32(self + 0x4cu, 0x1030c608u);
    writeU32(self + 0x1cu, 0x1027a664u);
    callVoid(0x030b6ff0u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

} // namespace

namespace ksys {

bool checkDerivedTypeA03281fdc(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x10487320u, 0x10487324u, 0x1029f7e8u, 0x10486e3cu, 0x10487328u,
                                  0x1029f7d8u, 0x10485cd8u, 0x10485cdcu, 0x1029f7c8u, 0x10485cd0u,
                                  0x10485cd4u, 0x1029f7b8u>(typeInfo);
}

bool checkDerivedTypeB03282954(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x10486e40u, 0x1048766cu, 0x1029fd58u, 0x10486e3cu, 0x10487328u,
                                  0x1029fd48u, 0x10485cd8u, 0x10485cdcu, 0x1029fd38u, 0x10485cd0u,
                                  0x10485cd4u, 0x1029fd28u>(typeInfo);
}

bool checkDerivedTypeC032887fc(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x10487e70u, 0x1049298cu, 0x102a1260u, 0x10486e3cu, 0x10487328u,
                                  0x102a1250u, 0x10485cd8u, 0x10485cdcu, 0x102a1240u, 0x10485cd0u,
                                  0x10485cd4u, 0x102a1230u>(typeInfo);
}

bool checkDerivedTypeD033226d4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x104870dcu, 0x1048b0e0u, 0x102af9b4u, 0x104870d8u, 0x1048b0dcu,
                                  0x102af9a4u, 0x10485cd8u, 0x10485cdcu, 0x102af994u, 0x10485cd0u,
                                  0x10485cd4u, 0x102af984u>(typeInfo);
}

bool checkDerivedTypeE03322c18(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x1048b0ecu, 0x1048b0f0u, 0x102afee4u, 0x104870d8u, 0x1048b0dcu,
                                  0x102afed4u, 0x10485cd8u, 0x10485cdcu, 0x102afec4u, 0x10485cd0u,
                                  0x10485cd4u, 0x102afeb4u>(typeInfo);
}

u8* constructCameraState0336ed00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102b6ed0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x038a0bf0u, self + 0x18u);

    writeU32(self + 0xa0u, 0u);
    writeU32(self + 0xa4u, readGuestU32(0x10549dd0u));
    writeU32(self + 0xa8u, readGuestU32(0x10549dd4u));
    writeU32(self + 0xacu, readGuestU32(0x10549dd8u));
    writeF32(self + 0xb0u, readGuestF32(0x102b69dcu));
    writeU8(self + 0xb4u, 0u);
    writeU8(self + 0xb5u, 0u);
    writeU8(self + 0xb6u, 0u);
    writeU8(self + 0xb7u, 0u);
    writeU8(self + 0xb8u, 0u);

    writeU32(self + 0xc4u, 0u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xc0u, 0u);
    writeU32(self + 0xccu, 0u);
    writeU32(self + 0xc8u, 0u);
    writeU32(self + 0xd0u, 0u);
    return self;
}

bool checkDerivedTypeF03391970(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x10491394u, 0x10491398u, 0x102b8b78u, 0x10485f00u, 0x10491374u,
                                  0x102b8b58u, 0x10485ef8u, 0x10491370u, 0x102b8b38u, 0x10485ef4u,
                                  0x10491324u, 0x102b8a58u>(typeInfo);
}

u8* createAllocatorObj0341d658(u8* unusedOwner, u8* heapArg, u32 align) {
    (void)unusedOwner;
    u8* heap = callPtr(0x037d36f8u, heapArg);
    u32 prevHeap = 1u;
    if (heap != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }

    botw::GuestLocal<std::array<u8, 8>> outBuf{};
    u8* obj = callPtr(0x0308e5f8u, 0x20u, heap, align, outBuf.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x037e591cu, obj);
        writeU32(obj + 0x00u, 0x102d0da8u);
        writeU32(obj + 0x18u, 0x102d0e18u);
    }

    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }
    return obj;
}

bool checkDerivedTypeG0353b500(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkDerivedTypeChain4<0x104947c4u, 0x104947c8u, 0x102db184u, 0x10485f00u, 0x10491374u,
                                  0x102db12cu, 0x10485ef8u, 0x10491370u, 0x102db0fcu, 0x10485ef4u,
                                  0x10491324u, 0x102db074u>(typeInfo);
}

u8* constructTaskNodeA0355817c(u8* self, const u8* cfg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x148u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, readU32(cfg + 0x00u));
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102e19ecu);

    botw::GuestLocal<std::array<u8, 4>> initParam{};
    writeU32(initParam.ptr()->data(), readU32(cfg + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, initParam.ptr()->data());
    writeU32(self + 0x00u, 0x102e1a64u);
    writeU32(self + 0x0cu, 0x102e1adcu);

    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x144u, 0u);
    writeF32(self + 0x13cu, readGuestF32(0x102e1b64u));
    writeU32(self + 0x00u, 0x102e1b90u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x0cu, 0x102e1c18u);
    callVoid(0x035580f0u, self, cfg);
    return self;
}

void pushEventEntry037bce98(u8* self, u16 valA, u16 valB, u16 valC) {
    if (readS32(self + 0x14u) <= readS32(self + 0x10u)) {
        u8* nullEntry = nullptr;
        writeU16(nullEntry + 0x04u, valC);
        writeU16(nullEntry + 0x02u, valB);
        writeU16(nullEntry + 0x00u, valA);
        return;
    }

    u8* entry = readPtr(self + 0x1cu);
    if (entry != nullptr) {
        writePtr(self + 0x1cu, readPtr(entry));
        writeU8(entry + 0x06u, 0u);
        writeU16(entry + 0x04u, 0u);
        writeU16(entry + 0x00u, 0xffffu);
        writeU16(entry + 0x02u, 0xffffu);
        writeU8(entry + 0x07u, 0u);
    }

    const s32 count = readS32(self + 0x10u);
    if (count < readS32(self + 0x14u)) {
        writePtr(readPtr(self + 0x18u) + static_cast<u32>(count) * 4u, entry);
        writeS32(self + 0x10u, count + 1);
    }
    writeU16(entry + 0x02u, valB);
    writeU16(entry + 0x00u, valA);
    writeU16(entry + 0x04u, valC);
}

void setCameraResetState03197fb8(u8* self, u32 enabled) {
    notifyCameraThreadFlag(self);

    const u8 curFlags = readU8(self + 0x86u);
    if (enabled == 0u) {
        writeU8(self + 0x86u, static_cast<u8>(curFlags & 0xfbu));
        return;
    }

    const f32 defaultVal = readGuestF32(0x1028c564u);
    writeU8(self + 0x86u, static_cast<u8>(curFlags | 4u));
    if (readF32(self + 0x17cu) != defaultVal) {
        writeF32(self + 0x17cu, defaultVal);
    }
    if (readF32(self + 0x184u) != defaultVal) {
        writeF32(self + 0x184u, defaultVal);
    }
    if (readF32(self + 0x180u) != defaultVal) {
        writeF32(self + 0x180u, defaultVal);
    }
}

void enqueueActorSlot03294820(u8* self, u32 valA, u32 valB, u32 valC) {
    const u8 hasValC = (valC != 0u) ? 1u : 0u;
    if (readS32(self + 0x44u) < readS32(self + 0x50u)) {
        u8* node = readPtr(self + 0x48u);
        if (node != nullptr) {
            writePtr(self + 0x48u, readPtr(node));
            writeU8(node + 0x0cu, 0u);
            writeU32(node + 0x10u, 0u);
            writeU32(node + 0x14u, 0u);
            callVoid(0x0308e7e8u, self + 0x3cu, node + 0x10u);
        } else {
            callVoid(0x0308e7e8u, self + 0x3cu, 0x10u);
        }
        writeS32(self + 0x44u, readS32(self + 0x44u) + 1);
        writeU32(node + 0x04u, valB);
        writeU32(node + 0x08u, valC);
        writeU32(node + 0x00u, valA);
        writeU8(node + 0x0cu, hasValC);
    } else {
        u8* nullNode = nullptr;
        writeU32(nullNode + 0x08u, valC);
        writeU32(nullNode + 0x04u, valB);
        writeU32(nullNode + 0x00u, valA);
        writeU8(nullNode + 0x0cu, hasValC);
    }
}

u8* constructTaskNodeB03510514(u8* self, const u8* cfg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x158u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, readU32(cfg + 0x00u));
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102d4658u);

    botw::GuestLocal<std::array<u8, 4>> initParam{};
    writeU32(initParam.ptr()->data(), readU32(cfg + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, initParam.ptr()->data());
    writeU32(self + 0x00u, 0x102d46d0u);
    writeU32(self + 0x0cu, 0x102d4748u);

    writeU16(self + 0x13cu, 0u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x00u, 0x102d4804u);
    writeU32(self + 0x0cu, 0x102d488cu);
    callVoid(0x03bb5748u, readGuestF32(0x102d47d0u), self + 0x140u);
    callVoid(0x035104b4u, self, cfg);
    return self;
}

void updateCameraFlagPair0319ee24(u8* self, u8* target) {
    notifyCameraThreadFlag(self);

    if (callS32(0x03198f64u, self, target, 0u) != 0) {
        return;
    }

    u8* sub = readPtr(target + 0x6cu);
    if (sub == nullptr || ((readU32(sub + 0x08u) >> 6u) & 1u) == 0u) {
        return;
    }

    callVoid(0x03194b3cu, self + 0x54u);
    u8* state = readPtr(self + 0x5cu);
    writeU32(state + 0x08u, readU32(state + 0x08u) | 0x200u);
    if (target != readPtr(self + 0x1acu)) {
        callVoid(0x03194b3cu, self + 0x54u);
        u8* state2 = readPtr(self + 0x5cu);
        writeU32(state2 + 0x08u, readU32(state2 + 0x08u) | 0x8000u);
    }
}

void applyCameraLookTarget0319ef18(u8* self, u8* target, s32 mode) {
    notifyCameraThreadFlag(self);

    if (callS32(0x03198f64u, self, target, 0u) != 0) {
        return;
    }

    const u32 targetParam = readU32(target + 0x74u);
    callVoid(0x03194b3cu, self + 0x54u);
    callVoid(0x031a25a8u, readPtr(self + 0x5cu) + 0x58u, target + 0x0cu);
    writeU32(readPtr(self + 0x5cu) + 0x64u, targetParam);
    if (mode > 1) {
        callVoid(0x03194b3cu, self + 0x54u);
        u8* state = readPtr(self + 0x5cu);
        writeU32(state + 0x08u, readU32(state + 0x08u) | 0x200000u);
    }
}

void setStateFlagBit34_03282734(u8* self) { updateStateBitFlagPair(self, 0x22u, true); }

void updateStateFlagBit3_032885d8(u8* self) { updateStateBitFlagPair(self, 3u, false); }

void updateSlotRenderFlags03401e20(u8* self, u32 mode, u8* holder, const u8* indexPtr) {
    if (mode == 0u) {
        callVoid(0x033ff8ccu, self, holder, indexPtr);
        return;
    }
    if (mode != 1u) {
        return;
    }

    const u32 idx = *indexPtr;
    u8* table = readPtr(holder + 0x2d18u);
    const u32 count = readU32(table + 0x04u);
    u8* entryA = readPtr(table + 0x08u) + (idx < count ? idx * 0x3444u : 0u);
    u32 flags = readU32(entryA + 0x04u);
    if (callS32(0x03401ddcu, self, idx) != 0) {
        flags |= 0x1000u;
    }
    flags |= 0x800u;
    if ((readU32(self + 0x160u) & 1u) != 0u) {
        flags |= 0x80000u;
    }
    flags = (flags | 0x180u) & 0xfffdffffu;

    u8* entryB = readPtr(table + 0x08u) + (idx < readU32(table + 0x04u) ? idx * 0x3444u : 0u);
    writeU32(entryB + 0x04u, flags);
}

u32 activateTimelineTrack034bf5b8(u8* self, u32 stateWord, u8* argObj, f32 paramVal) {
    if (((readU32(self + 0x14u) >> 20u) & 1u) != 1u && ((readU32(self + 0x10u) >> 8u) & 1u) != 0u) {
        return 0u;
    }

    writeU32(self + 0x18u, stateWord);
    writeF32(self + 0x1cu, paramVal);

    if (readS32(self + 0x24u) > 0) {
        callVoid(0x034be7dcu, self, argObj);
    }
    if (readPtr(self + 0x58u) != nullptr) {
        callVoid(0x034bf334u, self, argObj);
        u8* res = callPtr(0x0380f990u, readPtr(self + 0x58u));
        writePtr(self + 0x88u, res);
        writeU8(readPtr(res + 0x18u) + 0x21u, 0u);
    }
    if (readPtr(self + 0x74u) != nullptr) {
        callVoid(0x034bf370u, self, argObj);
    }
    if (readPtr(self + 0x80u) != nullptr) {
        callVoid(0x034bf418u, self, argObj);
    }
    return 1u;
}

u8* constructSyncHandle034d7d84(u8* self, u32 argA, u8* argB, u32 argC) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, argA);
    writePtr(self + 0x0cu, argB);
    writeU32(self + 0x00u, 0x102cd910u);
    writeU32(self + 0x04u, 0x102cd990u);
    writeU32(self + 0x10u, callU32(0x0332ec50u, argB));
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x2cu, argC);
    writeU32(self + 0x24u, 0u);
    callVoid(0x030bb49cu, self + 0x30u);
    writeU8(self + 0x6cu, 0u);
    writeU8(self + 0x6eu, 0u);
    writeU8(self + 0x6du, 0u);
    return self;
}

void initModelResource0362a904(u8* self, u32 argVal) {
    if (readPtr(self + 0x04u) == nullptr) {
        return;
    }

    if (callS32(0x03485c18u, readPtr(self + 0x04u)) == 0 ||
        callS32(0x03486c1cu, readPtr(self + 0x04u)) != 0) {
        callVoid(0x03485e4cu, readPtr(self + 0x04u));
    }

    if (readPtr(self + 0x00u) == nullptr) {
        botw::GuestLocal<std::array<u8, 12>> req{};
        writeU32(req.ptr()->data() + 0x00u, readU32(self + 0x08u));
        writeU32(req.ptr()->data() + 0x04u, argVal);
        writeU32(req.ptr()->data() + 0x08u, readU32(self + 0x04u));

        u8* mgr = readGuestPtr(0x1047be88u);
        u8* target =
            (readU32(mgr + 0x45cu) > 8u) ? readPtr(readPtr(mgr + 0x464u) + 0x20u) : nullptr;
        writePtr(self + 0x00u, callPtr(0x0362f8a8u, target, req.ptr()->data()));
    }

    u8* ctx = readPtr(self + 0x0cu);
    if (ctx == nullptr) {
        ctx = readPtr(readGuestPtr(0x1046dd70u) + 0x1cu);
    }
    if (ctx != nullptr) {
        const u64 res = callU64(0x031abb78u, ctx, guestPtr(0x102fd5dcu));
        writeU64(self + 0x48u, res);
    }

    callVoid(0x0362a86cu, self);
}

u32 initResourceContext037a824c(u8* self, u8* argObj) {
    if (callS32(0x03743a58u, readPtr(self + 0x39cu), 0xcu) == 0) {
        u8* sub = readPtr(readPtr(self + 0x39cu) + 0x80u);
        if (sub != nullptr && readPtr(self + 0x3a0u) != nullptr) {
            u8* mem = callPtr(0x0308e5a0u, 0x64u, argObj, 4u);
            u8* created = (mem != nullptr) ? callPtr(0x032a0e7cu, mem) : nullptr;
            writePtr(self + 0x448u, created);
            if (created == nullptr) {
                return 0u;
            }
            callVoid(0x032a13fcu, created, readPtr(self + 0x3a0u), sub + 0x240u, self, argObj);
            if (readGuestPtr(0x1047be88u) != nullptr && readPtr(self + 0x444u) != nullptr) {
                callVoid(0x032a18e8u, readPtr(self + 0x448u), readPtr(self + 0x444u) + 0x08u);
            }
        }
    }
    return 1u;
}

u8* constructArchiveWatcher037d39d0(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x128u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0309d500u, self, argObj, guestPtr(0x1031d0fcu));
    writeU8(self + 0xc8u, 0u);
    writeU32(self + 0x70u, 0x1031d110u);
    writeU32(self + 0x20u, 0x1031d1c8u);
    callVoid(0x0394a438u, self + 0xccu);

    u8* delegate = self + 0x118u;
    writePtr(delegate + 0x04u, self);
    writeU32(delegate + 0x00u, 0x1031d0ccu);
    writeU16(delegate + 0x08u, 0u);
    writeU16(delegate + 0x0au, 0xffffu);
    writeU32(delegate + 0x0cu, 0x037d3bd4u);
    writeU32(delegate + 0x00u, 0x1031d0e4u);
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x03281fdc, &ksys::checkDerivedTypeA03281fdc);
BOTW_EXPORT(0x03282954, &ksys::checkDerivedTypeB03282954);
BOTW_EXPORT(0x032887fc, &ksys::checkDerivedTypeC032887fc);
BOTW_EXPORT(0x033226d4, &ksys::checkDerivedTypeD033226d4);
BOTW_EXPORT(0x03322c18, &ksys::checkDerivedTypeE03322c18);
BOTW_EXPORT(0x0336ed00, &ksys::constructCameraState0336ed00);
BOTW_EXPORT(0x03391970, &ksys::checkDerivedTypeF03391970);
BOTW_EXPORT(0x0341d658, &ksys::createAllocatorObj0341d658);
BOTW_EXPORT(0x0353b500, &ksys::checkDerivedTypeG0353b500);
BOTW_EXPORT(0x0355817c, &ksys::constructTaskNodeA0355817c);
BOTW_EXPORT(0x037bce98, &ksys::pushEventEntry037bce98);
BOTW_EXPORT(0x03197fb8, &ksys::setCameraResetState03197fb8);
BOTW_EXPORT(0x03294820, &ksys::enqueueActorSlot03294820);
BOTW_EXPORT(0x03510514, &ksys::constructTaskNodeB03510514);
BOTW_EXPORT(0x0319ee24, &ksys::updateCameraFlagPair0319ee24);
BOTW_EXPORT(0x0319ef18, &ksys::applyCameraLookTarget0319ef18);
BOTW_EXPORT(0x03282734, &ksys::setStateFlagBit34_03282734);
BOTW_EXPORT(0x032885d8, &ksys::updateStateFlagBit3_032885d8);
BOTW_EXPORT(0x03401e20, &ksys::updateSlotRenderFlags03401e20);
BOTW_EXPORT(0x034bf5b8, &ksys::activateTimelineTrack034bf5b8);
BOTW_EXPORT(0x034d7d84, &ksys::constructSyncHandle034d7d84);
BOTW_EXPORT(0x0362a904, &ksys::initModelResource0362a904);
BOTW_EXPORT(0x037a824c, &ksys::initResourceContext037a824c);
BOTW_EXPORT(0x037d39d0, &ksys::constructArchiveWatcher037d39d0);
