#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_03464620 {

constexpr u32 kFnCalcSlopeDownDir = 0x03455738u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnMtx34RotateVec = 0x03c6fe08u;
constexpr u32 kFnMtx34Invert = 0x03c6ff74u;
constexpr u32 kFnMtx34Mul = 0x03c6fe90u;
constexpr u32 kFnMtx33MakeAxisAngle = 0x0203d528u;
constexpr u32 kFnQuatNormSq = 0x0208dcd4u;
constexpr u32 kFnTransformSetRotation = 0x03f988acu;

constexpr u32 kFnHingePreUpdate = 0x03464f0cu;
constexpr u32 kFnHingeGetBodyMtx = 0x03465d80u;
constexpr u32 kFnHingeGetOtherMtx = 0x03465d5cu;
constexpr u32 kFnHingeSetTargetMtx = 0x03465dc8u;

constexpr u32 kFnAtan2f = 0x04210e90u;
constexpr u32 kFnPowf = 0x0421067cu;
constexpr u32 kFnOSGetCoreId = 0x04005070u;

constexpr u32 kAddrUnitY = 0x10549de8u;
constexpr u32 kAddrTimingMgrPtr = 0x1047c258u;
constexpr u32 kAddrCoreSlotTable = 0x1054aba0u;

constexpr f32 kRadToDeg = 57.2957763671875f;
constexpr f32 kDegToRad = 0.01745329238474369f;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* addGuestOffset(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* base, s32 offset) {
    return *addGuestOffset(const_cast<u8*>(base), offset);
}

inline u16 readU16(const u8* base, s32 offset) {
    const u8* ptr = addGuestOffset(const_cast<u8*>(base), offset);
    return static_cast<u16>((static_cast<u16>(ptr[0]) << 8) | static_cast<u16>(ptr[1]));
}

inline u32 readU32(const u8* base, s32 offset) {
    const u8* ptr = addGuestOffset(const_cast<u8*>(base), offset);
    return (static_cast<u32>(ptr[0]) << 24) | (static_cast<u32>(ptr[1]) << 16) |
           (static_cast<u32>(ptr[2]) << 8) | static_cast<u32>(ptr[3]);
}

inline f32 readF32(const u8* base, s32 offset) { return std::bit_cast<f32>(readU32(base, offset)); }

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU8(u8* base, s32 offset, u8 value) { *addGuestOffset(base, offset) = value; }

inline void writeU32(u8* base, s32 offset, u32 value) {
    u8* ptr = addGuestOffset(base, offset);
    ptr[0] = static_cast<u8>(value >> 24);
    ptr[1] = static_cast<u8>(value >> 16);
    ptr[2] = static_cast<u8>(value >> 8);
    ptr[3] = static_cast<u8>(value);
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    writeU32(base, offset, std::bit_cast<u32>(value));
}

inline f32 f32MulStrict(f32 a, f32 b) {
    volatile f32 prod = static_cast<f32>(a * b);
    return prod;
}

inline f32 f32AddStrict(f32 a, f32 b) {
    volatile f32 sum = static_cast<f32>(a + b);
    return sum;
}

inline f32 f32SubStrict(f32 a, f32 b) {
    volatile f32 diff = static_cast<f32>(a - b);
    return diff;
}

inline f32 f32DivStrict(f32 a, f32 b) {
    volatile f32 quot = static_cast<f32>(a / b);
    return quot;
}

inline f32 ppcFmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 ppcFnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 ppcNeg(f32 x) { return std::bit_cast<f32>(std::bit_cast<u32>(x) ^ 0x80000000u); }

inline f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return (cond >= 0.0f) ? geZero : ltZero; }

inline f32 ppcInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 rem = ppcFnmsubs(estSq, x, 3.0f);
    return f32MulStrict(rem, halfEst);
}

inline s32 ppcFctiwz(f32 x) {
    if (std::isnan(x))
        return static_cast<s32>(0x80000000u);
    const f64 d = static_cast<f64>(x);
    if (d >= 2147483647.0)
        return 2147483647;
    if (d <= -2147483648.0)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(d);
}

inline f32 vec3DotPs(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    const f32 xy = f32AddStrict(f32MulStrict(ax, bx), f32MulStrict(ay, by));
    return ppcFmadds(az, bz, xy);
}

inline void normalizeVec3InPlace(f32& x, f32& y, f32& z) {
    const f32 yy = f32MulStrict(y, y);
    const f32 xySq = ppcFmadds(x, x, yy);
    const f32 lenSq = ppcFmadds(z, z, xySq);
    if (lenSq > 0.0f) {
        const f32 inv = ppcInvSqrt(lenSq);
        x = f32MulStrict(x, inv);
        y = f32MulStrict(y, inv);
        z = f32MulStrict(z, inv);
    }
}

inline f32 fetchCoreDeltaTime() {
    u8* timingMgr = readPtr(guestPtr(kAddrTimingMgrPtr), 0);
    const u32 coreId = botw::abi::call<u32>(kFnOSGetCoreId);
    const u32 slotIdx = readU32(guestPtr(kAddrCoreSlotTable), static_cast<s32>(coreId * 4u));
    u8* slotPtr =
        addGuestOffset(timingMgr, 0xc0 + (slotIdx < 3u ? static_cast<s32>(slotIdx * 4u) : 0));
    return readF32(readPtr(slotPtr, 0), 0);
}

inline f32 signedPowDeltaTime(f32 base) {
    if (base < 0.0f) {
        const f32 posBase = ppcNeg(base);
        const f32 dt = fetchCoreDeltaTime();
        const f32 powered = botw::abi::call<f32>(kFnPowf, posBase, dt);
        return ppcNeg(powered);
    }
    const f32 dt = fetchCoreDeltaTime();
    return botw::abi::call<f32>(kFnPowf, base, dt);
}

inline f32 computeRoundedSlopeDegrees(u8* groundNormal) {
    const u8* unitY = guestPtr(kAddrUnitY);
    const f32 dotUp = vec3DotPs(readF32(groundNormal, 0x00), readF32(groundNormal, 0x04),
                                readF32(groundNormal, 0x08), readF32(unitY, 0x00),
                                readF32(unitY, 0x04), readF32(unitY, 0x08));

    botw::GuestLocal<std::array<u8, 12>> crossBuf;
    u8* cross = crossBuf.ptr()->data();
    botw::abi::call<void>(kFnVec3Cross, groundNormal, guestPtr(kAddrUnitY), cross);
    const f32 crossLen = botw::abi::call<f32>(kFnVec3Length, cross);
    const f32 angleRad = botw::abi::call<f32>(kFnAtan2f, crossLen, dotUp);

    const f32 deg100 = f32MulStrict(f32MulStrict(angleRad, kRadToDeg), 100.0f);
    const s32 rounded = (deg100 < 0.0f) ? ppcFctiwz(f32SubStrict(deg100, 0.5f))
                                        : ppcFctiwz(f32AddStrict(deg100, 0.5f));
    return f32MulStrict(static_cast<f32>(static_cast<f64>(rounded)), 0.01f);
}

inline void convertMatrix34ToTransformImpl(u8* dstTransform, const u8* srcMtx) {
    const f32 m00 = readF32(srcMtx, 0x00);
    const f32 m11 = readF32(srcMtx, 0x14);
    const f32 m22 = readF32(srcMtx, 0x28);

    const f32 sum01 = f32AddStrict(m00, m11);
    const f32 trace = f32AddStrict(sum01, m22);
    const f32 sum20 = f32AddStrict(m22, m00);
    const f32 tracePlus1 = f32AddStrict(trace, 1.0f);
    const f32 sum12 = f32AddStrict(m11, m22);

    const f32 qwSq = f32MulStrict(0.25f, tracePlus1);
    const f32 qxSq = ppcFnmsubs(0.5f, sum12, qwSq);
    const f32 qySq = ppcFnmsubs(0.5f, sum20, qwSq);
    const f32 qzSq = ppcFnmsubs(0.5f, sum01, qwSq);

    s32 dominant = 3;
    if (qwSq > qxSq) {
        if (qwSq > qySq) {
            if (qwSq > qzSq)
                dominant = 0;
        } else if (qySq > qzSq) {
            dominant = 2;
        }
    } else if (qxSq > qySq) {
        if (qxSq > qzSq)
            dominant = 1;
    } else if (qySq > qzSq) {
        dominant = 2;
    }

    f32 qx = 0.0f;
    f32 qy = 0.0f;
    f32 qz = 0.0f;
    f32 qw = 0.0f;

    if (dominant == 0) {
        const f32 inv = (qwSq > 0.0f) ? ppcInvSqrt(qwSq) : 0.0f;
        const f32 scale = f32MulStrict(inv, 0.25f);
        qw = f32MulStrict(qwSq, inv);
        qx = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x24), readF32(srcMtx, 0x18)), scale);
        qy = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x08), readF32(srcMtx, 0x20)), scale);
        qz = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x10), readF32(srcMtx, 0x04)), scale);
    } else if (dominant == 1) {
        const f32 inv = (qxSq > 0.0f) ? ppcInvSqrt(qxSq) : 0.0f;
        const f32 scale = f32MulStrict(inv, 0.25f);
        qx = f32MulStrict(qxSq, inv);
        qy = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x04), readF32(srcMtx, 0x10)), scale);
        qw = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x24), readF32(srcMtx, 0x18)), scale);
        qz = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x08), readF32(srcMtx, 0x20)), scale);
    } else if (dominant == 2) {
        const f32 inv = (qySq > 0.0f) ? ppcInvSqrt(qySq) : 0.0f;
        const f32 scale = f32MulStrict(inv, 0.25f);
        qy = f32MulStrict(qySq, inv);
        qw = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x08), readF32(srcMtx, 0x20)), scale);
        qz = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x18), readF32(srcMtx, 0x24)), scale);
        qx = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x10), readF32(srcMtx, 0x04)), scale);
    } else {
        const f32 inv = (qzSq > 0.0f) ? ppcInvSqrt(qzSq) : 0.0f;
        const f32 scale = f32MulStrict(inv, 0.25f);
        qz = f32MulStrict(qzSq, inv);
        qw = f32MulStrict(f32SubStrict(readF32(srcMtx, 0x10), readF32(srcMtx, 0x04)), scale);
        qx = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x20), readF32(srcMtx, 0x08)), scale);
        qy = f32MulStrict(f32AddStrict(readF32(srcMtx, 0x24), readF32(srcMtx, 0x18)), scale);
    }

    botw::GuestLocal<std::array<u8, 16>> quatBuf;
    u8* quat = quatBuf.ptr()->data();
    writeF32(quat, 0x00, qx);
    writeF32(quat, 0x04, qy);
    writeF32(quat, 0x08, qz);
    writeF32(quat, 0x0c, qw);

    const f32 normSq = botw::abi::call<f32>(kFnQuatNormSq, quat);
    if (normSq > 0.0f) {
        const f32 invNorm = ppcInvSqrt(normSq);
        qx = f32MulStrict(readF32(quat, 0x00), invNorm);
        qy = f32MulStrict(readF32(quat, 0x04), invNorm);
        qz = f32MulStrict(readF32(quat, 0x08), invNorm);
        qw = f32MulStrict(readF32(quat, 0x0c), invNorm);
    }

    botw::GuestLocal<std::array<u8, 16>> quatArgBuf;
    u8* quatArg = quatArgBuf.ptr()->data();
    writeF32(quatArg, 0x00, qx);
    writeF32(quatArg, 0x04, qy);
    writeF32(quatArg, 0x08, qz);
    writeF32(quatArg, 0x0c, qw);

    const u32 txBits = readU32(srcMtx, 0x0c);
    const u32 tyBits = readU32(srcMtx, 0x1c);
    const u32 tzBits = readU32(srcMtx, 0x2c);

    botw::abi::call<void>(kFnTransformSetRotation, dstTransform, quatArg);

    writeU32(dstTransform, 0x30, txBits);
    writeU32(dstTransform, 0x34, tyBits);
    writeU32(dstTransform, 0x38, tzBits);
    writeF32(dstTransform, 0x3c, 0.0f);
}

} // namespace detail_03464620
#endif

void applySlopeSlideVelocityA(u8* self, u8* groundNormal, u8* charCtrl, u8* ioVel) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03464620;

    const f32 velX = readF32(ioVel, 0x00);
    const f32 velY = readF32(ioVel, 0x04);
    const f32 velZ = readF32(ioVel, 0x08);

    botw::GuestLocal<std::array<u8, 12>> slopeDirBuf;
    u8* slopeDir = slopeDirBuf.ptr()->data();
    botw::abi::call<void>(kFnCalcSlopeDownDir, self, slopeDir, groundNormal);

    const f32 sx = readF32(slopeDir, 0x00);
    const f32 sy = readF32(slopeDir, 0x04);
    const f32 sz = readF32(slopeDir, 0x08);

    const f32 dot = vec3DotPs(velX, velY, velZ, sx, sy, sz);
    f32 projX = f32MulStrict(sx, dot);
    f32 projY = f32MulStrict(sy, dot);
    f32 projZ = f32MulStrict(sz, dot);

    const f32 perpX = f32SubStrict(velX, projX);
    const f32 perpY = f32SubStrict(velY, projY);
    const f32 perpZ = f32SubStrict(velZ, projZ);

    const f32 slopeDeg = computeRoundedSlopeDegrees(groundNormal);
    writeU8(self, 0x88, 0u);
    writeF32(self, 0x8c, slopeDeg);

    bool shouldSlide = false;
    if (readU8(self, 0x40) != 0u && !(readF32(self, 0x8c) < readF32(self, 0x4c))) {
        u8* p1 = readPtr(self, 0x94);
        u8* p2 = readPtr(p1, 0x04);
        const u16 matFlags = readU16(p2, 0xe6);
        if ((matFlags & 0x0004u) == 0u || (matFlags & 0x0008u) == 0u)
            shouldSlide = true;
    }

    if (shouldSlide) {
        const f32 projDotSlope = vec3DotPs(sx, sy, sz, projX, projY, projZ);
        writeU8(self, 0x88, 1u);
        if (projDotSlope < 0.0f) {
            const f32 decay = signedPowDeltaTime(readF32(self, 0x50));
            writeF32(self, 0x30, f32MulStrict(readF32(self, 0x30), decay));
        }

        const f32 gx = readF32(charCtrl, 0xb0);
        const f32 gy = readF32(charCtrl, 0xb4);
        const f32 gz = readF32(charCtrl, 0xb8);

        const f32 scale = f32MulStrict(f32MulStrict(readF32(self, 0x5c), readF32(charCtrl, 0x88)),
                                       readF32(self, 0x48));
        const f32 accX = f32MulStrict(gx, scale);
        const f32 accY = f32MulStrict(gy, scale);
        const f32 accZ = f32MulStrict(gz, scale);

        const f32 dt = fetchCoreDeltaTime();
        const f32 slideX = f32AddStrict(readF32(self, 0x34), f32MulStrict(accX, dt));
        f32 slideY = f32AddStrict(readF32(self, 0x38), f32MulStrict(accY, dt));
        const f32 slideZ = f32AddStrict(readF32(self, 0x3c), f32MulStrict(accZ, dt));

        writeF32(self, 0x34, slideX);
        writeF32(self, 0x38, slideY);
        writeF32(self, 0x3c, slideZ);

        const f32 maxSpeed = readF32(self, 0x58);
        const f32 negMaxSpeed = ppcNeg(maxSpeed);
        if (slideY < negMaxSpeed)
            slideY = negMaxSpeed;
        else if (slideY > maxSpeed)
            slideY = maxSpeed;
        writeF32(self, 0x38, slideY);

        writeU32(self, 0x44, 1u);
        projX = f32AddStrict(projX, readF32(self, 0x34));
        projY = f32AddStrict(projY, readF32(self, 0x38));
        projZ = f32AddStrict(projZ, readF32(self, 0x3c));
    } else {
        const f32 dt = fetchCoreDeltaTime();
        f32 factor = ppcFmadds(readF32(self, 0x54), dt, readF32(self, 0x30));
        if (factor > 1.0f)
            factor = 1.0f;
        writeF32(self, 0x30, factor);

        const f32 damping = signedPowDeltaTime(readF32(self, 0x60));
        writeF32(self, 0x34, f32MulStrict(readF32(self, 0x34), damping));
        writeF32(self, 0x38, f32MulStrict(readF32(self, 0x38), damping));
        writeF32(self, 0x3c, f32MulStrict(readF32(self, 0x3c), damping));

        writeU32(self, 0x44, 0u);
        projX = f32AddStrict(projX, readF32(self, 0x34));
        projY = f32AddStrict(projY, readF32(self, 0x38));
        projZ = f32AddStrict(projZ, readF32(self, 0x3c));
    }

    const f32 perpScale = signedPowDeltaTime(readF32(self, 0x30));
    const f32 outX = f32AddStrict(projX, f32MulStrict(perpX, perpScale));
    const f32 outY = f32AddStrict(projY, f32MulStrict(perpY, perpScale));
    const f32 outZ = f32AddStrict(projZ, f32MulStrict(perpZ, perpScale));

    writeF32(ioVel, 0x00, outX);
    writeF32(ioVel, 0x04, outY);
    writeF32(ioVel, 0x08, outZ);
    writeF32(ioVel, 0x0c, 0.0f);
#else
    (void)self;
    (void)groundNormal;
    (void)charCtrl;
    (void)ioVel;
#endif
}

BOTW_EXPORT(0x03455880, &applySlopeSlideVelocityA);

void applySlopeSlideVelocityB(u8* self, u8* groundNormal, u8* charCtrl, u8* ioVel) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03464620;
    (void)charCtrl;

    const f32 velX = readF32(ioVel, 0x00);
    const f32 velY = readF32(ioVel, 0x04);
    const f32 velZ = readF32(ioVel, 0x08);

    botw::GuestLocal<std::array<u8, 12>> slopeDirBuf;
    u8* slopeDir = slopeDirBuf.ptr()->data();
    botw::abi::call<void>(kFnCalcSlopeDownDir, self, slopeDir, groundNormal);

    const f32 sx = readF32(slopeDir, 0x00);
    const f32 sy = readF32(slopeDir, 0x04);
    const f32 sz = readF32(slopeDir, 0x08);

    const f32 dot = vec3DotPs(velX, velY, velZ, sx, sy, sz);
    f32 projX = f32MulStrict(sx, dot);
    f32 projY = f32MulStrict(sy, dot);
    f32 projZ = f32MulStrict(sz, dot);

    const f32 perpX = f32SubStrict(velX, projX);
    const f32 perpY = f32SubStrict(velY, projY);
    const f32 perpZ = f32SubStrict(velZ, projZ);

    const f32 slopeDeg = computeRoundedSlopeDegrees(groundNormal);
    writeU8(self, 0x88, 0u);
    writeF32(self, 0x8c, slopeDeg);

    if (readU8(self, 0x40) != 0u && !(readF32(self, 0x8c) < readF32(self, 0x64))) {
        writeF32(self, 0x34, 0.0f);
        writeF32(self, 0x38, 0.0f);
        writeF32(self, 0x3c, 0.0f);
        writeU8(self, 0x88, 1u);
        writeU32(self, 0x44, 1u);

        const f32 minAngle = readF32(self, 0x64);
        const f32 maxAngle = readF32(self, 0x68);
        const f32 maxSlideSpeed = readF32(self, 0x6c);
        const f32 accel = readF32(self, 0x70);

        f32 t = f32DivStrict(f32SubStrict(readF32(self, 0x8c), minAngle),
                             f32SubStrict(maxAngle, minAngle));
        if (t < 0.0f)
            t = 0.0f;
        else if (t > 1.0f)
            t = 1.0f;

        const f32 targetSpeed = f32MulStrict(t, maxSlideSpeed);
        const f32 diff = f32SubStrict(targetSpeed, readF32(self, 0x80));
        const f32 dir = ppcFsel(diff, 1.0f, -1.0f);
        const f32 signedAccel = f32MulStrict(dir, accel);

        const f32 dt = fetchCoreDeltaTime();
        f32 newSpeed = ppcFmadds(signedAccel, dt, readF32(self, 0x80));
        if (dir > 0.0f) {
            if (newSpeed > targetSpeed)
                newSpeed = targetSpeed;
        } else if (newSpeed < targetSpeed) {
            newSpeed = targetSpeed;
        }

        writeF32(self, 0x80, newSpeed);
        const f32 curSx = readF32(slopeDir, 0x00);
        const f32 curSy = readF32(slopeDir, 0x04);
        const f32 curSz = readF32(slopeDir, 0x08);
        const f32 slideX = f32MulStrict(curSx, newSpeed);
        const f32 slideY = f32MulStrict(curSy, newSpeed);
        const f32 slideZ = f32MulStrict(curSz, newSpeed);

        writeF32(self, 0x34, slideX);
        writeF32(self, 0x38, slideY);
        writeF32(self, 0x3c, slideZ);

        projX = f32AddStrict(projX, slideX);
        projY = f32AddStrict(projY, slideY);
        projZ = f32AddStrict(projZ, slideZ);
    } else {
        writeF32(self, 0x34, 0.0f);
        writeF32(self, 0x38, 0.0f);
        writeF32(self, 0x3c, 0.0f);
        writeU32(self, 0x44, 0u);
        writeF32(self, 0x80, 0.0f);

        projX = f32AddStrict(projX, 0.0f);
        projY = f32AddStrict(projY, 0.0f);
        projZ = f32AddStrict(projZ, 0.0f);
    }

    const f32 perpScale = signedPowDeltaTime(readF32(self, 0x30));
    const f32 outX = f32AddStrict(projX, f32MulStrict(perpX, perpScale));
    const f32 outY = f32AddStrict(projY, f32MulStrict(perpY, perpScale));
    const f32 outZ = f32AddStrict(projZ, f32MulStrict(perpZ, perpScale));

    writeF32(ioVel, 0x00, outX);
    writeF32(ioVel, 0x04, outY);
    writeF32(ioVel, 0x08, outZ);
    writeF32(ioVel, 0x0c, 0.0f);
#else
    (void)self;
    (void)groundNormal;
    (void)charCtrl;
    (void)ioVel;
#endif
}

BOTW_EXPORT(0x03455fdc, &applySlopeSlideVelocityB);

void convertMatrix34ToTransformA(u8* dstTransform, const u8* srcMtx) {
#if BOTW_GUEST_LAYOUT
    detail_03464620::convertMatrix34ToTransformImpl(dstTransform, srcMtx);
#else
    (void)dstTransform;
    (void)srcMtx;
#endif
}

BOTW_EXPORT(0x03460a64, &convertMatrix34ToTransformA);

void convertMatrix34ToTransformB(u8* dstTransform, const u8* srcMtx) {
#if BOTW_GUEST_LAYOUT
    detail_03464620::convertMatrix34ToTransformImpl(dstTransform, srcMtx);
#else
    (void)dstTransform;
    (void)srcMtx;
#endif
}

BOTW_EXPORT(0x03461b90, &convertMatrix34ToTransformB);

void updateHingeJointTargetMatrix(u8* self, u8* contextFlag, u8* targetDir) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03464620;

    if (contextFlag == nullptr || targetDir == nullptr)
        return;

    botw::abi::call<void>(kFnHingePreUpdate, readPtr(self, 0x04));
    u8* bodyMtx = botw::abi::call<u8*>(kFnHingeGetBodyMtx, readPtr(self, 0x04));

    const f32 bodyPosX = readF32(bodyMtx, 0x0c);
    const f32 bodyPosY = readF32(bodyMtx, 0x1c);
    const f32 bodyPosZ = readF32(bodyMtx, 0x2c);

    botw::GuestLocal<std::array<u8, 12>> axisBuf;
    botw::GuestLocal<std::array<u8, 12>> refDirBuf;
    u8* axisPtr = axisBuf.ptr()->data();
    u8* refDirPtr = refDirBuf.ptr()->data();

    botw::abi::call<void>(kFnMtx34RotateVec, bodyMtx, addGuestOffset(self, 0x14), axisPtr);
    botw::abi::call<void>(kFnMtx34RotateVec, bodyMtx, addGuestOffset(self, 0x08), refDirPtr);

    const f32 ax = readF32(axisPtr, 0x00);
    const f32 ay = readF32(axisPtr, 0x04);
    const f32 az = readF32(axisPtr, 0x08);

    const f32 tx = readF32(targetDir, 0x00);
    const f32 ty = readF32(targetDir, 0x04);
    const f32 tz = readF32(targetDir, 0x08);

    const f32 dotTarget = vec3DotPs(ax, ay, az, tx, ty, tz);
    f32 projTX = f32SubStrict(tx, f32MulStrict(ax, dotTarget));
    f32 projTY = f32SubStrict(ty, f32MulStrict(ay, dotTarget));
    f32 projTZ = f32SubStrict(tz, f32MulStrict(az, dotTarget));
    normalizeVec3InPlace(projTX, projTY, projTZ);

    botw::GuestLocal<std::array<u8, 12>> projTBuf;
    u8* projTPtr = projTBuf.ptr()->data();
    writeF32(projTPtr, 0x00, projTX);
    writeF32(projTPtr, 0x04, projTY);
    writeF32(projTPtr, 0x08, projTZ);

    u8* otherMtx = botw::abi::call<u8*>(kFnHingeGetOtherMtx, readPtr(self, 0x04));
    f32 deltaX = f32SubStrict(readF32(otherMtx, 0x0c), bodyPosX);
    f32 deltaY = f32SubStrict(readF32(otherMtx, 0x1c), bodyPosY);
    f32 deltaZ = f32SubStrict(readF32(otherMtx, 0x2c), bodyPosZ);
    normalizeVec3InPlace(deltaX, deltaY, deltaZ);

    const f32 curAx = readF32(axisPtr, 0x00);
    const f32 curAy = readF32(axisPtr, 0x04);
    const f32 curAz = readF32(axisPtr, 0x08);
    const f32 dotDelta = vec3DotPs(curAx, curAy, curAz, deltaX, deltaY, deltaZ);
    f32 curDirX = f32SubStrict(deltaX, f32MulStrict(curAx, dotDelta));
    f32 curDirY = f32SubStrict(deltaY, f32MulStrict(curAy, dotDelta));
    f32 curDirZ = f32SubStrict(deltaZ, f32MulStrict(curAz, dotDelta));
    normalizeVec3InPlace(curDirX, curDirY, curDirZ);

    botw::GuestLocal<std::array<u8, 12>> curDirBuf;
    u8* curDirPtr = curDirBuf.ptr()->data();
    writeF32(curDirPtr, 0x00, curDirX);
    writeF32(curDirPtr, 0x04, curDirY);
    writeF32(curDirPtr, 0x08, curDirZ);

    botw::GuestLocal<std::array<u8, 12>> crossBuf;
    u8* crossPtr = crossBuf.ptr()->data();
    botw::abi::call<void>(kFnVec3Cross, curDirPtr, projTPtr, crossPtr);

    f32 cx = readF32(crossPtr, 0x00);
    f32 cy = readF32(crossPtr, 0x04);
    f32 cz = readF32(crossPtr, 0x08);
    normalizeVec3InPlace(cx, cy, cz);
    writeF32(crossPtr, 0x00, cx);
    writeF32(crossPtr, 0x04, cy);
    writeF32(crossPtr, 0x08, cz);

    const f32 sign1 = ppcFsel(vec3DotPs(cx, cy, cz, readF32(axisPtr, 0x00), readF32(axisPtr, 0x04),
                                        readF32(axisPtr, 0x08)),
                              1.0f, -1.0f);

    const f32 dotCurProj =
        vec3DotPs(readF32(curDirPtr, 0x00), readF32(curDirPtr, 0x04), readF32(curDirPtr, 0x08),
                  readF32(projTPtr, 0x00), readF32(projTPtr, 0x04), readF32(projTPtr, 0x08));

    botw::GuestLocal<std::array<u8, 12>> crossLenBuf;
    u8* crossLenPtr = crossLenBuf.ptr()->data();
    botw::abi::call<void>(kFnVec3Cross, curDirPtr, projTPtr, crossLenPtr);
    const f32 crossLen1 = botw::abi::call<f32>(kFnVec3Length, crossLenPtr);
    const f32 ang1 = botw::abi::call<f32>(kFnAtan2f, crossLen1, dotCurProj);

    f32 deg1 = f32MulStrict(f32MulStrict(ang1, sign1), kRadToDeg);
    const f32 minDeg = f32SubStrict(readF32(self, 0x30), readF32(self, 0x24));
    const f32 maxDeg = readF32(self, 0x2c);
    if (deg1 < minDeg)
        deg1 = minDeg;
    else if (deg1 > maxDeg)
        deg1 = maxDeg;

    botw::GuestLocal<std::array<u8, 36>> rotMtx1Buf;
    u8* rotMtx1 = rotMtx1Buf.ptr()->data();
    botw::abi::call<void>(kFnMtx33MakeAxisAngle, rotMtx1, axisPtr, f32MulStrict(deg1, kDegToRad));

    const f32 cdx = readF32(curDirPtr, 0x00);
    const f32 cdy = readF32(curDirPtr, 0x04);
    const f32 cdz = readF32(curDirPtr, 0x08);
    const f32 rotX = ppcFmadds(
        readF32(rotMtx1, 0x08), cdz,
        ppcFmadds(readF32(rotMtx1, 0x00), cdx, f32MulStrict(readF32(rotMtx1, 0x04), cdy)));
    const f32 rotY = ppcFmadds(
        readF32(rotMtx1, 0x14), cdz,
        ppcFmadds(readF32(rotMtx1, 0x0c), cdx, f32MulStrict(readF32(rotMtx1, 0x10), cdy)));
    const f32 rotZ = ppcFmadds(
        readF32(rotMtx1, 0x20), cdz,
        ppcFmadds(readF32(rotMtx1, 0x18), cdx, f32MulStrict(readF32(rotMtx1, 0x1c), cdy)));
    writeF32(projTPtr, 0x00, rotX);
    writeF32(projTPtr, 0x04, rotY);
    writeF32(projTPtr, 0x08, rotZ);

    botw::abi::call<void>(kFnVec3Cross, refDirPtr, projTPtr, crossPtr);
    f32 cx2 = readF32(crossPtr, 0x00);
    f32 cy2 = readF32(crossPtr, 0x04);
    f32 cz2 = readF32(crossPtr, 0x08);
    normalizeVec3InPlace(cx2, cy2, cz2);
    writeF32(crossPtr, 0x00, cx2);
    writeF32(crossPtr, 0x04, cy2);
    writeF32(crossPtr, 0x08, cz2);

    const f32 sign2 = ppcFsel(vec3DotPs(cx2, cy2, cz2, readF32(axisPtr, 0x00),
                                        readF32(axisPtr, 0x04), readF32(axisPtr, 0x08)),
                              1.0f, -1.0f);

    const f32 dotProjRef =
        vec3DotPs(readF32(projTPtr, 0x00), readF32(projTPtr, 0x04), readF32(projTPtr, 0x08),
                  readF32(refDirPtr, 0x00), readF32(refDirPtr, 0x04), readF32(refDirPtr, 0x08));

    botw::abi::call<void>(kFnVec3Cross, projTPtr, refDirPtr, crossLenPtr);
    const f32 crossLen2 = botw::abi::call<f32>(kFnVec3Length, crossLenPtr);
    const f32 ang2 = botw::abi::call<f32>(kFnAtan2f, crossLen2, dotProjRef);

    const f32 deg2 = ppcFmadds(f32MulStrict(ang2, sign2), kRadToDeg, readF32(self, 0x24));
    const f32 rad2 = f32MulStrict(f32MulStrict(deg2, readF32(self, 0x20)), kDegToRad);

    botw::GuestLocal<std::array<u8, 36>> rotMtx2Buf;
    u8* rotMtx2 = rotMtx2Buf.ptr()->data();
    botw::abi::call<void>(kFnMtx33MakeAxisAngle, rotMtx2, axisPtr, rad2);

    const f32 b00 = readF32(bodyMtx, 0x00);
    const f32 b01 = readF32(bodyMtx, 0x04);
    const f32 b02 = readF32(bodyMtx, 0x08);
    const f32 b10 = readF32(bodyMtx, 0x10);
    const f32 b11 = readF32(bodyMtx, 0x14);
    const f32 b12 = readF32(bodyMtx, 0x18);
    const f32 b20 = readF32(bodyMtx, 0x20);
    const f32 b21 = readF32(bodyMtx, 0x24);
    const f32 b22 = readF32(bodyMtx, 0x28);

    botw::GuestLocal<std::array<u8, 48>> outMtxBuf;
    u8* outMtx = outMtxBuf.ptr()->data();
    for (s32 row = 0; row < 3; ++row) {
        const f32 r0 = readF32(rotMtx2, row * 12 + 0);
        const f32 r1 = readF32(rotMtx2, row * 12 + 4);
        const f32 r2 = readF32(rotMtx2, row * 12 + 8);
        const f32 c0 = ppcFmadds(b20, r2, ppcFmadds(b10, r1, f32MulStrict(b00, r0)));
        const f32 c1 = ppcFmadds(b21, r2, ppcFmadds(b11, r1, f32MulStrict(b01, r0)));
        const f32 c2 = ppcFmadds(r2, b22, ppcFmadds(r0, b02, f32MulStrict(r1, b12)));
        writeF32(outMtx, row * 16 + 0, c0);
        writeF32(outMtx, row * 16 + 4, c1);
        writeF32(outMtx, row * 16 + 8, c2);
    }
    writeF32(outMtx, 0x0c, bodyPosX);
    writeF32(outMtx, 0x1c, bodyPosY);
    writeF32(outMtx, 0x2c, bodyPosZ);

    u8* curMtx = botw::abi::call<u8*>(kFnHingeGetOtherMtx, readPtr(self, 0x04));
    botw::GuestLocal<std::array<u8, 48>> invMtxBuf;
    botw::GuestLocal<std::array<u8, 48>> resultMtxBuf;
    u8* invMtx = invMtxBuf.ptr()->data();
    u8* resultMtx = resultMtxBuf.ptr()->data();

    botw::abi::call<void>(kFnMtx34Invert, curMtx, invMtx);
    botw::abi::call<void>(kFnMtx34Mul, invMtx, outMtx, resultMtx);
    botw::abi::call<void>(kFnHingeSetTargetMtx, readPtr(self, 0x04), resultMtx);
#else
    (void)self;
    (void)contextFlag;
    (void)targetDir;
#endif
}

BOTW_EXPORT(0x034631b0, &updateHingeJointTargetMatrix);

} // namespace ksys
