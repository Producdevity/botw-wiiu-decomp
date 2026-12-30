#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_033504bc {

constexpr u32 kVtableWallClimbDetector = 0x102b4a48u;
constexpr u32 kVtableLayerFilter = 0x102b49c8u;
constexpr u32 kVtableContactIterBase = 0x102ccd20u;
constexpr u32 kVtableContactIterActive = 0x102cd054u;

constexpr u32 kAddrHalfF32 = 0x102b4980u;
constexpr u32 kAddrZeroF32 = 0x102b4990u;
constexpr u32 kAddrThreeF32 = 0x102b4994u;
constexpr u32 kAddrScale1_1F32 = 0x102b49e4u;
constexpr u32 kAddrTenF32 = 0x102b49e8u;
constexpr u32 kAddrPosBackF32 = 0x102b49f0u;
constexpr u32 kAddrNegBackF32 = 0x102b49f4u;
constexpr u32 kAddrNegSideF32 = 0x102b49f8u;
constexpr u32 kAddrPosSideF32 = 0x102b49fcu;
constexpr u32 kAddrSphereRadiusF32 = 0x102b4a34u;
constexpr u32 kAddrEpsilonF32 = 0x102b4a38u;
constexpr u32 kAddrMinContactDistF32 = 0x102b4a3cu;

constexpr u32 kAddrDropHeightF32 = 0x1046d900u;
constexpr u32 kAddrMinStepYF32 = 0x1046d908u;
constexpr u32 kAddrPullBackF32 = 0x1046d910u;
constexpr u32 kAddrDotThreshF32 = 0x1046d914u;
constexpr u32 kAddrDistThreshF32 = 0x1046d918u;
constexpr u32 kAddrMinDeltaYF32 = 0x1046d91cu;
constexpr u32 kAddrMaxDeltaYF32 = 0x1046d920u;
constexpr u32 kAddrNormalPadF32 = 0x1046d924u;
constexpr u32 kAddrMovePadF32 = 0x1046d928u;
constexpr u32 kAddrProbeRadiusF32 = 0x1046d93cu;
constexpr u32 kAddrModeLimitTable = 0x1046d96cu;

constexpr u32 kAddrPairInit = 0x10549db0u;
constexpr u32 kAddrZeroVec3 = 0x10549dd0u;
constexpr u32 kAddrUnitYVec3 = 0x10549de8u;
constexpr u32 kAddrEmptyStrGlobal = 0x10549fecu;

constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnLayerToWordIdx = 0x0332ebe4u;
constexpr u32 kFnLayerToBitMask = 0x0332ec0cu;
constexpr u32 kFnRecordWallHit = 0x0334c370u;
constexpr u32 kFnCheckBlockObstacle = 0x0334d0f8u;
constexpr u32 kFnLayerMaskElemCtor = 0x03350534u;
constexpr u32 kFnSideSlotCtor = 0x033505b8u;
constexpr u32 kFnRunSphereOverlap = 0x034b475cu;
constexpr u32 kFnSetSphereFilter = 0x034b4768u;
constexpr u32 kFnInitSphereQuery = 0x034b4a60u;
constexpr u32 kFnDestroySphereQuery = 0x034b5280u;
constexpr u32 kFnFetchContactPos = 0x034c99ccu;
constexpr u32 kFnSetResolvedMaskBit = 0x034c9b4cu;
constexpr u32 kFnSetRaySegment = 0x034c9df4u;
constexpr u32 kFnGetRayHitPos = 0x034c9f68u;
constexpr u32 kFnGetRayHitNormal = 0x034ca034u;
constexpr u32 kFnInitRaycast = 0x034cc1f8u;
constexpr u32 kFnDestroyRaycast = 0x034cc278u;
constexpr u32 kFnExecuteRaycast = 0x034cc2ccu;
constexpr u32 kFnBeginContactIter = 0x034cefacu;
constexpr u32 kFnEndContactIter = 0x034cf0b4u;
constexpr u32 kFnReadContactPoint = 0x034cf17cu;
constexpr u32 kFnSetCastSegment = 0x034d0170u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnVecCtor = 0x0420cbd8u;
constexpr u32 kFnBzero = 0x04211384u;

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

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *offsetGuest(base, offset) = val; }

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = val;
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u32 readGlobalU32(u32 addr) { return readGuestU32(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline Vec3 readVec3(const u8* base, u32 offset) {
    return {readGuestF32(base, offset), readGuestF32(base, offset + 4u),
            readGuestF32(base, offset + 8u)};
}

inline Vec3 readGlobalVec3(u32 addr) { return readVec3(botw::guest_to_host<const u8>(addr), 0u); }

inline void writeVec3(u8* base, u32 offset, const Vec3& v) {
    writeGuestF32(base, offset, v.x);
    writeGuestF32(base, offset + 4u, v.y);
    writeGuestF32(base, offset + 8u, v.z);
}

inline void copyGuestVec3Bits(u8* dst, u32 dstOff, u32 srcAddr) {
    writeGuestU32(dst, dstOff, readGlobalU32(srcAddr));
    writeGuestU32(dst, dstOff + 4u, readGlobalU32(srcAddr + 4u));
    writeGuestU32(dst, dstOff + 8u, readGlobalU32(srcAddr + 8u));
}

inline void storeLocalVec3(botw::GuestLocal<GuestVec3>& dst, const Vec3& v) {
    writeVec3(reinterpret_cast<u8*>(dst.ptr()), 0u, v);
}

inline f32 mulF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a * b);
    return res;
}

inline f32 addF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a + b);
    return res;
}

inline f32 subF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a - b);
    return res;
}

inline f32 negF32(f32 a) { return std::bit_cast<f32>(std::bit_cast<u32>(a) ^ 0x80000000u); }

inline Vec3 negVec3(const Vec3& v) { return {negF32(v.x), negF32(v.y), negF32(v.z)}; }

inline Vec3 mulVec3Scalar(const Vec3& v, f32 s) {
    return {mulF32(v.x, s), mulF32(v.y, s), mulF32(v.z, s)};
}

inline Vec3 addVec3(const Vec3& a, const Vec3& b) {
    return {addF32(a.x, b.x), addF32(a.y, b.y), addF32(a.z, b.z)};
}

inline Vec3 subVec3(const Vec3& a, const Vec3& b) {
    return {subF32(a.x, b.x), subF32(a.y, b.y), subF32(a.z, b.z)};
}

inline f32 dotVec3Fma(const Vec3& a, const Vec3& b) {
    const f32 xy = addF32(mulF32(a.x, b.x), mulF32(a.y, b.y));
    return std::fmaf(a.z, b.z, xy);
}

inline f32 rsqrtFast(f32 x) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(readGlobalF32(kAddrHalfF32)));
    const f32 sq = static_cast<f32>(est * est);
    const f32 nr = -std::fmaf(sq, x, -readGlobalF32(kAddrThreeF32));
    return mulF32(nr, halfEst);
}

inline u8* getSampleEntry(u8* self, u32 idx) {
    const u32 cap = readGuestU32(self, 0x20u);
    u8* buf = readGuestPtr(self, 0x24u);
    if (idx < cap) {
        buf = offsetGuest(buf, idx * 0x1cu);
    }
    return buf;
}

inline void executeShapeCast(u8* castObj) {
    const u32 vtbl = readGuestU32(castObj, 0x3cu);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, castObj, 1u);
}

inline void normalizeFlatNormal(u8* self) {
    const f32 nx = readGuestF32(self, 0x17cu);
    const f32 nz = readGuestF32(self, 0x184u);
    const f32 lenSq = std::fmaf(nx, nx, mulF32(nz, nz));
    const f32 zero = readGlobalF32(kAddrZeroF32);
    writeGuestF32(self, 0x180u, zero);
    if (lenSq > zero) {
        const f32 inv = rsqrtFast(lenSq);
        const f32 curNz = readGuestF32(self, 0x184u);
        const f32 curNx = readGuestF32(self, 0x17cu);
        const f32 curNy = readGuestF32(self, 0x180u);
        writeGuestF32(self, 0x184u, mulF32(curNz, inv));
        writeGuestF32(self, 0x17cu, mulF32(curNx, inv));
        writeGuestF32(self, 0x180u, mulF32(curNy, inv));
    }
}

} // namespace detail_033504bc
#endif

u8* constructWallClimbDetector(u8* self, u32 owner) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033504bc;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnOperatorNew, 0x1d0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    const u32 zeroBits = readGlobalU32(kAddrZeroF32);
    const u32 threeBits = readGlobalU32(kAddrThreeF32);
    const u32 scale1_1Bits = readGlobalU32(kAddrScale1_1F32);

    writeGuestU32(self, 0x00u, kVtableWallClimbDetector);
    writeGuestU32(self, 0x04u, owner);
    writeGuestU32(self, 0x08u, scale1_1Bits);
    writeGuestU32(self, 0x0cu, threeBits);
    writeGuestU32(self, 0x10u, 0u);
    writeGuestU32(self, 0x14u, 0xffffffffu);
    writeGuestU32(self, 0x18u, 0xffffffffu);
    writeGuestU32(self, 0x1cu, zeroBits);

    writeGuestU32(self, 0x20u, 0u);
    writeGuestU32(self, 0x24u, 0u);

    writeGuestU32(self, 0x28u, 0u);
    writeGuestU32(self, 0x2cu, 0u);
    writeGuestU32(self, 0x30u, 0u);
    writeGuestU32(self, 0x34u, 0u);

    writeGuestU32(self, 0x38u, 0u);
    writeGuestU32(self, 0x3cu, 0u);

    botw::abi::call<void>(kFnVecCtor, offsetGuest(self, 0x40u), 2u, 0x1cu, kFnSideSlotCtor);

    for (u32 off : {0x78u, 0x98u, 0xb8u}) {
        writeGuestU32(self, off + 0x00u, readGlobalU32(kAddrPairInit));
        writeGuestU32(self, off + 0x04u, readGlobalU32(kAddrPairInit + 4u));
        writeGuestU32(self, off + 0x08u, zeroBits);
        writeGuestU32(self, off + 0x0cu, zeroBits);
        writeGuestU32(self, off + 0x10u, zeroBits);
        writeGuestU32(self, off + 0x14u, zeroBits);
        writeGuestU32(self, off + 0x18u, zeroBits);
        writeGuestU8(self, off + 0x1cu, 0u);
    }

    const u32 tenBits = readGlobalU32(kAddrTenF32);
    for (u32 off : {0xd8u, 0x100u}) {
        writeGuestU32(self, off + 0x00u, readGlobalU32(kAddrPairInit));
        writeGuestU32(self, off + 0x04u, readGlobalU32(kAddrPairInit + 4u));
        writeGuestU32(self, off + 0x08u, zeroBits);
        writeGuestU32(self, off + 0x0cu, readGlobalU32(kAddrPairInit));
        writeGuestU32(self, off + 0x10u, readGlobalU32(kAddrPairInit + 4u));
        writeGuestU32(self, off + 0x14u, 4u);
        writeGuestU32(self, off + 0x18u, tenBits);
        writeGuestU32(self, off + 0x1cu, zeroBits);
        writeGuestU32(self, off + 0x20u, zeroBits);
        writeGuestU32(self, off + 0x24u, zeroBits);
    }

    for (u32 off : {0x128u, 0x138u, 0x148u}) {
        writeGuestU32(self, off + 0x00u, 0u);
        writeGuestU32(self, off + 0x04u, 0u);
        writeGuestU32(self, off + 0x08u, 0u);
        writeGuestU32(self, off + 0x0cu, 0u);
    }

    copyGuestVec3Bits(self, 0x158u, kAddrUnitYVec3);
    copyGuestVec3Bits(self, 0x164u, kAddrUnitYVec3);

    for (u32 off : {0x170u, 0x17cu, 0x188u, 0x194u, 0x1a0u, 0x1acu}) {
        copyGuestVec3Bits(self, off, kAddrZeroVec3);
    }

    writeGuestU32(self, 0x1b8u, 0u);

    u8* layerFilter = offsetGuest(self, 0x1bcu);
    writeGuestU32(layerFilter, 0x10u, kVtableLayerFilter);
    botw::abi::call<void>(kFnBzero, layerFilter, 0x10u);
    botw::abi::call<void>(kFnVecCtor, layerFilter, 2u, 8u, kFnLayerMaskElemCtor);

    constexpr u32 kInitialLayers[] = {0u, 8u, 9u, 2u, 12u, 5u, 4u};
    botw::GuestLocal<botw::be<u32>> layerArg(0u);
    for (u32 layer : kInitialLayers) {
        layerArg->set(layer);
        const u32 wordIdx = botw::abi::call<u32>(kFnLayerToWordIdx, layerArg.ptr());
        layerArg->set(layer);
        const u32 bitMask = botw::abi::call<u32>(kFnLayerToBitMask, layerArg.ptr());
        const u32 wordOff = wordIdx < 2u ? wordIdx * 8u : 0u;
        writeGuestU32(layerFilter, wordOff, readGuestU32(layerFilter, wordOff) | bitMask);
    }

    return self;
#else
    (void)owner;
    return self;
#endif
}
BOTW_EXPORT(0x0334a854, &constructWallClimbDetector);

void probeSideCorners(u8* self, const u8* origin, const u8* sideDir, const u8* forwardDir) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033504bc;

    const f32 negBack = readGlobalF32(kAddrNegBackF32);
    const f32 posBack = readGlobalF32(kAddrPosBackF32);
    const f32 negSide = readGlobalF32(kAddrNegSideF32);
    const f32 posSide = readGlobalF32(kAddrPosSideF32);
    const f32 half = readGlobalF32(kAddrHalfF32);

    botw::GuestLocal<std::array<u8, 0x9cu>> rayBuf{};
    botw::GuestLocal<botw::be<u32>> layerArg(0u);
    botw::GuestLocal<GuestVec3> rayStart{};
    botw::GuestLocal<GuestVec3> rayEnd{};
    u8* ray = rayBuf->data();

    for (u32 sideIdx = 0u; sideIdx < 2u; ++sideIdx) {
        u8* slot = offsetGuest(self, 0x40u + sideIdx * 0x1cu);
        writeGuestU8(slot, 0x00u, 0u);

        const Vec3 initOrigin = readVec3(origin, 0x00u);
        storeLocalVec3(rayStart, initOrigin);

        layerArg->set(15u);
        botw::abi::call<void>(kFnInitRaycast, ray, 0u, layerArg.ptr());
        for (u32 layer : {8u, 9u, 2u, 12u}) {
            layerArg->set(layer);
            botw::abi::call<void>(kFnSetResolvedMaskBit, ray, layerArg.ptr());
        }

        Vec3 dir = readVec3(sideDir, 0x00u);
        if (sideIdx == 1u) {
            dir = negVec3(dir);
        }

        const Vec3 startPos =
            addVec3(readVec3(origin, 0x00u), mulVec3Scalar(readVec3(forwardDir, 0x00u), half));
        const Vec3 sideEnd = addVec3(startPos, mulVec3Scalar(dir, posSide));
        storeLocalVec3(rayStart, startPos);
        storeLocalVec3(rayEnd, sideEnd);

        botw::abi::call<void>(kFnSetRaySegment, ray, rayStart.ptr(), rayEnd.ptr());
        botw::abi::call<void>(kFnExecuteRaycast, ray, 0u);

        if (readGuestU8(ray, 0x20u) == 0u) {
            const Vec3 fwdVec = readVec3(forwardDir, 0x00u);
            const Vec3 backStart =
                addVec3(addVec3(readVec3(origin, 0x00u), mulVec3Scalar(fwdVec, half)),
                        mulVec3Scalar(dir, posSide));
            const Vec3 backEnd = addVec3(backStart, mulVec3Scalar(fwdVec, negBack));
            storeLocalVec3(rayStart, backStart);
            storeLocalVec3(rayEnd, backEnd);

            botw::abi::call<void>(kFnSetRaySegment, ray, rayStart.ptr(), rayEnd.ptr());
            botw::abi::call<void>(kFnExecuteRaycast, ray, 0u);

            if (readGuestU8(ray, 0x20u) == 0u) {
                const Vec3 inwardEnd = addVec3(backEnd, mulVec3Scalar(dir, negSide));
                storeLocalVec3(rayStart, backEnd);
                storeLocalVec3(rayEnd, inwardEnd);

                botw::abi::call<void>(kFnSetRaySegment, ray, rayStart.ptr(), rayEnd.ptr());
                const u32 hit = botw::abi::call<u32>(kFnExecuteRaycast, ray, 0u);
                if (hit != 0u) {
                    writeGuestU32(self, 0x1b8u, readGuestU32(self, 0x1b8u) | 0x800u);
                    writeGuestU8(slot, 0x00u, 1u);
                    botw::abi::call<void>(kFnGetRayHitPos, ray, offsetGuest(slot, 0x04u));

                    const Vec3 fwdShift = mulVec3Scalar(readVec3(forwardDir, 0x00u), posBack);
                    writeVec3(slot, 0x04u, addVec3(readVec3(slot, 0x04u), fwdShift));

                    botw::abi::call<void>(kFnGetRayHitNormal, ray, offsetGuest(slot, 0x10u));
                }
            }
        }

        botw::abi::call<void>(kFnDestroyRaycast, ray, 2u);
    }
#else
    (void)self;
    (void)origin;
    (void)sideDir;
    (void)forwardDir;
#endif
}
BOTW_EXPORT(0x0334ba7c, &probeSideCorners);

void probeLedgeStepUp(u8* self, u8* ctx, u8* castA, u8* castB, u32 sampleIdx, const u8* bodyMtx,
                      const u8* moveDir, u32 checkClimbable) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033504bc;

    if ((readGuestU32(self, 0x1b8u) & 0x100u) != 0u) {
        return;
    }
    if (static_cast<s32>(readGuestU32(self, 0x34u)) < 3) {
        return;
    }
    const s32 hitIdx = static_cast<s32>(readGuestU32(self, 0x14u));
    if (hitIdx < 0) {
        return;
    }

    u8* hitEntry = getSampleEntry(self, static_cast<u32>(hitIdx));
    const f32 entryY = readGuestF32(hitEntry, 0x04u);
    const f32 bodyY = readGuestF32(bodyMtx, 0x1cu);
    if (!(subF32(bodyY, entryY) > readGlobalF32(kAddrMinStepYF32))) {
        return;
    }

    const f32 radius = readGlobalF32(kAddrProbeRadiusF32);
    const f32 normalScale = addF32(radius, readGlobalF32(kAddrNormalPadF32));
    u8* castAResult = readGuestPtr(castA, 0x04u);

    const Vec3 startPos =
        addVec3(readVec3(hitEntry, 0x00u), mulVec3Scalar(readVec3(hitEntry, 0x0cu), normalScale));
    const f32 moveScale = addF32(radius, readGlobalF32(kAddrMovePadF32));
    const Vec3 endPos = addVec3(startPos, mulVec3Scalar(readVec3(moveDir, 0x00u), moveScale));

    botw::GuestLocal<GuestVec3> segStart{};
    botw::GuestLocal<GuestVec3> segEnd{};
    storeLocalVec3(segStart, startPos);
    storeLocalVec3(segEnd, endPos);

    botw::abi::call<void>(kFnSetCastSegment, castA, segStart.ptr(), segEnd.ptr());
    executeShapeCast(castA);
    if (readGuestU8(castA, 0x30u) != 0u) {
        return;
    }

    const Vec3 downStart = endPos;
    const Vec3 downEnd = {endPos.x, subF32(endPos.y, readGlobalF32(kAddrDropHeightF32)), endPos.z};
    storeLocalVec3(segStart, downStart);
    storeLocalVec3(segEnd, downEnd);

    botw::abi::call<void>(kFnSetCastSegment, castB, segStart.ptr(), segEnd.ptr());
    if (botw::abi::call<u32>(kFnCheckBlockObstacle, self, castB) != 0u) {
        return;
    }

    botw::abi::call<void>(kFnSetCastSegment, castA, segStart.ptr(), segEnd.ptr());
    executeShapeCast(castA);

    bool needBackProbe = true;
    bool gotLedgeHit = false;
    if (readGuestU8(castA, 0x30u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x14u>> iterA{};
        botw::GuestLocal<std::array<u8, 0x14u>> iterB{};
        botw::GuestLocal<GuestVec3> contactPos{};

        u8* iterAPtr = iterA->data();
        u8* iterBPtr = iterB->data();
        botw::abi::call<void>(kFnBeginContactIter, iterAPtr, offsetGuest(castAResult, 0x34u),
                              readGuestU32(castAResult, 0x08u));
        writeGuestU32(iterAPtr, 0x10u, kVtableContactIterBase);

        botw::abi::call<void>(kFnEndContactIter, iterBPtr, offsetGuest(castAResult, 0x34u),
                              readGuestU32(castAResult, 0x08u), 1u);
        const u32 curNode = readGuestU32(iterAPtr, 0x00u);
        const u32 endNode = readGuestU32(iterBPtr, 0x00u);
        writeGuestU32(iterBPtr, 0x10u, kVtableContactIterBase);

        if (curNode != endNode) {
            botw::abi::call<void>(kFnFetchContactPos, iterAPtr, contactPos.ptr(), 1u);
            needBackProbe = false;
            gotLedgeHit = true;
        }
    }

    const f32 backDist = negF32(readGlobalF32(kAddrPullBackF32));
    const Vec3 backOffset = mulVec3Scalar(readVec3(moveDir, 0x00u), backDist);

    if (needBackProbe) {
        const Vec3 probeEnd = addVec3(downEnd, backOffset);
        storeLocalVec3(segStart, downEnd);
        storeLocalVec3(segEnd, probeEnd);
        botw::abi::call<void>(kFnSetCastSegment, castA, segStart.ptr(), segEnd.ptr());
        executeShapeCast(castA);
        if (readGuestU8(castA, 0x30u) != 0u) {
            gotLedgeHit = true;
        }
    }

    if (!gotLedgeHit) {
        return;
    }

    writeGuestU32(self, 0x18u, readGuestU32(self, 0x14u));
    botw::abi::call<void>(kFnRecordWallHit, self, ctx, castA, sampleIdx, checkClimbable, 1u);

    u8* firstEntry = getSampleEntry(self, sampleIdx);
    writeGuestU32(self, 0x17cu, readGuestU32(firstEntry, 0x0cu));
    writeGuestU32(self, 0x180u, readGuestU32(firstEntry, 0x10u));
    writeGuestU32(self, 0x184u, readGuestU32(firstEntry, 0x14u));

    const Vec3 diff = subVec3(downEnd, downStart);
    const f32 half = readGlobalF32(kAddrHalfF32);
    writeGuestU32(self, 0x14u, readGuestU32(self, 0x18u));

    const Vec3 midPos = addVec3(downStart, mulVec3Scalar(diff, half));
    const Vec3 midEnd = addVec3(midPos, backOffset);
    storeLocalVec3(segStart, midPos);
    storeLocalVec3(segEnd, midEnd);

    botw::abi::call<void>(kFnSetCastSegment, castA, segStart.ptr(), segEnd.ptr());
    executeShapeCast(castA);
    if (readGuestU8(castA, 0x30u) == 0u) {
        return;
    }

    const u32 nextIdx = sampleIdx + 1u;
    botw::abi::call<void>(kFnRecordWallHit, self, ctx, castA, nextIdx, checkClimbable, 1u);
    writeGuestU32(self, 0x1b8u, readGuestU32(self, 0x1b8u) | 0x8000u);

    u8* secondEntry = getSampleEntry(self, nextIdx);
    const Vec3 sumNormal = addVec3(readVec3(self, 0x17cu), readVec3(secondEntry, 0x0cu));
    writeVec3(self, 0x17cu, sumNormal);
    normalizeFlatNormal(self);
#else
    (void)self;
    (void)ctx;
    (void)castA;
    (void)castB;
    (void)sampleIdx;
    (void)bodyMtx;
    (void)moveDir;
    (void)checkClimbable;
#endif
}
BOTW_EXPORT(0x0334d738, &probeLedgeStepUp);

void evaluateWallGripCandidate(u8* self, const u8* queryParam) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033504bc;

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 half = readGlobalF32(kAddrHalfF32);

    if (readGuestU8(queryParam, 0x48u) != 0u && static_cast<s32>(readGuestU32(self, 0x18u)) >= 0) {
        u32 flags = readGuestU32(self, 0x1b8u);
        if ((flags & 0x8000u) != 0u) {
            if ((flags & 0x2u) != 0u) {
                return;
            }

            const u32 modeIdx = readGuestU32(queryParam, 0x4cu);
            const u8* stateObj = readGuestPtr(queryParam, 0x60u);
            const Vec3 queryPos = {readGuestF32(queryParam, 0x18u), readGuestF32(queryParam, 0x28u),
                                   readGuestF32(queryParam, 0x38u)};
            const u32 limitEntryAddr = kAddrModeLimitTable + (modeIdx << 4);

            bool shouldSelect = (flags & 0x10u) == 0u;
            if (shouldSelect) {
                const f32 limH = readGlobalF32(limitEntryAddr + 0x04u);
                const f32 negLimH = negF32(limH);
                if (!(readGuestF32(stateObj, 0x1cu) < negLimH) ||
                    readGuestF32(stateObj, 0x24u) < limH) {
                    shouldSelect = false;
                } else {
                    const f32 sVal = readGuestF32(stateObj, 0x0cu);
                    if (!(sVal < readGlobalF32(limitEntryAddr + 0x08u)) &&
                        !(sVal > readGlobalF32(limitEntryAddr + 0x0cu)) &&
                        readGuestU32(stateObj, 0x14u) != 3u) {
                        shouldSelect = false;
                    }
                }
            }

            if (shouldSelect) {
                if ((flags & 0x40u) != 0u) {
                    const f32 dot = dotVec3Fma(readVec3(self, 0x17cu), readVec3(queryParam, 0x00u));
                    if (dot > readGlobalF32(kAddrDotThreshF32)) {
                        botw::GuestLocal<GuestVec3> diffBuf{};
                        const Vec3 diffXZ = {subF32(readGuestF32(self, 0x170u), queryPos.x), zero,
                                             subF32(readGuestF32(self, 0x178u), queryPos.z)};
                        storeLocalVec3(diffBuf, diffXZ);
                        const f32 dist = botw::abi::call<f32>(kFnVec3Length, diffBuf.ptr());
                        if (dist < readGlobalF32(kAddrDistThreshF32)) {
                            flags = readGuestU32(self, 0x1b8u) | 0x2u;
                            writeGuestU32(self, 0x1b8u, flags);
                        } else {
                            flags = readGuestU32(self, 0x1b8u);
                        }
                    }
                } else {
                    Vec3 bestPos = readGlobalVec3(kAddrZeroVec3);
                    f32 bestDist = zero;
                    botw::GuestLocal<GuestVec3> diffBuf{};

                    u32 count = readGuestU32(self, 0x34u);
                    for (s32 i = 0; i < static_cast<s32>(count - 2u); ++i) {
                        const u8* ringBuf = readGuestPtr(self, 0x28u);
                        u32 elemIdx = 0u;
                        if (static_cast<u32>(i) < count) {
                            const s32 head = static_cast<s32>(readGuestU32(self, 0x30u));
                            const s32 cap = static_cast<s32>(readGuestU32(self, 0x2cu));
                            s32 pos =
                                static_cast<s32>(static_cast<u32>(head) + static_cast<u32>(i));
                            if (pos >= cap) {
                                pos =
                                    static_cast<s32>(static_cast<u32>(pos) - static_cast<u32>(cap));
                            }
                            elemIdx = readGuestU32(ringBuf, static_cast<u32>(pos) * 4u);
                        } else {
                            elemIdx = readGuestU32(ringBuf, 0u);
                        }

                        u8* entry = getSampleEntry(self, elemIdx);
                        if (readGuestU8(entry, 0x1bu) != 0u) {
                            continue;
                        }

                        const Vec3 delta = subVec3(readVec3(entry, 0x00u), queryPos);
                        storeLocalVec3(diffBuf, delta);
                        const f32 dist = botw::abi::call<f32>(kFnVec3Length, diffBuf.ptr());
                        count = readGuestU32(self, 0x34u);
                        if (dist > bestDist) {
                            bestPos = readVec3(entry, 0x00u);
                            bestDist = dist;
                        }
                    }

                    bool accepted = false;
                    if (bestDist > zero) {
                        const f32 dy = subF32(queryPos.y, bestPos.y);
                        if (dy > readGlobalF32(kAddrMinDeltaYF32) &&
                            dy < readGlobalF32(kAddrMaxDeltaYF32)) {
                            const Vec3 xzDiff = {subF32(bestPos.x, queryPos.x), zero,
                                                 subF32(bestPos.z, queryPos.z)};
                            storeLocalVec3(diffBuf, xzDiff);
                            const f32 xzDist = botw::abi::call<f32>(kFnVec3Length, diffBuf.ptr());
                            if (xzDist < readGlobalF32(kAddrDistThreshF32)) {
                                const f32 dot =
                                    dotVec3Fma(readVec3(self, 0x17cu), readVec3(queryParam, 0x00u));
                                if (dot > readGlobalF32(kAddrDotThreshF32)) {
                                    flags = readGuestU32(self, 0x1b8u) | 0x42u;
                                    writeVec3(self, 0x170u, bestPos);
                                    writeGuestU32(self, 0x1b8u, flags);
                                    accepted = true;
                                }
                            }
                        }
                    }
                    if (!accepted) {
                        flags = readGuestU32(self, 0x1b8u);
                    }
                }
            }

            if ((flags & 0x40u) != 0u) {
                const f32 dy = subF32(queryPos.y, readGuestF32(self, 0x174u));
                const f32 clearance = subF32(readGuestF32(stateObj, 0x24u), dy);
                if (clearance > readGlobalF32(limitEntryAddr + 0x04u)) {
                    botw::GuestLocal<std::array<u8, 0x50u>> sphereBuf{};
                    botw::GuestLocal<GuestVec3> centerBuf{};
                    botw::GuestLocal<botw::be<u32>> layerArg(3u);
                    botw::GuestLocal<botw::be<u32>> subArg(0u);

                    const Vec3 center = addVec3(readVec3(self, 0x170u),
                                                mulVec3Scalar(readVec3(self, 0x17cu), half));
                    storeLocalVec3(centerBuf, center);

                    u8* sphereQ = sphereBuf->data();
                    botw::abi::call<void>(kFnInitSphereQuery, sphereQ, centerBuf.ptr(),
                                          layerArg.ptr(), subArg.ptr(), 0u, 0x80u,
                                          guestPtr(kAddrEmptyStrGlobal), 0u, 0u,
                                          readGlobalF32(kAddrSphereRadiusF32));
                    botw::abi::call<void>(kFnSetSphereFilter, sphereQ, offsetGuest(self, 0x1bcu));

                    const u32 overlapHit = botw::abi::call<u32>(kFnRunSphereOverlap, sphereQ, 1u);
                    if (overlapHit != 0u) {
                        u8* overlapList = readGuestPtr(sphereQ, 0x04u);
                        botw::GuestLocal<std::array<u8, 0x14u>> rawIterBuf{};
                        botw::GuestLocal<std::array<u8, 0x14u>> curIterBuf{};
                        botw::GuestLocal<std::array<u8, 0x14u>> endIterBuf{};
                        botw::GuestLocal<GuestVec3> contactPosBuf{};
                        botw::GuestLocal<GuestVec3> relBuf{};

                        u8* rawIter = rawIterBuf->data();
                        u8* curIter = curIterBuf->data();
                        u8* endIter = endIterBuf->data();

                        botw::abi::call<void>(kFnBeginContactIter, rawIter,
                                              offsetGuest(overlapList, 0x34u),
                                              readGuestU32(overlapList, 0x08u));
                        writeGuestU32(curIter, 0x00u, readGuestU32(rawIter, 0x00u));
                        writeGuestU32(curIter, 0x04u, readGuestU32(rawIter, 0x04u));
                        writeGuestU32(curIter, 0x08u, readGuestU32(rawIter, 0x08u));
                        writeGuestU32(curIter, 0x0cu, readGuestU32(rawIter, 0x0cu));
                        writeGuestU32(curIter, 0x10u, kVtableContactIterActive);
                        writeGuestU32(rawIter, 0x10u, kVtableContactIterBase);

                        botw::abi::call<void>(kFnEndContactIter, endIter,
                                              offsetGuest(overlapList, 0x34u),
                                              readGuestU32(overlapList, 0x08u), 1u);
                        const u32 endNode = readGuestU32(endIter, 0x00u);
                        u32 curNode = readGuestU32(curIter, 0x00u);
                        writeGuestU32(endIter, 0x10u, kVtableContactIterBase);

                        if (curNode != endNode) {
                            const f32 eps = readGlobalF32(kAddrEpsilonF32);
                            const f32 minDist = readGlobalF32(kAddrMinContactDistF32);

                            while (curNode != endNode) {
                                const u8* contactObj = readGuestPtr(guestPtr(curNode), 0x00u);
                                Vec3 negNormal = {negF32(readGuestF32(contactObj, 0x14u)),
                                                  negF32(readGuestF32(contactObj, 0x18u)),
                                                  negF32(readGuestF32(contactObj, 0x1cu))};

                                botw::abi::call<void>(kFnReadContactPoint, curIter,
                                                      contactPosBuf.ptr(), 1u);
                                const Vec3 contactPos =
                                    readVec3(reinterpret_cast<const u8*>(contactPosBuf.ptr()), 0u);
                                storeLocalVec3(relBuf, subVec3(contactPos, readVec3(self, 0x170u)));
                                const f32 relDist =
                                    botw::abi::call<f32>(kFnVec3Length, relBuf.ptr());

                                if (relDist > minDist) {
                                    const f32 lenSq = std::fmaf(negNormal.x, negNormal.x,
                                                                mulF32(negNormal.z, negNormal.z));
                                    negNormal.y = zero;
                                    f32 normLen = lenSq;
                                    if (lenSq > zero) {
                                        const f32 inv = rsqrtFast(lenSq);
                                        negNormal.x = mulF32(negNormal.x, inv);
                                        negNormal.y = mulF32(negNormal.y, inv);
                                        negNormal.z = mulF32(negNormal.z, inv);
                                        normLen = mulF32(lenSq, inv);
                                    }
                                    if (normLen > eps) {
                                        const f32 dot =
                                            dotVec3Fma(negNormal, readVec3(self, 0x17cu));
                                        if (dot < readGlobalF32(kAddrDotThreshF32)) {
                                            writeGuestU32(self, 0x1b8u,
                                                          readGuestU32(self, 0x1b8u) & ~0x42u);
                                            break;
                                        }
                                    }
                                }

                                curNode = readGuestU32(curIter, 0x00u);
                                const u32 iterLimit = readGuestU32(curIter, 0x08u);
                                for (;;) {
                                    curNode += 4u;
                                    writeGuestU32(curIter, 0x00u, curNode);
                                    if (curNode == iterLimit) {
                                        break;
                                    }
                                    const u8* item = readGuestPtr(guestPtr(curNode), 0x00u);
                                    if ((readGuestU8(item, 0x44u) & 1u) == 0u) {
                                        break;
                                    }
                                }
                            }
                        }
                    }

                    botw::abi::call<void>(kFnDestroySphereQuery, sphereQ, 2u);
                }
            }
        }
    }

    const u32 postFlags = readGuestU32(self, 0x1b8u);
    if ((postFlags & 0x2u) != 0u || (postFlags & 0x800u) == 0u) {
        return;
    }

    for (u32 sideIdx = 0u; sideIdx < 2u; ++sideIdx) {
        const u8* slot = offsetGuestConst(self, 0x40u + sideIdx * 0x1cu);
        if (readGuestU8(slot, 0x00u) == 0u) {
            continue;
        }

        writeGuestU32(self, 0x170u, readGuestU32(slot, 0x04u));
        writeGuestU32(self, 0x174u, readGuestU32(slot, 0x08u));
        writeGuestU32(self, 0x178u, readGuestU32(slot, 0x0cu));
        writeGuestU32(self, 0x17cu, readGuestU32(slot, 0x10u));
        writeGuestU32(self, 0x180u, readGuestU32(slot, 0x14u));
        writeGuestU32(self, 0x184u, readGuestU32(slot, 0x18u));

        normalizeFlatNormal(self);
        return;
    }
#else
    (void)self;
    (void)queryParam;
#endif
}
BOTW_EXPORT(0x0334f790, &evaluateWallGripCandidate);

} // namespace ksys
