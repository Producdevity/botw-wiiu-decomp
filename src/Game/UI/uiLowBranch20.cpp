#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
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

[[maybe_unused]] inline u8* getOrCreateSystemWindow49() {
    u8* win = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x49u);
    ensureRttiInit(0x1048676cu, 0x10492058u, 0x1025cca8u);
    if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x10492058u)) == 0 ||
        win == nullptr) {
        callVoid(0x03080a14u, 0x49u, 0u);
        win = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x49u);
        ensureRttiInit(0x1048676cu, 0x10492058u, 0x1025cca8u);
        if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x10492058u)) == 0) {
            win = nullptr;
        }
    }
    return win;
}

[[maybe_unused]] inline void
resolveExistingActorHandleFromLink3(u8* outHandle, const u8* link3Words, u32 rttiStrAddr) {
    if (readS32(link3Words + 0x04u) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
        return;
    }

    u8* const lock = callPtr(0x0378d87cu, readU32(link3Words + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(link3Words + 0x00u), readU32(link3Words + 0x04u),
                        readU8(link3Words + 0x08u));
    if (actor != nullptr) {
        ensureActorLinkRtti(rttiStrAddr);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, outHandle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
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

} // namespace

namespace uking::ui {

void updatePageVisibilityOnActiveTab_02ff0274(u8* self, u32 state) {
    if (readU32(self + 0x1bbcu) == state) {
        return;
    }

    u8* const ctrl = callPtr(0x03625f14u, self + 0xd0u);
    const u32 leftId = vcallAt<u32>(ctrl, 0x08u, 0x14u);
    const u32 rightId = vcallAt<u32>(guestPtr(0x10543fc0u), 0x08u, 0x14u);
    if (leftId == rightId) {
        const u32 idx = static_cast<u32>(readU8(self + 0x1dc8u));
        u8* slotPtr = self + 0x1dbcu;
        if (idx < 3u) {
            slotPtr += idx * 4u;
        }
        u8* const target = readPtr(slotPtr);
        if (target != nullptr) {
            callVoid(0x02f06960u, target, state == 0u ? 1u : 0u);
        }
    }
    writeU32(self + 0x1bbcu, state);
}

void resetSubScreenTargets_0307e0e0() {
    if (callS32(0x03070ebcu) == 0) {
        return;
    }

    u8* const winA = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x1eu);
    ensureRttiInit(0x104917e0u, 0x104917e4u, 0x1025cca8u);
    if (winA != nullptr && vcallAt<s32>(winA, 0x0cu, 0x14u, guestPtr(0x104917e4u)) != 0 &&
        winA != nullptr) {
        callVoid(0x03a3fd18u, winA);
    }

    u8* const winB = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x1du);
    ensureRttiInit(0x10492124u, 0x10492128u, 0x1025cca8u);
    if (winB != nullptr && vcallAt<s32>(winB, 0x0cu, 0x14u, guestPtr(0x10492128u)) != 0 &&
        winB != nullptr) {
        callVoid(0x03a3fd18u, winB);
    }
}

u8* getActorNameOrEmpty_02d3c9d4(u8* query) {
    u8* actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureActorLinkRtti(0x101e28d4u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }

    ensureRttiInit(0x10486320u, 0x10486324u, 0x101e2954u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486324u)) == 0 ||
        actor == nullptr) {
        return guestPtr(0x10549dd0u);
    }

    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x101e2ea4u);
    callVoid(0x030e3a98u, query, 1u, safeStr.ptr()->data());
    return actor + 0x1268u;
}

u32 isActorGaugeVisible_02d7d2c0(u8* self) {
    if (callS32(0x02d6da7cu, self) != 0) {
        u8* const sub = readPtr(readPtr(self + 0x39cu) + 0x78u);
        u8* entries = readPtr(sub + 0x244u);
        if (readU32(sub + 0x240u) > 0x15u) {
            entries += 0x15u * 4u;
        }
        const u32 val = readU32(readPtr(entries) + 0x81cu);
        writeU32(self + 0x1894u, readGuestU32(0x101e6f80u));
        writeU32(self + 0x1890u, val);
        writeU32(self + 0x188cu, val);
        return 1u;
    }

    if (callS32(0x02de4280u, readU32(self + 0x1298u), 0xdu) != 0 &&
        vcallAt<s32>(self, 0xe8u, 0x654u) == 0 && ((readU32(self + 0x840u) >> 13) & 1u) == 0 &&
        vcallAt<s32>(self, 0xe8u, 0x594u) == 0) {
        return 1u;
    }

    if (readGuestS32(0x1046378cu) == -0x14 || callS32(0x0351a774u) == 0) {
        const f32 thr = readGuestF32(0x101e7068u);
        if (!(readF32(self + 0x188cu) > thr) && !(readF32(self + 0x18bcu) > thr)) {
            return 0u;
        }
    }
    return 1u;
}

u32 getSystemWindow49State_03075320() {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    return callU32(0x02f8f460u, getOrCreateSystemWindow49());
}

void setSystemWindow49Value_030751f0(u32 val) {
    if (callS32(0x03070ebcu) == 0) {
        return;
    }
    callVoid(0x02f8f608u, getOrCreateSystemWindow49(), val);
}

void updateSystemWindow49Entry_03075588(u32 val_1, u32 val_2) {
    if (callS32(0x03070ebcu) == 0) {
        return;
    }
    callVoid(0x02f8f654u, getOrCreateSystemWindow49(), val_1, val_2);
}

u8* getWindowMessagePayload_030c81c0(u8* self) {
    if (callS32(0x030c8138u, self) == 0) {
        return nullptr;
    }

    u8* const target = readPtr(self + 0x220u);
    if (target == nullptr) {
        return nullptr;
    }

    const u32 kind = readU32(target + 0x00u);
    if (kind == 0u) {
        ensureRttiInit(0x1048f650u, 0x104924f8u, 0x1027bbe4u);
        if (vcallAt<s32>(target, 0x04u, 0x0cu, guestPtr(0x104924f8u)) != 0 && target != nullptr) {
            return target + 0x08u;
        }
    } else if (kind == 1u) {
        ensureRttiInit(0x1048f654u, 0x104924fcu, 0x1027bbe4u);
        if (vcallAt<s32>(target, 0x04u, 0x0cu, guestPtr(0x104924fcu)) != 0 && target != nullptr) {
            return target + 0x08u;
        }
    }
    return nullptr;
}

void notifyActorEvent_02c0e0f4(u8* query, u32 param) {
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x101c0058u);
    callVoid(0x030e3a98u, query, 1u, safeStr.ptr()->data());

    u8* actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return;
    }

    ensureActorLinkRtti(0x101c0024u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }

    ensureRttiInit(0x10486c40u, 0x1048e520u, 0x101c0034u);
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048e520u)) != 0 &&
        actor != nullptr) {
        callVoid(0x02c0965cu, actor, param);
    }
}

u32 dispatchScreenInput_030c6924(u8* self, u32 val_1, u32 val_2, u32 val_3, u32 val_4) {
    if (callS32(0x030c66dcu, self) == 0) {
        return 0x80u;
    }

    ensureRttiInit(0x1048f658u, 0x104924e8u, 0x1027b9f0u);
    u8* const mgr = readGuestPtr(0x1046c954u);
    u8* const subA = readPtr(mgr + 0x14u);
    if (subA != nullptr) {
        vcallAt<void>(subA, 0x00u, 0x0cu, guestPtr(0x104924e8u));
    }

    if (readU8(self + 0x181u) != 0u) {
        return 0x80u;
    }

    u8* const subB = readPtr(mgr + 0x18u);
    if (vcallAt<s32>(subB, 0x04u, 0x2cu) == 0) {
        return callU32(0x03c1c484u, self + 0x04u, val_1, val_2, val_3, val_4);
    }
    return 0x80u;
}

void updateShopOrSlotSelection_02f3f228(u8* self) {
    callVoid(0x02f3e9b4u, self);
    u8* const pane = readPtr(self + 0x2fcu);
    if (pane != nullptr) {
        vcallAt<void>(pane, 0x14u, 0xccu);
    }

    const s32 idx = callS32(0x02e73e54u, self);
    const s32 base = readGuestS32(0x10469d50u);
    if (idx < base) {
        const u32 entry = callU32(0x02f3d7f0u, idx);
        callVoid(0x02f3d2a8u, self + 0x30u, entry, 1u);
        callVoid(0x02f3f000u, self, entry, 1u);
        if (callS32(0x02f3e100u, entry) != 0) {
            u8* const nextPane = readPtr(self + 0x2fcu);
            if (nextPane != nullptr) {
                vcallAt<void>(nextPane, 0x14u, 0xd4u);
            }
        }
    } else {
        const u32 slot = static_cast<u32>(idx - base);
        if (slot < 0x30u && callS32(0x02f3d2a8u, self + 0x30u, slot, 0u) != 0) {
            callVoid(0x02f3f000u, self, slot, 0u);
            callVoid(0x02f3ea24u, self, slot);
        }
    }
}

f32 getLinkedActorParamFloat_02d3acb8(u8* query) {
    u8* actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureActorLinkRtti(0x101e28d4u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }

    ensureRttiInit(0x10486320u, 0x10486324u, 0x101e2954u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486324u)) == 0 ||
        actor == nullptr) {
        return readGuestF32(0x101e2bdcu);
    }

    u8* const sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    u8* entries = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 0x15u) {
        entries += 0x15u * 4u;
    }
    return readF32(readPtr(entries) + 0x5cu);
}

void clearActorAlertState_02b8d588(u8* self, u8* outState, u32 /*unused3*/, u32 /*unused4*/,
                                   u32 /*unused5*/, u8* outCount, u8* target) {
    if (readU8(self + 0x14u) == 0u) {
        return;
    }

    if (readU8(self + 0x15u) == 0u) {
        ensureRttiInit(0x10486258u, 0x10486b80u, 0x101b1d2cu);
        if (target != nullptr && vcallAt<s32>(target, 0x00u, 0x0cu, guestPtr(0x10486b80u)) != 0 &&
            target != nullptr) {
            const u32 flags = readU32(target + 0x04u);
            if (((flags >> 23) & 1u) != 0u || ((flags >> 18) & 1u) != 0u) {
                return;
            }
        }
    }

    writeU32(outState, 0u);
    if (readS32(outCount) > 1) {
        writeS32(outCount, 1);
    }

    ensureRttiInit(0x10486258u, 0x10486b80u, 0x101b1d2cu);
    if (target != nullptr && vcallAt<s32>(target, 0x00u, 0x0cu, guestPtr(0x10486b80u)) != 0 &&
        target != nullptr) {
        writeU32(target + 0x04u, 0u);
    }
}

void releaseCurrentTargetActor_02b143d0() {
    botw::GuestLocal<std::array<u8, 0x10>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);
    writeU8(handle + 0x00u, 0u);

    u8* const link3 = callPtr(0x02b13538u);
    resolveExistingActorHandleFromLink3(handle, link3, 0x101ab57cu);
    callVoid(0x02003f48u, handle);
    callVoid(0x031f9d70u, handle, 2u);
}

void updateFadeAndCloseScreen_0302d048(u8* self) {
    if (callS32(0x03a3e880u, self) == 0 || readF32(self + 0x16cu) > readGuestF32(0x102556d0u)) {
        return;
    }

    const f32 targetTime = readGuestF32(0x10546740u);
    if (readGuestU8(0x1046bcdeu) == 0u && callS32(0x0379253cu, self + 0x1b68u, targetTime) == 0) {
        callVoid(0x037924b4u, self + 0x1b68u);
        callVoid(0x0302c58cu, self, readF32(self + 0x1b68u), targetTime);
        callVoid(0x0302ced8u, self, readF32(self + 0x1b68u));
        return;
    }

    if (readGuestU8(0x1046bcdcu) != 0u && readGuestU8(0x1046bcdeu) == 0u) {
        vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
        return;
    }
    callVoid(0x0302c58cu, self, readF32(self + 0x1b68u), targetTime);
    callVoid(0x0302ced8u, self, readF32(self + 0x1b68u));
}

u32 isQuestStepReady_02e8f654(u8* self) {
    u8* const win = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x2cu);
    ensureRttiInit(0x104917d8u, 0x104917dcu, 0x10218d18u);
    if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x104917dcu)) == 0 ||
        win == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 4>> outFlag;
    writeU8(outFlag.ptr()->data(), 0u);
    if (callS32(0x03a3e880u, win) != 0 &&
        callS32(0x02e8e4a0u, self, readU32(self + 0x10u), outFlag.ptr()->data()) != 0 &&
        readU8(outFlag.ptr()->data()) == 0u) {
        return 1u;
    }
    return 0u;
}

u32 hasRelatedActor_030e29d8(u8* query) {
    u8* actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
        u8* const related = callPtr(0x0378af6cu, actor);
        ensureActorLinkRtti(0x1027d3b0u);
        if (related != nullptr && vcallAt<s32>(related, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
            related != nullptr) {
            return 1u;
        }
    }
    return 0u;
}

u32 toggleSubScreenState_02fff770(u8* self, u32 enable) {
    const s32 state = readS32(self + 0x1b8cu);
    if (enable == 0u) {
        if (state == 0) {
            return 0u;
        }
    } else if (state != 0) {
        return 0u;
    }

    u32 changed = 0u;
    if (state == 1 || state == 2) {
        if (callS32(0x02fff6dcu, self) == 0) {
            if (readS32(self + 0x1b8cu) == 1) {
                vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
                changed = 1u;
            } else {
                callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x1054490cu));
                changed = 1u;
                writeS32(self + 0x1b8cu, 3);
            }
        } else {
            writeS32(self + 0x1b8cu, 3);
        }
    } else if (state == 0) {
        vcallAt<void>(self, 0x0cu, 0x34u, 0xffffffffu);
        changed = 1u;
    }
    return changed;
}

void resetMenuAndNotify_02ea97b4(u8* self, u32 reloadWindow) {
    writeU32(self + 0x31a0u, 0u);
    callVoid(0x02ea96ccu, self, 0u);
    callVoid(0x02ea9700u, self);

    u8* const mgr = readGuestPtr(0x104637d4u);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x10219be0u);
    callVoid(0x02a3650cu, mgr, safeStr.ptr()->data());
    callVoid(0x02e17534u, 0u, 0u);

    if (reloadWindow != 0u) {
        callVoid(0x03080a14u, 0x2bu, 0u);
        u8* const win = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x2bu);
        ensureRttiInit(0x10491808u, 0x1049180cu, 0x10219004u);
        if (win != nullptr && vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x1049180cu)) != 0 &&
            win != nullptr) {
            callVoid(0x02f7b840u, win);
        }
    }
}

u32 getActorBoundsVectors_030e1e64(u8* query, u8* outMin, u8* outMax) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr &&
        readU32(actor + 0x330u) != 0u) {
        if (outMin != nullptr) {
            writeU32(outMin + 0x00u, readU32(actor + 0x34cu));
            writeU32(outMin + 0x04u, readU32(actor + 0x350u));
            writeU32(outMin + 0x08u, readU32(actor + 0x354u));
        }
        if (outMax != nullptr) {
            writeU32(outMax + 0x00u, readU32(actor + 0x358u));
            writeU32(outMax + 0x04u, readU32(actor + 0x35cu));
            writeU32(outMax + 0x08u, readU32(actor + 0x360u));
        }
        return 1u;
    }
    return 0u;
}

void setDualWindowFlag_030723b0(u8 flag) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* const winA = getSystemWindowAt(mgr, 0x5eu);
    ensureRttiInit(0x104920c0u, 0x104920c4u, 0x1025cca8u);
    if (winA != nullptr && vcallAt<s32>(winA, 0x0cu, 0x14u, guestPtr(0x104920c4u)) != 0 &&
        winA != nullptr) {
        writeU8(winA + 0x1b6cu, flag);
    }

    u8* const winB = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x5fu);
    ensureRttiInit(0x104920c0u, 0x104920c4u, 0x1025cca8u);
    if (winB != nullptr && vcallAt<s32>(winB, 0x0cu, 0x14u, guestPtr(0x104920c4u)) != 0 &&
        winB != nullptr) {
        writeU8(winB + 0x1b6cu, flag);
    }
}

void resolveFocusActorHandle_02e5688c(u8* outHandle) {
    u8* const mgr = readGuestPtr(0x10463f38u);
    if (mgr != nullptr) {
        resolveExistingActorHandleFromLink3(outHandle, mgr + 0x34u, 0x102161d8u);
    }
}

f32 getActorBlackboardFloat_030e8084(u8* query) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureActorLinkRtti(0x1027d3b0u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> safeStr;
            initSafeString(safeStr.ptr()->data(), 0x1027d6a4u);
            callVoid(0x030e3a98u, query, 1u, safeStr.ptr()->data());

            u8* const sub = callPtr(0x037966a8u, actor);
            if (sub != nullptr) {
                botw::GuestLocal<botw::be<f32>> outVal;
                *outVal.ptr() = readGuestF32(0x1027d3d0u);
                if (callS32(0x0344ec58u, sub, outVal.ptr(), readU32(sub + 0x1e0u)) != 0) {
                    return static_cast<f32>(*outVal.ptr());
                }
            }
        }
    }
    return readGuestF32(0x1027d3d8u);
}

u32 isSystemWindow4Ready_0307a2e4() {
    u8* const win = getSystemWindowAt(readGuestPtr(0x1047e650u), 4u);
    ensureRttiInit(0x1048f538u, 0x1048f534u, 0x1025cca8u);
    if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x1048f534u)) == 0 ||
        win == nullptr) {
        return ((readU32(readGuestPtr(0x1046bdd8u) + 0x40810u) & 0x2000u) != 0u) ? 1u : 0u;
    }

    if (callS32(0x03079c08u, 3u, 0u) != 0 && readU8(win + 0x23a8u) != 0u) {
        return 1u;
    }
    return 0u;
}

void updateButtonPromptState_02e84528(u8* self) {
    if (vcallAt<s32>(self, 0x74u, 0x54u) == 0) {
        u32 show = 1u;
        if (callS32(0x03089a80u) == 0 && callS32(0x03089fb4u) != 0) {
            show = 0u;
        }
        callVoid(0x02e83fa0u, self, show);
        return;
    }

    u8* const ctrl = readGuestPtr(0x10463798u);
    const u32 f50 = readU32(ctrl + 0x50u);
    const u32 f4c = readU32(ctrl + 0x4cu);
    u32 active = 1u;
    if (((f50 >> 7) & 1u) == 0u || ((f4c >> 5) & 1u) != 0u) {
        bool matched = false;
        if (((f50 >> 5) & 1u) != 0u && ((f4c >> 4) & 1u) == 0u) {
            if (callS32(0x02a2d920u, ctrl, 5u) != 0) {
                matched = true;
            }
        }
        if (!matched) {
            active = 0u;
        }
    }
    callVoid(0x02e83ee0u, self, active, 1u);
}

void dispatchGaugeSteps_02c4757c(u8* self, u32 val_2) {
    u8* const sub = readPtr(self + 0x78u);
    s32 stepA = static_cast<s32>(static_cast<u32>(ppcFctiwz(readF32(sub + 0x204u))) + 5000u) / 1000;
    s32 stepB = static_cast<s32>(static_cast<u32>(ppcFctiwz(readF32(sub + 0x224u))) + 4000u) / 1000;

    if (stepA < 0) {
        stepA = 0;
    } else if (stepA > 9) {
        stepA = 9;
    }

    if (stepB < 0) {
        stepB = 0;
    } else if (stepB > 7) {
        stepB = 7;
    }

    vcallAt<void>(self, 0x00u, 0x24u, val_2, static_cast<u32>(stepA), static_cast<u32>(stepB));
}

void syncTargetActorInfo_02e3163c(u8* self) {
    if (readPtr(self + 0x28u) == nullptr || readGuestPtr(0x10463f38u) == nullptr) {
        return;
    }

    u8* const actor = callPtr(0x02d497c4u);
    if (actor == nullptr) {
        return;
    }

    u8* const dst = readPtr(self + 0x28u);
    const u8 flag = static_cast<u8>(vcallAt<u32>(actor, 0xe8u, 0x994u));
    writeU8(dst + 0x839u, flag ^ 1u);

    u8* const info = vcallAt<u8*>(actor, 0xe8u, 0x30cu);
    if (info == nullptr) {
        return;
    }

    botw::GuestLocal<botw::be<u32>> param;
    *param.ptr() = readU32(info + 0x138u);
    callVoid(0x02e315c8u, self, param.ptr());

    const f32 thr = readGuestF32(0x102131d4u);
    u8* const outDst = readPtr(self + 0x28u);
    u32 val = 0u;
    if (((readU32(info + 0x08u) >> 24) & 1u) != 0u || !(readF32(info + 0x158u) > thr)) {
        val = callU32(0x0319893cu, info);
    }
    writeU32(outDst + 0x84cu, val);
}

u32 querySpecialActorValue_02c0ddc0(u8* query) {
    u8* actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x101c0024u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }

    ensureRttiInit(0x10486c40u, 0x1048e520u, 0x101c0034u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048e520u)) == 0 ||
        actor == nullptr) {
        return 0u;
    }
    return callU32(0x02c09d00u, actor);
}

u32 handleScreenMessage_03049e14(u8* self, u8* msg) {
    u8* const msgType = vcallAt<u8*>(msg, 0x00u, 0x24u);
    if (readU32(msgType) != 0x06800007u) {
        return 0u;
    }

    u8* const uiState = self + 0x40800u;
    const u32 flags = readU32(uiState + 0x14u);
    const u32 savedVal = readU32(uiState + 0x10u);
    writeU32(uiState + 0x14u, flags | 0x00080000u);

    const s32 mode = readS32(uiState + 0x00u);
    if (mode != 1 && mode != 2 && mode != 3 && mode != 4 && (flags & 0x18u) == 0u &&
        readS32(uiState + 0x08u) != 1) {
        writeU32(uiState + 0x10u, savedVal);
        writeU32(uiState + 0x14u, flags | 0x00180000u);
        botw::GuestLocal<botw::be<u32>> msgId;
        *msgId.ptr() = 0x06800008u;
        callVoid(0x03049d3cu, self, msgId.ptr(), 0u);
        return 1u;
    }

    callVoid(0x03049c68u, self);
    return 1u;
}

u32 resolveRelatedActorHandle_030e2f50(u8* query, u8* outHandle) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
        u8* related = callPtr(0x0378af4cu, actor);
        ensureActorLinkRtti(0x1027d3b0u);
        if (related == nullptr || vcallAt<s32>(related, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            related = nullptr;
        }
        callVoid(0x031f9dc0u, outHandle, related);
        return readPtr(outHandle + 0x04u) != nullptr ? 1u : 0u;
    }
    return 0u;
}

void resolveLink74ActorHandle_02dc8834(u8* self, u8* outHandle) {
    if (outHandle != nullptr) {
        resolveExistingActorHandleFromLink3(outHandle, self + 0x74u, 0x101eba00u);
    }
}

void resolveLink94ActorHandle_02e2a328(u8* self, u8* outHandle) {
    if (outHandle != nullptr) {
        resolveExistingActorHandleFromLink3(outHandle, self + 0x94u, 0x10212d0cu);
    }
}

} // namespace uking::ui

BOTW_EXPORT(0x02ff0274, &uking::ui::updatePageVisibilityOnActiveTab_02ff0274);
BOTW_EXPORT(0x0307e0e0, &uking::ui::resetSubScreenTargets_0307e0e0);
BOTW_EXPORT(0x02d3c9d4, &uking::ui::getActorNameOrEmpty_02d3c9d4);
BOTW_EXPORT(0x02d7d2c0, &uking::ui::isActorGaugeVisible_02d7d2c0);
BOTW_EXPORT(0x03075320, &uking::ui::getSystemWindow49State_03075320);
BOTW_EXPORT(0x030751f0, &uking::ui::setSystemWindow49Value_030751f0);
BOTW_EXPORT(0x03075588, &uking::ui::updateSystemWindow49Entry_03075588);
BOTW_EXPORT(0x030c81c0, &uking::ui::getWindowMessagePayload_030c81c0);
BOTW_EXPORT(0x02c0e0f4, &uking::ui::notifyActorEvent_02c0e0f4);
BOTW_EXPORT(0x030c6924, &uking::ui::dispatchScreenInput_030c6924);
BOTW_EXPORT(0x02f3f228, &uking::ui::updateShopOrSlotSelection_02f3f228);
BOTW_EXPORT(0x02d3acb8, &uking::ui::getLinkedActorParamFloat_02d3acb8);
BOTW_EXPORT(0x02b8d588, &uking::ui::clearActorAlertState_02b8d588);
BOTW_EXPORT(0x02b143d0, &uking::ui::releaseCurrentTargetActor_02b143d0);
BOTW_EXPORT(0x0302d048, &uking::ui::updateFadeAndCloseScreen_0302d048);
BOTW_EXPORT(0x02e8f654, &uking::ui::isQuestStepReady_02e8f654);
BOTW_EXPORT(0x030e29d8, &uking::ui::hasRelatedActor_030e29d8);
BOTW_EXPORT(0x02fff770, &uking::ui::toggleSubScreenState_02fff770);
BOTW_EXPORT(0x02ea97b4, &uking::ui::resetMenuAndNotify_02ea97b4);
BOTW_EXPORT(0x030e1e64, &uking::ui::getActorBoundsVectors_030e1e64);
BOTW_EXPORT(0x030723b0, &uking::ui::setDualWindowFlag_030723b0);
BOTW_EXPORT(0x02e5688c, &uking::ui::resolveFocusActorHandle_02e5688c);
BOTW_EXPORT(0x030e8084, &uking::ui::getActorBlackboardFloat_030e8084);
BOTW_EXPORT(0x0307a2e4, &uking::ui::isSystemWindow4Ready_0307a2e4);
BOTW_EXPORT(0x02e84528, &uking::ui::updateButtonPromptState_02e84528);
BOTW_EXPORT(0x02c4757c, &uking::ui::dispatchGaugeSteps_02c4757c);
BOTW_EXPORT(0x02e3163c, &uking::ui::syncTargetActorInfo_02e3163c);
BOTW_EXPORT(0x02c0ddc0, &uking::ui::querySpecialActorValue_02c0ddc0);
BOTW_EXPORT(0x03049e14, &uking::ui::handleScreenMessage_03049e14);
BOTW_EXPORT(0x030e2f50, &uking::ui::resolveRelatedActorHandle_030e2f50);
BOTW_EXPORT(0x02dc8834, &uking::ui::resolveLink74ActorHandle_02dc8834);
BOTW_EXPORT(0x02e2a328, &uking::ui::resolveLink94ActorHandle_02e2a328);
