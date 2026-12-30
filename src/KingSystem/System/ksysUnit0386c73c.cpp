#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0386c73c {

constexpr u32 kFnHasActorTag = 0x03394870u;
constexpr u32 kFnCheckPreyActorFlag = 0x033983e0u;
constexpr u32 kFnGetGlobalSearchKey = 0x033a430cu;
constexpr u32 kFnCheckRigidBodyAttr = 0x034921acu;
constexpr u32 kFnGetRigidBodyFlags = 0x03492f78u;
constexpr u32 kFnCheckActorComponent = 0x03743a58u;
constexpr u32 kFnGetActorProfileName = 0x03798bf0u;
constexpr u32 kFnFindActorRigidBodyList = 0x037a7ef0u;
constexpr u32 kFnDestroySafeString = 0x0386c77cu;
constexpr u32 kFnConstructSafeString = 0x0386c790u;
constexpr u32 kFnSafeStringIncludes = 0x0386c7e0u;
constexpr u32 kFnSafeStringEquals = 0x0386c99cu;
constexpr u32 kFnGetActorSubComponent = 0x0386ca84u;
constexpr u32 kFnNotifySubComponent = 0x0386ca8cu;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kRigidBodyRttiDescAddr = 0x103291b0u;
constexpr u32 kRigidBodyARttiFlagAddr = 0x10486598u;
constexpr u32 kRigidBodyARttiObjAddr = 0x10486cb0u;
constexpr u32 kRigidBodyBRttiFlagAddr = 0x1048c2b8u;
constexpr u32 kRigidBodyBRttiObjAddr = 0x104915e8u;

constexpr u32 kTagExcludedA = 0x74831ee0u;
constexpr u32 kTagPriorityEnemy = 0x22bcdf34u;
constexpr u32 kTagMapSpecialA = 0xff2ecb67u;
constexpr u32 kTagMapSpecialB = 0x2b533845u;
constexpr u32 kTagMapSpecialC = 0x2ad7fb13u;
constexpr u32 kTagNpcExcluded = 0xb7b6e8f6u;
constexpr u32 kTagDefaultExcluded = 0xa86b29f1u;
constexpr u32 kTagEnemySpecial = 0xd679f846u;
constexpr u32 kTagPreySpecial = 0xfa5c683eu;
constexpr u32 kTagGiantEnemySpecial = 0x2bc52291u;
constexpr u32 kTagItemSpecial = 0xf535e420u;

constexpr std::array<u32, 4> kMapProfileLiterals9ac8 = {
    0x10329334u,
    0x103293f0u,
    0x103293acu,
    0x10329400u,
};

constexpr std::array<u32, 4> kNpcVoiceLiterals = {
    0x10329344u,
    0x10329424u,
    0x10329434u,
    0x10329448u,
};

constexpr std::array<u32, 5> kExcludedTagProfiles = {
    0x103292f8u, 0x10329458u, 0x10329300u, 0x10329464u, 0x10329314u,
};

constexpr std::array<u32, 2> kExcludedHorsePartProfiles = {
    0x10329364u,
    0x10329370u,
};

constexpr std::array<u32, 7> kExcludedArmorProfiles = {
    0x103293c0u, 0x1032948cu, 0x10329498u, 0x103294a4u, 0x1032937cu, 0x10329388u, 0x10329394u,
};

constexpr std::array<u32, 7> kEnemyGroupProfiles = {
    0x10329504u, 0x103295f8u, 0x10329514u, 0x10329604u, 0x10329610u, 0x1032961cu, 0x10329628u,
};

constexpr std::array<u32, 7> kWeaponGroupProfiles = {
    0x1032952cu, 0x10329590u, 0x1032954cu, 0x10329640u, 0x10329654u, 0x10329668u, 0x10329678u,
};

constexpr std::array<u32, 4> kMapProfileLiteralsAf60 = {
    0x1032953cu,
    0x10329688u,
    0x1032959cu,
    0x10329698u,
};

constexpr std::array<u32, 9> kFirewoodActorNames = {
    0x103296acu, 0x103296c0u, 0x103296d4u, 0x103296e4u, 0x10329574u,
    0x103296f0u, 0x10329708u, 0x10329720u, 0x103295b0u,
};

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

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtblAddr = readU32(safeStr, 4);
    botw::abi::call<void>(readGuestU32(vtblAddr + 0x1cu), safeStr);
}

inline bool inlinedSafeStringEquals(u8* lhs, u32 litAddr, GuestSafeString* tmp) {
    tmp->vtblAddr = kSafeStringVtblAddr;
    tmp->cstrAddr = litAddr;
    assureSafeStringTerm(lhs);
    assureSafeStringTerm(lhs);
    const u32 lhsCStr = readU32(lhs, 0);
    assureSafeStringTerm(reinterpret_cast<u8*>(tmp));
    const u32 rhsCStr = static_cast<u32>(tmp->cstrAddr);
    if (lhsCStr == rhsCStr)
        return true;

    const u8 nulChar = readGuestU8(kNullCharAddr);
    u32 lhsCur = readU32(lhs, 0);
    u32 rhsCur = static_cast<u32>(tmp->cstrAddr);
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 cL = readGuestU8(lhsCur++);
        const u8 cR = readGuestU8(rhsCur++);
        if (cL != cR)
            return false;
        if (cL == nulChar)
            return true;
    }
    return false;
}

template <std::size_t N>
inline bool matchAnyInlinedSafeString(u8* lhs, const std::array<u32, N>& literals,
                                      GuestSafeString* tmp) {
    for (u32 litAddr : literals) {
        if (inlinedSafeStringEquals(lhs, litAddr, tmp))
            return true;
    }
    return false;
}

template <std::size_t N>
inline bool matchAnyInlinedSafeStringWithDtor(u8* lhs, const std::array<u32, N>& literals,
                                              std::array<GuestSafeString, N>* temps) {
    bool matched = false;
    std::size_t builtCount = 0u;
    for (std::size_t i = 0u; i < N; ++i) {
        builtCount = i + 1u;
        if (inlinedSafeStringEquals(lhs, literals[i], &(*temps)[i])) {
            matched = true;
            break;
        }
    }
    for (std::size_t k = builtCount; k > 0u; --k) {
        botw::abi::call<void>(kFnDestroySafeString, &(*temps)[k - 1u], 2u);
    }
    return matched;
}

inline bool matchConstructedSafeString(u8* lhs, u32 litAddr, GuestSafeString* tmp) {
    u8* rhs = botw::abi::call<u8*>(kFnConstructSafeString, tmp, guestPtr(litAddr), 0u);
    const s32 eq = botw::abi::call<s32>(kFnSafeStringEquals, lhs, rhs);
    botw::abi::call<void>(kFnDestroySafeString, tmp, 2u);
    return eq != 0;
}

template <std::size_t N>
inline bool matchAnyConstructedSafeString(u8* lhs, const std::array<u32, N>& literals,
                                          std::array<GuestSafeString, N>* temps) {
    bool matched = false;
    std::size_t builtCount = 0u;
    for (std::size_t i = 0u; i < N; ++i) {
        builtCount = i + 1u;
        u8* rhs =
            botw::abi::call<u8*>(kFnConstructSafeString, &(*temps)[i], guestPtr(literals[i]), 0u);
        if (botw::abi::call<s32>(kFnSafeStringEquals, lhs, rhs) != 0) {
            matched = true;
            break;
        }
    }
    for (std::size_t k = builtCount; k > 0u; --k) {
        botw::abi::call<void>(kFnDestroySafeString, &(*temps)[k - 1u], 2u);
    }
    return matched;
}

inline s32 calcSafeStringLength(u32 strAddr, u8 nulChar) {
    s32 len = 0;
    u32 cur = strAddr;
    while (readGuestU8(cur) != nulChar) {
        ++len;
        ++cur;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

inline bool inlinedSafeStringIncludes(u8* haystack, u32 needleLitAddr, GuestSafeString* needleSS,
                                      GuestSafeString* subSS) {
    const u8 nulChar = readGuestU8(kNullCharAddr);
    needleSS->vtblAddr = kSafeStringVtblAddr;
    needleSS->cstrAddr = needleLitAddr;
    assureSafeStringTerm(haystack);
    const s32 hayLen = calcSafeStringLength(readU32(haystack, 0), nulChar);
    assureSafeStringTerm(reinterpret_cast<u8*>(needleSS));
    const s32 needleLen = calcSafeStringLength(static_cast<u32>(needleSS->cstrAddr), nulChar);

    const s32 maxPos = hayLen - needleLen;
    if (maxPos < 0)
        return false;

    const u32 defaultAssureFn = readGuestU32(kSafeStringVtblAddr + 0x1cu);
    for (s32 pos = 0; pos <= maxPos; ++pos) {
        subSS->vtblAddr = kSafeStringVtblAddr;
        subSS->cstrAddr = readU32(haystack, 0) + static_cast<u32>(pos);
        botw::abi::call<void>(defaultAssureFn, subSS);
        assureSafeStringTerm(reinterpret_cast<u8*>(subSS));
        const u32 subCStr = static_cast<u32>(subSS->cstrAddr);
        assureSafeStringTerm(reinterpret_cast<u8*>(needleSS));
        const u32 needleCStr = static_cast<u32>(needleSS->cstrAddr);
        if (subCStr == needleCStr || needleLen <= 0)
            return true;

        u32 pSub = static_cast<u32>(subSS->cstrAddr);
        u32 pNeedle = needleCStr;
        s32 rem = needleLen;
        u8 cNeedle = readGuestU8(pNeedle);
        u8 cSub = readGuestU8(pSub);
        if (cSub == cNeedle) {
            for (;;) {
                if (cSub == nulChar)
                    return true;
                --rem;
                if (rem == 0)
                    return true;
                ++pSub;
                ++pNeedle;
                cSub = readGuestU8(pSub);
                cNeedle = readGuestU8(pNeedle);
                if (cSub != cNeedle)
                    break;
            }
        }
    }
    return false;
}

} // namespace detail_0386c73c
#endif

u32 shouldRegisterAttentionActor_03869ac8(u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0386c73c;

    u8* actorNameSS = offsetGuest(actor, 4);
    u8* profileNameSS = botw::abi::call<u8*>(kFnGetActorProfileName, actor);
    if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagExcludedA) != 0)
        return 0u;
    if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagPriorityEnemy) != 0)
        return 1u;

    botw::GuestLocal<GuestSafeString> tmpA;
    botw::GuestLocal<GuestSafeString> tmpB;
    botw::GuestLocal<std::array<GuestSafeString, 2>> pairTemps;

    if (matchAnyInlinedSafeString(profileNameSS, kMapProfileLiterals9ac8, tmpA.ptr())) {
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialA) != 0)
            return 1u;
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialB) != 0)
            return 1u;
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialC) != 0)
            return 1u;
        if (botw::abi::call<s32>(kFnCheckActorComponent, readPtr(actor, 0x39c), 12u) == 0)
            return 1u;
        if (inlinedSafeStringEquals(actorNameSS, 0x10329414u, tmpA.ptr()))
            return 1u;

        u8* globalKeySS = botw::abi::call<u8*>(kFnGetGlobalSearchKey);
        assureSafeStringTerm(globalKeySS);
        u8* bodyList =
            botw::abi::call<u8*>(kFnFindActorRigidBodyList, actor, readPtr(globalKeySS, 0));
        if (bodyList == nullptr)
            return 0u;

        const s32 initialCount = readS32(bodyList, 0x0c);
        if (initialCount <= 0)
            return 0u;

        u32 curCount = static_cast<u32>(initialCount);
        u32 rem = static_cast<u32>(initialCount);
        u32 idx = 0u;
        u32 byteOff = 0u;
        botw::GuestLocal<botw::be<u32>> attrQuery;
        for (;;) {
            u8* elem = (idx < curCount)
                           ? readPtr(readPtr(bodyList, 0x14), static_cast<s32>(byteOff))
                           : nullptr;
            if (elem != nullptr) {
                if (readGuestS32(kRigidBodyARttiFlagAddr) == 0) {
                    writeGuestU32(kRigidBodyARttiObjAddr, kRigidBodyRttiDescAddr);
                    writeGuestU32(kRigidBodyARttiFlagAddr, 1u);
                }
                const u8* vtblA = readPtr(elem, 0x0c);
                if (botw::abi::call<s32>(readU32(vtblA, 0x14), elem,
                                         guestPtr(kRigidBodyARttiObjAddr)) != 0) {
                    u8* flagsPtr = botw::abi::call<u8*>(kFnGetRigidBodyFlags, elem);
                    if ((readU32(flagsPtr, 0) & 0x3fu) == 4u)
                        return 1u;
                } else {
                    if (readGuestS32(kRigidBodyBRttiFlagAddr) == 0) {
                        writeGuestU32(kRigidBodyBRttiObjAddr, kRigidBodyRttiDescAddr);
                        writeGuestU32(kRigidBodyBRttiFlagAddr, 1u);
                    }
                    const u8* vtblB = readPtr(elem, 0x0c);
                    if (botw::abi::call<s32>(readU32(vtblB, 0x14), elem,
                                             guestPtr(kRigidBodyBRttiObjAddr)) != 0) {
                        *attrQuery = 4u;
                        if (botw::abi::call<s32>(kFnCheckRigidBodyAttr, elem, attrQuery.ptr()) != 0)
                            return 1u;
                    }
                }
            }
            --rem;
            ++idx;
            byteOff += 4u;
            if (rem == 0u)
                break;
            curCount = readU32(bodyList, 0x0c);
        }
        return 0u;
    }

    if (inlinedSafeStringEquals(profileNameSS, 0x10329310u, tmpA.ptr())) {
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagNpcExcluded) != 0)
            return 0u;
        return matchAnyInlinedSafeString(actorNameSS, kNpcVoiceLiterals, tmpA.ptr()) ? 0u : 1u;
    }

    if (matchAnyInlinedSafeString(profileNameSS, kExcludedTagProfiles, tmpA.ptr()))
        return 0u;
    if (inlinedSafeStringEquals(profileNameSS, 0x10329470u, tmpA.ptr()))
        return 0u;
    if (inlinedSafeStringEquals(profileNameSS, 0x10329480u, tmpA.ptr()))
        return 0u;
    if (matchAnyInlinedSafeString(profileNameSS, kExcludedHorsePartProfiles, tmpA.ptr()))
        return 0u;
    if (matchAnyInlinedSafeString(profileNameSS, kExcludedArmorProfiles, tmpA.ptr()))
        return 0u;

    {
        bool matched = inlinedSafeStringEquals(profileNameSS, 0x1032931cu, tmpA.ptr());
        bool builtB = false;
        if (!matched) {
            u8* rhsB =
                botw::abi::call<u8*>(kFnConstructSafeString, tmpB.ptr(), guestPtr(0x103293a0u), 0u);
            builtB = true;
            matched = botw::abi::call<s32>(kFnSafeStringEquals, profileNameSS, rhsB) != 0;
        }
        if (builtB)
            botw::abi::call<void>(kFnDestroySafeString, tmpB.ptr(), 2u);
        botw::abi::call<void>(kFnDestroySafeString, tmpA.ptr(), 2u);
        if (matched)
            return 0u;
    }

    if (matchConstructedSafeString(profileNameSS, 0x10329308u, tmpA.ptr()))
        return 0u;
    if (matchAnyConstructedSafeString(profileNameSS, std::array<u32, 2>{0x103294b0u, 0x103294bcu},
                                      pairTemps.ptr())) {
        return 0u;
    }
    if (matchConstructedSafeString(profileNameSS, 0x10329354u, tmpA.ptr()))
        return 0u;
    if (matchConstructedSafeString(profileNameSS, 0x103293ccu, tmpA.ptr()))
        return 0u;
    if (matchConstructedSafeString(profileNameSS, 0x103294d0u, tmpA.ptr()))
        return 0u;
    if (matchAnyConstructedSafeString(profileNameSS, std::array<u32, 2>{0x10329324u, 0x103293dcu},
                                      pairTemps.ptr())) {
        return 0u;
    }
    if (matchConstructedSafeString(profileNameSS, 0x1032932cu, tmpA.ptr()))
        return 0u;

    if (matchConstructedSafeString(profileNameSS, 0x103294e0u, tmpA.ptr())) {
        u8* bombSS =
            botw::abi::call<u8*>(kFnConstructSafeString, tmpA.ptr(), guestPtr(0x103294ecu), 0u);
        const s32 isBomb = botw::abi::call<s32>(kFnSafeStringIncludes, actorNameSS, bombSS);
        botw::abi::call<void>(kFnDestroySafeString, tmpA.ptr(), 2u);
        return isBomb != 0 ? 1u : 0u;
    }

    return botw::abi::call<s32>(kFnHasActorTag, actor, kTagDefaultExcluded) == 0 ? 1u : 0u;
#else
    static_cast<void>(actor);
    return 0u;
#endif
}

u32 computeActorAttentionMask_0386af60(u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0386c73c;

    u8* actorNameSS = offsetGuest(actor, 4);
    u8* profileNameSS = botw::abi::call<u8*>(kFnGetActorProfileName, actor);
    if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagPriorityEnemy) != 0)
        return 8u;

    botw::GuestLocal<GuestSafeString> tmpA;
    botw::GuestLocal<GuestSafeString> tmpB;
    botw::GuestLocal<std::array<GuestSafeString, 4>> mapTemps;
    botw::GuestLocal<std::array<GuestSafeString, 9>> firewoodTemps;

    if (inlinedSafeStringEquals(profileNameSS, 0x1032950cu, tmpA.ptr()))
        return 1u;

    if (inlinedSafeStringEquals(profileNameSS, 0x103295c8u, tmpA.ptr())) {
        if (inlinedSafeStringIncludes(actorNameSS, 0x103295d4u, tmpA.ptr(), tmpB.ptr()))
            return 2u;
    }

    if (inlinedSafeStringEquals(profileNameSS, 0x103294fcu, tmpA.ptr()))
        return 4u;
    if (inlinedSafeStringEquals(profileNameSS, 0x103295e0u, tmpA.ptr()))
        return 4u;
    if (inlinedSafeStringEquals(profileNameSS, 0x103295ecu, tmpA.ptr()))
        return 0x200000u;

    if (matchAnyInlinedSafeString(profileNameSS, kEnemyGroupProfiles, tmpA.ptr())) {
        return botw::abi::call<s32>(kFnHasActorTag, actor, kTagEnemySpecial) != 0 ? 0x80u : 8u;
    }

    if (inlinedSafeStringEquals(profileNameSS, 0x10329580u, tmpA.ptr()))
        return 0x100000u;

    if (inlinedSafeStringEquals(profileNameSS, 0x1032951cu, tmpA.ptr())) {
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagPreySpecial) != 0)
            return 0x40u;
        return botw::abi::call<s32>(kFnCheckPreyActorFlag, actor) != 0 ? 0x20u : 0x10u;
    }

    if (inlinedSafeStringEquals(profileNameSS, 0x10329634u, tmpA.ptr())) {
        return botw::abi::call<s32>(kFnHasActorTag, actor, kTagGiantEnemySpecial) != 0 ? 8u
                                                                                       : 0x100u;
    }

    if (inlinedSafeStringEquals(profileNameSS, 0x103294f8u, tmpA.ptr()))
        return 0x200u;

    if (inlinedSafeStringEquals(profileNameSS, 0x10329524u, tmpA.ptr())) {
        return botw::abi::call<s32>(kFnHasActorTag, actor, kTagItemSpecial) != 0 ? 0x800u : 0x400u;
    }

    if (matchAnyInlinedSafeString(profileNameSS, kWeaponGroupProfiles, tmpA.ptr())) {
        return botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialB) != 0 ? 0x8000u
                                                                                 : 0x1000u;
    }

    if (matchAnyInlinedSafeStringWithDtor(profileNameSS, kMapProfileLiteralsAf60, mapTemps.ptr())) {
        if (matchConstructedSafeString(actorNameSS, 0x10329558u, tmpA.ptr()))
            return 0x2000u;
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialA) != 0)
            return 0x4000u;
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialB) != 0)
            return 0x8000u;
        if (botw::abi::call<s32>(kFnHasActorTag, actor, kTagMapSpecialC) != 0)
            return 0x80000u;

        if (matchAnyConstructedSafeString(actorNameSS, kFirewoodActorNames, firewoodTemps.ptr())) {
            u8* subComp = botw::abi::call<u8*>(kFnGetActorSubComponent, actor);
            if (subComp != nullptr)
                botw::abi::call<void>(kFnNotifySubComponent, subComp, 6u);
            return 0u;
        }
    }

    if (matchConstructedSafeString(profileNameSS, 0x10329730u, tmpA.ptr()))
        return 0x10000u;
    if (matchConstructedSafeString(profileNameSS, 0x10329534u, tmpA.ptr()))
        return 0x40000u;

    return 0u;
#else
    static_cast<void>(actor);
    return 0u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03869ac8, &ksys::shouldRegisterAttentionActor_03869ac8);
BOTW_EXPORT(0x0386af60, &ksys::computeActorAttentionMask_0386af60);
