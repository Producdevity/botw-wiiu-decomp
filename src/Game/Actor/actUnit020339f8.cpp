#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actUnit020339f8 {

constexpr u32 kAddrZeroF32 = 0x10006480u;
constexpr u32 kAddrOneF32 = 0x10006484u;
constexpr u32 kAddrHalfF32 = 0x10006488u;
constexpr u32 kAddrThreeF32 = 0x10006498u;
constexpr u32 kAddrTwoPiF32 = 0x100064d4u;
constexpr u32 kAddrDegToRadF32 = 0x100064d8u;
constexpr u32 kAddrHeightAvgWeightF32 = 0x100064dcu;
constexpr u32 kAddrHeightSelfWeightF32 = 0x100064e0u;

constexpr u32 kAddrWorldTimeMgr = 0x1047c258u;
constexpr u32 kAddrCoreDeltaSlotTable = 0x1054aba0u;

constexpr u32 kFnGetCoreId = 0x020077c4u;
constexpr u32 kFnPowF = 0x0202356cu;
constexpr u32 kFnCalcCenterPos = 0x02031450u;
constexpr u32 kFnCalcLimbDir = 0x02031648u;
constexpr u32 kFnUpdateLimbDist = 0x020321d0u;
constexpr u32 kFnCalcLimbTargetPos = 0x02032260u;
constexpr u32 kFnSinF = 0x02034470u;
constexpr u32 kFnMakeRotMtx33 = 0x020344ecu;
constexpr u32 kFnStepPhaseTimer = 0x037924b4u;

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 12);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *offsetGuestConst(base, offset); }

inline u32 readGuestU32(const u8* base, u32 offset) {
    return static_cast<u32>(
        *reinterpret_cast<const botw::be<u32>*>(offsetGuestConst(base, offset)));
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) { return guestPtr(readGuestU32(base, offset)); }

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = val;
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline u8* readGlobalPtr(u32 addr) { return guestPtr(readGlobalU32(addr)); }

inline Vec3 readVec3(const u8* base, u32 offset) {
    return {readGuestF32(base, offset), readGuestF32(base, offset + 4u),
            readGuestF32(base, offset + 8u)};
}

inline void writeVec3(u8* base, u32 offset, const Vec3& v) {
    writeGuestF32(base, offset, v.x);
    writeGuestF32(base, offset + 4u, v.y);
    writeGuestF32(base, offset + 8u, v.z);
}

inline f32 addF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a + b);
    return res;
}

inline f32 subF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a - b);
    return res;
}

inline f32 mulF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a * b);
    return res;
}

inline f32 negF32(f32 a) { return std::bit_cast<f32>(std::bit_cast<u32>(a) ^ 0x80000000u); }

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 fnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return mulF32(fnmsubs(estSq, value, three), halfEst);
}

inline Vec3 addVec3(const Vec3& a, const Vec3& b) {
    return {addF32(a.x, b.x), addF32(a.y, b.y), addF32(a.z, b.z)};
}

inline Vec3 subVec3(const Vec3& a, const Vec3& b) {
    return {subF32(a.x, b.x), subF32(a.y, b.y), subF32(a.z, b.z)};
}

inline Vec3 mulVec3Scalar(const Vec3& v, f32 s) {
    return {mulF32(v.x, s), mulF32(v.y, s), mulF32(v.z, s)};
}

inline Vec3 mulMtx33Vec3(const u8* mtx, const Vec3& v) {
    const f32 m00 = readGuestF32(mtx, 0x00u);
    const f32 m01 = readGuestF32(mtx, 0x04u);
    const f32 m02 = readGuestF32(mtx, 0x08u);
    const f32 m10 = readGuestF32(mtx, 0x0cu);
    const f32 m11 = readGuestF32(mtx, 0x10u);
    const f32 m12 = readGuestF32(mtx, 0x14u);
    const f32 m20 = readGuestF32(mtx, 0x18u);
    const f32 m21 = readGuestF32(mtx, 0x1cu);
    const f32 m22 = readGuestF32(mtx, 0x20u);
    return {
        fmadds(m02, v.z, fmadds(m00, v.x, mulF32(m01, v.y))),
        fmadds(m12, v.z, fmadds(m10, v.x, mulF32(m11, v.y))),
        fmadds(m22, v.z, fmadds(m20, v.x, mulF32(m21, v.y))),
    };
}

inline u8* getActorSubParam(u8* self) {
    u8* comp = readGuestPtr(self, 0x39cu);
    u8* table = readGuestPtr(comp, 0x78u);
    const u32 count = readGuestU32(table, 0x240u);
    u8* slot = readGuestPtr(table, 0x244u);
    if (count > 61u) {
        slot = offsetGuest(slot, 0xf4u);
    }
    return readGuestPtr(slot, 0x00u);
}

inline f32 readCoreDeltaTime() {
    u8* timeMgr = readGlobalPtr(kAddrWorldTimeMgr);
    const u32 coreId = botw::abi::call<u32>(kFnGetCoreId);
    const u32 slot = readGlobalU32(kAddrCoreDeltaSlotTable + (coreId << 2));
    u8* slotPtr = offsetGuest(timeMgr, 0xc0u);
    if (slot < 3u) {
        slotPtr = offsetGuest(slotPtr, slot << 2);
    }
    return readGuestF32(readGuestPtr(slotPtr, 0x00u), 0x00u);
}

} // namespace detail_actUnit020339f8
#endif

void updateLimbTargets0203234c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit020339f8;
    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 half = readGlobalF32(kAddrHalfF32);
    const f32 three = readGlobalF32(kAddrThreeF32);

    botw::GuestLocal<GuestVec3> forwardLocal{};
    u8* forwardBuf = reinterpret_cast<u8*>(forwardLocal.ptr());
    Vec3 forward = {readGuestF32(self, 0x200u), readGuestF32(self, 0x210u),
                    readGuestF32(self, 0x220u)};
    writeVec3(forwardBuf, 0x00u, forward);
    const f32 fwdLenSq =
        fmadds(forward.z, forward.z, fmadds(forward.x, forward.x, mulF32(forward.y, forward.y)));
    if (fwdLenSq > zero) {
        forward = mulVec3Scalar(forward, invSqrt(fwdLenSq, half, three));
        writeVec3(forwardBuf, 0x00u, forward);
    }

    botw::GuestLocal<GuestVec3> rightLocal{};
    u8* rightBuf = reinterpret_cast<u8*>(rightLocal.ptr());
    Vec3 right = {readGuestF32(self, 0x1f8u), readGuestF32(self, 0x208u),
                  readGuestF32(self, 0x218u)};
    writeVec3(rightBuf, 0x00u, right);
    const f32 rightLenSq =
        fmadds(right.z, right.z, fmadds(right.x, right.x, mulF32(right.y, right.y)));
    if (rightLenSq > zero) {
        right = mulVec3Scalar(right, invSqrt(rightLenSq, half, three));
        writeVec3(rightBuf, 0x00u, right);
    }

    botw::GuestLocal<GuestVec3> centerPosLocal{};
    botw::abi::call<void>(kFnCalcCenterPos, self, centerPosLocal.ptr());

    u8* paramOffset = offsetGuest(getActorSubParam(self), 0xacu);
    u8* paramForVec = getActorSubParam(self);
    botw::GuestLocal<GuestVec3> offsetVecLocal{};
    u8* offsetVecBuf = reinterpret_cast<u8*>(offsetVecLocal.ptr());
    writeGuestU32(offsetVecBuf, 0x00u, readGuestU32(paramForVec, 0xc4u));
    writeGuestU32(offsetVecBuf, 0x04u, readGuestU32(paramForVec, 0xc8u));
    writeGuestU32(offsetVecBuf, 0x08u, readGuestU32(paramForVec, 0xccu));

    botw::GuestLocal<GuestVec3> dir0Local{};
    botw::GuestLocal<GuestVec3> dir1Local{};
    u8* dir0Buf = reinterpret_cast<u8*>(dir0Local.ptr());
    u8* dir1Buf = reinterpret_cast<u8*>(dir1Local.ptr());
    botw::abi::call<void>(kFnCalcLimbDir, self, dir0Buf, paramOffset, forwardBuf, rightBuf, 0u);
    botw::abi::call<void>(kFnCalcLimbDir, self, dir1Buf, paramOffset, forwardBuf, rightBuf, 1u);

    const f32 freq = readGuestF32(getActorSubParam(self), 0x12cu);
    const f32 ampDeg = readGuestF32(getActorSubParam(self), 0x11cu);
    const f32 twoPi = readGlobalF32(kAddrTwoPiF32);
    const f32 phase = readGuestF32(self, 0xfa4u);
    const f32 sinVal = botw::abi::call<f32>(kFnSinF, mulF32(mulF32(twoPi, freq), phase));
    const f32 swayAngle = mulF32(sinVal, mulF32(ampDeg, readGlobalF32(kAddrDegToRadF32)));

    botw::GuestLocal<GuestVec3> rotVecLocal{};
    u8* rotVecBuf = reinterpret_cast<u8*>(rotVecLocal.ptr());
    const Vec3 rightCur = readVec3(rightBuf, 0x00u);
    writeVec3(rotVecBuf, 0x00u, mulVec3Scalar(rightCur, swayAngle));
    botw::GuestLocal<std::array<u8, 36u>> rotMtx0{};
    botw::abi::call<void>(kFnMakeRotMtx33, rotMtx0->data(), rotVecBuf);
    const Vec3 rotDir0 = mulMtx33Vec3(rotMtx0->data(), readVec3(dir0Buf, 0x00u));
    writeVec3(dir0Buf, 0x00u, rotDir0);

    const f32 negSway = negF32(swayAngle);
    writeVec3(rotVecBuf, 0x00u,
              {mulF32(rightCur.x, negSway), mulF32(rightCur.y, negSway),
               negF32(mulF32(rightCur.z, swayAngle))});
    botw::GuestLocal<std::array<u8, 36u>> rotMtx1{};
    botw::abi::call<void>(kFnMakeRotMtx33, rotMtx1->data(), rotVecBuf);
    const Vec3 rotDir1 = mulMtx33Vec3(rotMtx1->data(), readVec3(dir1Buf, 0x00u));
    writeVec3(dir1Buf, 0x00u, rotDir1);

    const f32 d0LenSq =
        fmadds(rotDir0.z, rotDir0.z, fmadds(rotDir0.x, rotDir0.x, mulF32(rotDir0.y, rotDir0.y)));
    if (d0LenSq > zero) {
        writeVec3(dir0Buf, 0x00u, mulVec3Scalar(rotDir0, invSqrt(d0LenSq, half, three)));
    }
    const f32 d1LenSq =
        fmadds(rotDir1.z, rotDir1.z, fmadds(rotDir1.x, rotDir1.x, mulF32(rotDir1.y, rotDir1.y)));
    if (d1LenSq > zero) {
        writeVec3(dir1Buf, 0x00u, mulVec3Scalar(rotDir1, invSqrt(d1LenSq, half, three)));
    }

    botw::abi::call<void>(kFnStepPhaseTimer, offsetGuest(self, 0xfa4u));

    const f32 sideOffset = readGuestF32(getActorSubParam(self), 0x9cu);
    const Vec3 sideDelta = mulVec3Scalar(readVec3(rightBuf, 0x00u), sideOffset);
    const Vec3 centerPos = readVec3(reinterpret_cast<const u8*>(centerPosLocal.ptr()), 0x00u);
    botw::GuestLocal<GuestVec3> origin0Local{};
    botw::GuestLocal<GuestVec3> origin1Local{};
    u8* origin0Buf = reinterpret_cast<u8*>(origin0Local.ptr());
    u8* origin1Buf = reinterpret_cast<u8*>(origin1Local.ptr());
    writeVec3(origin0Buf, 0x00u, addVec3(centerPos, sideDelta));
    writeVec3(origin1Buf, 0x00u, subVec3(centerPos, sideDelta));

    botw::abi::call<void>(kFnUpdateLimbDist, self, offsetGuest(self, 0xf60u), origin0Buf, dir0Buf,
                          readGuestF32(self, 0xf60u));
    botw::abi::call<void>(kFnUpdateLimbDist, self, offsetGuest(self, 0xf64u), origin1Buf, dir1Buf,
                          readGuestF32(self, 0xf64u));

    const u8 blendHeightFlag = readGuestU8(getActorSubParam(self), 0xfcu);
    botw::GuestLocal<GuestVec3> target0Local{};
    botw::GuestLocal<GuestVec3> target1Local{};
    u8* target0Buf = reinterpret_cast<u8*>(target0Local.ptr());
    u8* target1Buf = reinterpret_cast<u8*>(target1Local.ptr());
    botw::abi::call<void>(kFnCalcLimbTargetPos, self, target0Buf, dir0Buf, offsetVecBuf, origin0Buf,
                          offsetGuest(self, 0x1f8u), 0u, readGuestF32(self, 0xf60u));
    botw::abi::call<void>(kFnCalcLimbTargetPos, self, target1Buf, dir1Buf, offsetVecBuf, origin1Buf,
                          offsetGuest(self, 0x1f8u), 1u, readGuestF32(self, 0xf64u));

    if (blendHeightFlag != 0u) {
        const f32 y0 = readGuestF32(target0Buf, 0x04u);
        const f32 y1 = readGuestF32(target1Buf, 0x04u);
        const f32 avgPart =
            mulF32(mulF32(addF32(y0, y1), half), readGlobalF32(kAddrHeightAvgWeightF32));
        const f32 selfWeight = readGlobalF32(kAddrHeightSelfWeightF32);
        writeGuestF32(target0Buf, 0x04u, fmadds(y0, selfWeight, avgPart));
        writeGuestF32(target1Buf, 0x04u, fmadds(y1, selfWeight, avgPart));
    }

    const f32 one = readGlobalF32(kAddrOneF32);
    const f32 dampBase = subF32(one, readGuestF32(getActorSubParam(self), 0x10cu));

    const f32 dt0 = readCoreDeltaTime();
    const f32 alpha0 = subF32(one, botw::abi::call<f32>(kFnPowF, dampBase, dt0));
    const Vec3 cur0 = readVec3(self, 0xf74u);
    const Vec3 tgt0 = readVec3(target0Buf, 0x00u);
    writeVec3(self, 0xf74u, addVec3(cur0, mulVec3Scalar(subVec3(tgt0, cur0), alpha0)));

    const f32 dt1 = readCoreDeltaTime();
    const f32 alpha1 = subF32(one, botw::abi::call<f32>(kFnPowF, dampBase, dt1));
    const Vec3 cur1 = readVec3(self, 0xf80u);
    const Vec3 tgt1 = readVec3(target1Buf, 0x00u);
    const Vec3 diff1 = subVec3(tgt1, cur1);
    writeVec3(self, 0xf80u,
              {addF32(cur1.x, mulF32(diff1.x, alpha1)), addF32(cur1.y, mulF32(diff1.y, alpha1)),
               fmadds(diff1.z, alpha1, cur1.z)});
#else
    (void)self;
#endif
}
BOTW_EXPORT(0x0203234c, &updateLimbTargets0203234c);

} // namespace uking
