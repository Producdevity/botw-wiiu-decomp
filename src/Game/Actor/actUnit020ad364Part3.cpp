// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kZeroF32Addr = 0x10012ad8u;
constexpr u32 kOneF32Addr = 0x1001344cu;
constexpr u32 kDampF32Addr = 0x10013450u;
constexpr u32 kMaxSpeedKmhAddr = 0x1001346cu;
constexpr u32 kTwoF32Addr = 0x1001349cu;
constexpr u32 kContactEpsF32Addr = 0x100134b4u;
constexpr u32 kHalfF32Addr = 0x100134b8u;
constexpr u32 kThreeF32Addr = 0x100134c8u;
constexpr u32 kSoundScale48Addr = 0x100134ccu;
constexpr u32 kSoundScale49Addr = 0x100134d0u;
constexpr u32 kRpmMaxF32Addr = 0x1001354cu;
constexpr u32 kMpsToKmhF32Addr = 0x10013554u;
constexpr u32 kMinFallHeightAddr = 0x10013578u;
constexpr u32 kRadToDegF32Addr = 0x100135dcu;
constexpr u32 kPidKpF32Addr = 0x100136a8u;
constexpr u32 kDriftLeanDegAddr = 0x100136acu;
constexpr u32 kDegToRadF32Addr = 0x100137a0u;
constexpr u32 kMinTiltSinArgAddr = 0x10013810u;
constexpr u32 kMinUpDotAddr = 0x10013814u;
constexpr u32 kModeLeanScaleAddr = 0x10013818u;
constexpr u32 kAlignAlphaAddr = 0x1001381cu;
constexpr u32 kWheelieTargetDegAddr = 0x10013830u;
constexpr u32 kNegTwoF32Addr = 0x10013834u;
constexpr u32 kFallRangeF32Addr = 0x10013850u;
constexpr u32 kBoostBodySlopeAddr = 0x10013854u;
constexpr u32 kBoostWheelSlopeAddr = 0x10013858u;
constexpr u32 kFmtSLinkRecAddr = 0x1001385cu;

constexpr u32 kFixedSafeStr64Vtable = 0x10012e24u;
constexpr u32 kBufSafeStrVtable = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kBikeMgrAddr = 0x104637c0u;
constexpr u32 kCurveFnTableAddr = 0x1046c980u;
constexpr u32 kWorldMgrAddr = 0x1047c258u;
constexpr u32 kWheelRttiGuardAddr = 0x1048659cu;
constexpr u32 kBodyRttiTypeAddr = 0x10486cbcu;
constexpr u32 kBodyRttiGuardAddr = 0x10486cc0u;
constexpr u32 kWheelRttiTypeAddr = 0x10487208u;
constexpr u32 kShapeRttiTypeAddr = 0x1048720cu;
constexpr u32 kShapeRttiGuardAddr = 0x10487210u;
constexpr u32 kSteepNormalLimitAddr = 0x1049cd70u;
constexpr u32 kLeanSpeedCurveAddr = 0x1049cf44u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kUpAxisVec3Addr = 0x10549de8u;
constexpr u32 kDebugColorGreenAddr = 0x1054a51cu;
constexpr u32 kCoreDeltaSlotTableAddr = 0x1054aba0u;

constexpr u32 kFnGetCoreId = 0x020077c4u;
constexpr u32 kFnQuatFromAxisAngle = 0x0201766cu;
constexpr u32 kFnAtan2F = 0x02022574u;
constexpr u32 kFnSinF = 0x02034470u;
constexpr u32 kFnGetThrottle = 0x020956f0u;
constexpr u32 kFnGetEngineParamB = 0x02095828u;
constexpr u32 kFnGetEngineParamA = 0x02095f34u;
constexpr u32 kFnCalcWheelFacingDot = 0x0209a444u;
constexpr u32 kFnUpdateSLinkHandle = 0x0209abe8u;
constexpr u32 kFnIsBikeDrifting = 0x0209be14u;
constexpr u32 kFnCalcBikeSoundParam51 = 0x0209c268u;
constexpr u32 kFnSetBikeStateFlags = 0x0209c2a0u;
constexpr u32 kFnCheckContactWall = 0x020a0c10u;
constexpr u32 kFnDampBodyAngular = 0x020a4390u;
constexpr u32 kFnAlignBodyMatrix = 0x020a44d8u;
constexpr u32 kFnProbeWheelLanding = 0x020a7260u;
constexpr u32 kFnStepPitchTarget = 0x0247b314u;
constexpr u32 kFnDebugDrawText = 0x0247ba98u;
constexpr u32 kFnApplyTorque = 0x0247bb38u;
constexpr u32 kFnQuerySubSlotTag = 0x0247bbc4u;
constexpr u32 kFnBufStrFormat = 0x030b0e10u;
constexpr u32 kFnBufStrAssureTerm = 0x030b0fbcu;
constexpr u32 kFnStepSmoothScalar = 0x032f6114u;
constexpr u32 kFnGetBodyLayer = 0x03487148u;
constexpr u32 kFnGetBodyMatrix = 0x03488a84u;
constexpr u32 kFnGetBodyVelocity = 0x03488b40u;
constexpr u32 kFnGetBodyPosition = 0x034895d0u;
constexpr u32 kFnGetBodyQuat = 0x03489670u;
constexpr u32 kFnApplyBodyImpulse = 0x0348cd68u;
constexpr u32 kFnGetSphereRadius = 0x034aa798u;
constexpr u32 kFnContactIterBegin = 0x034cefacu;
constexpr u32 kFnContactIterEnd = 0x034cf0b4u;
constexpr u32 kFnContactIterGetPos = 0x034cf324u;
constexpr u32 kFnMapGroundMaterial = 0x03838290u;
constexpr u32 kFnSetSoundFloatParam = 0x0383eb84u;
constexpr u32 kFnSetSoundIntParam = 0x0383ec68u;
constexpr u32 kFnCrossVec3 = 0x03c6fc8cu;
constexpr u32 kFnLenVec3 = 0x03c6fcf0u;

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 strictMulF32(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline f32 strictAddF32(f32 a, f32 b) {
    volatile f32 sum = a + b;
    return sum;
}

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 fmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 fnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 negateF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f32 fsel(f32 cmp, f32 pos, f32 neg) { return cmp >= 0.0f ? pos : neg; }

inline f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return fnmsubs(estSq, value, three) * halfEst;
}

inline f32 dotVec3Ps(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    const f32 xy = strictAddF32(strictMulF32(ax, bx), strictMulF32(ay, by));
    return fmadds(az, bz, xy);
}

inline void normalizeVec3(u8* vec, f32 zero, f32 half, f32 three) {
    const f32 vx = readF32(vec + 0x00u);
    const f32 vy = readF32(vec + 0x04u);
    const f32 vz = readF32(vec + 0x08u);
    const f32 lenSq = fmadds(vz, vz, fmadds(vx, vx, strictMulF32(vy, vy)));
    if (lenSq > zero) {
        const f32 inv = invSqrt(lenSq, half, three);
        writeF32(vec + 0x08u, strictMulF32(vz, inv));
        writeF32(vec + 0x00u, strictMulF32(vx, inv));
        writeF32(vec + 0x04u, strictMulF32(vy, inv));
    }
}

inline void rotateVecByQuat(f32 qx, f32 qy, f32 qz, f32 qw, f32 vx, f32 vy, f32 vz, f32& outX,
                            f32& outY, f32& outZ) {
    const f32 qxVz = strictMulF32(qx, vz);
    const f32 qzVy = strictMulF32(qz, vy);
    const f32 tx0 = fmsubs(qy, vz, qzVy);
    const f32 qyVx = strictMulF32(qy, vx);
    const f32 qxVx = strictMulF32(qx, vx);
    const f32 ty0 = fmsubs(qz, vx, qxVz);
    const f32 tz0 = fmsubs(qx, vy, qyVx);
    const f32 tx = fmadds(qw, vx, tx0);
    const f32 ty = fmadds(qw, vy, ty0);
    const f32 tz = fmadds(qw, vz, tz0);
    const f32 tyQw = strictMulF32(ty, qw);
    const f32 tyQz = strictMulF32(ty, qz);
    const f32 y0 = fmadds(tx, qz, tyQw);
    const f32 x0 = fmsubs(tx, qw, tyQz);
    const f32 w0 = fnmsubs(qy, vy, negateF32(qxVx));
    const f32 y1 = fnmsubs(tz, qx, y0);
    const f32 x1 = fmadds(tz, qy, x0);
    const f32 txQy = strictMulF32(tx, qy);
    const f32 tw = fnmsubs(qz, vz, w0);
    const f32 z0 = fmsubs(ty, qx, txQy);
    const f32 z1 = fmadds(tz, qw, z0);
    outX = fnmsubs(tw, qx, x1);
    outY = fnmsubs(tw, qy, y1);
    outZ = fnmsubs(tw, qz, z1);
}

inline f32 rotateVecByQuatInvY(f32 qx, f32 qy, f32 qz, f32 qw, f32 vx, f32 vy, f32 vz) {
    const f32 qyVz = strictMulF32(qy, vz);
    const f32 qzVx = strictMulF32(qz, vx);
    const f32 tx0 = fmsubs(qz, vy, qyVz);
    const f32 ty0 = fmsubs(qx, vz, qzVx);
    const f32 qyVy = strictMulF32(qy, vy);
    const f32 qxVy = strictMulF32(qx, vy);
    const f32 ty = fmadds(qw, vy, ty0);
    const f32 tx = fmadds(qw, vx, tx0);
    const f32 txQz = strictMulF32(tx, qz);
    const f32 tz0 = fmsubs(qy, vx, qxVy);
    const f32 w0 = fmadds(qx, vx, qyVy);
    const f32 tz = fmadds(qw, vz, tz0);
    const f32 y0 = fmsubs(ty, qw, txQz);
    const f32 y1 = fmadds(tz, qx, y0);
    const f32 tw = fmadds(qz, vz, w0);
    return fmadds(tw, qy, y1);
}

inline void copyGuestVec3Bits(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

inline f32 getWorldDeltaSec() {
    const u8* const worldMgr = readGuestPtr(kWorldMgrAddr);
    const u32 coreId = callU32(kFnGetCoreId);
    const u32 slot = readGuestU32(kCoreDeltaSlotTableAddr + coreId * 4u);
    const u32 slotOff = 0xd8u + (slot < 3u ? slot * 4u : 0u);
    return readF32(readPtr(worldMgr + slotOff));
}

inline void initFixedSafeString64(u8* str) {
    writePtr(str + 0x00u, str + 0x0cu);
    writeU32(str + 0x04u, kBufSafeStrVtable);
    writeU32(str + 0x08u, 64u);
    callVoid(kFnBufStrAssureTerm, str);
    writeU8(readPtr(str + 0x00u), readGuestU8(kEmptyCharAddr));
    writeU32(str + 0x04u, kFixedSafeStr64Vtable);
}

inline void applyLandingImpulses(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> imp;
    const f32 bodyScale = readF32(self + 0xae0u);
    writeF32(imp.ptr()->data() + 0x00u, strictMulF32(readF32(self + 0xae8u), bodyScale));
    writeF32(imp.ptr()->data() + 0x04u, strictMulF32(readF32(self + 0xaecu), bodyScale));
    writeF32(imp.ptr()->data() + 0x08u, strictMulF32(readF32(self + 0xaf0u), bodyScale));
    callVoid(kFnApplyBodyImpulse, readPtr(self + 0x7f4u), imp.ptr()->data());

    const f32 wheelScaleA = readF32(self + 0xae4u);
    writeF32(imp.ptr()->data() + 0x00u, strictMulF32(readF32(self + 0xaf4u), wheelScaleA));
    writeF32(imp.ptr()->data() + 0x04u, strictMulF32(readF32(self + 0xaf8u), wheelScaleA));
    writeF32(imp.ptr()->data() + 0x08u, strictMulF32(readF32(self + 0xafcu), wheelScaleA));
    callVoid(kFnApplyBodyImpulse, readPtr(readPtr(self + 0x9dcu)), imp.ptr()->data());

    const f32 wheelScaleB = readF32(self + 0xae4u);
    writeF32(imp.ptr()->data() + 0x00u, strictMulF32(readF32(self + 0xb00u), wheelScaleB));
    writeF32(imp.ptr()->data() + 0x04u, strictMulF32(readF32(self + 0xb04u), wheelScaleB));
    writeF32(imp.ptr()->data() + 0x08u, strictMulF32(readF32(self + 0xb08u), wheelScaleB));
    callVoid(kFnApplyBodyImpulse, readPtr(readPtr(self + 0x9e0u)), imp.ptr()->data());
}

} // namespace

namespace uking {

void updateChassisContacts_020a0cd4(u8* self) {
    u8* const body = readPtr(self + 0x7f4u);
    u8* const contactMgr = readPtr(body + 0x64u);

    writeU32(self + 0xb78u, readU32(self + 0xb78u) & ~0x11u);
    writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x02000400u);
    copyGuestVec3Bits(self + 0xa94u, kZeroVec3Addr);

    const f32 half = readGuestF32(kHalfF32Addr);
    const f32 zero = readGuestF32(kZeroF32Addr);

    if (contactMgr != nullptr && readU32(contactMgr + 0x08u) != 0u) {
        botw::GuestLocal<std::array<u8, 20>> checkIter;
        callVoid(kFnContactIterBegin, checkIter.ptr()->data(), contactMgr + 0x34u,
                 readU32(contactMgr + 0x08u));
        if (readU32(checkIter.ptr()->data() + 0x00u) != readU32(checkIter.ptr()->data() + 0x08u)) {
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 0x02000000u);

            botw::GuestLocal<std::array<u8, 48>> bodyMtx;
            callVoid(kFnGetBodyMatrix, bodyMtx.ptr()->data(), readPtr(self + 0x7f4u));

            botw::GuestLocal<std::array<u8, 12>> upVec;
            writeU32(upVec.ptr()->data() + 0x00u, readU32(bodyMtx.ptr()->data() + 0x04u));
            writeU32(upVec.ptr()->data() + 0x04u, readU32(bodyMtx.ptr()->data() + 0x14u));
            writeU32(upVec.ptr()->data() + 0x08u, readU32(bodyMtx.ptr()->data() + 0x24u));

            const f32 upDot = dotVec3Ps(
                readF32(upVec.ptr()->data() + 0x00u), readF32(upVec.ptr()->data() + 0x04u),
                readF32(upVec.ptr()->data() + 0x08u), readGuestF32(kUpAxisVec3Addr + 0x00u),
                readGuestF32(kUpAxisVec3Addr + 0x04u), readGuestF32(kUpAxisVec3Addr + 0x08u));

            botw::GuestLocal<std::array<u8, 12>> crossVec;
            callVoid(kFnCrossVec3, upVec.ptr()->data(), guestPtr(kUpAxisVec3Addr),
                     crossVec.ptr()->data());
            const f32 crossLen = callF32(kFnLenVec3, crossVec.ptr()->data());
            const f32 angleDeg =
                strictMulF32(callF32(kFnAtan2F, crossLen, upDot), readGuestF32(kRadToDegF32Addr));

            const u8* const paramOwner = readPtr(readPtr(self + 0x39cu) + 0x78u);
            const u32 paramCount = readU32(paramOwner + 0x240u);
            const u8* paramSlot = readPtr(paramOwner + 0x244u);
            if (paramCount > 78u) {
                paramSlot += 312u;
            }
            if (angleDeg > readF32(readPtr(paramSlot) + 0x1ccu)) {
                callVoid(kFnSetBikeStateFlags, self, 1u);
            }

            f32 targetY = zero;
            bool hasHeight = false;
            if (readGuestU32(kBodyRttiGuardAddr) == 0u) {
                writeGuestU32(kBodyRttiGuardAddr, 1u);
                writeGuestU32(kBodyRttiTypeAddr, 0x10012fbcu);
            }
            u8* const physObj = readPtr(self + 0xf4u);
            if (physObj != nullptr) {
                const u8* const vtbl = readPtr(physObj + 0x0cu);
                if (callU32(readU32(vtbl + 0x14u), physObj, guestPtr(kBodyRttiTypeAddr)) != 0u) {
                    u8* const sub = readPtr(physObj + 0x8cu);
                    u8* const shape = (sub != nullptr) ? readPtr(readPtr(sub + 0x08u)) : nullptr;
                    if (readGuestU32(kShapeRttiGuardAddr) == 0u) {
                        writeGuestU32(kShapeRttiGuardAddr, 1u);
                        writeGuestU32(kShapeRttiTypeAddr, 0x10012facu);
                    }
                    if (shape != nullptr) {
                        const u8* const shapeVtbl = readPtr(shape + 0x00u);
                        if (callU32(readU32(shapeVtbl + 0x0cu), shape,
                                    guestPtr(kShapeRttiTypeAddr)) != 0u) {
                            targetY = fnmsubs(half, readF32(shape + 0x08u), readF32(shape + 0x18u));
                            hasHeight = true;
                        }
                    }
                }
            }

            bool anyTagged = false;
            bool anySteepNormal = false;
            botw::GuestLocal<std::array<u8, 20>> iterCur;
            botw::GuestLocal<std::array<u8, 20>> iterEnd;
            callVoid(kFnContactIterBegin, iterCur.ptr()->data(), contactMgr + 0x34u,
                     readU32(contactMgr + 0x08u));
            callVoid(kFnContactIterEnd, iterEnd.ptr()->data(), contactMgr + 0x34u,
                     readU32(contactMgr + 0x08u), 1u);

            const f32 heightEps = readGuestF32(kContactEpsF32Addr);
            while (readU32(iterCur.ptr()->data() + 0x00u) !=
                   readU32(iterEnd.ptr()->data() + 0x00u)) {
                u8* const entry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                const u32 layer = callU32(kFnGetBodyLayer, readPtr(entry + 0x04u));
                if (layer == 3u) {
                    u8* const curEntry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                    if ((readU32(curEntry + 0x30u) & 0x3fu) == 33u) {
                        writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 0x400u);
                        u8* const normEntry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                        writeF32(self + 0xa94u, static_cast<f32>(readF32(self + 0xa94u) -
                                                                 readF32(normEntry + 0x14u)));
                        writeF32(self + 0xa98u, static_cast<f32>(readF32(self + 0xa98u) -
                                                                 readF32(normEntry + 0x18u)));
                        writeF32(self + 0xa9cu, static_cast<f32>(readF32(self + 0xa9cu) -
                                                                 readF32(normEntry + 0x1cu)));
                    }
                }

                if (!anyTagged) {
                    u8* const tagEntry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                    if (callU32(kFnQuerySubSlotTag, readPtr(tagEntry + 0x04u)) != 0u) {
                        anyTagged = true;
                    }
                }

                const u32 isWall = callU32(kFnCheckContactWall, self, iterCur.ptr()->data());
                if (isWall != 0u && !anySteepNormal) {
                    botw::GuestLocal<std::array<u8, 12>> negUp;
                    writeF32(negUp.ptr()->data() + 0x00u,
                             negateF32(readGuestF32(kUpAxisVec3Addr + 0x00u)));
                    writeF32(negUp.ptr()->data() + 0x04u,
                             negateF32(readGuestF32(kUpAxisVec3Addr + 0x04u)));
                    writeF32(negUp.ptr()->data() + 0x08u,
                             negateF32(readGuestF32(kUpAxisVec3Addr + 0x08u)));
                    u8* const nEntry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                    const f32 nDot = dotVec3Ps(
                        readF32(nEntry + 0x14u), readF32(nEntry + 0x18u), readF32(nEntry + 0x1cu),
                        readF32(negUp.ptr()->data() + 0x00u), readF32(negUp.ptr()->data() + 0x04u),
                        readF32(negUp.ptr()->data() + 0x08u));
                    botw::GuestLocal<std::array<u8, 12>> nCross;
                    callVoid(kFnCrossVec3, nEntry + 0x14u, negUp.ptr()->data(),
                             nCross.ptr()->data());
                    const f32 nCrossLen = callF32(kFnLenVec3, nCross.ptr()->data());
                    if (callF32(kFnAtan2F, nCrossLen, nDot) < readGuestF32(kSteepNormalLimitAddr)) {
                        anySteepNormal = true;
                    }
                }

                if (hasHeight) {
                    u8* const hEntry = readPtr(readPtr(iterCur.ptr()->data() + 0x00u));
                    const u32 hLayer = callU32(kFnGetBodyLayer, readPtr(hEntry + 0x04u));
                    if (hLayer != 6u && isWall == 0u) {
                        botw::GuestLocal<std::array<u8, 12>> contactPos;
                        botw::GuestLocal<std::array<u8, 12>> bodyPos;
                        botw::GuestLocal<std::array<u8, 16>> bodyQuat;
                        callVoid(kFnContactIterGetPos, contactPos.ptr()->data(),
                                 iterCur.ptr()->data(), 0u);
                        callVoid(kFnGetBodyPosition, bodyPos.ptr()->data(), readPtr(self + 0x7f4u));
                        const f32 relX =
                            static_cast<f32>(readF32(contactPos.ptr()->data() + 0x00u) -
                                             readF32(bodyPos.ptr()->data() + 0x00u));
                        const f32 relY =
                            static_cast<f32>(readF32(contactPos.ptr()->data() + 0x04u) -
                                             readF32(bodyPos.ptr()->data() + 0x04u));
                        const f32 relZ =
                            static_cast<f32>(readF32(contactPos.ptr()->data() + 0x08u) -
                                             readF32(bodyPos.ptr()->data() + 0x08u));
                        callVoid(kFnGetBodyQuat, bodyQuat.ptr()->data(), readPtr(self + 0x7f4u));
                        const f32 localY = rotateVecByQuatInvY(
                            readF32(bodyQuat.ptr()->data() + 0x00u),
                            readF32(bodyQuat.ptr()->data() + 0x04u),
                            readF32(bodyQuat.ptr()->data() + 0x08u),
                            readF32(bodyQuat.ptr()->data() + 0x0cu), relX, relY, relZ);
                        if (std::fabs(static_cast<f32>(localY - targetY)) < heightEps) {
                            writeU32(self + 0xb78u, readU32(self + 0xb78u) | 1u);
                        }
                    }
                }

                u8* cur = readPtr(iterCur.ptr()->data() + 0x00u);
                u8* const cap = readPtr(iterCur.ptr()->data() + 0x08u);
                do {
                    cur += 4u;
                    writePtr(iterCur.ptr()->data() + 0x00u, cur);
                    if (cur == cap) {
                        break;
                    }
                } while ((readU8(readPtr(cur) + 0x44u) & 1u) != 0u);
            }

            if (anyTagged) {
                writeU32(self + 0xb78u, readU32(self + 0xb78u) | 0x8u);
            }
            if (anySteepNormal) {
                writeU32(self + 0xb78u, readU32(self + 0xb78u) | 0x10u);
            }
        }
    }

    if ((readU32(self + 0xb7cu) & 0x400u) != 0u) {
        normalizeVec3(self + 0xa94u, zero, half, readGuestF32(kThreeF32Addr));
    }
}

void applyBikeLeanOrientation_020a46a8(u8* self) {
    if ((readU32(self + 0xb7cu) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> upVec;
    writeU32(upVec.ptr()->data() + 0x00u, readU32(self + 0x1fcu));
    writeU32(upVec.ptr()->data() + 0x04u, readU32(self + 0x20cu));
    writeU32(upVec.ptr()->data() + 0x08u, readU32(self + 0x21cu));

    botw::GuestLocal<std::array<u8, 12>> fwdVec;
    writeU32(fwdVec.ptr()->data() + 0x00u, readU32(self + 0x200u));
    writeU32(fwdVec.ptr()->data() + 0x04u, readU32(self + 0x210u));
    writeU32(fwdVec.ptr()->data() + 0x08u, readU32(self + 0x220u));

    const f32 minUpY = callF32(kFnSinF, readGuestF32(kMinTiltSinArgAddr));
    if (readF32(upVec.ptr()->data() + 0x04u) < minUpY) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> bodyVel;
    callVoid(kFnGetBodyVelocity, bodyVel.ptr()->data(), readPtr(self + 0x7f4u));

    const f32 one = readGuestF32(kOneF32Addr);
    const f32 zero = readGuestF32(kZeroF32Addr);
    botw::GuestLocal<std::array<u8, 12>> worldUp;
    writeF32(worldUp.ptr()->data() + 0x00u, zero);
    writeF32(worldUp.ptr()->data() + 0x04u, one);
    writeF32(worldUp.ptr()->data() + 0x08u, zero);

    const f32 upDot =
        dotVec3Ps(readF32(upVec.ptr()->data() + 0x00u), readF32(upVec.ptr()->data() + 0x04u),
                  readF32(upVec.ptr()->data() + 0x08u), zero, one, zero);
    if (upDot < readGuestF32(kMinUpDotAddr)) {
        return;
    }

    const f32 half = readGuestF32(kHalfF32Addr);
    const f32 three = readGuestF32(kThreeF32Addr);
    botw::GuestLocal<std::array<u8, 12>> rightVec;
    callVoid(kFnCrossVec3, worldUp.ptr()->data(), fwdVec.ptr()->data(), rightVec.ptr()->data());
    normalizeVec3(rightVec.ptr()->data(), zero, half, three);

    botw::GuestLocal<std::array<u8, 12>> upBasis;
    callVoid(kFnCrossVec3, fwdVec.ptr()->data(), rightVec.ptr()->data(), upBasis.ptr()->data());
    normalizeVec3(upBasis.ptr()->data(), zero, half, three);

    f32 leanDeg = zero;
    if ((readU32(readPtr(self + 0x1018u)) & 0xffu) != 0u) {
        leanDeg = readF32(self + 0x7e0u);
    }

    const f32 speedKmh = strictMulF32(readF32(self + 0xa54u), readGuestF32(kMpsToKmhF32Addr));
    const f32 normSpeed = static_cast<f32>(speedKmh / readGuestF32(kMaxSpeedKmhAddr));
    const u8 curveKind = readGuestU8(kLeanSpeedCurveAddr + 0x08u);
    const u32 curveFn = readGuestU32(kCurveFnTableAddr + static_cast<u32>(curveKind) * 4u);
    const u32 curveData = readGuestU32(kLeanSpeedCurveAddr + 0x04u);
    const f32 curveScale =
        callF32(curveFn, guestPtr(kLeanSpeedCurveAddr + 0x08u), curveData, normSpeed);
    leanDeg = strictMulF32(leanDeg, curveScale);

    const s32 bikeMode = readS32(self + 0xb0cu);
    if (bikeMode == 6 || bikeMode == 5) {
        leanDeg = strictMulF32(leanDeg, readGuestF32(kModeLeanScaleAddr));
    }

    if ((readU32(self + 0xb7cu) & 0x00002000u) != 0u && callU32(kFnIsBikeDrifting, self) != 0u) {
        leanDeg = strictMulF32(readF32(self + 0x7e0u), readGuestF32(kDriftLeanDegAddr));
    }

    writeF32(self + 0xa74u, leanDeg);
    const f32 leanRad = strictMulF32(leanDeg, readGuestF32(kDegToRadF32Addr));
    botw::GuestLocal<std::array<u8, 16>> quat;
    callVoid(kFnQuatFromAxisAngle, quat.ptr()->data(), fwdVec.ptr()->data(), leanRad);

    const f32 qx = readF32(quat.ptr()->data() + 0x00u);
    const f32 qy = readF32(quat.ptr()->data() + 0x04u);
    const f32 qz = readF32(quat.ptr()->data() + 0x08u);
    const f32 qw = readF32(quat.ptr()->data() + 0x0cu);

    f32 rx = 0.0f;
    f32 ry = 0.0f;
    f32 rz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(rightVec.ptr()->data() + 0x00u),
                    readF32(rightVec.ptr()->data() + 0x04u),
                    readF32(rightVec.ptr()->data() + 0x08u), rx, ry, rz);

    f32 ux = 0.0f;
    f32 uy = 0.0f;
    f32 uz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(upBasis.ptr()->data() + 0x00u),
                    readF32(upBasis.ptr()->data() + 0x04u), readF32(upBasis.ptr()->data() + 0x08u),
                    ux, uy, uz);

    f32 fx = 0.0f;
    f32 fy = 0.0f;
    f32 fz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(fwdVec.ptr()->data() + 0x00u),
                    readF32(fwdVec.ptr()->data() + 0x04u), readF32(fwdVec.ptr()->data() + 0x08u),
                    fx, fy, fz);

    botw::GuestLocal<std::array<u8, 12>> bodyPos;
    callVoid(kFnGetBodyPosition, bodyPos.ptr()->data(), readPtr(self + 0x7f4u));

    botw::GuestLocal<std::array<u8, 48>> targetMtx;
    writeF32(targetMtx.ptr()->data() + 0x00u, rx);
    writeF32(targetMtx.ptr()->data() + 0x04u, ux);
    writeF32(targetMtx.ptr()->data() + 0x08u, fx);
    writeU32(targetMtx.ptr()->data() + 0x0cu, readU32(bodyPos.ptr()->data() + 0x00u));
    writeF32(targetMtx.ptr()->data() + 0x10u, ry);
    writeF32(targetMtx.ptr()->data() + 0x14u, uy);
    writeF32(targetMtx.ptr()->data() + 0x18u, fy);
    writeU32(targetMtx.ptr()->data() + 0x1cu, readU32(bodyPos.ptr()->data() + 0x04u));
    writeF32(targetMtx.ptr()->data() + 0x20u, rz);
    writeF32(targetMtx.ptr()->data() + 0x24u, uz);
    writeF32(targetMtx.ptr()->data() + 0x28u, fz);
    writeU32(targetMtx.ptr()->data() + 0x2cu, readU32(bodyPos.ptr()->data() + 0x08u));

    const f32 damp = readGuestF32(kDampF32Addr);
    callVoid(kFnDampBodyAngular, self, readPtr(self + 0x7f4u), damp);
    callVoid(kFnDampBodyAngular, self, readPtr(readPtr(self + 0x9dcu)), damp);
    callVoid(kFnDampBodyAngular, self, readPtr(readPtr(self + 0x9e0u)), damp);

    const f32 align = readGuestF32(kAlignAlphaAddr);
    callVoid(kFnAlignBodyMatrix, self, readPtr(self + 0x7f4u), targetMtx.ptr()->data(), align);
    callVoid(kFnAlignBodyMatrix, self, readPtr(readPtr(self + 0x9dcu)), targetMtx.ptr()->data(),
             align);
    callVoid(kFnAlignBodyMatrix, self, readPtr(readPtr(self + 0x9e0u)), targetMtx.ptr()->data(),
             align);
}

void updateWheeliePitchPid_020a54d4(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> rightVec;
    writeU32(rightVec.ptr()->data() + 0x00u, readU32(self + 0x1f8u));
    writeU32(rightVec.ptr()->data() + 0x04u, readU32(self + 0x208u));
    writeU32(rightVec.ptr()->data() + 0x08u, readU32(self + 0x218u));

    const f32 zero = readGuestF32(kZeroF32Addr);
    const f32 one = readGuestF32(kOneF32Addr);
    botw::GuestLocal<std::array<u8, 12>> curUp;
    writeU32(curUp.ptr()->data() + 0x00u, readU32(self + 0x1fcu));
    writeU32(curUp.ptr()->data() + 0x04u, readU32(self + 0x20cu));
    writeU32(curUp.ptr()->data() + 0x08u, readU32(self + 0x21cu));

    botw::GuestLocal<std::array<u8, 12>> worldUp;
    writeF32(worldUp.ptr()->data() + 0x00u, zero);
    writeF32(worldUp.ptr()->data() + 0x04u, one);
    writeF32(worldUp.ptr()->data() + 0x08u, zero);

    botw::GuestLocal<std::array<u8, 12>> fwdVec;
    callVoid(kFnCrossVec3, rightVec.ptr()->data(), worldUp.ptr()->data(), fwdVec.ptr()->data());

    botw::GuestLocal<std::array<u8, 12>> baseUp;
    callVoid(kFnCrossVec3, fwdVec.ptr()->data(), rightVec.ptr()->data(), baseUp.ptr()->data());

    callVoid(kFnStepPitchTarget, self + 0x9f4u, readGuestF32(kWheelieTargetDegAddr));

    const f32 pitchRad = strictMulF32(readF32(self + 0x9fcu), readGuestF32(kDegToRadF32Addr));
    botw::GuestLocal<std::array<u8, 16>> quat;
    callVoid(kFnQuatFromAxisAngle, quat.ptr()->data(), rightVec.ptr()->data(), pitchRad);

    const f32 qx = readF32(quat.ptr()->data() + 0x00u);
    const f32 qy = readF32(quat.ptr()->data() + 0x04u);
    const f32 qz = readF32(quat.ptr()->data() + 0x08u);
    const f32 qw = readF32(quat.ptr()->data() + 0x0cu);

    f32 rx = 0.0f;
    f32 ry = 0.0f;
    f32 rz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(rightVec.ptr()->data() + 0x00u),
                    readF32(rightVec.ptr()->data() + 0x04u),
                    readF32(rightVec.ptr()->data() + 0x08u), rx, ry, rz);

    f32 ux = 0.0f;
    f32 uy = 0.0f;
    f32 uz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(baseUp.ptr()->data() + 0x00u),
                    readF32(baseUp.ptr()->data() + 0x04u), readF32(baseUp.ptr()->data() + 0x08u),
                    ux, uy, uz);
    writeF32(baseUp.ptr()->data() + 0x00u, ux);
    writeF32(baseUp.ptr()->data() + 0x04u, uy);
    writeF32(baseUp.ptr()->data() + 0x08u, uz);

    f32 fx = 0.0f;
    f32 fy = 0.0f;
    f32 fz = 0.0f;
    rotateVecByQuat(qx, qy, qz, qw, readF32(fwdVec.ptr()->data() + 0x00u),
                    readF32(fwdVec.ptr()->data() + 0x04u), readF32(fwdVec.ptr()->data() + 0x08u),
                    fx, fy, fz);

    const f32 dt = getWorldDeltaSec();
    const f32 curUpX = readF32(curUp.ptr()->data() + 0x00u);
    const f32 curUpY = readF32(curUp.ptr()->data() + 0x04u);
    const f32 curUpZ = readF32(curUp.ptr()->data() + 0x08u);
    const f32 upDot = dotVec3Ps(curUpX, curUpY, curUpZ, ux, uy, uz);

    botw::GuestLocal<std::array<u8, 12>> crossOut;
    callVoid(kFnCrossVec3, curUp.ptr()->data(), baseUp.ptr()->data(), crossOut.ptr()->data());
    const f32 crossLen = callF32(kFnLenVec3, crossOut.ptr()->data());
    f32 err = callF32(kFnAtan2F, crossLen, upDot);

    const f32 signDot = dotVec3Ps(curUpX, curUpY, curUpZ, fx, fy, fz);
    if (signDot > zero) {
        err = negateF32(err);
    }

    const f32 prevErr = readF32(self + 0x9ecu);
    const f32 prevInt = readF32(self + 0x9f0u);
    const f32 half = readGuestF32(kHalfF32Addr);
    const f32 minInt = readGuestF32(kNegTwoF32Addr);
    f32 integral = fmadds(strictMulF32(dt, static_cast<f32>(err + prevErr)), half, prevInt);
    const f32 deriv = static_cast<f32>(static_cast<f32>(err - prevErr) / dt);
    if (integral < minInt) {
        integral = minInt;
    } else {
        const f32 maxInt = readGuestF32(kTwoF32Addr);
        if (integral > maxInt) {
            integral = maxInt;
        }
    }

    writeF32(self + 0x9ecu, err);
    writeF32(self + 0x9f0u, integral);

    const f32 kiTerm = strictMulF32(half, integral);
    const f32 kpKi = fmadds(readGuestF32(kPidKpF32Addr), err, kiTerm);
    const f32 torqueMag = static_cast<f32>(kpKi + deriv);

    botw::GuestLocal<std::array<u8, 12>> torqueVec;
    writeF32(torqueVec.ptr()->data() + 0x00u, strictMulF32(rx, torqueMag));
    writeF32(torqueVec.ptr()->data() + 0x04u, strictMulF32(ry, torqueMag));
    writeF32(torqueVec.ptr()->data() + 0x08u, strictMulF32(rz, torqueMag));
    callVoid(kFnApplyTorque, readPtr(self + 0x7f4u), torqueVec.ptr()->data());

    botw::GuestLocal<std::array<u8, 76>> debugStr;
    initFixedSafeString64(debugStr.ptr()->data());

    botw::GuestLocal<std::array<u8, 12>> bodyPos;
    callVoid(kFnGetBodyPosition, bodyPos.ptr()->data(), readPtr(self + 0x7f4u));
    botw::GuestLocal<std::array<u8, 12>> labelPos;
    writeF32(labelPos.ptr()->data() + 0x00u,
             static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x00u) +
                              readGuestF32(kUpAxisVec3Addr + 0x00u)));
    writeF32(labelPos.ptr()->data() + 0x04u,
             static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x04u) +
                              readGuestF32(kUpAxisVec3Addr + 0x04u)));
    writeF32(labelPos.ptr()->data() + 0x08u,
             static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x08u) +
                              readGuestF32(kUpAxisVec3Addr + 0x08u)));
    callVoid(kFnDebugDrawText, labelPos.ptr()->data(), debugStr.ptr()->data(),
             guestPtr(kDebugColorGreenAddr));
}

void updateLandingImpactBoost_020a7668(u8* self) {
    const f32 dt = getWorldDeltaSec();

    u8* wheelBodyA = readPtr(readPtr(self + 0x9dcu));
    if (readGuestU32(kWheelRttiGuardAddr) == 0u) {
        writeGuestU32(kWheelRttiTypeAddr, 0x10012fbcu);
        writeGuestU32(kWheelRttiGuardAddr, 1u);
    }
    if (wheelBodyA != nullptr) {
        const u8* const vtblA = readPtr(wheelBodyA + 0x0cu);
        if (callU32(readU32(vtblA + 0x14u), wheelBodyA, guestPtr(kWheelRttiTypeAddr)) == 0u) {
            wheelBodyA = nullptr;
        }
    }

    u8* wheelBodyB = readPtr(readPtr(self + 0x9e0u));
    if (readGuestU32(kWheelRttiGuardAddr) == 0u) {
        writeGuestU32(kWheelRttiTypeAddr, 0x10012fbcu);
        writeGuestU32(kWheelRttiGuardAddr, 1u);
    }
    if (wheelBodyB != nullptr) {
        const u8* const vtblB = readPtr(wheelBodyB + 0x0cu);
        if (callU32(readU32(vtblB + 0x14u), wheelBodyB, guestPtr(kWheelRttiTypeAddr)) == 0u) {
            wheelBodyB = nullptr;
        }
    }

    if (wheelBodyA == nullptr || wheelBodyB == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> bodyPos;
    callVoid(kFnGetBodyPosition, bodyPos.ptr()->data(), readPtr(self + 0x7f4u));
    const f32 fallHeight =
        static_cast<f32>(readF32(self + 0xa6cu) - readF32(bodyPos.ptr()->data() + 0x04u));
    const f32 minFall = readGuestF32(kMinFallHeightAddr);
    if (fallHeight > minFall) {
        writeU8(self + 0xaddu, 1u);
        writeU8(self + 0xadcu, 1u);
    }

    if (readU8(readPtr(self + 0x9dcu) + 0x129u) != 0u) {
        writeU8(self + 0xadcu, 0u);
    }
    if (readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u) {
        writeU8(self + 0xaddu, 0u);
    }

    if (readU8(self + 0xadcu) != 0u && readU8(self + 0xaddu) != 0u) {
        f32 t = static_cast<f32>(static_cast<f32>(fallHeight - minFall) /
                                 readGuestF32(kFallRangeF32Addr));
        const f32 zero = readGuestF32(kZeroF32Addr);
        const f32 one = readGuestF32(kOneF32Addr);
        if (t < zero) {
            t = zero;
        } else if (t > one) {
            t = one;
        }
        writeF32(self + 0xae0u, fmadds(readGuestF32(kBoostBodySlopeAddr), t, one));
        writeF32(self + 0xae4u, fmadds(readGuestF32(kBoostWheelSlopeAddr), t, one));
    }

    botw::GuestLocal<std::array<u8, 12>> velTmp;
    botw::GuestLocal<std::array<u8, 12>> dispA;
    callVoid(kFnGetBodyVelocity, velTmp.ptr()->data(), readPtr(readPtr(self + 0x9dcu)));
    writeF32(dispA.ptr()->data() + 0x00u, strictMulF32(readF32(velTmp.ptr()->data() + 0x00u), dt));
    writeF32(dispA.ptr()->data() + 0x04u, strictMulF32(readF32(velTmp.ptr()->data() + 0x04u), dt));
    writeF32(dispA.ptr()->data() + 0x08u, strictMulF32(readF32(velTmp.ptr()->data() + 0x08u), dt));

    u32 hitA = 0u;
    if (readU8(self + 0xadcu) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> outA1;
        botw::GuestLocal<std::array<u8, 12>> outA2;
        botw::GuestLocal<std::array<u8, 12>> outA3;
        botw::GuestLocal<std::array<u8, 12>> posA;
        copyGuestVec3Bits(outA1.ptr()->data(), kZeroVec3Addr);
        copyGuestVec3Bits(outA2.ptr()->data(), kZeroVec3Addr);
        copyGuestVec3Bits(outA3.ptr()->data(), kZeroVec3Addr);
        callVoid(kFnGetBodyPosition, posA.ptr()->data(), readPtr(readPtr(self + 0x9dcu)));
        const f32 radA = callF32(kFnGetSphereRadius, wheelBodyA);
        hitA = callU32(kFnProbeWheelLanding, self, posA.ptr()->data(), dispA.ptr()->data(),
                       outA1.ptr()->data(), outA2.ptr()->data(), outA3.ptr()->data(), radA);
    }

    botw::GuestLocal<std::array<u8, 12>> dispB;
    callVoid(kFnGetBodyVelocity, velTmp.ptr()->data(), readPtr(readPtr(self + 0x9e0u)));
    writeF32(dispB.ptr()->data() + 0x00u, strictMulF32(readF32(velTmp.ptr()->data() + 0x00u), dt));
    writeF32(dispB.ptr()->data() + 0x04u, strictMulF32(readF32(velTmp.ptr()->data() + 0x04u), dt));
    writeF32(dispB.ptr()->data() + 0x08u, strictMulF32(readF32(velTmp.ptr()->data() + 0x08u), dt));

    u32 hitB = 0u;
    if (readU8(self + 0xaddu) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> outB1;
        botw::GuestLocal<std::array<u8, 12>> outB2;
        botw::GuestLocal<std::array<u8, 12>> outB3;
        botw::GuestLocal<std::array<u8, 12>> posB;
        copyGuestVec3Bits(outB1.ptr()->data(), kZeroVec3Addr);
        copyGuestVec3Bits(outB2.ptr()->data(), kZeroVec3Addr);
        copyGuestVec3Bits(outB3.ptr()->data(), kZeroVec3Addr);
        callVoid(kFnGetBodyPosition, posB.ptr()->data(), readPtr(readPtr(self + 0x9e0u)));
        const f32 radB = callF32(kFnGetSphereRadius, wheelBodyB);
        hitB = callU32(kFnProbeWheelLanding, self, posB.ptr()->data(), dispB.ptr()->data(),
                       outB1.ptr()->data(), outB2.ptr()->data(), outB3.ptr()->data(), radB);
    }

    if (hitA != 0u) {
        applyLandingImpulses(self);
    }
    if (hitB != 0u) {
        applyLandingImpulses(self);
    }
}

void updateBikeSoundParams_020a7ed8(u8* self) {
    const f32 one = readGuestF32(kOneF32Addr);
    const f32 zero = readGuestF32(kZeroF32Addr);

    f32 recVal = zero;
    if ((readU32(self + 0xb7cu) & 0x00000800u) != 0u || readS32(self + 0xb0cu) == 4) {
        const f32 val = callF32(kFnStepSmoothScalar, self + 0xc2cu, readGuestF32(kRpmMaxF32Addr));
        callVoid(kFnSetSoundFloatParam, self, 50u, 0u, val);
        recVal = readF32(self + 0xc30u);
    } else {
        const f32 throttle = callF32(kFnGetThrottle, self + 0x7fcu);
        if (!(throttle > zero)) {
            const f32 sel1 = fsel(negateF32(readF32(self + 0xa38u)), zero, one);
            callVoid(kFnSetSoundFloatParam, self, 50u, 0u, sel1);
            callVoid(kFnStepSmoothScalar, self + 0xc2cu, zero);
            recVal = fsel(negateF32(readF32(self + 0xa38u)), zero, one);
        } else if (readF32(self + 0xc10u) < zero) {
            callVoid(kFnSetSoundFloatParam, self, 50u, 0u, zero);
            callVoid(kFnStepSmoothScalar, self + 0xc2cu, zero);
            recVal = zero;
        } else {
            const f32 smoothed =
                callF32(kFnStepSmoothScalar, self + 0xc2cu, readF32(self + 0x844u));
            const f32 sel = fsel(negateF32(readF32(self + 0xa38u)), zero, smoothed);
            callVoid(kFnSetSoundFloatParam, self, 50u, 0u, sel);
            recVal = readF32(self + 0xc30u);
        }
    }

    if (u8* const handleA = readPtr(self + 0x1024u); handleA != nullptr) {
        callVoid(kFnUpdateSLinkHandle, handleA, recVal);
    }

    const u8* const bikeMgr = readGuestPtr(kBikeMgrAddr);
    callVoid(kFnSetSoundFloatParam, self, 52u, 0u, readF32(bikeMgr + 0x20u));

    if (const f32 v48 = readF32(self + 0xa30u); v48 > zero) {
        callVoid(kFnSetSoundFloatParam, self, 48u, 0u,
                 static_cast<f32>(v48 / readGuestF32(kSoundScale48Addr)));
    }
    if (const f32 v49 = readF32(self + 0xa34u); v49 > zero) {
        callVoid(kFnSetSoundFloatParam, self, 49u, 0u,
                 static_cast<f32>(v49 / readGuestF32(kSoundScale49Addr)));
    }

    callVoid(kFnSetSoundFloatParam, self, 32u, 0u,
             strictMulF32(readF32(self + 0xa54u), readGuestF32(kMpsToKmhF32Addr)));

    const f32 param34 = callF32(kFnGetEngineParamA, self + 0x7fcu);
    callVoid(kFnSetSoundFloatParam, self, 34u, 0u, param34);

    const f32 param33 = callF32(kFnGetEngineParamB, self + 0x7fcu);
    callVoid(kFnSetSoundFloatParam, self, 33u, 0u, param33);

    if (u8* const handleB = readPtr(self + 0x1028u); handleB != nullptr) {
        const f32 rv = callF32(kFnGetEngineParamA, self + 0x7fcu);
        callVoid(kFnUpdateSLinkHandle, handleB, rv);
    }

    if (u8* const handleC = readPtr(self + 0x1020u); handleC != nullptr) {
        const f32 rv = callF32(kFnGetEngineParamB, self + 0x7fcu);
        callVoid(kFnUpdateSLinkHandle, handleC, rv);

        botw::GuestLocal<std::array<u8, 76>> debugStr;
        initFixedSafeString64(debugStr.ptr()->data());
        const u32 recIdx = readU32(readPtr(self + 0x1020u) + 0x120u);
        callVoid(kFnBufStrFormat, debugStr.ptr()->data(), guestPtr(kFmtSLinkRecAddr), recIdx);

        botw::GuestLocal<std::array<u8, 12>> bodyPos;
        callVoid(kFnGetBodyPosition, bodyPos.ptr()->data(), readPtr(self + 0x7f4u));
        const f32 two = readGuestF32(kTwoF32Addr);
        const f32 upX = strictMulF32(readGuestF32(kUpAxisVec3Addr + 0x00u), two);
        const f32 upY = strictMulF32(readGuestF32(kUpAxisVec3Addr + 0x04u), two);
        const f32 upZ = strictAddF32(readGuestF32(kUpAxisVec3Addr + 0x08u),
                                     readGuestF32(kUpAxisVec3Addr + 0x08u));

        botw::GuestLocal<std::array<u8, 12>> labelPos;
        writeF32(labelPos.ptr()->data() + 0x00u,
                 static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x00u) + upX));
        writeF32(labelPos.ptr()->data() + 0x04u,
                 static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x04u) + upY));
        writeF32(labelPos.ptr()->data() + 0x08u,
                 static_cast<f32>(readF32(bodyPos.ptr()->data() + 0x08u) + upZ));
        callVoid(kFnDebugDrawText, labelPos.ptr()->data(), debugStr.ptr()->data(),
                 guestPtr(kDebugColorGreenAddr));
    }

    const f32 param51 = callF32(kFnCalcBikeSoundParam51, self);
    callVoid(kFnSetSoundFloatParam, self, 51u, 0u, param51);

    const u32 flagsHi = readU32(self + 0xb7cu);
    if ((flagsHi & 0x300u) != 0u) {
        callVoid(kFnSetSoundIntParam, self, 54u, 1u, 0u);
    } else if ((flagsHi & 0x00020000u) != 0u ||
               !(readF32(self + 0xb10u) == readF32(self + 0xb14u)) ||
               !(readF32(self + 0xb34u) == readF32(self + 0xb38u))) {
        callVoid(kFnSetSoundIntParam, self, 54u, 2u, 0u);
    } else if (const s32 mode = readS32(self + 0xb0cu); mode == 6 || mode == 5) {
        callVoid(kFnSetSoundIntParam, self, 54u, 3u, 0u);
    } else {
        callVoid(kFnSetSoundIntParam, self, 54u, 0u, 0u);
    }

    if ((readU32(self + 0xb7cu) & 0x300u) == 0u) {
        callVoid(kFnSetSoundFloatParam, self, 56u, 0u, readF32(self + 0xa74u));
    }

    callVoid(kFnSetSoundIntParam, self, 40u,
             static_cast<u32>(readU8(readPtr(self + 0x9dcu) + 0x110u) ^ 1u), 0u);
    callVoid(kFnSetSoundIntParam, self, 36u, readU32(readPtr(self + 0x9dcu) + 0x104u), 0u);
    callVoid(kFnSetSoundFloatParam, self, 44u, 0u, readF32(readPtr(self + 0x9dcu) + 0x0cu));
    callVoid(kFnSetSoundIntParam, self, 38u, readU32(readPtr(self + 0x9dcu) + 0x108u), 0u);

    callVoid(kFnSetSoundIntParam, self, 41u,
             static_cast<u32>(readU8(readPtr(self + 0x9e0u) + 0x110u) ^ 1u), 0u);
    callVoid(kFnSetSoundIntParam, self, 37u, readU32(readPtr(self + 0x9e0u) + 0x104u), 0u);
    callVoid(kFnSetSoundFloatParam, self, 45u, 0u, readF32(readPtr(self + 0x9e0u) + 0x0cu));
    callVoid(kFnSetSoundIntParam, self, 39u, readU32(readPtr(self + 0x9e0u) + 0x108u), 0u);

    bool hasMat = false;
    s32 mat = 0;
    if (std::fabs(readF32(self + 0xa54u)) < readGuestF32(kAlignAlphaAddr)) {
        mat = readS32(readPtr(self + 0x9e0u) + 0x108u);
        hasMat = true;
    } else {
        const u8* const wheelA = readPtr(self + 0x9dcu);
        if (readU8(wheelA + 0x129u) != 0u && readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u) {
            const u8* const wheelB = readPtr(self + 0x9e0u);
            if (readU32(wheelA + 0x108u) == readU32(wheelB + 0x108u)) {
                mat = readS32(wheelB + 0x108u);
                hasMat = true;
            }
        } else if (readU8(wheelA + 0x110u) != 0u) {
            mat = readS32(wheelA + 0x108u);
            hasMat = true;
        } else if (const u8* const wheelB = readPtr(self + 0x9e0u); readU8(wheelB + 0x110u) != 0u) {
            mat = readS32(wheelB + 0x108u);
            hasMat = true;
        }
    }

    if (hasMat) {
        const u32 subMat = callU32(kFnMapGroundMaterial, static_cast<u32>(mat));
        writeU32(self + 0xc28u, subMat);
        if (mat >= 0) {
            callVoid(kFnSetSoundIntParam, self, 1u, static_cast<u32>(mat), 0u);
            callVoid(kFnSetSoundIntParam, self, 35u, readU32(self + 0xc28u), 0u);
        }
    }

    if (readS32(readPtr(self + 0x9e0u) + 0x108u) == 31 ||
        readS32(readPtr(self + 0x9dcu) + 0x108u) == 31) {
        callVoid(kFnSetSoundFloatParam, self, 7u, 0u, one);
    }

    const f32 dotA = callF32(kFnCalcWheelFacingDot, readPtr(self + 0x9dcu));
    callVoid(kFnSetSoundFloatParam, self, 42u, 0u, dotA);

    const f32 dotB = callF32(kFnCalcWheelFacingDot, readPtr(self + 0x9e0u));
    callVoid(kFnSetSoundFloatParam, self, 43u, 0u, dotB);

    const bool flag47 = ((readU32(self + 0xb7cu) & 0x00020000u) != 0u) ||
                        (readU8(readPtr(self + 0x9e0u) + 0x12cu) != 0u) ||
                        (callU32(kFnIsBikeDrifting, self) != 0u) || (readS32(self + 0xb0cu) == 4);
    callVoid(kFnSetSoundFloatParam, self, 47u, 0u, flag47 ? one : zero);

    if ((readU32(self + 0xb78u) & 0x00000800u) != 0u) {
        callVoid(kFnSetSoundFloatParam, self, 46u, 0u,
                 strictMulF32(readF32(self + 0xef8u), readGuestF32(kThreeF32Addr)));
    } else {
        callVoid(kFnSetSoundFloatParam, self, 46u, 0u, readF32(self + 0xef8u));
    }
}

} // namespace uking

BOTW_EXPORT(0x020a0cd4, &uking::updateChassisContacts_020a0cd4);
BOTW_EXPORT(0x020a46a8, &uking::applyBikeLeanOrientation_020a46a8);
BOTW_EXPORT(0x020a54d4, &uking::updateWheeliePitchPid_020a54d4);
BOTW_EXPORT(0x020a7668, &uking::updateLandingImpactBoost_020a7668);
BOTW_EXPORT(0x020a7ed8, &uking::updateBikeSoundParams_020a7ed8);
