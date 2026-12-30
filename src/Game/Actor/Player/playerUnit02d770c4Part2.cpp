#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace uking {

namespace detail_02d770c4_part2 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kSinTableAddr = 0x10261368u;
constexpr u32 kAngleMaskAddr = 0x1031c9f4u;

constexpr u32 kTuneA0Addr = 0x101e419cu;
constexpr u32 kTuneA1Addr = 0x101e41a0u;
constexpr u32 kTuneA2Addr = 0x101e41a4u;
constexpr u32 kTuneA3Addr = 0x101e41a8u;
constexpr u32 kTuneA4Addr = 0x101e41acu;
constexpr u32 kTuneA5Addr = 0x101e41b0u;
constexpr u32 kTuneA6Addr = 0x101e41b4u;
constexpr u32 kTuneB0Addr = 0x101e41bcu;
constexpr u32 kTuneB1Addr = 0x101e41c0u;
constexpr u32 kTuneB2Addr = 0x101e41c4u;
constexpr u32 kTuneB3Addr = 0x101e41c8u;
constexpr u32 kTuneB4Addr = 0x101e41ccu;
constexpr u32 kTuneB5Addr = 0x101e41d0u;
constexpr u32 kTuneB6Addr = 0x101e41d4u;
constexpr u32 kSlopeMaxDegF32Addr = 0x101e4398u;
constexpr u32 kAngleBoostMaxF32Addr = 0x101e439cu;
constexpr u32 kSinFracScaleF32Addr = 0x101e4cb8u;
constexpr u32 kActorRttiStrAddr = 0x101e4e08u;
constexpr u32 kRideRttiStrAddr = 0x101e4ee0u;
constexpr u32 kZeroF32Addr = 0x101e5360u;
constexpr u32 kOneF32Addr = 0x101e5364u;
constexpr u32 kNegOneF32Addr = 0x101e5378u;
constexpr u32 kGridEpsF32Addr = 0x101e542cu;
constexpr u32 kHalfF32Addr = 0x101e5430u;
constexpr u32 kThreeF32Addr = 0x101e5434u;
constexpr u32 kRadToIdxF32Addr = 0x101e5520u;
constexpr u32 kDegToIdxF32Addr = 0x101e5524u;
constexpr u32 kMoveThreshF32Addr = 0x101e552cu;
constexpr u32 kDirMinLenF32Addr = 0x101e5534u;
constexpr u32 kProbeOffsetYAddr = 0x101e55ecu;
constexpr u32 kProbeDownYAddr = 0x101e55f0u;
constexpr u32 kVelScaleF32Addr = 0x101e55f8u;
constexpr u32 kAngleDivisorF32Addr = 0x101e55fcu;
constexpr u32 kTagStrBAddr = 0x101e5600u;
constexpr u32 kTagStrAAddr = 0x101e560cu;
constexpr u32 kGridScaleF32Addr = 0x101e5710u;
constexpr u32 kU32BiasF32Addr = 0x101e5714u;
constexpr u32 kRayBottomYAddr = 0x101e5844u;
constexpr u32 kLeanSpeedMinF32Addr = 0x101e5908u;
constexpr u32 kBackStepDistF32Addr = 0x101e5990u;
constexpr u32 kRayTopYAddr = 0x101e5994u;

constexpr u32 kProbeFlagByteAddr = 0x10463ec5u;
constexpr u32 kMgr98f8PtrAddr = 0x104698f8u;
constexpr u32 kMgrCd60PtrAddr = 0x1046cd60u;
constexpr u32 kMgrD688PtrAddr = 0x1046d688u;
constexpr u32 kMgrBe88PtrAddr = 0x1047be88u;
constexpr u32 kWorldTimerMgrPtrAddr = 0x1047c258u;
constexpr u32 kMgrC3d8PtrAddr = 0x1047c3d8u;

constexpr u32 kActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kActorRttiSlotAddr = 0x10485cdcu;
constexpr u32 kRideRttiGuardAddr = 0x10486d90u;
constexpr u32 kRideRttiSlotAddr = 0x10486d94u;

constexpr u32 kWorldBasisAddr = 0x10549864u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;

constexpr u32 kFnRideGetPos = 0x0209c910u;
constexpr u32 kFnCheckFlagA = 0x02d33b84u;
constexpr u32 kFnCheckFlagB = 0x02d35a20u;
constexpr u32 kFnResetSpeed = 0x02d38240u;
constexpr u32 kFnUpdateModeB = 0x02d4dfb0u;
constexpr u32 kFnGetPlayerYaw = 0x02d5a5d8u;
constexpr u32 kFnCommitSafePos = 0x02d633b8u;
constexpr u32 kFnSyncTransform = 0x02d66930u;
constexpr u32 kFnShouldSnapYaw = 0x02d69ce8u;
constexpr u32 kFnCheckReverseTurn = 0x02d69d4cu;
constexpr u32 kFnClassifySample = 0x02d69e08u;
constexpr u32 kFnApplyLean = 0x02d69ed8u;
constexpr u32 kFnBuildActorMtx = 0x02d7a680u;
constexpr u32 kFnCheckHeadClear = 0x02d81938u;
constexpr u32 kFnRayCastGround = 0x02d85374u;
constexpr u32 kFnCheckStateC = 0x02d8a680u;
constexpr u32 kFnCheckEnvBoost = 0x02d8f970u;
constexpr u32 kFnGetSpeedScaleC = 0x02d90014u;
constexpr u32 kFnGetSpeedScaleA = 0x02d9004cu;
constexpr u32 kFnGetSpeedScaleB = 0x02d900bcu;
constexpr u32 kFnCheckStateD = 0x02d95b7cu;
constexpr u32 kFnPreWarpReset = 0x02d9a938u;
constexpr u32 kFnApplyTurnState = 0x02d9cfecu;
constexpr u32 kFnCheckActionFlag = 0x02de4280u;
constexpr u32 kFnSub98f8CallA = 0x02e1a4e0u;
constexpr u32 kFnSub98f8CallB = 0x02e1a500u;
constexpr u32 kFnSub98f8CallD = 0x02e1a520u;
constexpr u32 kFnSub98f8CallC = 0x02e1a540u;
constexpr u32 kFnCheckGlobalBlock = 0x02e1a810u;
constexpr u32 kFnNotifySafePos = 0x02e1ae4cu;
constexpr u32 kFnInitHandleBuf = 0x02e65cc4u;
constexpr u32 kFnAtan2Idx = 0x030ab9a0u;
constexpr u32 kFnGetHandleId = 0x030e0414u;
constexpr u32 kFnNotifyMgrCd60 = 0x03168280u;
constexpr u32 kFnDtorHandleBuf = 0x031f9d70u;
constexpr u32 kFnGetFlagPtr = 0x03290c40u;
constexpr u32 kFnQueryGridMask = 0x032980c8u;
constexpr u32 kFnRayCastRide = 0x03307868u;
constexpr u32 kFnPhysClearA = 0x0344a898u;
constexpr u32 kFnPhysSetVelA = 0x0344ae90u;
constexpr u32 kFnPhysSetVelB = 0x0344afc8u;
constexpr u32 kFnBuildRelMtxA = 0x034d3b80u;
constexpr u32 kFnBuildRelMtxB = 0x034d3d40u;
constexpr u32 kFnCheckMgrBe88 = 0x03677530u;
constexpr u32 kFnGetTagString = 0x0370e458u;
constexpr u32 kFnLinkRefCheck = 0x0378dbbcu;
constexpr u32 kFnLinkRefResolve = 0x0378de50u;
constexpr u32 kFnGetPhysBody = 0x037966a8u;
constexpr u32 kFnSendActorMsg = 0x03799f3cu;
constexpr u32 kFnPostWarpNoop = 0x037b4ddcu;
constexpr u32 kFnAngleDiff = 0x037cd5bcu;
constexpr u32 kFnStepYawToward = 0x037cd708u;
constexpr u32 kFnTransformVec3 = 0x03c6fdb4u;
constexpr u32 kFnOSGetCoreId = 0x04005070u;
constexpr u32 kFnPowF = 0x0421067cu;
constexpr u32 kFnAtan2F = 0x04210e90u;
constexpr u32 kFnAcosF = 0x04211114u;
constexpr u32 kFnFloatToFixedAngle = 0x0421184cu;

inline u32 readBeU32(const u8* ptr) {
    return (static_cast<u32>(ptr[0]) << 24) | (static_cast<u32>(ptr[1]) << 16) |
           (static_cast<u32>(ptr[2]) << 8) | static_cast<u32>(ptr[3]);
}

inline void writeBeU32(u8* ptr, u32 value) {
    ptr[0] = static_cast<u8>((value >> 24) & 0xffu);
    ptr[1] = static_cast<u8>((value >> 16) & 0xffu);
    ptr[2] = static_cast<u8>((value >> 8) & 0xffu);
    ptr[3] = static_cast<u8>(value & 0xffu);
}

inline f32 readBeF32(const u8* ptr) { return std::bit_cast<f32>(readBeU32(ptr)); }

inline void writeBeF32(u8* ptr, f32 value) { writeBeU32(ptr, std::bit_cast<u32>(value)); }

inline u32 readGlobalU32(u32 guestAddr) { return readBeU32(botw::guest_to_host<u8>(guestAddr)); }

inline f32 readGlobalF32(u32 guestAddr) { return readBeF32(botw::guest_to_host<u8>(guestAddr)); }

inline void writeGlobalU32(u32 guestAddr, u32 value) {
    writeBeU32(botw::guest_to_host<u8>(guestAddr), value);
}

inline u8* offsetGuestPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuestPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8* readGuestPtrField(const u8* ptr) { return botw::guest_to_host<u8>(readBeU32(ptr)); }

inline f32 negF32(f32 value) { return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u); }

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline u32 fctiwzToU32(f32 value) {
    if (std::isnan(value))
        return 0x80000000u;
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0)
        return 0x7fffffffu;
    if (wide <= -2147483648.0)
        return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(wide));
}

inline f32 floorF32Ppc(f32 value, f32 zeroConst) {
    u32 idx = fctiwzToU32(value);
    const f32 truncF = static_cast<f32>(static_cast<s32>(idx));
    if (truncF != value && value < zeroConst)
        idx -= 1u;
    return static_cast<f32>(static_cast<s32>(idx));
}

inline u32 floatToU32Ppc(f32 value, f32 bias2p31) {
    if (value < bias2p31)
        return fctiwzToU32(value);
    return fctiwzToU32(value - bias2p31) + 0x80000000u;
}

inline f32 fselF32(f32 cond, f32 geVal, f32 ltVal) { return (cond >= 0.0f) ? geVal : ltVal; }

inline void copyVec3(u8* dst, const u8* src) {
    const u32 x = readBeU32(offsetGuestPtr(src, 0));
    const u32 y = readBeU32(offsetGuestPtr(src, 4));
    const u32 z = readBeU32(offsetGuestPtr(src, 8));
    writeBeU32(offsetGuestPtr(dst, 0), x);
    writeBeU32(offsetGuestPtr(dst, 4), y);
    writeBeU32(offsetGuestPtr(dst, 8), z);
}

inline u32 atan2IdxPpc(f32 y, f32 x, f32 zeroConst) {
    if (x == zeroConst && y == zeroConst)
        return 0u;
    if (!(x < zeroConst)) {
        if (!(y < zeroConst)) {
            if (!(x < y))
                return botw::abi::call<u32>(kFnAtan2Idx, y / x);
            return 0x40000000u - botw::abi::call<u32>(kFnAtan2Idx, x / y);
        }
        if (!(x < negF32(y)))
            return 0u - botw::abi::call<u32>(kFnAtan2Idx, negF32(y / x));
        return 0xc0000000u + botw::abi::call<u32>(kFnAtan2Idx, negF32(x / y));
    }
    if (!(y < zeroConst)) {
        if (!(negF32(x) < y))
            return 0x80000000u - botw::abi::call<u32>(kFnAtan2Idx, negF32(y / x));
        return 0x40000000u + botw::abi::call<u32>(kFnAtan2Idx, negF32(x / y));
    }
    if (!(x > y))
        return 0x80000000u + botw::abi::call<u32>(kFnAtan2Idx, y / x);
    return 0xc0000000u - botw::abi::call<u32>(kFnAtan2Idx, x / y);
}

inline f32 getCoreDeltaTime() {
    const u32 mgrAddr = readGlobalU32(kWorldTimerMgrPtrAddr);
    const u32 coreId = botw::abi::call<u32>(kFnOSGetCoreId);
    const u32 slot = readGlobalU32(kCoreSlotTableAddr + (coreId << 2));
    const u32 tableOffset = (slot < 3u) ? (slot << 2) : 0u;
    const u32 ptrAddr = readGlobalU32(mgrAddr + 192u + tableOffset);
    return readGlobalF32(ptrAddr);
}

inline u8* getPlayerParamObj(const u8* player) {
    u8* holder = readGuestPtrField(offsetGuestPtr(player, 924));
    u8* table = readGuestPtrField(offsetGuestPtr(holder, 120));
    const u32 count = readBeU32(offsetGuestPtr(table, 576));
    u8* arr = readGuestPtrField(offsetGuestPtr(table, 580));
    if (count > 21u)
        arr = offsetGuestPtr(arr, 84);
    return readGuestPtrField(arr);
}

inline bool safeStringEqualsLiteral(u8* strObj, u32 literalAddr) {
    botw::GuestLocal<std::array<u8, 8>> litStr;
    writeBeU32(litStr.ptr()->data() + 0, literalAddr);
    writeBeU32(litStr.ptr()->data() + 4, kSafeStringVtblAddr);

    const u32 vtblA = readBeU32(offsetGuestPtr(strObj, 4));
    botw::abi::call<void>(readGlobalU32(vtblA + 28u), strObj);
    const u32 vtblB = readBeU32(offsetGuestPtr(strObj, 4));
    botw::abi::call<void>(readGlobalU32(vtblB + 28u), strObj);

    const u32 lhsAddr = readBeU32(strObj);
    const u32 litVtbl = readBeU32(litStr.ptr()->data() + 4);
    botw::abi::call<void>(readGlobalU32(litVtbl + 28u), litStr.ptr()->data());
    const u32 rhsAddr = readBeU32(litStr.ptr()->data());
    if (lhsAddr == rhsAddr)
        return true;

    const u8 nulChar = *botw::guest_to_host<u8>(kNullCharAddr);
    const u8* lhs = botw::guest_to_host<u8>(readBeU32(strObj));
    const u8* rhs = botw::guest_to_host<u8>(readBeU32(litStr.ptr()->data()));
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 lc = *lhs;
        const u8 rc = *rhs;
        if (lc != rc)
            return false;
        if (lc == nulChar)
            return true;
        lhs = offsetGuestPtr(lhs, 1);
        rhs = offsetGuestPtr(rhs, 1);
    }
    return false;
}

inline u8* resolveActorLinkRef(u8* player) {
    const u32 vtbl = readBeU32(offsetGuestPtr(player, 232));
    u8* linkRef = botw::abi::call<u8*>(readGlobalU32(vtbl + 1044u), player);
    if (botw::abi::call<u32>(kFnLinkRefCheck, offsetGuestPtr(linkRef, 8), readBeU32(linkRef)) != 0u)
        return nullptr;

    u8* actor =
        botw::abi::call<u8*>(kFnLinkRefResolve, offsetGuestPtr(linkRef, 8), 0u, readBeU32(linkRef));
    if (readGlobalU32(kActorRttiGuardAddr) == 0u) {
        writeGlobalU32(kActorRttiGuardAddr, 1u);
        writeGlobalU32(kActorRttiSlotAddr, kActorRttiStrAddr);
    }
    if (actor == nullptr)
        return nullptr;
    const u32 actorVtbl = readBeU32(offsetGuestPtr(actor, 232));
    if (botw::abi::call<u32>(readGlobalU32(actorVtbl + 12u), actor,
                             botw::guest_to_host<u8>(kActorRttiSlotAddr)) == 0u) {
        return nullptr;
    }
    return actor;
}

#endif

} // namespace detail_02d770c4_part2

f32 calcPlayerMoveSpeedScale02d5fe98(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d770c4_part2;

    const u32 flags2276 = readBeU32(offsetGuestPtr(player, 2276));
    const f32 one = readGlobalF32(kOneF32Addr);
    if (((flags2276 >> 23) & 1u) != 0u)
        return one;

    f32 scale30 = one;
    const u32 state5844 = readBeU32(offsetGuestPtr(player, 5844));
    if ((state5844 == 13u && *offsetGuestPtr(player, 6820) == 0u) ||
        (state5844 == 22u && *offsetGuestPtr(player, 6821) == 0u)) {
        if (((flags2276 >> 14) & 1u) != 0u)
            scale30 = readBeF32(offsetGuestPtr(getPlayerParamObj(player), 444));
    }

    if (botw::abi::call<u32>(kFnCheckEnvBoost, player) != 0u) {
        if (((readBeU32(offsetGuestPtr(player, 2276)) >> 14) & 1u) != 0u)
            scale30 *= readBeF32(offsetGuestPtr(getPlayerParamObj(player), 460));
    }

    f32 scale27 = one;
    const u32 vtblA = readBeU32(offsetGuestPtr(player, 232));
    if (botw::abi::call<u32>(readGlobalU32(vtblA + 1508u), player) != 0u) {
        u8* tagStr = botw::abi::call<u8*>(kFnGetTagString,
                                          readGuestPtrField(offsetGuestPtr(player, 916)), 0u, 0u);
        if (safeStringEqualsLiteral(tagStr, kTagStrAAddr)) {
            if (((readBeU32(offsetGuestPtr(player, 2112)) >> 5) & 1u) != 0u) {
                scale27 = readBeF32(offsetGuestPtr(getPlayerParamObj(player), 2348));
            } else {
                const s32 sum = static_cast<s32>(readBeU32(offsetGuestPtr(player, 6780)) +
                                                 readBeU32(offsetGuestPtr(player, 6684)));
                const u32 level = fctiwzToU32(static_cast<f32>(sum));
                scale27 = one * botw::abi::call<f32>(kFnGetSpeedScaleA, player, level);
            }
        }
        return scale30 * scale27;
    }

    const u32 vtblB = readBeU32(offsetGuestPtr(player, 232));
    if (botw::abi::call<u32>(readGlobalU32(vtblB + 1492u), player) != 0u) {
        u8* tagStr = botw::abi::call<u8*>(kFnGetTagString,
                                          readGuestPtrField(offsetGuestPtr(player, 916)), 0u, 0u);
        if (safeStringEqualsLiteral(tagStr, kTagStrBAddr)) {
            const s32 sum = static_cast<s32>(readBeU32(offsetGuestPtr(player, 6784)) +
                                             readBeU32(offsetGuestPtr(player, 6688)));
            const u32 level = fctiwzToU32(static_cast<f32>(sum));
            scale27 = one * botw::abi::call<f32>(kFnGetSpeedScaleB, player, level);

            if (static_cast<s32>(readBeU32(offsetGuestPtr(player, 6816))) > 0) {
                const f32 boostMax = readGlobalF32(kAngleBoostMaxF32Addr);
                const u32 vtblC = readBeU32(offsetGuestPtr(player, 232));
                u8* target = botw::abi::call<u8*>(readGlobalU32(vtblC + 2116u), player);
                if (target != nullptr) {
                    u8* targetSub = readGuestPtrField(offsetGuestPtr(target, 104));
                    if (targetSub != nullptr) {
                        const f32 velScale = readGlobalF32(kVelScaleF32Addr);
                        const f32 dx =
                            static_cast<f32>(readBeF32(offsetGuestPtr(player, 604)) * velScale) -
                            readBeF32(offsetGuestPtr(targetSub, 328));
                        const f32 dy =
                            static_cast<f32>(readBeF32(offsetGuestPtr(player, 608)) * velScale) -
                            readBeF32(offsetGuestPtr(targetSub, 332));
                        const f32 dz =
                            static_cast<f32>(readBeF32(offsetGuestPtr(player, 612)) * velScale) -
                            readBeF32(offsetGuestPtr(targetSub, 336));
                        const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                        const f32 zero = readGlobalF32(kZeroF32Addr);
                        if (lenSq > zero) {
                            const f32 inv = invSqrt(lenSq, readGlobalF32(kThreeF32Addr),
                                                    readGlobalF32(kHalfF32Addr));
                            const f32 len = lenSq * inv;
                            const f32 nx = dx * inv;
                            const f32 ny = dy * inv;
                            const f32 nz = dz * inv;
                            if (len > readGlobalF32(kDirMinLenF32Addr)) {
                                const f32 fx = readBeF32(offsetGuestPtr(player, 504));
                                const f32 fy = readBeF32(offsetGuestPtr(player, 520));
                                const f32 fz = readBeF32(offsetGuestPtr(player, 536));
                                f32 dot = std::fmaf(nz, fz,
                                                    static_cast<f32>(static_cast<f32>(nx * fx) +
                                                                     static_cast<f32>(ny * fy)));
                                const f32 negOne = readGlobalF32(kNegOneF32Addr);
                                if (dot < negOne)
                                    dot = negOne;
                                else if (dot > one)
                                    dot = one;
                                const f32 angle = botw::abi::call<f32>(kFnAcosF, dot);
                                f32 ratio =
                                    std::fabs(angle / readGlobalF32(kAngleDivisorF32Addr) - one);
                                if (ratio < zero)
                                    ratio = zero;
                                else if (ratio > one)
                                    ratio = one;
                                const f32 factor = std::fmaf(boostMax - one, ratio, one);
                                scale27 *= factor;
                            }
                        }
                    }
                }
            }
        }
        return scale30 * scale27;
    }

    if (((readBeU32(offsetGuestPtr(player, 2276)) >> 14) & 1u) != 0u) {
        const s32 sum = static_cast<s32>(readBeU32(offsetGuestPtr(player, 6776)) +
                                         readBeU32(offsetGuestPtr(player, 6680)));
        const u32 level = fctiwzToU32(static_cast<f32>(sum));
        scale27 = one * botw::abi::call<f32>(kFnGetSpeedScaleC, player, level);

        u8* flagPtr = botw::abi::call<u8*>(kFnGetFlagPtr, offsetGuestPtr(player, 7572));
        if (((readBeU32(flagPtr) >> 6) & 1u) != 0u) {
            const u32 mgrAddr = readGlobalU32(kMgrBe88PtrAddr);
            if (mgrAddr != 0u) {
                u8* mgr = botw::guest_to_host<u8>(mgrAddr);
                u8* entry = nullptr;
                if (readBeU32(offsetGuestPtr(mgr, 1116)) != 0u)
                    entry = readGuestPtrField(readGuestPtrField(offsetGuestPtr(mgr, 1124)));
                if (entry != nullptr) {
                    const u32 kind = readBeU32(offsetGuestPtr(entry, 24));
                    if (kind == 6u || kind == 7u)
                        scale27 *= readBeF32(offsetGuestPtr(getPlayerParamObj(player), 2204));
                }
            }
        }
        const f32 cap = botw::abi::call<f32>(kFnGetSpeedScaleC, player, 3u);
        if (scale27 > cap)
            scale27 = cap;
    }
    return scale30 * scale27;
#else
    (void)player;
    return 1.0f;
#endif
}

void updateSafePosition02d635fc(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d770c4_part2;

    writeBeU32(offsetGuestPtr(player, 2116),
               readBeU32(offsetGuestPtr(player, 2116)) & ~0x00020000u);

    u32 blocked = 0u;
    if (botw::abi::call<u32>(kFnCheckGlobalBlock, 0u) != 0u)
        blocked = 1u;
    if (((readBeU32(offsetGuestPtr(player, 2116)) >> 22) & 1u) != 0u)
        blocked = 1u;
    if (((readBeU32(offsetGuestPtr(player, 2272)) >> 8) & 1u) != 0u)
        blocked = 1u;

    if (*offsetGuestPtr(player, 4464) != 0u) {
        *offsetGuestPtr(player, 4464) = 0u;
        writeBeU32(offsetGuestPtr(player, 2116),
                   readBeU32(offsetGuestPtr(player, 2116)) | 0x00060000u);
        copyVec3(offsetGuestPtr(player, 7444), offsetGuestPtr(player, 4468));
        const f32 scaledDeg =
            readBeF32(offsetGuestPtr(player, 4480)) * readGlobalF32(kDegToIdxF32Addr);
        const u32 fixedYaw =
            static_cast<u32>(botw::abi::call<u64>(kFnFloatToFixedAngle, scaledDeg) & 0xffffffffu);
        copyVec3(offsetGuestPtr(player, 7456), offsetGuestPtr(player, 7444));
        writeBeU32(offsetGuestPtr(player, 7468), fixedYaw);
        writeBeU32(offsetGuestPtr(player, 7472), fixedYaw);
        botw::abi::call<void>(kFnCommitSafePos, player);
        return;
    }

    if ((readBeU32(offsetGuestPtr(player, 2132)) & 0x20000000u) != 0u)
        blocked = 1u;
    const u32 mgrBe88Addr = readGlobalU32(kMgrBe88PtrAddr);
    if (mgrBe88Addr != 0u &&
        botw::abi::call<u32>(kFnCheckMgrBe88, botw::guest_to_host<u8>(mgrBe88Addr)) != 0u) {
        blocked = 1u;
    }
    if (((readBeU32(offsetGuestPtr(player, 2268)) >> 19) & 1u) != 0u)
        blocked = 1u;
    if (((readBeU32(offsetGuestPtr(player, 2260)) >> 9) & 1u) == 0u) {
        const u32 vtbl = readBeU32(offsetGuestPtr(player, 232));
        if (botw::abi::call<u32>(readGlobalU32(vtbl + 1420u), player) == 0u)
            blocked = 1u;
    }
    if (((readBeU32(offsetGuestPtr(player, 2260)) >> 3) & 1u) != 0u)
        blocked = 1u;

    bool forceBlockedPath = false;
    u8* mgrD688 = botw::guest_to_host<u8>(readGlobalU32(kMgrD688PtrAddr));
    if ((readBeU32(offsetGuestPtr(mgrD688, 208)) & 6u) == 6u) {
        botw::GuestLocal<botw::be<u32>> gridMask;
        if (botw::abi::call<u32>(kFnQueryGridMask, mgrD688, gridMask.ptr(), 1u,
                                 readGuestPtrField(offsetGuestPtr(player, 8560)),
                                 offsetGuestPtr(player, 4664)) != 0u) {
            const f32 px = readBeF32(offsetGuestPtr(player, 4664));
            const f32 pz = readBeF32(offsetGuestPtr(player, 4672));
            const f32 eps = readGlobalF32(kGridEpsF32Addr);
            const f32 scale = readGlobalF32(kGridScaleF32Addr);
            const f32 zero = readGlobalF32(kZeroF32Addr);
            const f32 bias = readGlobalF32(kU32BiasF32Addr);
            const f32 fx = (std::fabs(px) > eps) ? (px / scale) : zero;
            const f32 fz = (std::fabs(pz) > eps) ? (pz / scale) : zero;
            const u32 ix = floatToU32Ppc((fx - floorF32Ppc(fx, zero)) * scale, bias);
            const u32 iz = floatToU32Ppc((fz - floorF32Ppc(fz, zero)) * scale, bias);
            const u32 bitIdx = ix + iz * 5u;
            const u32 bitMask = (bitIdx < 32u) ? (1u << bitIdx) : 0u;
            if ((static_cast<u32>(*gridMask) & bitMask) == 0u)
                forceBlockedPath = true;
        }
    }

    if (forceBlockedPath || blocked != 0u) {
        if (((readBeU32(offsetGuestPtr(player, 2116)) >> 18) & 1u) == 0u) {
            u8* mgrC3d8 = botw::guest_to_host<u8>(readGlobalU32(kMgrC3d8PtrAddr));
            u8* sub240 = readGuestPtrField(offsetGuestPtr(mgrC3d8, 240));
            if (sub240 != nullptr) {
                botw::GuestLocal<std::array<u8, 12>> posLocal;
                copyVec3(posLocal.ptr()->data(), offsetGuestPtr(player, 7476));
                botw::GuestLocal<std::array<u8, 48>> mtxLocal;
                botw::abi::call<void>(kFnBuildRelMtxA, mtxLocal.ptr()->data(), sub240,
                                      offsetGuestPtr(player, 7488),
                                      botw::guest_to_host<u8>(kWorldBasisAddr));
                botw::abi::call<void>(kFnTransformVec3, mtxLocal.ptr()->data(),
                                      posLocal.ptr()->data(), posLocal.ptr()->data());
                copyVec3(offsetGuestPtr(player, 7444), posLocal.ptr()->data());
            }
        }

        u8* mgr98f8 = botw::guest_to_host<u8>(readGlobalU32(kMgr98f8PtrAddr));
        if (*offsetGuestPtr(mgr98f8, 894) != 0u) {
            botw::abi::call<void>(kFnSub98f8CallA, offsetGuestPtr(mgr98f8, 896), 0u);
            u8* mgrB = botw::guest_to_host<u8>(readGlobalU32(kMgr98f8PtrAddr));
            botw::abi::call<void>(kFnSub98f8CallB, 0u, readBeF32(offsetGuestPtr(mgrB, 1060)));
            u8* mgrC = botw::guest_to_host<u8>(readGlobalU32(kMgr98f8PtrAddr));
            botw::abi::call<void>(kFnSub98f8CallC, offsetGuestPtr(mgrC, 908), 0u);
            u8* mgrD = botw::guest_to_host<u8>(readGlobalU32(kMgr98f8PtrAddr));
            botw::abi::call<void>(kFnSub98f8CallD, offsetGuestPtr(mgrD, 984), 0u);
            botw::abi::call<void>(kFnNotifySafePos, offsetGuestPtr(player, 7444), 0u);
        }
        return;
    }

    *offsetGuestPtr(botw::guest_to_host<u8>(readGlobalU32(kMgr98f8PtrAddr)), 894) = 0u;
    writeBeU32(offsetGuestPtr(player, 2116),
               (readBeU32(offsetGuestPtr(player, 2116)) & ~0x00040000u) | 0x00020000u);

    const u32 vtbl = readBeU32(offsetGuestPtr(player, 232));
    if (botw::abi::call<u32>(readGlobalU32(vtbl + 1420u), player) != 0u) {
        u8* rideActor = resolveActorLinkRef(player);
        if (rideActor == nullptr)
            return;

        const u32 rideVtbl = readBeU32(offsetGuestPtr(rideActor, 232));
        u8* sub = botw::abi::call<u8*>(readGlobalU32(rideVtbl + 1052u), rideActor);
        if (sub != nullptr) {
            if ((readBeU32(sub) & 0x00100000u) == 0u)
                return;
            writeBeU32(offsetGuestPtr(player, 2112), readBeU32(offsetGuestPtr(player, 2112)) | 1u);
            writeBeU32(offsetGuestPtr(player, 2116),
                       readBeU32(offsetGuestPtr(player, 2116)) | 0x00040000u);
            copyVec3(offsetGuestPtr(player, 7444), offsetGuestPtr(sub, 352));
            botw::GuestLocal<botw::be<u32>> yawOut;
            botw::abi::call<void>(kFnGetPlayerYaw, player, yawOut.ptr());
            writeBeU32(offsetGuestPtr(player, 7468), static_cast<u32>(*yawOut));
            botw::abi::call<void>(kFnCommitSafePos, player);
            return;
        }

        if (readGlobalU32(kRideRttiGuardAddr) == 0u) {
            writeGlobalU32(kRideRttiGuardAddr, 1u);
            writeGlobalU32(kRideRttiSlotAddr, kRideRttiStrAddr);
        }
        if (botw::abi::call<u32>(readGlobalU32(rideVtbl + 12u), rideActor,
                                 botw::guest_to_host<u8>(kRideRttiSlotAddr)) == 0u) {
            return;
        }
        if (*offsetGuestPtr(readGuestPtrField(offsetGuestPtr(rideActor, 2524)), 297) == 0u ||
            *offsetGuestPtr(readGuestPtrField(offsetGuestPtr(rideActor, 2528)), 297) == 0u) {
            return;
        }

        botw::GuestLocal<std::array<u8, 12>> posA;
        botw::abi::call<void>(kFnRideGetPos, rideActor, posA.ptr()->data());
        botw::GuestLocal<std::array<u8, 12>> posB;
        writeBeU32(posB.ptr()->data() + 0, readBeU32(posA.ptr()->data() + 0));
        writeBeF32(posB.ptr()->data() + 4,
                   readBeF32(posA.ptr()->data() + 4) - readGlobalF32(kThreeF32Addr));
        writeBeU32(posB.ptr()->data() + 8, readBeU32(posA.ptr()->data() + 8));

        if (botw::abi::call<u32>(kFnRayCastRide, offsetGuestPtr(player, 7444), posA.ptr()->data(),
                                 posB.ptr()->data(), 1u) != 0u) {
            writeBeU32(offsetGuestPtr(player, 2112), readBeU32(offsetGuestPtr(player, 2112)) | 1u);
        }
        writeBeU32(offsetGuestPtr(player, 2116),
                   readBeU32(offsetGuestPtr(player, 2116)) | 0x00040000u);
        botw::GuestLocal<botw::be<u32>> yawOut;
        botw::abi::call<void>(kFnGetPlayerYaw, player, yawOut.ptr());
        writeBeU32(offsetGuestPtr(player, 7468), static_cast<u32>(*yawOut));
        botw::abi::call<void>(kFnCommitSafePos, player);
        return;
    }

    copyVec3(offsetGuestPtr(player, 7444), offsetGuestPtr(player, 4664));
    u8* mgrC3d8 = botw::guest_to_host<u8>(readGlobalU32(kMgrC3d8PtrAddr));
    u8* sub240 = readGuestPtrField(offsetGuestPtr(mgrC3d8, 240));
    if (sub240 != nullptr) {
        botw::GuestLocal<std::array<u8, 48>> mtxLocal;
        botw::abi::call<void>(kFnBuildRelMtxB, mtxLocal.ptr()->data(), sub240,
                              offsetGuestPtr(player, 7488),
                              botw::guest_to_host<u8>(kWorldBasisAddr));
        copyVec3(offsetGuestPtr(player, 7476), offsetGuestPtr(player, 4664));
        botw::abi::call<void>(kFnTransformVec3, mtxLocal.ptr()->data(),
                              offsetGuestPtr(player, 7476), offsetGuestPtr(player, 7476));
    }

    botw::GuestLocal<botw::be<u32>> yawOut;
    botw::abi::call<void>(kFnGetPlayerYaw, player, yawOut.ptr());
    writeBeU32(offsetGuestPtr(player, 7468), static_cast<u32>(*yawOut));
    botw::abi::call<void>(kFnCommitSafePos, player);
#else
    (void)player;
#endif
}

void matrixToEulerIdx02d69224(u8* unusedSelf, const u8* mtx, u8* outEuler) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d770c4_part2;
    (void)unusedSelf;

    const f32 m22 = readBeF32(offsetGuestPtr(mtx, 32));
    const f32 m02 = readBeF32(offsetGuestPtr(mtx, 8));
    const f32 sq = std::fmaf(m02, m02, m22 * m22);
    const f32 zero = readGlobalF32(kZeroF32Addr);
    const f32 cosX =
        (sq > zero) ? (sq * invSqrt(sq, readGlobalF32(kThreeF32Addr), readGlobalF32(kHalfF32Addr)))
                    : (sq * zero);
    const f32 sinX = negF32(readBeF32(offsetGuestPtr(mtx, 20)));

    const u32 rx = atan2IdxPpc(sinX, cosX, zero);
    writeBeU32(offsetGuestPtr(outEuler, 0), rx);
    if (rx == 0x40000000u || rx == 0xc0000000u) {
        writeBeU32(offsetGuestPtr(outEuler, 8), 0u);
        const u32 ry = atan2IdxPpc(negF32(readBeF32(offsetGuestPtr(mtx, 24))),
                                   readBeF32(offsetGuestPtr(mtx, 0)), zero);
        writeBeU32(offsetGuestPtr(outEuler, 4), ry);
        return;
    }

    const u32 ry =
        atan2IdxPpc(readBeF32(offsetGuestPtr(mtx, 8)), readBeF32(offsetGuestPtr(mtx, 32)), zero);
    writeBeU32(offsetGuestPtr(outEuler, 4), ry);
    const u32 rz =
        atan2IdxPpc(readBeF32(offsetGuestPtr(mtx, 12)), readBeF32(offsetGuestPtr(mtx, 16)), zero);
    writeBeU32(offsetGuestPtr(outEuler, 8), rz);
#else
    (void)unusedSelf;
    (void)mtx;
    (void)outEuler;
#endif
}

void updateTurnAndLean02d6add8(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d770c4_part2;

    const f32 moveThresh = readGlobalF32(kMoveThreshF32Addr);
    const f32 zero = readGlobalF32(kZeroF32Addr);
    f32 moveSpeed = readBeF32(offsetGuestPtr(player, 6852));
    f32 leanParam = zero;

    botw::GuestLocal<u8> modeByte;
    *modeByte.ptr() = *offsetGuestPtr(player, 2316);
    if (moveSpeed > moveThresh) {
        botw::GuestLocal<botw::be<u32>> yawLocal;
        botw::abi::call<void>(kFnGetPlayerYaw, player, yawLocal.ptr());
        const u32 mask = readGlobalU32(kAngleMaskAddr);
        botw::GuestLocal<botw::be<u32>> diffLocal;
        *diffLocal = (readBeU32(offsetGuestPtr(player, 5792)) - static_cast<u32>(*yawLocal)) & mask;
        botw::abi::call<void>(kFnClassifySample, player, diffLocal.ptr(), modeByte.ptr());
        moveSpeed = readBeF32(offsetGuestPtr(player, 6852));
    }

    const u8 modeVal = *modeByte.ptr();
    u32 tuneMax = 0u;
    u32 tuneMin = 0u;
    f32 tuneDamp = 0.0f;
    f32 tuneLeanMul = 0.0f;
    f32 tuneLeanRate = 0.0f;
    if (*offsetGuestPtr(player, 2304) != 0u) {
        tuneMax = readGlobalU32(kTuneA1Addr);
        tuneMin = readGlobalU32(kTuneA2Addr);
        tuneDamp = readGlobalF32(kTuneA3Addr);
        tuneLeanMul = (modeVal == 1u) ? readGlobalF32(kTuneA5Addr) : readGlobalF32(kTuneA0Addr);
        tuneLeanRate = (modeVal == 1u) ? readGlobalF32(kTuneA6Addr) : readGlobalF32(kTuneA4Addr);
    } else {
        tuneMax = readGlobalU32(kTuneB1Addr);
        tuneMin = readGlobalU32(kTuneB2Addr);
        tuneDamp = readGlobalF32(kTuneB3Addr);
        tuneLeanMul = (modeVal == 1u) ? readGlobalF32(kTuneB5Addr) : readGlobalF32(kTuneB0Addr);
        tuneLeanRate = (modeVal == 1u) ? readGlobalF32(kTuneB6Addr) : readGlobalF32(kTuneB4Addr);
    }

    if (moveSpeed > moveThresh) {
        const u32 vtbl = readBeU32(offsetGuestPtr(player, 232));
        const u32 isSpecial =
            (botw::abi::call<u32>(readGlobalU32(vtbl + 1508u), player) != 0u) ? 1u : 0u;
        const u32 mask = readGlobalU32(kAngleMaskAddr);

        botw::GuestLocal<botw::be<u32>> angDiff;
        botw::GuestLocal<botw::be<u32>> angThresh;
        *angDiff =
            (readBeU32(offsetGuestPtr(player, 5792)) - readBeU32(offsetGuestPtr(player, 5780))) &
            mask;
        *angThresh = mask & 0x20000000u;
        if ((botw::abi::call<u32>(kFnCheckReverseTurn, player, angDiff.ptr(), angThresh.ptr()) &
             0xffu) == 1u) {
            writeBeU32(offsetGuestPtr(player, 5780),
                       (readBeU32(offsetGuestPtr(player, 5780)) + 0x80000000u) & mask);
            if (isSpecial != 0u) {
                const f32 negVel = negF32(readBeF32(offsetGuestPtr(player, 6884)));
                writeBeF32(offsetGuestPtr(player, 6884), negVel);
                writeBeF32(offsetGuestPtr(player, 6888), negVel);
            }
        }

        u32 prevYaw = 0u;
        if (botw::abi::call<u32>(kFnShouldSnapYaw, player) == 0u) {
            prevYaw = readBeU32(offsetGuestPtr(player, 5780));
        } else {
            prevYaw = readBeU32(offsetGuestPtr(player, 5792));
            writeBeU32(offsetGuestPtr(player, 5780), prevYaw);
        }

        const f32 maxRateF = fselF32(static_cast<f32>(static_cast<s32>(tuneMax)),
                                     static_cast<f32>(static_cast<s32>(tuneMax)), zero);
        const f32 minRateF = fselF32(static_cast<f32>(static_cast<s32>(tuneMin)),
                                     static_cast<f32>(static_cast<s32>(tuneMin)), zero);

        (void)botw::abi::call<u32>(kFnOSGetCoreId);
        (void)botw::abi::call<u32>(kFnOSGetCoreId);

        const f32 one = readGlobalF32(kOneF32Addr);
        const f32 dt1 = getCoreDeltaTime();
        const f32 damp = one - botw::abi::call<f32>(kFnPowF, one - tuneDamp, dt1);

        const f32 bias = readGlobalF32(kU32BiasF32Addr);
        const f32 dt2 = getCoreDeltaTime();
        const u32 stepMax = floatToU32Ppc(maxRateF * dt2, bias);
        const f32 dt3 = getCoreDeltaTime();
        const u32 stepMin = floatToU32Ppc(minRateF * dt3, bias);
        botw::abi::call<void>(kFnStepYawToward, offsetGuestPtr(player, 5780),
                              readBeU32(offsetGuestPtr(player, 5792)), stepMax, stepMin, damp);

        if (isSpecial != 0u) {
            const f32 velRatio = std::fabs(readBeF32(offsetGuestPtr(player, 6884)) /
                                           readBeF32(offsetGuestPtr(player, 6896)));
            const f32 speedGate = readGlobalF32(kLeanSpeedMinF32Addr) * (one - velRatio);
            const f32 curSpeed = readBeF32(offsetGuestPtr(player, 6852));
            if (curSpeed > speedGate) {
                const u32 yawDelta = (readBeU32(offsetGuestPtr(player, 5780)) - prevYaw) & mask;
                const u32 tableIdx = yawDelta >> 24;
                const u32 frac = yawDelta & 0x00ffffffu;
                const u32 entryAddr = kSinTableAddr + (tableIdx << 4);
                const f32 sinVal =
                    std::fmaf(readGlobalF32(entryAddr + 12u) * static_cast<f32>(frac),
                              readGlobalF32(kSinFracScaleF32Addr), readGlobalF32(entryAddr + 8u));
                leanParam = (tuneLeanMul * curSpeed) * sinVal;
            }
        }
        botw::abi::call<void>(kFnApplyLean, player, leanParam, tuneLeanRate);
    }

    const u32 vtblPost = readBeU32(offsetGuestPtr(player, 232));
    bool triggerApplyTurn = false;
    if (botw::abi::call<u32>(readGlobalU32(vtblPost + 2876u), player) == 0u) {
        const u32 vtblPost2 = readBeU32(offsetGuestPtr(player, 232));
        if (botw::abi::call<u32>(readGlobalU32(vtblPost2 + 1436u), player) != 0u) {
            if (((readBeU32(offsetGuestPtr(player, 2108)) >> 30) & 1u) == 0u)
                triggerApplyTurn = true;
        }
    }

    if (!triggerApplyTurn) {
        if (botw::abi::call<u32>(kFnCheckStateC, player) != 0u) {
            triggerApplyTurn = true;
        } else if (((readBeU32(offsetGuestPtr(player, 2112)) >> 8) & 1u) != 0u &&
                   *offsetGuestPtr(player, 2305) == 0u) {
            triggerApplyTurn = true;
        } else if (botw::abi::call<u32>(kFnCheckFlagA, player) != 0u &&
                   botw::abi::call<u32>(kFnCheckFlagB, player) != 0u) {
            triggerApplyTurn = true;
        } else if (botw::abi::call<u32>(kFnCheckStateD, player) != 0u) {
            triggerApplyTurn = true;
        }
    }

    if (triggerApplyTurn) {
        botw::abi::call<void>(kFnApplyTurnState, player);
        return;
    }

    if (*offsetGuestPtr(player, 2304) != 0u) {
        botw::abi::call<void>(kFnUpdateModeB, player);
        return;
    }

    if (botw::abi::call<u32>(kFnCheckActionFlag, readGuestPtrField(offsetGuestPtr(player, 4760)),
                             13u) != 0u) {
        const u32 vtblA = readBeU32(offsetGuestPtr(player, 232));
        if (botw::abi::call<u32>(readGlobalU32(vtblA + 1620u), player) == 0u &&
            ((readBeU32(offsetGuestPtr(player, 2112)) >> 13) & 1u) == 0u) {
            const u32 vtblB = readBeU32(offsetGuestPtr(player, 232));
            botw::abi::call<void>(readGlobalU32(vtblB + 1428u), player);
        }
    }
#else
    (void)player;
#endif
}

void warpToSafePosition02d6dbf4(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d770c4_part2;

    botw::abi::call<void>(kFnPreWarpReset, player);

    const u32 mgrCd60Addr = readGlobalU32(kMgrCd60PtrAddr);
    if (mgrCd60Addr != 0u) {
        botw::abi::call<void>(kFnNotifyMgrCd60, botw::guest_to_host<u8>(mgrCd60Addr),
                              offsetGuestPtr(player, 7444), 0u, 0u);
    }

    const f32 curX = readBeF32(offsetGuestPtr(player, 4664));
    const f32 curZ = readBeF32(offsetGuestPtr(player, 4672));
    const f32 safeX = readBeF32(offsetGuestPtr(player, 7444));
    const f32 safeZ = readBeF32(offsetGuestPtr(player, 7452));
    f32 dirX = curX - safeX;
    f32 dirY = readGlobalF32(kZeroF32Addr);
    f32 dirZ = curZ - safeZ;
    const f32 zero = dirY;
    const f32 lenSq = std::fmaf(dirX, dirX, dirZ * dirZ);
    const f32 half = readGlobalF32(kHalfF32Addr);
    const f32 three = readGlobalF32(kThreeF32Addr);

    if (lenSq > zero) {
        const f32 inv = invSqrt(lenSq, three, half);
        dirX *= inv;
        dirY *= inv;
        dirZ *= inv;
    }

    copyVec3(offsetGuestPtr(player, 4664), offsetGuestPtr(player, 7444));
    copyVec3(offsetGuestPtr(player, 4676), offsetGuestPtr(player, 4664));
    botw::abi::call<void>(kFnSyncTransform, player, offsetGuestPtr(player, 7468));

    const f32 backDist = readGlobalF32(kBackStepDistF32Addr);
    *offsetGuestPtr(player, 2316) = 0u;
    const f32 startX = readBeF32(offsetGuestPtr(player, 4664)) - (dirX * backDist);
    const f32 startY = readBeF32(offsetGuestPtr(player, 4668)) - (dirY * backDist);
    const f32 startZ = readBeF32(offsetGuestPtr(player, 4672)) - (dirZ * backDist);

    writeBeF32(offsetGuestPtr(player, 6884), zero);
    writeBeF32(offsetGuestPtr(player, 6888), zero);

    botw::GuestLocal<std::array<u8, 12>> rayStart;
    botw::GuestLocal<std::array<u8, 12>> rayEnd;
    writeBeF32(rayStart.ptr()->data() + 0, startX);
    writeBeF32(rayStart.ptr()->data() + 4, startY + readGlobalF32(kRayTopYAddr));
    writeBeF32(rayStart.ptr()->data() + 8, startZ);

    const f32 endYBase = startY + readGlobalF32(kRayBottomYAddr);
    writeBeF32(rayEnd.ptr()->data() + 0, startX);
    writeBeF32(rayEnd.ptr()->data() + 8, startZ);

    botw::GuestLocal<botw::be<u32>> headHitOut(0u);
    u32 headBlocked = 0u;
    if (*botw::guest_to_host<u8>(kProbeFlagByteAddr) == 0u) {
        writeBeF32(rayEnd.ptr()->data() + 4, endYBase);
        headBlocked = botw::abi::call<u32>(kFnCheckHeadClear, player, rayStart.ptr()->data(),
                                           rayEnd.ptr()->data(), headHitOut.ptr(), 0u, 0u, 0u);
    } else {
        writeBeF32(rayEnd.ptr()->data() + 4, endYBase + readGlobalF32(kProbeOffsetYAddr));
        headBlocked = botw::abi::call<u32>(kFnCheckHeadClear, player, rayStart.ptr()->data(),
                                           rayEnd.ptr()->data(), headHitOut.ptr(), 0u, 0u, 0u);
    }

    if (headBlocked == 0u) {
        const f32 downBase =
            readBeF32(offsetGuestPtr(player, 4668)) - readGlobalF32(kProbeDownYAddr);
        botw::GuestLocal<std::array<u8, 12>> hitPos;
        botw::GuestLocal<std::array<u8, 12>> hitNormal;
        u32 groundHit = 0u;
        if (*botw::guest_to_host<u8>(kProbeFlagByteAddr) == 0u) {
            writeBeF32(rayEnd.ptr()->data() + 4, downBase);
            groundHit = botw::abi::call<u32>(kFnRayCastGround, player, rayStart.ptr()->data(),
                                             rayEnd.ptr()->data(), hitPos.ptr()->data(),
                                             hitNormal.ptr()->data());
        } else {
            writeBeF32(rayEnd.ptr()->data() + 4, downBase - readGlobalF32(kProbeOffsetYAddr));
            groundHit = botw::abi::call<u32>(kFnRayCastGround, player, rayStart.ptr()->data(),
                                             rayEnd.ptr()->data(), hitPos.ptr()->data(),
                                             hitNormal.ptr()->data());
        }

        if (groundHit != 0u) {
            const f32 nx = readBeF32(hitNormal.ptr()->data() + 0);
            const f32 ny = readBeF32(hitNormal.ptr()->data() + 4);
            const f32 nz = readBeF32(hitNormal.ptr()->data() + 8);
            const f32 horizSq = std::fmaf(nx, nx, nz * nz);
            const f32 horizLen =
                (horizSq > zero) ? (horizSq * invSqrt(horizSq, three, half)) : (zero * horizSq);
            const f32 angRad = botw::abi::call<f32>(kFnAtan2F, ny, horizLen);
            const u32 angIdx = static_cast<u32>(
                botw::abi::call<u64>(kFnFloatToFixedAngle,
                                     negF32(angRad * readGlobalF32(kRadToIdxF32Addr))) &
                0xffffffffu);
            const u32 mask = readGlobalU32(kAngleMaskAddr);
            const u32 shifted = (angIdx + (mask & 0x40000000u)) & mask;
            const u64 diffPair = botw::abi::call<u64>(kFnAngleDiff, 0u, shifted);
            const s32 diffHi = static_cast<s32>(diffPair >> 32);
            const u32 diffLo = static_cast<u32>(diffPair & 0xffffffffu);
            const u32 maxSlopeLo = static_cast<u32>(
                botw::abi::call<u64>(kFnFloatToFixedAngle, readGlobalF32(kSlopeMaxDegF32Addr) *
                                                               readGlobalF32(kDegToIdxF32Addr)) &
                0xffffffffu);
            if (diffHi < 0 || (diffHi == 0 && diffLo < maxSlopeLo))
                copyVec3(offsetGuestPtr(player, 4664), hitPos.ptr()->data());
        }
    }

    u8* physBody = botw::abi::call<u8*>(kFnGetPhysBody, player);
    if (physBody != nullptr) {
        botw::abi::call<void>(kFnPhysSetVelA, physBody, botw::guest_to_host<u8>(kZeroVec3Addr));
        botw::abi::call<void>(kFnPhysSetVelB, physBody, botw::guest_to_host<u8>(kZeroVec3Addr));
        botw::GuestLocal<botw::be<u32>> zeroArg(0u);
        botw::abi::call<void>(kFnPhysClearA, physBody, zeroArg.ptr());
    }

    botw::GuestLocal<std::array<botw::be<u32>, 3>> rotArg;
    (*rotArg)[0] = 0u;
    (*rotArg)[1] = readBeU32(offsetGuestPtr(player, 7468));
    (*rotArg)[2] = 0u;
    botw::GuestLocal<std::array<u8, 48>> mtxOut;
    botw::abi::call<void>(kFnBuildActorMtx, mtxOut.ptr()->data(), rotArg.ptr()->data(),
                          offsetGuestPtr(player, 4664));

    const u32 vtblA = readBeU32(offsetGuestPtr(player, 232));
    botw::abi::call<void>(readGlobalU32(vtblA + 684u), player, mtxOut.ptr()->data(), 1u, 1u);
    botw::abi::call<void>(kFnPostWarpNoop, player);

    const u32 vtblB = readBeU32(offsetGuestPtr(player, 232));
    if (botw::abi::call<u32>(readGlobalU32(vtblB + 1420u), player) != 0u) {
        u8* rideActor = resolveActorLinkRef(player);
        if (rideActor != nullptr) {
            if (((readBeU32(offsetGuestPtr(player, 2276)) >> 9) & 1u) != 0u) {
                const u32 rideVtbl = readBeU32(offsetGuestPtr(rideActor, 232));
                botw::abi::call<void>(readGlobalU32(rideVtbl + 684u), rideActor,
                                      mtxOut.ptr()->data(), 0u, 1u);
            } else {
                botw::GuestLocal<botw::be<u32>> msgId(0x03000007u);
                botw::abi::call<void>(kFnSendActorMsg, player,
                                      readBeU32(offsetGuestPtr(rideActor, 984)), msgId.ptr(), 0u,
                                      1u);
            }
        }
    }
    botw::abi::call<void>(kFnResetSpeed, player, readBeF32(offsetGuestPtr(player, 6880)), zero);
    const u32 vtblC = readBeU32(offsetGuestPtr(player, 232));
    botw::abi::call<void>(readGlobalU32(vtblC + 2588u), player);

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    handleBuf.ptr()->data()[0] = 0u;
    writeBeU32(handleBuf.ptr()->data() + 4, 0u);
    handleBuf.ptr()->data()[8] = 0u;
    botw::abi::call<void>(kFnInitHandleBuf, handleBuf.ptr()->data());
    botw::GuestLocal<botw::be<u32>> msgId2(0x0880000cu);
    const u32 targetId = botw::abi::call<u32>(kFnGetHandleId, handleBuf.ptr()->data());
    botw::abi::call<void>(kFnSendActorMsg, player, targetId, msgId2.ptr(), 0u, 1u);
    botw::abi::call<void>(kFnDtorHandleBuf, handleBuf.ptr()->data(), 2u);
#else
    (void)player;
#endif
}

BOTW_EXPORT(0x02d5fe98, &calcPlayerMoveSpeedScale02d5fe98);
BOTW_EXPORT(0x02d635fc, &updateSafePosition02d635fc);
BOTW_EXPORT(0x02d69224, &matrixToEulerIdx02d69224);
BOTW_EXPORT(0x02d6add8, &updateTurnAndLean02d6add8);
BOTW_EXPORT(0x02d6dbf4, &warpToSafePosition02d6dbf4);

} // namespace uking
