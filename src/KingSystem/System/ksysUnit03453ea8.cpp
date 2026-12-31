#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_03453ea8 {

constexpr u32 kPhysicsWorldMgrPtrAddr = 0x1047c3d8u;
constexpr u32 kHavokHeapSingletonAddr = 0x105baf54u;

constexpr u32 kZeroF32Addr = 0x102c7dacu;
constexpr u32 kOneF32Addr = 0x102c7db0u;
constexpr u32 kHalfF32Addr = 0x102c7dc4u;
constexpr u32 kNegOneF32Addr = 0x102c7e00u;
constexpr u32 kPostStepVelParamAddr = 0x102c7e0cu;
constexpr u32 kPushbackDampAddr = 0x102c7e14u;
constexpr u32 kLengthSqEpsAddr = 0x102c7e2cu;
constexpr u32 kContactResetYAddr = 0x102c7e30u;

constexpr u32 kFnHasPhysicsBody = 0x03449cb8u;
constexpr u32 kFnGetControllerState = 0x0344a464u;
constexpr u32 kFnApplyVelocity = 0x0344ac6cu;
constexpr u32 kFnGetSupportFlags = 0x0344bf90u;
constexpr u32 kFnGetBodyHandle = 0x0344c5c4u;
constexpr u32 kFnUpdatePostStepSupport = 0x0344ddb8u;
constexpr u32 kFnApplyPostStepMotion = 0x03456f9cu;
constexpr u32 kFnCollectSupportHits = 0x03457e88u;
constexpr u32 kFnProcessSupportHits = 0x03458108u;
constexpr u32 kFnIsBodyActive = 0x03485be0u;
constexpr u32 kFnGetBodyId = 0x03487148u;
constexpr u32 kFnGetBodyTimeFactor = 0x0348846cu;
constexpr u32 kFnGetBodyLinearVel = 0x03488aecu;
constexpr u32 kFnGetBodyRotation = 0x03489670u;
constexpr u32 kFnSetBodyLinearVel = 0x03489708u;
constexpr u32 kFnSetBodyGravityFlag = 0x034905a8u;
constexpr u32 kFnLockPhysicsRead = 0x037fff98u;
constexpr u32 kFnUnlockPhysicsRead = 0x037fffbcu;
constexpr u32 kFnPostStepCharacterProxy = 0x038ccabcu;
constexpr u32 kFnGetProxySurfaceNormal = 0x041599acu;

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct Vec4fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
    botw::be<f32> w;
};

struct HavokArrayRaw {
    botw::be<u32> data;
    botw::be<u32> size;
    botw::be<u32> capacityAndFlags;
};

inline u8* guestByte(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(u8* base, s32 offset) { return *offsetPtr(base, offset); }

inline void writeU8(u8* base, s32 offset, u8 value) { *offsetPtr(base, offset) = value; }

inline u16 readU16(u8* base, s32 offset) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline void writeU16(u8* base, s32 offset, u16 value) {
    *botw::guest_to_host<botw::be<u16>>(botw::host_to_guest(base) + static_cast<u32>(offset)) =
        value;
}

inline u32 readU32(u8* base, s32 offset) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + static_cast<u32>(offset)) =
        value;
}

inline f32 readF32(u8* base, s32 offset) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void copyVec3Bits(u8* dst, s32 dstOff, u8* src, s32 srcOff) {
    writeU32(dst, dstOff + 0, readU32(src, srcOff + 0));
    writeU32(dst, dstOff + 4, readU32(src, srcOff + 4));
    writeU32(dst, dstOff + 8, readU32(src, srcOff + 8));
}

inline f32 psRsqrteSqrt(f32 lenSq, f32 oneConst, f32 halfConst, f32 epsConst) {
    const f32 diff = lenSq - epsConst;
    const f32 zeroVal = epsConst - epsConst;
    if (!(diff >= 0.0f))
        return zeroVal;
    if (std::isinf(lenSq) || lenSq <= 0.0f)
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(lenSq)));
    const f32 estSq = static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(est));
    const f32 rem = static_cast<f32>(
        -std::fma(static_cast<f64>(lenSq), static_cast<f64>(estSq), -static_cast<f64>(oneConst)));
    const f32 halfEst = static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(halfConst));
    const f32 inv = static_cast<f32>(
        std::fma(static_cast<f64>(rem), static_cast<f64>(halfEst), static_cast<f64>(est)));
    return static_cast<f32>(static_cast<f64>(inv) * static_cast<f64>(lenSq));
}

inline void freeHavokArray(HavokArrayRaw* arr) {
    const u32 capFlags = static_cast<u32>(arr->capacityAndFlags);
    arr->size = 0u;
    if ((capFlags & 0x80000000u) == 0u) {
        const u32 vtbl = readGlobalU32(kHavokHeapSingletonAddr);
        const u32 freeFn = readGlobalU32(vtbl + 44u);
        botw::abi::call<void>(freeFn, guestByte(kHavokHeapSingletonAddr),
                              guestByte(static_cast<u32>(arr->data)), capFlags << 6);
    }
}

} // namespace detail_03453ea8

#endif // BOTW_GUEST_LAYOUT

u32 postStepCharacterController_0344df94(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03453ea8;

    const u32 active = botw::abi::call<u32>(kFnIsBodyActive, guestByte(readU32(self, 4)));
    u16 flagsE4 = readU16(self, 0xe4);
    if ((active & 0xffu) == 1u)
        flagsE4 = static_cast<u16>(flagsE4 & ~1u);
    else
        flagsE4 = static_cast<u16>(flagsE4 | 1u);
    writeU16(self, 0xe4, flagsE4);

    auto failEarly = [&]() -> u32 {
        botw::abi::call<void>(kFnSetBodyGravityFlag, guestByte(readU32(self, 4)), 1u);
        return 0u;
    };

    if ((flagsE4 & 0x8u) != 0u)
        return failEarly();
    if (botw::abi::call<u32>(kFnHasPhysicsBody, self) == 0u)
        return failEarly();
    const u32 flagsE8 = readU32(self, 0xe8);
    if ((flagsE8 & 0x4u) != 0u)
        return failEarly();
    flagsE4 = readU16(self, 0xe4);
    if ((flagsE4 & 0x2u) != 0u)
        return failEarly();
    if (readU8(self, 0xfc) == 0u)
        return failEarly();
    const u32 bit5 = (flagsE4 >> 5) & 1u;
    if ((flagsE4 & 1u) != 0u && bit5 == 0u && (flagsE8 & 0x80u) == 0u)
        return failEarly();

    const u32 zeroBits = readGlobalU32(kZeroF32Addr);
    const u32 oneBits = readGlobalU32(kOneF32Addr);
    const f32 zeroF = readGlobalF32(kZeroF32Addr);
    const f32 oneF = readGlobalF32(kOneF32Addr);

    u32 gravityFlag = (bit5 != 0u || (flagsE8 & 0x80u) != 0u) ? 0u : 1u;
    if (gravityFlag != 0u) {
        if ((readU16(self, 0xe6) & 0x200u) != 0u) {
            gravityFlag = 0u;
        } else {
            u8* surfVec =
                botw::abi::call<u8*>(kFnGetProxySurfaceNormal, guestByte(readU32(self, 0x14)));
            const f32 s0 = readF32(surfVec, 0);
            const f32 s1 = readF32(surfVec, 4);
            const f32 s2 = readF32(surfVec, 8);
            const f32 lenSq = std::fma(s2, s2, s0 * s0) + (s1 * s1);
            const f32 len = psRsqrteSqrt(lenSq, oneF, readGlobalF32(kHalfF32Addr),
                                         readGlobalF32(kLengthSqEpsAddr));
            if (len > zeroF)
                gravityFlag = 0u;
        }
    }

    botw::abi::call<void>(kFnSetBodyGravityFlag, guestByte(readU32(self, 4)), gravityFlag);

    u8* contactListener = guestByte(readU32(self, 0x20));
    if (readU32(contactListener, 0xc) == 0u) {
        const u32 resetYBits = readGlobalU32(kContactResetYAddr);
        writeU8(contactListener, 0x49, 0u);
        writeU8(contactListener, 0x50, 0u);
        writeU32(contactListener, 0x80, zeroBits);
        writeU32(contactListener, 0x40, resetYBits);
        writeU8(contactListener, 0x4d, 0u);
        writeU32(contactListener, 0x58, zeroBits);
        writeU8(contactListener, 0x48, 0u);
        writeU8(contactListener, 0x4b, 0u);
        writeU32(contactListener, 0x5c, zeroBits);
        writeU32(contactListener, 0x78, zeroBits);
        writeU8(contactListener, 0x4c, 0u);
        writeU8(contactListener, 0x4e, 0u);
        writeU32(contactListener, 0x7c, zeroBits);
        writeU32(contactListener, 0x54, zeroBits);
        writeU8(contactListener, 0x4f, 0u);
    }

    writeU8(self, 0xfc, 0u);

    botw::GuestLocal<Vec3fRaw> bodyVel;
    botw::abi::call<void>(kFnGetBodyLinearVel, guestByte(readU32(self, 4)), bodyVel.ptr());

    const f32 vxInit = static_cast<f32>(bodyVel->x);
    const f32 vyInit = static_cast<f32>(bodyVel->y);
    const f32 vzInit = static_cast<f32>(bodyVel->z);
    if (!(vxInit == vxInit) || !(vyInit == vyInit) || !(vzInit == vzInit))
        return 0u;

    botw::GuestLocal<Vec3fRaw> vel;
    vel->x = vxInit;
    vel->y = vyInit;
    vel->z = vzInit;

    const f32 negOneF = readGlobalF32(kNegOneF32Addr);

    {
        const f32 prevX = readF32(self, 0x1e4);
        const f32 sCur = (vxInit >= 0.0f) ? oneF : negOneF;
        const f32 sPrev = (prevX >= 0.0f) ? oneF : negOneF;
        if ((sCur * sPrev < zeroF) || (std::fabs(vxInit) > std::fabs(prevX)))
            vel->x = prevX;
    }

    {
        const f32 prevY = readF32(self, 0x1e8);
        const f32 sCur = (vyInit >= 0.0f) ? oneF : negOneF;
        const f32 sPrev = (prevY >= 0.0f) ? oneF : negOneF;
        if (sCur > zeroF) {
            if ((sCur * sPrev < zeroF) || (std::fabs(vyInit) > std::fabs(prevY)))
                vel->y = prevY;
        }
    }

    f32 vzClamped = vzInit;
    {
        const f32 prevZ = readF32(self, 0x1ec);
        const f32 sCur = (vzInit >= 0.0f) ? oneF : negOneF;
        const f32 sPrev = (prevZ >= 0.0f) ? oneF : negOneF;
        if ((sCur * sPrev < zeroF) || (std::fabs(vzInit) > std::fabs(prevZ)))
            vzClamped = prevZ;
    }

    const f32 invScale = oneF / readF32(self, 0x104);
    vel->x = static_cast<f32>(vel->x) * invScale;
    vel->y = static_cast<f32>(vel->y) * invScale;
    vel->z = vzClamped * invScale;

    botw::GuestLocal<HavokArrayRaw> manifoldArr;
    manifoldArr->data = 0u;
    manifoldArr->size = 0u;
    manifoldArr->capacityAndFlags = 0x80000000u;

    u8* sub10 = guestByte(readU32(self, 0x10));
    u8* supportInfo = offsetPtr(sub10, 0x40);
    botw::abi::call<void>(kFnLockPhysicsRead, guestByte(readGlobalU32(kPhysicsWorldMgrPtrAddr)),
                          0u);

    u8* sub8 = guestByte(readU32(self, 8));
    const u32 queryFn = readGlobalU32(readU32(sub8, 0) + 52u);
    const u32 hitCount = botw::abi::call<u32>(
        queryFn, sub8, offsetPtr(guestByte(readU32(self, 0x10)), 0x80), manifoldArr.ptr());
    writeU32(sub10, 0x40, hitCount);

    if (hitCount != 0u) {
        botw::abi::call<void>(kFnCollectSupportHits, guestByte(readU32(self, 8)), manifoldArr.ptr(),
                              supportInfo);
        const u32 fE8 = readU32(self, 0xe8);
        if ((fE8 & 0x100u) != 0u) {
            u32 specialFlag = 0u;
            if ((fE8 & 0x10u) != 0u) {
                u8* supFlags = botw::abi::call<u8*>(kFnGetSupportFlags, self);
                if ((readU32(supFlags, 0) & 0x20000000u) != 0u)
                    specialFlag = 1u;
            }
            botw::GuestLocal<u8> filterFlag(static_cast<u8>(((fE8 >> 10) & 1u) ^ 1u));
            const u32 bodyHandle = botw::abi::call<u32>(kFnGetBodyHandle, self);
            const u32 bodyId = botw::abi::call<u32>(kFnGetBodyId, bodyHandle);
            botw::GuestLocal<botw::be<u32>> bodyIdLocal(bodyId);
            botw::abi::call<void>(kFnProcessSupportHits, guestByte(readU32(self, 8)),
                                  manifoldArr.ptr(), filterFlag.ptr(), supportInfo,
                                  bodyIdLocal.ptr(), specialFlag);
        }
    } else {
        writeU32(supportInfo, 16, zeroBits);
        writeU32(supportInfo, 20, oneBits);
        writeU32(supportInfo, 24, zeroBits);
        writeU32(supportInfo, 28, zeroBits);
        writeU32(supportInfo, 32, zeroBits);
        writeU32(supportInfo, 36, zeroBits);
        writeU32(supportInfo, 40, zeroBits);
        writeU32(supportInfo, 44, zeroBits);
    }

    botw::abi::call<void>(kFnUnlockPhysicsRead, guestByte(readGlobalU32(kPhysicsWorldMgrPtrAddr)),
                          0u);
    botw::abi::call<void>(kFnSetBodyLinearVel, guestByte(readU32(self, 4)), vel.ptr(),
                          readGlobalF32(kPostStepVelParamAddr));
    botw::abi::call<void>(kFnUpdatePostStepSupport, self, supportInfo, manifoldArr.ptr());

    u8* sub10Cur = guestByte(readU32(self, 0x10));
    copyVec3Bits(sub10Cur, 0xa0, reinterpret_cast<u8*>(vel.ptr()), 0);
    writeU32(sub10Cur, 0xac, zeroBits);

    botw::GuestLocal<Vec4fRaw> outMotion;
    botw::abi::call<void>(kFnPostStepCharacterProxy, guestByte(readU32(self, 0x14)),
                          guestByte(readU32(self, 0x10)), outMotion.ptr());

    if (botw::abi::call<u32>(kFnGetControllerState, self) == 0u) {
        const u32 bodyHandle = botw::abi::call<u32>(kFnGetBodyHandle, self);
        botw::GuestLocal<Vec4fRaw> quat;
        botw::abi::call<void>(kFnGetBodyRotation, quat.ptr(), bodyHandle);

        const f32 qx = static_cast<f32>(quat->x);
        const f32 qy = static_cast<f32>(quat->y);
        const f32 qz = static_cast<f32>(quat->z);
        const f32 qw = static_cast<f32>(quat->w);
        const f32 vx = static_cast<f32>(vel->x);
        const f32 vy = static_cast<f32>(vel->y);
        const f32 vz = static_cast<f32>(vel->z);

        const f32 t8a = qy * vz;
        const f32 t5 = qx * vy;
        const f32 t8b = std::fma(qz, vy, -t8a);
        const f32 t10a = qz * vx;
        const f32 t0a = qy * vy;
        const f32 t4 = std::fma(qx, vz, -t10a);
        const f32 t10b = std::fma(qx, vx, t0a);
        const f32 rx = std::fma(qw, vx, t8b);
        const f32 t12a = std::fma(qy, vx, -t5);
        const f32 ry = std::fma(qw, vy, t4);
        const f32 rz = std::fma(qw, vz, t12a);
        const f32 t11a = ry * qx;
        const f32 rw = std::fma(qz, vz, t10b);
        const f32 t11b = std::fma(rx, qy, -t11a);
        const f32 t6 = ry * qz;
        const f32 t11c = std::fma(rz, qw, t11b);
        const f32 t7a = std::fma(rx, qw, t6);
        const f32 localZ = std::fma(rw, qz, t11c);
        const f32 t8c = -(std::fma(rz, qy, -t7a));
        const f32 signZ = (-localZ >= 0.0f) ? oneF : negOneF;
        const f32 localX = std::fma(rw, qx, t8c);

        botw::GuestLocal<Vec3fRaw> motionInput;
        motionInput->x = localZ * signZ;
        motionInput->y = localX * readF32(self, 0xd0);
        motionInput->z = zeroF;

        const u32 flag13 = (readU32(self, 0xe8) >> 13) & 1u;
        botw::abi::call<void>(kFnApplyPostStepMotion, guestByte(readU32(self, 0x24)),
                              motionInput.ptr(), guestByte(readU32(self, 0x10)), outMotion.ptr(),
                              flag13);

        botw::GuestLocal<Vec3fRaw> motionVec;
        copyVec3Bits(reinterpret_cast<u8*>(motionVec.ptr()), 0,
                     reinterpret_cast<u8*>(outMotion.ptr()), 0);
        botw::abi::call<void>(kFnApplyVelocity, self, motionVec.ptr(), 0u, 0u);
    }

    u32 keepFlag = (readU16(self, 0xe6) >> 3) & 1u;
    if (keepFlag != 0u && readU8(guestByte(readU32(self, 0x20)), 0x4f) != 0u &&
        (readU32(self, 0xe8) & 0x20000u) == 0u) {
        if (readF32(self, 0x188) < readGlobalF32(kPushbackDampAddr))
            keepFlag = 0u;
    }

    u8 sub24Flag = 1u;
    u8* sub24 = guestByte(readU32(self, 0x24));
    if (keepFlag == 0u) {
        const u32 bodyHandle = botw::abi::call<u32>(kFnGetBodyHandle, self);
        const f32 timeFactor = botw::abi::call<f32>(kFnGetBodyTimeFactor, bodyHandle);
        if (!(timeFactor < oneF))
            sub24Flag = 0u;
    }

    writeU8(sub24, 0x78, sub24Flag);
    writeU8(guestByte(readU32(self, 0x28)), 0x1c,
            static_cast<u8>((readU16(self, 0xe6) >> 10) & 1u));
    writeU8(guestByte(readU32(self, 0x1c)), 0x28, 0u);
    writeU16(self, 0xe4, static_cast<u16>((readU16(self, 0xe4) & 0xffdfu) | 0x10u));

    freeHavokArray(manifoldArr.ptr());
    return 1u;
#else
    (void)self;
    return 0u;
#endif
}

BOTW_EXPORT(0x0344df94, &postStepCharacterController_0344df94);

} // namespace ksys
