#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#if BOTW_GUEST_LAYOUT
namespace detail_03059f50 {

constexpr u32 kFnGetPlayerBusy = 0x02a10218u;
constexpr u32 kFnCheckWorldFlag = 0x02a2d920u;
constexpr u32 kFnGetStageName = 0x02c4fe90u;
constexpr u32 kFnCheckInputBlocked = 0x02daed80u;
constexpr u32 kFnSubObjACtor = 0x02db0318u;
constexpr u32 kFnSubObjCCtor = 0x02db05d0u;
constexpr u32 kFnSubObjBCtor = 0x02db07c8u;
constexpr u32 kFnDispatchDialog = 0x02ddf744u;
constexpr u32 kFnNotifyMenuToggle = 0x02e19644u;
constexpr u32 kFnCheckSystemFlag = 0x02e35b78u;
constexpr u32 kFnClearUiStateA = 0x02e8ba24u;
constexpr u32 kFnClearUiStateB = 0x02ec5598u;
constexpr u32 kFnSubSlotCtor = 0x02f38d4cu;
constexpr u32 kFnScreenResetA = 0x02fbd614u;
constexpr u32 kFnScreenResetB = 0x02fc961cu;
constexpr u32 kFnCheckScreenActive = 0x02fcb318u;
constexpr u32 kFnScreenResetD = 0x02fcf29cu;
constexpr u32 kFnScreenResetC = 0x02fed170u;
constexpr u32 kFnScreenResetE = 0x03021dc4u;
constexpr u32 kFnInitScreenBuf = 0x030463c4u;
constexpr u32 kFnResetScreenFocus = 0x0304837cu;
constexpr u32 kFnTransitionMode1 = 0x030485c0u;
constexpr u32 kFnTransitionMode2 = 0x03048a00u;
constexpr u32 kFnTransitionMode3 = 0x03048d74u;
constexpr u32 kFnTransitionMode4 = 0x03048f90u;
constexpr u32 kFnSetScreenPause = 0x03049064u;
constexpr u32 kFnFinishModeExit = 0x03049190u;
constexpr u32 kFnSyncModeExit = 0x03049aacu;
constexpr u32 kFnOnState2Changed = 0x03051c50u;
constexpr u32 kFnOnState3Changed = 0x03051c68u;
constexpr u32 kFnOnState1Changed = 0x03051cb4u;
constexpr u32 kFnOnState0Changed = 0x03051d04u;
constexpr u32 kFnOnFlagAEnter = 0x03051d5cu;
constexpr u32 kFnOnFlagAExit = 0x03051f20u;
constexpr u32 kFnOnFlagBEnter = 0x030520fcu;
constexpr u32 kFnOnFlagBExit = 0x03052114u;
constexpr u32 kFnOnFlagCEnter = 0x03052134u;
constexpr u32 kFnOnFlagCExit = 0x03052160u;
constexpr u32 kFnSyncPauseState = 0x03052b58u;
constexpr u32 kFnCommitStateChange = 0x03052d14u;
constexpr u32 kFnIsAnyMenuOpen = 0x03054818u;
constexpr u32 kFnCanOpenMenuA = 0x03054cc0u;
constexpr u32 kFnOpenMenuA = 0x03054d98u;
constexpr u32 kFnCanOpenMenuB = 0x03054dd4u;
constexpr u32 kFnShouldShowDialog = 0x03054e4cu;
constexpr u32 kFnOpenMenuB = 0x03054f94u;
constexpr u32 kFnCanOpenQuickMenu = 0x03054fd4u;
constexpr u32 kFnOpenQuickMenu = 0x030551a0u;
constexpr u32 kFnCanCloseMode1 = 0x03055638u;
constexpr u32 kFnClearMovieRender = 0x03055864u;
constexpr u32 kFnCanCloseMode2 = 0x03055908u;
constexpr u32 kFnOnEnterActiveMode = 0x03055958u;
constexpr u32 kFnCheckUiOpenAllowed = 0x0307e460u;
constexpr u32 kFnCreateScreenById = 0x03080a14u;
constexpr u32 kFnSetInputMask = 0x0308921cu;
constexpr u32 kFnIsFadeActive = 0x030899d0u;
constexpr u32 kFnIsFadeRunning = 0x03089a30u;
constexpr u32 kFnIsOverlaySuppressed = 0x03089aacu;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnPtrArraySetBuffer = 0x0308ea24u;
constexpr u32 kFnTryParseS32 = 0x030b3e18u;
constexpr u32 kFnMutexCtor = 0x030bb49cu;
constexpr u32 kFnWritePadMask = 0x031a7f98u;
constexpr u32 kFnIsEventBusy = 0x031ca674u;
constexpr u32 kFnReturnConst1 = 0x035eb574u;
constexpr u32 kFnBindOwnerSub = 0x03626654u;
constexpr u32 kFnResHandleCtor = 0x037e5ec0u;
constexpr u32 kFnIsScreenIdle = 0x03a3e4dcu;
constexpr u32 kFnIsScreenState3 = 0x03a3e880u;
constexpr u32 kFnIsScreenState2 = 0x03a3e8acu;
constexpr u32 kFnIsScreenState1 = 0x03a3e8e8u;
constexpr u32 kFnSubSysCCtor = 0x03a75964u;
constexpr u32 kFnSubSysBCtor = 0x03a7732cu;
constexpr u32 kFnSubSysACtor = 0x03a7e38cu;
constexpr u32 kFnSubSysDCtor = 0x03a82f34u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;
constexpr u32 kFnBzero = 0x04211384u;

constexpr u32 kSafeStringVtbl = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptyStrPtrGlobal = 0x10549fecu;
constexpr u32 kScreenMgrGlobal = 0x1047e650u;
constexpr u32 kUiMgrGlobal = 0x1046bdd8u;

struct GuestSafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(GuestSafeString, 8);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, s32 offset) {
    return guestPtr(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u32 readU32(const u8* base, s32 offset) {
    botw::be<u32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, s32 offset) {
    botw::be<s32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<s32>(val);
}

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU32(u8* base, s32 offset, u32 value) {
    botw::be<u32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeS32(u8* base, s32 offset, s32 value) {
    botw::be<s32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writePtr(u8* base, s32 offset, const u8* ptr) {
    writeU32(base, offset, ptr != nullptr ? botw::host_to_guest(ptr) : 0u);
}

inline u8* lookupScreenRaw(u32 screenId) {
    const u8* mgr = readGuestPtr(kScreenMgrGlobal);
    const u32 count = readU32(mgr, 0x14);
    u8* table = readPtr(mgr, 0x18);
    if (screenId < count)
        table = offsetGuest(table, static_cast<s32>(screenId * 4u));
    return readPtr(table, 0);
}

inline u8* lookupScreenChecked(u32 screenId, u32 guardAddr, u32 typeInfoAddr, u32 typeDescAddr) {
    u8* screen = lookupScreenRaw(screenId);
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(typeInfoAddr, typeDescAddr);
    }
    if (screen == nullptr)
        return nullptr;
    const u8* vtbl = readPtr(screen, 0x0c);
    const u32 checkFn = readU32(vtbl, 0x14);
    if (botw::abi::call<s32>(checkFn, screen, guestPtr(typeInfoAddr)) == 0)
        return nullptr;
    return screen;
}

inline void clearUiMgrBits(u32 mask1, u32 mask2) {
    u8* mgr = readGuestPtr(kUiMgrGlobal);
    writeU32(mgr, 0x40810, readU32(mgr, 0x40810) & mask1);
    mgr = readGuestPtr(kUiMgrGlobal);
    writeU32(mgr, 0x40810, readU32(mgr, 0x40810) & mask2);
}

inline s32 queryScreenTransitionState(u8* screen, u8* self, s32 stateOff, bool& changed) {
    if (screen == nullptr) {
        writeS32(self, stateOff, 0);
        return 0;
    }
    s32 target = 0;
    if (botw::abi::call<s32>(kFnIsScreenIdle, screen) != 0) {
        target = 0;
    } else if (botw::abi::call<s32>(kFnIsScreenState3, screen) != 0) {
        target = 3;
    } else if (botw::abi::call<s32>(kFnIsScreenState2, screen) != 0) {
        target = 2;
    } else if (botw::abi::call<s32>(kFnIsScreenState1, screen) != 0) {
        target = 1;
    } else {
        writeS32(self, stateOff, 0);
        return 0;
    }
    const s32 prev = readS32(self, stateOff);
    if (prev != target) {
        changed = true;
        writeS32(self, stateOff, target);
    }
    return target;
}

inline u8* ensureSubObj(u8* base, s32 offset, u32 allocSize) {
    u8* ptr = offsetGuest(base, offset);
    if (ptr == nullptr)
        ptr = botw::abi::call<u8*>(kFnOperatorNew, allocSize);
    return ptr;
}

inline void initVec4Block(u8* base, s32 offset, u32 zeroVal, u32 oneVal) {
    u8* blk = ensureSubObj(base, offset, 0x18u);
    if (blk == nullptr)
        return;
    u8* inner = blk;
    if (inner == nullptr)
        inner = botw::abi::call<u8*>(kFnOperatorNew, 0x0cu);
    if (inner != nullptr) {
        writeU32(inner, 4, zeroVal);
        writeU32(inner, 0, zeroVal);
        writeU32(inner, 8, zeroVal);
    }
    writeU32(blk, 16, oneVal);
    writeU32(blk, 12, zeroVal);
    blk[20] = 0u;
}

inline void callAssureTerm(GuestSafeString* ss) {
    const u32 fn = readGuestU32(static_cast<u32>(ss->vtblAddr) + 0x1cu);
    botw::abi::call<void>(fn, ss);
}

inline s32 calcSafeStringLen(GuestSafeString* ss, u8 nul) {
    callAssureTerm(ss);
    const u32 addr = static_cast<u32>(ss->cstrAddr);
    s32 len = 0;
    if (readGuestU8(addr) == nul)
        return 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        if (readGuestU8(addr + static_cast<u32>(len)) == nul)
            return len;
    }
}

} // namespace detail_03059f50
#endif

namespace ksys {

void finishUiModeExit03049190(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50;

    botw::abi::call<void>(kFnResetScreenFocus, self);
    botw::abi::call<void>(kFnSetScreenPause, self, 1);
    botw::abi::call<void>(kFnClearUiStateA, readGuestPtr(0x1046989cu));
    botw::abi::call<void>(kFnClearUiStateB, readGuestPtr(0x10469a30u));

    if (u8* scr = lookupScreenChecked(0x25u, 0x10486734u, 0x10488424u, 0x10259f08u); scr != nullptr)
        botw::abi::call<void>(kFnScreenResetA, scr);
    if (u8* scr = lookupScreenChecked(0x2du, 0x1049176cu, 0x10491770u, 0x10259f08u); scr != nullptr)
        botw::abi::call<void>(kFnScreenResetB, scr);
    if (u8* scr = lookupScreenChecked(0x2eu, 0x10491830u, 0x10491834u, 0x10259f08u); scr != nullptr)
        botw::abi::call<void>(kFnScreenResetC, scr);

    u8* uiMgr = readGuestPtr(kUiMgrGlobal);
    if ((readU32(uiMgr, 0x40810) & 0x1000u) != 0u) {
        u8* worldMgr = readGuestPtr(0x10463798u);
        if (((readU32(worldMgr, 0x4c) >> 4) & 1u) == 0u) {
            clearUiMgrBits(~0x2000u, ~0x1000u);
        } else if (botw::abi::call<s32>(kFnCheckWorldFlag, worldMgr, 5) == 0) {
            clearUiMgrBits(~0x2000u, ~0x1000u);
        } else if ((readU32(self, 0x40c70) != 0u && readU32(self, 0x40c74) != 0u) ||
                   botw::abi::call<s32>(kFnIsEventBusy, readGuestPtr(0x1046d3acu)) != 0 ||
                   botw::abi::call<s32>(kFnGetPlayerBusy, readGuestPtr(0x104636b0u)) != 0) {
            clearUiMgrBits(~0x2000u, ~0x1000u);
        } else {
            uiMgr = readGuestPtr(kUiMgrGlobal);
            const s32 mode = readS32(uiMgr, 0x40800);
            if (mode != 1 && mode != 2 && mode != 3 && mode != 4 &&
                (readU32(uiMgr, 0x40814) & 0x18u) == 0u && readS32(uiMgr, 0x40808) != 1) {
                u8* scr = lookupScreenChecked(4u, 0x1048f538u, 0x1048f534u, 0x10259f08u);
                if (scr == nullptr) {
                    botw::abi::call<void>(kFnCreateScreenById, 4, 0);
                    scr = lookupScreenChecked(4u, 0x1048f538u, 0x1048f534u, 0x10259f08u);
                }
                if (scr != nullptr) {
                    const u8* vtbl = readPtr(scr, 0x0c);
                    botw::abi::call<void>(readU32(vtbl, 0x2c), scr, 3);
                }
            }
        }
    }

    writeU32(self, 0x40810, readU32(self, 0x40810) & ~0x8000u);

    if (u8* scr = lookupScreenChecked(0x0bu, 0x10492118u, 0x1049211cu, 0x10259f08u); scr != nullptr)
        botw::abi::call<void>(kFnScreenResetD, scr);
    if (u8* scr = lookupScreenChecked(0x0du, 0x104921a0u, 0x104921a4u, 0x10259f08u); scr != nullptr)
        botw::abi::call<void>(kFnScreenResetE, scr);

    if (u8* scr = lookupScreenRaw(0x44u); scr != nullptr) {
        const u8* vtbl = readPtr(scr, 0x0c);
        botw::abi::call<void>(readU32(vtbl, 0x34), scr, -4);
    }

    if (botw::abi::call<s32>(kFnIsOverlaySuppressed) == 0) {
        std::array<u32, 9> ids{};
        for (u32 i = 0u; i < 9u; ++i)
            ids[i] = readGuestU32(0x1025a634u + i * 4u);
        for (u32 i = 0u; i < 9u; ++i) {
            if (u8* scr = lookupScreenChecked(ids[i], 0x10486700u, 0x10486f80u, 0x10259ee8u);
                scr != nullptr) {
                const u8* vtbl = readPtr(scr, 0x0c);
                botw::abi::call<void>(readU32(vtbl, 0x34), scr, -1);
            }
        }
    }

    writeU32(self, 0x40814, readU32(self, 0x40814) & ~4u);
#else
    static_cast<void>(self);
#endif
}

u8* constructUiManager03049fac(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnOperatorNew, 0x40dd0u);
        if (self == nullptr)
            return nullptr;
    }

    writeU32(self, 0, 0x10259c78u);
    if (u8* sub = ensureSubObj(self, 4, 8u); sub != nullptr) {
        writeU32(sub, 0, 0x10259d00u);
        writeU32(sub, 4, 0x10259d18u);
    }

    writeU32(self, 4, 0x1025ab28u);
    writeU32(self, 8, 0x1025ab10u);
    writeU32(self, 0, 0x1025aaf8u);
    self[0x1c] = 1u;

    botw::abi::call<void>(kFnInitScreenBuf, offsetGuest(self, 0x20));

    u8* base = offsetGuest(self, 0x40688);
    writeU32(base, 0, 0u);
    botw::abi::call<void>(kFnBzero, offsetGuest(base, 4), 0x60u);

    const u32 fVal58 = readGuestU32(0x1025a658u);
    const u32 fVal5c = readGuestU32(0x1025a65cu);
    const u32 fVal60 = readGuestU32(0x1025a660u);
    const u32 fVal64 = readGuestU32(0x1025a664u);
    const u32 fVal68 = readGuestU32(0x1025a668u);

    writeU32(base, 0x78, 3u);
    writeU32(base, 0x80, 3u);
    writeU32(base, 0x64, fVal58);
    writeU32(base, 0x70, fVal64);
    writeU32(base, 0x6c, fVal60);
    writeU32(base, 0x7c, 6u);
    writeU32(base, 0x68, fVal5c);
    writeU32(base, 0x84, 6u);
    writeU32(base, 0x74, fVal68);

    botw::abi::call<void>(kFnBindOwnerSub, offsetGuest(base, 0x88), offsetGuest(self, 4));
    botw::abi::call<void>(kFnSubObjACtor, offsetGuest(base, 0xb8));
    botw::abi::call<void>(kFnSubObjBCtor, offsetGuest(base, 0xc0));
    botw::abi::call<void>(kFnSubObjCCtor, offsetGuest(base, 0xc8));

    if (u8* p = ensureSubObj(base, 0xd0, 4u); p != nullptr)
        writeU32(p, 0, 0u);
    if (u8* p = ensureSubObj(base, 0xd4, 4u); p != nullptr)
        writeU32(p, 0, 0u);
    if (u8* p = ensureSubObj(base, 0xd8, 4u); p != nullptr)
        writeU32(p, 0, 0u);
    base[0xdc] = 0u;
    base[0xdd] = 0u;
    if (u8* p = ensureSubObj(base, 0xe0, 4u); p != nullptr)
        writeU32(p, 0, 0u);

    botw::abi::call<void>(kFnSubSlotCtor, offsetGuest(base, 0xe4));
    botw::abi::call<void>(kFnSubSlotCtor, offsetGuest(base, 0xf4));
    botw::abi::call<void>(kFnSubSlotCtor, offsetGuest(base, 0x104));
    botw::abi::call<void>(kFnResHandleCtor, offsetGuest(base, 0x114));
    botw::abi::call<void>(kFnResHandleCtor, offsetGuest(base, 0x144));

    writeU32(base, 0x178, 0u);
    base[0x174] = 0u;
    base[0x175] = 0u;
    writeU32(base, 0x180, 0u);
    writeU32(base, 0x17c, 0u);
    if (u8* p = ensureSubObj(base, 0x188, 8u); p != nullptr) {
        writeU32(p, 4, 0u);
        writeU32(p, 0, 0u);
    }

    base[0x1a4] = 0u;
    base[0x1a5] = 0u;
    writeS32(base, 0x190, -1);
    base[0x19c] = 0u;
    writeS32(base, 0x1a8, -1);
    writeU32(base, 0x1a0, 0u);
    writeS32(base, 0x198, -1);
    base[0x1a6] = 0u;
    writeS32(base, 0x194, -1);
    if (u8* p = ensureSubObj(base, 0x1ac, 4u); p != nullptr)
        writeU32(p, 0, 0u);
    if (u8* p = ensureSubObj(base, 0x1b0, 4u); p != nullptr)
        writeU32(p, 0, 0u);

    writeU32(base, 0x1c8, 0u);
    writeU32(base, 0x1bc, 0u);
    writeS32(base, 0x1b4, -1);
    base[0x1c0] = 0u;
    writeU32(base, 0x1c4, 0u);
    writeU32(base, 0x1b8, 0u);
    writeU32(base, 0x1cc, 0u);

    botw::abi::call<void>(kFnSubSysACtor, offsetGuest(base, 0x1d0));
    botw::abi::call<void>(kFnSubSysBCtor, offsetGuest(base, 0x270));
    botw::abi::call<void>(kFnSubSysCCtor, offsetGuest(base, 0x3c8));
    botw::abi::call<void>(kFnSubSysDCtor, offsetGuest(base, 0x408));
    writeU32(base, 0x584, 0u);
    botw::abi::call<void>(kFnMutexCtor, offsetGuest(base, 0x588));
    writeU32(base, 0x5c4, 0u);

    if (u8* p = ensureSubObj(base, 0x5c8, 0x0cu); p != nullptr) {
        writeU32(p, 4, 0u);
        writeU32(p, 0, 0u);
        writeU32(p, 8, 0u);
    }

    const u32 fVal6c = readGuestU32(0x1025a66cu);
    writeU32(base, 0x5e8, 0u);
    writeU32(base, 0x5e0, 0u);
    writeU32(base, 0x5d4, 0u);
    writeU32(base, 0x5d8, 0u);
    writeU32(base, 0x5dc, 0u);
    writeU32(base, 0x5ec, 0u);
    writeU32(base, 0x5e4, 0u);

    initVec4Block(base, 0x5f0, fVal6c, fVal60);
    base[0x608] = 0u;
    initVec4Block(base, 0x60c, fVal6c, fVal60);
    base[0x624] = 0u;
    initVec4Block(base, 0x628, fVal6c, fVal60);

    writeU32(base, 0x640, fVal6c);
    if (u8* blk = ensureSubObj(base, 0x644, 0x18u); blk != nullptr) {
        writePtr(blk, 4, blk);
        writeU32(blk, 8, 0u);
        writePtr(blk, 0, blk);
        writeU32(blk, 16, 0u);
        writeU32(blk, 12, 0u);
        writeU32(blk, 20, 0u);
    }

    writeU32(base, 0x660, 0u);
    writeU32(base, 0x664, 0u);
    base[0x65c] = 0u;
    if (u8* pool = ensureSubObj(base, 0x668, 100u); pool != nullptr) {
        writeU32(pool, 4, 0u);
        writeU32(pool, 0, 0u);
        writeU32(pool, 8, 0u);
        writeU32(pool, 16, 0u);
        writeU32(pool, 12, 0u);
        u8* nodes = offsetGuest(pool, 20);
        writePtr(pool, 12, nodes);
        for (u32 i = 0u; i < 9u; ++i)
            writePtr(nodes, static_cast<s32>(i * 4u),
                     offsetGuest(nodes, static_cast<s32>((i + 1u) * 4u)));
        writeU32(nodes, 36, 0u);
        writePtr(pool, 16, nodes);
        botw::abi::call<void>(kFnPtrArraySetBuffer, pool, 10, offsetGuest(nodes, 40));
    }

    base[0x6cd] = 0u;
    base[0x6ce] = 0u;
    base[0x6cc] = 0u;
    if (u8* arr = ensureSubObj(base, 0x6d0, 0x4cu); arr != nullptr) {
        writeU32(arr, 4, 0u);
        writeU32(arr, 0, 0u);
        writeU32(arr, 8, 0u);
        botw::abi::call<void>(kFnPtrArraySetBuffer, arr, 16, offsetGuest(arr, 12));
    }

    base[0x722] = 0u;
    base[0x723] = 0u;
    base[0x721] = 1u;
    base[0x720] = 1u;
    initVec4Block(base, 0x724, fVal6c, fVal60);

    const u32 fVal70 = readGuestU32(0x1025a670u);
    writeU32(base, 0x73c, fVal6c);
    writeU32(base, 0x740, 0u);
    writeU32(base, 0x744, fVal70);

    if (readS32(base, 0x668) > 0) {
        u8* freeHead = readPtr(base, 0x674);
        u8* items = readPtr(base, 0x670);
        for (s32 i = 0; i < readS32(base, 0x668); ++i) {
            u8* elem = readPtr(items, i * 4);
            writePtr(elem, 0, freeHead);
            freeHead = elem;
            writePtr(base, 0x674, freeHead);
        }
    }
    writeU32(base, 0x668, 0u);

    base[0x576] = 2u;
    base[0x577] = 5u;
    base[0x575] = 1u;
    base[0x57c] |= 2u;
    base[0x574] = 0u;
    writeU32(base, 0x578, readU32(base, 0x578) | 1u);

    return self;
#else
    return self;
#endif
}

void updateStageUiType03050380(u8* self, s32 mode) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50;

    u8* stageField = offsetGuest(self, 0x40818);
    if (mode == 3) {
        writeS32(stageField, 0, 8);
    } else if (readGuestU8(0x10463ecau) != 0u) {
        writeS32(stageField, 0, -1);
    } else if (readGuestU8(0x10463ec6u) != 0u) {
        u8* stageNameObj = botw::abi::call<u8*>(kFnGetStageName);
        botw::GuestLocal<GuestSafeString> stageStr;
        stageStr->cstrAddr = readU32(stageNameObj, 0);
        stageStr->vtblAddr = kSafeStringVtbl;

        if (readGuestU32(0x105483d4u) == 0u) {
            writeGuestU32(0x105483d4u, 1u);
            constexpr std::array<u32, 5> kStageNames = {
                0x1025a93cu, 0x1025a948u, 0x1025a954u, 0x1025a92cu, 0x1025a964u,
            };
            for (u32 i = 0u; i < 5u; ++i) {
                const u32 slotAddr = 0x10548270u + i * 8u;
                writeGuestU32(slotAddr, kStageNames[i]);
                writeGuestU32(slotAddr + 4u, kSafeStringVtbl);
            }
            botw::abi::call<void>(kFnRegisterAtExit, guestPtr(0x1046bda8u));
        }

        const u8 nul = readGuestU8(kNullCharAddr);
        for (s32 idx = 0; idx < 5; ++idx) {
            callAssureTerm(stageStr.ptr());
            callAssureTerm(stageStr.ptr());
            const u32 lhsAddr = static_cast<u32>(stageStr->cstrAddr);
            const u32 slotAddr = 0x10548270u + static_cast<u32>(idx) * 8u;
            const u32 rhsVtbl = readGuestU32(slotAddr + 4u);
            botw::abi::call<void>(readGuestU32(rhsVtbl + 0x1cu), guestPtr(slotAddr));
            const u32 rhsAddr = readGuestU32(slotAddr);

            bool matched = (lhsAddr == rhsAddr);
            if (!matched) {
                for (u32 k = 0u; k <= 0x80000u; ++k) {
                    const u8 lc = readGuestU8(lhsAddr + k);
                    const u8 rc = readGuestU8(rhsAddr + k);
                    if (lc != rc)
                        break;
                    if (lc == nul) {
                        matched = true;
                        break;
                    }
                }
            }
            if (matched) {
                writeS32(stageField, 0, idx);
                break;
            }
        }
    } else if (readGuestU8(0x10463ec5u) != 0u) {
        writeS32(stageField, 0, 7);
        u8* stageNameObj = botw::abi::call<u8*>(kFnGetStageName);

        botw::GuestLocal<GuestSafeString> stageStr;
        stageStr->cstrAddr = readU32(stageNameObj, 0);
        stageStr->vtblAddr = kSafeStringVtbl;

        botw::GuestLocal<GuestSafeString> delimStr;
        delimStr->cstrAddr = 0x1025a924u;
        delimStr->vtblAddr = kSafeStringVtbl;

        const u8 nul = readGuestU8(kNullCharAddr);
        const s32 stageLen = calcSafeStringLen(stageStr.ptr(), nul);
        const s32 delimLen = calcSafeStringLen(delimStr.ptr(), nul);

        s32 pos = stageLen - delimLen;
        bool found = false;
        botw::GuestLocal<GuestSafeString> sliceStr;
        for (; pos >= 0; --pos) {
            sliceStr->cstrAddr = static_cast<u32>(stageStr->cstrAddr) + static_cast<u32>(pos);
            sliceStr->vtblAddr = kSafeStringVtbl;
            callAssureTerm(sliceStr.ptr());
            callAssureTerm(sliceStr.ptr());
            const u32 sAddr = static_cast<u32>(sliceStr->cstrAddr);
            callAssureTerm(delimStr.ptr());
            const u32 dAddr = static_cast<u32>(delimStr->cstrAddr);

            if (sAddr == dAddr || delimLen <= 0) {
                found = true;
                break;
            }
            s32 rem = delimLen;
            u32 off = 0u;
            while (true) {
                const u8 sc = readGuestU8(sAddr + off);
                const u8 dc = readGuestU8(dAddr + off);
                if (sc != dc)
                    break;
                if (sc == nul || rem - 1 == 0) {
                    found = true;
                    break;
                }
                ++off;
                --rem;
            }
            if (found)
                break;
        }

        if (found) {
            const s32 fullLen = calcSafeStringLen(stageStr.ptr(), nul);
            botw::GuestLocal<GuestSafeString> tailStr;
            tailStr->vtblAddr = kSafeStringVtbl;
            if (pos > fullLen) {
                tailStr->cstrAddr = readGuestU32(kEmptyStrPtrGlobal);
            } else {
                tailStr->cstrAddr = static_cast<u32>(stageStr->cstrAddr) + static_cast<u32>(pos);
            }
            const s32 dLen2 = calcSafeStringLen(delimStr.ptr(), nul);
            const s32 tailLen = calcSafeStringLen(tailStr.ptr(), nul);

            botw::GuestLocal<GuestSafeString> numStr;
            numStr->vtblAddr = kSafeStringVtbl;
            if (dLen2 < 0 || dLen2 > tailLen) {
                numStr->cstrAddr = readGuestU32(kEmptyStrPtrGlobal);
            } else {
                numStr->cstrAddr = static_cast<u32>(tailStr->cstrAddr) + static_cast<u32>(dLen2);
            }
            const s32 parsed =
                botw::abi::call<s32>(kFnTryParseS32, offsetGuest(stageField, 8), numStr.ptr(), 10);
            if (parsed != 1)
                writeS32(stageField, 8, -1);
        }
    } else {
        writeS32(stageField, 0, readGuestU8(0x10463ed1u) != 0u ? 6 : 5);
    }

    const bool allowHud = (mode != 3 && mode != 5 && readGuestU8(0x10463ec7u) == 0u);
    stageField[0x0c] = allowHud ? 1u : 0u;
    const u32 maskVal = (mode == 3 || allowHud) ? 1u : 0u;
    botw::abi::call<void>(kFnSetInputMask, 8u, maskVal);
#else
    static_cast<void>(self);
    static_cast<void>(mode);
#endif
}

void updateUiOverlayStates03052fe8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50;

    bool changed0 = false;
    bool hasOverlay214 = false;
    {
        u8* scr0 = lookupScreenChecked(0x4eu, 0x10486f70u, 0x10486f74u, 0x10259ef8u);
        const s32 st0 = queryScreenTransitionState(scr0, self, 0x4084c, changed0);
        if (scr0 != nullptr && st0 != 0 && scr0[0x214] != 0u)
            hasOverlay214 = true;
    }

    bool changed1 = false;
    queryScreenTransitionState(lookupScreenRaw(0x45u), self, 0x40850, changed1);

    bool changed2 = false;
    const s32 st2 = queryScreenTransitionState(lookupScreenRaw(0x4du), self, 0x40854, changed2);

    s32 maxState = 0;
    bool maxChanged = (changed1 || changed0);
    const s32 st1 = readS32(self, 0x40850);
    const s32 st0 = readS32(self, 0x4084c);
    if (st1 > 0) {
        maxState = st1;
        maxChanged = changed1;
    }
    if (maxState < st0) {
        maxState = st0;
        maxChanged = changed0;
    }
    maxChanged = (maxChanged || changed2);
    if (maxState < st2) {
        maxState = st2;
        maxChanged = changed2;
    }

    if (maxState == 0 && maxChanged && botw::abi::call<s32>(kFnIsFadeRunning) != 0) {
        const u32 f = readU32(self, 0x40814);
        if ((f & 0x800000u) == 0u)
            writeU32(self, 0x40814, f | 0x20000u);
    }

    if ((readU32(self, 0x40814) & 0x20000u) != 0u) {
        bool fadeDone = false;
        if (botw::abi::call<s32>(kFnIsFadeRunning) != 0 &&
            botw::abi::call<s32>(kFnIsFadeActive) == 0) {
            fadeDone = true;
        }
        if (botw::abi::call<s32>(kFnIsFadeRunning) == 0 || fadeDone) {
            writeS32(self, 0x4083c, 15);
            writeU32(self, 0x40814, (readU32(self, 0x40814) & ~0x20000u) | 0x10000u);
        }
    }

    if ((readU32(self, 0x40814) & 0x10000u) != 0u) {
        const s32 timer = readS32(self, 0x4083c);
        if (timer < 0) {
            writeU32(self, 0x40814, readU32(self, 0x40814) & ~0x10000u);
            writeS32(self, 0x4083c, -1);
        } else {
            writeS32(self, 0x4083c, timer - 1);
        }
    }

    u32 flags = readU32(self, 0x40814);
    if (hasOverlay214)
        flags |= 0x800000u;
    else
        flags &= ~0x800000u;
    writeU32(self, 0x40814, flags);

    const bool reqA = (flags & 0x20u) != 0u;
    const bool curA = (flags & 0x08u) != 0u;
    const bool hasEvA = (reqA != curA);
    const bool evAOn = (reqA && !curA);

    const bool reqB = (flags & 0x40u) != 0u;
    const bool curB = (flags & 0x10u) != 0u;
    const bool hasEvB = (reqB != curB);
    const bool evBOn = (reqB && !curB);

    const bool reqC = (flags & 0x80u) != 0u;
    const bool curC = (flags & 0x100u) != 0u;
    const bool hasEvC = (reqC != curC);
    const bool evCOn = (reqC && !curC);

    if (maxChanged) {
        if (maxState == 0)
            botw::abi::call<void>(kFnOnState0Changed, self);
        else if (maxState == 1)
            botw::abi::call<void>(kFnOnState1Changed, self);
        else if (maxState == 2)
            botw::abi::call<void>(kFnOnState2Changed, self);
        else if (maxState == 3)
            botw::abi::call<void>(kFnOnState3Changed, self);
    }

    if (hasEvA)
        botw::abi::call<void>(evAOn ? kFnOnFlagAEnter : kFnOnFlagAExit, self);
    if (hasEvB)
        botw::abi::call<void>(evBOn ? kFnOnFlagBEnter : kFnOnFlagBExit, self);
    if (hasEvC)
        botw::abi::call<void>(evCOn ? kFnOnFlagCEnter : kFnOnFlagCExit, self);

    const bool stNonZeroChanged = (maxState != 0 && maxChanged);
    const bool stZeroChanged = (maxState == 0 && maxChanged);
    const bool evAOff = (!evAOn && hasEvA);
    const bool evBOff = (!evBOn && hasEvB);
    const bool evCOff = (!evCOn && hasEvC);

    const bool hadBit10 = (readU32(self, 0x40814) & 0x400u) != 0u;
    botw::GuestLocal<botw::be<u32>> flagKey;
    *flagKey = 7u;
    const s32 sysFlag =
        botw::abi::call<s32>(kFnCheckSystemFlag, readGuestPtr(0x10467c34u), flagKey.ptr());

    u32 newFlags = readU32(self, 0x40814);
    if (sysFlag != 0)
        newFlags |= 0x400u;
    else
        newFlags &= ~0x400u;
    writeU32(self, 0x40814, newFlags);

    const bool nowBit10 = (newFlags & 0x400u) != 0u;
    const bool bit10Rising = (!hadBit10 && nowBit10);

    if (evAOn || evBOn || (bit10Rising && (newFlags & 0x100u) != 0u) || (nowBit10 && evCOn))
        botw::abi::call<void>(kFnSyncPauseState, self);
    if (evAOff || evBOff || evCOff)
        botw::abi::call<void>(kFnFinishModeExit, self);
    if (stNonZeroChanged || stZeroChanged || evAOn || evAOff || evBOn || evBOff || evCOn || evCOff)
        botw::abi::call<void>(kFnCommitStateChange, self);
#else
    static_cast<void>(self);
#endif
}

void updateUiInputAndModes03055ba8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03059f50;

    u32 trigButtons = 0u;
    u32 holdButtons = 0u;
    if (u8* pad = readPtr(self, 0x40688);
        pad != nullptr && (readU32(self, 0x40810) & 0x10u) != 0u) {
        if ((readU32(pad, 0) & 0xf1e02u) != 0u)
            trigButtons = readU32(pad, 0);
        if ((readU32(pad, 0x10c) & 0xf0000u) != 0u)
            holdButtons = readU32(pad, 0x10c);
    }

    const s32 delayFrames = readGuestS32(0x1046e200u);
    bool runBufferEval = false;
    s32 bufTimer = 0;
    if (delayFrames > 0 && trigButtons != 0u) {
        if ((trigButtons & 2u) != 0u) {
            writeU32(self, 0x40834, 0u);
            bufTimer = readS32(self, 0x40830);
            if (bufTimer >= 0) {
                --bufTimer;
                writeS32(self, 0x40830, bufTimer);
                runBufferEval = true;
            }
        } else {
            writeU32(self, 0x40834, trigButtons);
            bufTimer = 4;
            writeS32(self, 0x40830, 4);
            runBufferEval = true;
        }
    } else {
        bufTimer = readS32(self, 0x40830);
        if (bufTimer >= 0) {
            --bufTimer;
            writeS32(self, 0x40830, bufTimer);
            runBufferEval = true;
        }
    }

    if (runBufferEval) {
        if (readGuestS32(0x1046e200u) <= 0) {
            const u32 saved = readU32(self, 0x40834);
            if (saved != 0u) {
                trigButtons |= saved;
                if ((holdButtons & 0xf0000u) == 0u) {
                    writeU32(self, 0x40834, 0u);
                    trigButtons &= ~0xf0000u;
                    writeS32(self, 0x40830, -1);
                } else {
                    writeU32(self, 0x40834, 0u);
                    writeS32(self, 0x40830, -1);
                }
            } else {
                writeU32(self, 0x40834, 0u);
                writeS32(self, 0x40830, -1);
            }
        } else if (bufTimer < 0) {
            writeU32(self, 0x40834, 0u);
            writeS32(self, 0x40830, -1);
        }
    }

    if (botw::abi::call<s32>(kFnCheckInputBlocked, readGuestPtr(0x10463ffcu)) != 0)
        trigButtons &= 0xfff0e1ffu;

    if (readS32(self, 0x40808) != 0) {
        trigButtons = 0u;
        holdButtons = 0u;
    }

    const s32 mode = readS32(self, 0x40800);
    const bool isActiveMode = (mode == 1 || mode == 2 || mode == 3);
    const u32 flags14 = readU32(self, 0x40814);

    if (isActiveMode || mode == 4 || (flags14 & 0x18u) != 0u || readS32(self, 0x40808) == 1) {
        if (isActiveMode) {
            if ((flags14 & 0x14u) == 0u) {
                if ((flags14 & 2u) == 0u)
                    botw::abi::call<void>(kFnSetInputMask, 1u, 0u);
                writeU32(self, 0x40814, readU32(self, 0x40814) | 4u);
            }
            botw::abi::call<void>(kFnWritePadMask, readPtr(self, 0x40688), 0xffff9fdbu);
        }

        if ((trigButtons & 2u) != 0u) {
            if (botw::abi::call<u8>(kFnIsAnyMenuOpen, self) != 1u) {
                s32 curMode = readS32(self, 0x40800);
                bool closeNow = false;
                if (curMode == 1) {
                    if (botw::abi::call<s32>(kFnCanCloseMode1, self) != 0)
                        closeNow = true;
                    else
                        curMode = readS32(self, 0x40800);
                }
                if (!closeNow && curMode == 2 && botw::abi::call<s32>(kFnCanCloseMode2, self) != 0)
                    closeNow = true;
                if (closeNow)
                    botw::abi::call<void>(kFnClearMovieRender, self);
            }
        } else if ((trigButtons & 0xc00u) != 0u) {
            s32 curMode = readS32(self, 0x40800);
            if (curMode == 1 && botw::abi::call<s32>(kFnCanCloseMode1, self) != 0) {
                botw::abi::call<void>(kFnClearMovieRender, self);
            } else {
                curMode = readS32(self, 0x40800);
                if (curMode == 2 && botw::abi::call<s32>(kFnCanCloseMode2, self) != 0 &&
                    botw::abi::call<s32>(kFnCanOpenMenuA, self, 1) != 0 &&
                    (readU32(self, 0x40814) & 1u) == 0u) {
                    botw::abi::call<void>(kFnOpenMenuA, self, 1);
                }
            }
        } else if ((trigButtons & 0x1200u) != 0u) {
            s32 curMode = readS32(self, 0x40800);
            if (curMode == 1 && botw::abi::call<s32>(kFnCanCloseMode1, self) != 0 &&
                botw::abi::call<s32>(kFnCanOpenMenuB, self, 1) != 0 &&
                (readU32(self, 0x40814) & 1u) == 0u) {
                botw::abi::call<void>(kFnOpenMenuB, self, 1);
            } else {
                curMode = readS32(self, 0x40800);
                if (curMode == 2 && botw::abi::call<s32>(kFnCanCloseMode2, self) != 0)
                    botw::abi::call<void>(kFnClearMovieRender, self);
            }
        } else if (readS32(self, 0x40800) == 3 && (readU32(self, 0x40814) & 0x10u) == 0u) {
            const u32 prevHold = readU32(self, 0x40838);
            if (prevHold == 0u) {
                writeU32(self, 0x40838, holdButtons);
                if (botw::abi::call<s32>(kFnCanOpenQuickMenu, self, 1) != 0)
                    botw::abi::call<void>(kFnOpenQuickMenu, self, 0);
                else
                    writeU32(self, 0x40838, 0u);
            } else if ((holdButtons & prevHold & 0xf0000u) == 0u) {
                botw::abi::call<void>(kFnClearMovieRender, self);
                writeU32(self, 0x40838, 0u);
            }
        }
    } else {
        if (u8* playerMgr = readGuestPtr(0x1047aff0u); playerMgr != nullptr) {
            u8* scr = lookupScreenChecked(0x2du, 0x1049176cu, 0x10491770u, 0x10259f08u);
            if (scr != nullptr && botw::abi::call<s32>(kFnCheckScreenActive, scr) != 0) {
                playerMgr = readGuestPtr(0x1047aff0u);
                if ((botw::abi::call<u8>(kFnReturnConst1, playerMgr) == 1u ||
                     (readU32(playerMgr, 0x7cc) & 0x30u) != 0x30u) &&
                    botw::abi::call<s32>(kFnCheckUiOpenAllowed) != 0) {
                    u8* pm = readGuestPtr(0x1047aff0u);
                    writeU32(pm, 0x7cc, readU32(pm, 0x7cc) | 0x10u);
                }
            }
        }

        if ((trigButtons & 0xc00u) != 0u) {
            if (botw::abi::call<s32>(kFnCanOpenMenuA, self, 0) != 0)
                botw::abi::call<void>(kFnOpenMenuA, self, 0);
        } else if ((trigButtons & 0x1200u) != 0u) {
            if (botw::abi::call<s32>(kFnCanOpenMenuB, self, 0) != 0) {
                if (botw::abi::call<s32>(kFnShouldShowDialog, self) != 0) {
                    botw::GuestLocal<GuestSafeString> msgA;
                    botw::GuestLocal<GuestSafeString> msgB;
                    msgA->cstrAddr = 0x1025a98cu;
                    msgA->vtblAddr = kSafeStringVtbl;
                    msgB->cstrAddr = 0x1025a98cu;
                    msgB->vtblAddr = kSafeStringVtbl;
                    botw::abi::call<void>(kFnDispatchDialog, 0, msgA.ptr(), msgB.ptr(), 0, 0);
                    botw::abi::call<void>(kFnNotifyMenuToggle, 1, 0);
                } else {
                    botw::abi::call<void>(kFnOpenMenuB, self, 0);
                    botw::abi::call<void>(kFnNotifyMenuToggle, 0, 0);
                }
            }
        } else if ((holdButtons & 0xf0000u) != 0u && readU32(self, 0x40838) == 0u) {
            writeU32(self, 0x40838, holdButtons);
            if (botw::abi::call<s32>(kFnCanOpenQuickMenu, self, 0) != 0)
                botw::abi::call<void>(kFnOpenQuickMenu, self, 0);
        }
        writeU32(self, 0x40838, holdButtons);
    }

    const s32 phase = readS32(self, 0x40808);
    if (phase == 7) {
        writeS32(self, 0x40808, 0);
        return;
    }
    if (phase != 1 && phase != 6)
        return;

    const u32 isEntering = (phase == 1) ? 1u : 0u;
    const u32 nextMode = readU32(self, 0x40804);
    if (isEntering != 0u)
        writeU32(self, 0x40800, nextMode);

    if (nextMode == 1u)
        botw::abi::call<void>(kFnTransitionMode1, self, isEntering);
    else if (nextMode == 2u)
        botw::abi::call<void>(kFnTransitionMode2, self, isEntering);
    else if (nextMode == 3u)
        botw::abi::call<void>(kFnTransitionMode3, self, isEntering);
    else if (nextMode == 4u)
        botw::abi::call<void>(kFnTransitionMode4, self, isEntering);

    const s32 finalMode = readS32(self, 0x40804);
    if (finalMode == 4) {
        if (isEntering != 0u) {
            botw::abi::call<void>(kFnSyncPauseState, self);
            writeS32(self, 0x40808, 2);
        } else {
            botw::abi::call<void>(kFnSyncModeExit, self);
            writeS32(self, 0x40808, 7);
        }
    } else if (isEntering != 0u) {
        botw::abi::call<void>(kFnOnEnterActiveMode, self);
        botw::abi::call<void>(kFnSyncPauseState, self);
        writeS32(self, 0x40808, 2);
    } else {
        botw::abi::call<void>(kFnFinishModeExit, self);
        botw::abi::call<void>(kFnSyncModeExit, self);
        writeS32(self, 0x40808, 7);
    }
#else
    static_cast<void>(self);
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03049190, &ksys::finishUiModeExit03049190);
BOTW_EXPORT(0x03049fac, &ksys::constructUiManager03049fac);
BOTW_EXPORT(0x03050380, &ksys::updateStageUiType03050380);
BOTW_EXPORT(0x03052fe8, &ksys::updateUiOverlayStates03052fe8);
BOTW_EXPORT(0x03055ba8, &ksys::updateUiInputAndModes03055ba8);
