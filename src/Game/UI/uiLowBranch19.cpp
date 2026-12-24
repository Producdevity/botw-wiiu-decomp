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

[[maybe_unused]] inline void initSafeString(u8* str, u32 cstrAddr) {
    writeU32(str + 0x00u, cstrAddr);
    writeU32(str + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void ensureRttiInit(u32 guardAddr, u32 rttiAddr, u32 nameAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(rttiAddr, nameAddr);
    }
}

[[maybe_unused]] inline u8* getScreenAt(u32 index) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* arr = readPtr(mgr + 0x18u);
    if (index < readU32(mgr + 0x14u)) {
        arr += index * 4u;
    }
    return readPtr(arr);
}

[[maybe_unused]] inline u8* resolveLinkedActorPair(u8* actor) {
    if (actor == nullptr) {
        return nullptr;
    }
    ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x101c0024u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }
    ensureRttiInit(0x10486c40u, 0x1048e520u, 0x101c0034u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048e520u)) == 0) {
        return nullptr;
    }
    return actor;
}

[[maybe_unused]] inline void resolveHandleFromDescriptor(u8* desc, u8* outHandle,
                                                         u32 rttiNameAddr) {
    if (readS32(desc + 0x04u) == -1) {
        callVoid(0x031f9dc0u, outHandle, nullptr);
        return;
    }
    u8* const lockObj = callPtr(0x0378d87cu, readU32(desc + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(desc + 0x00u), readU32(desc + 0x04u),
                        static_cast<u32>(readU8(desc + 0x08u)));
    if (actor != nullptr) {
        ensureRttiInit(0x10485cd8u, 0x10485cdcu, rttiNameAddr);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, outHandle, actor);
    }
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

} // namespace

namespace uking::ui {

void destroyUiResourceBase_030c67ec(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x1027ba28u);
    writeU32(self + 0x04u, 0x1027baa0u);
    writeU32(self + 0x150u, 0x1027bac0u);
    callVoid(0x030c6764u, self, 0u);
    if (u8* const resA = readPtr(self + 0x154u); resA != nullptr) {
        callVoid(0x0308e6d4u, resA);
        writeU32(self + 0x154u, 0u);
    }
    if (u8* const resB = readPtr(self + 0x15cu); resB != nullptr) {
        callVoid(0x0308e6d4u, resB);
        writeU32(self + 0x15cu, 0u);
    }
    if (u8* const resC = readPtr(self + 0x16cu); resC != nullptr) {
        callVoid(0x0308e6d4u, resC);
        writeU32(self + 0x16cu, 0u);
    }
    if (u8* const subA = readPtr(self + 0x178u); subA != nullptr) {
        vcallAt<void>(subA, 0x00u, 0x0cu, 3u);
        writeU32(self + 0x178u, 0u);
    }
    if (u8* const subB = readPtr(self + 0x17cu); subB != nullptr) {
        callVoid(0x030c75ecu, subB, 3u);
        writeU32(self + 0x17cu, 0u);
    }
    if (u8* const subC = readPtr(self + 0x174u); subC != nullptr) {
        vcallAt<void>(subC, 0x08u, 0x0cu, 3u);
        writeU32(self + 0x174u, 0u);
    }
    callVoid(0x030bb614u, self + 0x184u, 2u);
    callVoid(0x03c17590u, self + 0x04u, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void clearPauseMenuActorTargets_0307e218() {
    if (callS32(0x03070ebcu) == 0) {
        return;
    }
    u8* const screenA = getScreenAt(0x1du);
    ensureRttiInit(0x10492124u, 0x10492128u, 0x1025cca8u);
    if (screenA != nullptr && vcallAt<s32>(screenA, 0x0cu, 0x14u, guestPtr(0x10492128u)) != 0 &&
        screenA != nullptr) {
        callVoid(0x03a3fd18u, screenA);
    }
    u8* const screenB = getScreenAt(0x1eu);
    ensureRttiInit(0x104917e0u, 0x104917e4u, 0x1025cca8u);
    if (screenB != nullptr && vcallAt<s32>(screenB, 0x0cu, 0x14u, guestPtr(0x104917e4u)) != 0 &&
        screenB != nullptr) {
        callVoid(0x03a3fd18u, screenB);
    }
}

void setLinkedActorFlagPair_02c0e218(u8* query, u32 argA, u32 argB) {
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x101c0070u);
    callVoid(0x030e3a98u, query, 1u, safeStr.ptr()->data());
    u8* const actor = resolveLinkedActorPair(readPtr(query + 0x04u));
    if (actor != nullptr) {
        callVoid(0x02c0c5f4u, actor, argA, argB);
    }
}

f32 getLinkedActorFloatParam_02c0e34c(u8* query) {
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x101c0088u);
    callVoid(0x030e3a98u, query, 4u, safeStr.ptr()->data());
    u8* const actor = resolveLinkedActorPair(readPtr(query + 0x04u));
    if (actor != nullptr) {
        return readF32(actor + 0x1014u);
    }
    return readGuestF32(0x101c0084u);
}

u32 evaluateAmiiboOrSaveStatus_0306e31c(u8* nameObj, s32 mode, s32 condA, s32 condB) {
    u8* const mgr = readGuestPtr(0x1046ca84u);
    if (mgr != nullptr) {
        if (mode == 0) {
            vcallAt<void>(nameObj, 0x04u, 0x1cu);
            if (callS32(0x0310e844u, mgr, readU32(nameObj), 0x2cef9fdcu) != 0) {
                return 0xdu;
            }
        } else if (mode == 2) {
            vcallAt<void>(nameObj, 0x04u, 0x1cu);
            if (callS32(0x0310e844u, mgr, readU32(nameObj), 0xd7c5d3b2u) == 0) {
                return 0xdu;
            }
        }
    }
    if (condB != 0) {
        return 0xeu;
    }
    return (condA == 0) ? 0xcu : 0u;
}

void dispatchNamedActorItemAction_02c19ee0(u8* self, u32 itemKey, u32 actionArg) {
    u8* const mgr = readPtr(self + 0x3a0u);
    if (mgr == nullptr) {
        return;
    }
    u8* const nameObj = callPtr(0x02c1960cu);
    vcallAt<void>(nameObj, 0x04u, 0x1cu);
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), readU32(nameObj));
    u8* const list = callPtr(0x034bcbbcu, mgr, safeStr.ptr()->data());
    if (list == nullptr) {
        return;
    }
    u8* const item = callPtr(0x034a9a10u, list, itemKey);
    if (item == nullptr) {
        return;
    }
    u8* const entry = readPtr(item + 0x60u);
    ensureRttiInit(0x10486d48u, 0x10490b10u, 0x101c076cu);
    if (entry != nullptr && vcallAt<s32>(entry, 0x00u, 0x0cu, guestPtr(0x10490b10u)) != 0 &&
        entry != nullptr) {
        callVoid(0x034c1264u, mgr, item);
        callVoid(0x034874dcu, item, actionArg);
        writeU8(entry + 0x41u, 1u);
        writeS32(entry + 0x3cu, readS32(entry + 0x3cu) + 1);
    }
}

void applyLinkedActorCommand_02c0dfd0(u8* query, u32 cmdArg) {
    botw::GuestLocal<std::array<u8, 8>> safeStr;
    initSafeString(safeStr.ptr()->data(), 0x101c0044u);
    callVoid(0x030e3a98u, query, 1u, safeStr.ptr()->data());
    u8* const actor = resolveLinkedActorPair(readPtr(query + 0x04u));
    if (actor != nullptr) {
        callVoid(0x02c09344u, actor, cmdArg);
    }
}

void openLinkedActorPhotoOrInfo_02c0fde8(u8* self) {
    u8* actor = callPtr(0x02e5b520u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x60cu) == 0) {
        return;
    }
    actor = callPtr(0x0378af6cu, actor);
    ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x101c011cu);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 ||
        actor == nullptr) {
        return;
    }
    callVoid(0x02c0fb90u, self + 0x760u, 0x40000u);
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    writeU8(handleBuf.ptr()->data() + 0x00u, 0u);
    writeU32(handleBuf.ptr()->data() + 0x04u, 0u);
    callVoid(0x031f9dc0u, handleBuf.ptr()->data(), actor);
    writeU8(handleBuf.ptr()->data() + 0x08u, 0u);
    u8* const msgTarget = callPtr(0x030e3a9cu, handleBuf.ptr()->data());
    if (callS32(0x037d1664u) == 0) {
        callVoid(0x03c6fe5cu, msgTarget, self + 0x3e0u);
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
}

u32 isLinkedHorseControllable_02d3db14(u8* query) {
    u8* actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x101e28d4u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }
    ensureRttiInit(0x10486320u, 0x10486324u, 0x101e2954u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486324u)) == 0 ||
        actor == nullptr) {
        return 0u;
    }
    if (callS32(0x02d33cbcu, actor) == 0 && ((readU32(actor + 0x848u) >> 15u) & 1u) == 0u) {
        return 1u;
    }
    return 0u;
}

u32 getLinkedActorFieldName_030e525c(u8* query, u8* outStr, u8* keyStr) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x1027d3b0u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            vcallAt<void>(keyStr, 0x04u, 0x1cu);
            u8* const entry = callPtr(0x037a7f44u, actor, guestPtr(0x1027d5c8u), readU32(keyStr));
            if (entry != nullptr) {
                callVoid(0x034aaa48u, entry + 0x70u, outStr);
                return 1u;
            }
        }
    }
    u8* const fallback = callPtr(0x030e3a9cu, query);
    callVoid(0x03c6fe5cu, fallback, outStr);
    return 0u;
}

void resetMiniGameHudState_02f4eb14(u8* self) {
    if (readU8(self + 0x1cf1u) != 0u) {
        callVoid(0x0308921cu, 1, 1);
    }
    if (u8* const sub = readPtr(self + 0x1b78u); sub != nullptr) {
        callVoid(0x03a31b10u, sub, 0, 1);
    }
    writeU32(self + 0x1ce8u, 0u);
    callVoid(0x02e6dc50u, self + 0x1bb0u, 0);
    writeU8(self + 0x1cf1u, 0u);
    writeU32(self + 0x1cecu, 4u);
    if ((readU32(readGuestPtr(0x1046cd60u) + 0x78u) >> 8u) > 1u) {
        u8* const screen = getScreenAt(0x2au);
        ensureRttiInit(0x10486710u, 0x104917f0u, 0x1022d9a4u);
        if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x104917f0u)) != 0 &&
            screen != nullptr) {
            callVoid(0x02f6abe4u, screen);
        }
    }
}

void commitSaveSlotActorIcon_02ffb404(u8* self) {
    if (readPtr(self + 0x6cu) == nullptr || readPtr(self + 0x80u) == nullptr) {
        return;
    }
    callVoid(0x037e6bb0u, readPtr(self + 0x80u), 0);
    u8* const pane = readPtr(readPtr(self + 0x6cu) + 0x0cu);
    if (vcallAt<s32>(pane, 0x08u, 0x5cu, guestPtr(0x1024c264u), 1) == 0) {
        return;
    }
    u8* const saveMgr = callPtr(0x03c49cb0u);
    if (saveMgr == nullptr) {
        return;
    }
    u8* handleObj = callPtr(0x037e61a8u, readPtr(self + 0x80u));
    if (handleObj == nullptr) {
        return;
    }
    ensureRttiInit(0x10491978u, 0x1049197cu, 0x1024be68u);
    if (vcallAt<s32>(handleObj, 0x00u, 0x0cu, guestPtr(0x1049197cu)) == 0) {
        handleObj = nullptr;
    }
    u8* const sub = guestPtr(guestAddrOf(handleObj) + 0x20u);
    if (sub != nullptr) {
        callVoid(0x030c08e0u, readGuestPtr(0x1046c92cu));
        callVoid(0x03c49050u, readPtr(saveMgr + 0x0cu), sub);
        callVoid(0x030c0900u, readGuestPtr(0x1046c92cu));
    }
}

void getIndexedActorHandle_02d73784(u8* self, u8* outHandle, u32 idx) {
    u8* desc = self + 0x1d9cu;
    if (idx < 6u) {
        desc += idx * 0x0cu;
    }
    resolveHandleFromDescriptor(desc, outHandle, 0x101e4e08u);
}

u32 setScreenVisibilityFlag_0308a0c8(u32 idx, s32 visible) {
    if (idx >= 7u) {
        return 0u;
    }
    const u8 screenId = readGuestU8(0x1025e1d8u + idx);
    callVoid(0x03080a14u, 0x37u, 0u);
    u8* const screen = getScreenAt(0x37u);
    ensureRttiInit(0x104921e0u, 0x104921e4u, 0x1025d908u);
    if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x104921e4u)) != 0 &&
        screen != nullptr) {
        callVoid(0x03030af4u, screen, static_cast<u32>(screenId), visible != 0 ? 1u : 0u);
        return 1u;
    }
    return 0u;
}

void finishGaugeChallenge_02f2c588(u8* self) {
    if (readF32(readPtr(self + 0xa4u) + 0x0cu) != readGuestF32(0x10228964u)) {
        callVoid(0x02f2d894u, self + 0xacu);
    }
    if (callS32(0x02f2bfccu, self) != 0 && callS32(0x03602b28u, self, 2) != 0) {
        u8* const screen = getScreenAt(0x2au);
        ensureRttiInit(0x10486710u, 0x104917f0u, 0x10228854u);
        if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x104917f0u)) != 0 &&
            screen != nullptr) {
            callVoid(0x03605d1cu, screen);
        }
        callVoid(0x03a265b4u, readPtr(self + 0x20cu), 0);
        callVoid(0x02eaa5b8u, readGuestPtr(0x104698f8u), 1);
    }
}

void destroyPouchScreen_02f99248(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x10u, 0x1023a5fcu);
    writeU32(self + 0x0cu, 0x1023a12cu);
    writeU32(self + 0xa4u, 0x1023a624u);
    writeU32(self + 0xa8u, 0x1023a60cu);
    if (u8* const resA = readPtr(self + 0x1b94u); resA != nullptr) {
        u8* const mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(mgr, 0x0cu, 0x3cu, resA);
        writeU32(self + 0x1b90u, 0u);
        writeU32(self + 0x1b94u, 0u);
    }
    if (u8* const resB = readPtr(self + 0x1b9cu); resB != nullptr) {
        u8* const mgr = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(mgr, 0x0cu, 0x3cu, resB);
        writeU32(self + 0x1b98u, 0u);
        writeU32(self + 0x1b9cu, 0u);
    }
    callVoid(0x03008534u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 invokeLinkedActorSubAction_030e7324(u8* query, u32 subKey, u32 argA, u32 argB, u32 argC) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x1027d3b0u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> safeStr;
            initSafeString(safeStr.ptr()->data(), 0x1027d640u);
            u8* const nextQuery = callPtr(0x030e3a98u, query, 1u, safeStr.ptr()->data());
            initSafeString(safeStr.ptr()->data(), 0x1027d640u);
            callVoid(0x030e3a98u, nextQuery, 2u, safeStr.ptr()->data());
            u8* const subObj = callPtr(0x0339bf18u, actor, subKey);
            if (subObj != nullptr) {
                return callU32(0x03170994u, subObj, argA, argB, argC);
            }
        }
    }
    return 0u;
}

void getGlobalActorHandle_02e5b5a8(u8* outHandle) {
    u8* const desc = readGuestPtr(0x10463f38u);
    if (desc != nullptr) {
        resolveHandleFromDescriptor(desc + 0x34u, outHandle, 0x102161d8u);
    }
}

u32 openUiScreenWithParam_030770b4(u32 param, u8* outScreenPtr) {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    callVoid(0x03080a14u, 8u, 0u);
    u8* const screen = getScreenAt(8u);
    ensureRttiInit(0x104920f8u, 0x104920fcu, 0x1025cca8u);
    if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x104920fcu)) != 0 &&
        screen != nullptr) {
        if (outScreenPtr != nullptr) {
            writePtr(outScreenPtr, screen);
        }
        return callU32(0x02fd6504u, screen, param, 0u);
    }
    return 0u;
}

void openGameOverScreen_02feec00(u8* self, s32 enableExtra) {
    if (readU8(self + 0x1b88u) != 0u) {
        return;
    }
    writeU8(self + 0x1b88u, 1u);
    writeU32(self + 0x1b74u, readU32(self + 0x1db8u));
    callVoid(0x02fedd94u, self);
    u8* const screen = getScreenAt(0x2fu);
    ensureRttiInit(0x1049175cu, 0x10491760u, 0x1024ac64u);
    if (screen != nullptr && vcallAt<s32>(screen, 0x0cu, 0x14u, guestPtr(0x10491760u)) != 0 &&
        screen != nullptr) {
        callVoid(0x02fe3438u, screen);
        callVoid(0x02fe37f0u, screen, 0);
        if (enableExtra != 0) {
            callVoid(0x02fe3f64u, screen, 1);
        }
    }
    if (u8* const sub = readGuestPtr(0x10467bfcu); sub != nullptr) {
        callVoid(0x02e320d8u, sub, 1);
    }
}

void setGaugeBarCount_02e71300(u8* self, s32 count) {
    u8* const pane = readPtr(self + 0x08u);
    if (pane == nullptr) {
        return;
    }
    if (readS32(self + 0x14u) > 0) {
        count = static_cast<s32>(static_cast<f32>(count) + readGuestF32(0x10217848u));
    }
    if (count < 0) {
        const f32 scaled = 0.0f * readF32(self + 0x10u);
        vcallAt<void>(pane, 0x14u, 0xbcu, scaled);
        return;
    }
    if (count > 20) {
        count = 20;
    }
    const f32 scaled = static_cast<f32>(count) * readF32(self + 0x10u);
    vcallAt<void>(pane, 0x14u, 0xbcu, scaled);
}

void updateTitleOrLoadWaitState_02f47cf8(u8* self) {
    if (readU8(self + 0x2374u) != 0u) {
        if (readU8(self + 0x2375u) == 0u) {
            const s32 ready = callS32(0x02e25ab0u, readGuestPtr(0x10467bccu), 0);
            writeU8(self + 0x2375u, static_cast<u8>(ready));
            if (ready == 0) {
                vcallAt<void>(readPtr(self + 0x1b6cu), 0x14u, 0xccu);
                goto check_counter;
            }
        }
        vcallAt<void>(readPtr(self + 0x1b6cu), 0x14u, 0xb4u, 0u, readGuestF32(0x1022d0a0u));
        callVoid(0x02f47a0cu, self);
        writeU8(self + 0x2374u, 0u);
    }

check_counter:
    s32 counter = readS32(self + 0x1becu);
    if (readF32(readPtr(self + 0x1b6cu) + 0x2cu) == readGuestF32(0x1022d070u)) {
        counter += 1;
        writeS32(self + 0x1becu, counter);
    }
    if (counter == 3) {
        writeU32(self + 0x84u, 0u);
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10531f7cu));
    }
}

u32 getLinkedActorStateA_02c0dcb8(u8* query) {
    u8* const actor = resolveLinkedActorPair(readPtr(query + 0x04u));
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x02c09cacu, actor);
}

u32 getLinkedActorStateB_02c0dec8(u8* query) {
    u8* const actor = resolveLinkedActorPair(readPtr(query + 0x04u));
    if (actor == nullptr) {
        return 0u;
    }
    return callU32(0x02c05774u, actor);
}

bool resolveLinkedActorHandle_030e2e4c(u8* query, u8* outHandle) {
    u8* actor = readPtr(query + 0x04u);
    if (actor != nullptr) {
        ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x1027d3b0u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
            actor = callPtr(0x0378af6cu, actor);
            ensureRttiInit(0x10485cd8u, 0x10485cdcu, 0x1027d3b0u);
            if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, outHandle, actor);
            return readPtr(outHandle + 0x04u) != nullptr;
        }
    }
    return false;
}

u32 checkActorMessageName_02b88030(u8* self, u8* msgObj) {
    ensureRttiInit(0x104865b4u, 0x10486c48u, 0x101b1138u);
    if (msgObj == nullptr || vcallAt<s32>(msgObj, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0 ||
        msgObj == nullptr) {
        return 0u;
    }
    if (callS32(0x02b76104u, readPtr(self + 0x14u), msgObj + 0x04u, -1) != 0) {
        botw::GuestLocal<std::array<u8, 8>> safeStr;
        initSafeString(safeStr.ptr()->data(), 0x101b1148u);
        if (callS32(0x02b722a4u, msgObj + 0x04u, safeStr.ptr()->data()) != 0) {
            return 1u;
        }
    }
    return 0u;
}

void getActorSlotHandle_02e2985c(u8* self, u8* outHandle) {
    if (outHandle != nullptr) {
        resolveHandleFromDescriptor(self + 0x88u, outHandle, 0x10212d0cu);
    }
}

} // namespace uking::ui

BOTW_EXPORT(0x030c67ec, &uking::ui::destroyUiResourceBase_030c67ec);
BOTW_EXPORT(0x0307e218, &uking::ui::clearPauseMenuActorTargets_0307e218);
BOTW_EXPORT(0x02c0e218, &uking::ui::setLinkedActorFlagPair_02c0e218);
BOTW_EXPORT(0x02c0e34c, &uking::ui::getLinkedActorFloatParam_02c0e34c);
BOTW_EXPORT(0x0306e31c, &uking::ui::evaluateAmiiboOrSaveStatus_0306e31c);
BOTW_EXPORT(0x02c19ee0, &uking::ui::dispatchNamedActorItemAction_02c19ee0);
BOTW_EXPORT(0x02c0dfd0, &uking::ui::applyLinkedActorCommand_02c0dfd0);
BOTW_EXPORT(0x02c0fde8, &uking::ui::openLinkedActorPhotoOrInfo_02c0fde8);
BOTW_EXPORT(0x02d3db14, &uking::ui::isLinkedHorseControllable_02d3db14);
BOTW_EXPORT(0x030e525c, &uking::ui::getLinkedActorFieldName_030e525c);
BOTW_EXPORT(0x02f4eb14, &uking::ui::resetMiniGameHudState_02f4eb14);
BOTW_EXPORT(0x02ffb404, &uking::ui::commitSaveSlotActorIcon_02ffb404);
BOTW_EXPORT(0x02d73784, &uking::ui::getIndexedActorHandle_02d73784);
BOTW_EXPORT(0x0308a0c8, &uking::ui::setScreenVisibilityFlag_0308a0c8);
BOTW_EXPORT(0x02f2c588, &uking::ui::finishGaugeChallenge_02f2c588);
BOTW_EXPORT(0x02f99248, &uking::ui::destroyPouchScreen_02f99248);
BOTW_EXPORT(0x030e7324, &uking::ui::invokeLinkedActorSubAction_030e7324);
BOTW_EXPORT(0x02e5b5a8, &uking::ui::getGlobalActorHandle_02e5b5a8);
BOTW_EXPORT(0x030770b4, &uking::ui::openUiScreenWithParam_030770b4);
BOTW_EXPORT(0x02feec00, &uking::ui::openGameOverScreen_02feec00);
BOTW_EXPORT(0x02e71300, &uking::ui::setGaugeBarCount_02e71300);
BOTW_EXPORT(0x02f47cf8, &uking::ui::updateTitleOrLoadWaitState_02f47cf8);
BOTW_EXPORT(0x02c0dcb8, &uking::ui::getLinkedActorStateA_02c0dcb8);
BOTW_EXPORT(0x02c0dec8, &uking::ui::getLinkedActorStateB_02c0dec8);
BOTW_EXPORT(0x030e2e4c, &uking::ui::resolveLinkedActorHandle_030e2e4c);
BOTW_EXPORT(0x02b88030, &uking::ui::checkActorMessageName_02b88030);
BOTW_EXPORT(0x02e2985c, &uking::ui::getActorSlotHandle_02e2985c);
