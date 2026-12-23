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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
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
[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 amount = shift & 0x3fu;
    return amount >= 32u ? 0u : (val << amount);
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

template <u32 GuardAddr, u32 SlotAddr, u32 VtblAddr>
[[maybe_unused]] inline const u8* getRttiSlot() {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(GuardAddr) == 0u) {
        writeGuestU32(GuardAddr, 1u);
        writeGuestU32(SlotAddr, VtblAddr);
    }
    return guestPtr(SlotAddr);
#else
    static u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

template <u32 G0, u32 S0, u32 V0, u32 G1, u32 S1, u32 V1, u32 G2, u32 S2, u32 V2, u32 G3, u32 S3,
          u32 V3>
[[maybe_unused]] inline bool checkRtti4(const u8* typeInfo) {
    return typeInfo == getRttiSlot<G0, S0, V0>() || typeInfo == getRttiSlot<G1, S1, V1>() ||
           typeInfo == getRttiSlot<G2, S2, V2>() || typeInfo == getRttiSlot<G3, S3, V3>();
}

[[maybe_unused]] inline u32 querySlotWithKeyString(u8* self, u32 slot, u32 useFallback,
                                                   u32 keyStrAddr) {
    u8* holder = readPtr(self + 0x70u);
    if (holder == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 20u>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU32(handle + 0x00u, 0xffffffffu);
    writeU32(handle + 0x04u, 0u);
    writeU32(handle + 0x08u, 0u);
    writeU32(handle + 0x0cu, 0u);
    writeU32(handle + 0x10u, keyStrAddr);

    if (useFallback != 0u) {
        const u32 result = callU32(0x027f2514u, self, slot, handle);
        callVoid(0x03180688u, handle, 0u);
        return result;
    }

    u8* slotsBase = holder + 0x1c4u;
    u8* slotObj = slot < 4u ? readPtr(slotsBase + slot * 4u) : readPtr(slotsBase);
    u32 result = 0u;
    if (slotObj != nullptr) {
        u8* targetObj = slot < 4u ? readPtr(slotsBase + slot * 4u) : readPtr(slotsBase);
        result = callU32(0x03180344u, targetObj, handle);
    }
    callVoid(0x03180688u, handle, 0u);
    return result;
}

[[maybe_unused]] inline u32 queryActiveSubSlot(u8* self, u32 keyStrAddr) {
    u8* sub = readPtr(readPtr(self) + 0x38cu);
    if (sub == nullptr) {
        return 0u;
    }
    u8* listSlot = sub + 0x1c4u;
    u8* list = readPtr(listSlot);
    if (list == nullptr || readU32(list + 0x08u) == 0u || readS32(list) < 1) {
        return 0u;
    }
    u8* entry = callPtr(0x03178318u, list, 0u);
    if (readU32(entry + 0x94u) < 2u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 20u>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU32(handle + 0x00u, 0xffffffffu);
    writeU32(handle + 0x04u, 0u);
    writeU32(handle + 0x08u, 0u);
    writeU32(handle + 0x0cu, 0u);
    writeU32(handle + 0x10u, keyStrAddr);

    if (readPtr(listSlot) == nullptr) {
        callVoid(0x03180688u, handle, 0u);
        return 0u;
    }
    const u32 result = callU32(0x03180344u, readPtr(listSlot), handle);
    callVoid(0x03180688u, handle, 0u);
    return result;
}

[[maybe_unused]] inline void releaseCheckedSlot(u8* self, u32 slotOffset, u32 tagOffset) {
    u8* entry = readPtr(self + slotOffset);
    if (entry != nullptr && readU32(entry + 0x0cu) == readU32(self + tagOffset)) {
        u8* owner = readPtr(entry + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(0x100a4464u), readU32(readPtr(entry + 0x14u)));
        u8* current = readPtr(self + slotOffset);
        callVoid(0x03ba12a8u, owner, current, guestPtr(0x100a4464u),
                 readU32(readPtr(current + 0x14u)));
        callVoid(0x03b95524u, readPtr(self + slotOffset));
    }
}

} // namespace

namespace uking {

u32 checkNamedActorTarget_02ae9f38(u8* nameStr, u8* actor) {
    botw::GuestLocal<std::array<u8, 16u>> strBuf;
    u8* buf = strBuf.ptr()->data();

    bool matched = false;
    writeSafeString(buf + 0x00u, 0x101a8940u);
    if (callU32(0x03397df8u, nameStr, buf + 0x00u) != 0u) {
        matched = true;
    } else {
        writeSafeString(buf + 0x08u, 0x101a8950u);
        if (callU32(0x03397df8u, nameStr, buf + 0x08u) != 0u) {
            matched = true;
        }
    }
    if (!matched) {
        return 0u;
    }

    u32 result = 0u;
    if (callU32(0x02c17e98u, actor, 0x80000u) != 0u &&
        (callU32(0x02b70d04u, actor + 0xb0u, nameStr) != 0u ||
         callU32(0x02b70fc4u, actor + 0xb0u, nameStr) != 0u)) {
        result = 1u;
    }
    return result;
}

void releaseBothCheckedSlots_023d9e48(u8* self) {
    releaseCheckedSlot(self, 0x18u, 0x1cu);
    releaseCheckedSlot(self, 0x20u, 0x24u);
}

void destroyActorState_02af048c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x20u, 0x101a8a6cu);
    callVoid(0x0378da14u, self + 0x168u);
    writeU32(self + 0x158u, 0u);
    writeU32(self + 0x15cu, 0u);
    writeU32(self + 0x154u, 0xffffffffu);
    writeU32(self + 0x150u, 0xffffffffu);
    callVoid(0x0378da14u, self + 0x144u);
    callVoid(0x0378da14u, self + 0x134u);
    writeU32(self + 0x114u, 0u);
    writeU32(self + 0x118u, 0u);
    writeU32(self + 0x110u, 0xffffffffu);
    writeU32(self + 0x10cu, 0xffffffffu);
    callVoid(0x0378da14u, self + 0x100u);
    writeU32(self + 0xe0u, 0u);
    writeU32(self + 0xe4u, 0u);
    writeU32(self + 0xdcu, 0xffffffffu);
    writeU32(self + 0xd8u, 0xffffffffu);
    callVoid(0x0378da14u, self + 0xccu);
    writeU32(self + 0x20u, 0x101a9828u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void triggerTimedSlotEvent_0200f7e0(u8* self, u32 slot) {
    const u32 flags = readU32(self + 0x1804u);
    const u32 activeMask = ppcSlw(0x8000u, slot);
    if ((flags & activeMask) != 0u || (flags & ppcSlw(0x800u, slot)) != 0u) {
        return;
    }

    writeU32(self + 0x1804u, flags | activeMask);
    if (slot > 3u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8u>> nameBuf;
    writeSafeString(nameBuf.ptr()->data(), 0x100032acu);
    const f32 threshold = readGuestF32(0x1000310cu);
    callVoid(0x0370dcf8u, threshold, threshold, readPtr(self + 0x394u), nameBuf.ptr()->data(),
             slot + 1u, 0u, 1u);
}

void updateDualMotionHandles_0209f388(u8* self, u8* outHandles) {
    if ((readU32(self + 0xb7cu) & 0x80u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 104u>> workBuf;
    u8* base = workBuf.ptr()->data();
    u8* updatedFlag = base + 0x00u;
    u8* paramA = base + 0x04u;
    u8* paramB = base + 0x34u;

    *updatedFlag = 0u;
    callVoid(0x0209e318u, paramA, self);
    const f32 rate = readF32(self + 0x7d4u);
    const u32 handleA = callU32(0x02096accu, readPtr(self + 0x9dcu), updatedFlag, rate, paramA);
    writeU32(outHandles + 0x00u, handleA);

    u32 handleB = 0u;
    if ((readU32(self + 0xb7cu) & 0x20000u) == 0u &&
        readF32(self + 0xb34u) == readF32(self + 0xb38u)) {
        handleB = callU32(0x02096accu, readPtr(self + 0x9e0u), updatedFlag, readF32(self + 0x7d4u),
                          nullptr);
    } else {
        callVoid(0x0209eb7cu, paramB, self);
        handleB = callU32(0x02096accu, readPtr(self + 0x9e0u), updatedFlag, readF32(self + 0x7d4u),
                          paramB);
    }
    writeU32(outHandles + 0x04u, handleB);

    if (*updatedFlag != 0u) {
        writeU32(self + 0xb78u, readU32(self + 0xb78u) | 8u);
    }
}

bool checkDerivedRuntimeTypeInfo_020008e0(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10485cc8u, 0x10485cccu, 0x10000034u, 0x10485ce0u, 0x10485ce4u, 0x10000024u,
                      0x10485cd8u, 0x10485cdcu, 0x10000014u, 0x10485cd0u, 0x10485cd4u, 0x10000004u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02001c24(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486338u, 0x1048633cu, 0x10000628u, 0x10486328u, 0x1048632cu, 0x10000618u,
                      0x10485cd8u, 0x10485cdcu, 0x10000608u, 0x10485cd0u, 0x10485cd4u, 0x100005f8u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02004404(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486468u, 0x1048646cu, 0x100011e0u, 0x10485ce0u, 0x10485ce4u, 0x100011d0u,
                      0x10485cd8u, 0x10485cdcu, 0x100011c0u, 0x10485cd0u, 0x10485cd4u, 0x100011b0u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020076c8(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104864c8u, 0x104864ccu, 0x10001abcu, 0x10485ce0u, 0x10485ce4u, 0x10001aacu,
                      0x10485cd8u, 0x10485cdcu, 0x10001a9cu, 0x10485cd0u, 0x10485cd4u, 0x10001a8cu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0200af1c(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486330u, 0x10486334u, 0x100021f8u, 0x10485ce0u, 0x10485ce4u, 0x100021a8u,
                      0x10485cd8u, 0x10485cdcu, 0x10002198u, 0x10485cd0u, 0x10485cd4u, 0x10002178u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020244d8(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104868e4u, 0x104868e8u, 0x10004cc0u, 0x10485ce0u, 0x10485ce4u, 0x10004cb0u,
                      0x10485cd8u, 0x10485cdcu, 0x10004ca0u, 0x10485cd0u, 0x10485cd4u, 0x10004c90u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0202e978(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104868f4u, 0x104868f8u, 0x100053bcu, 0x10486a90u, 0x10486a94u, 0x1000538cu,
                      0x10485cd8u, 0x10485cdcu, 0x1000537cu, 0x10485cd0u, 0x10485cd4u, 0x1000528cu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0202f984(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486b18u, 0x10486b14u, 0x10005de8u, 0x10486b10u, 0x10486b0cu, 0x10005da0u,
                      0x10485cd8u, 0x10485cdcu, 0x10005d90u, 0x10485cd0u, 0x10485cd4u, 0x10005d80u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020368e0(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486b3cu, 0x10486b40u, 0x10006b8cu, 0x10485ce0u, 0x10485ce4u, 0x10006b7cu,
                      0x10485cd8u, 0x10485cdcu, 0x10006b6cu, 0x10485cd0u, 0x10485cd4u, 0x10006b5cu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020545f4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486c08u, 0x10486c04u, 0x100090e4u, 0x10485ce0u, 0x10485ce4u, 0x100090d4u,
                      0x10485cd8u, 0x10485cdcu, 0x1000909cu, 0x10485cd0u, 0x10485cd4u, 0x10009024u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0207724c(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486eecu, 0x10486ef0u, 0x1000d20cu, 0x10486ee4u, 0x10486ee8u, 0x1000d1fcu,
                      0x10485ed4u, 0x10486d3cu, 0x1000d1ecu, 0x10485ed0u, 0x10486d38u, 0x1000d1dcu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020aec7c(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10486d90u, 0x10486d94u, 0x10012f8cu, 0x10485ce0u, 0x10485ce4u, 0x10012f6cu,
                      0x10485cd8u, 0x10485cdcu, 0x10012f5cu, 0x10485cd0u, 0x10485cd4u, 0x10012dccu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020b0ba4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10487250u, 0x1048724cu, 0x10014448u, 0x1048688cu, 0x104868f0u, 0x10014438u,
                      0x10485cd8u, 0x10485cdcu, 0x10014400u, 0x10485cd0u, 0x10485cd4u, 0x100143f0u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020f4374(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x1048778cu, 0x10487790u, 0x1001ee4cu, 0x10487784u, 0x10487788u, 0x1001ee3cu,
                      0x10485ed4u, 0x10486d3cu, 0x1001ee2cu, 0x10485ed0u, 0x10486d38u, 0x1001ee1cu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020f49e4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104877a8u, 0x104877a4u, 0x1001f050u, 0x104877a0u, 0x1048779cu, 0x1001f040u,
                      0x10485ed4u, 0x10486d3cu, 0x1001f030u, 0x10485ed0u, 0x10486d38u, 0x1001f020u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_020f4f98(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104877b0u, 0x104877acu, 0x1001f1f4u, 0x104877a0u, 0x1048779cu, 0x1001f1e4u,
                      0x10485ed4u, 0x10486d3cu, 0x1001f1d4u, 0x10485ed0u, 0x10486d38u, 0x1001f1c4u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0215f8a4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10487ec0u, 0x10487ec4u, 0x100317d8u, 0x10487eb8u, 0x10487ebcu, 0x100317c8u,
                      0x10485ed4u, 0x10486d3cu, 0x100317b8u, 0x10485ed0u, 0x10486d38u, 0x100317a8u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02173e18(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488070u, 0x10488074u, 0x10035ad4u, 0x10487eb8u, 0x10487ebcu, 0x10035ac4u,
                      0x10485ed4u, 0x10486d3cu, 0x10035ab4u, 0x10485ed0u, 0x10486d38u, 0x10035aa4u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02175304(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488080u, 0x10488084u, 0x10035e50u, 0x10487eb8u, 0x10487ebcu, 0x10035e40u,
                      0x10485ed4u, 0x10486d3cu, 0x10035e30u, 0x10485ed0u, 0x10486d38u, 0x10035e20u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02177ed8(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488090u, 0x10488094u, 0x10036468u, 0x10487eb8u, 0x10487ebcu, 0x10036458u,
                      0x10485ed4u, 0x10486d3cu, 0x10036448u, 0x10485ed0u, 0x10486d38u, 0x10036438u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0217a128(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104880a0u, 0x104880a4u, 0x100367e0u, 0x10487eb8u, 0x10487ebcu, 0x100367d0u,
                      0x10485ed4u, 0x10486d3cu, 0x100367c0u, 0x10485ed0u, 0x10486d38u, 0x100367b0u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_0217e5b4(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104880c8u, 0x104880ccu, 0x100378d0u, 0x104880c0u, 0x104880c4u, 0x100378c0u,
                      0x10485ed4u, 0x10486d3cu, 0x100378b0u, 0x10485ed0u, 0x10486d38u, 0x100378a0u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02202c3c(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488a4cu, 0x10488a50u, 0x10051f7cu, 0x10487c80u, 0x10487c84u, 0x10051f6cu,
                      0x10485ed4u, 0x10486d3cu, 0x10051f5cu, 0x10485ed0u, 0x10486d38u, 0x10051f4cu>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02213624(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488c28u, 0x10488c2cu, 0x10055ee4u, 0x10487c80u, 0x10487c84u, 0x10055ed4u,
                      0x10485ed4u, 0x10486d3cu, 0x10055ec4u, 0x10485ed0u, 0x10486d38u, 0x10055eb4u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02225b94(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10488198u, 0x1048819cu, 0x1005ab50u, 0x10487c80u, 0x10487c84u, 0x1005ab40u,
                      0x10485ed4u, 0x10486d3cu, 0x1005ab30u, 0x10485ed0u, 0x10486d38u, 0x1005ab20u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_02226928(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x104888d4u, 0x104888d8u, 0x1005af58u, 0x104888ccu, 0x104888d0u, 0x1005af48u,
                      0x10485ed4u, 0x10486d3cu, 0x1005af28u, 0x10485ed0u, 0x10486d38u, 0x1005af18u>(
        typeInfo);
}

bool checkDerivedRuntimeTypeInfo_022fa1fc(const u8* self, const u8* typeInfo) {
    (void)self;
    return checkRtti4<0x10487160u, 0x1048715cu, 0x1007ccc8u, 0x10487130u, 0x10487158u, 0x1007ccb8u,
                      0x10485ed4u, 0x10486d3cu, 0x1007cca8u, 0x10485ed0u, 0x10486d38u, 0x1007cc98u>(
        typeInfo);
}

} // namespace uking

BOTW_EXPORT(0x02ae9f38, &uking::checkNamedActorTarget_02ae9f38);
BOTW_EXPORT(0x023d9e48, &uking::releaseBothCheckedSlots_023d9e48);
BOTW_EXPORT(0x02af048c, &uking::destroyActorState_02af048c);
BOTW_EXPORT(0x0200f7e0, &uking::triggerTimedSlotEvent_0200f7e0);
BOTW_EXPORT(0x0209f388, &uking::updateDualMotionHandles_0209f388);
BOTW_EXPORT(0x020008e0, &uking::checkDerivedRuntimeTypeInfo_020008e0);
BOTW_EXPORT(0x02001c24, &uking::checkDerivedRuntimeTypeInfo_02001c24);
BOTW_EXPORT(0x02004404, &uking::checkDerivedRuntimeTypeInfo_02004404);
BOTW_EXPORT(0x020076c8, &uking::checkDerivedRuntimeTypeInfo_020076c8);
BOTW_EXPORT(0x0200af1c, &uking::checkDerivedRuntimeTypeInfo_0200af1c);
BOTW_EXPORT(0x020244d8, &uking::checkDerivedRuntimeTypeInfo_020244d8);
BOTW_EXPORT(0x0202e978, &uking::checkDerivedRuntimeTypeInfo_0202e978);
BOTW_EXPORT(0x0202f984, &uking::checkDerivedRuntimeTypeInfo_0202f984);
BOTW_EXPORT(0x020368e0, &uking::checkDerivedRuntimeTypeInfo_020368e0);
BOTW_EXPORT(0x020545f4, &uking::checkDerivedRuntimeTypeInfo_020545f4);
BOTW_EXPORT(0x0207724c, &uking::checkDerivedRuntimeTypeInfo_0207724c);
BOTW_EXPORT(0x020aec7c, &uking::checkDerivedRuntimeTypeInfo_020aec7c);
BOTW_EXPORT(0x020b0ba4, &uking::checkDerivedRuntimeTypeInfo_020b0ba4);
BOTW_EXPORT(0x020f4374, &uking::checkDerivedRuntimeTypeInfo_020f4374);
BOTW_EXPORT(0x020f49e4, &uking::checkDerivedRuntimeTypeInfo_020f49e4);
BOTW_EXPORT(0x020f4f98, &uking::checkDerivedRuntimeTypeInfo_020f4f98);
BOTW_EXPORT(0x0215f8a4, &uking::checkDerivedRuntimeTypeInfo_0215f8a4);
BOTW_EXPORT(0x02173e18, &uking::checkDerivedRuntimeTypeInfo_02173e18);
BOTW_EXPORT(0x02175304, &uking::checkDerivedRuntimeTypeInfo_02175304);
BOTW_EXPORT(0x02177ed8, &uking::checkDerivedRuntimeTypeInfo_02177ed8);
BOTW_EXPORT(0x0217a128, &uking::checkDerivedRuntimeTypeInfo_0217a128);
BOTW_EXPORT(0x0217e5b4, &uking::checkDerivedRuntimeTypeInfo_0217e5b4);
BOTW_EXPORT(0x02202c3c, &uking::checkDerivedRuntimeTypeInfo_02202c3c);
BOTW_EXPORT(0x02213624, &uking::checkDerivedRuntimeTypeInfo_02213624);
BOTW_EXPORT(0x02225b94, &uking::checkDerivedRuntimeTypeInfo_02225b94);
BOTW_EXPORT(0x02226928, &uking::checkDerivedRuntimeTypeInfo_02226928);
BOTW_EXPORT(0x022fa1fc, &uking::checkDerivedRuntimeTypeInfo_022fa1fc);
