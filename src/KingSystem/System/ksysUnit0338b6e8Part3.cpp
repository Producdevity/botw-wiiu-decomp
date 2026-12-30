#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0338b6e8p3 {

constexpr u32 kRttiActorNameAddr = 0x102b71a0u;
constexpr u32 kRttiRigidBodyNameAddr = 0x102b71d0u;
constexpr u32 kRttiConstraintNameAddr = 0x102b71e0u;

constexpr u32 kMtxPairZeroZeroAddr = 0x102b6fd0u;
constexpr u32 kMtxPairOneZeroAddr = 0x102b6fd8u;
constexpr u32 kMtxPairZeroOneAddr = 0x102b6fe0u;

constexpr u32 kZeroF32Addr = 0x102b7278u;
constexpr u32 kOneF32Addr = 0x102b727cu;
constexpr u32 kHalfF32Addr = 0x102b7280u;
constexpr u32 kThreeF32Addr = 0x102b728cu;
constexpr u32 kDefaultTimerAAddr = 0x102b72b0u;
constexpr u32 kDefaultTimerBAddr = 0x102b72b4u;
constexpr u32 kConstraintParamAddr = 0x102b72b8u;
constexpr u32 kEpsilonF32Addr = 0x102b72f8u;
constexpr u32 kTaperOffsetAddr = 0x102b7338u;
constexpr u32 kTailScaleFactorAddr = 0x102b7418u;
constexpr u32 kPiF32Addr = 0x102b741cu;
constexpr u32 kTailCapFracThreshAddr = 0x102b7420u;
constexpr u32 kHalfPiF32Addr = 0x102b7424u;
constexpr u32 kThinScaleFactorAddr = 0x102b7428u;

constexpr u32 kGlobalMgrBe88Addr = 0x1047be88u;
constexpr u32 kGlobalHeapMgrAddr = 0x1047c318u;
constexpr u32 kRttiActorObjAddr = 0x10486b0cu;
constexpr u32 kRttiActorGuardAddr = 0x10486b10u;
constexpr u32 kRttiRigidBodyObjAddr = 0x10486cdcu;
constexpr u32 kRttiRigidBodyGuardAddr = 0x10486ce0u;
constexpr u32 kRttiBallSocketGuardAddr = 0x104871ecu;
constexpr u32 kRttiFixedGuardAddr = 0x1048731cu;
constexpr u32 kRttiFixedObjAddr = 0x10489ac8u;
constexpr u32 kRttiBallSocketObjAddr = 0x10492624u;
constexpr u32 kIdentityMtx34Addr = 0x10549864u;
constexpr u32 kDefaultVec3Addr = 0x10549dd0u;
constexpr u32 kConstraintEndUserDataAddr = 0x1054f62cu;

constexpr u32 kFnMakeAxisAngleMtx = 0x02017804u;
constexpr u32 kFnMakeEulerMtx = 0x020225b4u;
constexpr u32 kFnMakeRotFromTwoVecs = 0x02435580u;
constexpr u32 kFnMakeScalePosMtx = 0x02523e94u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnActivateEntry = 0x031950c8u;
constexpr u32 kFnCopyEntryState = 0x031985c4u;
constexpr u32 kFnFindEntryPayloadA = 0x032a12a0u;
constexpr u32 kFnGetEntryAt = 0x032a1c00u;
constexpr u32 kFnEnqueueCommandSlot = 0x032a20b0u;
constexpr u32 kFnCommitEntryList = 0x032a26f4u;
constexpr u32 kFnLookupActorSubResA = 0x0337a21cu;
constexpr u32 kFnLookupActorSubResB = 0x0337a2ecu;
constexpr u32 kFnConfigureCollisionBody = 0x0337a3bcu;
constexpr u32 kFnPrepareSubObjArray = 0x0337a490u;
constexpr u32 kFnReleaseConstraintAt = 0x0337b25cu;
constexpr u32 kFnGetChainBaseLen = 0x0337b7b4u;
constexpr u32 kFnHasActiveConstraint = 0x0337d870u;
constexpr u32 kFnResetSplitState = 0x0337de54u;
constexpr u32 kFnApplyCutEndState = 0x0337e034u;
constexpr u32 kFnCalcBoneSegAndFrac = 0x03387410u;
constexpr u32 kFnGetBezierControlPts = 0x033874c8u;
constexpr u32 kFnRebuildConstraint = 0x034583fcu;
constexpr u32 kFnGetConstraintBody = 0x03458d18u;
constexpr u32 kFnIsConstraintEnabled = 0x03458d44u;
constexpr u32 kFnCreateBallSocketConstraint = 0x034598acu;
constexpr u32 kFnGetBallSocketPivots = 0x0345a19cu;
constexpr u32 kFnCreateFixedConstraint = 0x0345ac7cu;
constexpr u32 kFnGetFixedFrames = 0x0345b18cu;
constexpr u32 kFnDetachRigidBody = 0x03485f68u;
constexpr u32 kFnGetRigidBodyType = 0x0348609cu;
constexpr u32 kFnSetBodyMatrix = 0x03486cd4u;
constexpr u32 kFnEnableBodyFlag = 0x034878b0u;
constexpr u32 kFnGetBodyMatrix = 0x03488a84u;
constexpr u32 kFnGetBodyLinearVel = 0x03488b40u;
constexpr u32 kFnGetBodyAngularVel = 0x03488be0u;
constexpr u32 kFnSetBodyLinearVel = 0x03489708u;
constexpr u32 kFnSetBodyAngularVel = 0x03489868u;
constexpr u32 kFnBindSubBodyToParent = 0x0348d500u;
constexpr u32 kFnCloneRigidBody = 0x034928d8u;
constexpr u32 kFnGetGlobalMgrParam = 0x0367a1a0u;
constexpr u32 kFnCancelActorSpawn = 0x0378c734u;
constexpr u32 kFnIsActorSpawnReady = 0x0378c788u;
constexpr u32 kFnIsActorSpawnFailed = 0x0378c7b0u;
constexpr u32 kFnResetActorSpawn = 0x0378c840u;
constexpr u32 kFnGetSpawnedActor = 0x0378c87cu;
constexpr u32 kFnFinalizeActorSpawn = 0x0378c980u;
constexpr u32 kFnClearBoltHandle = 0x0378da14u;
constexpr u32 kFnCopyBoltHandle = 0x0378dc60u;
constexpr u32 kFnTickSpawnTimer = 0x037924b4u;
constexpr u32 kFnSetActorTransform = 0x03798ae8u;
constexpr u32 kFnNotifyActorSplitReady = 0x0379a7a8u;
constexpr u32 kFnSyncActorModel = 0x037ad814u;
constexpr u32 kFnCopyMtx34 = 0x03c6fe5cu;
constexpr u32 kFnMulMtx34 = 0x03c6fe90u;
constexpr u32 kFnMakeTranslationMtx = 0x03c7006cu;
constexpr u32 kFnTranslateMtx34 = 0x03c700b0u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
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

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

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

inline f32 f32MulNoFma(f32 a, f32 b) {
    volatile f32 prod = a * b;
    return prod;
}

inline s32 fctiwzF32(f32 x) {
    if (std::isnan(x) || x <= -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    if (x >= 2147483648.0f) {
        return 0x7fffffff;
    }
    return static_cast<s32>(x);
}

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

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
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

inline u8* getBufferElem(u8* bufHeader, u32 idx, u32 elemSize) {
    const u32 cap = readU32(bufHeader);
    u8* const data = readPtr(addGuestOffset(bufHeader, 4u));
    return idx < cap ? addGuestOffset(data, idx * elemSize) : data;
}

inline void copyWords(u8* dst, u32 srcAddr, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeU32(addGuestOffset(dst, i * 4u), readGuestU32(srcAddr + i * 4u));
    }
}

inline void writeIdentityMtx34(u8* dst) {
    const u32 z0 = readGuestU32(kMtxPairZeroZeroAddr);
    const u32 z1 = readGuestU32(kMtxPairZeroZeroAddr + 4u);
    const u32 o0 = readGuestU32(kMtxPairOneZeroAddr);
    const u32 o1 = readGuestU32(kMtxPairOneZeroAddr + 4u);
    const u32 u0 = readGuestU32(kMtxPairZeroOneAddr);
    const u32 u1 = readGuestU32(kMtxPairZeroOneAddr + 4u);
    writeU32(addGuestOffset(dst, 0x00u), o0);
    writeU32(addGuestOffset(dst, 0x04u), o1);
    writeU32(addGuestOffset(dst, 0x08u), z0);
    writeU32(addGuestOffset(dst, 0x0cu), z1);
    writeU32(addGuestOffset(dst, 0x10u), u0);
    writeU32(addGuestOffset(dst, 0x14u), u1);
    writeU32(addGuestOffset(dst, 0x18u), z0);
    writeU32(addGuestOffset(dst, 0x1cu), z1);
    writeU32(addGuestOffset(dst, 0x20u), z0);
    writeU32(addGuestOffset(dst, 0x24u), z1);
    writeU32(addGuestOffset(dst, 0x28u), o0);
    writeU32(addGuestOffset(dst, 0x2cu), o1);
}

inline bool checkConstraintRtti(u8* obj, u32 guardAddr, u32 rttiObjAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(rttiObjAddr, kRttiConstraintNameAddr);
    }
    if (obj == nullptr) {
        return false;
    }
    const u32 vtbl = readU32(addGuestOffset(obj, 0x78u));
    return callS32(readGuestU32(vtbl + 0x0cu), obj, guestPtr(rttiObjAddr)) != 0;
}

inline bool checkRigidBodyRtti(u8* obj) {
    if (readGuestU32(kRttiRigidBodyGuardAddr) == 0u) {
        writeGuestU32(kRttiRigidBodyGuardAddr, 1u);
        writeGuestU32(kRttiRigidBodyObjAddr, kRttiRigidBodyNameAddr);
    }
    if (obj == nullptr) {
        return false;
    }
    const u32 vtbl = readU32(addGuestOffset(obj, 0x0cu));
    return callS32(readGuestU32(vtbl + 0x14u), obj, guestPtr(kRttiRigidBodyObjAddr)) != 0;
}

inline u8* allocFromHeap(u8* heap, u32 size, u32 align) {
    const u32 vtbl = readU32(addGuestOffset(heap, 0x0cu));
    return callPtr(readGuestU32(vtbl + 0x34u), heap, size, align);
}

inline void allocPtrBufferField(u8* dstObj, u32 countOff, u32 ptrOff, s32 count, u8* heap) {
    if (count <= 0) {
        return;
    }
    u8* const mem = allocFromHeap(heap, static_cast<u32>(count) * 4u, 4u);
    if (mem != nullptr) {
        writeS32(addGuestOffset(dstObj, countOff), count);
        writePtr(addGuestOffset(dstObj, ptrOff), mem);
    }
}

inline void zeroPtrBuffer(u8* obj, u32 countOff, u32 ptrOff) {
    const s32 count = readS32(addGuestOffset(obj, countOff));
    for (s32 i = 0; i < count; ++i) {
        u8* const data = readPtr(addGuestOffset(obj, ptrOff));
        writeU32(addGuestOffset(data, static_cast<u32>(i) * 4u), 0u);
    }
}

inline void normalizeVec3InPlace(f32& x, f32& y, f32& z, f32 zeroF, f32 halfF, f32 threeF) {
    const f32 lenSq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (lenSq > zeroF) {
        const f32 inv = invSqrt(lenSq, halfF, threeF);
        x *= inv;
        y *= inv;
        z *= inv;
    }
}

inline void scaleMtxCol1And2(u8* self, u32 idx, f32 scale) {
    u8* const mtx1 = getBufferElem(addGuestOffset(self, 0x56cu), idx, 48u);
    const f32 c1x = readF32(addGuestOffset(mtx1, 4u));
    const f32 c1y = readF32(addGuestOffset(mtx1, 20u));
    const f32 c1z = readF32(addGuestOffset(mtx1, 36u));

    u8* const mtx2 = getBufferElem(addGuestOffset(self, 0x56cu), idx, 48u);
    const f32 c2x = readF32(addGuestOffset(mtx2, 8u));
    const f32 c2y = readF32(addGuestOffset(mtx2, 24u));
    const f32 c2z = readF32(addGuestOffset(mtx2, 40u));

    u8* const dst1 = getBufferElem(addGuestOffset(self, 0x56cu), idx, 48u);
    writeF32(addGuestOffset(dst1, 4u), c1x * scale);
    writeF32(addGuestOffset(dst1, 20u), c1y * scale);
    writeF32(addGuestOffset(dst1, 36u), c1z * scale);

    u8* const dst2 = getBufferElem(addGuestOffset(self, 0x56cu), idx, 48u);
    writeF32(addGuestOffset(dst2, 8u), c2x * scale);
    writeF32(addGuestOffset(dst2, 24u), c2y * scale);
    writeF32(addGuestOffset(dst2, 40u), c2z * scale);
}

} // namespace detail_0338b6e8p3
#endif

namespace ksys {

u32 splitChainActor_0337e098(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0338b6e8p3;

    bool failed = false;
    const f32 epsF = readGuestF32(kEpsilonF32Addr);
    if (readU32(addGuestOffset(self, 0x664u)) == 0u && readU8(addGuestOffset(self, 0x668u)) == 0u) {
        failed = true;
        callVoid(kFnResetSplitState, self);
    } else if (callS32(kFnIsActorSpawnFailed, addGuestOffset(self, 0x664u)) != 0) {
        callVoid(kFnResetActorSpawn, addGuestOffset(self, 0x664u));
        failed = true;
        callVoid(kFnResetSplitState, self);
    } else if (callS32(kFnIsActorSpawnReady, addGuestOffset(self, 0x664u)) == 0) {
        callVoid(kFnTickSpawnTimer, addGuestOffset(self, 0x66cu));
        if (readF32(addGuestOffset(self, 0x66cu)) > epsF) {
            return 0u;
        }
        callVoid(kFnCancelActorSpawn, addGuestOffset(self, 0x664u));
        failed = true;
        callVoid(kFnResetSplitState, self);
    }

    writeU32(addGuestOffset(self, 0x5d8u), readU32(addGuestOffset(self, 0x5d4u)));
    writeU8(addGuestOffset(self, 0x67cu), 0u);
    writeU32(addGuestOffset(self, 0x5d4u), readU32(addGuestOffset(self, 0x678u)));
    if (failed) {
        return 0u;
    }

    u8* const heapMgr = readGuestPtr(kGlobalHeapMgrAddr);
    u8* const heap = readPtr(addGuestOffset(heapMgr, 0xe4u));
    u8* const spawned = callPtr(kFnGetSpawnedActor, addGuestOffset(self, 0x664u));
    if (readGuestU32(kRttiActorGuardAddr) == 0u) {
        writeGuestU32(kRttiActorGuardAddr, 1u);
        writeGuestU32(kRttiActorObjAddr, kRttiActorNameAddr);
    }
    if (spawned == nullptr) {
        return 0u;
    }
    const u32 actorVtbl = readU32(addGuestOffset(spawned, 0xe8u));
    if (callS32(readGuestU32(actorVtbl + 0x0cu), spawned, guestPtr(kRttiActorObjAddr)) == 0) {
        return 0u;
    }
    if (heap == nullptr || (readU16(addGuestOffset(heap, 0x90u)) & 1u) == 0u) {
        return 0u;
    }

    u8* const subResA = callPtr(kFnLookupActorSubResA, spawned);
    u8* const subResB = callPtr(kFnLookupActorSubResB, spawned);
    if (subResA != nullptr) {
        callVoid(kFnDetachRigidBody, subResA);
    }
    if (subResB != nullptr) {
        callVoid(kFnDetachRigidBody, subResB);
    }

    botw::GuestLocal<std::array<u8, 48>> tmpMtxA;
    botw::GuestLocal<std::array<u8, 48>> tmpMtxB;
    u8* const cutBody = readPtr(
        getBufferElem(addGuestOffset(self, 0x54cu), readU32(addGuestOffset(self, 0x5d4u)), 4u));
    callVoid(kFnGetBodyMatrix, tmpMtxA.ptr()->data(), cutBody);
    callVoid(kFnCopyMtx34, tmpMtxA.ptr()->data(), tmpMtxB.ptr()->data());
    const f32 zeroF = readGuestF32(kZeroF32Addr);
    const f32 negSegLen = negF32Bits(readF32(addGuestOffset(self, 0x5dcu)));
    callVoid(kFnTranslateMtx34, tmpMtxB.ptr()->data(), tmpMtxB.ptr()->data(), zeroF, negSegLen,
             zeroF);
    callVoid(kFnSetActorTransform, spawned, tmpMtxB.ptr()->data(), 0u);

    u8* const modelComp = readPtr(addGuestOffset(spawned, 0x330u));
    writeU8(addGuestOffset(modelComp, 0x7cu),
            static_cast<u8>(readU8(addGuestOffset(modelComp, 0x7cu)) | 1u));
    callVoid(kFnCopyMtx34, tmpMtxB.ptr()->data(), addGuestOffset(modelComp, 0x34u));
    callVoid(kFnSyncActorModel, spawned);

    writeU32(addGuestOffset(spawned, 0x5dcu), readU32(addGuestOffset(self, 0x5dcu)));
    writeU32(addGuestOffset(spawned, 0x5e0u), readU32(addGuestOffset(self, 0x5e0u)));
    writeU32(addGuestOffset(spawned, 0x5e4u), readU32(addGuestOffset(self, 0x5e4u)));
    writeU32(addGuestOffset(spawned, 0x5e8u), readU32(addGuestOffset(self, 0x5e8u)));
    writeU32(addGuestOffset(spawned, 0x5f0u), readU32(addGuestOffset(self, 0x5f0u)));
    writeU32(addGuestOffset(spawned, 0x5ecu), readU32(addGuestOffset(self, 0x5ecu)));

    const s32 newSegCount =
        readS32(addGuestOffset(self, 0x5d8u)) - readS32(addGuestOffset(self, 0x5d4u));
    writeS32(addGuestOffset(spawned, 0x5d0u), newSegCount);
    writeS32(addGuestOffset(spawned, 0x5d4u), newSegCount - 1);
    writeS32(addGuestOffset(spawned, 0x5d8u), newSegCount - 1);
    writeS32(addGuestOffset(spawned, 0x5ccu), newSegCount + 1);
    writeU32(addGuestOffset(spawned, 0x5f4u), readU32(addGuestOffset(self, 0x5f4u)));

    allocPtrBufferField(spawned, 0x54cu, 0x550u, newSegCount, heap);
    allocPtrBufferField(spawned, 0x554u, 0x558u, readS32(addGuestOffset(spawned, 0x5d0u)), heap);
    allocPtrBufferField(spawned, 0x55cu, 0x560u, readS32(addGuestOffset(spawned, 0x5d0u)), heap);
    allocPtrBufferField(spawned, 0x564u, 0x568u, readS32(addGuestOffset(spawned, 0x5d0u)), heap);
    allocPtrBufferField(spawned, 0x53cu, 0x540u, readS32(addGuestOffset(spawned, 0x5ccu)), heap);
    allocPtrBufferField(spawned, 0x544u, 0x548u, readS32(addGuestOffset(spawned, 0x5ccu)), heap);

    {
        const s32 ctrlCount = readS32(addGuestOffset(spawned, 0x5d0u)) * 2 + 3;
        if (ctrlCount > 0) {
            u8* const ctrlMem = allocFromHeap(heap, static_cast<u32>(ctrlCount) * 16u, 4u);
            if (ctrlMem != nullptr) {
                for (s32 i = 0; i < ctrlCount; ++i) {
                    u8* const elem = addGuestOffset(ctrlMem, static_cast<u32>(i) * 16u);
                    if (elem != nullptr) {
                        writeF32(addGuestOffset(elem, 4u), zeroF);
                        writeF32(addGuestOffset(elem, 8u), zeroF);
                        writeF32(elem, zeroF);
                        writeU8(addGuestOffset(elem, 12u), 0u);
                    }
                }
                writeS32(addGuestOffset(spawned, 0x594u), ctrlCount);
                writePtr(addGuestOffset(spawned, 0x598u), ctrlMem);
            }
        }
    }

    {
        const s32 mtxPairCount = readS32(addGuestOffset(spawned, 0x5ccu));
        if (mtxPairCount > 0) {
            u8* const pairMem = allocFromHeap(heap, static_cast<u32>(mtxPairCount) * 96u, 4u);
            if (pairMem != nullptr) {
                for (s32 i = 0; i < mtxPairCount; ++i) {
                    u8* const elem = addGuestOffset(pairMem, static_cast<u32>(i) * 96u);
                    if (elem != nullptr && addGuestOffset(elem, 0x30u) == nullptr) {
                        callPtr(kFnOperatorNew, 0x30u);
                    }
                }
                writeS32(addGuestOffset(spawned, 0x59cu), mtxPairCount);
                writePtr(addGuestOffset(spawned, 0x5a0u), pairMem);
            }
        }
    }

    zeroPtrBuffer(spawned, 0x54cu, 0x550u);
    zeroPtrBuffer(spawned, 0x554u, 0x558u);
    zeroPtrBuffer(spawned, 0x55cu, 0x560u);
    zeroPtrBuffer(spawned, 0x564u, 0x568u);
    zeroPtrBuffer(spawned, 0x53cu, 0x540u);
    zeroPtrBuffer(spawned, 0x544u, 0x548u);

    for (u32 endIdx = 0u; endIdx < 2u; ++endIdx) {
        writeU32(addGuestOffset(spawned, 0x574u + endIdx * 4u), 0u);
        callVoid(kFnClearBoltHandle, addGuestOffset(spawned, 0x57cu + endIdx * 12u));
        u8* const anchor = addGuestOffset(spawned, 0x5a4u + endIdx * 12u);
        writeF32(addGuestOffset(anchor, 4u), zeroF);
        writeF32(addGuestOffset(anchor, 8u), zeroF);
        writeF32(anchor, zeroF);
        writeU8(addGuestOffset(spawned, 0x61cu + endIdx), 0u);
    }

    {
        u8* const mdl = readPtr(addGuestOffset(spawned, 0x330u));
        u8* skelHolder = nullptr;
        if (readU32(addGuestOffset(mdl, 0x1cu)) != 0u) {
            skelHolder = readPtr(readPtr(addGuestOffset(mdl, 0x24u)));
        }
        u8* const skel = readPtr(skelHolder);
        const u32 skelVtbl = readU32(addGuestOffset(skel, 0x74u));
        const s32 boneCount = callS32(readGuestU32(skelVtbl + 0x34u), skel);
        if (boneCount > 0) {
            u8* const boneMem = allocFromHeap(heap, static_cast<u32>(boneCount) * 48u, 4u);
            if (boneMem != nullptr) {
                writeS32(addGuestOffset(spawned, 0x56cu), boneCount);
                writePtr(addGuestOffset(spawned, 0x570u), boneMem);
            }
        }
        const s32 allocBones = readS32(addGuestOffset(spawned, 0x56cu));
        for (s32 i = 0; i < allocBones; ++i) {
            u8* const boneArr = readPtr(addGuestOffset(spawned, 0x570u));
            callVoid(kFnCopyMtx34, guestPtr(kIdentityMtx34Addr),
                     addGuestOffset(boneArr, static_cast<u32>(i) * 48u));
        }
    }

    writeU32(addGuestOffset(spawned, 0x64cu), readU32(addGuestOffset(self, 0x5d4u)));
    writeF32(addGuestOffset(spawned, 0x650u),
             readF32(addGuestOffset(self, 0x5dcu)) * readF32(addGuestOffset(self, 0x5f0u)));
    writeU32(addGuestOffset(spawned, 0x654u), readU32(addGuestOffset(self, 0x5ecu)));
    writePtr(addGuestOffset(readPtr(addGuestOffset(spawned, 0x330u)), 0xa8u),
             addGuestOffset(spawned, 0x644u));
    const f32 timerA = readGuestF32(kDefaultTimerAAddr);
    const f32 timerB = readGuestF32(kDefaultTimerBAddr);
    writeF32(addGuestOffset(spawned, 0x658u), timerA);
    writeF32(addGuestOffset(spawned, 0x65cu), timerA);
    writeF32(addGuestOffset(spawned, 0x660u), zeroF);
    writeF32(addGuestOffset(spawned, 0x66cu), timerB);
    writeF32(addGuestOffset(spawned, 0x670u), timerB);
    writeF32(addGuestOffset(spawned, 0x674u), zeroF);

    botw::GuestLocal<botw::be<u32>> slotArg;
    if (callS32(kFnHasActiveConstraint, self, readU32(addGuestOffset(self, 0x5d8u))) != 0) {
        u8* const oldConstraint = readPtr(
            getBufferElem(addGuestOffset(self, 0x53cu), readU32(addGuestOffset(self, 0x5d8u)), 4u));
        *slotArg = 1u;
        u8* const tailBody = callPtr(kFnGetConstraintBody, oldConstraint, slotArg.ptr());
        if (tailBody != nullptr && callS32(kFnGetRigidBodyType, tailBody) == 0) {
            const s32 cause = readS32(addGuestOffset(self, 0x610u));
            const u32 endFlag = (cause == 4 || cause == 5) ? 1u : 0u;
            callVoid(kFnApplyCutEndState, spawned, endFlag);
        }
    }

    botw::GuestLocal<std::array<u8, 48>> bodyMtxBuf;
    botw::GuestLocal<std::array<u8, 12>> bodyVecBuf;
    for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x5d0u)); ++i) {
        const u32 srcIdx = static_cast<u32>(readS32(addGuestOffset(self, 0x5d4u)) + i + 1);
        u8* const srcBody = readPtr(getBufferElem(addGuestOffset(self, 0x54cu), srcIdx, 4u));
        if (checkRigidBodyRtti(srcBody)) {
            u8* const cloned = callPtr(kFnCloneRigidBody, srcBody, heap, 0u);
            writePtr(getBufferElem(addGuestOffset(spawned, 0x54cu), static_cast<u32>(i), 4u),
                     cloned);
            if (cloned != nullptr) {
                callVoid(kFnGetBodyMatrix, bodyMtxBuf.ptr()->data(), srcBody);
                callVoid(kFnSetBodyMatrix, cloned, bodyMtxBuf.ptr()->data(), 1u);
                callVoid(kFnGetBodyLinearVel, bodyVecBuf.ptr()->data(), srcBody);
                callVoid(kFnSetBodyLinearVel, cloned, bodyVecBuf.ptr()->data(), epsF);
                callVoid(kFnGetBodyAngularVel, bodyVecBuf.ptr()->data(), srcBody);
                callVoid(kFnSetBodyAngularVel, cloned, bodyVecBuf.ptr()->data(), epsF);
                *slotArg = 0u;
                callVoid(kFnEnableBodyFlag, cloned, slotArg.ptr());
                callVoid(kFnConfigureCollisionBody, self, cloned);
            }
        }
    }

    for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x5d0u)); ++i) {
        const u32 srcIdx = static_cast<u32>(readS32(addGuestOffset(self, 0x5d4u)) + i + 1);
        u8* const srcSub = readPtr(getBufferElem(addGuestOffset(self, 0x55cu), srcIdx, 4u));
        if (checkRigidBodyRtti(srcSub)) {
            u8* const mainBody =
                readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), static_cast<u32>(i), 4u));
            if (mainBody != nullptr) {
                u8* const cloned = callPtr(kFnCloneRigidBody, srcSub, heap, 0u);
                writePtr(getBufferElem(addGuestOffset(spawned, 0x55cu), static_cast<u32>(i), 4u),
                         cloned);
                if (cloned != nullptr) {
                    callVoid(kFnGetBodyMatrix, bodyMtxBuf.ptr()->data(), srcSub);
                    callVoid(kFnSetBodyMatrix, cloned, bodyMtxBuf.ptr()->data(), 1u);
                    u8* const bindTarget = readPtr(
                        getBufferElem(addGuestOffset(spawned, 0x54cu), static_cast<u32>(i), 4u));
                    callVoid(kFnBindSubBodyToParent, cloned, bindTarget);
                    *slotArg = 39u;
                    callVoid(kFnEnableBodyFlag, cloned, slotArg.ptr());
                    *slotArg = 40u;
                    callVoid(kFnEnableBodyFlag, cloned, slotArg.ptr());
                }
            }
        }
    }

    u8* const spawnedSubMgr = readPtr(addGuestOffset(spawned, 0x448u));
    if (spawnedSubMgr != nullptr) {
        const s32 totalEntries = readS32(addGuestOffset(spawnedSubMgr, 0x48u)) +
                                 readS32(addGuestOffset(spawnedSubMgr, 0x60u));
        callVoid(kFnPrepareSubObjArray, spawned, readS32(addGuestOffset(spawned, 0x5d0u)), heap);
        for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x5d0u)); ++i) {
            u8* const subElem =
                getBufferElem(addGuestOffset(spawned, 0x55cu), static_cast<u32>(i), 4u);
            u8* const extraObj = readPtr(addGuestOffset(spawned, 0x444u));
            const u32 globalParam = callU32(kFnGetGlobalMgrParam, readGuestPtr(kGlobalMgrBe88Addr));
            callVoid(kFnEnqueueCommandSlot, spawnedSubMgr, 0u, readPtr(subElem), spawned,
                     globalParam, addGuestOffset(extraObj, 8u), heap);
            u8* const srcEntry =
                callPtr(kFnGetEntryAt, readPtr(addGuestOffset(self, 0x448u)),
                        static_cast<u32>(readS32(addGuestOffset(self, 0x5d4u)) + i + 1));
            u8* const dstEntry = callPtr(kFnGetEntryAt, spawnedSubMgr, static_cast<u32>(i));
            if (srcEntry != nullptr && dstEntry != nullptr) {
                callVoid(kFnCopyEntryState, dstEntry, srcEntry);
            }
        }
        callVoid(kFnCommitEntryList, spawnedSubMgr, 1u);
        for (s32 i = 0; i < totalEntries; ++i) {
            u8* const payload = callPtr(kFnFindEntryPayloadA, spawnedSubMgr, static_cast<u32>(i));
            callVoid(kFnActivateEntry, payload);
        }
    }

    const f32 constraintParam = readGuestF32(kConstraintParamAddr);
    botw::GuestLocal<std::array<u8, 124>> fixedArgBuf;
    botw::GuestLocal<std::array<u8, 48>> ballArgBuf;
    botw::GuestLocal<std::array<u8, 48>> frameBufA;
    botw::GuestLocal<std::array<u8, 48>> frameBufB;
    botw::GuestLocal<std::array<u8, 12>> pivotBufA;
    botw::GuestLocal<std::array<u8, 12>> pivotBufB;

    for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x5ccu)); ++i) {
        const u32 uIdx = static_cast<u32>(i);
        const u32 prevIdx = static_cast<u32>(i - 1);
        const u32 srcIdx = static_cast<u32>(readS32(addGuestOffset(self, 0x5d4u)) + i + 1);
        if (callS32(kFnHasActiveConstraint, self, srcIdx) == 0) {
            writeU32(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u), 0u);
            callVoid(kFnReleaseConstraintAt, self, srcIdx);
            continue;
        }

        u8* const srcConstraintA = readPtr(getBufferElem(addGuestOffset(self, 0x53cu), srcIdx, 4u));
        if (checkConstraintRtti(srcConstraintA, kRttiFixedGuardAddr, kRttiFixedObjAddr)) {
            callVoid(kFnGetFixedFrames, srcConstraintA, frameBufA.ptr()->data(),
                     frameBufB.ptr()->data());
            u8* const arg = fixedArgBuf.ptr()->data();
            writeU32(addGuestOffset(arg, 0x00u), 0u);
            writeU32(addGuestOffset(arg, 0x04u), 0u);
            writeU32(addGuestOffset(arg, 0x08u), 0u);
            writeU8(addGuestOffset(arg, 0x0cu), 1u);
            writeU8(addGuestOffset(arg, 0x0du), 0u);
            writeF32(addGuestOffset(arg, 0x10u), constraintParam);
            writeU8(addGuestOffset(arg, 0x14u), 1u);
            copyWords(addGuestOffset(arg, 0x18u), kIdentityMtx34Addr, 12u);
            copyWords(addGuestOffset(arg, 0x48u), kIdentityMtx34Addr, 12u);

            if (uIdx == 0u) {
                u8* const body0 = readPtr(readPtr(addGuestOffset(spawned, 0x550u)));
                writePtr(addGuestOffset(arg, 0x00u), body0);
                *slotArg = 1u;
                writePtr(addGuestOffset(arg, 0x04u),
                         callPtr(kFnGetConstraintBody, srcConstraintA, slotArg.ptr()));
                callVoid(kFnCopyMtx34, frameBufA.ptr()->data(), addGuestOffset(arg, 0x18u));
            } else if (uIdx == static_cast<u32>(readS32(addGuestOffset(spawned, 0x5d4u)) + 1)) {
                u8* const bodyPrev =
                    readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), prevIdx, 4u));
                writePtr(addGuestOffset(arg, 0x00u), bodyPrev);
                *slotArg = 1u;
                writePtr(addGuestOffset(arg, 0x04u),
                         callPtr(kFnGetConstraintBody, srcConstraintA, slotArg.ptr()));
                callVoid(kFnCopyMtx34, frameBufA.ptr()->data(), addGuestOffset(arg, 0x18u));
            } else {
                u8* const bodyPrev =
                    readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), prevIdx, 4u));
                writePtr(addGuestOffset(arg, 0x00u), bodyPrev);
                u8* const bodyCur =
                    readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), uIdx, 4u));
                writePtr(addGuestOffset(arg, 0x04u), bodyCur);
                callVoid(kFnCopyMtx34, frameBufA.ptr()->data(), addGuestOffset(arg, 0x18u));
            }
            callVoid(kFnCopyMtx34, frameBufB.ptr()->data(), addGuestOffset(arg, 0x48u));
            writeU8(addGuestOffset(arg, 0x0cu), 0u);

            u8* const dstSlot = getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u);
            u8* const created = callPtr(kFnCreateFixedConstraint, arg, heap);
            writePtr(dstSlot, created);

            u8* const curC = readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
            if (curC != nullptr) {
                if (callS32(kFnIsConstraintEnabled, curC) == 0 ||
                    readU32(addGuestOffset(arg, 0x04u)) == 0u) {
                    if (uIdx == 0u ||
                        uIdx == static_cast<u32>(readS32(addGuestOffset(spawned, 0x5d4u)) + 1)) {
                        u8* const cEnd =
                            readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
                        writeU32(addGuestOffset(cEnd, 0x6cu), kConstraintEndUserDataAddr);
                    }
                    u8* const cRebuild =
                        readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
                    callVoid(kFnRebuildConstraint, cRebuild);
                }
            }
        } else {
            u8* const srcConstraintB =
                readPtr(getBufferElem(addGuestOffset(self, 0x53cu), srcIdx, 4u));
            if (checkConstraintRtti(srcConstraintB, kRttiBallSocketGuardAddr,
                                    kRttiBallSocketObjAddr)) {
                callVoid(kFnGetBallSocketPivots, srcConstraintB, pivotBufA.ptr()->data(),
                         pivotBufB.ptr()->data());
                u8* const arg = ballArgBuf.ptr()->data();
                writeU32(addGuestOffset(arg, 0x00u), 0u);
                writeU32(addGuestOffset(arg, 0x04u), 0u);
                writeU32(addGuestOffset(arg, 0x08u), 0u);
                writeU8(addGuestOffset(arg, 0x0cu), 1u);
                writeU8(addGuestOffset(arg, 0x0du), 0u);
                writeF32(addGuestOffset(arg, 0x10u), constraintParam);
                writeU8(addGuestOffset(arg, 0x14u), 1u);
                copyWords(addGuestOffset(arg, 0x18u), kDefaultVec3Addr, 3u);
                copyWords(addGuestOffset(arg, 0x24u), kDefaultVec3Addr, 3u);

                if (uIdx == 0u) {
                    u8* const body0 = readPtr(readPtr(addGuestOffset(spawned, 0x550u)));
                    writePtr(addGuestOffset(arg, 0x00u), body0);
                    *slotArg = 1u;
                    writePtr(addGuestOffset(arg, 0x04u),
                             callPtr(kFnGetConstraintBody, srcConstraintB, slotArg.ptr()));
                } else if (uIdx == static_cast<u32>(readS32(addGuestOffset(spawned, 0x5d4u)) + 1)) {
                    u8* const bodyPrev =
                        readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), prevIdx, 4u));
                    writePtr(addGuestOffset(arg, 0x00u), bodyPrev);
                    *slotArg = 1u;
                    writePtr(addGuestOffset(arg, 0x04u),
                             callPtr(kFnGetConstraintBody, srcConstraintB, slotArg.ptr()));
                } else {
                    u8* const bodyPrev =
                        readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), prevIdx, 4u));
                    writePtr(addGuestOffset(arg, 0x00u), bodyPrev);
                    u8* const bodyCur =
                        readPtr(getBufferElem(addGuestOffset(spawned, 0x54cu), uIdx, 4u));
                    writePtr(addGuestOffset(arg, 0x04u), bodyCur);
                }

                for (u32 w = 0u; w < 3u; ++w) {
                    writeU32(addGuestOffset(arg, 0x18u + w * 4u),
                             readU32(addGuestOffset(pivotBufA.ptr()->data(), w * 4u)));
                    writeU32(addGuestOffset(arg, 0x24u + w * 4u),
                             readU32(addGuestOffset(pivotBufB.ptr()->data(), w * 4u)));
                }
                writeU8(addGuestOffset(arg, 0x0cu), 0u);

                u8* const dstSlot = getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u);
                u8* const created = callPtr(kFnCreateBallSocketConstraint, arg, heap);
                writePtr(dstSlot, created);

                u8* const curC = readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
                if (curC != nullptr) {
                    if (callS32(kFnIsConstraintEnabled, curC) == 0 ||
                        readU32(addGuestOffset(arg, 0x04u)) == 0u) {
                        if (uIdx == 0u ||
                            uIdx ==
                                static_cast<u32>(readS32(addGuestOffset(spawned, 0x5d4u)) + 1)) {
                            u8* const cEnd =
                                readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
                            writeU32(addGuestOffset(cEnd, 0x6cu), kConstraintEndUserDataAddr);
                        }
                        u8* const cRebuild =
                            readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
                        callVoid(kFnRebuildConstraint, cRebuild);
                    }
                }
            }
        }

        if (uIdx == 0u) {
            u8* const dstPair0 = readPtr(addGuestOffset(spawned, 0x5a0u));
            callVoid(kFnMakeTranslationMtx, dstPair0, zeroF, readF32(addGuestOffset(self, 0x5e0u)),
                     zeroF);
            writeIdentityMtx34(addGuestOffset(readPtr(addGuestOffset(spawned, 0x5a0u)), 0x30u));
        } else {
            u8* const dstPair = getBufferElem(addGuestOffset(spawned, 0x59cu), uIdx, 96u);
            u8* const srcPair = getBufferElem(addGuestOffset(self, 0x59cu), srcIdx, 96u);
            callVoid(kFnCopyMtx34, srcPair, dstPair);

            u8* const dstPair2 = getBufferElem(addGuestOffset(spawned, 0x59cu), uIdx, 96u);
            u8* const srcPair2 = getBufferElem(addGuestOffset(self, 0x59cu), srcIdx, 96u);
            callVoid(kFnCopyMtx34, addGuestOffset(srcPair2, 0x30u),
                     addGuestOffset(dstPair2, 0x30u));
        }

        if (srcIdx == 0u || srcIdx == static_cast<u32>(readS32(addGuestOffset(self, 0x5ccu)) - 1)) {
            const u32 endSlot = srcIdx != 0u ? 1u : 0u;
            u8* const movedC = readPtr(getBufferElem(addGuestOffset(spawned, 0x53cu), uIdx, 4u));
            writePtr(addGuestOffset(spawned, 0x574u + endSlot * 4u), movedC);
            for (u32 w = 0u; w < 3u; ++w) {
                writeU32(addGuestOffset(spawned, 0x5a4u + endSlot * 12u + w * 4u),
                         readU32(addGuestOffset(self, 0x5a4u + endSlot * 12u + w * 4u)));
            }
            callVoid(kFnCopyBoltHandle, addGuestOffset(spawned, 0x57cu + endSlot * 12u),
                     addGuestOffset(self, 0x57cu + endSlot * 12u));
            callVoid(kFnClearBoltHandle, addGuestOffset(self, 0x57cu + endSlot * 12u));
        }
        callVoid(kFnReleaseConstraintAt, self, srcIdx);
    }

    {
        const f32 cutLen = static_cast<f32>(readS32(addGuestOffset(self, 0x5d4u)) + 1) *
                           readF32(addGuestOffset(self, 0x5dcu));
        const s32 baseBone = fctiwzF32(cutLen / readF32(addGuestOffset(self, 0x5ecu)));
        for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x56cu)); ++i) {
            const s32 maxSrcBone = readS32(addGuestOffset(self, 0x56cu)) - 1;
            s32 srcBone = baseBone + i;
            if (srcBone > maxSrcBone) {
                srcBone = maxSrcBone;
            }
            u8* const dstMtx =
                getBufferElem(addGuestOffset(spawned, 0x56cu), static_cast<u32>(i), 48u);
            u8* const srcMtx =
                getBufferElem(addGuestOffset(self, 0x56cu), static_cast<u32>(srcBone), 48u);
            callVoid(kFnCopyMtx34, srcMtx, dstMtx);
        }
    }

    for (s32 i = 0; i < readS32(addGuestOffset(spawned, 0x5d0u)); ++i) {
        const u32 srcIdx = static_cast<u32>(readS32(addGuestOffset(self, 0x5d4u)) + i + 1);
        u8* const mainBody = readPtr(getBufferElem(addGuestOffset(self, 0x54cu), srcIdx, 4u));
        if (mainBody != nullptr) {
            callVoid(kFnDetachRigidBody, mainBody);
            u8* const dstBackup = getBufferElem(addGuestOffset(self, 0x554u), srcIdx, 4u);
            u8* const srcMain = getBufferElem(addGuestOffset(self, 0x54cu), srcIdx, 4u);
            writeU32(dstBackup, readU32(srcMain));
            writeU32(getBufferElem(addGuestOffset(self, 0x54cu), srcIdx, 4u), 0u);
        }

        u8* const subBody = readPtr(getBufferElem(addGuestOffset(self, 0x55cu), srcIdx, 4u));
        if (subBody != nullptr) {
            callVoid(kFnDetachRigidBody, subBody);
            u8* const dstSubBackup = getBufferElem(addGuestOffset(self, 0x564u), srcIdx, 4u);
            u8* const srcSub = getBufferElem(addGuestOffset(self, 0x55cu), srcIdx, 4u);
            writeU32(dstSubBackup, readU32(srcSub));
            writeU32(getBufferElem(addGuestOffset(self, 0x55cu), srcIdx, 4u), 0u);
        }

        u8* const selfSubMgr = readPtr(addGuestOffset(self, 0x448u));
        if (selfSubMgr != nullptr) {
            u8* const entry = callPtr(kFnGetEntryAt, selfSubMgr, srcIdx);
            if (entry != nullptr) {
                callVoid(kFnActivateEntry, entry);
            }
        }
    }

    writeU8(addGuestOffset(spawned, 0x5bcu), readU8(addGuestOffset(self, 0x5bcu)));
    writeU8(addGuestOffset(spawned, 0x5fbu), 0u);
    writeU32(addGuestOffset(spawned, 0x5c0u), readU32(addGuestOffset(self, 0x5c0u)));
    writeU8(addGuestOffset(spawned, 0x5fau), 1u);
    writeU8(addGuestOffset(spawned, 0x62eu), readU8(addGuestOffset(self, 0x62eu)));
    writeU8(addGuestOffset(spawned, 0x5fdu), readU8(addGuestOffset(self, 0x5fdu)));
    if (readU8(addGuestOffset(self, 0x5fdu)) != 0u) {
        const s32 cause = readS32(addGuestOffset(self, 0x610u));
        const u32 endFlag = (cause == 4 || cause == 5) ? 1u : 0u;
        callVoid(kFnApplyCutEndState, spawned, endFlag);
    }
    writeU8(addGuestOffset(spawned, 0x5feu), 1u);
    callVoid(kFnNotifyActorSplitReady, spawned);
    callVoid(kFnFinalizeActorSpawn, addGuestOffset(self, 0x664u));
    return 1u;
#else
    (void)self;
    return 0u;
#endif
}

void updateRopeBoneMatrices_03387588(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0338b6e8p3;

    const f32 oneF = readGuestF32(kOneF32Addr);
    const f32 zeroF = readGuestF32(kZeroF32Addr);
    f32 lastAxisX = oneF;
    f32 lastAxisY = zeroF;
    f32 lastAxisZ = zeroF;

    u8* const holder = readPtr(addGuestOffset(readPtr(addGuestOffset(self, 0x39cu)), 0x78u));
    const u32 paramCap = readU32(addGuestOffset(holder, 0x240u));
    u8* paramSlot = readPtr(addGuestOffset(holder, 0x244u));
    if (paramCap > 50u) {
        paramSlot = addGuestOffset(paramSlot, 200u);
    }
    u8* const paramObj = readPtr(paramSlot);
    const u8 hasTailCap = readU8(addGuestOffset(paramObj, 0x7cu));

    bool hitEnd = false;
    const f32 halfPiF = readGuestF32(kHalfPiF32Addr);
    const f32 halfF = readGuestF32(kHalfF32Addr);
    const f32 fracThreshF = readGuestF32(kTailCapFracThreshAddr);
    const f32 tailScaleF = readGuestF32(kTailScaleFactorAddr);
    const f32 piF = readGuestF32(kPiF32Addr);
    const f32 threeF = readGuestF32(kThreeF32Addr);

    botw::GuestLocal<botw::be<s32>> segIdxLoc;
    botw::GuestLocal<botw::be<f32>> fracLoc;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> p0Buf;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> p1Buf;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> p2Buf;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> vecBufA;
    botw::GuestLocal<std::array<botw::be<f32>, 3>> vecBufB;
    botw::GuestLocal<std::array<u8, 48>> rotMtxBuf;

    for (s32 boneIdx = 0; boneIdx < readS32(addGuestOffset(self, 0x56cu)); ++boneIdx) {
        const u32 uBone = static_cast<u32>(boneIdx);
        const u32 uPrev = static_cast<u32>(boneIdx - 1);
        const u32 uPrev2 = static_cast<u32>(boneIdx - 2);

        callVoid(kFnCalcBoneSegAndFrac, self, segIdxLoc.ptr(), fracLoc.ptr(), boneIdx);

        const s32 lastSeg = readS32(addGuestOffset(self, 0x5d4u));
        s32 segIdx = static_cast<s32>(*segIdxLoc);
        const s32 maxSeg = lastSeg + 1;
        bool pastEnd = segIdx > maxSeg;
        if (hasTailCap != 0u && segIdx > lastSeg && static_cast<f32>(*fracLoc) > fracThreshF) {
            pastEnd = true;
        }

        if (pastEnd) {
            bool collapseTail = false;
            if (boneIdx > 1) {
                u8* const prevMtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
                const f32 c0x = readF32(prevMtx);
                const f32 c0y = readF32(addGuestOffset(prevMtx, 16u));
                const f32 c0z = readF32(addGuestOffset(prevMtx, 32u));
                if (c0x != zeroF || c0y != zeroF || c0z != zeroF) {
                    segIdx = (hasTailCap != 0u) ? lastSeg : maxSeg;
                    *segIdxLoc = segIdx;
                    *fracLoc = oneF;
                    hitEnd = true;
                } else {
                    collapseTail = true;
                }
            } else if (boneIdx == 0) {
                (*vecBufA)[0] = readF32(addGuestOffset(self, 0x204u));
                (*vecBufA)[1] = readF32(addGuestOffset(self, 0x214u));
                (*vecBufA)[2] = readF32(addGuestOffset(self, 0x224u));
                u8* const mtx0 = readPtr(addGuestOffset(self, 0x570u));
                callVoid(kFnMakeScalePosMtx, mtx0, guestPtr(kDefaultVec3Addr), vecBufA.ptr());
                continue;
            } else {
                collapseTail = true;
            }

            if (collapseTail) {
                u8* const curMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
                u8* const prevMtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
                callVoid(kFnCopyMtx34, prevMtx, curMtx);
                if (uBone == static_cast<u32>(readS32(addGuestOffset(self, 0x56cu)) - 1)) {
                    u8* const lastMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
                    const f32 tailOffset = readF32(addGuestOffset(paramObj, 0xbcu));
                    callVoid(kFnTranslateMtx34, lastMtx, lastMtx, lastAxisX * tailOffset,
                             lastAxisY * tailOffset, lastAxisZ * tailOffset);
                    scaleMtxCol1And2(self, uBone, tailScaleF);
                }
                continue;
            }
        } else {
            writeIdentityMtx34(getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u));
            segIdx = static_cast<s32>(*segIdxLoc);
        }

        callVoid(kFnGetBezierControlPts, self, segIdx, p0Buf.ptr(), p1Buf.ptr(), p2Buf.ptr());

        const f32 t = static_cast<f32>(*fracLoc);
        const f32 omt = oneF - t;
        const f32 w0 = omt * omt;
        const f32 omtT = omt * t;
        const f32 w1 = omtT + omtT;
        const f32 w2 = t * t;

        const f32 p0x = static_cast<f32>((*p0Buf)[0]);
        const f32 p0y = static_cast<f32>((*p0Buf)[1]);
        const f32 p0z = static_cast<f32>((*p0Buf)[2]);
        const f32 p1x = static_cast<f32>((*p1Buf)[0]);
        const f32 p1y = static_cast<f32>((*p1Buf)[1]);
        const f32 p1z = static_cast<f32>((*p1Buf)[2]);
        const f32 p2x = static_cast<f32>((*p2Buf)[0]);
        const f32 p2y = static_cast<f32>((*p2Buf)[1]);
        const f32 p2z = static_cast<f32>((*p2Buf)[2]);

        const f32 posX = (f32MulNoFma(p0x, w0) + f32MulNoFma(p1x, w1)) + f32MulNoFma(p2x, w2);
        const f32 posY = (f32MulNoFma(p0y, w0) + f32MulNoFma(p1y, w1)) + f32MulNoFma(p2y, w2);
        const f32 posZ = (f32MulNoFma(p0z, w0) + f32MulNoFma(p1z, w1)) + f32MulNoFma(p2z, w2);

        if (boneIdx == 0) {
            f32 dirX = p2x - p1x;
            f32 dirY = p2y - p1y;
            f32 dirZ = p2z - p1z;
            normalizeVec3InPlace(dirX, dirY, dirZ, zeroF, halfF, threeF);
            (*vecBufA)[0] = oneF;
            (*vecBufA)[1] = zeroF;
            (*vecBufA)[2] = zeroF;
            (*vecBufB)[0] = dirX;
            (*vecBufB)[1] = dirY;
            (*vecBufB)[2] = dirZ;
            u8* const curMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
            if (callS32(kFnMakeRotFromTwoVecs, curMtx, vecBufA.ptr(), vecBufB.ptr()) == 0) {
                (*vecBufA)[0] = zeroF;
                (*vecBufA)[1] = zeroF;
                (*vecBufA)[2] = halfPiF;
                callVoid(kFnMakeEulerMtx, getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u),
                         vecBufA.ptr());
            }
            u8* const dstMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
            writeF32(addGuestOffset(dstMtx, 12u), posX);
            writeF32(addGuestOffset(dstMtx, 28u), posY);
            writeF32(addGuestOffset(dstMtx, 44u), posZ);
            continue;
        }

        u8* const prevMtxPos = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        const f32 prevPosX = readF32(addGuestOffset(prevMtxPos, 12u));
        const f32 prevPosY = readF32(addGuestOffset(prevMtxPos, 28u));
        const f32 prevPosZ = readF32(addGuestOffset(prevMtxPos, 44u));

        f32 dirX = hitEnd ? (p2x - p1x) : (posX - prevPosX);
        f32 dirY = hitEnd ? (p2y - p1y) : (posY - prevPosY);
        f32 dirZ = hitEnd ? (p2z - p1z) : (posZ - prevPosZ);
        normalizeVec3InPlace(dirX, dirY, dirZ, zeroF, halfF, threeF);

        (*vecBufA)[0] = oneF;
        (*vecBufA)[1] = zeroF;
        (*vecBufA)[2] = zeroF;
        if (boneIdx > 1) {
            u8* const prev2Mtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev2, 48u);
            (*vecBufA)[0] = readF32(prev2Mtx);
            (*vecBufA)[1] = readF32(addGuestOffset(prev2Mtx, 16u));
            (*vecBufA)[2] = readF32(addGuestOffset(prev2Mtx, 32u));
        }
        (*vecBufB)[0] = dirX;
        (*vecBufB)[1] = dirY;
        (*vecBufB)[2] = dirZ;

        const s32 rotOk =
            callS32(kFnMakeRotFromTwoVecs, rotMtxBuf.ptr()->data(), vecBufA.ptr(), vecBufB.ptr());
        if (rotOk == 0) {
            if (boneIdx > 1) {
                u8* const prev2Mtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev2, 48u);
                (*vecBufA)[0] = readF32(addGuestOffset(prev2Mtx, 8u));
                (*vecBufA)[1] = readF32(addGuestOffset(prev2Mtx, 24u));
                (*vecBufA)[2] = readF32(addGuestOffset(prev2Mtx, 40u));
                callVoid(kFnMakeAxisAngleMtx, rotMtxBuf.ptr()->data(), vecBufA.ptr(), piF);
                u8* const p2 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev2, 48u);
                u8* const p1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
                callVoid(kFnMulMtx34, rotMtxBuf.ptr()->data(), p2, p1);
            } else {
                (*vecBufA)[0] = zeroF;
                (*vecBufA)[1] = zeroF;
                (*vecBufA)[2] = piF;
                callVoid(kFnMakeEulerMtx, rotMtxBuf.ptr()->data(), vecBufA.ptr());
                u8* const p1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
                callVoid(kFnCopyMtx34, rotMtxBuf.ptr()->data(), p1);
            }
        } else if (boneIdx > 1) {
            u8* const p2 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev2, 48u);
            u8* const p1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
            callVoid(kFnMulMtx34, rotMtxBuf.ptr()->data(), p2, p1);
        } else {
            u8* const p1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
            callVoid(kFnCopyMtx34, rotMtxBuf.ptr()->data(), p1);
        }

        u8* const mPrev0 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        f32 c0x = readF32(mPrev0);
        f32 c0y = readF32(addGuestOffset(mPrev0, 16u));
        f32 c0z = readF32(addGuestOffset(mPrev0, 32u));

        u8* const mPrev1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        f32 c1x = readF32(addGuestOffset(mPrev1, 4u));
        f32 c1y = readF32(addGuestOffset(mPrev1, 20u));
        f32 c1z = readF32(addGuestOffset(mPrev1, 36u));

        u8* const mPrev2 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        f32 c2x = readF32(addGuestOffset(mPrev2, 8u));
        f32 c2y = readF32(addGuestOffset(mPrev2, 24u));
        f32 c2z = readF32(addGuestOffset(mPrev2, 40u));

        normalizeVec3InPlace(c0x, c0y, c0z, zeroF, halfF, threeF);
        normalizeVec3InPlace(c1x, c1y, c1z, zeroF, halfF, threeF);
        normalizeVec3InPlace(c2x, c2y, c2z, zeroF, halfF, threeF);

        u8* const wPrev0 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        writeF32(wPrev0, c0x);
        writeF32(addGuestOffset(wPrev0, 16u), c0y);
        writeF32(addGuestOffset(wPrev0, 32u), c0z);

        u8* const wPrev1 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        writeF32(addGuestOffset(wPrev1, 4u), c1x);
        writeF32(addGuestOffset(wPrev1, 20u), c1y);
        writeF32(addGuestOffset(wPrev1, 36u), c1z);

        u8* const wPrev2 = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        writeF32(addGuestOffset(wPrev2, 8u), c2x);
        writeF32(addGuestOffset(wPrev2, 24u), c2y);
        writeF32(addGuestOffset(wPrev2, 40u), c2z);

        u8* const wPrevT = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
        writeF32(addGuestOffset(wPrevT, 12u), prevPosX);
        writeF32(addGuestOffset(wPrevT, 28u), prevPosY);
        writeF32(addGuestOffset(wPrevT, 44u), prevPosZ);

        if (hitEnd) {
            u8* const curMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
            u8* const prevMtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
            callVoid(kFnCopyMtx34, prevMtx, curMtx);

            u8* const curZero = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
            writeU32(curZero, readGuestU32(kDefaultVec3Addr));
            writeU32(addGuestOffset(curZero, 16u), readGuestU32(kDefaultVec3Addr + 4u));
            writeU32(addGuestOffset(curZero, 32u), readGuestU32(kDefaultVec3Addr + 8u));

            u8* const prevAxis = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
            lastAxisX = readF32(prevAxis);
            lastAxisY = readF32(addGuestOffset(prevAxis, 16u));
            lastAxisZ = readF32(addGuestOffset(prevAxis, 32u));
        } else if (uBone == static_cast<u32>(readS32(addGuestOffset(self, 0x56cu)) - 1)) {
            u8* const curMtx = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
            u8* const prevMtx = getBufferElem(addGuestOffset(self, 0x56cu), uPrev, 48u);
            callVoid(kFnCopyMtx34, prevMtx, curMtx);
        }

        u8* const curPos = getBufferElem(addGuestOffset(self, 0x56cu), uBone, 48u);
        writeF32(addGuestOffset(curPos, 12u), posX);
        writeF32(addGuestOffset(curPos, 28u), posY);
        writeF32(addGuestOffset(curPos, 44u), posZ);
    }

    if (readU8(addGuestOffset(self, 0x5c4u)) != 0u) {
        const f32 thinScale = readGuestF32(kThinScaleFactorAddr);
        for (s32 i = 0; i < readS32(addGuestOffset(self, 0x56cu)); ++i) {
            scaleMtxCol1And2(self, static_cast<u32>(i), thinScale);
        }
    }

    if (readU8(addGuestOffset(self, 0x5c5u)) != 0u) {
        const f32 totalLen = callF32(kFnGetChainBaseLen, self);
        const f32 q =
            (totalLen + readGuestF32(kTaperOffsetAddr)) / readF32(addGuestOffset(self, 0x5ecu));
        s32 floorQ = fctiwzF32(q);
        if (static_cast<f32>(floorQ) != q && q < zeroF) {
            --floorQ;
        }
        const s32 segCount = floorQ + 1;
        const s32 loopCount = segCount + 3;
        if (loopCount > 0) {
            const f32 denomF = static_cast<f32>(segCount);
            for (s32 i = 0; i < loopCount; ++i) {
                f32 ratio = static_cast<f32>(segCount - i) / denomF;
                if (ratio < zeroF) {
                    ratio = zeroF;
                } else if (ratio > oneF) {
                    ratio = oneF;
                }
                scaleMtxCol1And2(self, static_cast<u32>(i), ratio);
            }
        }
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0337e098, &ksys::splitChainActor_0337e098);
BOTW_EXPORT(0x03387588, &ksys::updateRopeBoneMatrices_03387588);
