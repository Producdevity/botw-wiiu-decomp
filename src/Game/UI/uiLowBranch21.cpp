#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;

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

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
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

[[maybe_unused]] inline u8* getCheckedSystemWindow(u32 idx, u32 flagAddr, u32 slotAddr,
                                                   u32 strAddr) {
    u8* win = getSystemWindowAt(readGuestPtr(0x1047e650u), idx);
    ensureRttiInit(flagAddr, slotAddr, strAddr);
    if (win == nullptr || vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(slotAddr)) == 0) {
        return nullptr;
    }
    return win;
}

[[maybe_unused]] inline u8* resolveActorFromQuery(u8* query, u32 rttiStrAddr) {
    u8* actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return nullptr;
    }
    ensureActorLinkRtti(rttiStrAddr);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return nullptr;
    }
    return actor;
}

[[maybe_unused]] inline u8* resolveTypedActorFromQuery(u8* query) {
    u8* actor = resolveActorFromQuery(query, 0x101e28d4u);
    ensureRttiInit(0x10486320u, 0x10486324u, 0x101e2954u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486324u)) == 0) {
        return nullptr;
    }
    return actor;
}

} // namespace

namespace uking::ui {

s32 compareActorEntryOrder_02ec11c8(u8* lhs, u8* rhs, u32 ctx) {
    const s32 lhsPrio = callS32(0x02ec0fc8u, lhs, ctx);
    const s32 rhsPrio = callS32(0x02ec0fc8u, rhs, ctx);
    if (lhsPrio < rhsPrio) {
        return -1;
    }
    if (lhsPrio <= rhsPrio) {
        botw::GuestLocal<std::array<u8, 8>> tempStr;
        vcallAt<void>(lhs + 0x18u, 0x04u, 0x1cu);
        initSafeString(tempStr.ptr()->data(), readU32(lhs + 0x18u));
        const s32 lhsKey = callS32(0x03085a40u, tempStr.ptr()->data());

        vcallAt<void>(rhs + 0x18u, 0x04u, 0x1cu);
        initSafeString(tempStr.ptr()->data(), readU32(rhs + 0x18u));
        const s32 rhsKey = callS32(0x03085a40u, tempStr.ptr()->data());

        if (rhsKey < lhsKey) {
            return -1;
        }
        if (rhsKey <= lhsKey) {
            return callS32(0x02ec09e8u, lhs, rhs, ctx);
        }
    }
    return 1;
}

void getActorBoundingCenter_030e4160(u8* query, u8* outVec3) {
    if (outVec3 == nullptr) {
        return;
    }

    u8* const actor = resolveActorFromQuery(query, 0x1027d3b0u);
    if (actor != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        initSafeString(keyStr.ptr()->data(), 0x1027d4a8u);
        callVoid(0x030e3a98u, query, 1u, keyStr.ptr()->data());
        writeU32(outVec3 + 0x00u, readU32(actor + 0x2c8u));
        writeU32(outVec3 + 0x04u, readU32(actor + 0x2ccu));
        writeU32(outVec3 + 0x08u, readU32(actor + 0x2d0u));
        return;
    }

    writeU32(outVec3 + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(outVec3 + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(outVec3 + 0x08u, readGuestU32(0x10549dd8u));
}

s32 queryFileSizeOrRange_0309617c(u8* self, u8* req) {
    u8* const device = readPtr(self + 0x54u);
    if (device == nullptr) {
        return 0;
    }
    if (readU32(req + 0x08u) != 0u || readU32(req + 0x10u) != 0u) {
        return callS32(0x03097e3cu, self, req);
    }

    botw::GuestLocal<std::array<u8, 8>> outInfo;
    writeU32(outInfo.ptr()->data() + 0x00u, 0u);
    writeU32(outInfo.ptr()->data() + 0x04u, 0u);
    const s32 ok = vcallAt<s32>(device, 0x00u, 0x34u, req, outInfo.ptr()->data());
    if (ok == 0) {
        return 0;
    }

    const u32 fileSize = readU32(outInfo.ptr()->data() + 0x04u);
    const u32 align = readU32(req + 0x18u);
    if (align == 0u) {
        writeU32(req + 0x24u, fileSize);
        writeU8(req + 0x2cu, 0u);
        writeU32(req + 0x28u, fileSize);
    } else {
        if (fileSize != (fileSize / align) * align) {
            return 0;
        }
        writeU32(req + 0x24u, fileSize);
        writeU32(req + 0x28u, fileSize);
        writeU8(req + 0x2cu, 0u);
    }
    return ok;
}

u32 applySubScreenPauseState_02e33b58(u8* self) {
    callVoid(0x03071f14u);
    callVoid(0x03046fc4u);
    if (readGuestU32(0x1047c348u) != 0u) {
        u8* const mgr = readGuestPtr(0x1047ec78u);
        u8* entries = readPtr(mgr + 0x24u);
        if (readU32(mgr + 0x20u) > 1u) {
            entries += 4u;
        }
        u8* const win = readPtr(entries);
        ensureRttiInit(0x10490b3cu, 0x10490b40u, 0x10213580u);
        if (win != nullptr && vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x10490b40u)) != 0) {
            const u16 flags = readU16(win + 0x50u);
            writeU8(self + 0x04u, static_cast<u8>(flags & 1u));
            callVoid(0x0340a28cu, readGuestPtr(0x1046f428u), win, 1u);
        }
    }
    u8* const flagObj = readGuestPtr(0x1046fefcu);
    if (flagObj != nullptr) {
        writeU8(flagObj + 0x18u, 1u);
    }
    return 1u;
}

u32 isSpecialTargetActor_02b67054(u8* actor, s32 allowExtraType) {
    ensureRttiInit(0x104867bcu, 0x104867b8u, 0x101aff28u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104867b8u)) == 0) {
        return 0u;
    }
    const s32 kind = callS32(0x0294ee18u, actor);
    const s32 active = callS32(0x0339695cu, actor);
    if (active != 0 && (kind == 2 || kind == 5 || (allowExtraType != 0 && kind == 3))) {
        return 1u;
    }
    return 0u;
}

void logFormattedTag_03083874(u8* tagSafeStr, u32 extraArg) {
    botw::GuestLocal<std::array<u8, 8>> strA;
    botw::GuestLocal<std::array<u8, 8>> strB;
    botw::GuestLocal<std::array<u8, 268>> fixedBuf;

    initSafeString(strA.ptr()->data(), 0x1025ddacu);
    initSafeString(strB.ptr()->data(), 0x1025dd90u);

    u8* const bufBase = fixedBuf.ptr()->data();
    writePtr(bufBase + 0x00u, bufBase + 0x0cu);
    writeU32(bufBase + 0x04u, kFixedSafeStringVtblAddr);
    writeU32(bufBase + 0x08u, 256u);
    callVoid(0x030b0fbcu, bufBase);
    writeU8(readPtr(bufBase + 0x00u), readGuestU8(0x10263a00u));
    writeU32(bufBase + 0x04u, 0x1025d7d0u);

    vcallAt<void>(strA.ptr()->data(), 0x04u, 0x1cu);
    u8* const strACStr = readPtr(strA.ptr()->data() + 0x00u);
    vcallAt<void>(tagSafeStr, 0x04u, 0x1cu);
    u8* const tagCStr = readPtr(tagSafeStr + 0x00u);

    callVoid(0x030b0e10u, bufBase, guestPtr(0x1025dd88u), strACStr, tagCStr);
    callVoid(0x03082c70u, strB.ptr()->data(), bufBase, extraArg);
}

void initScreenPanes_02f17934(u8* self) {
    writePtr(self + 0xa4u, callPtr(0x03602a98u, self, 0x4du));
    writePtr(self + 0xa8u, callPtr(0x03602a98u, self, 0x4eu));
    writePtr(self + 0xacu, callPtr(0x03602a98u, self, 0x4fu));
    writePtr(self + 0xb0u, callPtr(0x03602a98u, self, 0x50u));
    writePtr(self + 0xb4u, callPtr(0x03602a98u, self, 0x51u));
    writePtr(self + 0xb8u, callPtr(0x03602a98u, self, 0x52u));

    u8* const pane50 = readPtr(self + 0xb0u);
    if (pane50 != nullptr) {
        u8* const objA = callPtr(0x03a2fe80u, readPtr(pane50 + 0x0cu), guestPtr(0x10224c98u), 0u);
        writePtr(self + 0xe4u, objA);
        if (objA != nullptr) {
            vcallAt<void>(objA, 0x14u, 0xccu);
        }
    }

    if (readPtr(self + 0xb4u) != nullptr) {
        u8* const objB = callPtr(0x03a2fe80u, readPtr(self + 0x0cu), guestPtr(0x10224c9cu), 1u);
        writePtr(self + 0xe8u, objB);
        if (objB != nullptr) {
            vcallAt<void>(objB, 0x14u, 0xd4u);
        }
    }
}

void destroyScreenObject_02de4548(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x248u, 0x101ee620u);
    writeU32(self + 0x24cu, 0x101ee648u);
    if (((readU32(self + 0x28cu) >> 1) & 1u) != 0u) {
        callVoid(0x02de445cu, self);
    }

    u8* const subA = readPtr(self + 0x284u);
    if (subA != nullptr) {
        vcallAt<void>(subA, 0x30u, 0x0cu, 3u);
    }
    u8* const subB = readPtr(self + 0x298u);
    writeU32(self + 0x284u, 0u);
    if (subB != nullptr) {
        vcallAt<void>(subB, 0x50u, 0x1cu, 3u);
    }
    writeU32(self + 0x298u, 0u);

    if (guestAddrOf(self) + 0x254u != 0u) {
        writeU32(self + 0x27cu, 0x101ee564u);
        u8* const subC = readPtr(self + 0x258u);
        if (subC != nullptr) {
            callVoid(0x03096af8u, subC, self + 0x254u);
        }
    }

    callVoid(0x02e387ccu, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 isActorFlagBit18Set_02d3e440(u8* query) {
    u8* const actor = resolveTypedActorFromQuery(query);
    if (actor == nullptr) {
        return 0u;
    }
    return (readU32(actor + 0x8dcu) >> 18) & 1u;
}

void setActorDisplayMode_02b54a58(u8* actor, s32 mode) {
    ensureRttiInit(0x10488d50u, 0x1048a3b0u, 0x101af3a0u);
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048a3b0u)) != 0) {
        writeU32(actor + 0xe8cu, static_cast<u32>(mode));
    }
    if (mode == 0) {
        callVoid(0x02b5448cu, actor);
        return;
    }
    if (mode == 1) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        initSafeString(keyStr.ptr()->data(), 0x101af3f0u);
        callVoid(0x02b54564u, actor, keyStr.ptr()->data());
    }
}

u32 openWindowWithItem_03073660(u32 itemArg) {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    u8* const win = getCheckedSystemWindow(0x0cu, 0x10492084u, 0x10492088u, 0x1025cca8u);
    if (win != nullptr && callS32(0x02f93a0cu, win, itemArg) != 0) {
        callVoid(0x03058b60u, readGuestPtr(0x1046bdd8u), 3u);
        return 1u;
    }
    return 0u;
}

u32 isSystemWindow49InState_030756b4(u32 state) {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    u8* const win = getCheckedSystemWindow(0x49u, 0x1048676cu, 0x10492058u, 0x1025cca8u);
    if (win != nullptr && readS32(win + 0x1b90u) == 2 && readU32(win + 0x1bbcu) == state) {
        return 1u;
    }
    return 0u;
}

void formatActorPairString_02bb6634(u8* self, u8* outStr) {
    u8* const target = callPtr(0x02c036e4u, self + 0x10u);
    if (target == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 140>> strA;
    botw::GuestLocal<std::array<u8, 140>> strB;

    u8* const bufA = strA.ptr()->data();
    writePtr(bufA + 0x00u, bufA + 0x0cu);
    writeU32(bufA + 0x04u, kFixedSafeStringVtblAddr);
    writeU32(bufA + 0x08u, 128u);
    callVoid(0x030b0fbcu, bufA);

    const u8 emptyChar = readGuestU8(0x10263a00u);
    writeU8(readPtr(bufA + 0x00u), emptyChar);
    writeU32(bufA + 0x04u, 0x101b6d58u);

    u8* const bufB = strB.ptr()->data();
    writePtr(bufB + 0x00u, bufB + 0x0cu);
    writeU32(bufB + 0x04u, kFixedSafeStringVtblAddr);
    writeU32(bufB + 0x08u, 128u);
    callVoid(0x030b0fbcu, bufB);
    writeU8(readPtr(bufB + 0x00u), emptyChar);
    writeU32(bufB + 0x04u, 0x101b6d58u);

    callVoid(0x031f6aa0u, target, bufA, bufB);
    vcallAt<void>(bufA, 0x04u, 0x1cu);
    u8* const cstrA = readPtr(bufA + 0x00u);
    vcallAt<void>(bufB, 0x04u, 0x1cu);
    u8* const cstrB = readPtr(bufB + 0x00u);

    callVoid(0x030b0f34u, outStr, guestPtr(0x101b6e04u), cstrA, cstrB);
}

void recordActorEncounter_02b6acfc(u8* actor) {
    u8* const mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr || actor == nullptr || callS32(0x03394870u, actor, 0x0c6690b5u) != 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> nameStr;
    initSafeString(nameStr.ptr()->data(), readU32(actor + 0x04u));
    callVoid(0x0339c4b4u, nameStr.ptr()->data(), actor);
    vcallAt<void>(nameStr.ptr()->data(), 0x04u, 0x1cu);

    botw::GuestLocal<std::array<u8, 140>> keyBuf;
    callVoid(0x02b7c6dcu, keyBuf.ptr()->data(), guestPtr(0x101b0310u),
             readPtr(nameStr.ptr()->data() + 0x00u));

    botw::GuestLocal<botw::be<s32>> outCount;
    *outCount.ptr() = 0;
    u8* const flagTable = readPtr(mgr + 0x710u);
    const s32 ok = callS32(0x0320fadcu, readPtr(flagTable), outCount.ptr(), keyBuf.ptr()->data(),
                           static_cast<u32>(readU8(mgr + 0x714u)), 1u);
    if (ok != 0 && static_cast<s32>(*outCount.ptr()) < 10) {
        callVoid(0x03204a14u, mgr, 1u, keyBuf.ptr()->data());
    }
}

void notifyActorEventFlag25_02d62650(u8* actor) {
    const u32 flags = readU32(actor + 0x83cu);
    if (((flags >> 25) & 1u) != 0u) {
        return;
    }
    writeU32(actor + 0x83cu, flags | 0x02000000u);

    const u32 key = callU32(0x02c19610u);
    u8* const holder = callPtr(0x034bcbbcu, readPtr(actor + 0x3a0u), key);
    if (holder == nullptr) {
        return;
    }

    u8* target = nullptr;
    if (readU32(holder + 0x0cu) != 0u) {
        target = readPtr(readPtr(holder + 0x14u));
    }
    ensureRttiInit(0x10486e54u, 0x104893bcu, 0x101e4f38u);
    if (target != nullptr && vcallAt<s32>(target, 0x0cu, 0x14u, guestPtr(0x104893bcu)) != 0) {
        botw::GuestLocal<std::array<u8, 12>> vec;
        const u32 xBits = readGuestU32(0x101e5360u);
        const u32 yBits = readGuestU32(0x101e5688u);
        writeU32(vec.ptr()->data() + 0x00u, xBits);
        writeU32(vec.ptr()->data() + 0x04u, yBits);
        writeU32(vec.ptr()->data() + 0x08u, xBits);
        callVoid(0x03491a88u, target, guestPtr(0x10549dd0u), vec.ptr()->data());
    }
}

void triggerScreenActionOrClose_02f17840(u8* self) {
    u8* const win = getCheckedSystemWindow(0x3au, 0x104916ecu, 0x10491e9cu, 0x10224958u);
    if (win != nullptr && callS32(0x03a3e4dcu, win) == 0) {
        if (callS32(0x03037eacu) == 0) {
            callVoid(0x02c3630cu, 1u, 1u);
        }
        return;
    }
    callVoid(0x03625e5cu, self + 0x40u, guestPtr(0x1052ed2cu));
}

u32 checkActorMessageSupported_02b8d0e0(u8* self, u8* msg) {
    (void)self;
    ensureRttiInit(0x104865b4u, 0x10486c48u, 0x101b1a44u);
    if (msg == nullptr || vcallAt<s32>(msg, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0) {
        return 0u;
    }
    u8* const handle = msg + 0x04u;
    if (callS32(0x0378da88u, handle) == 0) {
        return 0u;
    }
    if (callS32(0x033988c0u, handle) != 0 &&
        (callS32(0x033969b8u, handle) != 0 || callS32(0x0339843cu, handle) != 0)) {
        return 1u;
    }
    return 0u;
}

void updateFocusOverlayState_02ed9658(u8* self) {
    writeU8(self + 0x48u, 0u);
    u8* const win = readPtr(self + 0x08u);
    ensureRttiInit(0x10486630u, 0x10491884u, 0x1021e60cu);
    if (win == nullptr || vcallAt<s32>(win, 0x3cu, 0x0cu, guestPtr(0x10491884u)) == 0) {
        return;
    }

    if (callS32(0x02e9bca0u, readGuestPtr(0x104698f8u)) != 0) {
        writeU32(self + 0x2cu, 0u);
    } else {
        const s32 state = readS32(self + 0x2cu);
        if (state == 0) {
            if (callS32(0x02e9bcccu, win) != 0) {
                writeU32(self + 0x2cu, 1u);
            }
        } else if (state == 1 && readU32(win + 0x64u) == 0u) {
            writeU32(self + 0x2cu, 0u);
        }
    }
    callVoid(0x02ed66e4u, self);
}

void applyShopOwnerMessages_02fc532c(u8* self) {
    u8* const actor = callPtr(0x03089ab0u, 0u);
    if (actor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    botw::GuestLocal<botw::be<u32>> msgIdA;
    botw::GuestLocal<botw::be<u32>> msgIdB;

    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU8(handle + 0x08u, 0u);
    writeU32(handle + 0x04u, 0u);

    if (vcallAt<s32>(actor, 0xe8u, 0xa4cu, handle) != 0) {
        *msgIdA.ptr() = 0x0800007bu;
        const u32 targetId = callU32(0x030e0414u, handle);
        callVoid(0x03626870u, self + 0x118u, targetId, msgIdA.ptr(), 0u, 0u);
    }
    if (vcallAt<s32>(actor, 0xe8u, 0xa54u, handle) != 0) {
        *msgIdB.ptr() = 0x0800007bu;
        const u32 targetId = callU32(0x030e0414u, handle);
        callVoid(0x03626870u, self + 0x118u, targetId, msgIdB.ptr(), 0u, 0u);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

f32 getActorParamFloat_030e4a30(u8* query) {
    u8* const actor = resolveActorFromQuery(query, 0x1027d3b0u);
    if (actor != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStr;
        initSafeString(keyStr.ptr()->data(), 0x1027d51cu);
        callVoid(0x030e3a98u, query, 1u, keyStr.ptr()->data());
        u8* const sub = vcallAt<u8*>(actor, 0xe8u, 0x30cu);
        if (sub != nullptr) {
            return readF32(sub + 0x20u);
        }
    }
    return readGuestF32(0x1027d3d0u);
}

void closeReadyOverlayPane_02ed8898(u8* self) {
    u8* const parent = readPtr(self + 0x04u);
    if (parent == nullptr || readU8(self + 0x14u) != 0u) {
        return;
    }
    u8* const pane = readPtr(self + 0x08u);
    if (pane == nullptr || readU32(pane + 0x00u) == 0u) {
        return;
    }
    const s32 idx = readS32(pane + 0x30u);
    if (idx < 0) {
        return;
    }

    const u32 uIdx = static_cast<u32>(idx);
    u8* flagA = readPtr(parent + 0x164u);
    if (uIdx < readU32(parent + 0x160u)) {
        flagA += uIdx;
    }
    if (readU8(flagA) != 0u) {
        return;
    }

    u8* flagB = readPtr(parent + 0x164u);
    if (uIdx < readU32(parent + 0x160u)) {
        flagB += uIdx;
    }
    if (readU8(flagB) != 0u) {
        return;
    }

    u8* const mgr = readGuestPtr(0x104698f8u);
    u8* const active = callPtr(0x02e9257cu, mgr);
    if (active != nullptr) {
        callVoid(0x02e925bcu, readGuestPtr(0x104698f8u), active);
    }
    u8* const curPane = readPtr(self + 0x08u);
    vcallAt<void>(curPane, 0x3cu, 0xc4u, 0u);
    vcallAt<void>(readPtr(self + 0x08u), 0x3cu, 0xb4u);
}

u32 checkActorStateOrFlag_030e916c(u8* query, s32 useFlag, u32 subArg) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }
    ensureRttiInit(0x10487028u, 0x10487024u, 0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10487024u)) == 0) {
        return 0u;
    }
    if (useFlag == 0) {
        return callU32(0x0311f618u, actor, subArg);
    }
    return (readU16(actor + 0x124u) >> 3) & 1u;
}

u32 lookupSaveFlagValue_0308747c(u8* keySafeStr) {
    u8* const stateObj = readGuestPtr(0x10469978u);
    u8* const mgr = readGuestPtr(0x1046ca84u);
    if (stateObj != nullptr && mgr != nullptr) {
        const s32 mode = callS32(0x02eae914u, keySafeStr, 0u);
        if (mode < 4 && mode != 2) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf;
            callVoid(0x0396bd98u, handleBuf.ptr()->data());
            vcallAt<void>(keySafeStr, 0x04u, 0x1cu);
            if (callS32(0x0310e564u, readGuestPtr(0x1046ca84u), handleBuf.ptr()->data(),
                        readPtr(keySafeStr + 0x00u), 1u) != 0 &&
                callS32(0x0310e678u, mgr, handleBuf.ptr()->data(), 0xdf7c57f6u) == 0) {
                return callU32(0x0310ef6cu, handleBuf.ptr()->data());
            }
        }
    }
    return 0u;
}

void destroyResourceHolder_02f3556c(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    u8* target = nullptr;
    callVoid(0x030bb668u, self + 0xc0u);
    if (guestAddrOf(self) + 0xfcu != 0u) {
        target = readPtr(self + 0x288u);
    }
    callVoid(0x030bb69cu, self + 0xc0u);

    if (target != nullptr && callS32(0x036295e4u, target) != 0) {
        callVoid(0x0362951cu, target);
    }

    if (readPtr(self + 0x0cu) != nullptr) {
        callVoid(0x037e5f68u, readPtr(self + 0x0cu));
        u8* const sub = readPtr(self + 0x0cu);
        if (sub != nullptr) {
            vcallAt<void>(sub, 0x2cu, 0x1cu, 3u);
        }
        writeU32(self + 0x0cu, 0u);
    }

    callVoid(0x02f35494u, self + 0xfcu, 2u);
    callVoid(0x030bb614u, self + 0xc0u, 2u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 isShopOrAlertActive_02f5d864(u8* self) {
    u8* const win = getCheckedSystemWindow(0x3eu, 0x10491e58u, 0x10491e54u, 0x1022f5d0u);
    if (win != nullptr) {
        return 1u;
    }
    u8* const sub = readPtr(self + 0x1b6cu);
    if (sub != nullptr && callS32(0x02f2bfccu, sub) != 0) {
        return 1u;
    }
    if (callS32(0x02f5d824u, self) != 0) {
        return 1u;
    }
    return 0u;
}

u32 dispatchDialogMessage_02ddf744(u32 senderId, u8* titleSafeStr, u8* bodySafeStr, u8 flagA,
                                   u8 flagB) {
    u8* const mgr = readGuestPtr(0x1046d3acu);
    if (mgr == nullptr) {
        return 0u;
    }

    vcallAt<void>(titleSafeStr, 0x04u, 0x1cu);
    u8* const titleCStr = readPtr(titleSafeStr + 0x00u);
    vcallAt<void>(bodySafeStr, 0x04u, 0x1cu);
    u8* const bodyCStr = readPtr(bodySafeStr + 0x00u);

    botw::GuestLocal<std::array<u8, 0x158>> msgBuf;
    u8* const base = msgBuf.ptr()->data();
    u8* const innerStr = base + 0x40u;

    callVoid(0x031cf5fcu, innerStr, titleCStr, bodyCStr, guestPtr(0x101edf01u));
    writeU8(innerStr + 0x05u, flagB);
    writeU8(base + 0x31u, flagA);
    writeU8(base + 0x32u, 0u);
    writePtr(base + 0x34u, innerStr);
    writeU8(innerStr + 0x07u, flagB);
    writeU32(base + 0x3cu, senderId);
    writeU8(base + 0x30u, 0u);
    writeU8(base + 0x33u, 0u);
    writeU32(base + 0x38u, 0u);

    const u32 result = callU32(0x031ca008u, mgr, base);
    callVoid(0x031cf8d0u, innerStr, 2u);
    return result;
}

u32 loadAndOpenResource_030ff998(u8* self, u32 arg) {
    botw::GuestLocal<std::array<u8, 8>> scopeName;
    botw::GuestLocal<std::array<u8, 0x548>> scopeWork;
    botw::GuestLocal<std::array<u8, 1100>> bufA;
    botw::GuestLocal<std::array<u8, 324>> bufB;

    writeU32(scopeWork.ptr()->data() + 0x544u, 0u);
    writeU32(bufB.ptr()->data() + 320u, 0u);

    u8* const mgr = readGuestPtr(0x1047c2ccu);
    initSafeString(scopeName.ptr()->data(), callU32(0x030ff710u));
    callVoid(0x037bb544u, mgr, scopeName.ptr()->data(), scopeWork.ptr()->data(), 2u);

    if (callS32(0x0315b35cu, readPtr(readPtr(self) + 0x390u), bufA.ptr()->data(), arg) == 0 ||
        callS32(0x0315b378u, readPtr(readPtr(self) + 0x390u), bufB.ptr()->data(), arg) == 0) {
        return 0u;
    }

    vcallAt<void>(self, 0x10u, 0x54u);
    return vcallAt<u32>(self, 0x10u, 0x34u, arg);
}

void updatePauseMenuAction_02ff3c74(u8* self) {
    if (readU32(self + 0x1eccu) == 0u || callS32(0x02f17b14u) != 0) {
        return;
    }

    const u64 res = callU64(0x02fedc24u, self, 0u);
    const u32 ok = static_cast<u32>(res >> 32);
    const u32 val = static_cast<u32>(res & 0xffffffffu);
    if (ok != 0u) {
        callVoid(0x02fedbe4u, self, 0u);
        writeU32(self + 0x1dd8u, val);
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544170u));
        return;
    }

    if (callS32(0x02fedad0u, self, 1u) != 0) {
        callVoid(0x02e7377cu, self + 0x1ddcu);
        writeU8(self + 0x1ed8u, 1u);
        callVoid(0x02fedc6cu, self);
        writeU8(self + 0x1edcu, static_cast<u8>(val & 0xffu));
        return;
    }

    if (readU8(self + 0x1ed8u) != 0u) {
        writeU8(self + 0x1ed8u, static_cast<u8>(val & 0xffu));
    }
}

u8* initScreenSubObj_030244a8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x23cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0305d6b0u, self);
    u8* const block =
        (guestAddrOf(self) + 0x144u != 0u) ? (self + 0x144u) : callPtr(0x0308e578u, 0x14u);
    if (block != nullptr) {
        u8* const inner = (guestAddrOf(block) != 0u) ? block : callPtr(0x0308e578u, 0x0cu);
        if (inner != nullptr) {
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, 0u);
            writeU32(inner + 0x08u, 0u);
        }
        callVoid(0x0308ea24u, block, 2u, block + 0x0cu);
    }

    callVoid(0x04211384u, self + 0x218u, 8u);
    callVoid(0x04211384u, self + 0x220u, 8u);
    writeU32(self + 0x228u, 0u);
    writeU32(self + 0x230u, 0xffffffffu);
    const u32 valA = readGuestU32(0x10254860u);
    const u32 valB = readGuestU32(0x102548e8u);
    writeU8(self + 0x238u, 0u);
    writeU32(self + 0x234u, valB);
    writeU32(self + 0x22cu, valA);
    writeU32(self + 0x144u, 0u);
    return self;
}

u8* initAudioBufferPool_02b550ec(u8* self, u32 tag) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, tag);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0x2000u);
    writeU32(self + 0x0cu, 0u);

    u8* const block =
        (guestAddrOf(self) + 0x10u != 0u) ? (self + 0x10u) : callPtr(0x0308e578u, 0x20u);
    if (block == nullptr) {
        return self;
    }

    u8* const hdr = (guestAddrOf(block) != 0u) ? block : callPtr(0x0308e578u, 0x10u);
    if (hdr != nullptr) {
        writeU32(hdr + 0x04u, 0u);
        writeU32(hdr + 0x08u, 0u);
        writeU32(hdr + 0x00u, 0u);
        writeU32(hdr + 0x0cu, 0u);
    }

    u8* const arr = block + 0x10u;
    callVoid(0x0420cbd8u, arr, 2u, 8u, 0x02b55924u);
    if (guestAddrOf(arr) != 0u) {
        writePtr(block + 0x00u, arr);
        writeU32(block + 0x08u, 0u);
        writeU32(block + 0x04u, 2u);
        writeU32(block + 0x0cu, 0u);
    }
    return self;
}

u32 isPromptSlotReady_02b2e6bc(u8* self) {
    const u8 emptyChar = readGuestU8(0x10263a00u);
    if (readU8(readPtr(self + 0x5cu)) == emptyChar || callS32(0x02b2e698u, self, 0u) != 0) {
        return 0u;
    }
    if (readU8(readPtr(self + 0x6cu)) != emptyChar &&
        callS32(0x02e141ccu, readU32(self + 0x18cu), 0u) != 0) {
        return 0u;
    }
    if (readU8(readPtr(self + 0x64u)) != emptyChar &&
        callS32(0x02e141ccu, readU32(self + 0x188u), 0u) != 0) {
        return 0u;
    }
    if (callS32(0x0378da88u, self + 0x19cu) != 0) {
        return 0u;
    }
    if (readU32(self + 0x1a8u) != 0u || readU8(self + 0x1acu) != 0u) {
        return 0u;
    }
    return 1u;
}

void applyActorMessageParam_02dc7180(u8* self, u8* actor, u8* msg) {
    (void)self;
    if (actor == nullptr || msg == nullptr || callS32(0x03394870u, actor, 0x30a3552eu) == 0) {
        return;
    }

    botw::GuestLocal<botw::be<u32>> outVal;
    botw::GuestLocal<std::array<u8, 8>> keyStr;
    *outVal.ptr() = 0u;
    initSafeString(keyStr.ptr()->data(), 0x101ebc40u);

    if (callS32(0x031d1ab8u, msg, keyStr.ptr()->data(), outVal.ptr()) != 0) {
        ensureRttiInit(0x10486784u, 0x10486788u, 0x101eba40u);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486788u)) != 0) {
            callVoid(0x0200b384u, actor, static_cast<u32>(*outVal.ptr()));
        }
    }
}

void syncOverlayRegistration_02e92890(u8* self) {
    vcallAt<void>(self, 0x3cu, 0xdcu);
    const u32 flags = readU32(self + 0x2cu);
    const u32 bit5 = (flags >> 5) & 1u;
    if (bit5 != 0u && ((flags >> 4) & 1u) != 0u) {
        u8* const mgr = readGuestPtr(0x104698f8u);
        u8* const found = callPtr(0x02e91908u, mgr, self);
        if (found != nullptr) {
            callVoid(0x02e91aa0u, readGuestPtr(0x104698f8u), found);
        }
        callVoid(0x02e927b0u, readGuestPtr(0x104698f8u), self);
        return;
    }

    if ((flags & 1u) == 0u && bit5 != 0u && ((flags >> 4) & 1u) == 0u) {
        u8* const found = callPtr(0x02e91908u, readGuestPtr(0x104698f8u), self);
        if (found != nullptr) {
            callVoid(0x02e91aa0u, readGuestPtr(0x104698f8u), found);
        }
    }
}

u32 openCaptionWindow_03073d10(u8* data) {
    if (callS32(0x03070ebcu) == 0 || data == nullptr) {
        return 0u;
    }
    u8* const win = getCheckedSystemWindow(0x28u, 0x10492140u, 0x10492144u, 0x1025cca8u);
    if (win != nullptr) {
        callVoid(0x02ffabfcu, win, data + 0x04u, 1u);
        return 1u;
    }
    return 0u;
}

u32 setSubWindowVisible_030757ac(u32 enabled) {
    if (callS32(0x03070ebcu) == 0) {
        return 0u;
    }
    u8* const win = getCheckedSystemWindow(0x1bu, 0x10492100u, 0x10492104u, 0x1025cca8u);
    if (win != nullptr) {
        callVoid(0x02fcd188u, win, enabled != 0u ? 1u : 0u);
        return 1u;
    }
    return 0u;
}

u32 isSystemWindow46Inactive_0307d1a4() {
    if (callS32(0x03070ebcu) == 0) {
        return 1u;
    }
    u8* const win = getCheckedSystemWindow(0x2eu, 0x10491830u, 0x10491834u, 0x1025cca8u);
    if (win != nullptr && callS32(0x02fecd28u, win) == 0) {
        return 0u;
    }
    return 1u;
}

u32 isActorSubEntryActive_030e6bcc(u8* query, s32 index) {
    u8* const actor = resolveActorFromQuery(query, 0x1027d3b0u);
    if (actor == nullptr) {
        return 0u;
    }
    u8* const arr = readPtr(actor + 0x448u);
    if (arr == nullptr) {
        return 0u;
    }
    if (index < 0) {
        index = 0;
    }
    u8* const entry = callPtr(0x032a1b6cu, arr, static_cast<u32>(index));
    if (entry != nullptr && readU8(entry + 0x88u) == 2u && callS32(0x03198f0cu) != 0) {
        return 1u;
    }
    return 0u;
}

void updateBossGaugeProgress_02f97770(u8* self) {
    u8* const target = readGuestPtr(0x104637c0u);
    if (target == nullptr) {
        return;
    }

    const f32 delta = callF32(0x02a337dcu, target);
    const f32 cur = readF32(target + 0x20u);
    const f32 minVal = readGuestF32(0x10239820u);
    const f32 maxVal = readGuestF32(0x10239878u);
    const f32 scale = readGuestF32(0x1023987cu);

    f32 next = cur + delta;
    f32 ratio = 0.0f;
    if (next < minVal) {
        ratio = minVal / maxVal;
    } else {
        if (maxVal < next) {
            next = maxVal;
        }
        ratio = next / maxVal;
    }

    if ((cur / maxVal) == ratio) {
        callVoid(0x02eceae4u, self + 0x1b6cu);
        callVoid(0x02eceb64u, self + 0x1b6cu);
        return;
    }
    callVoid(0x02ecf364u, self + 0x1b6cu, static_cast<f32>(ratio * scale));
}

} // namespace uking::ui

BOTW_EXPORT(0x02ec11c8, &uking::ui::compareActorEntryOrder_02ec11c8);
BOTW_EXPORT(0x030e4160, &uking::ui::getActorBoundingCenter_030e4160);
BOTW_EXPORT(0x0309617c, &uking::ui::queryFileSizeOrRange_0309617c);
BOTW_EXPORT(0x02e33b58, &uking::ui::applySubScreenPauseState_02e33b58);
BOTW_EXPORT(0x02b67054, &uking::ui::isSpecialTargetActor_02b67054);
BOTW_EXPORT(0x03083874, &uking::ui::logFormattedTag_03083874);
BOTW_EXPORT(0x02f17934, &uking::ui::initScreenPanes_02f17934);
BOTW_EXPORT(0x02de4548, &uking::ui::destroyScreenObject_02de4548);
BOTW_EXPORT(0x02d3e440, &uking::ui::isActorFlagBit18Set_02d3e440);
BOTW_EXPORT(0x02b54a58, &uking::ui::setActorDisplayMode_02b54a58);
BOTW_EXPORT(0x03073660, &uking::ui::openWindowWithItem_03073660);
BOTW_EXPORT(0x030756b4, &uking::ui::isSystemWindow49InState_030756b4);
BOTW_EXPORT(0x02bb6634, &uking::ui::formatActorPairString_02bb6634);
BOTW_EXPORT(0x02b6acfc, &uking::ui::recordActorEncounter_02b6acfc);
BOTW_EXPORT(0x02d62650, &uking::ui::notifyActorEventFlag25_02d62650);
BOTW_EXPORT(0x02f17840, &uking::ui::triggerScreenActionOrClose_02f17840);
BOTW_EXPORT(0x02b8d0e0, &uking::ui::checkActorMessageSupported_02b8d0e0);
BOTW_EXPORT(0x02ed9658, &uking::ui::updateFocusOverlayState_02ed9658);
BOTW_EXPORT(0x02fc532c, &uking::ui::applyShopOwnerMessages_02fc532c);
BOTW_EXPORT(0x030e4a30, &uking::ui::getActorParamFloat_030e4a30);
BOTW_EXPORT(0x02ed8898, &uking::ui::closeReadyOverlayPane_02ed8898);
BOTW_EXPORT(0x030e916c, &uking::ui::checkActorStateOrFlag_030e916c);
BOTW_EXPORT(0x0308747c, &uking::ui::lookupSaveFlagValue_0308747c);
BOTW_EXPORT(0x02f3556c, &uking::ui::destroyResourceHolder_02f3556c);
BOTW_EXPORT(0x02f5d864, &uking::ui::isShopOrAlertActive_02f5d864);
BOTW_EXPORT(0x02ddf744, &uking::ui::dispatchDialogMessage_02ddf744);
BOTW_EXPORT(0x030ff998, &uking::ui::loadAndOpenResource_030ff998);
BOTW_EXPORT(0x02ff3c74, &uking::ui::updatePauseMenuAction_02ff3c74);
BOTW_EXPORT(0x030244a8, &uking::ui::initScreenSubObj_030244a8);
BOTW_EXPORT(0x02b550ec, &uking::ui::initAudioBufferPool_02b550ec);
BOTW_EXPORT(0x02b2e6bc, &uking::ui::isPromptSlotReady_02b2e6bc);
BOTW_EXPORT(0x02dc7180, &uking::ui::applyActorMessageParam_02dc7180);
BOTW_EXPORT(0x02e92890, &uking::ui::syncOverlayRegistration_02e92890);
BOTW_EXPORT(0x03073d10, &uking::ui::openCaptionWindow_03073d10);
BOTW_EXPORT(0x030757ac, &uking::ui::setSubWindowVisible_030757ac);
BOTW_EXPORT(0x0307d1a4, &uking::ui::isSystemWindow46Inactive_0307d1a4);
BOTW_EXPORT(0x030e6bcc, &uking::ui::isActorSubEntryActive_030e6bcc);
BOTW_EXPORT(0x02f97770, &uking::ui::updateBossGaugeProgress_02f97770);
