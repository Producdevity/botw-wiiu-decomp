#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsBlockSetAddr = 0x04004fd8u;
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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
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

[[maybe_unused]] inline void initGuestFixedSafeString(u32 objAddr, u32 cap, u32 finalVtbl,
                                                      u32 atexitAddr, u8 nullCh, bool readNull) {
    writeGuestU32(objAddr + 0x00u, objAddr + 0x0cu);
    writeGuestU32(objAddr + 0x04u, kBufferedSafeStringVtblAddr);
    writeGuestU32(objAddr + 0x08u, cap);
    callVoid(0x030b0fbcu, guestPtr(objAddr));
    const u8 ch = readNull ? readGuestU8(kNullCharAddr) : nullCh;
    writeGuestU8(readGuestU32(objAddr + 0x00u), ch);
    writeGuestU32(objAddr + 0x04u, finalVtbl);
    callVoid(0x0420ce6cu, guestPtr(atexitAddr));
}

[[maybe_unused]] inline u8* getScreenMgrEntry(u32 index) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* arr = readPtr(mgr + 0x18u);
    if (index < readU32(mgr + 0x14u)) {
        arr += index * 4u;
    }
    return readPtr(arr);
}

[[maybe_unused]] inline bool checkRtti14(u8* obj, u32 flagAddr, u32 slotAddr, u32 nameAddr) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(slotAddr, nameAddr);
        writeGuestU32(flagAddr, 1u);
    }
    return obj != nullptr && vcallAt<s32>(obj, 0x0cu, 0x14u, guestPtr(slotAddr)) != 0;
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, u32 flagAddr, u32 slotAddr, u32 nameAddr) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(flagAddr, 1u);
        writeGuestU32(slotAddr, nameAddr);
    }
    return actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(slotAddr)) != 0;
}

} // namespace

namespace uking::ui {

void initStaticTextSafeStrings_02dab988() {
    static constexpr std::array<std::pair<u32, u32>, 9> kStaticSafeStrings = {{
        {0x10525d5cu, 0x101e90d8u},
        {0x10525d64u, 0x101e9118u},
        {0x10525d6cu, 0x101e9144u},
        {0x10525d74u, 0x101e90f4u},
        {0x10525d7cu, 0x101e9104u},
        {0x10525d84u, 0x101e9178u},
        {0x10525d8cu, 0x101e9194u},
        {0x10525d94u, 0x101e90c0u},
        {0x10525d9cu, 0x101e91d4u},
    }};
    for (const auto& entry : kStaticSafeStrings) {
        writeGuestU32(entry.first, entry.second);
        writeGuestU32(entry.first + 0x04u, kSafeStringVtblAddr);
    }

    initGuestFixedSafeString(0x10525e04u, 0x80u, 0x101e8fa0u, 0x10463f7cu, 0u, true);
    const u8 nullCh = readGuestU8(kNullCharAddr);
    initGuestFixedSafeString(0x10525e90u, 0x80u, 0x101e8fa0u, 0x10463f88u, nullCh, false);
    initGuestFixedSafeString(0x10525f1cu, 0x80u, 0x101e8fa0u, 0x10463f94u, nullCh, false);
    initGuestFixedSafeString(0x10525fa8u, 0x80u, 0x101e8fa0u, 0x10463fa0u, nullCh, false);
    initGuestFixedSafeString(0x10526034u, 0x80u, 0x101e8fa0u, 0x10463facu, nullCh, false);
    initGuestFixedSafeString(0x105260c0u, 0x80u, 0x101e8fa0u, 0x10463fb8u, nullCh, false);
    initGuestFixedSafeString(0x1052614cu, 0x800u, 0x101e8fd8u, 0x10463fc4u, nullCh, false);
    initGuestFixedSafeString(0x10526958u, 0x800u, 0x101e8fd8u, 0x10463fd0u, nullCh, false);
    initGuestFixedSafeString(0x10527164u, 0x800u, 0x101e8fd8u, 0x10463fdcu, nullCh, false);

    static constexpr std::array<std::pair<u32, u32>, 12> kTableLinks = {{
        {0x10525da4u, 0x10525e04u},
        {0x10525dacu, 0x10525e90u},
        {0x10525db4u, 0x10525f1cu},
        {0x10525dbcu, 0x1052614cu},
        {0x10525dc4u, 0x10526958u},
        {0x10525dccu, 0x10527164u},
        {0x10525dd4u, 0x10525fa8u},
        {0x10525ddcu, 0x10526034u},
        {0x10525de4u, 0x105260c0u},
        {0x10525decu, 0x1052614cu},
        {0x10525df4u, 0x10526958u},
        {0x10525dfcu, 0x10527164u},
    }};
    for (const auto& link : kTableLinks) {
        writeGuestU32(link.first, readGuestU32(link.second));
        writeGuestU32(link.first + 0x04u, kSafeStringVtblAddr);
    }
}

void updateControllerHintVisibility_02e91534(u8* self) {
    if (readGuestU8(0x1046991cu) == 0u) {
        if (readGuestU8(0x1046991du) != 0u) {
            if (readS32(self + 0x10u) == 0x11) {
                vcallAt<void>(self, 0x3cu, 0xccu, 0u);
                return;
            }
            if (((readU32(self + 0x2cu) >> 4) & 1u) != 0u) {
                botw::GuestLocal<botw::be<u32>> key{};
                *key.ptr() = readU32(self + 0x10u);
                const u32 vis = callU32(0x02e914f4u, readGuestPtr(0x104698f8u), key.ptr());
                vcallAt<void>(self, 0x3cu, 0xccu, vis);
            }
        }
        return;
    }

    const s32 mode = readS32(self + 0x10u);
    if (mode != 2 && mode != 3 && mode != 4 && mode != 10 && mode != 0x13 && mode != 0x10 &&
        mode != 0x0f && mode != 0x11 && mode != 0x16 && mode != 0x15) {
        vcallAt<void>(self, 0x3cu, 0xccu, 0u);
    }
}

void enterPlayerPlayASAdapt_02cba36c(u8* self, u8* param) {
    const s32 a = vcallAt<s32>(readPtr(self), 0xe8u, 0x5e4u);
    const s32 b = vcallAt<s32>(readPtr(self), 0xe8u, 0x5d4u);

    u8* player = readPtr(self);
    const u32 oldFlags = readU32(player + 0x8e4u);
    s32 c = 0;
    if (readU32(player + 0x0fcu) != 0u ||
        (readPtr(player + 0x4fcu) != nullptr &&
         ((readU32(readPtr(player + 0x4fcu)) >> 17) & 1u) != 0u)) {
        c = vcallAt<s32>(player, 0xe8u, 0x63cu);
        player = readPtr(self);
    }

    callVoid(kCafeOsBlockSetAddr, player + 0x8dcu, 0u, 0x10u);

    writeU32(readPtr(self) + 0x8d8u, 0u);
    writeU32(readPtr(self) + 0x8dcu, readU32(readPtr(self) + 0x8dcu) | 1u);
    writeU32(readPtr(self) + 0x8e0u, readU32(readPtr(self) + 0x8e0u) | 4u);
    writeU32(readPtr(self) + 0x8e0u, readU32(readPtr(self) + 0x8e0u) | 0x200u);
    writeU32(readPtr(self) + 0x8e4u, readU32(readPtr(self) + 0x8e4u) | 0x40u);
    if (a != 0) {
        writeU32(readPtr(self) + 0x8dcu, readU32(readPtr(self) + 0x8dcu) | 0x400u);
    }
    if (b != 0) {
        writeU32(readPtr(self) + 0x8dcu, readU32(readPtr(self) + 0x8dcu) | 0x80u);
    }
    if (((oldFlags >> 1) & 1u) != 0u) {
        writeU32(readPtr(self) + 0x8e4u, readU32(readPtr(self) + 0x8e4u) | 2u);
    }
    if (c != 0) {
        writeU32(readPtr(self) + 0x8dcu, readU32(readPtr(self) + 0x8dcu) | 4u);
    }

    const f32 defVal = readGuestF32(0x101d5754u);
    u8* const p2 = readPtr(self);
    writeF32(p2 + 0x1ae4u, defVal);
    writeF32(p2 + 0x1ae8u, defVal);
    writeU8(readPtr(self) + 0x12a9u, 0u);
    writeF32(readPtr(self) + 0x12b8u, defVal);

    u8* const p3 = readPtr(self);
    callVoid(0x03713060u, readPtr(p3 + 0x394u), 0x0cu, 0u, readF32(p3 + 0x19e4u));
    callVoid(0x02357db4u, self, param);
}

void updateUiButtonState_02e74798(u8* self) {
    const u32 oldFlags = readU32(self + 0x14u) | 4u;
    writeU32(self + 0x14u, oldFlags);
    const s32 a = callS32(0x02e73e54u, self);
    const s32 limit = readS32(readPtr(readPtr(self + 0x08u) + 0x04u) + 0x230u);

    s32 active = 0;
    if (a < limit) {
        writeU32(self + 0x14u, oldFlags | 3u);
        active = callS32(0x02e745f4u, self);
    } else {
        writeU32(self + 0x14u, (oldFlags & ~2u) | 1u);
        active = callS32(0x02e745f4u, self);
    }

    u8 lowBit = 0u;
    if (active != 0) {
        vcallAt<void>(self, 0x2cu, 0x6cu);
        lowBit = static_cast<u8>(callU32(0x02e745f4u, self));
    }

    u8* const target = readPtr(readPtr(self + 0x00u) + 0x0cu);
    writeU8(target + 0x44u, static_cast<u8>((readU8(target + 0x44u) & 0xfeu) | lowBit));

    u8* pane = readPtr(self + 0x04u);
    if (pane != nullptr) {
        if (readU8(readPtr(readPtr(self + 0x08u) + 0x04u) + 0x25cu) == 0u) {
            const u32 argA = callU32(0x02e7462cu, self);
            vcallAt<void>(pane, 0x10u, 0x12cu, argA);
            pane = readPtr(self + 0x04u);
        }
        const u32 argB = callU32(0x02e746c0u, self);
        vcallAt<void>(pane, 0x10u, 0x64u, argB);

        u8* const pane2 = readPtr(self + 0x04u);
        const s32 cond1 = callS32(0x02e74718u, self);
        const u16 flags1 = readU16(pane2 + 0x1eu);
        if (cond1 == 0) {
            writeU16(pane2 + 0x1eu, static_cast<u16>(flags1 & ~4u));
        } else {
            writeU16(pane2 + 0x1eu, static_cast<u16>(flags1 | 4u));
        }

        u8* const pane3 = readPtr(self + 0x04u);
        const s32 cond2 = callS32(0x02e74758u, self);
        const u16 flags2 = readU16(pane3 + 0x1eu);
        if (cond2 != 0) {
            writeU16(pane3 + 0x1eu, static_cast<u16>(flags2 | 1u));
        } else {
            writeU16(pane3 + 0x1eu, static_cast<u16>(flags2 & ~1u));
        }
    }
}

void handleActorLinkControlEvent_02b8dc70(u8* self, u32 unused2, u32 unused3, u32 unused4,
                                          u32 unused5, u8* outState) {
    (void)unused2;
    (void)unused3;
    (void)unused4;
    (void)unused5;

    u8* const target = readPtr(self + 0x08u);
    if (target == nullptr) {
        return;
    }

    if ((readU8(self + 0x14u) & 1u) != 0u) {
        if (vcallAt<s32>(target, 0x1cu, 0x4cu, 0u) != 0) {
            return;
        }
        if (vcallAt<s32>(target, 0x1cu, 0x4cu, 7u) != 0) {
            return;
        }
        if (vcallAt<s32>(target, 0x1cu, 0x4cu, 0x0bu) != 0) {
            return;
        }
    }

    const u32 state = readU32(outState);
    s32 ok = 0;
    if (state < 0x14u) {
        if (state == 0x0fu) {
            ok = callS32(0x02b8dbd8u, self, target, 1u);
        } else if (state == 0x11u) {
            ok = callS32(0x02b8dbd8u, self, target, 2u);
        } else {
            return;
        }
    } else if (state < 0x15u) {
        if (((readU8(self + 0x14u) >> 5) & 1u) != 0u) {
            return;
        }
        writeU32(outState, 2u);
        return;
    } else if (state == 0x15u) {
        ok = callS32(0x02b8dbd8u, self, target, 3u);
    } else if (state == 0x16u) {
        ok = callS32(0x02b8dbd8u, self, target, 4u);
    } else {
        return;
    }

    if (ok != 0) {
        writeU32(outState, 2u);
    }
}

void updateGameOverScreenPrompt_02f9b864(u8* self) {
    callVoid(0x02c3e684u, 1u);

    botw::GuestLocal<std::array<u8, 0x18>> stack{};
    u8* const base = stack.ptr()->data();
    u8* const strA = base + 0x00u;
    u8* const strB = base + 0x08u;
    u8* const msgBuf = base + 0x10u;

    if (readPtr(self + 0x1b70u) != nullptr &&
        callS32(0x02d497c4u, readGuestPtr(0x10463f38u)) != 0) {
        const u16 kind = static_cast<u16>(callU32(0x02b72c30u));
        u8* const anim = readPtr(self + 0x1b70u);
        f32 frame = readGuestF32(0x1023a85cu);
        if ((kind > 1u && kind < 4u) || kind == 8u) {
            frame = readGuestF32(0x1023a854u);
        } else if (kind > 5u && kind < 8u) {
            frame = readGuestF32(0x1023a858u);
        }
        vcallAt<void>(anim, 0x14u, 0xbcu, frame);
    }

    callVoid(0x03a403fcu, self, 0x78u);
    callVoid(0x03a38bf4u, msgBuf);

    writeU32(strB + 0x00u, 0x1023a868u);
    writeU32(strB + 0x04u, kSafeStringVtblAddr);
    writeU32(strA + 0x00u, 0x1023a860u);
    writeU32(strA + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03082c70u, strB, strA, msgBuf);

    writeU32(strA + 0x00u, 0x1023a880u);
    writeU32(strA + 0x04u, kSafeStringVtblAddr);
    callVoid(0x03082d88u, readPtr(self + 0x18u), strA, msgBuf);
}

u32 isMat34WithinTolerance_02b25648(const u8* matA, const u8* matB, f64 tol) {
    const f64 negTol = -tol;
    for (u32 i = 0u; i < 12u; ++i) {
        const f32 diff = readF32(matA + i * 4u) - readF32(matB + i * 4u);
        if (negTol > static_cast<f64>(diff)) {
            return 0u;
        }
        if (static_cast<f64>(diff) > tol) {
            return 0u;
        }
    }
    return 1u;
}

u8 isAnyPauseOrShopScreenBusy_02dbf388() {
    u32 busy = 0u;
    if (readGuestPtr(0x1047e650u) != nullptr) {
        u8* const scrA = getScreenMgrEntry(0x4eu);
        if (checkRtti14(scrA, 0x10486f70u, 0x10486f74u, 0x101eaaf4u) && scrA != nullptr) {
            busy = (callU32(0x03a3e4dcu, scrA) ^ 1u) & 0xffu;
        }

        u8* const scrB = getScreenMgrEntry(0x45u);
        if (checkRtti14(scrB, 0x10486f94u, 0x10488388u, 0x101eaaf4u) && scrB != nullptr) {
            busy |= (callU32(0x03a3e4dcu, scrB) ^ 1u) & 0xffu;
        }
    }
    return static_cast<u8>(busy);
}

void attachOrTeleportEquipPreviewActor_02d74054(u8* self, u32 slotIdx, const u8* actorNameCStr,
                                                u32 enableFlag) {
    u8* const mgr = readGuestPtr(0x10467c3cu);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x08>> keyBuf{};
    u8* const keyStr = keyBuf.ptr()->data();
    writePtr(keyStr + 0x00u, actorNameCStr);
    writeU32(keyStr + 0x04u, kSafeStringVtblAddr);

    u8* actor = callPtr(0x02e39a44u, mgr, keyStr);
    if (!checkActorRtti(actor, 0x10486328u, 0x1048632cu, 0x101e4e40u)) {
        actor = nullptr;
    }
    if (actor != nullptr) {
        callVoid(0x0328f01cu, self + 0x1d94u, slotIdx, actor, enableFlag);
        writeU32(actor + 0x204u, readU32(self + 0x204u));
        writeU32(actor + 0x214u, readU32(self + 0x214u));
        writeU32(actor + 0x224u, readU32(self + 0x224u));
        vcallAt<void>(actor, 0xe8u, 0x2acu, actor + 0x1f8u, 1u, 1u);
        callVoid(0x037b4ddcu, actor);
    }
}

u8* resolveParentPlayerEquipmentActor_02d41688(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr && !checkActorRtti(actor, 0x10485cd8u, 0x10485cdcu, 0x101e28d4u)) {
        actor = nullptr;
    }
    if (checkActorRtti(actor, 0x10486320u, 0x10486324u, 0x101e2954u) && actor != nullptr) {
        u8* const child = callPtr(0x0378de50u, actor + 0xa44u, 0u, 0u);
        if (checkActorRtti(child, 0x10485cd8u, 0x10485cdcu, 0x101e28d4u)) {
            return child;
        }
    }
    return nullptr;
}

void updateCookBookSelection_02fa6f24(u8* self) {
    if (callS32(0x03a3e880u, self) == 0) {
        return;
    }
    if (((readU8(self + 0x181u) >> 1) & 1u) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x08>> keyBuf{};
    u8* const keyStr = keyBuf.ptr()->data();

    u32 sel = callU32(0x02fa6d80u);
    if (sel == 0u || callS32(0x03075964u, readU32(self + 0x74u)) != 0) {
        writeU32(self + 0x1b68u, sel);
        writeU32(keyStr + 0x00u, 0x1023e27cu);
        writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
        callVoid(0x03089e5cu, readPtr(self + 0x18u), keyStr, sel, 0u, 0u);
        vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
        return;
    }

    if (callS32(0x03089aa8u) == 0 && callS32(0x03078680u) != 0 && sel != readU32(self + 0x1b68u)) {
        writeU32(self + 0x1b68u, sel);
        u8* const anim = readPtr(self + 0x1b6cu);
        if (anim != nullptr) {
            vcallAt<void>(anim, 0x14u, 0xacu, readGuestF32(0x1023e278u));
            sel = readU32(self + 0x1b68u);
        }
        writeU32(keyStr + 0x00u, 0x1023e27cu);
        writeU32(keyStr + 0x04u, kSafeStringVtblAddr);
        callVoid(0x03089e5cu, readPtr(self + 0x18u), keyStr, sel, 0u, 0u);
    }
}

void closeShopOrSubScreenSet_02e8e18c(u8* self, s32 closeFlag) {
    (void)self;

    u8* const scrA = getScreenMgrEntry(0x2cu);
    if (checkRtti14(scrA, 0x104917d8u, 0x104917dcu, 0x10218d18u) && scrA != nullptr) {
        callVoid(0x02f4cce4u, scrA, closeFlag);
    }

    u8* const scrB = getScreenMgrEntry(0x1eu);
    if (checkRtti14(scrB, 0x104917e0u, 0x104917e4u, 0x10218d18u) && scrB != nullptr) {
        if (closeFlag != 0) {
            callVoid(0x03a3fd18u, scrB);
        }
        callVoid(0x0300d36cu, scrB);
    }
}

void bindAndApplyPausePreviewTexture_02f711d0(u8* self, u8* texOwner, const u8* paneName,
                                              s32 enable) {
    if (texOwner == nullptr) {
        return;
    }
    u8* const previewObj = readPtr(self + 0x1b7cu);
    if (previewObj == nullptr) {
        return;
    }
    u8* const texSrc = readPtr(texOwner + 0x0cu);
    if (texSrc == nullptr) {
        return;
    }
    u8* const previewLayout = readPtr(previewObj + 0x0cu);
    if (previewLayout == nullptr) {
        return;
    }

    u8* const curTex = readPtr(previewLayout + 0x0cu);
    if (enable != 0 && readGuestS32(0x1046a560u) != 2) {
        u8* const anim = readPtr(self + 0x1b80u);
        if (anim != nullptr) {
            vcallAt<void>(anim, 0x14u, 0xd4u);
        }
        if (texSrc != curTex) {
            if (curTex != nullptr) {
                callVoid(0x03c49ea8u, curTex, previewLayout);
            }
            callVoid(0x03c49e20u, texSrc, previewLayout);
        }

        botw::GuestLocal<std::array<u8, 0x0c>> strBuf{};
        callVoid(0x03a38bf4u, strBuf.ptr()->data());
        if (callS32(0x030833c0u, paneName, strBuf.ptr()->data()) == 0) {
            callVoid(0x03082d88u, readPtr(self + 0x1b7cu), guestPtr(0x105343f8u),
                     strBuf.ptr()->data());
            return;
        }
        callVoid(0x03082e18u, readPtr(self + 0x1b7cu), guestPtr(0x105343f8u),
                 guestPtr(0x10549fecu));
        return;
    }

    vcallAt<void>(readPtr(self + 0x1b80u), 0x14u, 0xccu);
    if (texSrc == curTex && curTex != nullptr) {
        callVoid(0x03c49ea8u, curTex, previewLayout);
    }
}

void updateControllerModeIconState_02e97bb4(u8* self) {
    u8 active = 0u;
    u8* const player = callPtr(0x02d49824u, readGuestPtr(0x10463f38u));
    if (player != nullptr) {
        u8* const linkObj = vcallAt<u8*>(player, 0xe8u, 0x414u);
        if (linkObj != nullptr && (readU16(linkObj + 0x18u) & 3u) == 3u) {
            if (callS32(0x0378da88u, linkObj + 0x08u) != 0) {
                u8* const mgr = readGuestPtr(0x1046d780u);
                if (mgr != nullptr && callS32(0x033153acu, mgr, linkObj + 0x08u) != 0) {
                    active = 1u;
                }
            }
        }
    }

    if (active == readU8(self + 0x40u)) {
        if (active == 0u) {
            const u32 hasPad = (callS32(0x02e190c4u, 0u) != -1) ? 1u : 0u;
            const u32 bit4 = (readU32(self + 0x2cu) >> 4) & 1u;
            if (hasPad != bit4) {
                vcallAt<void>(self, 0x3cu, 0xccu, hasPad);
            }
        }
        writeU8(self + 0x40u, active);
        return;
    }

    u32 arg = 0u;
    if (active == 0u && callS32(0x02e190c4u, 0u) != -1) {
        arg = 1u;
    }
    vcallAt<void>(self, 0x3cu, 0xccu, arg);
    writeU8(self + 0x40u, active);
}

u32 resolveMountedHorseActorHandle_02d37c90(u8* self, u8* outHandle) {
    if (outHandle == nullptr) {
        return 0u;
    }
    u8* const comp = vcallAt<u8*>(self, 0xe8u, 0x844u);
    if (comp == nullptr) {
        return 0u;
    }
    u8* const sub = readPtr(comp + 0x68u);
    if (sub == nullptr) {
        return 0u;
    }

    u8* const link = sub + 0x124u;
    if (readS32(sub + 0x128u) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readU32(link + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readU32(link + 0x00u), readU32(link + 0x04u),
                            readU8(link + 0x08u));
        if (actor != nullptr) {
            if (!checkActorRtti(actor, 0x10485cd8u, 0x10485cdcu, 0x101e28d4u)) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, outHandle, actor);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }
    return callU32(0x0378da88u, link);
}

void setActorBitFlagInSaveMgr_02b6ba30(u8* actor, u32 bitIdx) {
    u8* const saveMgr = readGuestPtr(0x1046d5b0u);
    if (saveMgr == nullptr || actor == nullptr) {
        return;
    }
    u8* const info = readPtr(actor + 0x4fcu);
    if (info == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0xa0>> stack{};
    u8* const base = stack.ptr()->data();
    u8* const flagVal = base + 0x00u;
    u8* const strBuf = base + 0x04u;

    u8* const prefixObj = readPtr(saveMgr + 0x7c4u);
    u8* prefixStr = guestPtr(0x10549fecu);
    if (prefixObj != nullptr) {
        prefixStr = vcallAt<u8*>(prefixObj, 0x00u, 0x0cu);
    }

    const u32 actorKey = readU32(info + 0x34u);
    vcallAt<void>(prefixStr, 0x04u, 0x1cu);
    callVoid(0x02b7c6dcu, strBuf, guestPtr(0x101b03b8u), readPtr(prefixStr + 0x00u), actorKey);
    writeU32(flagVal, 0u);

    if (callS32(0x0320fadcu, readPtr(readPtr(saveMgr + 0x710u)), flagVal, strBuf,
                readU8(saveMgr + 0x714u), 0u) != 0) {
        const u32 shift = bitIdx & 0x3fu;
        const u32 bitMask = (shift < 32u) ? ((1u << shift) & 0xffu) : 0u;
        const u32 newVal = (readU32(flagVal + 0x00u) & 0xffu) | bitMask;
        callVoid(0x0320400cu, saveMgr, newVal, strBuf);
    }
}

} // namespace uking::ui

BOTW_EXPORT(0x02dab988, &uking::ui::initStaticTextSafeStrings_02dab988);
BOTW_EXPORT(0x02e91534, &uking::ui::updateControllerHintVisibility_02e91534);
BOTW_EXPORT(0x02cba36c, &uking::ui::enterPlayerPlayASAdapt_02cba36c);
BOTW_EXPORT(0x02e74798, &uking::ui::updateUiButtonState_02e74798);
BOTW_EXPORT(0x02b8dc70, &uking::ui::handleActorLinkControlEvent_02b8dc70);
BOTW_EXPORT(0x02f9b864, &uking::ui::updateGameOverScreenPrompt_02f9b864);
BOTW_EXPORT(0x02b25648, &uking::ui::isMat34WithinTolerance_02b25648);
BOTW_EXPORT(0x02dbf388, &uking::ui::isAnyPauseOrShopScreenBusy_02dbf388);
BOTW_EXPORT(0x02d74054, &uking::ui::attachOrTeleportEquipPreviewActor_02d74054);
BOTW_EXPORT(0x02d41688, &uking::ui::resolveParentPlayerEquipmentActor_02d41688);
BOTW_EXPORT(0x02fa6f24, &uking::ui::updateCookBookSelection_02fa6f24);
BOTW_EXPORT(0x02e8e18c, &uking::ui::closeShopOrSubScreenSet_02e8e18c);
BOTW_EXPORT(0x02f711d0, &uking::ui::bindAndApplyPausePreviewTexture_02f711d0);
BOTW_EXPORT(0x02e97bb4, &uking::ui::updateControllerModeIconState_02e97bb4);
BOTW_EXPORT(0x02d37c90, &uking::ui::resolveMountedHorseActorHandle_02d37c90);
BOTW_EXPORT(0x02b6ba30, &uking::ui::setActorBitFlagInSaveMgr_02b6ba30);
