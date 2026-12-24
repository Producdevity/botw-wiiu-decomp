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

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
#else
    (void)ptr;
    return 0;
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

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val != nullptr ? botw::host_to_guest(val) : 0u;
#else
    (void)ptr;
    (void)val;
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

template <typename... Args> [[maybe_unused]] inline void tailCallVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(target, std::forward<Args>(args)...);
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

[[maybe_unused]] inline void initSafeString(u8* str, u32 cstrAddr) {
    writeU32(str + 0x00u, cstrAddr);
    writeU32(str + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void ensureRttiInit(u32 flagAddr, u32 slotAddr, u32 strAddr) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(flagAddr, 1u);
        writeGuestU32(slotAddr, strAddr);
    }
}

[[maybe_unused]] inline void ensureActorLinkRtti(u32 strAddr) {
    ensureRttiInit(0x10485cd8u, 0x10485cdcu, strAddr);
}

[[maybe_unused]] inline u8* getSystemWindowAt(u8* mgr, u32 idx) {
    u8* entries = readPtr(mgr + 0x18u);
    if (idx < readU32(mgr + 0x14u)) {
        entries += idx * 4u;
    }
    return readPtr(entries);
}

[[maybe_unused]] inline u8* getTypedSystemWindow(u32 index, u32 flagAddr, u32 slotAddr,
                                                 u32 strAddr) {
    u8* const win = getSystemWindowAt(readGuestPtr(0x1047e650u), index);
    ensureRttiInit(flagAddr, slotAddr, strAddr);
    if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(slotAddr)) == 0) {
        return nullptr;
    }
    return win;
}

[[maybe_unused]] inline u8* resolveQueryActorLink(u8* query, u32 rttiStrAddr) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return nullptr;
    }
    ensureActorLinkRtti(rttiStrAddr);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return nullptr;
    }
    return actor;
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 u32ToF32ViaBias(u32 val, f64 bias) {
    const u64 bits = 0x4330000000000000ull | static_cast<u64>(val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

} // namespace

namespace uking::ui {

void openWindow4EAndNotify_02c25afc(s32 notifyFlag, u32 argVal) {
    if (readGuestPtr(0x1047e650u) == nullptr) {
        return;
    }
    u8* const win = getTypedSystemWindow(0x4eu, 0x10486f70u, 0x10486f74u, 0x101c1584u);
    if (win != nullptr) {
        callVoid(0x035f3d7cu, win, argVal);
        callVoid(0x035f4004u, win, 1u);
        vcallAt<void>(win, 0x0cu, 0x2cu, 1u);
        if (notifyFlag != 0) {
            callVoid(0x0307cbf4u);
        }
        callVoid(0x03616fbcu, 1u);
    }
}

u32 enqueueTimerEntry_02e9c474(u8* self, u8* entry) {
    if (entry != nullptr && readS32(self + 0x4c0u) < readS32(self + 0x4ccu)) {
        u8* node = readPtr(self + 0x4c4u);
        if (node == nullptr) {
            callVoid(0x0308e7e8u, self + 0x4b8u, 4u);
            writeS32(self + 0x4c0u, readS32(self + 0x4c0u) + 1);
        } else {
            writePtr(self + 0x4c4u, readPtr(node));
            writeU32(node + 0x08u, 0u);
            writeU32(node + 0x04u, 0u);
            callVoid(0x0308e7e8u, self + 0x4b8u, node + 0x04u);
            writeS32(self + 0x4c0u, readS32(self + 0x4c0u) + 1);
        }
        if (node != nullptr) {
            writePtr(node, entry);
            callVoid(0x02e9c2ccu, self);
            return 1u;
        }
    }
    return 0u;
}

void updateTimerRegistration_02e9cc4c(u8* self) {
    vcallAt<void>(self, 0x3cu, 0xdcu);
    const u32 flags = readU32(self + 0x2cu);
    if (((flags >> 5) & 1u) == 0u) {
        return;
    }

    u8* const mgr = readGuestPtr(0x104698f8u);
    if (((flags >> 4) & 1u) != 0u) {
        callVoid(0x03060c94u, self + 0x40u, readGuestF32(0x10219604u));
        u8* const existing = callPtr(0x02e9c28cu, mgr, self);
        if (existing != nullptr) {
            callVoid(0x02e9c3f4u, readGuestPtr(0x104698f8u), existing);
        }
        enqueueTimerEntry_02e9c474(readGuestPtr(0x104698f8u), self);
    } else {
        u8* const existing = callPtr(0x02e9c28cu, mgr, self);
        if (existing != nullptr) {
            callVoid(0x02e9c3f4u, readGuestPtr(0x104698f8u), existing);
        }
        callVoid(0x03060c94u, self + 0x58u, readGuestF32(0x1021952cu));
    }
}

void activateSubPageAndSync_02ff4304(u8* self) {
    u8* page = readPtr(self + 0x1dd4u);
    if (page == nullptr) {
        botw::GuestLocal<botw::be<u32>> msg;
        *msg.ptr() = 0x07800002u;
        callVoid(0x0300a114u, self, msg.ptr(), 0u);
        callVoid(0x02fee910u, self, 1u);
        callVoid(0x0308a1d4u);
        u8* const win = getTypedSystemWindow(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
        if (win != nullptr) {
            callVoid(0x02fe4508u, win);
        }
        page = readPtr(self + 0x1dd4u);
    }
    callVoid(0x02ff409cu, self, page, readU32(self + 0x1dd8u));
    callVoid(0x02fedc6cu, self);
}

s32 getAdjustedValueByMode_02b29c2c(u8* self) {
    const u32 mode = callU32(0x02b29ba0u, self);
    const u8* const valPtr = vcallAt<u8*>(self, 0xe8u, 0x2bcu);
    if (mode == 0u) {
        return (valPtr != nullptr ? readS32(valPtr) : 1) - 5;
    }
    if (mode == 1u) {
        return (valPtr != nullptr ? readS32(valPtr) : 1) - 2;
    }
    if (mode == 2u) {
        return (valPtr != nullptr ? readS32(valPtr) : 1) - 1;
    }
    return valPtr != nullptr ? readS32(valPtr) : 1;
}

void closeScreenIfInterrupted_02f94934(u8* self) {
    bool isActive = false;
    if (callS32(0x03089a80u) != 0 && callS32(0x03a3e8e8u, self) != 0) {
        isActive = true;
    }

    u8* const sys = readGuestPtr(0x10463798u);
    bool flagCond = true;
    if (((readU32(sys + 0x50u) >> 5) & 1u) == 0u || ((readU32(sys + 0x4cu) >> 4) & 1u) == 0u ||
        callS32(0x02a2d920u, sys, 5) == 0) {
        bool altCond = false;
        if (((readU32(sys + 0x50u) >> 7) & 1u) != 0u && ((readU32(sys + 0x4cu) >> 5) & 1u) != 0u) {
            altCond = true;
        }
        if (!altCond) {
            flagCond = false;
        }
    }

    if (isActive || flagCond) {
        vcallAt<void>(self, 0x0cu, 0x34u, static_cast<u32>(-4));
        callVoid(0x0308a348u, readU32(readPtr(self + 0x18u) + 0x0cu));
    }
}

void formatAndDispatchEntry_03083970(u8* entry, u32 arg) {
    botw::GuestLocal<std::array<u8, 8>> keyStrA;
    botw::GuestLocal<std::array<u8, 8>> keyStrB;
    botw::GuestLocal<std::array<u8, 268>> fixedStr;

    u8* const strA = keyStrA.ptr()->data();
    u8* const strB = keyStrB.ptr()->data();
    u8* const fmtBuf = fixedStr.ptr()->data();

    initSafeString(strA, 0x1025dddcu);
    initSafeString(strB, 0x1025ddc0u);
    writePtr(fmtBuf + 0x00u, fmtBuf + 0x0cu);
    writeU32(fmtBuf + 0x04u, 0x10263950u);
    writeU32(fmtBuf + 0x08u, 0x100u);

    callVoid(0x030b0fbcu, fmtBuf);
    writeU8(readPtr(fmtBuf), readGuestU8(0x10263a00u));
    writeU32(fmtBuf + 0x04u, 0x1025d7d0u);

    vcallAt<void>(strA, 0x04u, 0x1cu);
    const u32 leftArg = readU32(strA);
    vcallAt<void>(entry, 0x04u, 0x1cu);
    callVoid(0x030b0e10u, fmtBuf, guestPtr(0x1025ddb8u), leftArg, readU32(entry));
    callVoid(0x03082c70u, strB, fmtBuf, arg);
}

u32 isQueryActorFlag17Set_02d3e344(u8* query) {
    u8* const actor = resolveQueryActorLink(query, 0x101e28d4u);
    ensureRttiInit(0x10486320u, 0x10486324u, 0x101e2954u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486324u)) == 0) {
        return 0u;
    }
    return (readU32(actor + 0x8dcu) >> 17) & 1u;
}

void updateTimedWidget_02b3d124(u8* self) {
    u8* const sysMgr = readGuestPtr(0x1046bdd8u);
    const s32 mode = readS32(sysMgr + 0x40800u);
    if (mode != 1 && mode != 2 && mode != 3 && mode != 4 &&
        (readU32(sysMgr + 0x40814u) & 0x18u) == 0u && readS32(sysMgr + 0x40808u) != 1 &&
        callS32(0x031cad5cu, readGuestPtr(0x1046d3acu)) != 0) {
        botw::GuestLocal<std::array<u8, 12>> vecA;
        if (vcallAt<s32>(self, 0x20u, 0x14u, vecA.ptr()->data()) != 0) {
            callVoid(0x02b3cd68u, self, vecA.ptr()->data());
            callVoid(0x037924b4u, self);
            if (readF32(self + 0x00u) <= readGuestF32(0x101addecu)) {
                botw::GuestLocal<std::array<u8, 16>> vecB;
                vcallAt<void>(self, 0x20u, 0x0cu, vecB.ptr()->data());
                callVoid(0x02b3cf18u, self, vecB.ptr()->data());
                callVoid(0x02b3cc08u, self);
            }
        }
    }
}

u32 readQueryActorSubValue_030e5080(u8* query, u8* outVal) {
    u8* const actor = resolveQueryActorLink(query, 0x1027d3b0u);
    if (actor != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        initSafeString(keyStr.ptr()->data(), 0x1027d5b0u);
        callVoid(0x030e3a98u, query, 1u, keyStr.ptr()->data());
        u8* const target = readPtr(actor + 0xf4u);
        if (target != nullptr) {
            writeU32(outVal, callU32(0x03487148u, target));
            return 1u;
        }
    }
    return 0u;
}

void toggleGlobalFlagAndNotifyWin2F_02ff3448(u8* self) {
    u8* const globalObj = readGuestPtr(0x10467bfcu);
    if (globalObj != nullptr) {
        writeU8(globalObj + 0x148u, readU8(globalObj + 0x148u) ^ 1u);
    }

    u8* const win = getTypedSystemWindow(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
    if (win != nullptr) {
        if (readU8(self + 0x1b88u) != 0u) {
            callVoid(0x02fe3f64u, win, 1u);
            callVoid(0x02fedd94u, self);
            return;
        }
        callVoid(0x02fe3ea4u, win, readU32(self + 0x1db8u), 1u);
    }
    callVoid(0x02fedd94u, self);
}

u32 checkQueryActorMatchingSlot_030e76b4(u8* query) {
    u8* const actor = resolveQueryActorLink(query, 0x1027d3b0u);
    if (actor != nullptr) {
        u8* const sub = callPtr(0x037966a8u, actor);
        if (sub != nullptr && readPtr(actor + 0x3a0u) != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> keyStr;
            initSafeString(keyStr.ptr()->data(), 0x1027d698u);
            const s32 idx = callS32(0x034c39fcu, readPtr(actor + 0x3a0u), keyStr.ptr()->data());
            if (idx >= 0 && readS32(sub + 0x1e0u) == idx) {
                return 1u;
            }
        }
    }
    return 0u;
}

u32 syncDebugDisplayValues_02c29744() {
    u8* const mgr = readGuestPtr(0x10467c80u);
    if (mgr != nullptr && readGuestU8(0x10463ecau) == 0u) {
        const s32 mode = readS32(mgr + 0x28u);
        if (mode != 10 && mode != 11 && mode != 12 && mode != 13) {
            callVoid(0x02e1a4e0u, callU32(0x02c5130cu), 0u);
            u8* const valObj = callPtr(0x02c51300u);
            callVoid(0x02e1a500u, 0u, readF32(valObj + 0x04u));

            botw::GuestLocal<std::array<u8, 8>> safeStr;
            u8* const strA = callPtr(0x02c4fe8cu);
            vcallAt<void>(strA, 0x04u, 0x1cu);
            initSafeString(safeStr.ptr()->data(), readU32(strA));
            callVoid(0x02e1a540u, safeStr.ptr()->data(), 0u);

            u8* const strB = callPtr(0x02c4fe90u);
            vcallAt<void>(strB, 0x04u, 0x1cu);
            initSafeString(safeStr.ptr()->data(), readU32(strB));
            callVoid(0x02e1a520u, safeStr.ptr()->data(), 0u);
        }
    }
    return 0u;
}

void updateCtrlStateByMode_02fc3638(u8* self) {
    u8* const ctrl = readPtr(self + 0x21fcu);
    if (ctrl == nullptr) {
        return;
    }

    bool active = false;
    if (callS32(0x03089fb4u) != 0 && callS32(0x03089b3cu) == 0) {
        active = true;
    }

    if (active) {
        u8* const sys = readGuestPtr(0x1047be88u);
        if (sys != nullptr) {
            u8* sub = nullptr;
            if (readPtr(sys + 0x45cu) != nullptr) {
                sub = readPtr(readPtr(sys + 0x464u));
            }
            if (readU8(sub + 0x12eu) == 0u) {
                active = false;
            }
        }
    }

    if (active) {
        if (readS32(ctrl + 0x8cu) == 0) {
            vcallAt<void>(ctrl, 0x10u, 0x2cu, 1u);
        }
    } else {
        if (readS32(ctrl + 0x8cu) == 7) {
            vcallAt<void>(ctrl, 0x10u, 0x34u, 0u);
        }
    }
}

u32 queryWindow2Entry_030738d8(u32 arg) {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    u8* const win = getTypedSystemWindow(2u, 0x10486720u, 0x104920f4u, 0x1025cca8u);
    if (win != nullptr) {
        return callU32(0x02fb0294u, win, arg);
    }
    return 0u;
}

void refreshScreenAndWin2C_02f1e450(u8* self) {
    callVoid(0x03392598u, self);
    callVoid(0x02f1e378u, self);
    const s32 mode = callS32(0x02eaa29cu, readGuestPtr(0x104698f8u));
    callVoid(0x02ece550u, self + 0xb8u, mode == 1 ? 2u : 0u);

    u8* const win = getTypedSystemWindow(0x2cu, 0x104917d8u, 0x104917dcu, 0x10226004u);
    if (win != nullptr) {
        callVoid(0x02f4d5d8u, win);
    }
}

void dispatchShopWindowAction_02f67ff8(u32 arg) {
    u8* const win = getTypedSystemWindow(0x3eu, 0x10491e58u, 0x10491e54u, 0x1022f5d0u);
    if (win != nullptr && callS32(0x03a3e4dcu, win) == 0) {
        const s32 mode = callS32(0x02f7d34cu);
        if (mode == 4) {
            callVoid(0x02f651b0u, arg, 1u);
            return;
        }
        if (mode == 5) {
            callVoid(0x02f67dd8u, arg);
        }
    }
}

void evaluateConditionPair_02e98f98(u8* self) {
    u32 active = 0u;
    const s32 idA = readS32(self + 0x40u);
    if (idA != -1 && readS32(self + 0x30u) != -1) {
        const s32 opA = readS32(self + 0x44u);
        if (opA == 0) {
            if (callS32(0x02e141ccu, idA, 0u) != 0) {
                active = 1u;
            }
        } else if (opA == 1 && callS32(0x02e146a4u, idA, 0u) > 0) {
            active = 1u;
        }
    }

    const s32 idB = readS32(self + 0x48u);
    if (idB != -1 && readS32(self + 0x30u) != -1) {
        const s32 opB = readS32(self + 0x4cu);
        if (opB == 0) {
            if (callS32(0x02e141ccu, idB, 0u) != 0) {
                active = 0u;
            }
        } else if (opB == 1 && callS32(0x02e146a4u, idB, 0u) >= 1) {
            active = 0u;
        }
    }

    vcallAt<void>(self, 0x3cu, 0xccu, active);
}

void updatePaneAlphaByCondition_02ecc7a4(u8* self) {
    u8* const pane = readPtr(self + 0xa8u);
    if (pane == nullptr) {
        return;
    }

    if (callS32(0x03077cb4u) == 0) {
        if (readF32(pane + 0x0cu) != readGuestF32(0x1021c978u)) {
            vcallAt<void>(pane, 0x14u, 0xb4u, 0u, readGuestF32(0x1021c894u));
        }
    } else {
        const u32 count = callU32(0x03c457dcu, pane);
        const f64 bits = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(count));
        const f32 expected = static_cast<f32>(bits - readGuestF64(0x1021c970u));
        if (readF32(pane + 0x0cu) != expected) {
            vcallAt<void>(pane, 0x14u, 0xb4u, 0u, readGuestF32(0x1021c990u));
        }
    }
}

u32 isPlayerLinkedFlagSet_02e5be54() {
    u8* actor = callPtr(0x0378de50u, readGuestPtr(0x10463f38u) + 0x40u, 0u, 0u);
    ensureActorLinkRtti(0x102161d8u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return 0u;
    }

    const u8* const data = vcallAt<u8*>(actor, 0xe8u, 0x41cu);
    if (data == nullptr) {
        return 0u;
    }
    if (((readU32(data + 0x100u) >> 10) & 1u) != 0u && ((readU32(data + 0x00u) >> 11) & 1u) != 0u) {
        return 1u;
    }
    return 0u;
}

f32 getQueryActorDeltaFloat_030e47fc(u8* query) {
    u8* const actor = resolveQueryActorLink(query, 0x1027d3b0u);
    if (actor != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        initSafeString(keyStr.ptr()->data(), 0x1027d4ecu);
        callVoid(0x030e3a98u, query, 1u, keyStr.ptr()->data());
        if (readU8(actor + 0x437u) != 0u) {
            return readF32(actor + 0x474u) - readF32(actor + 0x214u);
        }
    }
    return readGuestF32(0x1027d3d0u);
}

u32 checkActorOrCompState_02c13488(u8* actor) {
    u8* const comp = readPtr(actor + 0x3a0u);
    if (comp == nullptr) {
        return 0u;
    }

    u32 res = 1u;
    ensureRttiInit(0x10486330u, 0x10486334u, 0x101c02f8u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486334u)) == 0) {
        if (callS32(0x034c38ccu, comp, callU32(0x02c1960cu)) == 0 &&
            callS32(0x034c38ccu, comp, callU32(0x02c19610u)) == 0) {
            res = 0u;
        }
    }
    return res;
}

void updateQueryActorEntry_02d43cc0(u8* query) {
    callVoid(0x02ae4e10u, query);
    u8* const actor = readPtr(query + 0x04u);
    ensureRttiInit(0x10487008u, 0x10487214u, 0x101e3de0u);

    s32 check = 0;
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10487214u)) == 0) {
        check = callS32(0x02d33698u, nullptr);
    } else {
        check = callS32(0x02d33698u, actor);
    }

    if (check == 0 && callS32(0x02c19788u, readPtr(query + 0x04u)) != 0) {
        u8* const sub = callPtr(0x02c1974cu, readPtr(query + 0x04u), 0u);
        if (sub != nullptr && callS32(0x02c17e84u, sub, 0x400u) != 0) {
            callVoid(0x02d437a8u, query);
        }
    }
    callVoid(0x02d43ae0u, query);
}

void prepareAndApplyScreenState_02f48128(u8* self) {
    if (callS32(0x03a4198cu, self) == 0) {
        callVoid(0x02f480b4u, self);
    }

    u8* const subCtrl = readPtr(self + 0x1b7cu);
    if (subCtrl != nullptr) {
        vcallAt<void>(subCtrl, 0x14u, 0xd4u);
    }

    callVoid(0x03a3fd18u, self);

    botw::GuestLocal<std::array<u8, 20>> infoBuf;
    u8* const info = infoBuf.ptr()->data();
    writePtr(info + 0x00u, self + 0x1bf4u);
    writeU8(info + 0x04u, 0u);
    writePtr(info + 0x08u, self + 0x1fb4u);
    writeU32(info + 0x0cu, readGuestU32(0x10549fecu));
    writeU32(info + 0x10u, kSafeStringVtblAddr);

    callVoid(0x030b0cb8u, info + 0x0cu, self + 0x2498u);
    writeU8(info + 0x04u, readU8(self + 0x2376u));
    callVoid(0x02f2ead0u, readPtr(self + 0x1b68u), info);

    writePtr(readPtr(self + 0x1b68u) + 0x4e0u, self + 0x2388u);
    writePtr(readPtr(self + 0x1b68u) + 0x4e4u, self + 0x2398u);
    callVoid(0x02e6dc50u, self + 0x25d4u, 1u);
    vcallAt<void>(readPtr(self + 0x1b70u), 0x14u, 0xacu, readGuestF32(0x1022d0a0u));
}

void computeListPageCount_02e77200(u8* self) {
    const u32 count = readU32(self + 0x230u);
    if (readU8(readPtr(self + 0xacu)) == readGuestU8(0x10263a00u)) {
        writeU32(self + 0x278u, count);
        return;
    }

    const u32 pageSize = static_cast<u32>(readS32(self + 0x234u) * readS32(self + 0x238u));
    if (count == 0u) {
        writeU32(self + 0x278u, 0u);
        return;
    }
    if (static_cast<s32>(count) < static_cast<s32>(pageSize)) {
        writeU32(self + 0x278u, 1u);
        return;
    }

    const f64 bias = readGuestF64(0x10217c10u);
    const f32 countF = u32ToF32ViaBias(count, bias);
    const f32 pageSizeF = u32ToF32ViaBias(pageSize, bias);
    const f32 ratio = countF / pageSizeF;
    s32 pages = ppcFctiwz(static_cast<f64>(ratio));
    const f32 pagesF = u32ToF32ViaBias(static_cast<u32>(pages), bias);
    if (pagesF != ratio && !(ratio < readGuestF32(0x10217bc0u))) {
        pages += 1;
    }
    writeS32(self + 0x278u, pages);
}

u8* ctorDualBufferObj_02c5cba0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x101c7b88u);
    writeU32(self + 0x04u, 0x101c7bf8u);
    writeU8(self + 0x14u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x0cu, 0u);

    u8* slotA = self + 0x18u;
    if (slotA == nullptr) {
        slotA = callPtr(0x0308e578u, 0x60u);
    }
    if (slotA != nullptr) {
        callVoid(0x037d3c28u, slotA);
        writeU32(slotA + 0x14u, 0x101c7af4u);
        callVoid(0x037d3d78u, slotA, 1u, slotA + 0x18u);
    }

    u8* slotB = self + 0x78u;
    if (slotB == nullptr) {
        slotB = callPtr(0x0308e578u, 0x60u);
    }
    if (slotB != nullptr) {
        callVoid(0x037d3c28u, slotB);
        writeU32(slotB + 0x14u, 0x101c7af4u);
        callVoid(0x037d3d78u, slotB, 1u, slotB + 0x18u);
    }
    return self;
}

u8* ctorScreenContext_0302ae58(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x23cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0305d6b0u, self);

    u8* buf = self + 0x144u;
    if (buf == nullptr) {
        buf = callPtr(0x0308e578u, 0x14u);
    }
    if (buf != nullptr) {
        u8* inner = buf;
        if (inner == nullptr) {
            inner = callPtr(0x0308e578u, 0x0cu);
        }
        if (inner != nullptr) {
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, 0u);
            writeU32(inner + 0x08u, 0u);
        }
        callVoid(0x0308ea24u, buf, 2u, buf + 0x0cu);
    }

    callVoid(0x04211384u, self + 0x218u, 8u);
    callVoid(0x04211384u, self + 0x220u, 8u);
    writeU32(self + 0x228u, 0u);
    writeU32(self + 0x230u, 0xffffffffu);

    const u32 valA = readGuestU32(0x10255758u);
    const u32 valB = readGuestU32(0x102556d0u);
    writeU8(self + 0x238u, 0u);
    writeU32(self + 0x234u, valA);
    writeU32(self + 0x22cu, valB);
    writeU32(self + 0x144u, 0u);
    return self;
}

u32 dispatchRelatedActorCheck_02d16028(u8* query) {
    if (readU8(readPtr(query + 0x00u) + 0x901u) != 0u) {
        u8* const related = callPtr(0x0378af4cu, readPtr(query + 0x00u));
        ensureActorLinkRtti(0x101dfe4cu);
        if (related != nullptr && vcallAt<s32>(related, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
            callS32(0x03394870u, related, 0x9d19a4c4u) != 0) {
            callVoid(0x02d0a544u, query, guestPtr(0x101e0718u), 0u);
            return 1u;
        }
    }
    return 0u;
}

u8* findTypedEntryByKey_02e585f4(u32 key) {
    u8* const mgr = readGuestPtr(0x1047c33cu);
    if (mgr == nullptr) {
        return nullptr;
    }

    u8* const node = callPtr(0x02c4dd38u, mgr + 0xd0u, readU32(mgr + 0xd0u), key);
    u8* obj = nullptr;
    if (node != nullptr) {
        u8* const slot = node + 0x18u;
        if (slot != nullptr) {
            obj = readPtr(readPtr(slot));
        }
    }

    ensureRttiInit(0x10486d5cu, 0x10490d24u, 0x102161b8u);
    if (obj == nullptr || vcallAt<s32>(obj, 0x30u, 0x0cu, guestPtr(0x10490d24u)) == 0) {
        return nullptr;
    }
    return obj;
}

void closeMainUiAndOpenWin2B_02eaa420(u8* self, s32 openWin) {
    if (callS32(0x02ea96c4u, self) == 0) {
        return;
    }

    callVoid(0x02e908c4u, self + 0x31b8u);
    callVoid(0x02e17534u, 2u, 0u);
    callVoid(0x02ea39ccu, self);
    if (openWin != 0) {
        callVoid(0x03080a14u, 0x2bu, 0u);
        u8* const win = getTypedSystemWindow(0x2bu, 0x10491808u, 0x1049180cu, 0x10219004u);
        if (win != nullptr) {
            callVoid(0x02f7b840u, win);
        }
    }
}

u32 openSystemWindow18_03074240(s32 altMode) {
    if (callS32(0x03070ebcu) != 0) {
        u8* const win = getTypedSystemWindow(0x18u, 0x10492150u, 0x10492154u, 0x1025cca8u);
        if (win != nullptr) {
            callVoid(0x02fff468u, win, altMode != 0 ? 3u : 1u);
            return 1u;
        }
    }
    return 0u;
}

u32 isWindow2EReady_0307d0b8() {
    if (callS32(0x03070ebcu) == 0) {
        return 1u;
    }
    u8* const win = getTypedSystemWindow(0x2eu, 0x10491830u, 0x10491834u, 0x1025cca8u);
    if (win != nullptr && callS32(0x02fecd18u, win) == 0) {
        return 0u;
    }
    return 1u;
}

u32 isWindow1FActive_0307d5bc() {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    u8* const win = getTypedSystemWindow(0x1fu, 0x104917f4u, 0x104917f8u, 0x1025cca8u);
    if (win != nullptr && callS32(0x02f7efccu, win) != 0) {
        return 1u;
    }
    return 0u;
}

void notifyUiResetAndFlag_03071e28() {
    u8* const handler = readGuestPtr(0x1046bd94u);
    if (handler != nullptr) {
        callVoid(0x030475f0u, handler);
    }

    if (readGuestPtr(0x1047e650u) != nullptr) {
        u8* const win = getTypedSystemWindow(4u, 0x10486708u, 0x10486fecu, 0x1025cc98u);
        if (win != nullptr) {
            callVoid(0x0300a4b4u, win);
        }
    }

    u8* const sysMgr = readGuestPtr(0x1046bdd8u);
    if (sysMgr != nullptr) {
        writeU32(sysMgr + 0x40814u, readU32(sysMgr + 0x40814u) | 0x40u);
    }
}

u32 isShopOverlayInactive_02f516c8(u8* self) {
    u8* const ctrl = readPtr(self + 0x9080u);
    if (ctrl != nullptr) {
        const s32 state = readS32(ctrl + 0x8cu);
        if (state == 7 || state == 1 || state == 3 || state == 5) {
            return 0u;
        }
    }

    u8* const win = getTypedSystemWindow(0x3eu, 0x10491e58u, 0x10491e54u, 0x1022e50cu);
    if (win == nullptr) {
        return 1u;
    }
    return 0u;
}

void openWindow3AAndSync_02ff10c8(u8* self) {
    u8* const stateObj = readPtr(self + 0x1cu);
    writeU32(stateObj + 0x20u, readU32(stateObj + 0x20u) & 0xfffffffdu);
    callVoid(0x03080a14u, 0x3au, 0u);

    u8* const win = getTypedSystemWindow(0x3au, 0x104916ecu, 0x10491e9cu, 0x1024ac64u);
    if (win != nullptr) {
        vcallAt<void>(win, 0x0cu, 0x4d4u, readU32(self + 0x1b6cu),
                      static_cast<s32>(static_cast<s8>(readU8(self + 0x94u))),
                      readU32(self + 0x1b80u));
    }
    callVoid(0x02ff1028u, self);
}

} // namespace uking::ui

BOTW_EXPORT(0x02c25afc, &uking::ui::openWindow4EAndNotify_02c25afc);
BOTW_EXPORT(0x02e9cc4c, &uking::ui::updateTimerRegistration_02e9cc4c);
BOTW_EXPORT(0x02ff4304, &uking::ui::activateSubPageAndSync_02ff4304);
BOTW_EXPORT(0x02b29c2c, &uking::ui::getAdjustedValueByMode_02b29c2c);
BOTW_EXPORT(0x02f94934, &uking::ui::closeScreenIfInterrupted_02f94934);
BOTW_EXPORT(0x03083970, &uking::ui::formatAndDispatchEntry_03083970);
BOTW_EXPORT(0x02d3e344, &uking::ui::isQueryActorFlag17Set_02d3e344);
BOTW_EXPORT(0x02b3d124, &uking::ui::updateTimedWidget_02b3d124);
BOTW_EXPORT(0x030e5080, &uking::ui::readQueryActorSubValue_030e5080);
BOTW_EXPORT(0x02ff3448, &uking::ui::toggleGlobalFlagAndNotifyWin2F_02ff3448);
BOTW_EXPORT(0x030e76b4, &uking::ui::checkQueryActorMatchingSlot_030e76b4);
BOTW_EXPORT(0x02c29744, &uking::ui::syncDebugDisplayValues_02c29744);
BOTW_EXPORT(0x02fc3638, &uking::ui::updateCtrlStateByMode_02fc3638);
BOTW_EXPORT(0x030738d8, &uking::ui::queryWindow2Entry_030738d8);
BOTW_EXPORT(0x02f1e450, &uking::ui::refreshScreenAndWin2C_02f1e450);
BOTW_EXPORT(0x02f67ff8, &uking::ui::dispatchShopWindowAction_02f67ff8);
BOTW_EXPORT(0x02e98f98, &uking::ui::evaluateConditionPair_02e98f98);
BOTW_EXPORT(0x02ecc7a4, &uking::ui::updatePaneAlphaByCondition_02ecc7a4);
BOTW_EXPORT(0x02e5be54, &uking::ui::isPlayerLinkedFlagSet_02e5be54);
BOTW_EXPORT(0x030e47fc, &uking::ui::getQueryActorDeltaFloat_030e47fc);
BOTW_EXPORT(0x02c13488, &uking::ui::checkActorOrCompState_02c13488);
BOTW_EXPORT(0x02d43cc0, &uking::ui::updateQueryActorEntry_02d43cc0);
BOTW_EXPORT(0x02f48128, &uking::ui::prepareAndApplyScreenState_02f48128);
BOTW_EXPORT(0x02e77200, &uking::ui::computeListPageCount_02e77200);
BOTW_EXPORT(0x02c5cba0, &uking::ui::ctorDualBufferObj_02c5cba0);
BOTW_EXPORT(0x0302ae58, &uking::ui::ctorScreenContext_0302ae58);
BOTW_EXPORT(0x02d16028, &uking::ui::dispatchRelatedActorCheck_02d16028);
BOTW_EXPORT(0x02e585f4, &uking::ui::findTypedEntryByKey_02e585f4);
BOTW_EXPORT(0x02eaa420, &uking::ui::closeMainUiAndOpenWin2B_02eaa420);
BOTW_EXPORT(0x03074240, &uking::ui::openSystemWindow18_03074240);
BOTW_EXPORT(0x0307d0b8, &uking::ui::isWindow2EReady_0307d0b8);
BOTW_EXPORT(0x0307d5bc, &uking::ui::isWindow1FActive_0307d5bc);
BOTW_EXPORT(0x03071e28, &uking::ui::notifyUiResetAndFlag_03071e28);
BOTW_EXPORT(0x02f516c8, &uking::ui::isShopOverlayInactive_02f516c8);
BOTW_EXPORT(0x02ff10c8, &uking::ui::openWindow3AAndSync_02ff10c8);
BOTW_EXPORT(0x02e9c474, &uking::ui::enqueueTimerEntry_02e9c474);
