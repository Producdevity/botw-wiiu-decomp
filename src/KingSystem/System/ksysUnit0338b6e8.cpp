#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace ksys {

namespace {

constexpr u32 kUnit0338b6e8FnGetDefaultHeap = 0x030aa1acu;
constexpr u32 kUnit0338b6e8FnUnlockCriticalSection = 0x030bb69cu;
constexpr u32 kUnit0338b6e8FnGetNameSafeString = 0x030e0578u;
constexpr u32 kUnit0338b6e8FnGetActorMtxPtr = 0x030e3a9cu;
constexpr u32 kUnit0338b6e8FnLookupNodeMtx = 0x030e5e08u;
constexpr u32 kUnit0338b6e8FnActivateEntry = 0x031950c8u;
constexpr u32 kUnit0338b6e8FnDestroyObject = 0x031f9d70u;
constexpr u32 kUnit0338b6e8FnInitActorHandle = 0x031f9dc0u;
constexpr u32 kUnit0338b6e8FnFindEntryPayloadA = 0x032a12a0u;
constexpr u32 kUnit0338b6e8FnEnqueueCommandSlot = 0x032a20b0u;
constexpr u32 kUnit0338b6e8FnFinalizeCommandMgr = 0x032a26f4u;
constexpr u32 kUnit0338b6e8FnLookupSubShapeA = 0x0337a21cu;
constexpr u32 kUnit0338b6e8FnLookupSubShapeB = 0x0337a2ecu;
constexpr u32 kUnit0338b6e8FnConfigureChainBody = 0x0337a3bcu;
constexpr u32 kUnit0338b6e8FnPrepareConstraintMgr = 0x0337a490u;
constexpr u32 kUnit0338b6e8FnApplyChainMode = 0x0337a4a8u;
constexpr u32 kUnit0338b6e8FnGetSwayFactor = 0x0337b7b4u;
constexpr u32 kUnit0338b6e8FnComputeSwayVec = 0x0337b854u;
constexpr u32 kUnit0338b6e8FnGetEndpointTarget = 0x0337d870u;
constexpr u32 kUnit0338b6e8FnIsInternalBody = 0x03380694u;
constexpr u32 kUnit0338b6e8FnCopyLookupEntry = 0x033806a8u;
constexpr u32 kUnit0338b6e8FnQueryJointAnchor = 0x03380738u;
constexpr u32 kUnit0338b6e8FnComputeAnchorFrame = 0x033807a8u;
constexpr u32 kUnit0338b6e8FnApplyJointTransform = 0x03380a34u;
constexpr u32 kUnit0338b6e8FnGetAnchorBody = 0x03385388u;
constexpr u32 kUnit0338b6e8FnResolveBodyMtx = 0x0339bae0u;
constexpr u32 kUnit0338b6e8FnGetBodyNameObj = 0x033a556cu;
constexpr u32 kUnit0338b6e8FnFinalizeConstraint = 0x034583fcu;
constexpr u32 kUnit0338b6e8FnAttachConstraintBody = 0x03458a10u;
constexpr u32 kUnit0338b6e8FnDetachConstraintBody = 0x03458a3cu;
constexpr u32 kUnit0338b6e8FnGetConstraintBody = 0x03458d18u;
constexpr u32 kUnit0338b6e8FnIsConstraintInvalid = 0x03458d44u;
constexpr u32 kUnit0338b6e8FnCreateConstraint = 0x034598acu;
constexpr u32 kUnit0338b6e8FnComputeTypeBFrame = 0x0345a03cu;
constexpr u32 kUnit0338b6e8FnSetTypeBPivots = 0x0345a0e8u;
constexpr u32 kUnit0338b6e8FnGetTypeBPivots = 0x0345a19cu;
constexpr u32 kUnit0338b6e8FnSubmitTransformTripleA = 0x0345b054u;
constexpr u32 kUnit0338b6e8FnSetTypeAFrames = 0x0345b0e8u;
constexpr u32 kUnit0338b6e8FnGetTypeAVecs = 0x0345b160u;
constexpr u32 kUnit0338b6e8FnGetTypeAFrames = 0x0345b18cu;
constexpr u32 kUnit0338b6e8FnGetBodyMtx = 0x03488a30u;
constexpr u32 kUnit0338b6e8FnGetBodyPos = 0x0348957cu;
constexpr u32 kUnit0338b6e8FnGetShapeFloat = 0x0348cd20u;
constexpr u32 kUnit0338b6e8FnBindBodyShape = 0x0348d500u;
constexpr u32 kUnit0338b6e8FnGetShapeRadius = 0x03491480u;
constexpr u32 kUnit0338b6e8FnGetShapeEndpoints = 0x03491488u;
constexpr u32 kUnit0338b6e8FnCloneShape = 0x034928d8u;
constexpr u32 kUnit0338b6e8FnGetBodyWorldMtx = 0x034aaa48u;
constexpr u32 kUnit0338b6e8FnGetPhysicsSystemCtx = 0x0367a1a0u;
constexpr u32 kUnit0338b6e8FnLockProcLink = 0x0378d87cu;
constexpr u32 kUnit0338b6e8FnResolveProcLink = 0x0378d8dcu;
constexpr u32 kUnit0338b6e8FnResetProcLink = 0x0378da14u;
constexpr u32 kUnit0338b6e8FnIsProcLinkValid = 0x0378da88u;
constexpr u32 kUnit0338b6e8FnVec3Length = 0x03c6fcf0u;
constexpr u32 kUnit0338b6e8FnMtxRotateVec = 0x03c6fe08u;
constexpr u32 kUnit0338b6e8FnMtxCopy = 0x03c6fe5cu;
constexpr u32 kUnit0338b6e8FnMtxSetTrans = 0x03c7006cu;
constexpr u32 kUnit0338b6e8FnApproxCos = 0x04210d48u;
constexpr u32 kUnit0338b6e8FnAcosf = 0x04211114u;

constexpr u32 kUnit0338b6e8SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit0338b6e8NullCharAddr = 0x10263a00u;
constexpr u32 kUnit0338b6e8Pair6fd0Addr = 0x102b6fd0u;
constexpr u32 kUnit0338b6e8Pair6fd8Addr = 0x102b6fd8u;
constexpr u32 kUnit0338b6e8Pair6fe0Addr = 0x102b6fe0u;
constexpr u32 kUnit0338b6e8ActorRttiBaseAddr = 0x102b7190u;
constexpr u32 kUnit0338b6e8JointRttiBaseAddr = 0x102b71e0u;
constexpr u32 kUnit0338b6e8ZeroF32Addr = 0x102b7278u;
constexpr u32 kUnit0338b6e8OneF32Addr = 0x102b727cu;
constexpr u32 kUnit0338b6e8HalfF32Addr = 0x102b7280u;
constexpr u32 kUnit0338b6e8ThreeF32Addr = 0x102b728cu;
constexpr u32 kUnit0338b6e8InitParamAAddr = 0x102b72b0u;
constexpr u32 kUnit0338b6e8InitParamBAddr = 0x102b72b4u;
constexpr u32 kUnit0338b6e8InitParamCAddr = 0x102b72b8u;
constexpr u32 kUnit0338b6e8U32ToF64BiasAddr = 0x102b72c0u;
constexpr u32 kUnit0338b6e8HalfScaleAddr = 0x102b72ccu;
constexpr u32 kUnit0338b6e8CosLimitAddr = 0x102b73bcu;
constexpr u32 kUnit0338b6e8NodeKeyStartAddr = 0x102b73c0u;
constexpr u32 kUnit0338b6e8NameSubstrStartAddr = 0x102b73c4u;
constexpr u32 kUnit0338b6e8NameMatchEndAAddr = 0x102b73d0u;
constexpr u32 kUnit0338b6e8NameMatchEndBAddr = 0x102b73e0u;
constexpr u32 kUnit0338b6e8NodeKeyEndAltAddr = 0x102b73f0u;
constexpr u32 kUnit0338b6e8NodeKeyEndAddr = 0x102b73fcu;
constexpr u32 kUnit0338b6e8DefaultHeapMgrAddr = 0x1046c8b0u;
constexpr u32 kUnit0338b6e8PhysicsSysGlobalAddr = 0x1047be88u;
constexpr u32 kUnit0338b6e8ActorRttiGuardAddr = 0x10485cd8u;
constexpr u32 kUnit0338b6e8ActorRttiInfoAddr = 0x10485cdcu;
constexpr u32 kUnit0338b6e8JointTypeBGuardAddr = 0x104871ecu;
constexpr u32 kUnit0338b6e8JointTypeAGuardAddr = 0x1048731cu;
constexpr u32 kUnit0338b6e8JointTypeAInfoAddr = 0x10489ac8u;
constexpr u32 kUnit0338b6e8JointTypeBInfoAddr = 0x10492624u;
constexpr u32 kUnit0338b6e8IdentityMtxAddr = 0x10549864u;
constexpr u32 kUnit0338b6e8AnchorDescAddr = 0x10549dd0u;

constexpr s32 kUnit0338b6e8MaxStrScan = 0x80000;

struct Unit0338b6e8SafeString {
    botw::gptr<u8> stringTop;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(Unit0338b6e8SafeString, 0x08);
BOTW_CHECK_OFFSET(Unit0338b6e8SafeString, vtblAddr, 0x04);

struct Unit0338b6e8Vec3f {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Unit0338b6e8Vec3f, 0x0c);

struct Unit0338b6e8ConstraintDesc {
    botw::gptr<u8> bodyA;
    botw::gptr<u8> bodyB;
    botw::be<u32> mode;
    u8 flagC;
    u8 flagD;
    BOTW_PAD(0x0e, 0x02);
    botw::be<u32> param10;
    u8 flag14;
    BOTW_PAD(0x15, 0x03);
    botw::be<u32> pivotAX;
    botw::be<u32> pivotAY;
    botw::be<u32> pivotAZ;
    botw::be<u32> pivotBX;
    botw::be<u32> pivotBY;
    botw::be<u32> pivotBZ;
};
BOTW_CHECK_SIZE(Unit0338b6e8ConstraintDesc, 0x30);
BOTW_CHECK_OFFSET(Unit0338b6e8ConstraintDesc, param10, 0x10);
BOTW_CHECK_OFFSET(Unit0338b6e8ConstraintDesc, flag14, 0x14);
BOTW_CHECK_OFFSET(Unit0338b6e8ConstraintDesc, pivotAX, 0x18);
BOTW_CHECK_OFFSET(Unit0338b6e8ConstraintDesc, pivotBX, 0x24);

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

inline void writeGuestU32(u32 addr, u32 value) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
#else
    (void)addr;
    (void)value;
#endif
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u8* readPtr(const u8* ptr) { return *reinterpret_cast<const botw::gptr<u8>*>(ptr); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writePtr(u8* ptr, u8* value) { *reinterpret_cast<botw::gptr<u8>*>(ptr) = value; }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline void copyPair64(u8* dst, const u8* src) {
    copyRawU32(dst + 0x00u, src + 0x00u);
    copyRawU32(dst + 0x04u, src + 0x04u);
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

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtblAddr = readU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOffset;
    (void)slotOffset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

inline u32 negF32Bits(u32 bits) { return bits ^ 0x80000000u; }

inline f32 negF32(f32 value) { return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u); }

inline s32 fctiwzToS32(f32 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (wide <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(wide);
}

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    const f32 halfEst = est * halfConst;
    const f32 estSq = est * est;
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline f32 vec3DotSq(f32 x, f32 y, f32 z) {
    const f32 yy = y * y;
    const f32 xxyy = std::fmaf(x, x, yy);
    return std::fmaf(z, z, xxyy);
}

inline f32 vec3Dot(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    return std::fmaf(az, bz, ax * bx + ay * by);
}

inline void writeVec3f(u8* dst, f32 x, f32 y, f32 z) {
    writeF32(dst + 0x00u, x);
    writeF32(dst + 0x04u, y);
    writeF32(dst + 0x08u, z);
}

inline void readVec3f(const u8* src, f32& outX, f32& outY, f32& outZ) {
    outX = readF32(src + 0x00u);
    outY = readF32(src + 0x04u);
    outZ = readF32(src + 0x08u);
}

inline void writeMtxTransRaw(u8* dst, const u8* mtx) {
    copyRawU32(dst + 0x00u, mtx + 0x0cu);
    copyRawU32(dst + 0x04u, mtx + 0x1cu);
    copyRawU32(dst + 0x08u, mtx + 0x2cu);
}

inline void writeMtxTransColRaw(u8* dst, const u8* src) {
    copyRawU32(dst + 0x0cu, src + 0x00u);
    copyRawU32(dst + 0x1cu, src + 0x04u);
    copyRawU32(dst + 0x2cu, src + 0x08u);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
#if BOTW_GUEST_LAYOUT
    const u32 dataAddr = readU32(bufHeader + 0x04u);
    const u32 elemAddr = index < count ? dataAddr + index * stride : dataAddr;
    return elemAddr != 0u ? botw::guest_to_host<u8>(elemAddr) : nullptr;
#else
    u8* const data = readPtr(bufHeader + 0x04u);
    return index < count ? data + index * stride : data;
#endif
}

inline u8* getParamEntry(const u8* self) {
    const u8* const owner = readPtr(self + 0x39cu);
    const u8* const desc = readPtr(owner + 0x78u);
    return readPtr(getBufferElem(desc + 0x240u, 50u, 4u));
}

inline u8* allocFromHeap(u8* heapArg, u32 byteSize) {
    u8* heap = heapArg;
    if (heap == nullptr) {
        heap =
            callPtr(kUnit0338b6e8FnGetDefaultHeap, readGuestPtr(kUnit0338b6e8DefaultHeapMgrAddr));
    }
    return vcallAt<u8*>(heap, 0x0cu, 0x34u, byteSize, 4u);
}

inline void allocU32Buffer(u8* self, u32 countOff, u32 bufOff, s32 count, u8* heapArg) {
    if (count <= 0) {
        return;
    }
    u8* const mem = allocFromHeap(heapArg, static_cast<u32>(count) * 4u);
    if (mem != nullptr) {
        writeS32(self + countOff, count);
        writePtr(self + bufOff, mem);
    }
}

inline void clearU32Buffer(const u8* self, u32 countOff, u32 bufOff) {
    const s32 count = readS32(self + countOff);
    if (count <= 0) {
        return;
    }
    u8* const data = readPtr(self + bufOff);
    for (s32 idx = 0; idx < count; ++idx) {
        writeU32(data + static_cast<u32>(idx) * 4u, 0u);
    }
}

inline void writePointIdentityFrame(u8* pairBase) {
    const u8* const pair6fd0 = guestPtr(kUnit0338b6e8Pair6fd0Addr);
    const u8* const pair6fd8 = guestPtr(kUnit0338b6e8Pair6fd8Addr);
    const u8* const pair6fe0 = guestPtr(kUnit0338b6e8Pair6fe0Addr);
    copyPair64(pairBase + 0x30u, pair6fd8);
    copyPair64(pairBase + 0x38u, pair6fd0);
    copyPair64(pairBase + 0x40u, pair6fe0);
    copyPair64(pairBase + 0x48u, pair6fd0);
    copyPair64(pairBase + 0x50u, pair6fd0);
    copyPair64(pairBase + 0x58u, pair6fd8);
}

inline bool checkJointRtti(u8* joint, u32 guardAddr, u32 infoAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(infoAddr, kUnit0338b6e8JointRttiBaseAddr);
        writeGuestU32(guardAddr, 1u);
    }
    if (joint == nullptr) {
        return false;
    }
    return vcallAt<u32>(joint, 0x78u, 0x0cu, guestPtr(infoAddr)) != 0u;
}

inline f32 calcVec3Dist(const Unit0338b6e8Vec3f& lhs, const Unit0338b6e8Vec3f& rhs) {
    botw::GuestLocal<Unit0338b6e8Vec3f> diff;
    diff->x = static_cast<f32>(lhs.x) - static_cast<f32>(rhs.x);
    diff->y = static_cast<f32>(lhs.y) - static_cast<f32>(rhs.y);
    diff->z = static_cast<f32>(lhs.z) - static_cast<f32>(rhs.z);
    return callF32(kUnit0338b6e8FnVec3Length, diff.ptr());
}

inline bool nameContainsSubstr(u8* nameObjPtr, u32 needleAddr) {
    botw::GuestLocal<Unit0338b6e8SafeString> needle;
    needle->stringTop = guestPtr(needleAddr);
    needle->vtblAddr = kUnit0338b6e8SafeStringVtblAddr;
    u8* const nameSs = callPtr(kUnit0338b6e8FnGetNameSafeString, nameObjPtr);
    vcallAt<void>(nameSs, 0x04u, 0x1cu);
    const u8 term = readGuestU8(kUnit0338b6e8NullCharAddr);

    const u8* hayCursor = readPtr(nameSs);
    s32 hayLen = 0;
    if (*hayCursor != term) {
        while (true) {
            ++hayLen;
            if (hayLen > kUnit0338b6e8MaxStrScan) {
                hayLen = 0;
                break;
            }
            ++hayCursor;
            if (*hayCursor == term) {
                break;
            }
        }
    }

    vcallAt<void>(reinterpret_cast<u8*>(needle.ptr()), 0x04u, 0x1cu);
    const u8* needleCursor = needle->stringTop;
    s32 needleLen = 0;
    if (*needleCursor != term) {
        while (true) {
            ++needleLen;
            if (needleLen > kUnit0338b6e8MaxStrScan) {
                needleLen = 0;
                break;
            }
            ++needleCursor;
            if (*needleCursor == term) {
                break;
            }
        }
    }

    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return false;
    }

    for (s32 offset = 0; offset <= maxStart; ++offset) {
        botw::GuestLocal<Unit0338b6e8SafeString> subStr;
        subStr->stringTop = readPtr(nameSs) + offset;
        subStr->vtblAddr = kUnit0338b6e8SafeStringVtblAddr;
        vcallAt<void>(reinterpret_cast<u8*>(subStr.ptr()), 0x04u, 0x1cu);
        vcallAt<void>(reinterpret_cast<u8*>(subStr.ptr()), 0x04u, 0x1cu);
        const u8* cmpA = subStr->stringTop;
        vcallAt<void>(reinterpret_cast<u8*>(needle.ptr()), 0x04u, 0x1cu);
        const u8* cmpB = needle->stringTop;
        if (cmpA == cmpB || needleLen < 1) {
            return true;
        }
        s32 rem = needleLen;
        while (*cmpA == *cmpB) {
            if (*cmpA == term || rem == 1) {
                return true;
            }
            ++cmpA;
            ++cmpB;
            --rem;
        }
    }
    return false;
}

inline bool nameEqualsStr(u8* nameObjPtr, u32 targetAddr) {
    botw::GuestLocal<Unit0338b6e8SafeString> target;
    target->stringTop = guestPtr(targetAddr);
    target->vtblAddr = kUnit0338b6e8SafeStringVtblAddr;
    u8* const nameSs = callPtr(kUnit0338b6e8FnGetNameSafeString, nameObjPtr);
    vcallAt<void>(nameSs, 0x04u, 0x1cu);
    vcallAt<void>(nameSs, 0x04u, 0x1cu);
    const u8* cmpA = readPtr(nameSs);
    vcallAt<void>(reinterpret_cast<u8*>(target.ptr()), 0x04u, 0x1cu);
    const u8* cmpB = target->stringTop;
    if (cmpA == cmpB) {
        return true;
    }
    const u8 term = readGuestU8(kUnit0338b6e8NullCharAddr);
    for (u32 rem = static_cast<u32>(kUnit0338b6e8MaxStrScan) + 1u; rem != 0u; --rem) {
        const u8 chA = *cmpA;
        if (chA != *cmpB) {
            return false;
        }
        if (chA == term) {
            return true;
        }
        ++cmpA;
        ++cmpB;
    }
    return false;
}

} // namespace

u32 initChain0337a57c(u8* self, u8* heapArg, f32 totalLength) {
    u8* const paramEntry = getParamEntry(self);
    u8* const subShapeA = callPtr(kUnit0338b6e8FnLookupSubShapeA, self);
    u8* const subShapeB = callPtr(kUnit0338b6e8FnLookupSubShapeB, self);
    if (subShapeA == nullptr || subShapeB == nullptr) {
        writeU32(self + 0x5d0u, 0u);
        writeS32(self + 0x5d4u, -1);
        writeS32(self + 0x5d8u, -1);
        writeU32(self + 0x5ccu, 0u);
        return 0u;
    }

    botw::GuestLocal<Unit0338b6e8Vec3f> shapeStart;
    botw::GuestLocal<Unit0338b6e8Vec3f> shapeEnd;
    botw::GuestLocal<Unit0338b6e8Vec3f> shapeDiff;
    callVoid(kUnit0338b6e8FnGetShapeEndpoints, subShapeA, shapeStart.ptr(), shapeEnd.ptr());

    shapeDiff->x = static_cast<f32>(shapeEnd->x) - static_cast<f32>(shapeStart->x);
    shapeDiff->y = static_cast<f32>(shapeEnd->y) - static_cast<f32>(shapeStart->y);
    shapeDiff->z = static_cast<f32>(shapeEnd->z) - static_cast<f32>(shapeStart->z);
    const f32 lenA = callF32(kUnit0338b6e8FnVec3Length, shapeDiff.ptr());
    const f32 radiusA = callF32(kUnit0338b6e8FnGetShapeRadius, subShapeA);
    const f32 span = lenA + (radiusA + radiusA);
    writeF32(self + 0x5dcu, span);

    shapeDiff->x = static_cast<f32>(shapeEnd->x) - static_cast<f32>(shapeStart->x);
    shapeDiff->y = static_cast<f32>(shapeEnd->y) - static_cast<f32>(shapeStart->y);
    shapeDiff->z = static_cast<f32>(shapeEnd->z) - static_cast<f32>(shapeStart->z);
    const f32 lenB = callF32(kUnit0338b6e8FnVec3Length, shapeDiff.ptr());
    const f32 halfConst = readGuestF32(kUnit0338b6e8HalfF32Addr);
    const f32 radiusB = callF32(kUnit0338b6e8FnGetShapeRadius, subShapeA);
    const f32 halfOffset = lenB * halfConst + radiusB;
    writeF32(self + 0x5e0u, halfOffset);

    const f32 oneConst = readGuestF32(kUnit0338b6e8OneF32Addr);
    const f32 invSpan = oneConst / span;
    writeF32(self + 0x5e4u, invSpan);
    writeF32(self + 0x5e8u, span);
    writeF32(self + 0x5ecu, readF32(paramEntry + 0x4cu) * readF32(self + 0x274u));

    if (totalLength < span) {
        return 0u;
    }

    const s32 segCount = fctiwzToS32(totalLength * invSpan);
    writeS32(self + 0x5d0u, segCount);
    writeS32(self + 0x5d4u, segCount - 1);
    writeS32(self + 0x5d8u, segCount - 1);
    writeS32(self + 0x5ccu, segCount + 1);
    writeF32(self + 0x5f4u, callF32(kUnit0338b6e8FnGetShapeFloat, subShapeA));

    allocU32Buffer(self, 0x54cu, 0x550u, readS32(self + 0x5d0u), heapArg);
    allocU32Buffer(self, 0x554u, 0x558u, readS32(self + 0x5d0u), heapArg);
    allocU32Buffer(self, 0x55cu, 0x560u, readS32(self + 0x5d0u), heapArg);
    allocU32Buffer(self, 0x564u, 0x568u, readS32(self + 0x5d0u), heapArg);
    allocU32Buffer(self, 0x53cu, 0x540u, readS32(self + 0x5ccu), heapArg);
    allocU32Buffer(self, 0x544u, 0x548u, readS32(self + 0x5ccu), heapArg);

    const u32 zeroBits = readGuestU32(kUnit0338b6e8ZeroF32Addr);
    const f32 zeroVal = std::bit_cast<f32>(zeroBits);
    const s32 pointCount = readS32(self + 0x5d0u) * 2 + 3;
    if (pointCount > 0) {
        u8* const pointBuf = allocFromHeap(heapArg, static_cast<u32>(pointCount) * 0x10u);
        if (pointBuf != nullptr) {
            for (s32 idx = 0; idx < pointCount; ++idx) {
                u8* const elem = pointBuf + static_cast<u32>(idx) * 0x10u;
                writeU32(elem + 0x00u, zeroBits);
                writeU32(elem + 0x04u, zeroBits);
                writeU32(elem + 0x08u, zeroBits);
                writeU8(elem + 0x0cu, 0u);
            }
            writeS32(self + 0x594u, pointCount);
            writePtr(self + 0x598u, pointBuf);
        }
    }

    const s32 frameCount = readS32(self + 0x5ccu);
    if (frameCount > 0) {
        u8* const frameBuf = allocFromHeap(heapArg, static_cast<u32>(frameCount) * 0x60u);
        if (frameBuf != nullptr) {
            writeS32(self + 0x59cu, frameCount);
            writePtr(self + 0x5a0u, frameBuf);
        }
    }

    clearU32Buffer(self, 0x54cu, 0x550u);
    clearU32Buffer(self, 0x554u, 0x558u);
    clearU32Buffer(self, 0x55cu, 0x560u);
    clearU32Buffer(self, 0x564u, 0x568u);
    clearU32Buffer(self, 0x53cu, 0x540u);
    clearU32Buffer(self, 0x544u, 0x548u);

    for (u32 side = 0u; side < 2u; ++side) {
        writeU32(self + 0x574u + side * 4u, 0u);
        callVoid(kUnit0338b6e8FnResetProcLink, self + 0x57cu + side * 0x0cu);
        u8* const offsetPtr = self + 0x5a4u + side * 0x0cu;
        writeU32(offsetPtr + 0x00u, zeroBits);
        writeU32(offsetPtr + 0x04u, zeroBits);
        writeU32(offsetPtr + 0x08u, zeroBits);
        writeU8(self + 0x61cu + side, 0u);
    }

    u8* const modelHolder = readPtr(self + 0x330u);
    u8* modelEntry = nullptr;
    if (readS32(modelHolder + 0x1cu) != 0) {
        modelEntry = readPtr(readPtr(modelHolder + 0x24u));
    }
    u8* const modelObj = readPtr(modelEntry);
    const s32 boneCount = vcallAt<s32>(modelObj, 0x74u, 0x34u);
    if (boneCount > 0) {
        u8* const boneMtxBuf = allocFromHeap(heapArg, static_cast<u32>(boneCount) * 0x30u);
        if (boneMtxBuf != nullptr) {
            writeS32(self + 0x56cu, boneCount);
            writePtr(self + 0x570u, boneMtxBuf);
        }
    }
    const s32 storedBones = readS32(self + 0x56cu);
    if (storedBones > 0) {
        u8* const identityMtx = guestPtr(kUnit0338b6e8IdentityMtxAddr);
        u8* const boneMtxBuf = readPtr(self + 0x570u);
        for (s32 idx = 0; idx < storedBones; ++idx) {
            callVoid(kUnit0338b6e8FnMtxCopy, identityMtx,
                     boneMtxBuf + static_cast<u32>(idx) * 0x30u);
        }
    }

    copyRawU32(self + 0x64cu, self + 0x5d4u);
    copyRawU32(self + 0x650u, self + 0x5dcu);
    const u32 initParamA = readGuestU32(kUnit0338b6e8InitParamAAddr);
    const u32 initParamB = readGuestU32(kUnit0338b6e8InitParamBAddr);
    copyRawU32(self + 0x654u, self + 0x5ecu);
    writePtr(modelHolder + 0xa8u, self + 0x644u);
    writeU32(self + 0x658u, initParamA);
    writeU32(self + 0x65cu, initParamA);
    writeU32(self + 0x660u, zeroBits);
    writeU32(self + 0x66cu, initParamB);
    writeU32(self + 0x670u, initParamB);
    writeU32(self + 0x674u, zeroBits);

    s32 curSegCount = readS32(self + 0x5d0u);
    for (s32 idx = 0; idx < curSegCount; ++idx) {
        if (idx == 0) {
            writePtr(readPtr(self + 0x550u), subShapeA);
        } else {
            u8* const slotPtr = getBufferElem(self + 0x54cu, static_cast<u32>(idx), 4u);
            writePtr(slotPtr, callPtr(kUnit0338b6e8FnCloneShape, subShapeA, heapArg, 0u));
        }
        u8* const elemPtr = readPtr(getBufferElem(self + 0x54cu, static_cast<u32>(idx), 4u));
        callVoid(kUnit0338b6e8FnConfigureChainBody, self, elemPtr);
        curSegCount = readS32(self + 0x5d0u);
    }

    for (s32 idx = 0; idx < curSegCount; ++idx) {
        if (idx == 0) {
            writePtr(readPtr(self + 0x560u), subShapeB);
        } else {
            u8* const slotPtr = getBufferElem(self + 0x55cu, static_cast<u32>(idx), 4u);
            writePtr(slotPtr, callPtr(kUnit0338b6e8FnCloneShape, subShapeB, heapArg, 0u));
        }
        u8* const bodyA = readPtr(getBufferElem(self + 0x55cu, static_cast<u32>(idx), 4u));
        u8* const bodyB = readPtr(getBufferElem(self + 0x54cu, static_cast<u32>(idx), 4u));
        callVoid(kUnit0338b6e8FnBindBodyShape, bodyA, bodyB);
        curSegCount = readS32(self + 0x5d0u);
    }

    u8* const constraintMgr = readPtr(self + 0x448u);
    if (constraintMgr != nullptr) {
        const s32 totalEntries = readS32(constraintMgr + 0x48u) + readS32(constraintMgr + 0x60u);
        callVoid(kUnit0338b6e8FnPrepareConstraintMgr, self, curSegCount, heapArg);
        s32 mgrSegCount = readS32(self + 0x5d0u);
        for (s32 idx = 0; idx < mgrSegCount; ++idx) {
            u8* const ctxObj = readPtr(self + 0x444u);
            u8* const bodyPtr = readPtr(getBufferElem(self + 0x55cu, static_cast<u32>(idx), 4u));
            u8* const sysCtx = callPtr(kUnit0338b6e8FnGetPhysicsSystemCtx,
                                       readGuestPtr(kUnit0338b6e8PhysicsSysGlobalAddr));
            callVoid(kUnit0338b6e8FnEnqueueCommandSlot, constraintMgr, 0u, bodyPtr, self, sysCtx,
                     ctxObj + 0x08u, heapArg);
            mgrSegCount = readS32(self + 0x5d0u);
        }
        callVoid(kUnit0338b6e8FnFinalizeCommandMgr, constraintMgr, 1u);
        for (s32 idx = 0; idx < totalEntries; ++idx) {
            u8* const entry =
                callPtr(kUnit0338b6e8FnFindEntryPayloadA, constraintMgr, static_cast<u32>(idx));
            callVoid(kUnit0338b6e8FnActivateEntry, entry);
        }
    }

    const s32 jointCount = readS32(self + 0x5ccu);
    const u32 initParamC = readGuestU32(kUnit0338b6e8InitParamCAddr);
    for (s32 idx = 0; idx < jointCount; ++idx) {
        const u32 jointIdx = static_cast<u32>(idx);
        if (idx == 0) {
            u8* const pairBase = readPtr(self + 0x5a0u);
            callVoid(kUnit0338b6e8FnMtxSetTrans, pairBase, zeroVal, readF32(self + 0x5e0u),
                     zeroVal);
            writePointIdentityFrame(readPtr(self + 0x5a0u));
            writeU32(self + 0x5a4u, zeroBits);
            writeU32(self + 0x5a8u, zeroBits);
            writeU32(self + 0x5acu, zeroBits);
        } else if (jointIdx == readU32(self + 0x5d0u)) {
            u8* const pairBase = getBufferElem(self + 0x59cu, jointIdx, 0x60u);
            callVoid(kUnit0338b6e8FnMtxSetTrans, pairBase, zeroVal, negF32(readF32(self + 0x5e0u)),
                     zeroVal);
            writePointIdentityFrame(getBufferElem(self + 0x59cu, jointIdx, 0x60u));
            writeU32(self + 0x5b0u, zeroBits);
            writeU32(self + 0x5b4u, zeroBits);
            writeU32(self + 0x5b8u, zeroBits);
        } else {
            botw::GuestLocal<Unit0338b6e8ConstraintDesc> desc;
            const u32 halfOffBits = readU32(self + 0x5e0u);
            const f32 halfOffVal = std::bit_cast<f32>(halfOffBits);
            desc->bodyA = readPtr(getBufferElem(self + 0x54cu, jointIdx - 1u, 4u));
            desc->bodyB = readPtr(getBufferElem(self + 0x54cu, jointIdx, 4u));
            desc->mode = 0u;
            desc->flagC = 0u;
            desc->flagD = 0u;
            desc->param10 = initParamC;
            desc->flag14 = 1u;
            desc->pivotAX = zeroBits;
            desc->pivotAY = negF32Bits(halfOffBits);
            desc->pivotAZ = zeroBits;
            desc->pivotBX = zeroBits;
            desc->pivotBY = halfOffBits;
            desc->pivotBZ = zeroBits;
            u8* const frameA = getBufferElem(self + 0x59cu, jointIdx, 0x60u);
            callVoid(kUnit0338b6e8FnMtxSetTrans, frameA, zeroVal, negF32(halfOffVal), zeroVal);
            u8* const frameB = getBufferElem(self + 0x59cu, jointIdx, 0x60u) + 0x30u;
            callVoid(kUnit0338b6e8FnMtxSetTrans, frameB, zeroVal, halfOffVal, zeroVal);
            u8* const jointSlot = getBufferElem(self + 0x53cu, jointIdx, 4u);
            writePtr(jointSlot, callPtr(kUnit0338b6e8FnCreateConstraint, desc.ptr(), heapArg));
        }
    }

    writeU8(self + 0x5bcu, readU8(paramEntry + 0x5cu));
    writeU8(self + 0x5fbu, readU8(paramEntry + 0x2cu));
    const u8 modeFlag = readU8(paramEntry + 0x3cu);
    writeU8(self + 0x62du, modeFlag);
    if (modeFlag != 0u) {
        callVoid(kUnit0338b6e8FnApplyChainMode, self, 2u);
    }
    copyRawU32(self + 0x5c0u, self + 0x5e0u);
    return 1u;
}

void bindChainEndpoints03381550(u8* self) {
    const u32 lastIdx = readU32(self + 0x5d4u);
    u8* const firstBody = readPtr(readPtr(self + 0x550u));
    u8* const lastBody = readPtr(getBufferElem(self + 0x54cu, lastIdx, 4u));
    const s32 jointCount = readS32(self + 0x3a4u);
    if (jointCount <= 0) {
        writeU8(self + 0x62au, 0u);
        return;
    }

    const s32 checkCount = jointCount <= 2 ? jointCount : 2;
    for (s32 idx = 0; idx < checkCount; ++idx) {
        if (readPtr(getBufferElem(self + 0x3a4u, static_cast<u32>(idx), 4u)) == nullptr) {
            return;
        }
    }

    botw::GuestLocal<Unit0338b6e8Vec3f> firstPos;
    botw::GuestLocal<Unit0338b6e8Vec3f> lastPos;
    botw::GuestLocal<Unit0338b6e8Vec3f> anchorA;
    botw::GuestLocal<Unit0338b6e8Vec3f> anchorB;
    callVoid(kUnit0338b6e8FnGetBodyPos, firstBody, firstPos.ptr());
    callVoid(kUnit0338b6e8FnGetBodyPos, lastBody, lastPos.ptr());

    if (jointCount == 1) {
        u8* const joint0 = readPtr(readPtr(self + 0x3a8u));
        botw::GuestLocal<botw::be<u32>> flag0;
        *flag0.ptr() = 1u;
        u8* const bodyA = callPtr(kUnit0338b6e8FnGetConstraintBody, joint0, flag0.ptr());
        u8* chosenBody = firstBody;
        if (callU32(kUnit0338b6e8FnIsConstraintInvalid, joint0) == 0u &&
            callU32(kUnit0338b6e8FnIsInternalBody, self, bodyA) == 0u) {
            if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint0, anchorA.ptr()) == 0u) {
                return;
            }
            const f32 distFirst = calcVec3Dist(*firstPos, *anchorA);
            const f32 distLast = calcVec3Dist(*lastPos, *anchorA);
            if (distFirst > distLast) {
                chosenBody = lastBody;
            }
            writeU8(self + 0x62au, 0u);
        }
        callVoid(0x03380c24u, self, joint0, chosenBody);
        return;
    }

    u8* const joint0 = readPtr(readPtr(self + 0x3a8u));
    u8* const joint1 = readPtr(getBufferElem(self + 0x3a4u, 1u, 4u));
    botw::GuestLocal<botw::be<u32>> flag0;
    botw::GuestLocal<botw::be<u32>> flag1;
    *flag0.ptr() = 1u;
    *flag1.ptr() = 1u;
    u8* const bodyA0 = callPtr(kUnit0338b6e8FnGetConstraintBody, joint0, flag0.ptr());
    u8* const bodyA1 = callPtr(kUnit0338b6e8FnGetConstraintBody, joint1, flag1.ptr());

    if (bodyA0 == nullptr) {
        if (bodyA1 == nullptr) {
            callVoid(0x03380c24u, self, joint0, firstBody);
            callVoid(0x03380c24u, self, joint1, lastBody);
            return;
        }
        if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint1, anchorB.ptr()) == 0u) {
            return;
        }
        u8* targetFor1 = firstBody;
        u8* targetFor0 = lastBody;
        if (calcVec3Dist(*firstPos, *anchorB) > calcVec3Dist(*lastPos, *anchorB)) {
            targetFor1 = lastBody;
            targetFor0 = firstBody;
        }
        callVoid(0x03380c24u, self, joint1, targetFor1);
        callVoid(0x03380c24u, self, joint0, targetFor0);
        if (callU32(kUnit0338b6e8FnIsInternalBody, self, bodyA1) == 0u) {
            writeU8(self + 0x62au, 0u);
        }
        return;
    }

    if (bodyA1 == nullptr) {
        if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint0, anchorA.ptr()) == 0u) {
            return;
        }
        u8* targetFor0 = firstBody;
        u8* targetFor1 = lastBody;
        if (calcVec3Dist(*firstPos, *anchorA) > calcVec3Dist(*lastPos, *anchorA)) {
            targetFor0 = lastBody;
            targetFor1 = firstBody;
        }
        callVoid(0x03380c24u, self, joint0, targetFor0);
        callVoid(0x03380c24u, self, joint1, targetFor1);
        if (callU32(kUnit0338b6e8FnIsInternalBody, self, bodyA0) == 0u) {
            writeU8(self + 0x62au, 0u);
        }
        return;
    }

    const u32 bodyType0 = readU32(bodyA0 + 0x7cu);
    const u32 bodyType1 = readU32(bodyA1 + 0x7cu);
    if (bodyType0 == 4u && bodyType1 == 4u) {
        callVoid(0x03380c24u, self, joint0, firstBody);
        callVoid(0x03380c24u, self, joint1, lastBody);
        return;
    }

    if (bodyType0 == 4u) {
        if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint1, anchorB.ptr()) == 0u) {
            return;
        }
        u8* targetFor1 = firstBody;
        u8* targetFor0 = lastBody;
        if (calcVec3Dist(*firstPos, *anchorB) > calcVec3Dist(*lastPos, *anchorB)) {
            targetFor1 = lastBody;
            targetFor0 = firstBody;
        }
        callVoid(0x03380c24u, self, joint0, targetFor0);
        callVoid(0x03380c24u, self, joint1, targetFor1);
        writeU8(self + 0x62au, 0u);
        return;
    }

    if (bodyType1 == 4u) {
        if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint0, anchorA.ptr()) == 0u) {
            return;
        }
        u8* targetFor0 = firstBody;
        u8* targetFor1 = lastBody;
        if (calcVec3Dist(*firstPos, *anchorA) > calcVec3Dist(*lastPos, *anchorA)) {
            targetFor0 = lastBody;
            targetFor1 = firstBody;
        }
        callVoid(0x03380c24u, self, joint1, targetFor1);
        callVoid(0x03380c24u, self, joint0, targetFor0);
        writeU8(self + 0x62au, 0u);
        return;
    }

    if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint0, anchorA.ptr()) == 0u) {
        return;
    }
    if (callU32(kUnit0338b6e8FnQueryJointAnchor, self, joint1, anchorB.ptr()) == 0u) {
        return;
    }

    f32 bestFirstDist = calcVec3Dist(*firstPos, *anchorA);
    u8* bestFirstBody = bodyA0;
    u8* otherFirstBody = bodyA1;
    const f32 distFirstB = calcVec3Dist(*firstPos, *anchorB);
    if (bestFirstDist > distFirstB) {
        bestFirstDist = distFirstB;
        otherFirstBody = bodyA0;
        bestFirstBody = bodyA1;
    }

    f32 bestLastDist = calcVec3Dist(*lastPos, *anchorA);
    u8* bestLastBody = bodyA0;
    u8* otherLastBody = bodyA1;
    const f32 distLastB = calcVec3Dist(*lastPos, *anchorB);
    if (bestLastDist > distLastB) {
        bestLastDist = distLastB;
        bestLastBody = bodyA1;
        otherLastBody = bodyA0;
    }

    bool assignJoint0ToFirst = false;
    bool assignJoint0ToLast = false;
    if (bestFirstBody == bestLastBody) {
        if (bestFirstDist > bestLastDist) {
            if (bodyA0 == otherFirstBody) {
                assignJoint0ToFirst = true;
            } else {
                assignJoint0ToLast = (bodyA0 == bestLastBody);
            }
        } else {
            bestLastBody = otherLastBody;
            assignJoint0ToFirst = (bodyA0 == bestFirstBody);
            assignJoint0ToLast = !assignJoint0ToFirst && (bodyA0 == bestLastBody);
        }
    } else {
        assignJoint0ToFirst = (bodyA0 == bestFirstBody);
        assignJoint0ToLast = !assignJoint0ToFirst && (bodyA0 == bestLastBody);
    }

    if (assignJoint0ToFirst) {
        callVoid(0x03380c24u, self, joint0, firstBody);
        callVoid(0x03380c24u, self, joint1, lastBody);
    } else if (assignJoint0ToLast) {
        callVoid(0x03380c24u, self, joint0, lastBody);
        callVoid(0x03380c24u, self, joint1, firstBody);
    }
    writeU8(self + 0x62au, 0u);
}

u32 updateChainEndpoint033853c4(u8* self, u32 sideIndex) {
    u32 bodyIdx = 0u;
    u32 jointIdx = 0u;
    u32 innerPointIdx = 0u;
    u32 outerPointIdx = 0u;
    if (sideIndex == 0u) {
        innerPointIdx = 1u;
    } else {
        bodyIdx = readU32(self + 0x5d4u);
        jointIdx = bodyIdx + 1u;
        innerPointIdx = bodyIdx * 2u + 3u;
        outerPointIdx = bodyIdx * 2u + 4u;
    }

    if (callU32(kUnit0338b6e8FnGetEndpointTarget, self, jointIdx) == 0u) {
        return 0u;
    }

    u8* const jointForCheck = readPtr(getBufferElem(self + 0x53cu, jointIdx, 4u));
    if (callU32(kUnit0338b6e8FnIsConstraintInvalid, jointForCheck) != 0u) {
        botw::GuestLocal<botw::be<u32>> invalidFlag;
        *invalidFlag.ptr() = 1u;
        if (callPtr(kUnit0338b6e8FnGetConstraintBody,
                    readPtr(getBufferElem(self + 0x53cu, jointIdx, 4u)),
                    invalidFlag.ptr()) != nullptr) {
            return 0u;
        }
    }

    u8* const paramEntry = getParamEntry(self);
    botw::GuestLocal<botw::be<u32>> flag0;
    botw::GuestLocal<botw::be<u32>> flag1;
    *flag0.ptr() = 0u;
    *flag1.ptr() = 1u;
    u8* const body0 = callPtr(kUnit0338b6e8FnGetConstraintBody,
                              readPtr(getBufferElem(self + 0x53cu, jointIdx, 4u)), flag0.ptr());
    u8* const body1 = callPtr(kUnit0338b6e8FnGetConstraintBody,
                              readPtr(getBufferElem(self + 0x53cu, jointIdx, 4u)), flag1.ptr());
    if (body0 == nullptr || body0 != callPtr(kUnit0338b6e8FnGetAnchorBody, self, bodyIdx)) {
        return 0u;
    }

    const bool isInternalOrNull =
        body1 == nullptr || callU32(kUnit0338b6e8FnIsInternalBody, self, body1) != 0u;
    const u32 zeroBits = readGuestU32(kUnit0338b6e8ZeroF32Addr);
    const f32 zeroVal = std::bit_cast<f32>(zeroBits);
    const f32 halfScale = readGuestF32(kUnit0338b6e8HalfScaleAddr);

    if (readU8(self + 0x5c4u) != 0u && !isInternalOrNull) {
        botw::GuestLocal<std::array<u8, 0x0c>> nameObj;
        nameObj.ptr()->fill(0u);
        callVoid(kUnit0338b6e8FnGetBodyNameObj, nameObj.ptr()->data(), body1);
        if (readU32(nameObj.ptr()->data() + 0x04u) != 0u) {
            if (sideIndex == 0u &&
                nameContainsSubstr(nameObj.ptr()->data(), kUnit0338b6e8NameSubstrStartAddr)) {
                botw::GuestLocal<std::array<u8, 0x30>> nodeMtx;
                botw::GuestLocal<Unit0338b6e8SafeString> nodeKey;
                nodeKey->stringTop = guestPtr(kUnit0338b6e8NodeKeyStartAddr);
                nodeKey->vtblAddr = kUnit0338b6e8SafeStringVtblAddr;
                if (callU32(kUnit0338b6e8FnLookupNodeMtx, nameObj.ptr()->data(),
                            nodeMtx.ptr()->data(), nodeKey.ptr()) != 0u) {
                    writeMtxTransRaw(getBufferElem(self + 0x594u, outerPointIdx, 0x10u),
                                     nodeMtx.ptr()->data());
                    writeU32(self + 0x5c0u, zeroBits);
                    callVoid(kUnit0338b6e8FnDestroyObject, nameObj.ptr()->data(), 2u);
                    return 1u;
                }
            } else if (sideIndex == 1u &&
                       (nameEqualsStr(nameObj.ptr()->data(), kUnit0338b6e8NameMatchEndAAddr) ||
                        nameEqualsStr(nameObj.ptr()->data(), kUnit0338b6e8NameMatchEndBAddr))) {
                const u32 keyAddr = readU8(self + 0x640u) != 0u ? kUnit0338b6e8NodeKeyEndAltAddr
                                                                : kUnit0338b6e8NodeKeyEndAddr;
                botw::GuestLocal<std::array<u8, 0x30>> nodeMtx;
                botw::GuestLocal<Unit0338b6e8SafeString> nodeKey;
                nodeKey->stringTop = guestPtr(keyAddr);
                nodeKey->vtblAddr = kUnit0338b6e8SafeStringVtblAddr;
                if (callU32(kUnit0338b6e8FnLookupNodeMtx, nameObj.ptr()->data(),
                            nodeMtx.ptr()->data(), nodeKey.ptr()) != 0u) {
                    u8* const outSlot = getBufferElem(self + 0x594u, outerPointIdx, 0x10u);
                    writeMtxTransRaw(outSlot, nodeMtx.ptr()->data());
                    const f32 axisX = readF32(nodeMtx.ptr()->data() + 0x04u);
                    const f32 axisY = readF32(nodeMtx.ptr()->data() + 0x14u);
                    const f32 axisZ = readF32(nodeMtx.ptr()->data() + 0x24u);
                    u8* const curSlot = getBufferElem(self + 0x594u, outerPointIdx, 0x10u);
                    writeVec3f(curSlot, readF32(curSlot + 0x00u) + axisX * halfScale,
                               readF32(curSlot + 0x04u) + axisY * halfScale,
                               readF32(curSlot + 0x08u) + axisZ * halfScale);

                    f32 curX = 0.0f;
                    f32 curY = 0.0f;
                    f32 curZ = 0.0f;
                    f32 prevX = 0.0f;
                    f32 prevY = 0.0f;
                    f32 prevZ = 0.0f;
                    f32 prev2X = 0.0f;
                    f32 prev2Y = 0.0f;
                    f32 prev2Z = 0.0f;
                    readVec3f(getBufferElem(self + 0x594u, outerPointIdx, 0x10u), curX, curY, curZ);
                    readVec3f(getBufferElem(self + 0x594u, outerPointIdx - 1u, 0x10u), prevX, prevY,
                              prevZ);
                    readVec3f(getBufferElem(self + 0x594u, outerPointIdx - 2u, 0x10u), prev2X,
                              prev2Y, prev2Z);

                    f32 dir1X = curX - prevX;
                    f32 dir1Y = curY - prevY;
                    f32 dir1Z = curZ - prevZ;
                    f32 dir2X = prev2X - prevX;
                    f32 dir2Y = prev2Y - prevY;
                    f32 dir2Z = prev2Z - prevZ;

                    const f32 halfConst = readGuestF32(kUnit0338b6e8HalfF32Addr);
                    const f32 threeConst = readGuestF32(kUnit0338b6e8ThreeF32Addr);
                    const f32 avgX = (dir1X + dir2X) * halfConst;
                    const f32 avgY = (dir1Y + dir2Y) * halfConst;
                    const f32 avgZ = (dir1Z + dir2Z) * halfConst;

                    const f32 lenSq1 = vec3DotSq(dir1X, dir1Y, dir1Z);
                    if (lenSq1 > zeroVal) {
                        const f32 inv1 = invSqrt(lenSq1, threeConst, halfConst);
                        dir1X *= inv1;
                        dir1Y *= inv1;
                        dir1Z *= inv1;
                    }

                    const f32 lenSq2 = vec3DotSq(dir2X, dir2Y, dir2Z);
                    if (lenSq2 > zeroVal) {
                        const f32 inv2 = invSqrt(lenSq2, threeConst, halfConst);
                        dir2X *= inv2;
                        dir2Y *= inv2;
                        dir2Z *= inv2;
                    }

                    const f32 cosLimit = readGuestF32(kUnit0338b6e8CosLimitAddr);
                    const f32 dotVal = vec3Dot(dir1X, dir1Y, dir1Z, dir2X, dir2Y, dir2Z);
                    const f32 refCos = callF32(kUnit0338b6e8FnApproxCos, cosLimit);
                    if (dotVal > refCos) {
                        const f32 angle = callF32(kUnit0338b6e8FnAcosf, dotVal);
                        const f32 ratio = (cosLimit - angle) / cosLimit;
                        u8* const prevSlot =
                            getBufferElem(self + 0x594u, outerPointIdx - 1u, 0x10u);
                        writeVec3f(prevSlot, readF32(prevSlot + 0x00u) + avgX * ratio,
                                   readF32(prevSlot + 0x04u) + avgY * ratio,
                                   readF32(prevSlot + 0x08u) + avgZ * ratio);
                    }
                    callVoid(kUnit0338b6e8FnDestroyObject, nameObj.ptr()->data(), 2u);
                    return 1u;
                }
            }
        }
        callVoid(kUnit0338b6e8FnDestroyObject, nameObj.ptr()->data(), 2u);
    }

    u8* const linkSlot = self + 0x57cu + sideIndex * 0x0cu;
    if (callU32(kUnit0338b6e8FnIsProcLinkValid, linkSlot) == 0u) {
        if (readU8(self + 0x5bcu) == 0u) {
            return 0u;
        }
        botw::GuestLocal<Unit0338b6e8Vec3f> baseOffset;
        botw::GuestLocal<Unit0338b6e8Vec3f> deltaPos;
        const u8* const srcOff = self + 0x5a4u + sideIndex * 0x0cu;
        copyRawU32(reinterpret_cast<u8*>(baseOffset.ptr()) + 0x00u, srcOff + 0x00u);
        copyRawU32(reinterpret_cast<u8*>(baseOffset.ptr()) + 0x04u, srcOff + 0x04u);
        copyRawU32(reinterpret_cast<u8*>(baseOffset.ptr()) + 0x08u, srcOff + 0x08u);
        if (body1 != nullptr) {
            botw::GuestLocal<std::array<u8, 0x30>> worldMtx;
            callVoid(kUnit0338b6e8FnGetBodyWorldMtx, body1 + 0x70u, worldMtx.ptr()->data());
            writeMtxTransRaw(reinterpret_cast<u8*>(deltaPos.ptr()), worldMtx.ptr()->data());
            callVoid(kUnit0338b6e8FnMtxRotateVec, worldMtx.ptr()->data(), baseOffset.ptr(),
                     baseOffset.ptr());
        } else {
            const f32 swayFactor = callF32(kUnit0338b6e8FnGetSwayFactor, self);
            const f64 bias = readGuestF64(kUnit0338b6e8U32ToF64BiasAddr);
            const u64 packed =
                (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(sideIndex ^ 0x80000000u);
            const f32 sideFloat = static_cast<f32>(std::bit_cast<f64>(packed) - bias);
            botw::GuestLocal<Unit0338b6e8Vec3f> swayVec;
            callVoid(kUnit0338b6e8FnComputeSwayVec, swayVec.ptr(), self, swayFactor * sideFloat);
            copyRawU32(reinterpret_cast<u8*>(deltaPos.ptr()) + 0x00u,
                       reinterpret_cast<const u8*>(swayVec.ptr()) + 0x00u);
            copyRawU32(reinterpret_cast<u8*>(deltaPos.ptr()) + 0x04u,
                       reinterpret_cast<const u8*>(swayVec.ptr()) + 0x04u);
            copyRawU32(reinterpret_cast<u8*>(deltaPos.ptr()) + 0x08u,
                       reinterpret_cast<const u8*>(swayVec.ptr()) + 0x08u);
        }
        u8* const outSlot = getBufferElem(self + 0x594u, outerPointIdx, 0x10u);
        writeVec3f(outSlot, static_cast<f32>(deltaPos->x) + static_cast<f32>(baseOffset->x),
                   static_cast<f32>(deltaPos->y) + static_cast<f32>(baseOffset->y),
                   static_cast<f32>(deltaPos->z) + static_cast<f32>(baseOffset->z));
        if (sideIndex == 0u) {
            writeU32(self + 0x5c0u, zeroBits);
        }
        return 1u;
    }

    if (readU8(paramEntry + 0x6cu) == 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x30>> resolvedMtx;
    if (!isInternalOrNull) {
        u8* const innerSlot = getBufferElem(self + 0x594u, innerPointIdx, 0x10u);
        if (callU32(kUnit0338b6e8FnResolveBodyMtx, resolvedMtx.ptr()->data(), body1, innerSlot) ==
            0u) {
            return 0u;
        }
    } else {
        botw::GuestLocal<std::array<u8, 0x0c>> actorHandle;
        actorHandle.ptr()->fill(0u);
        if (readS32(linkSlot + 0x04u) == -1) {
            callVoid(kUnit0338b6e8FnInitActorHandle, actorHandle.ptr()->data(), nullptr);
        } else {
            u8* const linkOwner = readPtr(linkSlot);
            u8* const lockPtr = callPtr(kUnit0338b6e8FnLockProcLink, linkOwner);
            u8* actorPtr = callPtr(kUnit0338b6e8FnResolveProcLink, linkOwner,
                                   readU32(linkSlot + 0x04u), readU8(linkSlot + 0x08u));
            if (actorPtr != nullptr) {
                if (readGuestU32(kUnit0338b6e8ActorRttiGuardAddr) == 0u) {
                    writeGuestU32(kUnit0338b6e8ActorRttiGuardAddr, 1u);
                    writeGuestU32(kUnit0338b6e8ActorRttiInfoAddr, kUnit0338b6e8ActorRttiBaseAddr);
                }
                if (vcallAt<u32>(actorPtr, 0xe8u, 0x0cu,
                                 guestPtr(kUnit0338b6e8ActorRttiInfoAddr)) == 0u) {
                    actorPtr = nullptr;
                }
                callVoid(kUnit0338b6e8FnInitActorHandle, actorHandle.ptr()->data(), actorPtr);
            }
            if (lockPtr != nullptr) {
                callVoid(kUnit0338b6e8FnUnlockCriticalSection, lockPtr);
            }
        }
        u8* const actorMtx = callPtr(kUnit0338b6e8FnGetActorMtxPtr, actorHandle.ptr()->data());
        callVoid(kUnit0338b6e8FnMtxCopy, actorMtx, resolvedMtx.ptr()->data());
        callVoid(kUnit0338b6e8FnDestroyObject, actorHandle.ptr()->data(), 2u);
    }

    u8* const outSlot = getBufferElem(self + 0x594u, outerPointIdx, 0x10u);
    writeMtxTransRaw(outSlot, resolvedMtx.ptr()->data());
    const f32 axisX = readF32(resolvedMtx.ptr()->data() + 0x04u);
    const f32 axisY = readF32(resolvedMtx.ptr()->data() + 0x14u);
    const f32 axisZ = readF32(resolvedMtx.ptr()->data() + 0x24u);
    u8* const curSlot = getBufferElem(self + 0x594u, outerPointIdx, 0x10u);
    writeVec3f(curSlot, readF32(curSlot + 0x00u) - axisX * halfScale,
               readF32(curSlot + 0x04u) - axisY * halfScale,
               readF32(curSlot + 0x08u) - axisZ * halfScale);
    if (sideIndex == 0u) {
        writeU32(self + 0x5c0u, zeroBits);
    }
    return 1u;
}

} // namespace ksys

BOTW_EXPORT(0x0337a57c, &ksys::initChain0337a57c);
BOTW_EXPORT(0x03381550, &ksys::bindChainEndpoints03381550);
BOTW_EXPORT(0x033853c4, &ksys::updateChainEndpoint033853c4);
