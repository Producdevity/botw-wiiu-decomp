#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0338b6e8p2 {

constexpr u32 kRttiTypeNameAddr = 0x102b71e0u;
constexpr u32 kZeroFloatAddr = 0x102b7278u;
constexpr u32 kOneFloatAddr = 0x102b727cu;
constexpr u32 kHalfFloatAddr = 0x102b7280u;
constexpr u32 kThreeFloatAddr = 0x102b728cu;
constexpr u32 kStretchThreshAddr = 0x102b72dcu;
constexpr u32 kImpulseArgAddr = 0x102b72f8u;
constexpr u32 kNegOneFloatAddr = 0x102b7304u;
constexpr u32 kAttachDistThreshAddr = 0x102b7390u;
constexpr u32 kAttachSegFactorAddr = 0x102b7394u;
constexpr u32 kBreakSegFactorAddr = 0x102b7398u;
constexpr u32 kBreakRatioThreshAddr = 0x102b739cu;
constexpr u32 kAttachRatioThreshAddr = 0x102b73a0u;
constexpr u32 kDebugFmtStrAddr = 0x102b73a4u;
constexpr u32 kMinHorizDistAddr = 0x102b73acu;

constexpr u32 kWorldMgrGlobalAddr = 0x1046cd00u;
constexpr u32 kWindMgrGlobalAddr = 0x1046cf88u;
constexpr u32 kRttiBFlagAddr = 0x104871ecu;
constexpr u32 kRttiAFlagAddr = 0x1048731cu;
constexpr u32 kRttiAObjAddr = 0x10489ac8u;
constexpr u32 kRttiBObjAddr = 0x10492624u;
constexpr u32 kDefaultDirVecAddr = 0x10549dd0u;

constexpr u32 kFnTransformWindVec = 0x030bee28u;
constexpr u32 kFnGetAttachVec = 0x030e4334u;
constexpr u32 kFnGetWindSubMgr = 0x03191b70u;
constexpr u32 kFnDtorAttachCtx = 0x031f9d70u;
constexpr u32 kFnGetChainBaseLen = 0x0337b7b4u;
constexpr u32 kFnCalcChainAnchorPos = 0x0337b854u;
constexpr u32 kFnCheckWindSwayEnabled = 0x0337d570u;
constexpr u32 kFnIsBodyOnChain = 0x03380694u;
constexpr u32 kFnLookupConstraintMtx = 0x033806a8u;
constexpr u32 kFnBuildAttachLocalMtx = 0x033807a8u;
constexpr u32 kFnOnConstraintAttached = 0x03380a34u;
constexpr u32 kFnQueryAttachState = 0x03383ef0u;
constexpr u32 kFnFormatDebugFloat = 0x0338badcu;
constexpr u32 kFnRebuildConstraint = 0x034583fcu;
constexpr u32 kFnSetConstraintBodyA = 0x03458a10u;
constexpr u32 kFnSetConstraintBodyB = 0x03458a3cu;
constexpr u32 kFnGetConstraintBody = 0x03458d18u;
constexpr u32 kFnIsConstraintEnabled = 0x03458d44u;
constexpr u32 kFnSetBallSocketMtx = 0x0345a03cu;
constexpr u32 kFnSetBallSocketPivots = 0x0345a0e8u;
constexpr u32 kFnGetBallSocketPivots = 0x0345a19cu;
constexpr u32 kFnSetFixedMtxTriple = 0x0345b054u;
constexpr u32 kFnSetFixedFrames = 0x0345b0e8u;
constexpr u32 kFnGetFixedPivots = 0x0345b160u;
constexpr u32 kFnGetFixedFrames = 0x0345b18cu;
constexpr u32 kFnGetBodyTransform = 0x03488a30u;
constexpr u32 kFnGetBodyMatrix = 0x03488a84u;
constexpr u32 kFnGetBodyLinearVel = 0x03488b40u;
constexpr u32 kFnGetBodyPos = 0x034895d0u;
constexpr u32 kFnSetBodyLinearVel = 0x03489708u;
constexpr u32 kFnCheckWindSystemReady = 0x0378af4cu;
constexpr u32 kFnCrossVec3 = 0x03c6fc8cu;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnCopyMtx34 = 0x03c6fe5cu;
constexpr u32 kFnMakeTranslationMtx = 0x03c7006cu;
constexpr u32 kFnApproxSin = 0x04210514u;
constexpr u32 kFnApproxAcos = 0x04211114u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const void* value) {
    writeU32(ptr, value != nullptr ? botw::host_to_guest(value) : 0u);
}

inline f32 negF32Bits(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 fselF32(f32 cond, f32 geVal, f32 ltVal) { return cond >= 0.0f ? geVal : ltVal; }

inline f32 invSqrt(f32 x, f32 halfConst, f32 threeConst) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 refine = std::fma(-estSq, x, threeConst);
    return refine * halfEst;
}

inline f32 invSqrtScaled(f32 x, f32 scale, f32 halfConst, f32 threeConst) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 scaledEst = static_cast<f32>(est * static_cast<f64>(scale)) * halfConst;
    const f32 refine = std::fma(-estSq, x, threeConst);
    return refine * scaledEst;
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 addr, Args&&... args) {
    return botw::abi::call<f32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vtblPtrOffset, u32 slotOffset, Args&&... args) {
    u8* const vtbl = readPtr(addGuestOffsetConst(obj, vtblPtrOffset));
    const u32 fnAddr = readU32(addGuestOffsetConst(vtbl, slotOffset));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 elemSize) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(addGuestOffsetConst(bufHeader, 0x04u));
    if (index < count) {
        return addGuestOffset(data, index * elemSize);
    }
    return data;
}

inline bool checkConstraintRtti(u8* constraint, u32 flagAddr, u32 rttiObjAddr) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(rttiObjAddr, kRttiTypeNameAddr);
        writeGuestU32(flagAddr, 1u);
    }
    if (constraint == nullptr) {
        return false;
    }
    return vcallAt<s32>(constraint, 0x78u, 0x0cu, guestPtr(rttiObjAddr)) != 0;
}

inline f32 measureSegmentGap(u8* self, u8* bodyA, u8* bodyB, u8* posBuf, u8* mtxBuf, u8* diffBuf) {
    callVoid(kFnGetBodyPos, posBuf, bodyA);
    callVoid(kFnGetBodyMatrix, mtxBuf, bodyA);
    const f32 halfLenA = readF32(addGuestOffsetConst(self, 0x5e0u));
    const f32 endAX = readF32(addGuestOffsetConst(posBuf, 0x00u)) -
                      (readF32(addGuestOffsetConst(mtxBuf, 0x04u)) * halfLenA);
    const f32 endAY = readF32(addGuestOffsetConst(posBuf, 0x04u)) -
                      (readF32(addGuestOffsetConst(mtxBuf, 0x14u)) * halfLenA);
    const f32 endAZ = readF32(addGuestOffsetConst(posBuf, 0x08u)) -
                      (readF32(addGuestOffsetConst(mtxBuf, 0x24u)) * halfLenA);

    callVoid(kFnGetBodyPos, posBuf, bodyB);
    callVoid(kFnGetBodyMatrix, mtxBuf, bodyB);
    const f32 halfLenB = readF32(addGuestOffsetConst(self, 0x5e0u));
    const f32 endBX = readF32(addGuestOffsetConst(posBuf, 0x00u)) +
                      (readF32(addGuestOffsetConst(mtxBuf, 0x04u)) * halfLenB);
    const f32 endBY = readF32(addGuestOffsetConst(posBuf, 0x04u)) +
                      (readF32(addGuestOffsetConst(mtxBuf, 0x14u)) * halfLenB);
    const f32 endBZ = readF32(addGuestOffsetConst(posBuf, 0x08u)) +
                      (readF32(addGuestOffsetConst(mtxBuf, 0x24u)) * halfLenB);

    writeF32(addGuestOffset(diffBuf, 0x00u), endAX - endBX);
    writeF32(addGuestOffset(diffBuf, 0x04u), endAY - endBY);
    writeF32(addGuestOffset(diffBuf, 0x08u), endAZ - endBZ);
    return callF32(kFnVec3Length, diffBuf);
}

inline void writePoint3(u8* dst, f32 x, f32 y, f32 z) {
    writeF32(addGuestOffset(dst, 0x00u), x);
    writeF32(addGuestOffset(dst, 0x04u), y);
    writeF32(addGuestOffset(dst, 0x08u), z);
}

} // namespace detail_0338b6e8p2
#endif

namespace ksys {

void attachChainConstraint_03380c24(u8* self, u8* constraint, u8* body) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0338b6e8p2;

    botw::GuestLocal<botw::be<u32>> bodyIdxLocal{};
    *bodyIdxLocal.ptr() = 1u;
    u8* const bodyB = callPtr(kFnGetConstraintBody, constraint, bodyIdxLocal.ptr());
    if (callS32(kFnIsConstraintEnabled, constraint) != 0 && bodyB != nullptr) {
        return;
    }
    if (body == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> bodyMtxLocal{};
    botw::GuestLocal<std::array<u8, 0x30u>> otherMtxLocal{};
    botw::GuestLocal<std::array<u8, 0x30u>> localMtxLocal{};
    botw::GuestLocal<std::array<u8, 0x30u>> outMtxALocal{};
    botw::GuestLocal<std::array<u8, 0x30u>> outMtxBLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> pivotALocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> pivotBLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> tmpVecLocal{};

    u8* const bodyMtx = bodyMtxLocal.ptr()->data();
    u8* const otherMtx = otherMtxLocal.ptr()->data();
    u8* const localMtx = localMtxLocal.ptr()->data();
    u8* const outMtxA = outMtxALocal.ptr()->data();
    u8* const outMtxB = outMtxBLocal.ptr()->data();
    u8* const pivotA = pivotALocal.ptr()->data();
    u8* const pivotB = pivotBLocal.ptr()->data();
    u8* const tmpVec = tmpVecLocal.ptr()->data();

    callVoid(kFnGetBodyTransform, body, bodyMtx);

    if (bodyB != nullptr && callS32(kFnIsBodyOnChain, self, bodyB) == 0) {
        if (callS32(kFnLookupConstraintMtx, self, constraint, otherMtx) == 0) {
            return;
        }
        if (checkConstraintRtti(constraint, kRttiAFlagAddr, kRttiAObjAddr)) {
            callVoid(kFnGetFixedPivots, constraint, pivotA, pivotB);
            callVoid(kFnBuildAttachLocalMtx, self, localMtx, 0u, body, 0u,
                     guestPtr(kDefaultDirVecAddr));
            callVoid(kFnSetFixedMtxTriple, constraint, bodyMtx, otherMtx, localMtx);
            callVoid(kFnGetFixedFrames, constraint, outMtxA, outMtxB);

            const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
            u8* const tailBody =
                readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
            const u32 slotIdx = (body == tailBody) ? (segCount + 1u) : 0u;
            callVoid(kFnCopyMtx34, outMtxA,
                     getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u));
            callVoid(kFnCopyMtx34, outMtxB,
                     addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u),
                                    48u));
        } else if (checkConstraintRtti(constraint, kRttiBFlagAddr, kRttiBObjAddr)) {
            callVoid(kFnBuildAttachLocalMtx, self, localMtx, 0u, body, 0u,
                     guestPtr(kDefaultDirVecAddr));
            writePoint3(tmpVec, readF32(addGuestOffsetConst(localMtx, 0x0cu)),
                        readF32(addGuestOffsetConst(localMtx, 0x1cu)),
                        readF32(addGuestOffsetConst(localMtx, 0x2cu)));
            callVoid(kFnSetBallSocketMtx, constraint, bodyMtx, otherMtx, tmpVec);
            callVoid(kFnGetBallSocketPivots, constraint, pivotA, pivotB);

            const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
            u8* const tailBody =
                readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
            const u32 slotIdx = (body == tailBody) ? (segCount + 1u) : 0u;

            callVoid(kFnCopyMtx34, bodyMtx,
                     getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u));
            u8* const entryA = getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u);
            writeF32(addGuestOffset(entryA, 0x0cu), readF32(addGuestOffsetConst(pivotA, 0x00u)));
            writeF32(addGuestOffset(entryA, 0x1cu), readF32(addGuestOffsetConst(pivotA, 0x04u)));
            writeF32(addGuestOffset(entryA, 0x2cu), readF32(addGuestOffsetConst(pivotA, 0x08u)));

            callVoid(kFnCopyMtx34, otherMtx,
                     addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u),
                                    48u));
            u8* const entryB = getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u);
            writeF32(addGuestOffset(entryB, 0x3cu), readF32(addGuestOffsetConst(pivotB, 0x00u)));
            writeF32(addGuestOffset(entryB, 0x4cu), readF32(addGuestOffsetConst(pivotB, 0x04u)));
            writeF32(addGuestOffset(entryB, 0x5cu), readF32(addGuestOffsetConst(pivotB, 0x08u)));
        }

        const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
        u8* const tailBody =
            readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
        callVoid(kFnOnConstraintAttached, self, bodyMtx, otherMtx, body == tailBody ? 1u : 0u);
        if (readU8(addGuestOffsetConst(self, 0x62bu)) != 0u) {
            callVoid(kFnSetConstraintBodyB, constraint, bodyB);
        }
        callVoid(kFnSetConstraintBodyA, constraint, body);
        callVoid(kFnRebuildConstraint, constraint);
    } else {
        const f32 cZero = readGuestF32(kZeroFloatAddr);
        if (checkConstraintRtti(constraint, kRttiAFlagAddr, kRttiAObjAddr)) {
            callVoid(kFnGetFixedFrames, constraint, localMtx, outMtxA);
            const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
            u8* const tailBody =
                readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
            const f32 halfLen = readF32(addGuestOffsetConst(self, 0x5e0u));
            u32 slotIdx = 0u;
            if (body == tailBody) {
                slotIdx = segCount + 1u;
                writeF32(addGuestOffset(localMtx, 0x0cu), cZero);
                writeF32(addGuestOffset(localMtx, 0x1cu), negF32Bits(halfLen));
                writeF32(addGuestOffset(localMtx, 0x2cu), cZero);
                const f32 baseLen = callF32(kFnGetChainBaseLen, self);
                callVoid(kFnCalcChainAnchorPos, tmpVec, self, baseLen);
            } else {
                writeF32(addGuestOffset(localMtx, 0x0cu), cZero);
                writeF32(addGuestOffset(localMtx, 0x1cu), halfLen);
                writeF32(addGuestOffset(localMtx, 0x2cu), cZero);
                callVoid(kFnCalcChainAnchorPos, tmpVec, self, cZero);
            }
            writeF32(addGuestOffset(outMtxA, 0x0cu), readF32(addGuestOffsetConst(tmpVec, 0x00u)));
            writeF32(addGuestOffset(outMtxA, 0x1cu), readF32(addGuestOffsetConst(tmpVec, 0x04u)));
            writeF32(addGuestOffset(outMtxA, 0x2cu), readF32(addGuestOffsetConst(tmpVec, 0x08u)));
            callVoid(kFnCopyMtx34, localMtx,
                     getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u));
            callVoid(kFnCopyMtx34, outMtxA,
                     addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u),
                                    48u));
            callVoid(kFnSetFixedFrames, constraint, localMtx, outMtxA);
        } else if (checkConstraintRtti(constraint, kRttiBFlagAddr, kRttiBObjAddr)) {
            callVoid(kFnGetBallSocketPivots, constraint, pivotA, pivotB);
            const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
            u8* const tailBody =
                readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
            const f32 halfLen = readF32(addGuestOffsetConst(self, 0x5e0u));
            u32 slotIdx = 0u;
            if (body == tailBody) {
                slotIdx = segCount + 1u;
                writePoint3(pivotA, cZero, negF32Bits(halfLen), cZero);
                const f32 baseLen = callF32(kFnGetChainBaseLen, self);
                callVoid(kFnCalcChainAnchorPos, tmpVec, self, baseLen);
            } else {
                writePoint3(pivotA, cZero, halfLen, cZero);
                callVoid(kFnCalcChainAnchorPos, tmpVec, self, cZero);
            }
            writePoint3(pivotB, readF32(addGuestOffsetConst(tmpVec, 0x00u)),
                        readF32(addGuestOffsetConst(tmpVec, 0x04u)),
                        readF32(addGuestOffsetConst(tmpVec, 0x08u)));
            callVoid(kFnCopyMtx34, bodyMtx,
                     getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u));
            u8* const entryA = getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u);
            writeF32(addGuestOffset(entryA, 0x0cu), readF32(addGuestOffsetConst(pivotA, 0x00u)));
            writeF32(addGuestOffset(entryA, 0x1cu), readF32(addGuestOffsetConst(pivotA, 0x04u)));
            writeF32(addGuestOffset(entryA, 0x2cu), readF32(addGuestOffsetConst(pivotA, 0x08u)));
            u8* const entryB =
                addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x59cu), slotIdx, 96u), 48u);
            callVoid(kFnMakeTranslationMtx, entryB, readF32(addGuestOffsetConst(pivotB, 0x00u)),
                     readF32(addGuestOffsetConst(pivotB, 0x04u)),
                     readF32(addGuestOffsetConst(pivotB, 0x08u)));
            callVoid(kFnSetBallSocketPivots, constraint, pivotA, pivotB);
        }

        const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
        u8* const tailBody =
            readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
        const f32 colX = readF32(addGuestOffsetConst(bodyMtx, 0x04u));
        const f32 colY = readF32(addGuestOffsetConst(bodyMtx, 0x14u));
        const f32 colZ = readF32(addGuestOffsetConst(bodyMtx, 0x24u));
        const f32 halfLen = readF32(addGuestOffsetConst(self, 0x5e0u));
        if (body == tailBody) {
            writePoint3(addGuestOffset(self, 0x5b0u), negF32Bits(colX) * halfLen,
                        negF32Bits(colY) * halfLen, negF32Bits(colZ) * halfLen);
        } else {
            writePoint3(addGuestOffset(self, 0x5a4u), colX * halfLen, colY * halfLen,
                        colZ * halfLen);
        }
        callVoid(kFnSetConstraintBodyA, constraint, body);
        callVoid(kFnRebuildConstraint, constraint);
    }

    if (constraint != nullptr) {
        u8* const firstBody = readPtr(readPtr(addGuestOffsetConst(self, 0x550u)));
        if (body == firstBody) {
            writePtr(readPtr(addGuestOffsetConst(self, 0x540u)), constraint);
        } else {
            const u32 segCount = readU32(addGuestOffsetConst(self, 0x5d4u));
            u8* const tailBody =
                readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), segCount, 4u));
            if (body == tailBody) {
                writePtr(getBufferElem(addGuestOffsetConst(self, 0x53cu), segCount + 1u, 4u),
                         constraint);
            }
        }
    }
#else
    (void)self;
    (void)constraint;
    (void)body;
#endif
}

void checkChainStretch_03384004(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0338b6e8p2;

    if (readU8(addGuestOffsetConst(self, 0x5fau)) != 0u ||
        readU8(addGuestOffsetConst(self, 0x5f8u)) != 0u ||
        readU8(addGuestOffsetConst(self, 0x67cu)) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> attachCtxLocal{};
    u8* const attachCtx = attachCtxLocal.ptr()->data();
    writeU8(addGuestOffset(attachCtx, 0x00u), 0u);
    writeU32(addGuestOffset(attachCtx, 0x04u), 0u);
    writeU8(addGuestOffset(attachCtx, 0x08u), 0u);

    const s32 isAttached = callS32(kFnQueryAttachState, self, attachCtx);
    if (isAttached != 0) {
        u8* const vecPtr = callPtr(kFnGetAttachVec, attachCtx);
        const f32 dist = callF32(kFnVec3Length, vecPtr);
        if (dist > readGuestF32(kAttachDistThreshAddr)) {
            vcallAt<void>(self, 0xe8u, 0x4acu);
        }
    }

    const f32 baseLen = callF32(kFnGetChainBaseLen, self);
    f32 totalLen = baseLen;
    const f32 attachFactor = readGuestF32(kAttachSegFactorAddr);
    const f32 breakFactor = readGuestF32(kBreakSegFactorAddr);

    botw::GuestLocal<botw::be<u32>> bodyIdxLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> posBufLocal{};
    botw::GuestLocal<std::array<u8, 0x30u>> mtxBufLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> diffBufLocal{};
    botw::GuestLocal<std::array<u8, 0x50u>> fmtBufLocal{};

    for (s32 idx = 1; idx < readS32(addGuestOffsetConst(self, 0x5d4u)) + 1; ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        if (readPtr(getBufferElem(addGuestOffsetConst(self, 0x53cu), uIdx, 4u)) == nullptr) {
            continue;
        }
        u8* const constraintA = readPtr(getBufferElem(addGuestOffsetConst(self, 0x53cu), uIdx, 4u));
        *bodyIdxLocal.ptr() = 0u;
        u8* const bodyA = callPtr(kFnGetConstraintBody, constraintA, bodyIdxLocal.ptr());
        u8* const constraintB = readPtr(getBufferElem(addGuestOffsetConst(self, 0x53cu), uIdx, 4u));
        *bodyIdxLocal.ptr() = 1u;
        u8* const bodyB = callPtr(kFnGetConstraintBody, constraintB, bodyIdxLocal.ptr());

        const f32 segLen = readF32(addGuestOffsetConst(self, 0x5dcu));
        const f32 attachThresh = segLen * attachFactor;
        const f32 breakThresh = segLen * breakFactor;
        const f32 segGap = measureSegmentGap(self, bodyA, bodyB, posBufLocal.ptr()->data(),
                                             mtxBufLocal.ptr()->data(), diffBufLocal.ptr()->data());
        totalLen += segGap;
        if (readU8(addGuestOffsetConst(self, 0x68au)) != 0u) {
            callVoid(kFnFormatDebugFloat, fmtBufLocal.ptr()->data(), guestPtr(kDebugFmtStrAddr),
                     segGap);
        }
        if (segGap > breakThresh) {
            writeU8(addGuestOffset(self, 0x5fcu), 1u);
            writeU8(addGuestOffset(self, 0x5f8u), 1u);
            writeS32(addGuestOffset(self, 0x600u), idx);
            writeU8(addGuestOffset(self, 0x5fdu), 1u);
            writeU8(addGuestOffset(self, 0x62eu), 0u);
            writeU32(addGuestOffset(self, 0x610u), 4u);
            callVoid(kFnDtorAttachCtx, attachCtx, 2u);
            return;
        }
        if (isAttached != 0 && segGap > attachThresh) {
            vcallAt<void>(self, 0xe8u, 0x4acu);
            callVoid(kFnDtorAttachCtx, attachCtx, 2u);
            return;
        }
    }

    const f32 ratio = totalLen / baseLen;
    if (readU8(addGuestOffsetConst(self, 0x68au)) != 0u) {
        callVoid(kFnFormatDebugFloat, fmtBufLocal.ptr()->data(), guestPtr(kDebugFmtStrAddr), ratio);
    }
    if (ratio > readGuestF32(kBreakRatioThreshAddr)) {
        const s32 midIdx = (readS32(addGuestOffsetConst(self, 0x5d4u)) + 1) / 2;
        writeU8(addGuestOffset(self, 0x62eu), 0u);
        writeU32(addGuestOffset(self, 0x610u), 5u);
        writeU8(addGuestOffset(self, 0x5f8u), 1u);
        writeU8(addGuestOffset(self, 0x5fcu), 1u);
        writeU8(addGuestOffset(self, 0x5fdu), 1u);
        writeS32(addGuestOffset(self, 0x600u), midIdx);
        callVoid(kFnDtorAttachCtx, attachCtx, 2u);
        return;
    }
    if (isAttached != 0 && ratio > readGuestF32(kAttachRatioThreshAddr)) {
        vcallAt<void>(self, 0xe8u, 0x4acu);
    }
    callVoid(kFnDtorAttachCtx, attachCtx, 2u);
#else
    (void)self;
#endif
}

void applyWindForce_0338471c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0338b6e8p2;

    if (callS32(kFnCheckWindSystemReady, self) == 0) {
        return;
    }
    u8* const mgr = readPtr(addGuestOffsetConst(readGuestPtr(kWorldMgrGlobalAddr), 0x90u));
    if (mgr == nullptr) {
        return;
    }
    if (vcallAt<s32>(mgr, 0x00u, 0x94u) != 0) {
        vcallAt<void>(mgr, 0x00u, 0x29cu);
    }
    if (0 > readS32(addGuestOffsetConst(self, 0x5d4u))) {
        return;
    }

    const f32 cScale = readGuestF32(kStretchThreshAddr);
    const f32 cNegOne = readGuestF32(kNegOneFloatAddr);
    const f32 cZero = readGuestF32(kZeroFloatAddr);
    const f32 cHalf = readGuestF32(kHalfFloatAddr);
    const f32 cMinHoriz = readGuestF32(kMinHorizDistAddr);
    const f32 cThree = readGuestF32(kThreeFloatAddr);
    const f32 cImpulseArg = readGuestF32(kImpulseArgAddr);
    const f32 cOne = readGuestF32(kOneFloatAddr);

    botw::GuestLocal<std::array<u8, 0x0cu>> velLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> posCurLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> posRootLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> windVecLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> upVecLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> crossVecLocal{};
    botw::GuestLocal<std::array<u8, 0x0cu>> outVelLocal{};

    u8* const velBuf = velLocal.ptr()->data();
    u8* const posCur = posCurLocal.ptr()->data();
    u8* const posRoot = posRootLocal.ptr()->data();
    u8* const windVec = windVecLocal.ptr()->data();
    u8* const upVec = upVecLocal.ptr()->data();
    u8* const crossVec = crossVecLocal.ptr()->data();
    u8* const outVel = outVelLocal.ptr()->data();

    for (s32 idx = 0; idx <= readS32(addGuestOffsetConst(self, 0x5d4u)); ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        u8* const body0 = readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), uIdx, 4u));
        callVoid(kFnGetBodyLinearVel, velBuf, body0);

        f32 velHX = readF32(addGuestOffsetConst(velBuf, 0x00u));
        f32 velHY = cZero;
        f32 velHZ = readF32(addGuestOffsetConst(velBuf, 0x08u));
        const f32 velHSq = std::fma(velHX, velHX, velHZ * velHZ);
        if (velHSq > cZero) {
            const f32 inv = invSqrt(velHSq, cHalf, cThree);
            velHX *= inv;
            velHY *= inv;
            velHZ *= inv;
        }

        u8* const body1 = readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), uIdx, 4u));
        callVoid(kFnGetBodyPos, posCur, body1);
        callVoid(kFnGetBodyPos, posRoot, readPtr(readPtr(addGuestOffsetConst(self, 0x550u))));

        const f32 diffX = readF32(addGuestOffsetConst(posCur, 0x00u)) -
                          readF32(addGuestOffsetConst(posRoot, 0x00u));
        const f32 diffY = readF32(addGuestOffsetConst(posCur, 0x04u)) -
                          readF32(addGuestOffsetConst(posRoot, 0x04u));
        const f32 diffZ = readF32(addGuestOffsetConst(posCur, 0x08u)) -
                          readF32(addGuestOffsetConst(posRoot, 0x08u));

        f32 dirX = diffX;
        f32 dirY = cZero;
        f32 dirZ = diffZ;
        const f32 diffHSq = std::fma(diffX, diffX, diffZ * diffZ);
        if (diffHSq > cZero) {
            const f32 inv = invSqrt(diffHSq, cHalf, cThree);
            dirX *= inv;
            dirY *= inv;
            dirZ *= inv;
        }

        const f32 horizDist =
            diffHSq > cZero ? (invSqrt(diffHSq, cHalf, cThree) * diffHSq) : (cZero * diffHSq);
        if (horizDist < cMinHoriz) {
            dirX = velHX;
            dirY = velHY;
            dirZ = velHZ;
        }

        u8* const worldObj = vcallAt<u8*>(mgr, 0x00u, 0x29cu);
        writePoint3(windVec, readF32(addGuestOffsetConst(worldObj, 0x200u)),
                    readF32(addGuestOffsetConst(worldObj, 0x210u)),
                    readF32(addGuestOffsetConst(worldObj, 0x220u)));
        u8* const subMgr = callPtr(kFnGetWindSubMgr, readGuestPtr(kWindMgrGlobalAddr));
        callVoid(kFnTransformWindVec, subMgr, windVec);

        const f32 windX = negF32Bits(readF32(addGuestOffsetConst(windVec, 0x00u)));
        const f32 windY = negF32Bits(readF32(addGuestOffsetConst(windVec, 0x04u)));
        const f32 windZ = negF32Bits(readF32(addGuestOffsetConst(windVec, 0x08u)));
        writePoint3(windVec, windX, windY, windZ);

        const f32 forceMag =
            (static_cast<f32>(idx) * readF32(addGuestOffsetConst(self, 0x5dcu))) * cScale;
        f32 curVelX = readF32(addGuestOffsetConst(velBuf, 0x00u));
        f32 curVelY = readF32(addGuestOffsetConst(velBuf, 0x04u));
        f32 curVelZ = readF32(addGuestOffsetConst(velBuf, 0x08u));

        const f32 diffLenSq = std::fma(diffZ, diffZ, std::fma(diffX, diffX, diffY * diffY));
        if (diffLenSq > cZero) {
            const f32 scaleInv = invSqrtScaled(diffLenSq, forceMag, cHalf, cThree);
            curVelX += diffX * scaleInv;
            curVelY += diffY * scaleInv;
            curVelZ += diffZ * scaleInv;
        } else {
            curVelX += diffX;
            curVelY += diffY;
            curVelZ += diffZ;
        }

        if (callS32(kFnCheckWindSwayEnabled, self) != 0) {
            const f32 dotVal = std::fma(windZ, dirZ, (windX * dirX) + (windY * dirY));
            const f32 absDot = std::fabs(dotVal);
            writePoint3(upVec, cZero, cOne, cZero);
            callVoid(kFnCrossVec3, windVec, upVec, crossVec);

            f32 crossX = readF32(addGuestOffsetConst(crossVec, 0x00u));
            f32 crossY = readF32(addGuestOffsetConst(crossVec, 0x04u));
            f32 crossZ = readF32(addGuestOffsetConst(crossVec, 0x08u));
            const f32 crossLenSq =
                std::fma(crossZ, crossZ, std::fma(crossX, crossX, crossY * crossY));
            const f32 scaleFactor = fselF32(horizDist - cOne, horizDist - cOne, cZero);
            if (crossLenSq > cZero) {
                const f32 scaleInv = invSqrtScaled(crossLenSq, scaleFactor, cHalf, cThree);
                crossX *= scaleInv;
                crossY *= scaleInv;
                crossZ *= scaleInv;
            }

            const f32 angle = callF32(kFnApproxAcos, absDot);
            const f32 sinVal = callF32(kFnApproxSin, angle);
            const f32 sideDot = std::fma(crossZ, dirZ, (crossX * dirX) + (crossY * dirY));
            const f32 sign = fselF32(sideDot, cOne, cNegOne);
            const f32 negSign = negF32Bits(sign);

            curVelX += ((crossX * negSign) * sinVal) * cScale;
            curVelY += ((crossY * negSign) * sinVal) * cScale;
            curVelZ += (negF32Bits(crossZ * sign) * sinVal) * cScale;
        }

        writePoint3(outVel, curVelX, curVelY, curVelZ);
        u8* const body2 = readPtr(getBufferElem(addGuestOffsetConst(self, 0x54cu), uIdx, 4u));
        callVoid(kFnSetBodyLinearVel, body2, outVel, cImpulseArg);
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03380c24, &ksys::attachChainConstraint_03380c24);
BOTW_EXPORT(0x03384004, &ksys::checkChainStretch_03384004);
BOTW_EXPORT(0x0338471c, &ksys::applyWindForce_0338471c);
