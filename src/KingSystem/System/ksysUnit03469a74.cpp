#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_03469a74 {

constexpr u32 kLockCsAddr = 0x030bb668u;
constexpr u32 kUnlockCsAddr = 0x030bb69cu;
constexpr u32 kLookupNavFaceDataAddr = 0x03466270u;
constexpr u32 kCalcPathDistAddr = 0x03468b94u;
constexpr u32 kAdvancePathNodeAddr = 0x03468cdcu;
constexpr u32 kCalcPathSteeringAddr = 0x03470338u;
constexpr u32 kSetNavAgentRadiusAddr = 0x03472a4cu;
constexpr u32 kDestroyRayHitAddr = 0x0347339cu;
constexpr u32 kHasRayHitAddr = 0x03473414u;
constexpr u32 kCastNavRayAddr = 0x0347d11cu;
constexpr u32 kCheckNavQueryAddr = 0x0347f1c0u;
constexpr u32 kCheckPathValidAddr = 0x03483d24u;
constexpr u32 kRotateVec3YAddr = 0x037ce568u;
constexpr u32 kVec3LengthAddr = 0x03c6fcf0u;
constexpr u32 kCalcFaceNormalAddr = 0x03ec33e4u;
constexpr u32 kSyncNavCharacterAddr = 0x03ef4074u;
constexpr u32 kAcosfAddr = 0x04211114u;

constexpr u32 kConstZeroAddr = 0x102c8c78u;
constexpr u32 kConstOneAddr = 0x102c8c7cu;
constexpr u32 kConstNegOneAddr = 0x102c8c80u;
constexpr u32 kConstHalfAddr = 0x102c8ca0u;
constexpr u32 kConstQueryTolAddr = 0x102c8cc8u;
constexpr u32 kConstThreeAddr = 0x102c8cccu;
constexpr u32 kConstLimitInfAddr = 0x102c8cd0u;
constexpr u32 kConstMinMoveSpeedAddr = 0x102c8cd4u;
constexpr u32 kConstRayOffsetYAddr = 0x102c8cd8u;

constexpr u32 kNavSysMgrPtrAddr = 0x1046fe50u;
constexpr u32 kNanInitFlagAddr = 0x10485d38u;
constexpr u32 kNanGlobalValAddr = 0x10486b1cu;
constexpr u32 kDefaultVecZeroAddr = 0x10549dd0u;
constexpr u32 kPathCounterAddr = 0x10554f00u;
constexpr u32 kHkTempAllocAddr = 0x105baf50u;
constexpr u32 kZeroVec4SrcAddr = 0x105bb0f0u;

constexpr u32 kQuietNanBits = 0x7fc00000u;

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 0x0c);

inline u8* offsetGuest(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetGuest(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* base, s32 offset) { return *offsetGuest(base, offset); }

inline u32 readU32(const u8* base, s32 offset) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(offsetGuest(base, offset)));
}

inline f32 readF32(const u8* base, s32 offset) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(offsetGuest(base, offset)));
}

inline void writeU8(u8* base, s32 offset, u8 value) { *offsetGuest(base, offset) = value; }

inline void writeU32(u8* base, s32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = value;
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    *reinterpret_cast<botw::be<f32>*>(offsetGuest(base, offset)) = value;
}

inline u16 readGlobalU16(u32 addr) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(addr));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void writeGlobalU16(u32 addr, u16 value) {
    *botw::guest_to_host<botw::be<u16>>(addr) = value;
}

inline void writeGlobalU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline void writeGlobalF32(u32 addr, f32 value) {
    *botw::guest_to_host<botw::be<f32>>(addr) = value;
}

inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return cond >= 0.0f ? ifGeZero : ifLtOrNan;
}

inline f32 strictMulF32(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline f32 ppcFmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 ppcFmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 ppcFnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(kQuietNanBits);
    const f32 cHalf = readGlobalF32(kConstHalfAddr);
    const f32 cThree = readGlobalF32(kConstThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(cHalf));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refined = ppcFnmsubs(estSq, x, cThree);
    return refined * halfEst;
}

inline u32 readNanGlobalBits() {
    if (readGlobalU32(kNanInitFlagAddr) == 0u) {
        writeGlobalU32(kNanGlobalValAddr, kQuietNanBits);
        writeGlobalU32(kNanInitFlagAddr, 1u);
    }
    return readGlobalU32(kNanGlobalValAddr);
}

inline void computeAgentWorldPos(u8* self, f32 cZero, f32& outX, f32& outY, f32& outZ) {
    const f32 qx = readF32(self, 568);
    const f32 qy = readF32(self, 572);
    const f32 qz = readF32(self, 576);
    if (qx == cZero && qy == cZero && qz == cZero) {
        outX = readF32(self, 520);
        outY = readF32(self, 524);
        outZ = readF32(self, 528);
        return;
    }
    const f32 rotCos = readF32(self, 564);
    const f32 rotSin = readF32(self, 556);
    const f32 zq = strictMulF32(cZero, qy);
    const f32 rx = ppcFmadds(rotSin, qz, ppcFmadds(rotCos, qx, zq));
    const f32 ry = ppcFmadds(cZero, qz, ppcFmadds(cZero, qx, qy));
    const f32 rz = ppcFmadds(rotCos, qz, ppcFmadds(-rotSin, qx, zq));
    outX = rx + readF32(self, 520);
    outY = ry + readF32(self, 524);
    outZ = rz + readF32(self, 528);
}

inline void resetNavTargetsLocked(u8* self, u8* csPtr, f32 cZero) {
    botw::abi::call<void>(kLockCsAddr, csPtr);
    const u32 nanA = readNanGlobalBits();
    writeU32(self, 348, nanA);
    writeU32(self, 352, nanA);
    writeU32(self, 356, nanA);
    const u32 nanB = readNanGlobalBits();
    writeU32(self, 360, nanB);
    writeU32(self, 364, nanB);
    writeU32(self, 368, nanB);
    const u32 nanC = readNanGlobalBits();
    writeU32(self, 372, nanC);
    writeU32(self, 376, nanC);
    writeU32(self, 380, nanC);
    botw::abi::call<void>(kUnlockCsAddr, csPtr);
    writeU32(self, 468, readU32(self, 468) & 0x7fffffffu);
    writeU8(self, 407, 0u);
    writeF32(self, 640, cZero);
}

} // namespace detail_03469a74
#endif

void updateNavAgentVelocity(u8* self, f32 dt) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03469a74;
    if (readU32(self, 12) == 0u)
        return;

    u8* cs = offsetGuest(self, 408);
    botw::abi::call<void>(kLockCsAddr, cs);

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    if (readU8(self, 584) == 0u) {
        const f32 checkVal = readGlobalF32(readU32(self, 8) + 264u);
        if (std::isnan(checkVal)) {
            writeF32(self, 496, cZero);
            writeF32(self, 500, cZero);
            writeF32(self, 504, cZero);
            botw::abi::call<void>(kUnlockCsAddr, cs);
            return;
        }
    }

    botw::abi::call<void>(kLockCsAddr, cs);
    const u8 mode = readU8(self, 584);
    const bool isBlocked = (mode == 5u || mode == 4u);
    botw::abi::call<void>(kUnlockCsAddr, cs);
    if (isBlocked) {
        botw::abi::call<void>(kUnlockCsAddr, cs);
        return;
    }

    f32 dirX = readF32(self, 484);
    f32 dirY = cZero;
    f32 dirZ = readF32(self, 492);
    f32 dirLen = ppcFmadds(dirX, dirX, strictMulF32(dirZ, dirZ));
    if (dirLen > cZero) {
        const f32 inv = invSqrt(dirLen);
        dirX *= inv;
        dirY *= inv;
        dirZ *= inv;
        dirLen *= inv;
    }

    const f32 cLimitInf = readGlobalF32(kConstLimitInfAddr);
    if (dirLen == cZero) {
        writeU32(self, 508, readU32(self, 532));
        writeU32(self, 512, readU32(self, 536));
        writeU32(self, 516, readU32(self, 540));
    } else {
        const u32 cfgObj = readGlobalU32(readU32(self, 4) + 120u);
        const f32 maxTurnRate = readGlobalF32(cfgObj + 32u);
        if (!(maxTurnRate < cLimitInf)) {
            writeF32(self, 508, dirX);
            writeF32(self, 512, dirY);
            writeF32(self, 516, dirZ);
        } else {
            const f32 fwdX = readF32(self, 532);
            const f32 fwdY = readF32(self, 536);
            const f32 fwdZ = readF32(self, 540);
            const f32 xyDot = strictMulF32(dirX, fwdX) + strictMulF32(dirY, fwdY);
            f32 cosAngle = ppcFmadds(dirZ, fwdZ, xyDot);
            const f32 cNegOne = readGlobalF32(kConstNegOneAddr);
            const f32 cOne = readGlobalF32(kConstOneAddr);
            if (cosAngle < cNegOne)
                cosAngle = cNegOne;
            else if (cosAngle > cOne)
                cosAngle = cOne;

            const f32 angle = botw::abi::call<f32>(kAcosfAddr, cosAngle);
            const f32 crossY = ppcFmsubs(dirX, fwdZ, strictMulF32(dirZ, fwdX));
            const f32 turnSign = fsel(crossY, cOne, cNegOne);
            const f32 maxStep = maxTurnRate * dt;
            if (angle > maxStep) {
                botw::GuestLocal<GuestVec3> rotVec;
                rotVec.ptr()->x = fwdX;
                rotVec.ptr()->y = fwdY;
                rotVec.ptr()->z = fwdZ;
                botw::abi::call<void>(kRotateVec3YAddr, rotVec.ptr(), maxStep * turnSign);

                f32 rx = static_cast<f32>(rotVec.ptr()->x);
                f32 ry = static_cast<f32>(rotVec.ptr()->y);
                f32 rz = static_cast<f32>(rotVec.ptr()->z);
                const f32 rLenSq = ppcFmadds(rz, rz, ppcFmadds(rx, rx, strictMulF32(ry, ry)));
                if (rLenSq > cZero) {
                    const f32 inv = invSqrt(rLenSq);
                    rx *= inv;
                    ry *= inv;
                    rz *= inv;
                }
                writeF32(self, 508, rx);
                writeF32(self, 512, ry);
                writeF32(self, 516, rz);
            } else {
                writeF32(self, 508, dirX);
                writeF32(self, 512, dirY);
                writeF32(self, 516, dirZ);
            }
        }
    }

    f32 moveX = readF32(self, 472);
    f32 moveY = cZero;
    f32 moveZ = readF32(self, 480);
    f32 moveLen = ppcFmadds(moveX, moveX, strictMulF32(moveZ, moveZ));
    if (moveLen > cZero) {
        const f32 inv = invSqrt(moveLen);
        moveLen *= inv;
        moveX *= inv;
        moveY *= inv;
        moveZ *= inv;
    }

    const f32 rawMoveLen = moveLen;
    const f32 curSpeed = botw::abi::call<f32>(kVec3LengthAddr, offsetGuest(self, 544));
    const u32 cfgObj = readGlobalU32(readU32(self, 4) + 120u);
    const f32 maxAccel = readGlobalF32(cfgObj + 16u);
    const f32 maxDecel = readGlobalF32(cfgObj + 20u);
    if (maxAccel < cLimitInf) {
        const f32 hi = ppcFmadds(maxAccel, dt, curSpeed);
        if (moveLen > hi)
            moveLen = hi;
    }
    if (maxDecel < cLimitInf) {
        const f32 lo = ppcFnmsubs(maxDecel, dt, curSpeed);
        if (moveLen < lo)
            moveLen = lo;
    }

    const f32 maxSpeed = readGlobalF32(readGlobalU32(readU32(self, 4) + 120u) + 12u);
    if (maxSpeed < cLimitInf) {
        const f32 negMax = -maxSpeed;
        if (moveLen < negMax)
            moveLen = negMax;
        else if (moveLen > maxSpeed)
            moveLen = maxSpeed;
    }

    f32 offX = readGlobalF32(kDefaultVecZeroAddr + 0u);
    f32 offY = readGlobalF32(kDefaultVecZeroAddr + 4u);
    f32 offZ = readGlobalF32(kDefaultVecZeroAddr + 8u);
    if (rawMoveLen > readGlobalF32(kConstMinMoveSpeedAddr)) {
        const f32 f508 = readF32(self, 508);
        const f32 f512 = readF32(self, 512);
        const f32 f516 = readF32(self, 516);
        const f32 v484 = readF32(self, 484);
        const f32 v488 = readF32(self, 488);
        const f32 v492 = readF32(self, 492);
        const f32 projDot =
            ppcFmadds(f516, v492, strictMulF32(f508, v484) + strictMulF32(f512, v488));
        const f32 proj = fsel(projDot, projDot, cZero);
        const f32 negRatio = -(moveLen / rawMoveLen);
        offX = (v484 - strictMulF32(f508, proj)) * negRatio;
        offY = (v488 - strictMulF32(f512, proj)) * negRatio;
        offZ = (v492 - strictMulF32(f516, proj)) * negRatio;
    }

    writeF32(self, 496, ppcFmadds(moveX, moveLen, offX));
    writeF32(self, 500, ppcFmadds(moveY, moveLen, offY));
    writeF32(self, 504, ppcFmadds(moveZ, moveLen, offZ));
    botw::abi::call<void>(kUnlockCsAddr, cs);
#else
    (void)self;
    (void)dt;
#endif
}

u32 syncNavAgentState(u8* self, u8* outPathId) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03469a74;
    if (readU32(self, 468) == 0u)
        return 0u;

    u8* cs = offsetGuest(self, 408);
    botw::abi::call<void>(kLockCsAddr, cs);
    botw::abi::call<void>(kLockCsAddr, cs);

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    f32 posX = 0.0f;
    f32 posY = 0.0f;
    f32 posZ = 0.0f;
    computeAgentWorldPos(self, cZero, posX, posY, posZ);
    botw::abi::call<void>(kUnlockCsAddr, cs);

    const f32 cOne = readGlobalF32(kConstOneAddr);
    if ((readU32(self, 468) & 0x00000004u) != 0u) {
        f32 targetX = posX;
        f32 targetY = posY;
        f32 targetZ = posZ;
        if ((readU32(self, 468) & 0x00800000u) != 0u) {
            const f32 cRayOffY = readGlobalF32(kConstRayOffsetYAddr);
            botw::GuestLocal<GuestVec3> rayStart;
            botw::GuestLocal<GuestVec3> rayEnd;
            rayStart.ptr()->x = posX;
            rayStart.ptr()->y = posY;
            rayStart.ptr()->z = posZ;
            rayEnd.ptr()->x = posX;
            rayEnd.ptr()->y = posY;
            rayEnd.ptr()->z = posZ;

            for (s32 attempt = 0; attempt < 2; ++attempt) {
                rayStart.ptr()->y = static_cast<f32>(rayStart.ptr()->y) + cRayOffY;
                rayEnd.ptr()->y = static_cast<f32>(rayEnd.ptr()->y) - cRayOffY;
                botw::GuestLocal<std::array<botw::be<u32>, 3>> rayHit;
                botw::GuestLocal<GuestVec3> hitPos;
                botw::abi::call<void>(kCastNavRayAddr, readU32(self, 12), rayHit.ptr(),
                                      hitPos.ptr(), rayStart.ptr(), rayEnd.ptr());
                if (botw::abi::call<u32>(kHasRayHitAddr, rayHit.ptr()) != 0u) {
                    const u32 hkChar = readU32(self, 4);
                    writeGlobalU32(hkChar + 84u, 0xffffffffu);
                    writeGlobalU32(hkChar + 80u, static_cast<u32>((*rayHit.ptr())[1]));
                    targetX = static_cast<f32>(hitPos.ptr()->x);
                    targetY = static_cast<f32>(hitPos.ptr()->y);
                    targetZ = static_cast<f32>(hitPos.ptr()->z);
                    if (readF32(self, 568) == cZero && readF32(self, 572) == cZero &&
                        readF32(self, 576) == cZero) {
                        writeF32(self, 520, targetX);
                        writeF32(self, 524, targetY);
                        writeF32(self, 528, targetZ);
                    } else {
                        writeF32(self, 520, targetX - (posX - readF32(self, 520)));
                        writeF32(self, 524, targetY - (posY - readF32(self, 524)));
                        writeF32(self, 528, targetZ - (posZ - readF32(self, 528)));
                    }
                    botw::abi::call<void>(kDestroyRayHitAddr, rayHit.ptr(), 2u);
                    break;
                }
                botw::abi::call<void>(kDestroyRayHitAddr, rayHit.ptr(), 2u);
            }
        }

        const u32 hkChar = readU32(self, 4);
        writeGlobalF32(hkChar + 16u, targetX);
        writeGlobalF32(hkChar + 20u, targetY);
        writeGlobalF32(hkChar + 24u, targetZ);
        writeGlobalF32(hkChar + 28u, cZero);

        if ((readU8(self, 585) & 1u) != 0u ||
            (readF32(self, 544) == cZero && readF32(self, 552) == cZero)) {
            const u32 c = readU32(self, 4);
            writeGlobalF32(c + 48u, readGlobalF32(kZeroVec4SrcAddr + 32u));
            writeGlobalF32(c + 52u, readGlobalF32(kZeroVec4SrcAddr + 36u));
            writeGlobalF32(c + 56u, readGlobalF32(kZeroVec4SrcAddr + 40u));
        } else {
            const u32 c = readU32(self, 4);
            bool shouldWriteVel =
                (readGlobalU32(c + 140u) == 7u) || ((readU32(self, 468) & 0x02000000u) != 0u);
            if (!shouldWriteVel) {
                const f32 v0 = readGlobalF32(c + 48u);
                const f32 v1 = readGlobalF32(c + 52u);
                const f32 v2 = readGlobalF32(c + 56u);
                shouldWriteVel = (v0 == 0.0f && v1 == 0.0f && v2 == 0.0f);
            }
            if (shouldWriteVel) {
                writeGlobalF32(c + 48u, readF32(self, 544));
                writeGlobalF32(c + 52u, cZero);
                writeGlobalF32(c + 56u, readF32(self, 552));
            }
        }
        writeU32(self, 468, readU32(self, 468) & 0xfffffffbu);
    }

    if ((readU32(self, 468) & 0x00000008u) != 0u) {
        const u32 cfgObj = readGlobalU32(readU32(self, 4) + 120u);
        botw::abi::call<void>(kSetNavAgentRadiusAddr, cfgObj, static_cast<u32>(readU8(self, 405)));
        writeU32(self, 468, readU32(self, 468) & 0xfffffff7u);
    }

    if ((readU32(self, 468) & 0x00000030u) != 0u) {
        const f32 prod = (readF32(self, 604) * readF32(self, 608)) * readF32(self, 612);
        const u32 cfgObj = readGlobalU32(readU32(self, 4) + 120u);
        const f32 scaledA = prod * readF32(self, 632);
        writeGlobalF32(cfgObj + 48u, -scaledA);
        writeGlobalF32(cfgObj + 56u, -scaledA);
        writeGlobalF32(cfgObj + 60u, cZero);
        const f32 scaledB = prod * readF32(self, 632);
        writeGlobalF32(cfgObj + 64u, scaledB);
        writeGlobalF32(cfgObj + 72u, scaledB);
        writeGlobalF32(cfgObj + 76u, cZero);
        writeGlobalF32(readU32(self, 4) + 88u, prod);
        writeGlobalF32(readU32(self, 8) + 52u, cOne / readF32(self, 612));
        writeU32(self, 468, readU32(self, 468) & 0xffffffcfu);
    }

    if ((readU32(self, 468) & 0x00000040u) != 0u) {
        const u32 hkChar = readU32(self, 4);
        const u32 cfgObj = readGlobalU32(hkChar + 120u);
        const f32 scaledA = readGlobalF32(hkChar + 88u) * readF32(self, 632);
        writeGlobalF32(cfgObj + 48u, -scaledA);
        writeGlobalF32(cfgObj + 56u, -scaledA);
        writeGlobalF32(cfgObj + 60u, cZero);
        const f32 scaledB = readGlobalF32(readU32(self, 4) + 88u) * readF32(self, 632);
        writeGlobalF32(cfgObj + 64u, scaledB);
        writeGlobalF32(cfgObj + 72u, scaledB);
        writeGlobalF32(cfgObj + 76u, cZero);
        writeU32(self, 468, readU32(self, 468) & 0xffffffbfu);
    }

    if ((readU32(self, 468) & 0x00000080u) != 0u) {
        writeGlobalF32(readU32(self, 4) + 136u, readF32(self, 636));
        writeU32(self, 468, readU32(self, 468) & 0xffffff7fu);
    }

    if ((readU32(self, 468) & 0x00000100u) != 0u) {
        writeGlobalF32(readU32(self, 8) + 288u, readF32(self, 616));
        writeU32(self, 468, readU32(self, 468) & 0xfffffeffu);
    }

    if ((readU32(self, 468) & 0x00000200u) != 0u) {
        writeGlobalF32(readGlobalU32(readU32(self, 4) + 120u) + 24u, readF32(self, 620));
        writeGlobalF32(readGlobalU32(readU32(self, 4) + 120u) + 28u, readF32(self, 620));
        writeU32(self, 468, readU32(self, 468) & 0xfffffdffu);
    }

    if ((readU32(self, 468) & 0x00000400u) != 0u) {
        writeGlobalF32(readU32(self, 4) + 92u, readF32(self, 624));
        writeU32(self, 468, readU32(self, 468) & 0xfffffbffu);
    }

    if ((readU32(self, 468) & 0x00000800u) != 0u) {
        writeGlobalF32(readGlobalU32(readU32(self, 4) + 120u) + 12u, readF32(self, 628));
        writeU32(self, 468, readU32(self, 468) & 0xfffff7ffu);
    }

    if ((readU32(self, 468) & 0x00002000u) != 0u) {
        const u32 behavior = readU32(self, 8);
        writeGlobalF32(behavior + 264u, readF32(self, 384));
        writeGlobalF32(behavior + 268u, readF32(self, 388));
        writeGlobalF32(behavior + 272u, readF32(self, 392));
        writeU32(self, 468, readU32(self, 468) & 0xffffdfffu);
    }

    if ((readU32(self, 468) & 0x00020000u) != 0u) {
        writeGlobalU32(readU32(self, 8) + 264u, readNanGlobalBits());
        writeU32(self, 468, readU32(self, 468) & 0xfffdffffu);
    }

    if ((readU32(self, 468) & 0x00010000u) != 0u) {
        const u32 behavior = readU32(self, 8);
        botw::abi::call<void>(readGlobalU32(readGlobalU32(behavior) + 188u), behavior);
        writeU32(self, 468, readU32(self, 468) & 0xfffaffffu);
    }

    if ((readU32(self, 468) & 0x00004000u) != 0u) {
        if (readGlobalU32(readU32(self, 4) + 140u) != 7u) {
            const u32 behavior = readU32(self, 8);
            botw::abi::call<void>(readGlobalU32(readGlobalU32(behavior) + 196u), behavior,
                                  0xffffffffu);
        }
        writeU32(self, 468, readU32(self, 468) & 0xffffbfffu);
    }

    if ((readU32(self, 468) & 0x00008000u) != 0u) {
        if (readGlobalU32(readU32(self, 4) + 140u) == 7u) {
            const u32 behavior = readU32(self, 8);
            botw::abi::call<void>(readGlobalU32(readGlobalU32(behavior) + 204u), behavior,
                                  0xffffffffu);
        }
        writeU32(self, 468, readU32(self, 468) & 0xffff7fffu);
    }

    if ((readU32(self, 468) & 0x00001000u) != 0u) {
        writeU32(outPathId, 0, readU32(self, 580));
        botw::abi::call<void>(kUnlockCsAddr, cs);
        return 1u;
    }

    botw::abi::call<void>(kUnlockCsAddr, cs);
    return 0u;
#else
    (void)self;
    (void)outPathId;
    return 0u;
#endif
}

void submitNavAgentPathGoals(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03469a74;
    u8* cs = offsetGuest(self, 408);
    botw::abi::call<void>(kLockCsAddr, cs);
    botw::abi::call<void>(kLockCsAddr, cs);

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    botw::GuestLocal<GuestVec3> worldPos;
    f32 posX = 0.0f;
    f32 posY = 0.0f;
    f32 posZ = 0.0f;
    computeAgentWorldPos(self, cZero, posX, posY, posZ);
    worldPos.ptr()->x = posX;
    worldPos.ptr()->y = posY;
    worldPos.ptr()->z = posZ;
    botw::abi::call<void>(kUnlockCsAddr, cs);

    if ((readU32(self, 468) & 0x00001000u) == 0u || readU32(self, 12) == 0u) {
        botw::abi::call<void>(kUnlockCsAddr, cs);
        return;
    }

    bool succeeded = true;
    const s8 goalCount = static_cast<s8>(readU8(self, 406));
    if (goalCount == 0) {
        const u32 behavior = readU32(self, 8);
        botw::abi::call<void>(readGlobalU32(readGlobalU32(behavior) + 188u), behavior);
    } else {
        const u32 navMgr = readGlobalU32(kNavSysMgrPtrAddr);
        const u32 navChecker = readGlobalU32(navMgr + 36u);
        bool pathValid = true;
        if (navChecker != 0u) {
            if (botw::abi::call<u32>(kCheckPathValidAddr, navChecker, worldPos.ptr(),
                                     offsetGuest(self, 156), static_cast<s32>(goalCount)) == 0u) {
                pathValid = false;
                succeeded = false;
            }
        }
        if (pathValid) {
            const s8 curGoalCount = static_cast<s8>(readU8(self, 406));
            botw::GuestLocal<std::array<botw::be<f32>, 64>> goalsVec4;
            auto& dst = *goalsVec4.ptr();
            if (curGoalCount > 0) {
                for (s32 i = 0; i < static_cast<s32>(curGoalCount); ++i) {
                    const s32 srcIdx = (static_cast<u32>(i) < 16u) ? i : 0;
                    const s32 dstIdx = (static_cast<u32>(i) < 16u) ? i : 0;
                    dst[static_cast<std::size_t>(dstIdx) * 4u + 0u] =
                        readF32(self, 156 + srcIdx * 12 + 0);
                    dst[static_cast<std::size_t>(dstIdx) * 4u + 1u] =
                        readF32(self, 156 + srcIdx * 12 + 4);
                    dst[static_cast<std::size_t>(dstIdx) * 4u + 2u] =
                        readF32(self, 156 + srcIdx * 12 + 8);
                    dst[static_cast<std::size_t>(dstIdx) * 4u + 3u] = cZero;
                }
            }

            writeGlobalU32(readU32(self, 8) + 264u, readNanGlobalBits());

            const u32 behA = readU32(self, 8);
            const u16 flagA = readGlobalU16(behA + 304u);
            if ((readU32(self, 468) & 0x04000000u) != 0u)
                writeGlobalU16(behA + 304u, static_cast<u16>(flagA | 16u));
            else
                writeGlobalU16(behA + 304u, static_cast<u16>(flagA & ~16u));

            const u32 behB = readU32(self, 8);
            const u16 flagB = readGlobalU16(behB + 304u);
            if ((readU32(self, 468) & 0x08000000u) != 0u)
                writeGlobalU16(behB + 304u, static_cast<u16>(flagB | 128u));
            else
                writeGlobalU16(behB + 304u, static_cast<u16>(flagB & ~128u));

            writeGlobalF32(readU32(self, 8) + 292u, readF32(self, 644));
            writeGlobalF32(readU32(self, 8) + 296u, readF32(self, 648));

            const u32 behC = readU32(self, 8);
            botw::abi::call<void>(readGlobalU32(readGlobalU32(behC) + 92u), behC, goalsVec4.ptr(),
                                  static_cast<s32>(static_cast<s8>(readU8(self, 406))), 0u);
            writeU32(self, 468, readU32(self, 468) | 0x00040000u);
        }
    }

    if ((readU32(self, 468) & 0x00180000u) != 0u)
        writeU32(self, 468, readU32(self, 468) & 0xffe7ffffu);

    if (succeeded) {
        writeU32(self, 468, readU32(self, 468) & 0xffffefffu);
    } else {
        const u32 oldCnt = readGlobalU32(kPathCounterAddr);
        writeGlobalU32(kPathCounterAddr, oldCnt + 1u);
        writeU32(self, 580, oldCnt);
    }
    botw::abi::call<void>(kUnlockCsAddr, cs);
#else
    (void)self;
#endif
}

void updateNavAgentPostStep(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03469a74;
    u32 hkChar = readU32(self, 4);
    bool doFaceQuery = true;
    if (readGlobalU32(hkChar + 140u) == 7u) {
        if ((readU8(self, 585) & 2u) != 0u) {
            const u32 navWorld = readGlobalU32(readU32(self, 8) + 12u);
            botw::abi::call<void>(kSyncNavCharacterAddr, navWorld, hkChar);
            hkChar = readU32(self, 4);
        } else {
            doFaceQuery = false;
        }
    }

    const u32 faceKey = readGlobalU32(hkChar + 80u);
    u32 faceDataPtr = 0u;
    botw::GuestLocal<GuestVec3> faceNormal;
    if (doFaceQuery && faceKey != 0xffffffffu) {
        const u32 beh = readU32(self, 8);
        const u32 sectionIdx = faceKey >> 22u;
        const u32 navWorld = readGlobalU32(beh + 12u);
        const u32 navSection =
            readGlobalU32(readGlobalU32(readGlobalU32(navWorld + 32u) + 16u) + sectionIdx * 24u);
        const u32 faceTablePtr = readGlobalU32(navSection + 36u);
        if (faceTablePtr != 0u) {
            faceDataPtr = botw::abi::call<u32>(
                kLookupNavFaceDataAddr, readGlobalU32(navSection + 32u),
                readGlobalU32(navSection + 12u), navSection + 268u, navSection + 292u,
                navSection + 172u, faceKey & 0x003fffffu, faceTablePtr);
            if (faceDataPtr != 0u) {
                const u32 navSection2 = readGlobalU32(
                    readGlobalU32(readGlobalU32(readGlobalU32(beh + 12u) + 32u) + 16u) +
                    sectionIdx * 24u);
                botw::abi::call<void>(kCalcFaceNormalAddr, navSection2, hkChar + 16u,
                                      faceKey & 0x003fffffu, faceNormal.ptr());
            }
        }
    }

    u8* cs = offsetGuest(self, 408);
    botw::abi::call<void>(kLockCsAddr, cs);

    if (doFaceQuery) {
        if (faceKey == 0xffffffffu) {
            writeU32(self, 600, 0x00030017u);
        } else if (faceDataPtr != 0u) {
            writeF32(self, 588, static_cast<f32>(faceNormal.ptr()->x));
            writeF32(self, 592, static_cast<f32>(faceNormal.ptr()->y));
            writeF32(self, 596, static_cast<f32>(faceNormal.ptr()->z));
            writeU32(self, 600, readGlobalU32(faceDataPtr));
        }
    }

    const f32 cZero = readGlobalF32(kConstZeroAddr);
    if (readF32(self, 652) > cZero) {
        const u32 nanBits = readNanGlobalBits();
        const f32 queryDist = readF32(self, 652);
        botw::GuestLocal<std::array<u8, 52>> queryStorage;
        u8* q = queryStorage.ptr()->data();
        writeU32(q, 0, nanBits);
        writeU32(q, 4, nanBits);
        writeU32(q, 8, nanBits);
        writeF32(q, 12, readF32(self, 656));
        writeU32(q, 16, readGlobalU32(kDefaultVecZeroAddr + 0u));
        writeU32(q, 20, readGlobalU32(kDefaultVecZeroAddr + 4u));
        writeU32(q, 24, readGlobalU32(kDefaultVecZeroAddr + 8u));
        writeF32(q, 28, readF32(self, 532));
        writeF32(q, 32, readF32(self, 536));
        writeF32(q, 36, readF32(self, 540));
        writeF32(q, 40, queryDist);
        writeF32(q, 44, readGlobalF32(kConstQueryTolAddr));
        writeU8(q, 48, 0xffu);

        if (botw::abi::call<u32>(kCheckNavQueryAddr, readU32(self, 12), self, q) != 0u) {
            writeU32(self, 468, readU32(self, 468) | 0x30000000u);
        } else {
            writeU32(self, 468, readU32(self, 468) | 0x10000000u);
            writeU32(self, 468, readU32(self, 468) & 0xdfffffffu);
        }
    }

    if ((readU32(self, 468) & 0x00010000u) != 0u) {
        writeU32(self, 468, readU32(self, 468) & 0xffe7ffffu);
        writeU8(self, 584, 0u);
        botw::abi::call<void>(kUnlockCsAddr, cs);
        return;
    }

    writeU32(self, 468, readU32(self, 468) & 0xffbfffffu);
    if ((readU32(self, 468) & 0x00380000u) != 0u) {
        const u32 charState = readGlobalU32(readU32(self, 4) + 140u);
        switch (charState) {
        case 1u:
        case 2u:
        case 6u:
            writeU8(self, 584, 1u);
            break;
        case 3u:
            writeU8(self, 584, 2u);
            break;
        case 4u:
            writeU8(self, 584, 3u);
            writeU8(self, 586, readU8(self, 587));
            break;
        case 5u:
            writeU8(self, 584, 1u);
            writeU32(self, 468, readU32(self, 468) | 0x00400000u);
            break;
        case 7u:
            if (readU8(self, 584) != 4u)
                writeU8(self, 584, 5u);
            break;
        default:
            break;
        }
    } else {
        writeU8(self, 584, 0u);
    }

    if ((readU32(self, 468) & 0x00080000u) != 0u) {
        writeU32(self, 468, readU32(self, 468) & 0xffe3ffffu);
        writeU32(self, 468, readU32(self, 468) | 0x00200000u);

        const u32 beh = readU32(self, 8);
        if ((readGlobalU16(beh + 304u) & 0x40u) != 0u)
            writeU32(self, 468, readU32(self, 468) | 0x40000000u);
        else
            writeU32(self, 468, readU32(self, 468) & 0xbfffffffu);

        const u32 beh2 = readU32(self, 8);
        s32 goalIdx = static_cast<s32>(readGlobalU32(beh2 + 256u));
        if (goalIdx < 0) {
            const s32 pathIdx = static_cast<s32>(readGlobalU32(beh2 + 44u));
            if (pathIdx >= 0 && pathIdx < static_cast<s32>(readGlobalU32(beh2 + 232u)))
                goalIdx = static_cast<s32>(
                    readGlobalU32(readGlobalU32(beh2 + 228u) + static_cast<u32>(pathIdx) * 4u));
            else
                goalIdx = -1;
        }

        const u8 st = readU8(self, 584);
        const bool activeState = (st == 1u || st == 2u || st == 4u || st == 5u);
        if (activeState) {
            if (goalIdx >= 0 && goalIdx < static_cast<s32>(static_cast<s8>(readU8(self, 406)))) {
                const s32 clampedIdx = (static_cast<u32>(goalIdx) < 16u) ? goalIdx : 0;
                writeF32(self, 348, readF32(self, 156 + clampedIdx * 12 + 0));
                writeF32(self, 352, readF32(self, 156 + clampedIdx * 12 + 4));
                writeF32(self, 356, readF32(self, 156 + clampedIdx * 12 + 8));

                botw::GuestLocal<std::array<botw::be<u32>, 3>> pathPtsArr;
                (*pathPtsArr.ptr())[0] = 0u;
                (*pathPtsArr.ptr())[1] = 0u;
                (*pathPtsArr.ptr())[2] = 0x80000000u;
                const u32 bA = readU32(self, 8);
                botw::abi::call<void>(readGlobalU32(readGlobalU32(bA) + 164u), bA,
                                      pathPtsArr.ptr());
                const u32 bB = readU32(self, 8);
                const s32 curPtIdx =
                    botw::abi::call<s32>(readGlobalU32(readGlobalU32(bB) + 172u), bB);
                if (curPtIdx >= 0 &&
                    curPtIdx < static_cast<s32>(static_cast<u32>((*pathPtsArr.ptr())[1]))) {
                    const u32 ptAddr =
                        static_cast<u32>((*pathPtsArr.ptr())[0]) + static_cast<u32>(curPtIdx) * 16u;
                    writeF32(self, 360, readGlobalF32(ptAddr + 0u));
                    writeF32(self, 364, readGlobalF32(ptAddr + 4u));
                    writeF32(self, 368, readGlobalF32(ptAddr + 8u));
                } else {
                    writeF32(self, 360, readF32(self, 348));
                    writeF32(self, 364, readF32(self, 352));
                    writeF32(self, 368, readF32(self, 356));
                }

                botw::GuestLocal<GuestVec3> steerOut;
                const u32 bC = readU32(self, 8);
                const u32 steerKind = botw::abi::call<u32>(
                    kCalcPathSteeringAddr, bC, readGlobalU32(readGlobalU32(bC + 12u) + 32u),
                    steerOut.ptr());
                if (steerKind == 0u) {
                    writeF32(self, 372, readF32(self, 360));
                    writeF32(self, 376, readF32(self, 364));
                    writeF32(self, 380, readF32(self, 368));
                    writeU32(self, 468, readU32(self, 468) & 0x7fffffffu);
                } else if (steerKind == 1u) {
                    writeF32(self, 372, static_cast<f32>(steerOut.ptr()->x));
                    writeF32(self, 376, static_cast<f32>(steerOut.ptr()->y));
                    writeF32(self, 380, static_cast<f32>(steerOut.ptr()->z));
                    writeU32(self, 468, readU32(self, 468) & 0x7fffffffu);
                } else if (steerKind == 2u) {
                    writeF32(self, 372, static_cast<f32>(steerOut.ptr()->x));
                    writeF32(self, 376, static_cast<f32>(steerOut.ptr()->y));
                    writeF32(self, 380, static_cast<f32>(steerOut.ptr()->z));
                    writeU32(self, 468, readU32(self, 468) | 0x80000000u);
                }

                writeF32(self, 640, botw::abi::call<f32>(kCalcPathDistAddr, self));
                writeU8(self, 407, 0u);
                botw::abi::call<void>(kAdvancePathNodeAddr, self);

                const u32 capAndFlags = static_cast<u32>((*pathPtsArr.ptr())[2]);
                (*pathPtsArr.ptr())[1] = 0u;
                if ((capAndFlags & 0x80000000u) == 0u) {
                    botw::abi::call<void>(
                        readGlobalU32(readGlobalU32(kHkTempAllocAddr) + 44u), kHkTempAllocAddr,
                        static_cast<u32>((*pathPtsArr.ptr())[0]), capAndFlags << 4u);
                }
            } else if ((readU32(self, 468) & 0x00051000u) == 0u) {
                resetNavTargetsLocked(self, cs, cZero);
            }
        }
    }

    if ((readU32(self, 468) & 0x00100000u) != 0u) {
        writeU32(self, 468, readU32(self, 468) & 0xffebffffu);
        writeU32(self, 468, readU32(self, 468) | 0x00200000u);
        const u8 st = readU8(self, 584);
        if (st == 0u || st == 3u)
            resetNavTargetsLocked(self, cs, cZero);
    }

    const u32 behFinal = readU32(self, 8);
    if ((readGlobalU16(behFinal + 304u) & 4u) != 0u) {
        if (botw::abi::call<u32>(kAdvancePathNodeAddr, self) != 0u) {
            const u32 b = readU32(self, 8);
            writeGlobalU16(b + 304u, static_cast<u16>(readGlobalU16(b + 304u) & ~4u));
        }
    }

    const u32 hkFinal = readU32(self, 4);
    const u32 behEnd = readU32(self, 8);
    writeF32(self, 472, readGlobalF32(hkFinal + 48u));
    writeF32(self, 476, readGlobalF32(hkFinal + 52u));
    writeF32(self, 480, readGlobalF32(hkFinal + 56u));
    writeF32(self, 484, readGlobalF32(behEnd + 276u));
    writeF32(self, 488, readGlobalF32(behEnd + 280u));
    writeF32(self, 492, readGlobalF32(behEnd + 284u));
    botw::abi::call<void>(kUnlockCsAddr, cs);
#else
    (void)self;
#endif
}

BOTW_EXPORT(0x03467110, &updateNavAgentVelocity);
BOTW_EXPORT(0x03467e0c, &syncNavAgentState);
BOTW_EXPORT(0x03468754, &submitNavAgentPathGoals);
BOTW_EXPORT(0x034690a8, &updateNavAgentPostStep);

} // namespace ksys
