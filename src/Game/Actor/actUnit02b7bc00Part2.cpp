#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02b7bc00_part2 {

constexpr u32 kFnMakeRotMtx = 0x02000afcu;
constexpr u32 kFnQueryRaycastHit = 0x02b63a3cu;
constexpr u32 kFnIsPlayerAvailable = 0x02b62bc4u;
constexpr u32 kFnGetPlayerPos = 0x02b62a40u;
constexpr u32 kFnFinalizeEffectParam = 0x02b772acu;
constexpr u32 kFnGetGlobalNameStr = 0x02de16d0u;
constexpr u32 kFnCheckFlagB = 0x02e1862cu;
constexpr u32 kFnCheckFlagA = 0x02e1865cu;
constexpr u32 kFnCheckFlagC = 0x02e1a410u;
constexpr u32 kFnAssureFixedStringTerm = 0x030b0fbcu;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnLookupEntryByName = 0x0310e7b4u;
constexpr u32 kFnGetXLinkUser = 0x0310f770u;
constexpr u32 kFnInitEffectObj = 0x031cf3d4u;
constexpr u32 kFnSetEffectNames = 0x031d1408u;
constexpr u32 kFnActorHasTag = 0x03394870u;
constexpr u32 kFnCheckActorCondB = 0x03396334u;
constexpr u32 kFnCheckActorCondC = 0x03396614u;
constexpr u32 kFnCheckActorCondD = 0x0339695cu;
constexpr u32 kFnCheckActorCondF = 0x03397c80u;
constexpr u32 kFnCheckActorCondE = 0x033981d0u;
constexpr u32 kFnSetupRaycastFilter = 0x033a5600u;
constexpr u32 kFnGetBodyLocalInfo = 0x03488cbcu;
constexpr u32 kFnGetBodyBoundBox = 0x0348c6c4u;
constexpr u32 kFnResetRaycast = 0x034c9a48u;
constexpr u32 kFnSetRaycastMaskBit = 0x034c9b4cu;
constexpr u32 kFnSetRaycastSegment = 0x034c9df4u;
constexpr u32 kFnConstructRaycast = 0x034cc1f8u;
constexpr u32 kFnDestroyRaycast = 0x034cc278u;
constexpr u32 kFnCheckRaycastBlocked = 0x034cc2ccu;
constexpr u32 kFnGetActorProfileStr = 0x03798bf0u;
constexpr u32 kFnOrientMtxToTarget = 0x037d045cu;
constexpr u32 kFnLookupXLinkSetting = 0x03834b4cu;
constexpr u32 kFnIsReactionEnemy = 0x03834d3cu;
constexpr u32 kFnIsReactionTinyEnemy = 0x03834d78u;
constexpr u32 kFnIsReactionObject = 0x03834db4u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnRotateMtx34Vec = 0x03c6fe08u;
constexpr u32 kFnMulMtx34 = 0x03c6fe90u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;

constexpr u32 kConstZeroAddr = 0x101afd00u;
constexpr u32 kConstOneAddr = 0x101afd08u;
constexpr u32 kConstHalfAddr = 0x101afd0cu;
constexpr u32 kTokenSafeStringVtblAddr = 0x101afd70u;
constexpr u32 kConstThreeAddr = 0x101b01f4u;
constexpr u32 kConstBoxInitMinAddr = 0x101b0200u;
constexpr u32 kConstRayYBiasAddr = 0x101b020cu;
constexpr u32 kConstBoxInitMaxAddr = 0x101b03f0u;
constexpr u32 kConstFallbackOffsetYAddr = 0x101b03fcu;
constexpr u32 kSpecialTargetNameAddr = 0x101b0400u;
constexpr u32 kSpecialActorNameAddr = 0x101b0410u;
constexpr u32 kConstRotScaleAddr = 0x101b0460u;
constexpr u32 kEffectTagAAddr = 0x101b0560u;
constexpr u32 kEffectKeyBaseAddr = 0x101b0564u;
constexpr u32 kEffectKeyAltAddr = 0x101b0570u;
constexpr u32 kInfoKey0Addr = 0x101b057cu;
constexpr u32 kInfoKey1Addr = 0x101b058cu;
constexpr u32 kInfoKey2Addr = 0x101b05a0u;
constexpr u32 kEffectTagBAddr = 0x101b05acu;
constexpr u32 kEffectBKey0Addr = 0x101b05b0u;
constexpr u32 kEffectBKey1Addr = 0x101b05c4u;
constexpr u32 kEffectBKey2Addr = 0x101b05d0u;
constexpr u32 kEffectBKey3Addr = 0x101b05dcu;
constexpr u32 kEffectBKey4Addr = 0x101b05e8u;
constexpr u32 kConstFallbackOffsetZAddr = 0x101b065cu;
constexpr u32 kConstRayScaleAddr = 0x101b0660u;
constexpr u32 kConstPlayerHeightOffsetAddr = 0x101b0668u;
constexpr u32 kConstOrientUpZAddr = 0x101b0670u;
constexpr u32 kConstRetryScaleAddr = 0x101b0674u;
constexpr u32 kConstVoiceProbAddr = 0x101b0754u;
constexpr u32 kDialogDefaultNameAddr = 0x101b0758u;
constexpr u32 kDialogSpecialNameAddr = 0x101b0770u;
constexpr u32 kDialogAltName0Addr = 0x101b0790u;
constexpr u32 kDialogAltName1Addr = 0x101b07b0u;
constexpr u32 kDialogVoiceDefaultAddr = 0x101b07d0u;
constexpr u32 kDialogHint0Addr = 0x101b07e4u;
constexpr u32 kDialogHint1Addr = 0x101b07f8u;
constexpr u32 kDialogVoiceRandAAddr = 0x101b080cu;
constexpr u32 kDialogVoiceRandBAddr = 0x101b0820u;
constexpr u32 kDialogVoiceSpecialAddr = 0x101b0834u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kSafeStringAssureTermAddr = 0x1026392cu;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kGlobalRandomAddr = 0x1046c948u;
constexpr u32 kActorInfoMgrAddr = 0x1046ca84u;
constexpr u32 kXLinkInfoMgrAddr = 0x1047c690u;
constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr u32 kForwardVecAddr = 0x10549df4u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline f64 readF64(const u8* ptr) {
    botw::be<f64> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f64>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, botw::host_to_guest(val)); }

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }
inline u32 readGuestU32(u32 addr) { return readU32(guestPtr(addr)); }
inline f32 readGuestF32(u32 addr) { return readF32(guestPtr(addr)); }
inline f64 readGuestF64(u32 addr) { return readF64(guestPtr(addr)); }
inline u8* readGuestPtr(u32 addr) { return readPtr(guestPtr(addr)); }

inline f32 negateF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f32 subScaledF32(f32 base, f32 dir, f32 scale) {
    volatile f32 prod = dir * scale;
    const f32 roundedProd = prod;
    volatile f32 diff = base - roundedProd;
    return diff;
}

inline f32 invSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = -std::fmaf(estSq, x, -three);
    return refined * halfEst;
}

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtbl = readU32(offsetGuestPtr(safeStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x1cu)), safeStr);
}

inline void assignSafeString(u8* dstStr, u8* srcStr) {
    const u32 vtbl = readU32(offsetGuestPtr(dstStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x14u)), dstStr, srcStr);
}

inline void assignSafeStringLiteral(u8* dstStr, u32 literalAddr) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> litBuf;
    (*litBuf)[0] = literalAddr;
    (*litBuf)[1] = kSafeStringVtblAddr;
    assignSafeString(dstStr, reinterpret_cast<u8*>(litBuf.ptr()));
}

inline bool cstringsEqual(const u8* lhs, const u8* rhs, u8 nulChar) {
    const u8* pLhs = lhs;
    const u8* pRhs = rhs;
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 cLhs = readU8(pLhs);
        const u8 cRhs = readU8(pRhs);
        if (cLhs != cRhs) {
            return false;
        }
        if (cLhs == nulChar) {
            return true;
        }
        pLhs = offsetGuestPtr(pLhs, 1u);
        pRhs = offsetGuestPtr(pRhs, 1u);
    }
    return false;
}

inline bool safeStringEqualsLiteral(u8* safeStr, u32 literalAddr, u8 nulChar) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> litBuf;
    (*litBuf)[0] = literalAddr;
    (*litBuf)[1] = kSafeStringVtblAddr;
    u8* litStr = reinterpret_cast<u8*>(litBuf.ptr());

    assureSafeStringTerm(safeStr);
    assureSafeStringTerm(safeStr);
    const u8* lhsCstr = readPtr(safeStr);
    assureSafeStringTerm(litStr);
    const u8* rhsCstr = readPtr(litStr);
    if (lhsCstr == rhsCstr) {
        return true;
    }
    return cstringsEqual(lhsCstr, rhsCstr, nulChar);
}

inline s32 boundedStrlen(const u8* cstr, u8 nulChar) {
    s32 len = 0;
    const u8* cursor = cstr;
    while (readU8(cursor) != nulChar) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline void initFixedString32(u8* fixedStr, u8 nulChar) {
    writePtr(fixedStr, offsetGuestPtr(fixedStr, 0x0cu));
    writeU32(offsetGuestPtr(fixedStr, 4u), kFixedSafeStringVtblAddr);
    writeU32(offsetGuestPtr(fixedStr, 8u), 0x20u);
    botw::abi::call<void>(kFnAssureFixedStringTerm, fixedStr);
    writeU8(readPtr(fixedStr), nulChar);
    writeU32(offsetGuestPtr(fixedStr, 4u), kTokenSafeStringVtblAddr);
}

inline void copyLiteralToFixedString(u8* fixedStr, u32 literalAddr, u8 nulChar) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> litBuf;
    (*litBuf)[0] = literalAddr;
    (*litBuf)[1] = kSafeStringVtblAddr;
    u8* litStr = reinterpret_cast<u8*>(litBuf.ptr());

    u8* dstCstr = readPtr(fixedStr);
    botw::abi::call<void>(readGuestU32(kSafeStringAssureTermAddr), litStr);
    u8* srcCstr = readPtr(litStr);
    if (dstCstr == srcCstr) {
        return;
    }
    assureSafeStringTerm(litStr);
    s32 len = boundedStrlen(readPtr(litStr), nulChar);
    const s32 cap = readS32(offsetGuestPtr(fixedStr, 8u));
    if (len >= cap) {
        len = cap - 1;
    }
    botw::abi::call<void>(kFnOSBlockMove, dstCstr, srcCstr, static_cast<u32>(len), 0u);
    writeU8(offsetGuestPtr(dstCstr, static_cast<u32>(len)), nulChar);
}

inline void computeHitAdjustedPos(std::array<f32, 3>& outPos, u8* hitPos, u8* hitNormal,
                                  const std::array<f32, 3>& basePos, u8* offsetVec, f32 scaleFactor,
                                  f32 zero, f32 half, f32 three) {
    f32 nx = readF32(hitNormal);
    f32 ny = readF32(offsetGuestPtr(hitNormal, 4u)) * half;
    f32 nz = readF32(offsetGuestPtr(hitNormal, 8u));
    writeF32(offsetGuestPtr(hitNormal, 4u), ny);

    const f32 lenSq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    if (lenSq > zero) {
        const f32 inv = invSqrt(lenSq, half, three);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        writeF32(hitNormal, nx);
        writeF32(offsetGuestPtr(hitNormal, 4u), ny);
        writeF32(offsetGuestPtr(hitNormal, 8u), nz);
    }

    const f32 offsetLen = botw::abi::call<f32>(kFnVec3Length, offsetVec);
    const f32 scaledLen = offsetLen * scaleFactor;
    nx = readF32(hitNormal) * scaledLen;
    ny = readF32(offsetGuestPtr(hitNormal, 4u)) * scaledLen;
    nz = readF32(offsetGuestPtr(hitNormal, 8u)) * scaledLen;
    writeF32(hitNormal, nx);
    writeF32(offsetGuestPtr(hitNormal, 4u), ny);
    writeF32(offsetGuestPtr(hitNormal, 8u), nz);
    if (ny < zero) {
        ny = zero;
        writeF32(offsetGuestPtr(hitNormal, 4u), zero);
    }

    const f32 midX = (readF32(hitPos) + basePos[0]) * half;
    const f32 midY = (readF32(offsetGuestPtr(hitPos, 4u)) + basePos[1]) * half;
    const f32 midZ = (readF32(offsetGuestPtr(hitPos, 8u)) + basePos[2]) * half;
    outPos[0] = midX + nx;
    outPos[1] = midY + ny;
    outPos[2] = midZ + nz;
}

} // namespace detail_02b7bc00_part2
#endif

void setupReactionParam_02b6e604(u8* outParam, u8* actor, const u8* hitInfo, u32 flagA, u32 flagB,
                                 u32 flagC, u32 flagD) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b7bc00_part2;
    const u8 nulChar = readGuestU8(kEmptyCharAddr);

    assureSafeStringTerm(offsetGuestPtr(actor, 4u));
    u8* xLinkUser = botw::abi::call<u8*>(kFnGetXLinkUser, readGuestPtr(kActorInfoMgrAddr),
                                         readPtr(offsetGuestPtr(actor, 4u)));

    botw::GuestLocal<std::array<botw::be<u32>, 2>> userStr;
    (*userStr)[0] = botw::host_to_guest(xLinkUser);
    (*userStr)[1] = kSafeStringVtblAddr;
    botw::GuestLocal<std::array<u8, 8>> settingBuf;
    botw::abi::call<void>(kFnLookupXLinkSetting, readGuestPtr(kXLinkInfoMgrAddr),
                          settingBuf.ptr()->data(), userStr.ptr()->data());

    const u32 isTinyEnemy = botw::abi::call<u32>(
        kFnIsReactionTinyEnemy, readGuestPtr(kXLinkInfoMgrAddr), settingBuf.ptr()->data());
    const u32 isEnemy = botw::abi::call<u32>(kFnIsReactionEnemy, readGuestPtr(kXLinkInfoMgrAddr),
                                             settingBuf.ptr()->data());
    const u32 isObject = botw::abi::call<u32>(kFnIsReactionObject, readGuestPtr(kXLinkInfoMgrAddr),
                                              settingBuf.ptr()->data());
    const u32 hasTagFa5c = botw::abi::call<u32>(kFnActorHasTag, actor, 0xfa5c683eu);

    u32 targetKind = 5u;
    if (isTinyEnemy != 0u) {
        targetKind = 4u;
    } else if (isObject != 0u) {
        targetKind = 5u;
    } else if (botw::abi::call<u32>(kFnActorHasTag, actor, 0x319c67f0u) != 0u) {
        targetKind = 9u;
    } else {
        bool isCategory3 = true;
        if (isEnemy == 0u) {
            if (botw::abi::call<u32>(kFnCheckActorCondD, actor) != 0u ||
                botw::abi::call<u32>(kFnCheckActorCondE, actor) != 0u ||
                botw::abi::call<u32>(kFnCheckActorCondF, actor) != 0u) {
                if (hasTagFa5c != 0u) {
                    isCategory3 = false;
                }
            } else {
                u8* profileStr = botw::abi::call<u8*>(kFnGetActorProfileStr, actor);
                if (safeStringEqualsLiteral(profileStr, kSpecialTargetNameAddr, nulChar)) {
                    if (botw::abi::call<u32>(kFnActorHasTag, actor, 0xe0194f30u) != 0u &&
                        readU8(offsetGuestPtr(hitInfo, 0x20u)) != 0u) {
                        isCategory3 = false;
                    } else if (hasTagFa5c != 0u) {
                        isCategory3 = false;
                    }
                } else {
                    isCategory3 = false;
                }
            }
        }
        if (isCategory3) {
            targetKind = 3u;
        } else if (botw::abi::call<u32>(kFnCheckActorCondB, actor) != 0u) {
            targetKind = 1u;
        } else if ((botw::abi::call<u32>(kFnCheckActorCondC, actor) | hasTagFa5c) != 0u) {
            targetKind = 2u;
        } else if (safeStringEqualsLiteral(offsetGuestPtr(actor, 4u), kSpecialActorNameAddr,
                                           nulChar)) {
            targetKind = 8u;
        } else {
            targetKind = 5u;
        }
    }

    const u32 hit0 = readU32(hitInfo);
    u32 hitType = 1u;
    if (hit0 == 18u) {
        hitType = 7u;
    } else if (readU8(offsetGuestPtr(hitInfo, 0x1au)) != 0u) {
        hitType = 6u;
    } else {
        const u32 hit4 = readU32(offsetGuestPtr(hitInfo, 4u));
        if (hit4 == 13u) {
            hitType = 5u;
        } else if ((hit4 >= 9u && hit4 <= 12u) || hit4 == 14u ||
                   readU8(offsetGuestPtr(hitInfo, 0x21u)) != 0u) {
            hitType = 4u;
        } else if (hit0 == 3u) {
            hitType = 3u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x1du)) != 0u) {
            hitType = 2u;
        } else {
            hitType = 1u;
        }
    }

    bool forceLevel3 = true;
    if (flagA == 0u || flagB == 0u) {
        if (botw::abi::call<u32>(kFnActorHasTag, actor, 0xfa5c683eu) == 0u &&
            (readS32(offsetGuestPtr(hitInfo, 8u)) > 0 ||
             readS32(offsetGuestPtr(hitInfo, 4u)) > 28)) {
            if (readU8(offsetGuestPtr(hitInfo, 0x20u)) != 0u) {
                u8* profileStr = botw::abi::call<u8*>(kFnGetActorProfileStr, actor);
                if (!safeStringEqualsLiteral(profileStr, kSpecialTargetNameAddr, nulChar)) {
                    forceLevel3 = false;
                }
            } else {
                forceLevel3 = false;
            }
        }
    }

    u32 reactionLevel = 1u;
    if (forceLevel3) {
        reactionLevel = 3u;
    } else {
        const u32 hit4 = readU32(offsetGuestPtr(hitInfo, 4u));
        if (hit4 == 23u) {
            reactionLevel = 7u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x14u)) != 0u) {
            reactionLevel = 9u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x1bu)) != 0u) {
            reactionLevel = 4u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x16u)) != 0u) {
            reactionLevel = 5u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x15u)) != 0u) {
            reactionLevel = 6u;
        } else if (readU8(offsetGuestPtr(hitInfo, 0x22u)) != 0u) {
            reactionLevel = 8u;
        } else if (readU32(hitInfo) == 16u) {
            reactionLevel = 11u;
        } else if (readU32(hitInfo) == 4u) {
            reactionLevel = 10u;
        } else if ((hit4 >= 21u && hit4 <= 22u) || hit4 == 27u || (hit4 >= 30u && hit4 <= 31u) ||
                   hit4 == 34u) {
            reactionLevel = 2u;
        } else {
            reactionLevel = 1u;
        }
    }

    u32 guardState = 0u;
    if (readU8(offsetGuestPtr(hitInfo, 0x1eu)) != 0u || flagD != 0u) {
        if (flagC != 0u) {
            guardState = 3u;
        } else {
            guardState = botw::abi::call<u32>(kFnActorHasTag, actor, 0x17044493u) != 0u ? 2u : 1u;
        }
    }

    if (readU8(offsetGuestPtr(hitInfo, 0x23u)) != 0u) {
        writeU8(offsetGuestPtr(outParam, 0x9cu),
                static_cast<u8>(readU8(offsetGuestPtr(outParam, 0x9cu)) | 0x10u));
    }

    const u32 actorVtbl = readU32(offsetGuestPtr(actor, 0xe8u));
    u8* lifePtr = botw::abi::call<u8*>(readU32(guestPtr(actorVtbl + 0x2bcu)), actor);
    if (lifePtr != nullptr && readS32(lifePtr) <= 0) {
        u8* profileStr = botw::abi::call<u8*>(kFnGetActorProfileStr, actor);
        if (!safeStringEqualsLiteral(profileStr, kSpecialTargetNameAddr, nulChar)) {
            writeU8(offsetGuestPtr(outParam, 0x9cu),
                    static_cast<u8>(readU8(offsetGuestPtr(outParam, 0x9cu)) | 1u));
        }
    }

    writeU32(offsetGuestPtr(outParam, 0x88u), guardState);
    writeU32(offsetGuestPtr(outParam, 0x7cu), targetKind);
    writeU32(offsetGuestPtr(outParam, 0x78u), reactionLevel);
    writeU32(offsetGuestPtr(outParam, 0x74u), hitType);
    writeU32(offsetGuestPtr(outParam, 0x90u), readU32(offsetGuestPtr(hitInfo, 0x10u)));

    u8 flags9c = readU8(offsetGuestPtr(outParam, 0x9cu));
    if (readU8(offsetGuestPtr(hitInfo, 0x24u)) != 0u) {
        flags9c = static_cast<u8>(flags9c | 0x20u);
    } else {
        flags9c = static_cast<u8>(flags9c & ~0x20u);
    }
    writeU8(offsetGuestPtr(outParam, 0x9cu), flags9c);

    if (readU8(offsetGuestPtr(hitInfo, 0x25u)) != 0u) {
        flags9c = static_cast<u8>(flags9c | 0x40u);
    } else {
        flags9c = static_cast<u8>(flags9c & ~0x40u);
    }
    writeU8(offsetGuestPtr(outParam, 0x9cu), flags9c);
#else
    (void)outParam;
    (void)actor;
    (void)hitInfo;
    (void)flagA;
    (void)flagB;
    (void)flagC;
    (void)flagD;
#endif
}

void initActorEffectA_02b772bc(u8* self, u8* actor, u32 isSpecial, u32 markFlag, u8* param) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b7bc00_part2;
    (void)isSpecial;
    const u8 nulChar = readGuestU8(kEmptyCharAddr);

    botw::GuestLocal<std::array<u8, 0x2cu>> strABuf;
    botw::GuestLocal<std::array<u8, 0x2cu>> strBBuf;
    u8* strA = strABuf.ptr()->data();
    u8* strB = strBBuf.ptr()->data();
    initFixedString32(strA, nulChar);
    initFixedString32(strB, nulChar);

    assureSafeStringTerm(offsetGuestPtr(actor, 4u));
    bool hasKey =
        botw::abi::call<u32>(kFnLookupEntryByName, readGuestPtr(kActorInfoMgrAddr),
                             readPtr(offsetGuestPtr(actor, 4u)), guestPtr(kInfoKey0Addr)) != 0u;
    if (!hasKey) {
        assureSafeStringTerm(offsetGuestPtr(actor, 4u));
        hasKey =
            botw::abi::call<u32>(kFnLookupEntryByName, readGuestPtr(kActorInfoMgrAddr),
                                 readPtr(offsetGuestPtr(actor, 4u)), guestPtr(kInfoKey1Addr)) != 0u;
    }
    if (!hasKey) {
        assureSafeStringTerm(offsetGuestPtr(actor, 4u));
        hasKey =
            botw::abi::call<u32>(kFnLookupEntryByName, readGuestPtr(kActorInfoMgrAddr),
                                 readPtr(offsetGuestPtr(actor, 4u)), guestPtr(kInfoKey2Addr)) != 0u;
    }

    copyLiteralToFixedString(strA, kEffectKeyBaseAddr, nulChar);
    copyLiteralToFixedString(strB, hasKey ? kEffectKeyAltAddr : kEffectKeyBaseAddr, nulChar);

    assureSafeStringTerm(strA);
    u8* strACstr = readPtr(strA);
    assureSafeStringTerm(strB);
    u8* strBCstr = readPtr(strB);
    botw::abi::call<void>(kFnInitEffectObj, self, strACstr, strBCstr, guestPtr(kEffectTagAAddr));
    writePtr(self, actor);
    if (markFlag != 0u) {
        writeU8(offsetGuestPtr(self, 4u), 1u);
    }
    botw::abi::call<void>(kFnFinalizeEffectParam, readPtr(offsetGuestPtr(self, 0x10cu)), param);
#else
    (void)self;
    (void)actor;
    (void)isSpecial;
    (void)markFlag;
    (void)param;
#endif
}

void initActorEffectB_02b77adc(u8* self, u8* nameStr, u32 flagA, u32 flagB, u32 markFlag,
                               u8* param) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b7bc00_part2;
    const u8 nulChar = readGuestU8(kEmptyCharAddr);

    botw::GuestLocal<std::array<u8, 0x2cu>> strABuf;
    botw::GuestLocal<std::array<u8, 0x2cu>> strBBuf;
    u8* strA = strABuf.ptr()->data();
    u8* strB = strBBuf.ptr()->data();
    initFixedString32(strA, nulChar);
    initFixedString32(strB, nulChar);

    u32 litA = kEffectBKey3Addr;
    u32 litB = kEffectBKey3Addr;
    if (flagA != 0u) {
        if (flagB != 0u) {
            litA = kEffectBKey1Addr;
            litB = kEffectBKey0Addr;
        } else {
            litA = kEffectBKey2Addr;
            litB = kEffectBKey2Addr;
        }
    } else if (flagB != 0u) {
        litA = kEffectBKey1Addr;
        litB = kEffectBKey4Addr;
    }

    copyLiteralToFixedString(strA, litA, nulChar);
    copyLiteralToFixedString(strB, litB, nulChar);

    assureSafeStringTerm(strA);
    u8* strACstr = readPtr(strA);
    assureSafeStringTerm(strB);
    u8* strBCstr = readPtr(strB);
    botw::abi::call<void>(kFnInitEffectObj, self, strACstr, strBCstr, guestPtr(kEffectTagBAddr));
    if (markFlag != 0u) {
        writeU8(offsetGuestPtr(self, 4u), 1u);
    }

    u8* obj10c = readPtr(offsetGuestPtr(self, 0x10cu));
    assureSafeStringTerm(nameStr);
    botw::GuestLocal<std::array<botw::be<u32>, 2>> argA;
    (*argA)[0] = readU32(nameStr);
    (*argA)[1] = kSafeStringVtblAddr;

    u8* globalStr = botw::abi::call<u8*>(kFnGetGlobalNameStr);
    assureSafeStringTerm(globalStr);
    botw::GuestLocal<std::array<botw::be<u32>, 2>> argB;
    (*argB)[0] = readU32(globalStr);
    (*argB)[1] = kSafeStringVtblAddr;

    botw::abi::call<void>(kFnSetEffectNames, obj10c, argA.ptr()->data(), argB.ptr()->data());
    botw::abi::call<void>(kFnFinalizeEffectParam, obj10c, param);
#else
    (void)self;
    (void)nameStr;
    (void)flagA;
    (void)flagB;
    (void)markFlag;
    (void)param;
#endif
}

void adjustEffectPlacement_02b787dc(u8* outMtx, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b7bc00_part2;
    u8* sub = readPtr(offsetGuestPtr(readPtr(offsetGuestPtr(actor, 0x39cu)), 0x78u));
    const u32 count = readU32(offsetGuestPtr(sub, 0x240u));
    u8* arr = readPtr(offsetGuestPtr(sub, 0x244u));
    if (count > 9u) {
        arr = offsetGuestPtr(arr, 36u);
    }
    u8* entry = readPtr(arr);
    const f32 rotScale = readGuestF32(kConstRotScaleAddr);

    botw::GuestLocal<std::array<botw::be<f32>, 3>> rotAngles;
    (*rotAngles)[0] = readF32(offsetGuestPtr(entry, 0x1bcu)) * rotScale;
    (*rotAngles)[1] = readF32(offsetGuestPtr(entry, 0x1c0u)) * rotScale;
    (*rotAngles)[2] = readF32(offsetGuestPtr(entry, 0x1c4u)) * rotScale;

    botw::GuestLocal<std::array<u8, 0x30u>> rotMtx;
    botw::abi::call<void>(kFnMakeRotMtx, rotMtx.ptr()->data(), rotAngles.ptr()->data(),
                          guestPtr(kZeroVecAddr));
    botw::abi::call<void>(kFnMulMtx34, outMtx, rotMtx.ptr()->data(), outMtx);

    const f32 zero = readGuestF32(kConstZeroAddr);
    const f32 half = readGuestF32(kConstHalfAddr);
    const f32 three = readGuestF32(kConstThreeAddr);
    u8* body = readPtr(offsetGuestPtr(actor, 0xf4u));

    botw::GuestLocal<std::array<botw::be<f32>, 3>> offsetVec;
    std::array<f32, 3> basePos{};
    if (body != nullptr) {
        botw::GuestLocal<std::array<botw::be<f32>, 6>> bbox;
        const f32 initMin = readGuestF32(kConstBoxInitMinAddr);
        const f32 initMax = readGuestF32(kConstBoxInitMaxAddr);
        (*bbox)[0] = initMin;
        (*bbox)[1] = initMin;
        (*bbox)[2] = initMin;
        (*bbox)[3] = initMax;
        (*bbox)[4] = initMax;
        (*bbox)[5] = initMax;
        botw::abi::call<void>(kFnGetBodyBoundBox, body, bbox.ptr()->data());

        botw::GuestLocal<std::array<botw::be<u32>, 3>> bodyInfo;
        botw::abi::call<void>(kFnGetBodyLocalInfo, bodyInfo.ptr()->data(), body);

        (*offsetVec)[0] = std::bit_cast<f32>(static_cast<u32>((*bodyInfo)[0]));
        (*offsetVec)[1] = zero;
        (*offsetVec)[2] = static_cast<f32>((*bbox)[5]) - static_cast<f32>((*bbox)[2]);
        botw::abi::call<void>(kFnRotateMtx34Vec, outMtx, offsetVec.ptr()->data(),
                              offsetVec.ptr()->data());

        basePos[0] = readF32(offsetGuestPtr(outMtx, 0x0cu));
        basePos[1] = readF32(offsetGuestPtr(outMtx, 0x1cu));
        basePos[2] = readF32(offsetGuestPtr(outMtx, 0x2cu));
        (*offsetVec)[1] =
            negateF32((static_cast<f32>((*bbox)[4]) - static_cast<f32>((*bbox)[1])) * half);
    } else {
        (*offsetVec)[0] = zero;
        (*offsetVec)[1] = zero;
        (*offsetVec)[2] = readGuestF32(kConstFallbackOffsetZAddr);
        botw::abi::call<void>(kFnRotateMtx34Vec, outMtx, offsetVec.ptr()->data(),
                              offsetVec.ptr()->data());

        basePos[0] = readF32(offsetGuestPtr(outMtx, 0x0cu));
        basePos[1] = readF32(offsetGuestPtr(outMtx, 0x1cu));
        basePos[2] = readF32(offsetGuestPtr(outMtx, 0x2cu));
        (*offsetVec)[1] = readGuestF32(kConstFallbackOffsetYAddr);
    }

    const f32 offX = static_cast<f32>((*offsetVec)[0]);
    const f32 offY = static_cast<f32>((*offsetVec)[1]);
    const f32 offZ = static_cast<f32>((*offsetVec)[2]);
    const f32 rayScale = readGuestF32(kConstRayScaleAddr);
    const f32 yBias = readGuestF32(kConstRayYBiasAddr);

    std::array<f32, 3> outPos{basePos[0] - offX, basePos[1] - offY, basePos[2] - offZ};

    botw::GuestLocal<std::array<botw::be<f32>, 3>> rayStart;
    (*rayStart)[0] = basePos[0];
    (*rayStart)[1] = basePos[1] + yBias;
    (*rayStart)[2] = basePos[2];

    botw::GuestLocal<std::array<botw::be<f32>, 3>> rayEnd;
    (*rayEnd)[0] = subScaledF32(basePos[0], offX, rayScale);
    (*rayEnd)[1] = subScaledF32(basePos[1], offY, rayScale) + yBias;
    (*rayEnd)[2] = subScaledF32(basePos[2], offZ, rayScale);

    botw::GuestLocal<std::array<u8, 0xa0u>> raycastBuf;
    u8* raycast = raycastBuf.ptr()->data();
    botw::GuestLocal<botw::be<u32>> maskArg;
    *maskArg = 15u;
    botw::abi::call<void>(kFnConstructRaycast, raycast, 0u, maskArg.ptr());
    botw::abi::call<void>(kFnSetupRaycastFilter, raycast);

    botw::GuestLocal<botw::be<u32>> bitArg;
    *bitArg = 0u;
    botw::abi::call<void>(kFnSetRaycastMaskBit, raycast, bitArg.ptr());
    botw::abi::call<void>(kFnSetRaycastSegment, raycast, rayStart.ptr()->data(),
                          rayEnd.ptr()->data());

    botw::GuestLocal<std::array<botw::be<f32>, 3>> hitPos;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> hitNormal;
    if (botw::abi::call<u32>(kFnQueryRaycastHit, raycast, hitPos.ptr()->data(),
                             hitNormal.ptr()->data(), 0u) != 0u) {
        computeHitAdjustedPos(outPos, reinterpret_cast<u8*>(hitPos.ptr()),
                              reinterpret_cast<u8*>(hitNormal.ptr()), basePos,
                              reinterpret_cast<u8*>(offsetVec.ptr()), half, zero, half, three);

        botw::GuestLocal<std::array<botw::be<f32>, 3>> probeStart;
        (*probeStart)[0] = outPos[0];
        (*probeStart)[1] = outPos[1];
        (*probeStart)[2] = outPos[2];
        botw::GuestLocal<std::array<botw::be<f32>, 3>> probeEnd;
        (*probeEnd)[0] = outPos[0] + offX;
        (*probeEnd)[1] = outPos[1] + offY;
        (*probeEnd)[2] = outPos[2] + offZ;

        botw::abi::call<void>(kFnResetRaycast, raycast);
        botw::abi::call<void>(kFnSetRaycastSegment, raycast, probeStart.ptr()->data(),
                              probeEnd.ptr()->data());
        if (botw::abi::call<u32>(kFnCheckRaycastBlocked, raycast, 0u) != 0u &&
            botw::abi::call<u32>(kFnIsPlayerAvailable) != 0u) {
            u8* playerPos = botw::abi::call<u8*>(kFnGetPlayerPos);
            const f32 px = readF32(playerPos);
            const f32 py =
                static_cast<f32>(static_cast<f64>(readF32(offsetGuestPtr(playerPos, 4u))) +
                                 readGuestF64(kConstPlayerHeightOffsetAddr));
            const f32 pz = readF32(offsetGuestPtr(playerPos, 8u));

            botw::GuestLocal<std::array<botw::be<f32>, 3>> targetPos;
            (*targetPos)[0] = px;
            (*targetPos)[1] = py;
            (*targetPos)[2] = pz;
            outPos[0] = px;
            outPos[1] = py;
            outPos[2] = pz;

            botw::GuestLocal<std::array<botw::be<f32>, 3>> upVec;
            (*upVec)[0] = zero;
            (*upVec)[1] = readGuestF32(kConstOneAddr);
            (*upVec)[2] = readGuestF32(kConstOrientUpZAddr);
            botw::abi::call<void>(kFnOrientMtxToTarget, outMtx, upVec.ptr()->data(),
                                  guestPtr(kForwardVecAddr), targetPos.ptr()->data(), 0u);
        }
    } else {
        const f32 retryScale = readGuestF32(kConstRetryScaleAddr);
        (*rayEnd)[1] = static_cast<f32>((*rayEnd)[1]) - retryScale;
        botw::abi::call<void>(kFnResetRaycast, raycast);
        botw::abi::call<void>(kFnSetRaycastSegment, raycast, rayStart.ptr()->data(),
                              rayEnd.ptr()->data());
        if (botw::abi::call<u32>(kFnQueryRaycastHit, raycast, hitPos.ptr()->data(),
                                 hitNormal.ptr()->data(), 0u) != 0u) {
            computeHitAdjustedPos(
                outPos, reinterpret_cast<u8*>(hitPos.ptr()), reinterpret_cast<u8*>(hitNormal.ptr()),
                basePos, reinterpret_cast<u8*>(offsetVec.ptr()), retryScale, zero, half, three);
        }
    }

    writeF32(offsetGuestPtr(outMtx, 0x0cu), outPos[0]);
    writeF32(offsetGuestPtr(outMtx, 0x1cu), outPos[1]);
    writeF32(offsetGuestPtr(outMtx, 0x2cu), outPos[2]);
    botw::abi::call<void>(kFnDestroyRaycast, raycast, 2u);
#else
    (void)outMtx;
    (void)actor;
#endif
}

bool resolveDialogChoice_02b7ad60(u8* outNameStr, u8* outVoiceStr, u32 isAltMode,
                                  const u8* hintCstr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02b7bc00_part2;
    const u8 nulChar = readGuestU8(kEmptyCharAddr);

    bool isDefaultName = true;
    if (isAltMode == 0u) {
        isDefaultName = safeStringEqualsLiteral(outNameStr, kDialogDefaultNameAddr, nulChar);
    }
    const bool isSpecialName = safeStringEqualsLiteral(outNameStr, kDialogSpecialNameAddr, nulChar);
    assignSafeString(outVoiceStr, guestPtr(kEmptySafeStringAddr));

    if (isAltMode == 0u) {
        if (isDefaultName) {
            assignSafeString(outNameStr, guestPtr(kEmptySafeStringAddr));
            return false;
        }
    } else {
        assignSafeStringLiteral(outNameStr, kDialogDefaultNameAddr);
        if (hintCstr != nullptr) {
            botw::GuestLocal<std::array<botw::be<u32>, 2>> hintStrBuf;
            (*hintStrBuf)[0] = botw::host_to_guest(hintCstr);
            (*hintStrBuf)[1] = kSafeStringVtblAddr;
            u8* hintStr = reinterpret_cast<u8*>(hintStrBuf.ptr());
            if (safeStringEqualsLiteral(hintStr, kDialogHint0Addr, nulChar)) {
                assignSafeStringLiteral(outNameStr, kDialogAltName0Addr);
            } else if (safeStringEqualsLiteral(hintStr, kDialogHint1Addr, nulChar)) {
                assignSafeStringLiteral(outNameStr, kDialogAltName1Addr);
            }
        }
    }

    if (botw::abi::call<u32>(kFnCheckFlagA, 0u) != 0u) {
        if (isDefaultName) {
            const u32 randBits =
                botw::abi::call<u32>(kFnRandomGetU32, readGuestPtr(kGlobalRandomAddr));
            const f32 randUnit =
                std::bit_cast<f32>((randBits >> 9) | 0x3f800000u) - readGuestF32(kConstOneAddr);
            if (randUnit < readGuestF32(kConstVoiceProbAddr)) {
                assignSafeStringLiteral(outVoiceStr, kDialogVoiceRandAAddr);
            } else {
                assignSafeStringLiteral(outVoiceStr, kDialogVoiceRandBAddr);
            }
        } else if (isSpecialName) {
            assignSafeStringLiteral(outVoiceStr, kDialogVoiceSpecialAddr);
        } else {
            assignSafeStringLiteral(outVoiceStr, kDialogVoiceDefaultAddr);
        }
    } else if (botw::abi::call<u32>(kFnCheckFlagC, 0u) != 0u ||
               botw::abi::call<u32>(kFnCheckFlagB, 0u) != 0u) {
        if (isDefaultName) {
            assignSafeStringLiteral(outVoiceStr, kDialogVoiceRandBAddr);
        } else {
            assignSafeString(outNameStr, guestPtr(kEmptySafeStringAddr));
        }
    } else {
        assignSafeString(outNameStr, guestPtr(kEmptySafeStringAddr));
    }

    return readU8(readPtr(outNameStr)) != nulChar;
#else
    (void)outNameStr;
    (void)outVoiceStr;
    (void)isAltMode;
    (void)hintCstr;
    return false;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02b6e604, &uking::setupReactionParam_02b6e604);
BOTW_EXPORT(0x02b772bc, &uking::initActorEffectA_02b772bc);
BOTW_EXPORT(0x02b77adc, &uking::initActorEffectB_02b77adc);
BOTW_EXPORT(0x02b787dc, &uking::adjustEffectPlacement_02b787dc);
BOTW_EXPORT(0x02b7ad60, &uking::resolveDialogChoice_02b7ad60);
