// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace detail_020ad364p2 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kVfrMgrPtrAddr = 0x1047c258u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;
#endif

constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr u32 kUpVecAddr = 0x10549de8u;
constexpr u32 kInitMtxAddr = 0x10549864u;
constexpr u32 kStepOffsetVecAddr = 0x1049cee4u;
constexpr u32 kEnvMgrPtrAddr = 0x1047c3d8u;
constexpr u32 kGlobalEffectMgrPtrAddr = 0x104637c0u;
constexpr u32 kEffectSlotNamesAddr = 0x10462fb0u;
constexpr u32 kEffectReleaseTagAddr = 0x100131a8u;
constexpr u32 kCurveVtableAddr = 0x1046c980u;
constexpr u32 kEffectCurveObjAddr = 0x1049cf58u;

constexpr u32 kConstZeroAddr = 0x10012ad8u;
constexpr u32 kConstOneAddr = 0x1001344cu;
constexpr u32 kConstQuarterAddr = 0x100134b0u;
constexpr u32 kConstHalfAddr = 0x100134b8u;
constexpr u32 kConstThreeAddr = 0x100134c8u;

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<botw::be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* offsetPtr(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
#else
    return base + offset;
#endif
}

inline bool hasSubObj(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(base) + static_cast<u32>(offset)) != 0u;
#else
    return (base + offset) != nullptr;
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

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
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

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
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

inline u8* placementOrAlloc(u8* base, u32 offset, u32 size) {
    return hasSubObj(base, offset) ? offsetPtr(base, offset) : callPtr(0x0308e578u, size);
}

inline f32 negateF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f32 clampNonNegative(f32 val, f32 zeroF) { return (val >= 0.0f) ? val : zeroF; }

inline f32 invSqrt(f32 value, f32 halfF, f32 threeF) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfF));
    return std::fmaf(-estSq, value, threeF) * halfEst;
}

inline void copyWordsRaw(u8* dst, const u8* src, u32 wordCount) {
    for (u32 i = 0u; i < wordCount; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

inline void copyGuestVec3Raw(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

inline void copyGuestMtx34Raw(u8* dst, u32 srcAddr) {
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(dst + i * 4u, readGuestU32(srcAddr + i * 4u));
    }
}

inline void subVec3(u8* dst, const u8* lhs, const u8* rhs) {
    writeF32(dst + 0x00u, readF32(lhs + 0x00u) - readF32(rhs + 0x00u));
    writeF32(dst + 0x04u, readF32(lhs + 0x04u) - readF32(rhs + 0x04u));
    writeF32(dst + 0x08u, readF32(lhs + 0x08u) - readF32(rhs + 0x08u));
}

inline void addVec3(u8* dst, const u8* lhs, const u8* rhs) {
    writeF32(dst + 0x00u, readF32(lhs + 0x00u) + readF32(rhs + 0x00u));
    writeF32(dst + 0x04u, readF32(lhs + 0x04u) + readF32(rhs + 0x04u));
    writeF32(dst + 0x08u, readF32(lhs + 0x08u) + readF32(rhs + 0x08u));
}

inline void scaleVec3(u8* dst, const u8* src, f32 scalar) {
    const f32 xVal = readF32(src + 0x00u) * scalar;
    const f32 yVal = readF32(src + 0x04u) * scalar;
    const f32 zVal = readF32(src + 0x08u) * scalar;
    writeF32(dst + 0x00u, xVal);
    writeF32(dst + 0x04u, yVal);
    writeF32(dst + 0x08u, zVal);
}

inline f32 dotVec3(const u8* lhs, const u8* rhs) {
    const f32 prodX = readF32(lhs + 0x00u) * readF32(rhs + 0x00u);
    const f32 prodY = readF32(lhs + 0x04u) * readF32(rhs + 0x04u);
    return std::fmaf(readF32(lhs + 0x08u), readF32(rhs + 0x08u), prodX + prodY);
}

inline u8* getActorParamEntry(const u8* actor, u32 index) {
    const u8* paramPack = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(paramPack + 0x244u);
    if (index < readU32(paramPack + 0x240u)) {
        entries += index * 4u;
    }
    return readPtr(entries);
}

inline f32 evalCurve(u32 curveObjAddr, f32 input) {
    const u8 curveIdx = readGuestU8(curveObjAddr);
    const u32 curveFn = readGuestU32(kCurveVtableAddr + static_cast<u32>(curveIdx) * 4u);
    const u32 curveArg = readGuestU32(curveObjAddr - 4u);
    return callF32(curveFn, guestPtr(curveObjAddr), curveArg, input);
}

inline f32 getDeltaTimeFromTable(u32 tableOffset) {
#if BOTW_GUEST_LAYOUT
    const u32 vfrMgrAddr = readGuestU32(kVfrMgrPtrAddr);
    const u32 coreId = callU32(0x020077c4u);
    const u32 slot = readGuestU32(kCoreSlotTableAddr + coreId * 4u);
    const u32 entryOff = (slot < 3u) ? (slot * 4u) : 0u;
    const u32 entryPtr = readGuestU32(vfrMgrAddr + tableOffset + entryOff);
    return readGuestF32(entryPtr);
#else
    (void)tableOffset;
    return 0.0f;
#endif
}

inline void destroyEffectHandle(u8* slot, u8* handle) {
    u8* owner = readPtr(handle + 0x10u);
    callVoid(0x03b9f470u, owner, guestPtr(kEffectReleaseTagAddr), readU32(readPtr(handle + 0x14u)));
    u8* curRef = readPtr(slot);
    callVoid(0x03ba12a8u, owner, curRef, guestPtr(kEffectReleaseTagAddr),
             readU32(readPtr(curRef + 0x14u)));
    callVoid(0x03b95ad8u, readPtr(slot), 0xffffffffu);
}

inline void releaseEffectSlot(u8* slot) {
    u8* handle = readPtr(slot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        u8* cur = readPtr(slot);
        if (cur != nullptr && readU32(cur + 0x0cu) == readU32(slot + 0x04u)) {
            destroyEffectHandle(slot, cur);
        }
    }
}

inline void setEffectSlotWeight(u8* handle, f32 weight, f32 zeroF) {
    writeF32(handle + 0x58u, clampNonNegative(weight, zeroF));
    writeU16(handle + 0x54u, static_cast<u16>(readU16(handle + 0x54u) | 1u));
    writeU16(handle + 0x56u, static_cast<u16>(readU16(handle + 0x56u) | 1u));
}

inline void setEffectSlotParam(u8* slot, f32 paramVal) {
    u8* handle = readPtr(slot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u) &&
        readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        writeF32(handle + 0x68u, paramVal);
        writeU16(handle + 0x54u, static_cast<u16>(readU16(handle + 0x54u) | 8u));
        writeU16(handle + 0x56u, static_cast<u16>(readU16(handle + 0x56u) | 8u));
    }
}

inline void updateEffectSlotWeight(u8* slot, u8* effectMgr, u32 namePtrAddr, f32 weight,
                                   f32 zeroF) {
    u8* handle = readPtr(slot);
    if (weight > zeroF) {
        if (handle == nullptr || readU32(handle + 0x0cu) != readU32(slot + 0x04u)) {
            const u64 pair = callU64(0x03b91130u, effectMgr, readGuestPtr(namePtrAddr));
            writeU32(slot + 0x00u, static_cast<u32>(pair >> 32u));
            writeU32(slot + 0x04u, static_cast<u32>(pair & 0xffffffffu));
            handle = readPtr(slot);
        }
        if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
            setEffectSlotWeight(handle, weight, zeroF);
        }
    } else if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        destroyEffectHandle(slot, handle);
    }
}

inline void computeBodyQuatAndOffset(u8* bodyQuat, u8* offsetQuat, const u8* bodyMtx, f32 zeroF,
                                     f32 oneF, f32 quarterF, f32 halfF, f32 threeF) {
    const f32 m00 = readF32(bodyMtx + 0x00u);
    const f32 m01 = readF32(bodyMtx + 0x04u);
    const f32 m02 = readF32(bodyMtx + 0x08u);
    const f32 m10 = readF32(bodyMtx + 0x10u);
    const f32 m11 = readF32(bodyMtx + 0x14u);
    const f32 m12 = readF32(bodyMtx + 0x18u);
    const f32 m20 = readF32(bodyMtx + 0x20u);
    const f32 m21 = readF32(bodyMtx + 0x24u);
    const f32 m22 = readF32(bodyMtx + 0x28u);

    const f32 s01 = m00 + m11;
    const f32 s012 = s01 + m22;
    const f32 s20 = m22 + m00;
    const f32 s12 = m11 + m22;

    const f32 qw2 = quarterF * (s012 + oneF);
    const f32 qx2 = std::fmaf(-halfF, s12, qw2);
    const f32 qy2 = std::fmaf(-halfF, s20, qw2);
    const f32 qz2 = std::fmaf(-halfF, s01, qw2);

    u32 dominant = 3u;
    if (qw2 > qx2) {
        if (qw2 > qy2) {
            if (qw2 > qz2) {
                dominant = 0u;
            }
        } else if (qy2 > qz2) {
            dominant = 2u;
        }
    } else if (qx2 > qy2) {
        if (qx2 > qz2) {
            dominant = 1u;
        }
    } else if (qy2 > qz2) {
        dominant = 2u;
    }

    if (dominant == 0u) {
        const f32 scale = (qw2 > zeroF) ? invSqrt(qw2, halfF, threeF) : zeroF;
        const f32 k = scale * quarterF;
        writeF32(bodyQuat + 0x00u, (m21 - m12) * k);
        writeF32(bodyQuat + 0x04u, (m02 - m20) * k);
        writeF32(bodyQuat + 0x08u, (m10 - m01) * k);
        writeF32(bodyQuat + 0x0cu, qw2 * scale);
    } else if (dominant == 1u) {
        const f32 scale = (qx2 > zeroF) ? invSqrt(qx2, halfF, threeF) : zeroF;
        const f32 k = scale * quarterF;
        writeF32(bodyQuat + 0x00u, qx2 * scale);
        writeF32(bodyQuat + 0x04u, (m01 + m10) * k);
        writeF32(bodyQuat + 0x08u, (m02 + m20) * k);
        writeF32(bodyQuat + 0x0cu, (m21 - m12) * k);
    } else if (dominant == 2u) {
        const f32 scale = (qy2 > zeroF) ? invSqrt(qy2, halfF, threeF) : zeroF;
        const f32 k = scale * quarterF;
        writeF32(bodyQuat + 0x00u, (m10 + m01) * k);
        writeF32(bodyQuat + 0x04u, qy2 * scale);
        writeF32(bodyQuat + 0x08u, (m12 + m21) * k);
        writeF32(bodyQuat + 0x0cu, (m02 - m20) * k);
    } else {
        const f32 scale = (qz2 > zeroF) ? invSqrt(qz2, halfF, threeF) : zeroF;
        const f32 k = scale * quarterF;
        writeF32(bodyQuat + 0x00u, (m20 + m02) * k);
        writeF32(bodyQuat + 0x04u, (m21 + m12) * k);
        writeF32(bodyQuat + 0x08u, qz2 * scale);
        writeF32(bodyQuat + 0x0cu, (m10 - m01) * k);
    }

    botw::GuestLocal<std::array<u8, 0x0c>> axisX;
    u8* axisXPtr = axisX.ptr()->data();
    writeF32(axisXPtr + 0x00u, oneF);
    writeF32(axisXPtr + 0x04u, zeroF);
    writeF32(axisXPtr + 0x08u, zeroF);
    callVoid(0x0201766cu, offsetQuat, axisXPtr, readGuestF32(0x10013794u));
}

inline void finalizeLegMatrix(u8* outMtx, u8* bodyQuat, u8* offsetQuat, u8* legBody, f32 rotAngle,
                              f32 zeroF, f32 oneF) {
    botw::GuestLocal<std::array<u8, 0x0c>> axisY;
    botw::GuestLocal<std::array<u8, 0x10>> rotQuat;
    botw::GuestLocal<std::array<u8, 0x10>> combinedA;
    botw::GuestLocal<std::array<u8, 0x10>> combinedACopy;
    botw::GuestLocal<std::array<u8, 0x10>> combinedB;
    botw::GuestLocal<std::array<u8, 0x10>> combinedBCopy;
    botw::GuestLocal<std::array<u8, 0x30>> matBuf;
    botw::GuestLocal<std::array<u8, 0x0c>> posBuf;

    u8* axisYPtr = axisY.ptr()->data();
    u8* rotQuatPtr = rotQuat.ptr()->data();
    u8* combAPtr = combinedA.ptr()->data();
    u8* combACopyPtr = combinedACopy.ptr()->data();
    u8* combBPtr = combinedB.ptr()->data();
    u8* combBCopyPtr = combinedBCopy.ptr()->data();
    u8* matPtr = matBuf.ptr()->data();
    u8* posPtr = posBuf.ptr()->data();

    writeF32(axisYPtr + 0x00u, zeroF);
    writeF32(axisYPtr + 0x04u, oneF);
    writeF32(axisYPtr + 0x08u, zeroF);
    callVoid(0x0201766cu, rotQuatPtr, axisYPtr, rotAngle);
    callVoid(0x020aeda8u, combAPtr, bodyQuat, offsetQuat);
    copyWordsRaw(combACopyPtr, combAPtr, 4u);
    callVoid(0x020aeda8u, combBPtr, combACopyPtr, rotQuatPtr);
    copyWordsRaw(combBCopyPtr, combBPtr, 4u);
    callVoid(0x02017754u, matPtr, combBCopyPtr);
    callVoid(0x034895d0u, posPtr, legBody);
    writeU32(matPtr + 0x0cu, readU32(posPtr + 0x00u));
    writeU32(matPtr + 0x1cu, readU32(posPtr + 0x04u));
    writeU32(matPtr + 0x2cu, readU32(posPtr + 0x08u));
    copyWordsRaw(outMtx, matPtr, 12u);
}

inline void initVec3Const(u8* dst, u32 xBits, u32 yBits, u32 zBits) {
    writeU32(dst + 0x00u, xBits);
    writeU32(dst + 0x04u, yBits);
    writeU32(dst + 0x08u, zBits);
}

} // namespace detail_020ad364p2

namespace uking {

u32 canTriggerLegStep020a1eb4(u8* self, u32 foundHit, const u8* targetPos) {
    using namespace detail_020ad364p2;

    const f32 threeF = readGuestF32(kConstThreeAddr);
    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 reachMax = readGuestF32(0x100137c0u);
    const f32 halfF = readGuestF32(kConstHalfAddr);
    f32 stepWeight = zeroF;

    if (foundHit != 0u) {
        const f32 angle = readGuestF32(0x100137c4u);
        botw::GuestLocal<std::array<u8, 0x0c>> offsetVec;
        botw::GuestLocal<std::array<u8, 0x30>> refMtx;
        botw::GuestLocal<std::array<u8, 0x0c>> diffVec;
        u8* stepOffsetPtr = offsetVec.ptr()->data();
        u8* refMtxPtr = refMtx.ptr()->data();
        u8* diffPtr = diffVec.ptr()->data();

        copyGuestVec3Raw(stepOffsetPtr, kStepOffsetVecAddr);
        const f32 sinAngle = callF32(0x02034470u, angle);
        const f32 cosAngle = callF32(0x0205495cu, angle);
        const f32 stepDist = readGuestF32(0x1001361cu);
        const f32 negCos = negateF32(cosAngle * stepDist);
        const f32 negSin = negateF32(sinAngle * stepDist);

        writeF32(stepOffsetPtr + 0x00u, readF32(stepOffsetPtr + 0x00u) + zeroF);
        writeF32(stepOffsetPtr + 0x04u, readF32(stepOffsetPtr + 0x04u) + negSin);
        writeF32(stepOffsetPtr + 0x08u, readF32(stepOffsetPtr + 0x08u) + negCos);

        callVoid(0x03488a84u, refMtxPtr, readPtr(self + 0xf4u));
        callVoid(0x03c6fdb4u, refMtxPtr, stepOffsetPtr, stepOffsetPtr);
        subVec3(diffPtr, targetPos, stepOffsetPtr);

        const f32 diffY = readF32(diffPtr + 0x04u);
        if (diffY > zeroF) {
            u8* envMgr = readGuestPtr(kEnvMgrPtrAddr);
            const f32 velScale = readGuestF32(0x1001378cu);
            const f32 velY = readF32(envMgr + 0x2cu) * velScale;
            const f32 negVelY = negateF32(velY);
            const f32 clampedY = clampNonNegative(diffY, zeroF);
            const f32 twoNegVelY = negVelY + negVelY;
            const f32 gravTerm = readGuestF32(0x100137c8u) / negVelY;
            const f32 radicand = clampNonNegative(twoNegVelY * (gravTerm + clampedY), zeroF);
            const f32 invRoot = (radicand > zeroF) ? invSqrt(radicand, halfF, threeF) : zeroF;
            stepWeight = clampNonNegative(std::fmaf(invRoot, radicand, -reachMax), zeroF);
        }
    }

    botw::GuestLocal<std::array<u8, 0x0c>> deltaPos;
    botw::GuestLocal<std::array<u8, 0x0c>> stepDir;
    botw::GuestLocal<std::array<u8, 0x30>> bodyMtx;
    botw::GuestLocal<std::array<u8, 0x0c>> bodyFwd;
    botw::GuestLocal<std::array<u8, 0x0c>> bodyUp;
    botw::GuestLocal<std::array<u8, 0x0c>> perpVec;
    botw::GuestLocal<std::array<u8, 0x0c>> bodyVel;
    botw::GuestLocal<std::array<u8, 0x0c>> relVel;

    u8* deltaPosPtr = deltaPos.ptr()->data();
    u8* stepDirPtr = stepDir.ptr()->data();
    u8* bodyMtxPtr = bodyMtx.ptr()->data();
    u8* bodyFwdPtr = bodyFwd.ptr()->data();
    u8* bodyUpPtr = bodyUp.ptr()->data();
    u8* perpPtr = perpVec.ptr()->data();
    u8* bodyVelPtr = bodyVel.ptr()->data();
    u8* relVelPtr = relVel.ptr()->data();

    subVec3(deltaPosPtr, self + 0xac4u, self + 0xad0u);
    const f32 invDt = readGuestF32(kConstOneAddr) / readF32(self + 0xab8u);
    scaleVec3(stepDirPtr, deltaPosPtr, invDt);

    callVoid(0x03488a84u, bodyMtxPtr, readPtr(self + 0x7f4u));
    const f32 fwdX = readF32(bodyMtxPtr + 0x08u);
    const f32 fwdZ = readF32(bodyMtxPtr + 0x28u);
    writeF32(bodyFwdPtr + 0x00u, fwdX);
    writeF32(bodyFwdPtr + 0x04u, zeroF);
    writeF32(bodyFwdPtr + 0x08u, fwdZ);

    f32 fwdLenSq = std::fmaf(fwdX, fwdX, fwdZ * fwdZ);
    if (fwdLenSq > zeroF) {
        const f32 inv = invSqrt(fwdLenSq, halfF, threeF);
        scaleVec3(bodyFwdPtr, bodyFwdPtr, inv);
        fwdLenSq *= inv;
    }
    if (fwdLenSq == zeroF) {
        return 0u;
    }

    callVoid(0x03488a84u, bodyMtxPtr, readPtr(self + 0x7f4u));
    writeU32(bodyUpPtr + 0x00u, readU32(bodyMtxPtr + 0x04u));
    writeU32(bodyUpPtr + 0x04u, readU32(bodyMtxPtr + 0x14u));
    writeU32(bodyUpPtr + 0x08u, readU32(bodyMtxPtr + 0x24u));

    u8* upVec = guestPtr(kUpVecAddr);
    if (dotVec3(bodyUpPtr, upVec) < zeroF) {
        return 0u;
    }

    const f32 fwdProj = dotVec3(bodyFwdPtr, bodyUpPtr);
    botw::GuestLocal<std::array<u8, 0x0c>> projVec;
    scaleVec3(projVec.ptr()->data(), bodyFwdPtr, fwdProj);
    subVec3(perpPtr, bodyUpPtr, projVec.ptr()->data());

    const f32 perpX = readF32(perpPtr + 0x00u);
    const f32 perpY = readF32(perpPtr + 0x04u);
    const f32 perpZ = readF32(perpPtr + 0x08u);
    f32 perpLenSq = std::fmaf(perpZ, perpZ, std::fmaf(perpX, perpX, perpY * perpY));
    if (perpLenSq > zeroF) {
        const f32 inv = invSqrt(perpLenSq, halfF, threeF);
        scaleVec3(perpPtr, perpPtr, inv);
        perpLenSq *= inv;
    }
    if (perpLenSq == zeroF) {
        return 0u;
    }

    callVoid(0x03488b40u, bodyVelPtr, readPtr(self + 0x7f4u));
    subVec3(relVelPtr, stepDirPtr, bodyVelPtr);
    const f32 vertSpeed = dotVec3(upVec, relVelPtr) + reachMax;
    if (!(vertSpeed > zeroF)) {
        return 0u;
    }

    callVoid(0x03488b40u, bodyVelPtr, readPtr(self + 0x7f4u));
    subVec3(relVelPtr, stepDirPtr, bodyVelPtr);
    const f32 projSpeed = clampNonNegative(dotVec3(perpPtr, relVelPtr) + reachMax, zeroF);
    const f32 totalVert = vertSpeed + stepWeight;

    botw::GuestLocal<std::array<u8, 0x0c>> bodyImpulse;
    botw::GuestLocal<std::array<u8, 0x0c>> perpScaled;
    botw::GuestLocal<std::array<u8, 0x0c>> upProjScaled;
    botw::GuestLocal<std::array<u8, 0x0c>> baseLegImpulse;
    botw::GuestLocal<std::array<u8, 0x0c>> legVel;
    botw::GuestLocal<std::array<u8, 0x0c>> legRelVel;
    botw::GuestLocal<std::array<u8, 0x0c>> negPerp;
    botw::GuestLocal<std::array<u8, 0x0c>> legImpulseA;
    botw::GuestLocal<std::array<u8, 0x0c>> legImpulseB;
    botw::GuestLocal<std::array<u8, 0x0c>> legTermA;
    botw::GuestLocal<std::array<u8, 0x0c>> legTermB;

    u8* bodyImpulsePtr = bodyImpulse.ptr()->data();
    u8* perpScaledPtr = perpScaled.ptr()->data();
    u8* upProjScaledPtr = upProjScaled.ptr()->data();
    u8* baseLegImpPtr = baseLegImpulse.ptr()->data();
    u8* legVelPtr = legVel.ptr()->data();
    u8* legRelVelPtr = legRelVel.ptr()->data();
    u8* negPerpPtr = negPerp.ptr()->data();
    u8* legImpAPtr = legImpulseA.ptr()->data();
    u8* legImpBPtr = legImpulseB.ptr()->data();
    u8* legTermAPtr = legTermA.ptr()->data();
    u8* legTermBPtr = legTermB.ptr()->data();

    scaleVec3(bodyImpulsePtr, upVec, totalVert);
    scaleVec3(perpScaledPtr, perpPtr, projSpeed);
    const f32 perpDotUp = dotVec3(perpPtr, upVec);
    scaleVec3(upProjScaledPtr, upVec, perpDotUp);
    scaleVec3(upProjScaledPtr, upProjScaledPtr, stepWeight);
    addVec3(baseLegImpPtr, perpScaledPtr, upProjScaledPtr);

    callVoid(0x03488b40u, legVelPtr, readPtr(readPtr(self + 0x9dcu)));
    callVoid(0x03488b40u, bodyVelPtr, readPtr(self + 0x7f4u));
    writeF32(negPerpPtr + 0x00u, negateF32(readF32(perpPtr + 0x00u)));
    writeF32(negPerpPtr + 0x04u, negateF32(readF32(perpPtr + 0x04u)));
    writeF32(negPerpPtr + 0x08u, negateF32(readF32(perpPtr + 0x08u)));
    subVec3(legRelVelPtr, legVelPtr, bodyVelPtr);
    const f32 legADot = dotVec3(legRelVelPtr, negPerpPtr);

    callVoid(0x03488b40u, legVelPtr, readPtr(readPtr(self + 0x9e0u)));
    callVoid(0x03488b40u, bodyVelPtr, readPtr(self + 0x7f4u));
    writeF32(negPerpPtr + 0x00u, negateF32(readF32(perpPtr + 0x00u)));
    writeF32(negPerpPtr + 0x04u, negateF32(readF32(perpPtr + 0x04u)));
    writeF32(negPerpPtr + 0x08u, negateF32(readF32(perpPtr + 0x08u)));
    subVec3(legRelVelPtr, legVelPtr, bodyVelPtr);
    const f32 legBDot = dotVec3(legRelVelPtr, negPerpPtr);

    callVoid(0x0247baacu, readPtr(self + 0x7f4u), bodyImpulsePtr);

    const f32 scaleA = readGuestF32(0x100137ccu);
    scaleVec3(legTermAPtr, baseLegImpPtr, scaleA);
    scaleVec3(legTermBPtr, perpPtr, legADot);
    addVec3(legImpAPtr, legTermAPtr, legTermBPtr);
    callVoid(0x0247baacu, readPtr(readPtr(self + 0x9dcu)), legImpAPtr);

    const f32 scaleB = readGuestF32(0x100137d0u);
    scaleVec3(legTermAPtr, baseLegImpPtr, scaleB);
    scaleVec3(legTermBPtr, perpPtr, legBDot);
    addVec3(legImpBPtr, legTermAPtr, legTermBPtr);
    callVoid(0x0247baacu, readPtr(readPtr(self + 0x9e0u)), legImpBPtr);

    return 1u;
}

u8* constructGuardianBody02094658(u8* self, u8* initArg) {
    using namespace detail_020ad364p2;

    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1030u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02af38f4u, self, initArg);
    writeU32(self + 0x000u, 0x100138f4u);
    writeU32(self + 0x0e8u, 0x100139a4u);
    writeU32(self + 0x0f0u, 0x10013904u);
    writeU32(self + 0x0ecu, 0x1001391cu);

    const u32 val34b4 = readGuestU32(0x100134b4u);
    const u32 valZero = readGuestU32(kConstZeroAddr);
    const u32 val34b8 = readGuestU32(kConstHalfAddr);
    const u32 val34bc = readGuestU32(0x100134bcu);
    const u32 val34c0 = readGuestU32(0x100134c0u);
    const u32 val34c4 = readGuestU32(0x100134c4u);
    const u32 valThree = readGuestU32(kConstThreeAddr);
    const u32 valOne = readGuestU32(kConstOneAddr);
    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 oneF = readGuestF32(kConstOneAddr);

    if (u8* vec = placementOrAlloc(self, 0x7ccu, 0x0cu); vec != nullptr) {
        initVec3Const(vec, val34b8, val34b4, valZero);
    }
    if (u8* vec = placementOrAlloc(self, 0x7d8u, 0x0cu); vec != nullptr) {
        initVec3Const(vec, val34bc, val34c0, valZero);
    }
    if (u8* vec = placementOrAlloc(self, 0x7e4u, 0x0cu); vec != nullptr) {
        initVec3Const(vec, val34b8, val34c4, valZero);
    }

    writeU32(self + 0x7f0u, valZero);
    writeU32(self + 0x7f4u, 0u);
    writeU32(self + 0x7f8u, 0u);
    callVoid(0x020941b0u, offsetPtr(self, 0x7fcu), self);
    callVoid(0x0209456cu, offsetPtr(self, 0x98cu), self);

    writeU32(self + 0x9dcu, 0u);
    writeU32(self + 0x9e0u, 0u);
    writeU32(self + 0x9e4u, 0u);
    writeU32(self + 0x9e8u, 0u);
    writeU32(self + 0x9ecu, valZero);
    writeU32(self + 0x9f0u, valZero);

    if (u8* vec = placementOrAlloc(self, 0x9f4u, 0x0cu); vec != nullptr) {
        initVec3Const(vec, valThree, valThree, valZero);
    }
    for (u32 off = 0xa00u; off <= 0xa24u; off += 0x0cu) {
        if (!hasSubObj(self, off)) {
            callPtr(0x0308e578u, 0x0cu);
        }
    }

    writeU32(self + 0xa30u, readGuestU32(0x100134ccu));
    writeU32(self + 0xa34u, readGuestU32(0x100134d0u));
    writeU32(self + 0xa38u, valZero);
    writeU32(self + 0xa3cu, valZero);

    if (u8* vec = placementOrAlloc(self, 0xa40u, 0x0cu); vec != nullptr) {
        initVec3Const(vec, valOne, valOne, valZero);
    }

    writeU32(self + 0xa4cu, valZero);
    writeU32(self + 0xa50u, valZero);
    writeU32(self + 0xa54u, valZero);
    copyGuestVec3Raw(self + 0xa58u, kZeroVecAddr);
    writeU32(self + 0xa64u, readGuestU32(0x100134d4u));
    for (u32 off = 0xa68u; off <= 0xa84u; off += 4u) {
        writeU32(self + off, valZero);
    }

    callVoid(0x0247b73cu, offsetPtr(self, 0xa88u), 0u, readGuestF32(0x100134d8u), zeroF);

    copyGuestVec3Raw(self + 0xa94u, kZeroVecAddr);
    writeU32(self + 0xaa0u, valZero);
    writeU32(self + 0xaa4u, 0u);
    writeU32(self + 0xaa8u, 0u);
    writeU32(self + 0xaacu, 0u);
    writeU32(self + 0xab0u, valZero);
    writeU32(self + 0xab4u, valZero);
    writeU32(self + 0xab8u, readGuestU32(0x100134dcu));
    writeU32(self + 0xabcu, valOne);
    writeU32(self + 0xac0u, 0u);
    copyGuestVec3Raw(self + 0xac4u, kZeroVecAddr);
    copyGuestVec3Raw(self + 0xad0u, kZeroVecAddr);
    writeU8(self + 0xadcu, 0u);
    writeU8(self + 0xaddu, 0u);
    writeU32(self + 0xae0u, valZero);
    writeU32(self + 0xae4u, valZero);
    copyGuestVec3Raw(self + 0xae8u, kZeroVecAddr);
    copyGuestVec3Raw(self + 0xaf4u, kZeroVecAddr);
    copyGuestVec3Raw(self + 0xb00u, kZeroVecAddr);
    writeU32(self + 0xb0cu, 0u);

    botw::GuestLocal<botw::be<u32>> zeroFlagA(0u);
    callVoid(0x03bb5df0u, offsetPtr(self, 0xb10u), zeroFlagA.ptr(), oneF, oneF);
    botw::GuestLocal<botw::be<u32>> zeroFlagB(0u);
    callVoid(0x03bb5df0u, offsetPtr(self, 0xb34u), zeroFlagB.ptr(), oneF, oneF);

    writeU32(self + 0xb58u, valZero);
    writeU32(self + 0xb5cu, valZero);
    copyGuestVec3Raw(self + 0xb60u, kZeroVecAddr);
    writeU32(self + 0xb6cu, valZero);
    writeU8(self + 0xb70u, 0u);

    if (u8* pairObj = placementOrAlloc(self, 0xb78u, 8u); pairObj != nullptr) {
        writeU32(pairObj + 0x00u, 0u);
        writeU32(pairObj + 0x04u, 0u);
    }

    for (u32 off = 0xb80u; off <= 0xb8cu; off += 4u) {
        writeU32(self + off, 0u);
    }

    callVoid(0x0200c00cu, offsetPtr(self, 0xb90u), 3u, 8u, 0x020ae08cu);

    for (u32 off = 0xba8u; off <= 0xbd4u; off += 4u) {
        writeU32(self + off, 0u);
    }
    writeU32(self + 0xbd8u, valZero);
    writeU32(self + 0xbdcu, valZero);
    writeU32(self + 0xbe0u, valZero);
    writeU16(self + 0xbe4u, 0u);
    writeU16(self + 0xbe6u, 0u);
    writeU32(self + 0xbe8u, valZero);

    botw::GuestLocal<botw::be<u32>> zeroFlagC(0u);
    callVoid(0x03bb5df0u, offsetPtr(self, 0xbecu), zeroFlagC.ptr(), oneF, oneF);

    writeU32(self + 0xc10u, valZero);
    writeU32(self + 0xc14u, valZero);
    writeU32(self + 0xc18u, valZero);
    writeU32(self + 0xc1cu, readGuestU32(0x100134e0u));
    writeU32(self + 0xc20u, valZero);
    writeU32(self + 0xc24u, valZero);
    writeU32(self + 0xc28u, 0u);
    writeU32(self + 0xc2cu, val34b8);
    writeU32(self + 0xc30u, valZero);
    writeU32(self + 0xc34u, 0u);
    writeU32(self + 0xc38u, 0u);
    writeU32(self + 0xc3cu, 0u);
    writeU32(self + 0xc40u, valZero);

    botw::GuestLocal<botw::be<u32>> zeroFlagD(0u);
    callVoid(0x03bb5df0u, offsetPtr(self, 0xc44u), zeroFlagD.ptr(), oneF, oneF);

    if (u8* lockObj = placementOrAlloc(self, 0xc68u, 0x44u); lockObj != nullptr) {
        callVoid(0x030bb49cu, lockObj);
        writeU8(lockObj + 0x3cu, 0u);
        writeU32(lockObj + 0x40u, valZero);
    }

    for (u32 off = 0xcb0u; off <= 0xcccu; off += 4u) {
        writeU32(self + off, 0u);
    }
    copyGuestVec3Raw(self + 0xcd0u, kZeroVecAddr);

    if (u8* cfgObj = placementOrAlloc(self, 0xcdcu, 0x28u); cfgObj != nullptr) {
        writeU32(cfgObj + 0x00u, valThree);
        writeU32(cfgObj + 0x04u, val34b4);
        writeU32(cfgObj + 0x08u, val34b4);
        writeU8(cfgObj + 0x0cu, 1u);
        writeU32(cfgObj + 0x10u, readGuestU32(0x100134e4u));
        writeU32(cfgObj + 0x14u, readGuestU32(0x100134e8u));
        writeU32(cfgObj + 0x18u, readGuestU32(0x100134ecu));
        writeU32(cfgObj + 0x1cu, readGuestU32(0x100134f0u));
        writeU32(cfgObj + 0x20u, readGuestU32(0x100134f4u));
        writeU32(cfgObj + 0x24u, val34bc);
    }

    if (u8* subBank = placementOrAlloc(self, 0xd04u, 0x2c8u); subBank != nullptr) {
        for (u32 i = 0u; i < 15u; ++i) {
            callVoid(0x039886b4u, offsetPtr(subBank, i * 0x20u));
        }
        writeU32(subBank + 0x1e0u, readGuestU32(0x100134f8u));
        writeU32(subBank + 0x1e4u, readGuestU32(0x100134fcu));
        for (u32 off = 0x1e8u; off <= 0x208u; off += 4u) {
            writeU32(subBank + off, valZero);
        }
        writeU32(subBank + 0x20cu, valOne);
        writeU32(subBank + 0x210u, valOne);
        writeU32(subBank + 0x214u, valOne);
        writeU32(subBank + 0x218u, 0u);
        writeU8(subBank + 0x21cu, 0u);
        copyGuestVec3Raw(subBank + 0x220u, kZeroVecAddr);
        copyGuestVec3Raw(subBank + 0x22cu, kZeroVecAddr);
        copyGuestMtx34Raw(subBank + 0x238u, kInitMtxAddr);
        copyGuestMtx34Raw(subBank + 0x268u, kInitMtxAddr);
        copyGuestMtx34Raw(subBank + 0x298u, kInitMtxAddr);
    }

    if (u8* dampObj = placementOrAlloc(self, 0xfccu, 0x28u); dampObj != nullptr) {
        writeU32(dampObj + 0x00u, 0u);
        writeU32(dampObj + 0x04u, readGuestU32(0x10013450u));
        writeU32(dampObj + 0x08u, readGuestU32(0x10013500u));
        writeU32(dampObj + 0x0cu, readGuestU32(0x100134acu));
        writeU32(dampObj + 0x10u, readGuestU32(0x10013504u));
        writeU32(dampObj + 0x14u, valZero);
        writeU32(dampObj + 0x18u, valZero);
        writeU8(dampObj + 0x1cu, 1u);
        writeU8(dampObj + 0x1du, 0u);
        writeU32(dampObj + 0x20u, valZero);
        writeU8(dampObj + 0x24u, 1u);
        writeU8(dampObj + 0x25u, 0u);
    }

    copyGuestVec3Raw(self + 0xff4u, kZeroVecAddr);
    writeU32(self + 0x1000u, 0u);

    if (u8* tailSlot = placementOrAlloc(self, 0x1004u, 4u); tailSlot != nullptr) {
        writeU32(tailSlot, 0u);
    }

    writeU32(self + 0x1008u, 0x10013934u);
    writeU32(self + 0x100cu, 0x10013934u);
    writeU32(self + 0x1010u, 0x10013934u);
    writeU32(self + 0x1014u, valZero);
    writeU32(self + 0x1018u, 0u);
    writeU32(self + 0x101cu, 0u);
    writeU32(self + 0x1020u, 0u);
    writeU32(self + 0x1024u, 0u);
    writeU32(self + 0x10cu, 3u);
    writeU32(self + 0xb78u, readU32(self + 0xb78u) & 0xffff8fffu);
    writeU32(self + 0xb7cu, (readU32(self + 0xb7cu) | 0x5007u) & 0xfbbfffffu);
    writeU32(self + 0x1028u, 0u);

    return self;
}

void updateGuardianEffects020a871c(u8* self) {
    using namespace detail_020ad364p2;

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 oneF = readGuestF32(kConstOneAddr);

    if (readF32(self + 0xbe8u) > zeroF) {
        const f32 nextTimer = readF32(self + 0xbe8u) - getDeltaTimeFromTable(0xd8u);
        writeF32(self + 0xbe8u, nextTimer);
        if (nextTimer > zeroF) {
            return;
        }
        for (u32 i = 0u; i < 3u; ++i) {
            u8* slot = self + 0xb90u + i * 8u;
            releaseEffectSlot(slot);
            u8* effectMgr = readPtr(readPtr(self + 0x398u) + 0x44u);
            const u64 pair =
                callU64(0x03b91130u, effectMgr, readGuestPtr(kEffectSlotNamesAddr + i * 4u));
            writeU32(slot + 0x00u, static_cast<u32>(pair >> 32u));
            writeU32(slot + 0x04u, static_cast<u32>(pair & 0xffffffffu));
            u8* handle = readPtr(slot);
            if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
                u8* cur = readPtr(slot);
                if (cur != nullptr && readU32(cur + 0x0cu) == readU32(slot + 0x04u)) {
                    writeF32(cur + 0x58u, zeroF);
                    writeU16(cur + 0x54u, static_cast<u16>(readU16(cur + 0x54u) | 1u));
                    writeU16(cur + 0x56u, static_cast<u16>(readU16(cur + 0x56u) | 1u));
                }
            }
        }
        callVoid(0x03bb5d88u, offsetPtr(self, 0xbecu), zeroF);
        callVoid(0x03bb60c8u, offsetPtr(self, 0xbecu), oneF, readGuestF32(0x10013788u));
        writeU32(self + 0xc04u, readGuestU32(0x1049cd64u));
    }

    const f32 globalIntensity = readF32(readGuestPtr(kGlobalEffectMgrPtrAddr) + 0x20u);
    if ((readU32(self + 0xb7cu) & 0x08000000u) != 0u && globalIntensity > zeroF &&
        readU8(self + 0x97eu) == 0u) {
        callVoid(0x03bb5d88u, offsetPtr(self, 0xbecu), zeroF);
        callVoid(0x03bb60c8u, offsetPtr(self, 0xbecu), oneF, readGuestF32(kConstQuarterAddr));
        writeU32(self + 0xc04u, readGuestU32(0x1049cd68u));
    }

    f32 ratioA = (globalIntensity - readGuestF32(0x10013868u)) / readGuestF32(0x1001386cu);
    if (ratioA < zeroF) {
        ratioA = zeroF;
    } else if (ratioA > oneF) {
        ratioA = oneF;
    }
    const f32 curFade = readF32(self + 0xbecu);
    const f32 targetFade = readF32(self + 0xbf0u);
    f32 ratioB = oneF - ratioA;
    if (ratioA != zeroF && ratioB != zeroF) {
        const f32 origA = ratioA;
        ratioA = std::fmaf(-ratioB, ratioB, oneF);
        ratioB = std::fmaf(-origA, origA, oneF);
    }
    if (curFade != targetFade || curFade != zeroF) {
        ratioB *= curFade;
        ratioA *= curFade;
    }

    const u8* flagPtr = callPtr(readU32(readPtr(self + 0xe8u) + 0x42cu), self);
    const u32 flagByte = readU32(flagPtr) & 0xffu;
    const f32 dimScale = readGuestF32(0x10013454u);
    if (flagByte == 0u) {
        ratioA *= dimScale;
        ratioB *= dimScale;
        writeU32(self + 0xc1cu, readGuestU32(0x100134e0u));
    } else if (readF32(self + 0xc1cu) > zeroF) {
        const f32 nextDimTimer = readF32(self + 0xc1cu) - getDeltaTimeFromTable(0xd8u);
        writeF32(self + 0xc1cu, nextDimTimer);
        if (nextDimTimer > zeroF) {
            ratioB *= dimScale;
            ratioA *= dimScale;
        }
    }

    if (callU32(0x020a8700u, self) != 0u) {
        callVoid(0x03bb6048u, offsetPtr(self, 0xc44u));
        const f32 modFactor = readF32(self + 0xc44u);
        ratioB *= modFactor;
        ratioA *= modFactor;
    }

    u8* effectMgr = readPtr(readPtr(self + 0x398u) + 0x44u);
    if (readU8(self + 0x97eu) != 0u) {
        ratioB = zeroF;
        ratioA = zeroF;
    }
    if (effectMgr == nullptr) {
        return;
    }

    updateEffectSlotWeight(self + 0xb90u, effectMgr, kEffectSlotNamesAddr + 0x00u, ratioA, zeroF);
    updateEffectSlotWeight(self + 0xb98u, effectMgr, kEffectSlotNamesAddr + 0x04u, ratioB, zeroF);

    f32 slot2Weight = readF32(self + 0xbecu);
    if (slot2Weight > zeroF) {
        u8* slot2 = self + 0xba0u;
        u8* handle2 = readPtr(slot2);
        if (handle2 == nullptr || readU32(handle2 + 0x0cu) != readU32(slot2 + 0x04u)) {
            const u64 pair =
                callU64(0x03b91130u, effectMgr, readGuestPtr(kEffectSlotNamesAddr + 0x08u));
            writeU32(slot2 + 0x00u, static_cast<u32>(pair >> 32u));
            writeU32(slot2 + 0x04u, static_cast<u32>(pair & 0xffffffffu));
            handle2 = readPtr(slot2);
            slot2Weight = readF32(self + 0xbecu);
        }
        if (handle2 != nullptr && readU32(handle2 + 0x0cu) == readU32(slot2 + 0x04u)) {
            setEffectSlotWeight(handle2, slot2Weight, zeroF);
        }
    }

    const f32 speedMetric = callF32(0x02095f34u, offsetPtr(self, 0x7fcu));
    const f32 curveVal = evalCurve(kEffectCurveObjAddr, speedMetric / readGuestF32(0x10013470u));
    const u8* legA = readPtr(self + 0x9dcu);
    const u8* legB = readPtr(self + 0x9e0u);
    const f32 legSum = readF32(legA + 0x0cu) + readF32(legB + 0x0cu);
    const f32 legDenom = readF32(legB + 0x10u);
    const f32 legSpan =
        clampNonNegative(std::fmaf(legSum, readGuestF32(kConstHalfAddr), -legDenom), zeroF);
    f32 paramVal = std::fmaf(oneF, legSpan / legDenom, curveVal);
    if (paramVal > oneF) {
        paramVal = oneF;
    }

    setEffectSlotParam(self + 0xb90u, paramVal);
    setEffectSlotParam(self + 0xb98u, paramVal);
    callVoid(0x03bb6048u, offsetPtr(self, 0xbecu));

    const u32 curFlags = readU32(self + 0xb7cu);
    if (globalIntensity > zeroF) {
        writeU32(self + 0xb7cu, curFlags & 0xf7ffffffu);
    } else {
        writeU32(self + 0xb7cu, curFlags | 0x08000000u);
    }
}

} // namespace uking

BOTW_EXPORT(0x020a1eb4, &uking::canTriggerLegStep020a1eb4);
BOTW_EXPORT(0x02094658, &uking::constructGuardianBody02094658);
BOTW_EXPORT(0x020a871c, &uking::updateGuardianEffects020a871c);
