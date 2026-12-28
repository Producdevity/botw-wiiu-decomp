// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr u32 kUpVecAddr = 0x10549de8u;
constexpr u32 kQueryMaskVecAddr = 0x10549fecu;
[[maybe_unused]] constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;
[[maybe_unused]] constexpr u32 kVfrMgrPtrAddr = 0x1047c258u;
constexpr u32 kMaterialTablePtrAddr = 0x1047c6e0u;
constexpr u32 kActorTypeGuardAddr = 0x1048659cu;
constexpr u32 kActorTypeInfoAddr = 0x10487208u;
constexpr u32 kActorTypeVtableAddr = 0x10012fbcu;
constexpr u32 kContactIterVtableAddr = 0x102ccd20u;
constexpr u32 kCurveObjAddr = 0x1049cf5cu;
constexpr u32 kCurveVtableAddr = 0x1046c980u;

constexpr u32 kConstZeroAddr = 0x10012ad8u;
constexpr u32 kConstOneAddr = 0x1001344cu;
constexpr u32 kConstHalfAddr = 0x100134b8u;
constexpr u32 kConstThreeAddr = 0x100134c8u;
constexpr u32 kConstBiasDoubleAddr = 0x100135c8u;

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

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

inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<be<s32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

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

inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

inline u32 negateFloatBits(u32 bits) { return bits ^ 0x80000000u; }

inline f32 negateF32(f32 val) { return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u); }

inline f32 convertU32WithBias(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

inline f32 invSqrtActUnit020ad364(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-estSq, value, three) * halfEst;
}

inline void copyVec3Raw(u8* dst, const u8* src) {
    const u32 xBits = readU32(src + 0x00u);
    const u32 yBits = readU32(src + 0x04u);
    const u32 zBits = readU32(src + 0x08u);
    writeU32(dst + 0x00u, xBits);
    writeU32(dst + 0x04u, yBits);
    writeU32(dst + 0x08u, zBits);
}

inline void copyGuestVec3Raw(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

inline void readVec3RawFromStrided(u8* dst, const u8* src, u32 offX, u32 offY, u32 offZ) {
    writeU32(dst + 0x00u, readU32(src + offX));
    writeU32(dst + 0x04u, readU32(src + offY));
    writeU32(dst + 0x08u, readU32(src + offZ));
}

inline void writeVec3RawToStrided(u8* dst, u32 offX, u32 offY, u32 offZ, const u8* src) {
    writeU32(dst + offX, readU32(src + 0x00u));
    writeU32(dst + offY, readU32(src + 0x04u));
    writeU32(dst + offZ, readU32(src + 0x08u));
}

inline void negateVec3Raw(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, negateFloatBits(readU32(src + 0x00u)));
    writeU32(dst + 0x04u, negateFloatBits(readU32(src + 0x04u)));
    writeU32(dst + 0x08u, negateFloatBits(readU32(src + 0x08u)));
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

inline f32 lenSqYXZ(const u8* vec) {
    const f32 xVal = readF32(vec + 0x00u);
    const f32 yVal = readF32(vec + 0x04u);
    const f32 zVal = readF32(vec + 0x08u);
    return std::fmaf(zVal, zVal, std::fmaf(xVal, xVal, yVal * yVal));
}

inline void normalizeVec3YXZ(u8* vec, f32 zeroF, f32 halfF, f32 threeF) {
    const f32 sqLen = lenSqYXZ(vec);
    if (sqLen > zeroF) {
        const f32 inv = invSqrtActUnit020ad364(sqLen, halfF, threeF);
        scaleVec3(vec, vec, inv);
    }
}

inline u8* getActorParamEntry(const u8* actor, u32 index) {
    const u8* paramPack = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(paramPack + 0x244u);
    if (index < readU32(paramPack + 0x240u)) {
        entries += index * 4u;
    }
    return readPtr(entries);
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

inline void ensureActorTypeInfo() {
    if (readGuestU32(kActorTypeGuardAddr) == 0u) {
        writeGuestU32(kActorTypeGuardAddr, 1u);
        writeGuestU32(kActorTypeInfoAddr, kActorTypeVtableAddr);
    }
}

inline void addCollisionLayer(u8* querySub, u32 layer) {
    botw::GuestLocal<std::array<u8, 4>> layerBufA;
    botw::GuestLocal<std::array<u8, 4>> layerBufB;
    writeU32(layerBufA.ptr()->data(), layer);
    const u32 mask = callU32(0x0332ec0cu, layerBufA.ptr()->data());
    writeU32(layerBufB.ptr()->data(), layer);
    const u32 wordIdx = callU32(0x0332ebe4u, layerBufB.ptr()->data());
    const u32 wordOff = (wordIdx < 2u) ? (wordIdx * 4u) : 0u;
    writeU32(querySub + 0x0cu + wordOff, readU32(querySub + 0x0cu + wordOff) | mask);
    writeU32(querySub + 0x14u + wordOff, readU32(querySub + 0x14u + wordOff) & ~mask);
}

inline f32 computeUpdatedDepth(u8* footCtrl, const u8* bestHitPos, const u8* bestNormal,
                               f32 zeroF) {
    botw::GuestLocal<std::array<u8, 0x0c>> bodyPosA;
    botw::GuestLocal<std::array<u8, 0x0c>> bodyPosB;
    botw::GuestLocal<std::array<u8, 0x0c>> diff;
    u8* posAPtr = bodyPosA.ptr()->data();
    u8* posBPtr = bodyPosB.ptr()->data();
    u8* diffPtr = diff.ptr()->data();
    callVoid(0x034895d0u, posAPtr, readPtr(footCtrl));
    subVec3(diffPtr, posAPtr, bestHitPos);
    const f32 sideDot = dotVec3(diffPtr, bestNormal);
    callVoid(0x034895d0u, posBPtr, readPtr(footCtrl));
    const f32 dist = callF32(0x03c6fd44u, posBPtr, bestHitPos);
    const f32 baseDepth = readF32(footCtrl + 0x10u);
    const f32 nextDepth = (sideDot < zeroF) ? (baseDepth + dist) : (baseDepth - dist);
    return (nextDepth >= 0.0f) ? nextDepth : zeroF;
}

inline void writeFootBasisFromNormal(u8* footCtrl, const u8* hitPos, const u8* normal,
                                     u32 materialIdx, u32 surfaceType, f32 zeroF, f32 halfF,
                                     f32 threeF) {
    botw::GuestLocal<std::array<u8, 0x0c>> axisRef;
    botw::GuestLocal<std::array<u8, 0x0c>> sideVec;
    botw::GuestLocal<std::array<u8, 0x0c>> fwdVec;
    u8* axisRefPtr = axisRef.ptr()->data();
    u8* sidePtr = sideVec.ptr()->data();
    u8* fwdPtr = fwdVec.ptr()->data();

    writeVec3RawToStrided(footCtrl, 0xc8u, 0xd8u, 0xe8u, hitPos);
    readVec3RawFromStrided(axisRefPtr, footCtrl, 0x64u, 0x74u, 0x84u);
    writeVec3RawToStrided(footCtrl, 0xc0u, 0xd0u, 0xe0u, normal);
    writeU32(footCtrl + 0x104u, materialIdx);
    writeU32(footCtrl + 0x108u, surfaceType);
    callVoid(0x0247b984u, sidePtr, axisRefPtr, normal);
    normalizeVec3YXZ(sidePtr, zeroF, halfF, threeF);
    writeVec3RawToStrided(footCtrl, 0xc4u, 0xd4u, 0xe4u, sidePtr);
    callVoid(0x03c6fc8cu, normal, sidePtr, fwdPtr);
    writeVec3RawToStrided(footCtrl, 0xbcu, 0xccu, 0xdcu, fwdPtr);
}

inline f32 computeSuspensionForce(const u8* velA, const u8* velB, const u8* diffUnit,
                                  f32 springForce, f32 dtC0, f32 zeroF) {
    botw::GuestLocal<std::array<u8, 0x0c>> relVel;
    u8* relVelPtr = relVel.ptr()->data();
    subVec3(relVelPtr, velA, velB);

    const f32 dampScale = readGuestF32(0x100137f0u) * dtC0;
    const f32 minForce = readGuestF32(0x100137fcu) * dtC0;
    const f32 maxForce = readGuestF32(0x1001347cu) * dtC0;
    f32 clampedSpring = springForce;
    if (clampedSpring < dampScale) {
        clampedSpring = dampScale;
    } else if (clampedSpring >= 0.0f) {
        clampedSpring = zeroF;
    }
    const f32 proj = dotVec3(relVelPtr, diffUnit);
    const f32 dampCoeff = (proj >= 0.0f) ? readGuestF32(0x100137f4u) : readGuestF32(0x100137f8u);
    f32 dampForce = proj * dampCoeff;
    if (dampForce < minForce) {
        dampForce = minForce;
    } else if (dampForce > maxForce) {
        dampForce = maxForce;
    }
    return negateF32(clampedSpring + dampForce);
}

} // namespace

namespace uking {

void updateLegGroundContact02099578(u8* footCtrl) {
    u8* contactBody = readPtr(footCtrl);
    u8* contactInfo = readPtr(contactBody + 0x64u);
    callVoid(0x0209905cu, footCtrl);
    if (contactInfo == nullptr) {
        writeU8(footCtrl + 0x110u, 0u);
        return;
    }

    const u32 initialCount = readU32(contactInfo + 0x08u);
    if (initialCount == 0u) {
        callVoid(0x0209905cu, footCtrl);
        return;
    }
    botw::GuestLocal<std::array<u8, 0x18>> iterCheck;
    callVoid(0x034cefacu, iterCheck.ptr()->data(), contactInfo + 0x34u, initialCount);
    if (readU32(iterCheck.ptr()->data()) == readU32(iterCheck.ptr()->data() + 0x08u)) {
        callVoid(0x0209905cu, footCtrl);
        return;
    }

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    writeU8(footCtrl + 0x110u, 1u);

    botw::GuestLocal<std::array<u8, 0x0c>> bestHitPos;
    botw::GuestLocal<std::array<u8, 0x0c>> avgPos;
    botw::GuestLocal<std::array<u8, 0x0c>> bestNormal;
    botw::GuestLocal<std::array<u8, 0x0c>> maxNormalNeg;
    botw::GuestLocal<std::array<u8, 0x0c>> minNormalNeg;
    botw::GuestLocal<std::array<u8, 0x0c>> avgNormal;
    u8* bestHitPosPtr = bestHitPos.ptr()->data();
    u8* avgPosPtr = avgPos.ptr()->data();
    u8* bestNormalPtr = bestNormal.ptr()->data();
    u8* maxNegPtr = maxNormalNeg.ptr()->data();
    u8* minNegPtr = minNormalNeg.ptr()->data();
    u8* avgNormalPtr = avgNormal.ptr()->data();

    copyGuestVec3Raw(avgNormalPtr, kZeroVecAddr);
    copyGuestVec3Raw(avgPosPtr, kZeroVecAddr);
    copyGuestVec3Raw(minNegPtr, kZeroVecAddr);
    copyGuestVec3Raw(maxNegPtr, kZeroVecAddr);
    writeF32(bestHitPosPtr + 0x00u, zeroF);
    writeF32(bestHitPosPtr + 0x04u, readGuestF32(0x100135c0u));
    writeF32(bestHitPosPtr + 0x08u, zeroF);
    writeF32(bestNormalPtr + 0x00u, zeroF);
    writeF32(bestNormalPtr + 0x04u, zeroF);
    writeF32(bestNormalPtr + 0x08u, zeroF);

    ensureActorTypeInfo();
    u8* attachedActor = readPtr(footCtrl + 0x04u);
    if (attachedActor != nullptr) {
        callU32(readU32(readPtr(attachedActor + 0x0cu) + 0x14u), attachedActor,
                guestPtr(kActorTypeInfoAddr));
    }

    u32 groundCount = 0u;
    u32 hasWallHit = 0u;
    u32 hasValidContact = 0u;
    u32 wallMatIdx = 0u;
    u32 wallSurface = 0u;
    u32 groundSurface = 0u;
    botw::GuestLocal<std::array<u8, 4>> groundMatIdxLocal;
    botw::GuestLocal<std::array<u8, 4>> wallMatIdxLocal;
    writeU32(groundMatIdxLocal.ptr()->data(), 0u);
    writeU32(wallMatIdxLocal.ptr()->data(), 0u);

    botw::GuestLocal<std::array<u8, 0x18>> iter;
    botw::GuestLocal<std::array<u8, 0x18>> endIter;
    botw::GuestLocal<std::array<u8, 0x0c>> hitPosBuf;
    u8* iterPtr = iter.ptr()->data();
    u8* endIterPtr = endIter.ptr()->data();
    u8* hitPosBufPtr = hitPosBuf.ptr()->data();
    callVoid(0x034cefacu, iterPtr, contactInfo + 0x34u, readU32(contactInfo + 0x08u));
    callVoid(0x034cf0b4u, endIterPtr, contactInfo + 0x34u, readU32(contactInfo + 0x08u), 1u);

    while (readU32(iterPtr) != readU32(endIterPtr)) {
        u8* entry = guestPtr(readU32(guestPtr(readU32(iterPtr))));
        const u32 matWord = readU32(entry + 0x30u);
        const u32 matLow = matWord & 0x3fu;
        const u32 matSub = (matWord >> 6) & 0xfu;
        const bool isWall = (matLow == 8u && matSub != 4u) || matLow == 12u || matLow == 11u;

        if (isWall) {
            hasWallHit = 1u;
            callVoid(0x034cf17cu, iterPtr, hitPosBufPtr, 1u);
            entry = guestPtr(readU32(guestPtr(readU32(iterPtr))));
            const u32 wallWord = readU32(entry + 0x30u);
            wallMatIdx = wallWord & 0x3fu;
            writeU32(wallMatIdxLocal.ptr()->data(), wallMatIdx);
            wallSurface = callU32(0x0383a3a0u, readGuestPtr(kMaterialTablePtrAddr), wallMatIdx,
                                  (wallWord >> 6) & 0xfu);
            hasValidContact = 1u;
            if (readF32(hitPosBufPtr + 0x04u) > readF32(bestHitPosPtr + 0x04u)) {
                copyVec3Raw(bestHitPosPtr, hitPosBufPtr);
                entry = guestPtr(readU32(guestPtr(readU32(iterPtr))));
                negateVec3Raw(bestNormalPtr, entry + 0x14u);
            }
        } else if (callU32(0x03487148u, readPtr(entry + 0x04u)) != 3u) {
            callVoid(0x034cf17cu, iterPtr, hitPosBufPtr, 1u);
            entry = guestPtr(readU32(guestPtr(readU32(iterPtr))));
            const std::array<f32, 3> negNormal = {
                std::bit_cast<f32>(negateFloatBits(readU32(entry + 0x14u))),
                std::bit_cast<f32>(negateFloatBits(readU32(entry + 0x18u))),
                std::bit_cast<f32>(negateFloatBits(readU32(entry + 0x1cu))),
            };
            for (u32 axis = 0u; axis < 3u; ++axis) {
                const u32 off = axis * 4u;
                if (negNormal[axis] > zeroF) {
                    if (negNormal[axis] > readF32(maxNegPtr + off)) {
                        writeF32(maxNegPtr + off, negNormal[axis]);
                    }
                } else if (negNormal[axis] < readF32(minNegPtr + off)) {
                    writeF32(minNegPtr + off, negNormal[axis]);
                }
            }
            addVec3(avgPosPtr, avgPosPtr, hitPosBufPtr);
            groundCount += 1u;
            entry = guestPtr(readU32(guestPtr(readU32(iterPtr))));
            const u32 curWord = readU32(entry + 0x30u);
            const u32 curMatLow = curWord & 0x3fu;
            if (curMatLow != 33u && curMatLow != 0u) {
                writeU32(groundMatIdxLocal.ptr()->data(), curMatLow);
                hasValidContact = 1u;
                groundSurface = callU32(0x0383a3a0u, readGuestPtr(kMaterialTablePtrAddr), curMatLow,
                                        (curWord >> 6) & 0xfu);
            }
        }

        u32 curCursor = readU32(iterPtr);
        const u32 endSkip = readU32(iterPtr + 0x08u);
        do {
            curCursor += 4u;
            writeU32(iterPtr, curCursor);
            if (curCursor == endSkip) {
                break;
            }
        } while ((readU8(guestPtr(readU32(guestPtr(curCursor))) + 0x44u) & 1u) != 0u);
    }

    const f32 halfF = readGuestF32(kConstHalfAddr);
    const f32 threeF = readGuestF32(kConstThreeAddr);

    if (groundCount == 0u) {
        callVoid(0x0209905cu, footCtrl);
        if (hasWallHit == 0u) {
            writeF32(footCtrl + 0x10cu, zeroF);
            return;
        }
        const f32 depth = computeUpdatedDepth(footCtrl, bestHitPosPtr, bestNormalPtr, zeroF);
        writeF32(footCtrl + 0x10cu, depth);
        if (!(depth > zeroF)) {
            return;
        }
        callVoid(0x02099078u, footCtrl, footCtrl + 0xecu, footCtrl + 0xf8u, footCtrl + 0x5cu,
                 bestHitPosPtr);
        if (!(readF32(footCtrl + 0x10cu) > zeroF) || hasValidContact == 0u) {
            return;
        }
        writeFootBasisFromNormal(footCtrl, bestHitPosPtr, bestNormalPtr, wallMatIdx, wallSurface,
                                 zeroF, halfF, threeF);
        return;
    }

    const f32 invCount =
        readGuestF32(kConstOneAddr) / convertU32WithBias(groundCount, kConstBiasDoubleAddr);
    scaleVec3(avgPosPtr, avgPosPtr, invCount);
    addVec3(avgNormalPtr, maxNegPtr, minNegPtr);
    normalizeVec3YXZ(avgNormalPtr, zeroF, halfF, threeF);

    botw::GuestLocal<std::array<u8, 0x0c>> basisCol2;
    botw::GuestLocal<std::array<u8, 0x0c>> basisCol1;
    botw::GuestLocal<std::array<u8, 0x0c>> basisCol0;
    botw::GuestLocal<std::array<u8, 0x0c>> sideVec;
    botw::GuestLocal<std::array<u8, 0x0c>> fwdVec;
    botw::GuestLocal<std::array<u8, 0x0c>> rotDelta;
    botw::GuestLocal<std::array<u8, 0x30>> bodyMtx;
    u8* col2Ptr = basisCol2.ptr()->data();
    u8* col1Ptr = basisCol1.ptr()->data();
    u8* col0Ptr = basisCol0.ptr()->data();
    u8* sidePtr = sideVec.ptr()->data();
    u8* fwdPtr = fwdVec.ptr()->data();
    u8* rotDeltaPtr = rotDelta.ptr()->data();
    u8* bodyMtxPtr = bodyMtx.ptr()->data();

    readVec3RawFromStrided(col2Ptr, footCtrl, 0x68u, 0x78u, 0x88u);
    readVec3RawFromStrided(col1Ptr, footCtrl, 0x64u, 0x74u, 0x84u);
    readVec3RawFromStrided(col0Ptr, footCtrl, 0x5cu, 0x6cu, 0x7cu);

    callVoid(0x03c6fc8cu, col0Ptr, avgNormalPtr, sidePtr);
    normalizeVec3YXZ(sidePtr, zeroF, halfF, threeF);

    callVoid(0x03488a84u, bodyMtxPtr, readPtr(footCtrl));
    callVoid(0x03488a84u, bodyMtxPtr, readPtr(footCtrl));
    botw::GuestLocal<std::array<u8, 0x0c>> bodyAxisX;
    botw::GuestLocal<std::array<u8, 0x0c>> bodyAxisZ;
    readVec3RawFromStrided(bodyAxisX.ptr()->data(), bodyMtxPtr, 0x00u, 0x10u, 0x20u);
    readVec3RawFromStrided(bodyAxisZ.ptr()->data(), bodyMtxPtr, 0x08u, 0x18u, 0x28u);
    const f32 absDotX = std::fabs(dotVec3(bodyAxisX.ptr()->data(), avgNormalPtr));
    const f32 absDotZ = std::fabs(dotVec3(bodyAxisZ.ptr()->data(), avgNormalPtr));
    if (absDotX > absDotZ && absDotX > readGuestF32(0x100135d0u)) {
        copyVec3Raw(sidePtr, col2Ptr);
        writeU8(footCtrl + 0x111u, 1u);
    }

    callVoid(0x03c6fc8cu, avgNormalPtr, sidePtr, fwdPtr);
    normalizeVec3YXZ(fwdPtr, zeroF, halfF, threeF);
    writeVec3RawToStrided(footCtrl, 0xbcu, 0xccu, 0xdcu, fwdPtr);
    writeVec3RawToStrided(footCtrl, 0xc0u, 0xd0u, 0xe0u, avgNormalPtr);
    writeVec3RawToStrided(footCtrl, 0xc4u, 0xd4u, 0xe4u, sidePtr);
    writeVec3RawToStrided(footCtrl, 0xc8u, 0xd8u, 0xe8u, avgPosPtr);

    callVoid(0x02099078u, footCtrl, footCtrl + 0xecu, footCtrl + 0xf8u, footCtrl + 0x5cu,
             avgPosPtr);
    subVec3(rotDeltaPtr, avgPosPtr, footCtrl + 0xecu);
    callVoid(0x0247b984u, rotDeltaPtr, rotDeltaPtr, col0Ptr);
    addVec3(avgPosPtr, footCtrl + 0xecu, rotDeltaPtr);

    if (hasWallHit != 0u) {
        const f32 depth = computeUpdatedDepth(footCtrl, bestHitPosPtr, bestNormalPtr, zeroF);
        writeF32(footCtrl + 0x10cu, depth);
        if (depth > zeroF) {
            callVoid(0x02099078u, footCtrl, footCtrl + 0xecu, footCtrl + 0xf8u, footCtrl + 0x5cu,
                     bestHitPosPtr);
        }
    } else {
        writeF32(footCtrl + 0x10cu, zeroF);
    }

    if (hasValidContact == 0u) {
        return;
    }

    if (hasWallHit != 0u && readF32(footCtrl + 0x10cu) > zeroF) {
        writeFootBasisFromNormal(footCtrl, bestHitPosPtr, bestNormalPtr,
                                 readU32(wallMatIdxLocal.ptr()->data()), wallSurface, zeroF, halfF,
                                 threeF);
        return;
    }

    writeU32(footCtrl + 0x104u, readU32(groundMatIdxLocal.ptr()->data()));
    writeU32(footCtrl + 0x108u, groundSurface);
}

void updateLegDrive02098364(u8* legCtrl, u8* targetBody, u32 useSecondary, u32 allowPrimary,
                            u32 lockFlag, f32 inputScale) {
    writePtr(legCtrl + 0x118u, targetBody);
    callVoid(0x02097df4u, legCtrl);

    u8* subCtrl = readPtr(legCtrl + 0x08u);
    if (readU8(legCtrl + 0x129u) == 0u) {
        if (subCtrl != nullptr && readU8(legCtrl + 0x12bu) != 0u) {
            writeU8(subCtrl + 0x17bu, 0u);
        }
        return;
    }

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    f32 driveForce = zeroF;
    if ((subCtrl != nullptr && readU8(legCtrl + 0x12bu) != 0u) || readU8(legCtrl + 0x112u) != 0u ||
        lockFlag != 0u) {
        driveForce = callF32(0x02095f14u, subCtrl);
    }

    f32 scaledForce = readGuestF32(0x100135e8u) * inputScale;
    if (!(readF32(legCtrl + 0x2cu) < zeroF)) {
        const f32 angleMetric = callF32(0x020982e4u, legCtrl);
        if (angleMetric * readGuestF32(0x10013554u) < readGuestF32(0x1001349cu)) {
            botw::GuestLocal<std::array<u8, 0x0c>> legDir;
            botw::GuestLocal<std::array<u8, 0x0c>> horizDir;
            botw::GuestLocal<std::array<u8, 0x0c>> crossTilt;
            u8* legDirPtr = legDir.ptr()->data();
            u8* horizDirPtr = horizDir.ptr()->data();
            u8* crossTiltPtr = crossTilt.ptr()->data();
            readVec3RawFromStrided(legDirPtr, legCtrl, 0x1cu, 0x2cu, 0x3cu);
            writeU32(horizDirPtr + 0x00u, readU32(legCtrl + 0x1cu));
            writeF32(horizDirPtr + 0x04u, zeroF);
            writeU32(horizDirPtr + 0x08u, readU32(legCtrl + 0x3cu));
            const f32 dotTilt = dotVec3(legDirPtr, horizDirPtr);
            callVoid(0x03c6fc8cu, legDirPtr, horizDirPtr, crossTiltPtr);
            f32 tiltAngle = callF32(0x02022574u, callF32(0x03c6fcf0u, crossTiltPtr), dotTilt);
            const f32 maxTilt = readGuestF32(0x100135ecu);
            if (tiltAngle > maxTilt) {
                tiltAngle = maxTilt;
            }
            const f32 ratio = tiltAngle / maxTilt;
            const u8 curveIdx = readGuestU8(kCurveObjAddr + 0x08u);
            const u32 curveFn = readGuestU32(kCurveVtableAddr + static_cast<u32>(curveIdx) * 4u);
            const u32 curveArg = readGuestU32(kCurveObjAddr + 0x04u);
            scaledForce *= callF32(curveFn, guestPtr(kCurveObjAddr + 0x08u), curveArg, ratio);
        }
    }

    subCtrl = readPtr(legCtrl + 0x08u);
    if (subCtrl != nullptr && readU8(legCtrl + 0x12bu) != 0u) {
        scaledForce += callF32(0x02095fe0u, subCtrl);
    }

    botw::GuestLocal<std::array<u8, 0x0c>> bodyVel;
    botw::GuestLocal<std::array<u8, 0x0c>> legBase;
    botw::GuestLocal<std::array<u8, 0x0c>> dirVec;
    botw::GuestLocal<std::array<u8, 0x0c>> negScaled;
    botw::GuestLocal<std::array<u8, 0x0c>> crossUp;
    u8* bodyVelPtr = bodyVel.ptr()->data();
    u8* legBasePtr = legBase.ptr()->data();
    u8* dirVecPtr = dirVec.ptr()->data();
    u8* negScaledPtr = negScaled.ptr()->data();
    u8* crossUpPtr = crossUp.ptr()->data();

    copyGuestVec3Raw(dirVecPtr, kZeroVecAddr);
    callVoid(0x03488b40u, bodyVelPtr, readPtr(legCtrl));
    readVec3RawFromStrided(legBasePtr, legCtrl, 0x18u, 0x28u, 0x38u);
    callVoid(0x0247b984u, dirVecPtr, bodyVelPtr, legBasePtr);

    const f32 halfF = readGuestF32(kConstHalfAddr);
    const f32 threeF = readGuestF32(kConstThreeAddr);
    if (callF32(0x03c6fcf0u, dirVecPtr) > readGuestF32(kConstOneAddr)) {
        normalizeVec3YXZ(dirVecPtr, zeroF, halfF, threeF);
    }
    negateVec3Raw(negScaledPtr, dirVecPtr);
    scaleVec3(negScaledPtr, negScaledPtr, scaledForce);

    const f32 dotUp = dotVec3(legBasePtr, guestPtr(kUpVecAddr));
    callVoid(0x03c6fc8cu, legBasePtr, guestPtr(kUpVecAddr), crossUpPtr);
    const f32 angleDeg =
        callF32(0x02022574u, callF32(0x03c6fcf0u, crossUpPtr), dotUp) * readGuestF32(0x100135dcu);

    u8* owner = readPtr(legCtrl + 0x180u);
    u8* paramEntry = getActorParamEntry(owner, 0x4eu);
    if (readU8(legCtrl + 0x12bu) != 0u && readF32(readPtr(legCtrl + 0x08u) + 0x48u) > zeroF &&
        lockFlag == 0u) {
        const f32 minAngle = readF32(paramEntry + 0x14cu);
        if (angleDeg > minAngle) {
            const f32 baseAngle = readGuestF32(0x100135e4u);
            const f32 angleNum = angleDeg - baseAngle;
            const f32 angleDen = minAngle - baseAngle;
            const f32 maxForce = readF32(paramEntry + 0x15cu);
            f32 forceLimit = (maxForce * angleNum) / angleDen;
            if (forceLimit < zeroF) {
                forceLimit = zeroF;
            } else if (forceLimit > maxForce) {
                forceLimit = maxForce;
            }
            if (readU8(legCtrl + 0x12cu) != 0u) {
                forceLimit *= readGuestF32(0x10013504u);
            }
            if (driveForce > forceLimit) {
                const f32 clampHi = (readF32(paramEntry + 0x16cu) * angleNum) / angleDen;
                if (driveForce < zeroF) {
                    driveForce = zeroF;
                } else if (driveForce > clampHi) {
                    driveForce = clampHi;
                }
                writeU8(legCtrl + 0x12cu, 1u);
            } else {
                writeU8(legCtrl + 0x12cu, 0u);
            }
        } else {
            botw::GuestLocal<std::array<u8, 0x0c>> legDirCheck;
            readVec3RawFromStrided(legDirCheck.ptr()->data(), legCtrl, 0x1cu, 0x2cu, 0x3cu);
            const f32 velDot = dotVec3(legCtrl + 0x50u, legDirCheck.ptr()->data());
            f32 velLen = callF32(0x03c6fcf0u, legCtrl + 0x50u);
            if (!(velDot > zeroF)) {
                velLen = negateF32(velLen);
            }
            const f32 velMetric = velLen * readGuestF32(0x10013554u);
            if (velMetric < readF32(getActorParamEntry(owner, 0x4eu) + 0x23cu)) {
                f32 threshold = readF32(getActorParamEntry(owner, 0x4eu) + 0x24cu);
                if (readU8(legCtrl + 0x12cu) != 0u) {
                    threshold *= readGuestF32(0x10013504u);
                }
                if (driveForce > threshold) {
                    f32 timer = readF32(legCtrl + 0x170u);
                    if (!(timer > readF32(getActorParamEntry(owner, 0x4eu) + 0x25cu))) {
                        timer += getDeltaTimeFromTable(0xd8u);
                        writeF32(legCtrl + 0x170u, timer);
                    }
                    const u8 flagVal =
                        (timer > readF32(getActorParamEntry(owner, 0x4eu) + 0x25cu)) ? 1u : 0u;
                    writeU8(legCtrl + 0x12cu, flagVal);
                } else {
                    writeF32(legCtrl + 0x170u, zeroF);
                    writeU8(legCtrl + 0x12cu, 0u);
                }
            } else {
                writeF32(legCtrl + 0x170u, zeroF);
                writeU8(legCtrl + 0x12cu, 0u);
            }
        }
        subCtrl = readPtr(legCtrl + 0x08u);
        if (subCtrl != nullptr && readU8(legCtrl + 0x12bu) != 0u) {
            writeU8(subCtrl + 0x17bu, readU8(legCtrl + 0x12cu));
        }
    } else {
        writeF32(legCtrl + 0x170u, zeroF);
        writeU8(legCtrl + 0x12cu, 0u);
        subCtrl = readPtr(legCtrl + 0x08u);
        if (subCtrl != nullptr && readU8(legCtrl + 0x12bu) != 0u) {
            writeU8(subCtrl + 0x17bu, 0u);
        }
    }

    botw::GuestLocal<std::array<u8, 0x0c>> pushAxis;
    botw::GuestLocal<std::array<u8, 0x0c>> applyPos;
    botw::GuestLocal<std::array<u8, 0x0c>> pushImpulse;
    botw::GuestLocal<std::array<u8, 0x0c>> pushCopy;
    botw::GuestLocal<std::array<u8, 0x0c>> totalImpulse;
    u8* pushAxisPtr = pushAxis.ptr()->data();
    u8* applyPosPtr = applyPos.ptr()->data();
    u8* pushImpulsePtr = pushImpulse.ptr()->data();
    u8* pushCopyPtr = pushCopy.ptr()->data();
    u8* totalImpulsePtr = totalImpulse.ptr()->data();

    copyVec3Raw(pushAxisPtr, legCtrl + 0x44u);
    readVec3RawFromStrided(applyPosPtr, legCtrl, 0x20u, 0x30u, 0x40u);
    if (lockFlag != 0u && readF32(pushAxisPtr + 0x04u) < zeroF) {
        writeF32(pushAxisPtr + 0x04u, zeroF);
        const f32 xVal = readF32(pushAxisPtr + 0x00u);
        const f32 zVal = readF32(pushAxisPtr + 0x08u);
        const f32 horizSq = std::fmaf(xVal, xVal, zVal * zVal);
        if (horizSq > zeroF) {
            const f32 inv = invSqrtActUnit020ad364(horizSq, halfF, threeF);
            scaleVec3(pushAxisPtr, pushAxisPtr, inv);
        }
    }

    scaleVec3(pushImpulsePtr, pushAxisPtr, driveForce);
    writeF32(applyPosPtr + 0x04u, readF32(applyPosPtr + 0x04u) + readGuestF32(0x100134acu));

    owner = readPtr(legCtrl + 0x180u);
    if ((readU32(owner + 0xb7cu) & 0x400u) != 0u) {
        copyVec3Raw(pushCopyPtr, pushImpulsePtr);
        callVoid(0x0247b984u, pushImpulsePtr, pushCopyPtr, owner + 0xa94u);
    }
    addVec3(totalImpulsePtr, pushImpulsePtr, negScaledPtr);
    scaleVec3(totalImpulsePtr, totalImpulsePtr, getDeltaTimeFromTable(0xc0u));
    callVoid(0x0348c8fcu, readPtr(legCtrl), totalImpulsePtr, applyPosPtr);

    botw::GuestLocal<std::array<u8, 0x0c>> anchorA;
    botw::GuestLocal<std::array<u8, 0x0c>> anchorB;
    botw::GuestLocal<std::array<u8, 0x30>> mtxA;
    botw::GuestLocal<std::array<u8, 0x30>> mtxB;
    botw::GuestLocal<std::array<u8, 0x40>> scratchOut;
    u8* anchorAPtr = anchorA.ptr()->data();
    u8* anchorBPtr = anchorB.ptr()->data();
    u8* mtxAPtr = mtxA.ptr()->data();
    u8* mtxBPtr = mtxB.ptr()->data();
    u8* scratchPtr = scratchOut.ptr()->data();

    readVec3RawFromStrided(anchorAPtr, legCtrl, 0x144u, 0x150u, 0x15cu);
    readVec3RawFromStrided(anchorBPtr, legCtrl, 0x13cu, 0x148u, 0x154u);

    u8* primaryConstraint = readPtr(legCtrl + 0x130u);
    u8* secondaryConstraint = readPtr(legCtrl + 0x134u);
    if (targetBody == nullptr || callU32(0x03487148u, targetBody) == 5u ||
        readU32(targetBody + 0x7cu) == 5u) {
        if ((readU16(primaryConstraint + 0x24u) & 1u) != 0u) {
            callVoid(0x03458474u, primaryConstraint);
        }
        if ((readU16(secondaryConstraint + 0x24u) & 1u) != 0u) {
            callVoid(0x03458474u, secondaryConstraint);
        }
        return;
    }

    if (allowPrimary != 0u) {
        callVoid(0x03458b08u, primaryConstraint, readPtr(legCtrl), targetBody);
        callVoid(0x03488a84u, mtxAPtr, readPtr(legCtrl));
        callVoid(0x03488a84u, mtxBPtr, targetBody);
        callVoid(0x0345f45cu, primaryConstraint, mtxAPtr, mtxBPtr, scratchPtr, anchorAPtr,
                 anchorBPtr);
    }

    f32 dampScale = readGuestF32(0x100135f0u);
    callVoid(0x02098354u, legCtrl, dampScale * readF32(legCtrl + 0x160u));
    if ((readU16(primaryConstraint + 0x24u) & 1u) == 0u) {
        callVoid(0x034583fcu, primaryConstraint);
    }

    bool enableSecondary = (useSecondary != 0u);
    if (!enableSecondary && readU8(legCtrl + 0x113u) != 0u &&
        readF32(readPtr(legCtrl + 0x180u) + 0x844u) < readGuestF32(0x100135f4u)) {
        dampScale = readGuestF32(0x100135f8u);
        enableSecondary = true;
    }

    if (enableSecondary) {
        callVoid(0x03458b08u, secondaryConstraint, readPtr(legCtrl), targetBody);
        callVoid(0x03488a84u, mtxAPtr, readPtr(legCtrl));
        callVoid(0x03488a84u, mtxBPtr, targetBody);
        callVoid(0x0345f45cu, secondaryConstraint, mtxAPtr, mtxBPtr, scratchPtr, anchorBPtr,
                 anchorAPtr);
        callVoid(0x0345f530u, secondaryConstraint, dampScale);
        if ((readU16(secondaryConstraint + 0x24u) & 1u) == 0u) {
            callVoid(0x034583fcu, secondaryConstraint);
        }
    } else if ((readU16(secondaryConstraint + 0x24u) & 1u) != 0u) {
        callVoid(0x03458474u, secondaryConstraint);
    }
}

void updateGuardianStance020a5a80(u8* self) {
    const f32 pitch = readF32(self + 0x7ecu);
    const bool isTilted =
        (pitch > readGuestF32(0x100134d8u)) || (pitch < readGuestF32(0x10013838u));
    const bool isSteep =
        (readF32(self + 0xa38u) > readGuestF32(0x100134b4u)) && (pitch < readGuestF32(0x1001383cu));

    const u32 stanceFlags = readU32(self + 0xb7cu);
    if (isSteep) {
        writeU32(self + 0xb7cu, stanceFlags | 0x20u);
    } else {
        writeU32(self + 0xb7cu, stanceFlags & ~0x20u);
    }

    u8* legB = readPtr(self + 0x9e0u);
    botw::GuestLocal<std::array<u8, 0x0c>> legBCol;
    botw::GuestLocal<std::array<u8, 0x0c>> legBHoriz;
    botw::GuestLocal<std::array<u8, 0x0c>> legBDir;
    botw::GuestLocal<std::array<u8, 0x0c>> crossOut;
    u8* legBColPtr = legBCol.ptr()->data();
    u8* legBHorizPtr = legBHoriz.ptr()->data();
    u8* legBDirPtr = legBDir.ptr()->data();
    u8* crossOutPtr = crossOut.ptr()->data();

    readVec3RawFromStrided(legBColPtr, legB, 0x18u, 0x28u, 0x38u);
    const f32 degScale = readGuestF32(0x100135dcu);
    const f32 zeroF = readGuestF32(kConstZeroAddr);

    const f32 dotUp = dotVec3(legBColPtr, guestPtr(kUpVecAddr));
    callVoid(0x03c6fc8cu, legBColPtr, guestPtr(kUpVecAddr), crossOutPtr);
    const f32 legBAngle = callF32(0x02022574u, callF32(0x03c6fcf0u, crossOutPtr), dotUp) * degScale;

    const f32 baseLimit = readF32(getActorParamEntry(self, 0x4eu) + 0x9cu);
    bool canRecover = false;
    if (legBAngle < baseLimit) {
        legB = readPtr(self + 0x9e0u);
        if (readU8(legB + 0x129u) != 0u) {
            u8* legA = readPtr(self + 0x9dcu);
            if (readU8(legA + 0x129u) != 0u && callF32(0x020956f0u, self + 0x7fcu) > zeroF &&
                readF32(self + 0xa3cu) == zeroF && (readU32(self + 0xb7cu) & 0x20000u) == 0u) {
                canRecover = true;
            }
        }
    } else {
        legB = readPtr(self + 0x9e0u);
        writeU32(legBHorizPtr + 0x00u, readU32(legBColPtr + 0x00u));
        writeF32(legBHorizPtr + 0x04u, zeroF);
        writeU32(legBHorizPtr + 0x08u, readU32(legBColPtr + 0x08u));
        readVec3RawFromStrided(legBDirPtr, legB, 0x1cu, 0x2cu, 0x3cu);
        const f32 dotHoriz = dotVec3(legBDirPtr, legBHorizPtr);
        callVoid(0x03c6fc8cu, legBDirPtr, legBHorizPtr, crossOutPtr);
        const f32 horizAngle =
            callF32(0x02022574u, callF32(0x03c6fcf0u, crossOutPtr), dotHoriz) * degScale;

        const f32 loBound = readGuestF32(0x100135e0u);
        const f32 hiBound = readGuestF32(0x100135e4u);
        f32 threshold = 0.0f;
        if (horizAngle < loBound) {
            threshold = readF32(getActorParamEntry(self, 0x4eu) + 0x9cu);
        } else if (horizAngle < hiBound) {
            const f32 blend = readGuestF32(0x1001349cu) - (horizAngle / loBound);
            const f32 limitLo = readF32(getActorParamEntry(self, 0x4eu) + 0x9cu);
            const f32 limitHi = readF32(getActorParamEntry(self, 0x4eu) + 0xacu);
            threshold = std::fmaf(blend, limitLo, (readGuestF32(kConstOneAddr) - blend) * limitHi);
        } else {
            threshold = readF32(getActorParamEntry(self, 0x4eu) + 0xacu);
        }

        const f32 dotUp2 = dotVec3(legBColPtr, guestPtr(kUpVecAddr));
        callVoid(0x03c6fc8cu, legBColPtr, guestPtr(kUpVecAddr), crossOutPtr);
        const f32 checkAngle =
            callF32(0x02022574u, callF32(0x03c6fcf0u, crossOutPtr), dotUp2) * degScale;
        const bool angleOk = checkAngle < threshold;
        legB = readPtr(self + 0x9e0u);
        if (readU8(legB + 0x129u) != 0u) {
            u8* legA = readPtr(self + 0x9dcu);
            if (readU8(legA + 0x129u) != 0u && angleOk &&
                callF32(0x020956f0u, self + 0x7fcu) > zeroF && readF32(self + 0xa3cu) == zeroF &&
                (readU32(self + 0xb7cu) & 0x20000u) == 0u) {
                canRecover = true;
            }
        }
    }

    const u32 curState = readU32(self + 0xb0cu);
    if (curState == 0u) {
        if (isSteep && canRecover) {
            if ((readU32(self + 0xb7cu) & 0x04u) != 0u) {
                callVoid(0x020a4c68u, self);
            }
        } else if (isTilted) {
            writeU32(self + 0xb0cu, 1u);
        }
    } else if (curState == 1u) {
        u8* legA = readPtr(self + 0x9dcu);
        if ((readU8(legA + 0x129u) != 0u || readU8(legB + 0x129u) != 0u) && canRecover) {
            if (!isTilted) {
                writeU32(self + 0xb0cu, 1u);
            } else if (isSteep && (readU32(self + 0xb7cu) & 0x04u) != 0u) {
                callVoid(0x020a4c68u, self);
            }
        }
    } else if (curState == 2u) {
        if ((readU32(self + 0xb7cu) & 0x80000u) != 0u) {
            writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xdcu));
        }
        if (readU8(legB + 0x129u) != 0u) {
            writeF32(self + 0xa80u, readF32(self + 0xa80u) - getDeltaTimeFromTable(0xd8u));
        }
        const f32 remainTime = readF32(self + 0xa80u);
        const f32 fullTime = readF32(getActorParamEntry(self, 0x4eu) + 0xdcu);
        if ((fullTime - remainTime) < readF32(getActorParamEntry(self, 0x4eu) + 0xfcu)) {
            botw::GuestLocal<std::array<u8, 0x30>> bodyMtx;
            u8* mtxPtr = bodyMtx.ptr()->data();
            callVoid(0x03488a84u, mtxPtr, readPtr(self + 0x7f4u));
            if (readF32(mtxPtr + 0x18u) > zeroF && readU8(readPtr(self + 0x9dcu) + 0x129u) == 0u &&
                readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u) {
                callVoid(0x03488a84u, mtxPtr, readPtr(self + 0x7f4u));
                botw::GuestLocal<std::array<u8, 0x0c>> pushVec;
                u8* pushPtr = pushVec.ptr()->data();
                readVec3RawFromStrided(pushPtr, mtxPtr, 0x00u, 0x10u, 0x20u);
                scaleVec3(pushPtr, pushPtr, readF32(getActorParamEntry(self, 0x4eu) + 0xecu));
                if (readU8(readPtr(self + 0x9e0u) + 0x129u) == 0u) {
                    scaleVec3(pushPtr, pushPtr, readGuestF32(kConstHalfAddr));
                }
                callVoid(0x0247bb38u, readPtr(self + 0x7f4u), pushPtr);
            }
        }
        if (!isSteep) {
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 0x40u);
        }
        if (readF32(self + 0xa80u) < zeroF) {
            if (isTilted) {
                writeU32(self + 0xb0cu, ((readU32(self + 0xb7cu) & 0x40u) != 0u) ? 1u : 3u);
            } else {
                writeU32(self + 0xb0cu, 0u);
            }
        }
    } else if (curState == 3u) {
        if ((readU32(self + 0xb7cu) & 0x80000u) != 0u) {
            writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xdcu));
            writeU32(self + 0xb0cu, 2u);
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x40u);
        } else if ((readU8(readPtr(self + 0x9dcu) + 0x129u) != 0u || readU8(legB + 0x129u) != 0u) &&
                   !isTilted) {
            writeU32(self + 0xb0cu, 1u);
        }
    } else if (curState == 6u) {
        if (isSteep && (readU32(self + 0xb7cu) & 0x04u) != 0u && readF32(self + 0xa3cu) == zeroF) {
            writeF32(self + 0xa80u, readF32(self + 0xa80u) - getDeltaTimeFromTable(0xd8u));
            if (readU8(readPtr(self + 0x9e0u) + 0x129u) == 0u) {
                writeF32(self + 0xa84u, readF32(self + 0xa84u) - getDeltaTimeFromTable(0xd8u));
            } else {
                writeU32(self + 0xa84u, readU32(getActorParamEntry(self, 0x4eu) + 0xccu));
            }
            if (readF32(self + 0xa80u) < zeroF || readF32(self + 0xa84u) < zeroF) {
                writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xdcu));
                writeU32(self + 0xb0cu, 2u);
                writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x40u);
            }
        } else {
            writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xdcu));
            writeU32(self + 0xb0cu, 2u);
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x40u);
        }
    } else if (curState == 7u) {
        if (readU8(readPtr(self + 0x9dcu) + 0x129u) != 0u || readU8(legB + 0x129u) != 0u) {
            writeU32(self + 0xa80u, readU32(getActorParamEntry(self, 0x4eu) + 0xdcu));
            writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x40u);
            writeU32(self + 0xb0cu, 2u);
        }
    }

    const u32 postState = readU32(self + 0xb0cu);
    if (postState == 1u || postState == 3u) {
        callVoid(0x020a5068u, self);
    } else if (postState == 2u) {
        if (readU8(readPtr(self + 0x9dcu) + 0x129u) == 0u &&
            readU8(readPtr(self + 0x9e0u) + 0x129u) == 0u) {
            callVoid(0x020a5068u, self);
        } else {
            callVoid(0x020a4d38u, self);
        }
    } else if (postState == 5u || postState == 6u) {
        callVoid(0x020a54d4u, self);
    } else {
        callVoid(0x020a4d38u, self);
    }

    const u32 activeCond =
        (readU32(self + 0xb0cu) == 6u && readF32(self + 0x9fcu) == readGuestF32(0x10013830u)) ? 1u
                                                                                              : 0u;
    callVoid(0x0247b7e4u, self + 0xa88u, activeCond);
    callVoid(0x02096190u, self + 0x7fcu, (readF32(self + 0xa88u) > zeroF) ? 1u : 0u);
}

void updateDualLegSuspension020a37c4(u8* self) {
    const u32 stateFlags = readU32(self + 0xb7cu);
    if ((stateFlags & 0x80u) == 0u) {
        writeU32(self + 0xb7cu, stateFlags | 0x80u);
        return;
    }

    const f32 dtD8 = getDeltaTimeFromTable(0xd8u);
    const f32 dtC0 = getDeltaTimeFromTable(0xc0u);

    const u32 initFlags = readU32(self + 0xb78u);
    if ((initFlags & 0x400u) != 0u) {
        u8* jointA = readPtr(self + 0x9e4u);
        callVoid(0x034583fcu, jointA);
        callVoid(0x03458b08u, jointA, readPtr(self + 0x7f4u), readPtr(readPtr(self + 0x9dcu)));
        u8* jointB = readPtr(self + 0x9e8u);
        callVoid(0x034583fcu, jointB);
        callVoid(0x03458b08u, jointB, readPtr(self + 0x7f4u), readPtr(readPtr(self + 0x9e0u)));
        writeU32(self + 0xb78u, initFlags & ~0x400u);
    }

    const f32 oneF = readGuestF32(kConstOneAddr);
    f32 stiffness = readGuestF32(0x10013610u);
    if (dtC0 < oneF && (readU32(readPtr(self + 0x1018u)) & 0xffu) == 0u) {
        stiffness = readGuestF32(0x10013474u);
    }
    callVoid(0x0345b4d0u, readPtr(readPtr(self + 0x9e4u) + 0x08u), stiffness);
    callVoid(0x0345b4d0u, readPtr(readPtr(self + 0x9e8u) + 0x08u), stiffness);

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 halfF = readGuestF32(kConstHalfAddr);
    const f32 threeF = readGuestF32(kConstThreeAddr);
    const f32 invDt = oneF / dtD8;

    botw::GuestLocal<std::array<u8, 0x0c>> anchorA;
    botw::GuestLocal<std::array<u8, 0x0c>> anchorB;
    botw::GuestLocal<std::array<u8, 0x0c>> velA;
    botw::GuestLocal<std::array<u8, 0x0c>> velB;
    botw::GuestLocal<std::array<u8, 0x0c>> diffVec;
    botw::GuestLocal<std::array<u8, 0x0c>> impulsePos;
    botw::GuestLocal<std::array<u8, 0x0c>> impulseNeg;
    u8* anchorAPtr = anchorA.ptr()->data();
    u8* anchorBPtr = anchorB.ptr()->data();
    u8* velAPtr = velA.ptr()->data();
    u8* velBPtr = velB.ptr()->data();
    u8* diffPtr = diffVec.ptr()->data();
    u8* impPosPtr = impulsePos.ptr()->data();
    u8* impNegPtr = impulseNeg.ptr()->data();

    callVoid(0x0209cde4u, self, anchorAPtr, anchorBPtr);
    subVec3(velAPtr, anchorAPtr, self + 0xa00u);
    scaleVec3(velAPtr, velAPtr, invDt);
    subVec3(velBPtr, anchorBPtr, self + 0xa0cu);
    scaleVec3(velBPtr, velBPtr, invDt);
    copyVec3Raw(self + 0xa00u, anchorAPtr);
    copyVec3Raw(self + 0xa0cu, anchorBPtr);
    subVec3(diffPtr, anchorAPtr, anchorBPtr);

    const f32 distA = callF32(0x03c6fcf0u, diffPtr);
    writeF32(self + 0xa30u, distA);
    normalizeVec3YXZ(diffPtr, zeroF, halfF, threeF);
    const f32 springForceA =
        (readGuestF32(0x100137e8u) * (distA - readGuestF32(0x100137ecu))) * dtC0;
    const f32 impMagA =
        computeSuspensionForce(velAPtr, velBPtr, diffPtr, springForceA, dtC0, zeroF);
    scaleVec3(impPosPtr, diffPtr, impMagA);
    negateVec3Raw(impNegPtr, impPosPtr);
    callVoid(0x0348c8fcu, readPtr(readPtr(self + 0x9dcu)), impNegPtr, anchorBPtr);
    callVoid(0x0348c8fcu, readPtr(self + 0x7f4u), impPosPtr, anchorAPtr);

    callVoid(0x0209d1e8u, self, anchorAPtr, anchorBPtr);
    subVec3(velAPtr, anchorAPtr, self + 0xa18u);
    scaleVec3(velAPtr, velAPtr, invDt);
    subVec3(velBPtr, anchorBPtr, self + 0xa24u);
    scaleVec3(velBPtr, velBPtr, invDt);
    copyVec3Raw(self + 0xa18u, anchorAPtr);
    copyVec3Raw(self + 0xa24u, anchorBPtr);
    subVec3(diffPtr, anchorAPtr, anchorBPtr);

    const f32 distB = callF32(0x03c6fcf0u, diffPtr);
    writeF32(self + 0xa34u, distB);
    normalizeVec3YXZ(diffPtr, zeroF, halfF, threeF);
    const u32 curState = readU32(self + 0xb0cu);
    const f32 kSpringB =
        (curState == 5u || curState == 6u) ? readGuestF32(0x10013804u) : readGuestF32(0x10013800u);
    const f32 springForceB = (kSpringB * (distB - readGuestF32(0x10013808u))) * dtC0;
    const f32 impMagB =
        computeSuspensionForce(velAPtr, velBPtr, diffPtr, springForceB, dtC0, zeroF);
    scaleVec3(impPosPtr, diffPtr, impMagB);
    negateVec3Raw(impNegPtr, impPosPtr);
    callVoid(0x0348c8fcu, readPtr(readPtr(self + 0x9e0u)), impNegPtr, anchorBPtr);
    callVoid(0x0348c8fcu, readPtr(self + 0x7f4u), impPosPtr, anchorAPtr);
}

void updateLegRayProbe020a2834(u8* self) {
    const f32 dtD8 = getDeltaTimeFromTable(0xd8u);
    const f32 remain = readGuestF32(0x1001349cu) - readF32(self + 0xa7cu);
    const bool skipTrigger = (remain < readF32(getActorParamEntry(self, 0x4eu) + 0x1fcu)) &&
                             (readU32(self + 0xb0cu) == 5u);

    writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x80000u);
    u8* probeMgr = readPtr(self + 0x3a0u);
    if (probeMgr == nullptr) {
        return;
    }

    const u32 groupMask = readU32(probeMgr + 0xd8u);
    u8* legBBody = readPtr(readPtr(self + 0x9e0u));
    ensureActorTypeInfo();
    if (legBBody == nullptr || callU32(readU32(readPtr(legBBody + 0x0cu) + 0x14u), legBBody,
                                       guestPtr(kActorTypeInfoAddr)) == 0u) {
        return;
    }

    const f32 bodyRadius = callF32(0x034aa798u, legBBody);
    const f32 radiusScale = readGuestF32(0x10013504u);

    botw::GuestLocal<std::array<u8, 0x48>> query;
    botw::GuestLocal<std::array<u8, 4>> typeA;
    botw::GuestLocal<std::array<u8, 4>> typeB;
    u8* queryPtr = query.ptr()->data();
    writeU32(typeA.ptr()->data(), 0u);
    writeU32(typeB.ptr()->data(), 15u);
    callVoid(0x034d1b60u, queryPtr, typeA.ptr()->data(), typeB.ptr()->data(), groupMask, 1u, 0u,
             guestPtr(kZeroVecAddr), guestPtr(kQueryMaskVecAddr), 0u, bodyRadius * radiusScale);

    botw::GuestLocal<std::array<u8, 0x0c>> bodyPos;
    botw::GuestLocal<std::array<u8, 0x0c>> scaledUp;
    botw::GuestLocal<std::array<u8, 0x0c>> startOffset;
    botw::GuestLocal<std::array<u8, 0x0c>> rayStart;
    botw::GuestLocal<std::array<u8, 0x0c>> negUpHalf;
    botw::GuestLocal<std::array<u8, 0x0c>> hitOrRayEnd;
    botw::GuestLocal<std::array<u8, 0x0c>> targetPos;
    u8* bodyPosPtr = bodyPos.ptr()->data();
    u8* scaledUpPtr = scaledUp.ptr()->data();
    u8* startOffsetPtr = startOffset.ptr()->data();
    u8* rayStartPtr = rayStart.ptr()->data();
    u8* negUpHalfPtr = negUpHalf.ptr()->data();
    u8* hitOrRayEndPtr = hitOrRayEnd.ptr()->data();
    u8* targetPosPtr = targetPos.ptr()->data();

    callVoid(0x034895d0u, bodyPosPtr, readPtr(readPtr(self + 0x9e0u)));
    scaleVec3(scaledUpPtr, guestPtr(kUpVecAddr), bodyRadius);
    const f32 backScale = readGuestF32(0x100137d4u);
    scaleVec3(startOffsetPtr, scaledUpPtr, backScale);
    subVec3(rayStartPtr, bodyPosPtr, startOffsetPtr);
    const f32 halfF = readGuestF32(kConstHalfAddr);
    negateVec3Raw(negUpHalfPtr, guestPtr(kUpVecAddr));
    scaleVec3(negUpHalfPtr, negUpHalfPtr, halfF);
    addVec3(hitOrRayEndPtr, rayStartPtr, negUpHalfPtr);
    callVoid(0x034d0198u, queryPtr, rayStartPtr, hitOrRayEndPtr);

    callVoid(0x034895d0u, targetPosPtr, readPtr(readPtr(self + 0x9e0u)));
    u32 foundHit = 0u;
    u8* querySub = readPtr(queryPtr + 0x04u);
    if (querySub != nullptr) {
        addCollisionLayer(querySub, 0u);
        addCollisionLayer(querySub, 8u);
        addCollisionLayer(querySub, 10u);
        addCollisionLayer(querySub, 9u);
        addCollisionLayer(querySub, 2u);
        addCollisionLayer(querySub, 12u);

        if (callU32(readU32(readPtr(queryPtr + 0x3cu) + 0x1cu), queryPtr, 1u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x14>> iter;
            botw::GuestLocal<std::array<u8, 0x14>> endIter;
            u8* iterPtr = iter.ptr()->data();
            u8* endIterPtr = endIter.ptr()->data();
            callVoid(0x034cefacu, iterPtr, querySub + 0x34u, readU32(querySub + 0x08u));
            writeU32(iterPtr + 0x10u, kContactIterVtableAddr);
            callVoid(0x034cf0b4u, endIterPtr, querySub + 0x34u, readU32(querySub + 0x08u), 1u);
            writeU32(endIterPtr + 0x10u, kContactIterVtableAddr);
            if (readU32(iterPtr) != readU32(endIterPtr)) {
                callVoid(0x034c991cu, iterPtr, hitOrRayEndPtr, queryPtr);
                botw::GuestLocal<std::array<u8, 0x0c>> hitDelta;
                subVec3(hitDelta.ptr()->data(), hitOrRayEndPtr, rayStartPtr);
                if (lenSqYXZ(hitDelta.ptr()->data()) < readGuestF32(0x100137d8u)) {
                    botw::GuestLocal<std::array<u8, 0x0c>> pushOff;
                    scaleVec3(pushOff.ptr()->data(), scaledUpPtr, backScale);
                    addVec3(targetPosPtr, hitOrRayEndPtr, pushOff.ptr()->data());
                    foundHit = 1u;
                }
            }
        }
    }

    const f32 blendFactor =
        callF32(0x0202356cu, radiusScale, readF32(self + 0xab8u) * readGuestF32(0x10013550u));
    const f32 prevX = readF32(self + 0xac4u);
    const f32 prevY = readF32(self + 0xac8u);
    const f32 prevZ = readF32(self + 0xaccu);
    writeU32(self + 0xad0u, readU32(self + 0xac4u));
    writeU32(self + 0xad4u, readU32(self + 0xac8u));
    writeU32(self + 0xad8u, readU32(self + 0xaccu));
    const f32 invBlend = readGuestF32(kConstOneAddr) - blendFactor;
    writeF32(self + 0xac4u, std::fmaf(readF32(hitOrRayEndPtr + 0x00u) - prevX, invBlend, prevX));
    writeF32(self + 0xac8u, std::fmaf(readF32(hitOrRayEndPtr + 0x04u) - prevY, invBlend, prevY));
    writeF32(self + 0xaccu, std::fmaf(readF32(hitOrRayEndPtr + 0x08u) - prevZ, invBlend, prevZ));

    const f32 zeroF = readGuestF32(kConstZeroAddr);
    const f32 maxHold = readGuestF32(0x100137dcu);
    if (readU8(readPtr(self + 0x9e0u) + 0x129u) != 0u) {
        writeF32(self + 0xab4u, zeroF);
        writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 0x40000000u);
    } else if ((readU32(self + 0xb78u) & 1u) != 0u) {
        writeF32(self + 0xab4u, zeroF);
        writeU32(self + 0xb7cu, readU32(self + 0xb7cu) | 0x80000000u);
    } else if (readF32(self + 0xab4u) < maxHold) {
        writeF32(self + 0xab4u, readF32(self + 0xab4u) + dtD8);
    }

    const u32 flagsAfterHold = readU32(self + 0xb7cu);
    if ((flagsAfterHold & 0xc0000000u) != 0u && readF32(self + 0xab0u) > zeroF) {
        writeF32(self + 0xab0u, readF32(self + 0xab0u) - dtD8);
    }

    s32 frameDelay = readS32(self + 0xac0u);
    if (frameDelay > 0) {
        frameDelay -= 1;
        writeS32(self + 0xac0u, frameDelay);
    }

    const u32 triggerFlags = readU32(self + 0xb7cu);
    if ((foundHit != 0u || (readU32(self + 0xb78u) & 1u) != 0u) &&
        (triggerFlags & 0x40000u) != 0u && (triggerFlags & 0xc0000000u) != 0u &&
        !(readF32(self + 0xab0u) > zeroF) && readF32(self + 0xab4u) < maxHold &&
        callF32(0x020956f0u, self + 0x7fcu) > zeroF && frameDelay <= 0 && !skipTrigger) {
        botw::GuestLocal<std::array<u8, 0x0c>> probeTargetArg;
        copyVec3Raw(probeTargetArg.ptr()->data(), targetPosPtr);
        if (callU32(0x020a1eb4u, self, foundHit, probeTargetArg.ptr()->data()) != 0u) {
            writeU32(self + 0xb7cu, (readU32(self + 0xb7cu) | 0x80000u) & 0x3fffffffu);
            writeU32(self + 0xc34u, 5u);
            writeU32(self + 0xab0u, readU32(getActorParamEntry(self, 0x4eu) + 0x1dcu));
            callVoid(0x0383e968u, self, guestPtr(0x100137e0u), 0u, 0u);
            callVoid(0x020962b0u, self + 0x7fcu, readGuestF32(0x10013564u));
            writeU8(self + 0x97du, 1u);
        }
    }

    callVoid(0x034d1dd0u, queryPtr, 2u);
    if (!skipTrigger) {
        writeU32(self + 0xb7cu, readU32(self + 0xb7cu) & ~0x40000u);
    }
}

} // namespace uking

BOTW_EXPORT(0x02099578, &uking::updateLegGroundContact02099578);
BOTW_EXPORT(0x02098364, &uking::updateLegDrive02098364);
BOTW_EXPORT(0x020a5a80, &uking::updateGuardianStance020a5a80);
BOTW_EXPORT(0x020a37c4, &uking::updateDualLegSuspension020a37c4);
BOTW_EXPORT(0x020a2834, &uking::updateLegRayProbe020a2834);
