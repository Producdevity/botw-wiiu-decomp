#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0382ccd0 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kEmptyCStrAddr = 0x10263a00u;

constexpr u32 kStrUpdraftAddr = 0x10323c34u;
constexpr u32 kStrNpcAddr = 0x10323c3cu;
constexpr u32 kStrRodAddr = 0x10323c40u;
constexpr u32 kStrGolemAddr = 0x10323c44u;
constexpr u32 kStrHorseAddr = 0x10323c4cu;
constexpr u32 kStrBipedAddr = 0x10323c54u;
constexpr u32 kStrPlayerAddr = 0x10323c5cu;
constexpr u32 kStrWeaponAddr = 0x10323c64u;
constexpr u32 kStrCameraPropAddr = 0x10323c6cu;
constexpr u32 kStrGolemLittleAddr = 0x10323c74u;
constexpr u32 kStrChildDeviceAddr = 0x10323c80u;
constexpr u32 kStrEnvironmentAddr = 0x10323c8cu;
constexpr u32 kStrQuadrupedAddr = 0x10323c98u;
constexpr u32 kStrEventCtrlAddr = 0x10323ca4u;
constexpr u32 kStrEnvSeEmitPointAddr = 0x10323cb0u;
constexpr u32 kStrGuardianAddr = 0x10323cc0u;
constexpr u32 kStrSiteBossAddr = 0x10323cccu;
constexpr u32 kStrBipedEnemyAddr = 0x10323cd8u;
constexpr u32 kStrBipedEventCtrlAddr = 0x10323ce4u;
constexpr u32 kStrChemicalWeaponAddr = 0x10323cf4u;
constexpr u32 kStrFirePillarAddr = 0x10323d04u;
constexpr u32 kStrAssassinSeniorAddr = 0x10323d10u;
constexpr u32 kStrPropSlot26Addr = 0x10323d20u;
constexpr u32 kStrConstrainedActorAddr = 0x10323d2cu;
constexpr u32 kStrRemainsEnvAddr = 0x10323d40u;
constexpr u32 kStrMotorcycleAddr = 0x10323d4cu;

constexpr u32 kGlobalXLinkInfoMgrAddr = 0x1047c690u;
constexpr u32 kGlobalXLinkMgrAddr = 0x1047c6e0u;

constexpr u32 kFnGetActorNameSafeStr = 0x03798bf0u;
constexpr u32 kFnDestroyTrivialObj = 0x0382d404u;
constexpr u32 kFnConstructSafeStr = 0x0382d418u;
constexpr u32 kFnCompareSafeStr = 0x0382d468u;
constexpr u32 kFnSetFlagBit = 0x0382d55cu;
constexpr u32 kFnClearFlagBit = 0x0382d574u;
constexpr u32 kFnGetPropTableName = 0x03834bbcu;

struct PropTableMatchEntry {
    u32 strAddr;
    u32 tableOff;
    u32 flagOrMask;
    u32 flagAndMask;
};

constexpr PropTableMatchEntry kInlinePropTableEntries[21] = {
    {kStrPlayerAddr, 0x10u, 0u, 0xffffffffu},
    {kStrGuardianAddr, 0x2cu, 0u, 0xffffffffu},
    {kStrGolemAddr, 0x30u, 0u, 0xffffffffu},
    {kStrGolemLittleAddr, 0x34u, 0u, 0xffffffffu},
    {kStrSiteBossAddr, 0x38u, 0u, 0xffffffffu},
    {kStrHorseAddr, 0x28u, 0u, 0xffffffffu},
    {kStrBipedAddr, 0x0cu, 0u, 0xffffffffu},
    {kStrBipedEnemyAddr, 0x14u, 0u, 0xffffffffu},
    {kStrBipedEventCtrlAddr, 0x1cu, 0u, 0xffffffffu},
    {kStrNpcAddr, 0x20u, 0x00800000u, 0xffffffffu},
    {kStrQuadrupedAddr, 0x24u, 0u, 0xffffffffu},
    {kStrWeaponAddr, 0x40u, 0u, 0xffffffffu},
    {kStrRodAddr, 0x44u, 0u, 0xffffffffu},
    {kStrChemicalWeaponAddr, 0x48u, 0u, 0xffffffffu},
    {kStrUpdraftAddr, 0x54u, 0u, 0xffffffffu},
    {kStrFirePillarAddr, 0x58u, 0u, 0xffffffffu},
    {kStrCameraPropAddr, 0x4cu, 0u, 0xffffffffu},
    {kStrEventCtrlAddr, 0x50u, 0u, 0xffffffffu},
    {kStrAssassinSeniorAddr, 0x18u, 0u, 0xffffffffu},
    {kStrChildDeviceAddr, 0x3cu, 0u, 0xffffffffu},
    {kStrPropSlot26Addr, 0x68u, 0u, 0xfffffffdu},
};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

inline void callSafeStrAssureTerm(u8* safeStr) {
    const u32 vtbl = readU32(addGuestOffset(safeStr, 4u));
    callVoid(readGuestU32(vtbl + 0x1cu), safeStr);
}

inline bool compareSafeStrLiteralExact(u8* lhsStr, u32 litAddr, bool destroyTmp) {
    botw::GuestLocal<std::array<u8, 8>> tmpStr;
    u8* const tmp = tmpStr.ptr()->data();
    writeU32(tmp, litAddr);
    writeU32(addGuestOffset(tmp, 4u), kSafeStringVtblAddr);

    callSafeStrAssureTerm(lhsStr);
    callSafeStrAssureTerm(lhsStr);
    u8* const pA = readPtr(lhsStr);
    callSafeStrAssureTerm(tmp);
    u8* const pB = readPtr(tmp);

    bool equal = true;
    if (pA != pB) {
        const u8 term = readGuestU8(kEmptyCStrAddr);
        u8* const curA = readPtr(lhsStr);
        u8* const curB = readPtr(tmp);
        for (u32 i = 0u; i < 0x80000u; ++i) {
            const u8 a = readU8(addGuestOffset(curA, i));
            const u8 b = readU8(addGuestOffset(curB, i));
            if (a != b) {
                equal = false;
                break;
            }
            if (a == term) {
                break;
            }
        }
    }
    if (destroyTmp) {
        callVoid(kFnDestroyTrivialObj, tmp, 2u);
    }
    return equal;
}

inline bool compareSafeStrStrictEq(u8* lhsStr, u32 litAddr) {
    botw::GuestLocal<std::array<u8, 8>> tmpStr;
    u8* const tmp = tmpStr.ptr()->data();
    writeU32(tmp, litAddr);
    writeU32(addGuestOffset(tmp, 4u), kSafeStringVtblAddr);

    callSafeStrAssureTerm(lhsStr);
    callSafeStrAssureTerm(lhsStr);
    u8* const pA = readPtr(lhsStr);
    callSafeStrAssureTerm(tmp);
    u8* const pB = readPtr(tmp);
    if (pA == pB) {
        return true;
    }

    const u8 term = readGuestU8(kEmptyCStrAddr);
    u8* const curA = readPtr(lhsStr);
    u8* const curB = readPtr(tmp);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 a = readU8(addGuestOffset(curA, i));
        const u8 b = readU8(addGuestOffset(curB, i));
        if (a != b) {
            return false;
        }
        if (a == term) {
            return true;
        }
    }
    return false;
}

inline bool compareSafeStrViaHelper(u8* lhsStr, u32 litAddr) {
    botw::GuestLocal<std::array<u8, 8>> tmpStr;
    u8* const tmp = callPtr(kFnConstructSafeStr, tmpStr.ptr()->data(), guestPtr(litAddr));
    const s32 cmp = callS32(kFnCompareSafeStr, lhsStr, tmp);
    callVoid(kFnDestroyTrivialObj, tmpStr.ptr()->data(), 2u);
    return cmp == 0;
}

} // namespace detail_0382ccd0
#endif

namespace ksys {

void resolveXLinkPropertyTable_03825794(u8* self, u8* settingHandle, u8* outTablePtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0382ccd0;

    u8* const xlinkMgr = readGuestPtr(kGlobalXLinkMgrAddr);
    writeU32(addGuestOffset(self, 0x90u), readU32(addGuestOffset(self, 0x90u)) | 0x01000000u);

    const s32 userType = readS32(addGuestOffset(self, 0x94u));
    if (userType == 1) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x04u)));
        return;
    }
    if (userType == 2) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(tables));
        return;
    }

    u8* const actor = readPtr(addGuestOffset(self, 0x04u));
    if (actor != nullptr) {
        u8* const actorNameStr = callPtr(kFnGetActorNameSafeStr, actor);
        if (compareSafeStrStrictEq(actorNameStr, kStrEnvSeEmitPointAddr)) {
            u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
            writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x60u)));
            writeU32(addGuestOffset(self, 0x90u),
                     readU32(addGuestOffset(self, 0x90u)) & 0xfefffffdu);
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> propNameBuf;
    u8* const propName = propNameBuf.ptr()->data();
    callVoid(kFnGetPropTableName, readGuestPtr(kGlobalXLinkInfoMgrAddr), propName, settingHandle);
    writeU32(addGuestOffset(self, 0x90u), readU32(addGuestOffset(self, 0x90u)) | 2u);

    for (const PropTableMatchEntry& entry : kInlinePropTableEntries) {
        if (compareSafeStrLiteralExact(propName, entry.strAddr, false)) {
            u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
            writeU32(outTablePtr, readU32(addGuestOffset(tables, entry.tableOff)));
            if (entry.flagOrMask != 0u || entry.flagAndMask != 0xffffffffu) {
                writeU32(addGuestOffset(self, 0x90u),
                         (readU32(addGuestOffset(self, 0x90u)) | entry.flagOrMask) &
                             entry.flagAndMask);
            }
            callVoid(kFnDestroyTrivialObj, propName, 2u);
            return;
        }
    }

    if (compareSafeStrLiteralExact(propName, kStrEnvironmentAddr, true)) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x6cu)));
        callVoid(kFnClearFlagBit, addGuestOffset(self, 0x90u), 1u);
        callVoid(kFnDestroyTrivialObj, propName, 2u);
        return;
    }

    if (compareSafeStrViaHelper(propName, kStrConstrainedActorAddr)) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x5cu)));
        callVoid(kFnSetFlagBit, addGuestOffset(self, 0x90u), 22u);
        callVoid(kFnDestroyTrivialObj, propName, 2u);
        return;
    }

    if (compareSafeStrViaHelper(propName, kStrRemainsEnvAddr)) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x70u)));
        callVoid(kFnClearFlagBit, addGuestOffset(self, 0x90u), 1u);
        callVoid(kFnDestroyTrivialObj, propName, 2u);
        return;
    }

    if (compareSafeStrViaHelper(propName, kStrEnvSeEmitPointAddr)) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x60u)));
        callVoid(kFnClearFlagBit, addGuestOffset(self, 0x90u), 1u);
        callVoid(kFnClearFlagBit, addGuestOffset(self, 0x90u), 24u);
        callVoid(kFnDestroyTrivialObj, propName, 2u);
        return;
    }

    if (compareSafeStrViaHelper(propName, kStrMotorcycleAddr)) {
        u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
        writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x64u)));
        callVoid(kFnDestroyTrivialObj, propName, 2u);
        return;
    }

    u8* const tables = readPtr(addGuestOffset(xlinkMgr, 0x110u));
    writeU32(outTablePtr, readU32(addGuestOffset(tables, 0x08u)));
    callVoid(kFnDestroyTrivialObj, propName, 2u);
#else
    (void)self;
    (void)settingHandle;
    (void)outTablePtr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03825794, &ksys::resolveXLinkPropertyTable_03825794);
