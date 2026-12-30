// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

namespace {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kAddrSafeStringNullChar = 0x10263a00u;

constexpr u32 kAddrOneF32 = 0x10321b58u;
constexpr u32 kAddrZeroF32 = 0x10321d80u;
constexpr u32 kAddrQuarterF32 = 0x10321d88u;
constexpr u32 kAddrHalfF32 = 0x10321d8cu;
constexpr u32 kAddrThreeF32 = 0x10321d90u;
constexpr u32 kAddrEpsF32 = 0x10321d98u;

constexpr u32 kVtableSkeleton = 0x103230a4u;
constexpr u32 kAddrPoseZeroF32 = 0x10323108u;
constexpr u32 kAddrPoseHalfF32 = 0x1032310cu;
constexpr u32 kAddrPoseOneF32 = 0x10323114u;
constexpr u32 kAddrPosePosEpsF32 = 0x10323118u;
constexpr u32 kAddrPoseNegEpsF32 = 0x1032311cu;
constexpr u32 kAddrLinkStr = 0x1032312cu;

constexpr u32 kVtableHkReferencedObject = 0x103fe8a4u;
constexpr u32 kAddrTlsRouterKey = 0x1045cc14u;
constexpr u32 kAddrDampThresholdF32 = 0x1047c424u;
constexpr u32 kAddrMaxImpulseF32 = 0x1047c428u;
constexpr u32 kAddrDebugBodyFlag = 0x1047c434u;
constexpr u32 kAddrScaleModeOverride = 0x1047c440u;
constexpr u32 kAddrScaleCheckFlag = 0x1047c444u;
constexpr u32 kAddrZeroVec3 = 0x10549dd0u;
constexpr u32 kAddrOneVec3 = 0x10549e00u;

constexpr u32 kFnIsMatrix34Invalid = 0x0203d564u;
constexpr u32 kFnQuatLenSq = 0x0208dcd4u;
constexpr u32 kFnAllocAligned = 0x0308e5b4u;
constexpr u32 kFnPopCountU32 = 0x030ac2ecu;
constexpr u32 kFnPopCountMasked = 0x030ac344u;
constexpr u32 kFnGetBodyPosDebug = 0x034895d0u;
constexpr u32 kFnSetBodyLinearVel = 0x03489708u;
constexpr u32 kFnSetBodyAngularVel = 0x03489868u;
constexpr u32 kFnApplyBodyImpulse = 0x0348c8fcu;
constexpr u32 kFnGetBodyMass = 0x0348cd20u;
constexpr u32 kFnCalcPointVelocity = 0x034aac88u;
constexpr u32 kFnInitSkeletonAlloc = 0x0381fa40u;
constexpr u32 kFnInitRagdollSkeleton = 0x0381fa80u;
constexpr u32 kFnGetPoseHolder = 0x03822824u;
constexpr u32 kFnUpdateBoneControl = 0x038d359cu;
constexpr u32 kFnClearBodyMotionFlag = 0x038d52d0u;
constexpr u32 kFnSetBodyMotionFlag = 0x038d5354u;
constexpr u32 kFnApplyModelBonePose = 0x03985fc0u;
constexpr u32 kFnGetSyncedLocalPose = 0x03e610e4u;
constexpr u32 kFnReserveHkArray = 0x03f7657cu;
constexpr u32 kFnAllocHkRefObj = 0x03f922f0u;
constexpr u32 kFnQsTransformToMat44 = 0x03f9522cu;
constexpr u32 kFnInitHkStringPtr = 0x03f9c0b0u;
constexpr u32 kFnDestroyHkStringPtr = 0x03f9c210u;
constexpr u32 kFnAssignHkStringPtr = 0x03f9c460u;
constexpr u32 kFnOSBlockSet = 0x04004fd8u;
constexpr u32 kFnTlsGetAddr = 0x04005288u;

constexpr u32 kHkRefCountInit = 0xffff0001u;
constexpr u32 kHkDontDeallocate = 0x80000000u;
constexpr u32 kHkCapacityMask = 0x3fffffffu;

template <u32 N> struct alignas(16) LocalStorage03823984Part5 {
    std::array<u8, N> data{};
    u8* ptr() { return data.data(); }
};

inline u8 readU8(const u8* base, u32 offset) { return base[offset]; }

inline u16 readU16(const u8* base, u32 offset) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(base + offset));
}

inline s16 readS16(const u8* base, u32 offset) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(base + offset));
}

inline u32 readU32(const u8* base, u32 offset) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + offset));
}

inline s32 readS32(const u8* base, u32 offset) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(base + offset));
}

inline f32 readF32(const u8* base, u32 offset) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(base + offset));
}

inline u8* readPtr(const u8* base, u32 offset) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(base + offset));
}

inline void writeU8(u8* base, u32 offset, u8 val) { base[offset] = val; }

inline void writeU16(u8* base, u32 offset, u16 val) {
    *reinterpret_cast<be<u16>*>(base + offset) = val;
}

inline void writeU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<be<u32>*>(base + offset) = val;
}

inline void writeS32(u8* base, u32 offset, s32 val) {
    *reinterpret_cast<be<s32>*>(base + offset) = val;
}

inline void writeF32(u8* base, u32 offset, f32 val) {
    *reinterpret_cast<be<f32>*>(base + offset) = val;
}

inline void writePtr(u8* base, u32 offset, u8* val) {
    *reinterpret_cast<gptr<u8>*>(base + offset) = val;
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(ptr));
#endif
}

inline u8* advancePtr(u8* ptr, u32 delta) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(ptr) + delta);
#else
    return ptr != nullptr ? (ptr + delta) : nullptr;
#endif
}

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

inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<be<s32>>(addr));
#else
    (void)addr;
    return 0;
#endif
}

inline f32 readGuestF32(u32 addr, f32 nativeFallback) {
#if BOTW_GUEST_LAYOUT
    (void)nativeFallback;
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return nativeFallback;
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

inline f32 fmadds(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(c), static_cast<f64>(b)));
}

inline f32 fnmsubs(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 frsqrteOneStep(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 corr = static_cast<f32>(
        -std::fma(static_cast<f64>(estSq), static_cast<f64>(x), -static_cast<f64>(three)));
    return static_cast<f32>(static_cast<f64>(corr) * static_cast<f64>(halfEst));
}

inline u8* allocFromTlsHeap(u8* tlsRouter, u32 size) {
    u8* heap = readPtr(readPtr(tlsRouter, 0u), 44u);
    const u32 vfn = readU32(readPtr(heap, 0u), 20u);
    return callPtr(vfn, heap, size);
}

inline void initEmptyHkArray(u8* arr, u8* tlsRouter) {
    if (arr == nullptr) {
        arr = allocFromTlsHeap(tlsRouter, 12u);
        if (arr == nullptr) {
            return;
        }
    }
    if (arr == nullptr) {
        arr = allocFromTlsHeap(tlsRouter, 12u);
        if (arr == nullptr) {
            return;
        }
    }
    writeU32(arr, 4u, 0u);
    writeU32(arr, 0u, 0u);
    writeU32(arr, 8u, kHkDontDeallocate);
}

inline bool allocateAndResizeSkeleton(u8* self, u8* heap, s32 boneCount) {
    u8* skel = callPtr(kFnAllocAligned, 96u, heap, 16u);
    writePtr(self, 4u, skel);

    if (skel != nullptr) {
        u8* baseObj = skel;
        if (baseObj == nullptr) {
            baseObj = callPtr(kFnAllocHkRefObj, 8u);
        }
        if (baseObj != nullptr) {
            writeU32(baseObj, 0u, kVtableHkReferencedObject);
            writeU32(baseObj, 4u, kHkRefCountInit);
        }
        writeU32(skel, 0u, kVtableSkeleton);
        callVoid(kFnInitHkStringPtr, advancePtr(skel, 8u));
        u8* tlsRouter = callPtr(kFnTlsGetAddr, guestPtr(kAddrTlsRouterKey));
        initEmptyHkArray(advancePtr(skel, 12u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 24u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 36u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 48u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 60u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 72u), tlsRouter);
        initEmptyHkArray(advancePtr(skel, 84u), tlsRouter);
        writePtr(self, 0u, skel);
    } else {
        writePtr(self, 0u, nullptr);
    }

    if (static_cast<s32>(readU32(skel, 32u) & kHkCapacityMask) < boneCount) {
        if (callU32(kFnReserveHkArray, self + 8u, advancePtr(skel, 24u),
                    static_cast<u32>(boneCount), 8u) != 0u) {
            return false;
        }
        skel = readPtr(self, 0u);
    }

    if (static_cast<s32>(readU32(skel, 20u) & kHkCapacityMask) < boneCount) {
        if (callU32(kFnReserveHkArray, self + 8u, advancePtr(skel, 12u),
                    static_cast<u32>(boneCount), 2u) != 0u) {
            return false;
        }
        skel = readPtr(self, 0u);
    }

    if (static_cast<s32>(readU32(skel, 44u) & kHkCapacityMask) < boneCount) {
        if (callU32(kFnReserveHkArray, self + 8u, advancePtr(skel, 36u),
                    static_cast<u32>(boneCount), 48u) != 0u) {
            return false;
        }
        skel = readPtr(self, 0u);
    }

    u8* bonesArr = advancePtr(skel, 24u);
    const s32 bonesCap = static_cast<s32>(readU32(bonesArr, 8u) & kHkCapacityMask);
    if (bonesCap < boneCount) {
        s32 newCap = bonesCap << 1;
        if (boneCount > newCap) {
            newCap = boneCount;
        }
        callVoid(kFnReserveHkArray, self + 8u, bonesArr, static_cast<u32>(newCap), 8u);
    }

    s32 oldSize = readS32(bonesArr, 4u);
    u8* bonesData = readPtr(bonesArr, 0u);
    const s32 excess = oldSize - boneCount;
    if (excess > 0) {
        for (s32 k = excess - 1; k >= 0; --k) {
            u8* elem = advancePtr(bonesData, static_cast<u32>(boneCount + k) * 8u);
            if (elem != nullptr) {
                callVoid(kFnDestroyHkStringPtr, elem, 2u);
            }
        }
        bonesData = readPtr(bonesArr, 0u);
        oldSize = readS32(bonesArr, 4u);
    }

    const s32 toAdd = boneCount - oldSize;
    if (toAdd > 0) {
        for (s32 k = 0; k < toAdd; ++k) {
            u8* elem = advancePtr(bonesData, static_cast<u32>(oldSize + k) * 8u);
            if (elem != nullptr) {
                callVoid(kFnInitHkStringPtr, elem);
                writeU8(elem, 4u, 0u);
            }
        }
    }
    writeS32(bonesArr, 4u, boneCount);

    skel = readPtr(self, 0u);
    u8* parentsArr = advancePtr(skel, 12u);
    const s32 parentsCap = static_cast<s32>(readU32(parentsArr, 8u) & kHkCapacityMask);
    if (parentsCap < boneCount) {
        s32 newCap = parentsCap << 1;
        if (boneCount > newCap) {
            newCap = boneCount;
        }
        callVoid(kFnReserveHkArray, self + 8u, parentsArr, static_cast<u32>(newCap), 2u);
    }
    writeS32(parentsArr, 4u, boneCount);

    skel = readPtr(self, 0u);
    u8* poseArr = advancePtr(skel, 36u);
    const s32 poseCap = static_cast<s32>(readU32(poseArr, 8u) & kHkCapacityMask);
    if (poseCap < boneCount) {
        s32 newCap = poseCap << 1;
        if (boneCount > newCap) {
            newCap = boneCount;
        }
        callVoid(kFnReserveHkArray, self + 8u, poseArr, static_cast<u32>(newCap), 48u);
    }
    writeS32(poseArr, 4u, boneCount);
    return true;
}

inline void writeBodyFlagLoop(u8* body, u32 fnAddr) {
    botw::GuestLocal<LocalStorage03823984Part5<16u>> flagSlots;
    u8* slots = flagSlots->ptr();
    writeU32(slots, 0u, 8u);
    callVoid(fnAddr, body, slots, 1u);
    writeU32(slots, 4u, 10u);
    callVoid(fnAddr, body, slots + 4u, 1u);
    writeU32(slots, 8u, 2u);
    callVoid(fnAddr, body, slots + 8u, 1u);
    writeU32(slots, 12u, 0u);
    callVoid(fnAddr, body, slots + 12u, 1u);
}

inline s32 calcSafeStringLen(const u8* str, u8 nulChar) {
    if (readU8(str, 0u) == nulChar) {
        return 0;
    }
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
        if (readU8(str, static_cast<u32>(len)) == nulChar) {
            return len;
        }
    }
}

} // namespace

void initQsTransformFromMatrixAndScale0380ea50(u8* outTransform, const u8* mtx34,
                                               const u8* scaleVec) {
    const f32 m00 = readF32(mtx34, 0u);
    const f32 m11 = readF32(mtx34, 20u);
    const f32 m22 = readF32(mtx34, 40u);

    const f32 one = readGuestF32(kAddrOneF32, 1.0f);
    const f32 quarter = readGuestF32(kAddrQuarterF32, 0.25f);
    const f32 half = readGuestF32(kAddrHalfF32, 0.5f);

    const f32 sum01 = static_cast<f32>(static_cast<f64>(m00) + static_cast<f64>(m11));
    const f32 trace = static_cast<f32>(static_cast<f64>(sum01) + static_cast<f64>(m22));
    const f32 sum20 = static_cast<f32>(static_cast<f64>(m22) + static_cast<f64>(m00));
    const f32 traceP1 = static_cast<f32>(static_cast<f64>(trace) + static_cast<f64>(one));
    const f32 sum12 = static_cast<f32>(static_cast<f64>(m11) + static_cast<f64>(m22));

    const f32 qW2 = static_cast<f32>(static_cast<f64>(quarter) * static_cast<f64>(traceP1));
    const f32 qX2 = fnmsubs(half, sum12, qW2);
    const f32 qY2 = fnmsubs(half, sum20, qW2);
    const f32 qZ2 = fnmsubs(half, sum01, qW2);

    u32 mode = 3u;
    if (qW2 > qX2) {
        if (qW2 > qY2) {
            mode = (qW2 > qZ2) ? 0u : 3u;
        } else {
            mode = (qY2 > qZ2) ? 2u : 3u;
        }
    } else if (qX2 > qY2) {
        mode = (qX2 > qZ2) ? 1u : 3u;
    } else {
        mode = (qY2 > qZ2) ? 2u : 3u;
    }

    const f32 zero = readGuestF32(kAddrZeroF32, 0.0f);
    const f32 three = readGuestF32(kAddrThreeF32, 3.0f);

    f32 qx = 0.0f;
    f32 qy = 0.0f;
    f32 qz = 0.0f;
    f32 qw = 0.0f;

    if (mode == 0u) {
        const f32 r = (qW2 > zero) ? frsqrteOneStep(qW2, half, three) : zero;
        qw = static_cast<f32>(static_cast<f64>(qW2) * static_cast<f64>(r));
        const f32 s = static_cast<f32>(static_cast<f64>(r) * static_cast<f64>(quarter));
        qx = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 36u)) -
                                              static_cast<f64>(readF32(mtx34, 24u)))) *
            static_cast<f64>(s));
        qy = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 8u)) -
                                              static_cast<f64>(readF32(mtx34, 32u)))) *
            static_cast<f64>(s));
        qz = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 16u)) -
                                              static_cast<f64>(readF32(mtx34, 4u)))) *
            static_cast<f64>(s));
    } else if (mode == 1u) {
        const f32 r = (qX2 > zero) ? frsqrteOneStep(qX2, half, three) : zero;
        qx = static_cast<f32>(static_cast<f64>(qX2) * static_cast<f64>(r));
        const f32 s = static_cast<f32>(static_cast<f64>(r) * static_cast<f64>(quarter));
        qw = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 36u)) -
                                              static_cast<f64>(readF32(mtx34, 24u)))) *
            static_cast<f64>(s));
        qy = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 4u)) +
                                              static_cast<f64>(readF32(mtx34, 16u)))) *
            static_cast<f64>(s));
        qz = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 8u)) +
                                              static_cast<f64>(readF32(mtx34, 32u)))) *
            static_cast<f64>(s));
    } else if (mode == 2u) {
        const f32 r = (qY2 > zero) ? frsqrteOneStep(qY2, half, three) : zero;
        qy = static_cast<f32>(static_cast<f64>(qY2) * static_cast<f64>(r));
        const f32 s = static_cast<f32>(static_cast<f64>(r) * static_cast<f64>(quarter));
        qw = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 8u)) -
                                              static_cast<f64>(readF32(mtx34, 32u)))) *
            static_cast<f64>(s));
        qz = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 24u)) +
                                              static_cast<f64>(readF32(mtx34, 36u)))) *
            static_cast<f64>(s));
        qx = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 16u)) +
                                              static_cast<f64>(readF32(mtx34, 4u)))) *
            static_cast<f64>(s));
    } else {
        const f32 r = (qZ2 > zero) ? frsqrteOneStep(qZ2, half, three) : zero;
        qz = static_cast<f32>(static_cast<f64>(qZ2) * static_cast<f64>(r));
        const f32 s = static_cast<f32>(static_cast<f64>(r) * static_cast<f64>(quarter));
        qw = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 16u)) -
                                              static_cast<f64>(readF32(mtx34, 4u)))) *
            static_cast<f64>(s));
        qx = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 32u)) +
                                              static_cast<f64>(readF32(mtx34, 8u)))) *
            static_cast<f64>(s));
        qy = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(readF32(mtx34, 36u)) +
                                              static_cast<f64>(readF32(mtx34, 24u)))) *
            static_cast<f64>(s));
    }

    botw::GuestLocal<LocalStorage03823984Part5<16u>> qBuf;
    writeF32(qBuf->ptr(), 0u, qx);
    writeF32(qBuf->ptr(), 4u, qy);
    writeF32(qBuf->ptr(), 8u, qz);
    writeF32(qBuf->ptr(), 12u, qw);

    const f32 qLenSq = callF32(kFnQuatLenSq, qBuf->ptr());
    if (qLenSq > zero) {
        const f32 invQ = frsqrteOneStep(qLenSq, half, three);
        qx = static_cast<f32>(static_cast<f64>(qx) * static_cast<f64>(invQ));
        qy = static_cast<f32>(static_cast<f64>(qy) * static_cast<f64>(invQ));
        qz = static_cast<f32>(static_cast<f64>(qz) * static_cast<f64>(invQ));
        qw = static_cast<f32>(static_cast<f64>(qw) * static_cast<f64>(invQ));
    }

    const u32 txBits = readU32(mtx34, 12u);
    const u32 tyBits = readU32(mtx34, 28u);
    const u32 tzBits = readU32(mtx34, 44u);
    const u32 sxBits = readU32(scaleVec, 0u);
    const u32 syBits = readU32(scaleVec, 4u);
    const u32 szBits = readU32(scaleVec, 8u);
    const u32 zeroBits = std::bit_cast<u32>(zero);

    u8* tlsRouter = callPtr(kFnTlsGetAddr, guestPtr(kAddrTlsRouterKey));
    if (outTransform == nullptr) {
        outTransform = allocFromTlsHeap(tlsRouter, 48u);
        if (outTransform == nullptr) {
            return;
        }
    }

    u8* transDst = outTransform;
    if (transDst == nullptr) {
        transDst = allocFromTlsHeap(tlsRouter, 16u);
    }
    if (transDst != nullptr) {
        writeU32(transDst, 0u, txBits);
        writeU32(transDst, 4u, tyBits);
        writeU32(transDst, 8u, tzBits);
        writeU32(transDst, 12u, zeroBits);
    }

    u8* rotDst = advancePtr(outTransform, 16u);
    if (rotDst == nullptr) {
        rotDst = allocFromTlsHeap(tlsRouter, 16u);
    }
    if (rotDst != nullptr) {
        writeF32(rotDst, 0u, qx);
        writeF32(rotDst, 4u, qy);
        writeF32(rotDst, 8u, qz);
        writeF32(rotDst, 12u, qw);
    }

    u8* scaleDst = advancePtr(outTransform, 32u);
    if (scaleDst == nullptr) {
        scaleDst = allocFromTlsHeap(tlsRouter, 16u);
    }
    if (scaleDst != nullptr) {
        writeU32(scaleDst, 0u, sxBits);
        writeU32(scaleDst, 4u, syBits);
        writeU32(scaleDst, 8u, szBits);
        writeU32(scaleDst, 12u, zeroBits);
    }
}
BOTW_EXPORT(0x0380ea50, &initQsTransformFromMatrixAndScale0380ea50);

void applyRagdollBoneModes03810890(u8* self, u8* ragdollCtrl) {
    u32 curCount = readU32(self, 20u);
    s32 rem = static_cast<s32>(curCount);
    if (rem <= 0) {
        return;
    }

    const f32 eps = readGuestF32(kAddrEpsF32, 1.1920928955078125e-07f);
    const f32 zero = readGuestF32(kAddrZeroF32, 0.0f);
    const f32 one = readGuestF32(kAddrOneF32, 1.0f);

    u32 idx = 0u;
    u32 off4 = 0u;

    while (true) {
        u8* bodySlot = readPtr(self, 24u);
        if (idx < curCount) {
            bodySlot = advancePtr(bodySlot, off4);
        }
        u8* body = readPtr(bodySlot, 0u);

        const u32 modeCount = readU32(self, 36u);
        u8* modeSlot = readPtr(self, 40u);
        if (idx < modeCount) {
            modeSlot = advancePtr(modeSlot, off4);
        }
        const u32 mode = readU32(modeSlot, 0u);

        if (mode == 0u) {
            writeBodyFlagLoop(body, kFnSetBodyMotionFlag);
            u8* weightSlot = readPtr(ragdollCtrl, 72u);
            if (idx < readU32(ragdollCtrl, 68u)) {
                weightSlot = advancePtr(weightSlot, off4);
            }
            writeF32(weightSlot, 0u, one);
            callVoid(kFnUpdateBoneControl, ragdollCtrl, idx);
        } else if (mode == 1u) {
            if (readGuestU8(kAddrDebugBodyFlag) != 0u) {
                botw::GuestLocal<LocalStorage03823984Part5<12u>> debugPos;
                callVoid(kFnGetBodyPosDebug, debugPos->ptr(), body);
            }
            writeBodyFlagLoop(body, kFnClearBodyMotionFlag);
            u8* weightSlot = readPtr(ragdollCtrl, 72u);
            if (idx < readU32(ragdollCtrl, 68u)) {
                weightSlot = advancePtr(weightSlot, off4);
            }
            writeF32(weightSlot, 0u, zero);

            s32 impCount = static_cast<s32>(readU8(self, 130u));
            u32 off28 = 0u;
            for (s32 j = 0; j < impCount; ++j, off28 += 28u) {
                u8* imp = readPtr(self, 32u);
                if (static_cast<u32>(j) < readU32(self, 28u)) {
                    imp = advancePtr(imp, off28);
                }
                if (idx != static_cast<u32>(readU16(imp, 24u))) {
                    continue;
                }

                botw::GuestLocal<LocalStorage03823984Part5<12u>> velBuf;
                callVoid(kFnCalcPointVelocity, advancePtr(body, 112u), velBuf->ptr(), imp);

                f32 vx = readF32(velBuf->ptr(), 0u);
                f32 vy = readF32(velBuf->ptr(), 4u);
                f32 vz = readF32(velBuf->ptr(), 8u);
                const f32 ySq = static_cast<f32>(static_cast<f64>(vy) * static_cast<f64>(vy));
                const f32 xySq = fmadds(vx, vx, ySq);
                f32 speed = fmadds(vz, vz, xySq);

                if (speed > zero) {
                    const f32 three = readGuestF32(kAddrThreeF32, 3.0f);
                    const f32 half = readGuestF32(kAddrHalfF32, 0.5f);
                    const f32 invSpeed = frsqrteOneStep(speed, half, three);
                    vx = static_cast<f32>(static_cast<f64>(vx) * static_cast<f64>(invSpeed));
                    vy = static_cast<f32>(static_cast<f64>(vy) * static_cast<f64>(invSpeed));
                    vz = static_cast<f32>(static_cast<f64>(vz) * static_cast<f64>(invSpeed));
                    writeF32(velBuf->ptr(), 0u, vx);
                    writeF32(velBuf->ptr(), 4u, vy);
                    writeF32(velBuf->ptr(), 8u, vz);
                    speed = static_cast<f32>(static_cast<f64>(speed) * static_cast<f64>(invSpeed));
                }

                f32 proj = zero;
                if (speed > zero) {
                    const f32 nx = readF32(imp, 12u);
                    const f32 ny = readF32(imp, 16u);
                    const f32 nz = readF32(imp, 20u);
                    const f32 px = static_cast<f32>(static_cast<f64>(vx) * static_cast<f64>(nx));
                    const f32 py = static_cast<f32>(static_cast<f64>(vy) * static_cast<f64>(ny));
                    const f32 xyDot = static_cast<f32>(static_cast<f64>(px) + static_cast<f64>(py));
                    proj = fmadds(vz, nz, xyDot);
                }

                const f32 mass = callF32(kFnGetBodyMass, body);
                const f32 dampThresh = readGuestF32(kAddrDampThresholdF32, 0.0f);
                const f32 deltaSpeed = fnmsubs(proj, speed, dampThresh);
                const f32 mag =
                    static_cast<f32>(static_cast<f64>(mass) * static_cast<f64>(deltaSpeed));

                const f32 nx = readF32(imp, 12u);
                const f32 ny = readF32(imp, 16u);
                const f32 nz = readF32(imp, 20u);
                f32 scale = zero;
                if (!(mag < zero)) {
                    const f32 maxImp = readGuestF32(kAddrMaxImpulseF32, 0.0f);
                    scale = (mag > maxImp) ? maxImp : mag;
                }

                botw::GuestLocal<LocalStorage03823984Part5<12u>> impulseVec;
                writeF32(impulseVec->ptr(), 0u,
                         static_cast<f32>(static_cast<f64>(nx) * static_cast<f64>(scale)));
                writeF32(impulseVec->ptr(), 4u,
                         static_cast<f32>(static_cast<f64>(ny) * static_cast<f64>(scale)));
                writeF32(impulseVec->ptr(), 8u,
                         static_cast<f32>(static_cast<f64>(nz) * static_cast<f64>(scale)));

                callVoid(kFnSetBodyLinearVel, body, guestPtr(kAddrZeroVec3), eps);
                callVoid(kFnSetBodyAngularVel, body, guestPtr(kAddrZeroVec3), eps);
                callVoid(kFnApplyBodyImpulse, body, impulseVec->ptr(), imp);
                impCount = static_cast<s32>(readU8(self, 130u));
            }
            callVoid(kFnUpdateBoneControl, ragdollCtrl, idx);
        } else if (mode == 2u) {
            writeBodyFlagLoop(body, kFnClearBodyMotionFlag);
            u8* weightSlot = readPtr(ragdollCtrl, 72u);
            if (idx < readU32(ragdollCtrl, 68u)) {
                weightSlot = advancePtr(weightSlot, off4);
            }
            writeF32(weightSlot, 0u, zero);
            callVoid(kFnSetBodyLinearVel, body, guestPtr(kAddrZeroVec3), eps);
            callVoid(kFnSetBodyAngularVel, body, guestPtr(kAddrZeroVec3), eps);
            if (readGuestU8(kAddrDebugBodyFlag) != 0u) {
                botw::GuestLocal<LocalStorage03823984Part5<12u>> debugPos;
                callVoid(kFnGetBodyPosDebug, debugPos->ptr(), body);
            }
            callVoid(kFnUpdateBoneControl, ragdollCtrl, idx);
        } else {
            callVoid(kFnUpdateBoneControl, ragdollCtrl, idx);
        }

        --rem;
        ++idx;
        off4 += 4u;
        if (rem == 0) {
            return;
        }
        curCount = readU32(self, 20u);
    }
}
BOTW_EXPORT(0x03810890, &applyRagdollBoneModes03810890);

u32 initRagdollSkeleton0381fa80(u8* self, u8* modelRes, u8* heap) {
    callVoid(kFnInitSkeletonAlloc, self + 8u, heap);
    u8* skelData = readPtr(readPtr(modelRes, 156u), 0u);
    const u32 countFn = readU32(readPtr(modelRes, 116u), 52u);
    const s32 boneCount = static_cast<s32>(callU32(countFn, modelRes));
    if (boneCount <= 1) {
        return 0u;
    }

    if (!allocateAndResizeSkeleton(self, heap, boneCount)) {
        return 0u;
    }

    const s32 iters = (boneCount > 0) ? boneCount : 1;
    u8* boneArrOffsetField = advancePtr(skelData, 20u);
    u32 entryOff = 0u;
    u32 nameOff = 0u;
    u32 parentOff = 0u;
    for (s32 i = 0; i < iters; ++i, entryOff += 64u, nameOff += 8u, parentOff += 2u) {
        const s32 relOff = readS32(boneArrOffsetField, 0u);
        const u32 baseAddr =
            (relOff != 0) ? (toGuestAddr(boneArrOffsetField) + static_cast<u32>(relOff)) : 0u;
        const u32 boneEntryAddr = baseAddr + entryOff;
        u8* boneEntry = guestPtr(boneEntryAddr);
        const s32 nameRel = readS32(boneEntry, 0u);
        const u32 nameAddr = (nameRel != 0) ? (boneEntryAddr + static_cast<u32>(nameRel)) : 0u;

        u8* curSkel = readPtr(self, 0u);
        callVoid(kFnAssignHkStringPtr, advancePtr(readPtr(curSkel, 24u), nameOff),
                 guestPtr(nameAddr));

        curSkel = readPtr(self, 0u);
        const u16 parentIdx = readU16(boneEntry, 6u);
        writeU16(readPtr(curSkel, 12u), parentOff, parentIdx);

        curSkel = readPtr(self, 0u);
        const s16 signedParent = readS16(readPtr(curSkel, 12u), parentOff);
        if (static_cast<u32>(i) == static_cast<u32>(static_cast<s32>(signedParent))) {
            writeU16(readPtr(curSkel, 12u), parentOff, 0xffffu);
        }
    }
    return 1u;
}
BOTW_EXPORT(0x0381fa80, &initRagdollSkeleton0381fa80);

u32 initFilteredRagdollSkeleton038200e0(u8* self, u8* filter, u8* modelRes, u8* heap) {
    if (filter == nullptr) {
        return callU32(kFnInitRagdollSkeleton, self, modelRes, heap);
    }

    callVoid(kFnInitSkeletonAlloc, self + 8u, heap);
    u8* skelData = readPtr(readPtr(modelRes, 156u), 0u);

    botw::GuestLocal<LocalStorage03823984Part5<128u>> boneMask;
    callVoid(kFnOSBlockSet, boneMask->ptr(), 0u, 128u);

    const u32 filterFn = readU32(readPtr(filter, 0u), 12u);
    const s32 filteredCount =
        static_cast<s32>(callU32(filterFn, filter, boneMask->ptr(), modelRes));
    if (filteredCount <= 1) {
        return 0u;
    }

    if (!allocateAndResizeSkeleton(self, heap, filteredCount)) {
        return 0u;
    }

    const u32 countFn = readU32(readPtr(modelRes, 116u), 52u);
    const s32 totalBones = static_cast<s32>(callU32(countFn, modelRes));
    if (totalBones > 0) {
        u8* boneArrOffsetField = advancePtr(skelData, 20u);
        u32 entryOff = 0u;
        u32 outNameOff = 0u;
        u32 outParentOff = 0u;

        for (s32 i = 0; i < totalBones; ++i, entryOff += 64u) {
            const u32 maskWord = readU32(boneMask->ptr(), static_cast<u32>(i >> 5) * 4u);
            if (((maskWord >> (static_cast<u32>(i) & 31u)) & 1u) == 0u) {
                continue;
            }

            const s32 relOff = readS32(boneArrOffsetField, 0u);
            const u32 baseAddr =
                (relOff != 0) ? (toGuestAddr(boneArrOffsetField) + static_cast<u32>(relOff)) : 0u;
            const u32 boneEntryAddr = baseAddr + entryOff;
            u8* boneEntry = guestPtr(boneEntryAddr);
            const s32 nameRel = readS32(boneEntry, 0u);
            const u32 nameAddr = (nameRel != 0) ? (boneEntryAddr + static_cast<u32>(nameRel)) : 0u;

            u8* curSkel = readPtr(self, 0u);
            callVoid(kFnAssignHkStringPtr, advancePtr(readPtr(curSkel, 24u), outNameOff),
                     guestPtr(nameAddr));

            curSkel = readPtr(self, 0u);
            const u32 parentIdx = static_cast<u32>(readU16(boneEntry, 6u));
            u8* outParentPtr = advancePtr(readPtr(curSkel, 12u), outParentOff);
            if (static_cast<s32>(parentIdx) < totalBones) {
                const s32 wordIdx = static_cast<s32>(parentIdx) >> 5;
                u32 popSum = 0u;
                for (s32 w = 0; w < wordIdx; ++w) {
                    popSum +=
                        callU32(kFnPopCountU32, readU32(boneMask->ptr(), static_cast<u32>(w) * 4u));
                }
                popSum += callU32(kFnPopCountMasked,
                                  readU32(boneMask->ptr(), static_cast<u32>(wordIdx) * 4u),
                                  parentIdx & 31u);
                writeU16(outParentPtr, 0u, static_cast<u16>(popSum - 1u));
            } else {
                writeU16(outParentPtr, 0u, 0xffffu);
            }

            outNameOff += 8u;
            outParentOff += 2u;
        }
    }

    return 1u;
}
BOTW_EXPORT(0x038200e0, &initFilteredRagdollSkeleton038200e0);

void syncRagdollPoseToModel0382151c(u8* self, u32 applyScaleFlag) {
    u8* poseHolder = callPtr(kFnGetPoseHolder, self);
    u8* poseArray = callPtr(kFnGetSyncedLocalPose, poseHolder);

    const s32 modeOverride = readGuestS32(kAddrScaleModeOverride);
    if (modeOverride == 1) {
        applyScaleFlag = 0u;
    } else if (modeOverride == 2) {
        applyScaleFlag = 1u;
    }

    u32 curCount = readU32(self, 20u);
    s32 rem = static_cast<s32>(curCount);
    if (rem <= 0) {
        return;
    }

    const f32 one = readGuestF32(kAddrPoseOneF32, 1.0f);
    const f32 zero = readGuestF32(kAddrPoseZeroF32, 0.0f);
    const f32 half = readGuestF32(kAddrPoseHalfF32, 0.5f);
    const f32 posEps = readGuestF32(kAddrPosePosEpsF32, 1.1920928955078125e-07f);
    const f32 negEps = readGuestF32(kAddrPoseNegEpsF32, -1.1920928955078125e-07f);
    const u8 nulChar = readGuestU8(kAddrSafeStringNullChar);

    bool hasOffset = false;
    u32 idx = 0u;
    u32 off48 = 0u;
    u32 off36 = 0u;

    botw::GuestLocal<LocalStorage03823984Part5<64u>> mat44;
    botw::GuestLocal<LocalStorage03823984Part5<48u>> mtx34;
    botw::GuestLocal<LocalStorage03823984Part5<12u>> scaleBuf;

    while (true) {
        u8* entryBase = readPtr(self, 24u);
        u8* entry = (idx < curCount) ? advancePtr(entryBase, off36) : entryBase;

        if (readU8(entry, 33u) != 0u) {
            const s16 boneIdx0 = readS16(entry, 0u);
            const s16 boneIdx1 = readS16(entry, 2u);
            if (boneIdx0 != -1 && boneIdx1 != -1) {
                f32 offX = std::bit_cast<f32>(readGuestU32(kAddrZeroVec3));
                f32 offY = std::bit_cast<f32>(readGuestU32(kAddrZeroVec3 + 4u));
                f32 offZ = std::bit_cast<f32>(readGuestU32(kAddrZeroVec3 + 8u));
                if (!hasOffset) {
                    offX = static_cast<f32>(static_cast<f64>(offX) +
                                            static_cast<f64>(readF32(self, 28u)));
                    offY = static_cast<f32>(static_cast<f64>(offY) +
                                            static_cast<f64>(readF32(self, 32u)));
                    offZ = static_cast<f32>(static_cast<f64>(offZ) +
                                            static_cast<f64>(readF32(self, 36u)));
                    hasOffset = true;
                }

                u8* pose = advancePtr(readPtr(poseArray, 0u), off48);
                const f32 qx = readF32(pose, 16u);
                const f32 qy = readF32(pose, 20u);
                const f32 qz = readF32(pose, 24u);
                const f32 qw = readF32(pose, 28u);

                const f32 qxSq = static_cast<f32>(static_cast<f64>(qx) * static_cast<f64>(qx));
                const f32 qySq = static_cast<f32>(static_cast<f64>(qy) * static_cast<f64>(qy));
                const f32 qxzSq = fmadds(qz, qz, qxSq);
                const f32 qywSq = fmadds(qw, qw, qySq);
                const f32 qLenSq =
                    static_cast<f32>(static_cast<f64>(qxzSq) + static_cast<f64>(qywSq));

                const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(qLenSq)));
                const f32 estSq = static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(est));
                const f32 err = fnmsubs(qLenSq, estSq, one);
                const f32 halfEst =
                    static_cast<f32>(static_cast<f64>(est) * static_cast<f64>(half));
                const f32 invQ = fmadds(err, halfEst, est);

                writeF32(pose, 16u,
                         static_cast<f32>(static_cast<f64>(qx) * static_cast<f64>(invQ)));
                writeF32(pose, 20u,
                         static_cast<f32>(static_cast<f64>(qy) * static_cast<f64>(invQ)));
                writeF32(pose, 24u,
                         static_cast<f32>(static_cast<f64>(qz) * static_cast<f64>(invQ)));
                writeF32(pose, 28u,
                         static_cast<f32>(static_cast<f64>(qw) * static_cast<f64>(invQ)));

                callVoid(kFnQsTransformToMat44, advancePtr(readPtr(poseArray, 0u), off48),
                         mat44->ptr());

                u8* poseAfter = advancePtr(readPtr(poseArray, 0u), off48);
                u8* m4 = mat44->ptr();
                u8* m34 = mtx34->ptr();
                u8* sc = scaleBuf->ptr();

                writeU32(m34, 0u, readU32(m4, 0u));
                writeU32(m34, 4u, readU32(m4, 16u));
                writeU32(m34, 8u, readU32(m4, 32u));
                const f32 tx =
                    static_cast<f32>(static_cast<f64>(readF32(m4, 48u)) + static_cast<f64>(offX));
                writeF32(m34, 12u, tx);

                writeU32(m34, 16u, readU32(m4, 4u));
                writeU32(m34, 20u, readU32(m4, 20u));
                writeU32(m34, 24u, readU32(m4, 36u));
                const f32 ty =
                    static_cast<f32>(static_cast<f64>(readF32(m4, 52u)) + static_cast<f64>(offY));
                writeF32(m34, 28u, ty);

                writeU32(m34, 32u, readU32(m4, 8u));
                writeU32(m34, 36u, readU32(m4, 24u));
                writeU32(m34, 40u, readU32(m4, 40u));
                const f32 tz =
                    static_cast<f32>(static_cast<f64>(readF32(m4, 56u)) + static_cast<f64>(offZ));
                writeF32(m34, 44u, tz);

                writeU32(sc, 0u, readU32(poseAfter, 32u));
                writeU32(sc, 4u, readU32(poseAfter, 36u));
                writeU32(sc, 8u, readU32(poseAfter, 40u));

                u8* model = readPtr(self, 16u);
                const f32 modelScale = readF32(model, 100u);
                if (modelScale != one && modelScale > zero) {
                    const f32 invScale =
                        static_cast<f32>(static_cast<f64>(one) / static_cast<f64>(modelScale));
                    writeF32(m34, 12u,
                             static_cast<f32>(static_cast<f64>(tx) * static_cast<f64>(invScale)));
                    writeF32(m34, 28u,
                             static_cast<f32>(static_cast<f64>(ty) * static_cast<f64>(invScale)));
                    writeF32(m34, 44u,
                             static_cast<f32>(static_cast<f64>(tz) * static_cast<f64>(invScale)));
                }

                if ((callU32(kFnIsMatrix34Invalid, m34) & 0xffu) == 0u) {
                    if (applyScaleFlag == 0u || readGuestU8(kAddrScaleCheckFlag) != 0u) {
                        const f32 dx =
                            static_cast<f32>(static_cast<f64>(readF32(sc, 0u)) -
                                             static_cast<f64>(readGuestF32(kAddrOneVec3, 1.0f)));
                        bool scaleDiffers = (negEps > dx) || (dx > posEps);
                        if (!scaleDiffers) {
                            const f32 dy = static_cast<f32>(
                                static_cast<f64>(readF32(sc, 4u)) -
                                static_cast<f64>(readGuestF32(kAddrOneVec3 + 4u, 1.0f)));
                            scaleDiffers = (negEps > dy) || (dy > posEps);
                        }
                        if (!scaleDiffers) {
                            const f32 dz = static_cast<f32>(
                                static_cast<f64>(readF32(sc, 8u)) -
                                static_cast<f64>(readGuestF32(kAddrOneVec3 + 8u, 1.0f)));
                            scaleDiffers = (negEps > dz) || (dz > posEps);
                        }

                        if (scaleDiffers) {
                            if (readGuestU8(kAddrScaleCheckFlag) != 0u) {
                                u8* unitEntry = readPtr(self, 24u);
                                if (idx < readU32(self, 20u)) {
                                    unitEntry = advancePtr(unitEntry, off36);
                                }
                                const u32 unitIdx =
                                    static_cast<u32>(static_cast<s32>(readS16(unitEntry, 0u)));
                                u8* unit = nullptr;
                                if (unitIdx < readU32(model, 28u)) {
                                    unit = readPtr(readPtr(model, 36u), unitIdx << 2);
                                }
                                u8* unitObj = readPtr(unit, 0u);
                                botw::GuestLocal<LocalStorage03823984Part5<8u>> unitNameStr;
                                const u32 getNameFn = readU32(readPtr(unitObj, 116u), 44u);
                                callVoid(getNameFn, unitObj, unitNameStr->ptr());

                                botw::GuestLocal<LocalStorage03823984Part5<8u>> linkStr;
                                writeU32(linkStr->ptr(), 0u, kAddrLinkStr);
                                writeU32(linkStr->ptr(), 4u, kVtableSafeString);

                                callVoid(readU32(readPtr(unitNameStr->ptr(), 4u), 28u),
                                         unitNameStr->ptr());
                                const s32 nameLen =
                                    calcSafeStringLen(readPtr(unitNameStr->ptr(), 0u), nulChar);

                                callVoid(readU32(readPtr(linkStr->ptr(), 4u), 28u), linkStr->ptr());
                                const s32 linkLen =
                                    calcSafeStringLen(readPtr(linkStr->ptr(), 0u), nulChar);

                                const s32 maxPos = nameLen - linkLen;
                                if (maxPos >= 0) {
                                    botw::GuestLocal<LocalStorage03823984Part5<8u>> subStr;
                                    const u32 vfnSafeTerm =
                                        readU32(guestPtr(kVtableSafeString), 28u);
                                    for (s32 pos = 0; pos <= maxPos; ++pos) {
                                        writeU32(subStr->ptr(), 0u,
                                                 readU32(unitNameStr->ptr(), 0u) +
                                                     static_cast<u32>(pos));
                                        writeU32(subStr->ptr(), 4u, kVtableSafeString);
                                        callVoid(vfnSafeTerm, subStr->ptr());
                                        callVoid(readU32(readPtr(subStr->ptr(), 4u), 28u),
                                                 subStr->ptr());
                                        const u32 subAddr = readU32(subStr->ptr(), 0u);
                                        callVoid(readU32(readPtr(linkStr->ptr(), 4u), 28u),
                                                 linkStr->ptr());
                                        const u32 linkAddr = readU32(linkStr->ptr(), 0u);
                                        if (subAddr == linkAddr || linkLen <= 0) {
                                            break;
                                        }
                                        const u8* pA = guestPtr(subAddr);
                                        const u8* pB = guestPtr(linkAddr);
                                        bool matched = false;
                                        for (s32 k = 0; k < linkLen; ++k) {
                                            const u8 ca = readU8(pA, static_cast<u32>(k));
                                            const u8 cb = readU8(pB, static_cast<u32>(k));
                                            if (ca != cb) {
                                                break;
                                            }
                                            if (ca == nulChar || k + 1 == linkLen) {
                                                matched = true;
                                                break;
                                            }
                                        }
                                        if (matched) {
                                            break;
                                        }
                                    }
                                }
                                model = readPtr(self, 16u);
                            }

                            if (applyScaleFlag == 0u) {
                                writeF32(sc, 8u, one);
                                writeF32(sc, 4u, one);
                                writeF32(sc, 0u, one);
                            }
                        }
                    }

                    u8* applyEntry = readPtr(self, 24u);
                    if (idx < readU32(self, 20u)) {
                        applyEntry = advancePtr(applyEntry, off36);
                    }
                    callVoid(kFnApplyModelBonePose, model, applyEntry, m34, sc);
                }
            }
        }

        off48 += 48u;
        --rem;
        ++idx;
        off36 += 36u;
        if (rem == 0) {
            return;
        }
        curCount = readU32(self, 20u);
    }
}
BOTW_EXPORT(0x0382151c, &syncRagdollPoseToModel0382151c);

} // namespace ksys
