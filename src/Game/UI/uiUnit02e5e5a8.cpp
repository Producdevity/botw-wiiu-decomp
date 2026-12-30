#include <array>
#include <bit>
#include <cmath>
#include <utility>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_uiUnit02e5e5a8 {

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct GuestDelegate {
    botw::be<u32> vtbl;
    botw::be<u32> obj;
    botw::be<u32> flags;
    botw::be<u32> fn;
};

u8* ptrAt(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

u8 readU8(u8* base, u32 offset) { return *ptrAt(base, offset); }

void writeU8(u8* base, u32 offset, u8 value) { *ptrAt(base, offset) = value; }

u32 readU32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)); }

void writeU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(ptrAt(base, offset)) = value;
}

f32 readF32(u8* base, u32 offset) { return *reinterpret_cast<botw::be<f32>*>(ptrAt(base, offset)); }

u8 readGlobalU8(u32 addr) { return *guestPtr(addr); }

u32 readGlobalU32(u32 addr) { return *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)); }

void writeGlobalU32(u32 addr, u32 value) {
    *reinterpret_cast<botw::be<u32>*>(guestPtr(addr)) = value;
}

f32 readGlobalF32(u32 addr) { return *reinterpret_cast<botw::be<f32>*>(guestPtr(addr)); }

template <typename Ret, typename... Args>
Ret vcallAt(u8* obj, u32 vtableFieldOff, u32 slotOff, Args&&... args) {
    const u32 vtable = readU32(obj, vtableFieldOff);
    const u32 fnAddr = readGlobalU32(vtable + slotOff);
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

f32 invSqrt(f32 x, f32 halfVal, f32 threeVal) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfVal));
    const f32 factor = std::fma(-estSq, x, threeVal);
    return factor * halfEst;
}

void copyGlobalZeroVec(GuestVec3* dst) {
    dst->x = readGlobalF32(0x10549dd0u);
    dst->y = readGlobalF32(0x10549dd4u);
    dst->z = readGlobalF32(0x10549dd8u);
}

f32 addUnfusedMul(f32 base, f32 lhs, f32 rhs) {
    const volatile f32 prod = lhs * rhs;
    return base + prod;
}

void offsetHitPointWrapper(u8* rayPtr, f32 zeroVal, f32 halfVal, f32 threeVal, f32 normalOffset,
                           GuestVec3* pt) {
    botw::GuestLocal<GuestVec3> hitPos;
    botw::GuestLocal<GuestVec3> hitNorm;
    botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
    botw::abi::call<void>(0x02e382a4u, rayPtr, hitNorm.ptr());
    f32 nx = hitNorm.ptr()->x;
    f32 ny = hitNorm.ptr()->y;
    f32 nz = hitNorm.ptr()->z;
    const f32 lenSq = std::fma(nz, nz, std::fma(nx, nx, ny * ny));
    if (lenSq > zeroVal) {
        const f32 inv = invSqrt(lenSq, halfVal, threeVal);
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    pt->x = addUnfusedMul(static_cast<f32>(hitPos.ptr()->x), nx, normalOffset);
    pt->y = addUnfusedMul(static_cast<f32>(hitPos.ptr()->y), ny, normalOffset);
    pt->z = addUnfusedMul(static_cast<f32>(hitPos.ptr()->z), nz, normalOffset);
}

void offsetHitPointDirect(u8* rayPtr, f32 zeroVal, f32 halfVal, f32 threeVal, f32 normalOffset,
                          GuestVec3* pt) {
    botw::GuestLocal<GuestVec3> hitPos;
    botw::GuestLocal<GuestVec3> hitNorm;
    copyGlobalZeroVec(hitPos.ptr());
    botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
    copyGlobalZeroVec(hitNorm.ptr());
    botw::abi::call<void>(0x034ca034u, rayPtr, hitNorm.ptr());
    f32 nx = hitNorm.ptr()->x;
    f32 ny = hitNorm.ptr()->y;
    f32 nz = hitNorm.ptr()->z;
    const f32 lenSq = std::fma(nz, nz, std::fma(nx, nx, ny * ny));
    if (lenSq > zeroVal) {
        const f32 inv = invSqrt(lenSq, halfVal, threeVal);
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    pt->x = static_cast<f32>(hitPos.ptr()->x) + nx * normalOffset;
    pt->y = static_cast<f32>(hitPos.ptr()->y) + ny * normalOffset;
    pt->z = static_cast<f32>(hitPos.ptr()->z) + nz * normalOffset;
}

} // namespace detail_uiUnit02e5e5a8
#endif

void lookupOrNotifyActor_02e56ac8(u8* nameStr, u8* subNameStr, u8* extraArg, u8* foundCb,
                                  u8* notFoundCb) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e5e5a8;

    if (!foundCb || !notFoundCb)
        return;
    const u32 mgrA = readGlobalU32(0x1047c244u);
    if (mgrA == 0u)
        return;
    const u32 mgrB = readGlobalU32(0x1047c318u);
    if (mgrB == 0u)
        return;

    const u8 firstChar = readGlobalU8(readU32(subNameStr, 0u));
    const u8 emptyTerm = readGlobalU8(0x10263a00u);

    botw::GuestLocal<std::array<u8, 164>> searchObj;
    u8* searchObjPtr = searchObj.ptr()->data();
    if (firstChar == emptyTerm)
        botw::abi::call<void>(0x03392ee0u, searchObjPtr, extraArg, guestPtr(0x10549fecu));
    else
        botw::abi::call<void>(0x03392ee0u, searchObjPtr, extraArg, subNameStr);

    botw::GuestLocal<botw::be<u32>> modeArg;
    *modeArg.ptr() = 5u;
    botw::GuestLocal<GuestDelegate> dlg;
    dlg.ptr()->vtbl = 0x10216258u;
    dlg.ptr()->obj = botw::host_to_guest(searchObjPtr);
    dlg.ptr()->flags = 0x0000ffffu;
    dlg.ptr()->fn = 0x033930b4u;
    botw::abi::call<void>(0x0378fb68u, guestPtr(mgrA), nameStr, dlg.ptr(), modeArg.ptr());

    u8* linkPtr = ptrAt(searchObjPtr, 152u);
    if (botw::abi::call<u32>(0x0378da88u, linkPtr) == 0u) {
        const u32 foundAddr =
            botw::abi::call<u32>(0x037c7f54u, guestPtr(mgrB), nameStr, subNameStr, extraArg);
        if (foundAddr != 0u)
            vcallAt<void>(notFoundCb, 0u, 0x0cu, guestPtr(foundAddr));
        botw::abi::call<void>(0x0378da14u, linkPtr);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> holder;
    u8* holderPtr = holder.ptr()->data();
    writeU8(holderPtr, 0u, 0u);
    writeU32(holderPtr, 4u, 0u);
    writeU8(holderPtr, 8u, 0u);

    if (static_cast<s32>(readU32(linkPtr, 4u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, holderPtr, 0u);
    } else {
        const u32 lockHandle = botw::abi::call<u32>(0x0378d87cu, guestPtr(readU32(linkPtr, 0u)));
        u32 actorAddr =
            botw::abi::call<u32>(0x0378d8dcu, guestPtr(readU32(linkPtr, 0u)), readU32(linkPtr, 4u),
                                 static_cast<u32>(readU8(linkPtr, 8u)));
        if (actorAddr != 0u) {
            if (readGlobalU32(0x10485cd8u) == 0u) {
                writeGlobalU32(0x10485cdcu, 0x102161d8u);
                writeGlobalU32(0x10485cd8u, 1u);
            }
            if (vcallAt<u32>(guestPtr(actorAddr), 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u)
                actorAddr = 0u;
            botw::abi::call<void>(0x031f9dc0u, holderPtr, guestPtr(actorAddr));
        }
        if (lockHandle != 0u)
            botw::abi::call<void>(0x030bb69cu, guestPtr(lockHandle));
    }

    vcallAt<void>(foundCb, 0u, 0x0cu, holderPtr);
    botw::abi::call<void>(0x031f9d70u, holderPtr, 2u);
    botw::abi::call<void>(0x0378da14u, linkPtr);
#else
    (void)nameStr;
    (void)subNameStr;
    (void)extraArg;
    (void)foundCb;
    (void)notFoundCb;
#endif
}

f32 calcTerrainSlope_02e5c390(u8* posPtr, u8* prevPosPtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e5e5a8;

    botw::GuestLocal<std::array<u8, 204>> ray;
    u8* rayPtr = ray.ptr()->data();
    botw::GuestLocal<botw::be<u32>> maskVal;
    *maskVal.ptr() = 15u;
    botw::abi::call<void>(0x02e37e1cu, rayPtr, maskVal.ptr());
    botw::abi::call<void>(0x02e37fa4u, rayPtr);

    botw::GuestLocal<GuestVec3> origin;
    origin.ptr()->x = readF32(posPtr, 0u);
    origin.ptr()->y = readF32(posPtr, 4u);
    origin.ptr()->z = readF32(posPtr, 8u);
    botw::abi::call<void>(0x02e37f04u, rayPtr, origin.ptr());

    const f32 probeH = readGlobalF32(0x10216518u);
    botw::GuestLocal<GuestVec3> endPt;
    endPt.ptr()->x = origin.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(origin.ptr()->y) + probeH;
    endPt.ptr()->z = origin.ptr()->z;
    botw::abi::call<void>(0x02e37f54u, rayPtr, endPt.ptr());

    f32 topY = static_cast<f32>(origin.ptr()->y) + probeH;
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
        topY = hitPos.ptr()->y;
    }
    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, origin.ptr());

    endPt.ptr()->x = origin.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(origin.ptr()->y) - probeH;
    endPt.ptr()->z = origin.ptr()->z;
    botw::abi::call<void>(0x02e37f54u, rayPtr, endPt.ptr());

    f32 botY = static_cast<f32>(origin.ptr()->y) - probeH;
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
        botY = hitPos.ptr()->y;
    }

    const f32 zeroVal = readGlobalF32(0x10216180u);
    if ((topY - botY) < readGlobalF32(0x1021651cu)) {
        botw::abi::call<void>(0x02e37ea8u, rayPtr, 2u);
        return zeroVal;
    }

    f32 dirX = readF32(posPtr, 0u) - readF32(prevPosPtr, 0u);
    f32 dirY = zeroVal;
    f32 dirZ = readF32(posPtr, 8u) - readF32(prevPosPtr, 8u);
    const f32 threeVal = readGlobalF32(0x1021648cu);
    const f32 halfVal = readGlobalF32(0x10216470u);
    const f32 dirLenSq = std::fma(dirX, dirX, dirZ * dirZ);
    if (dirLenSq > zeroVal) {
        const f32 inv = invSqrt(dirLenSq, halfVal, threeVal);
        dirX *= inv;
        dirY *= inv;
        dirZ *= inv;
    }

    origin.ptr()->y = botY;
    const f32 step1 = readGlobalF32(0x10216488u);
    const f32 oneVal = readGlobalF32(0x10216184u);
    botw::GuestLocal<GuestVec3> pt1;
    pt1.ptr()->x = addUnfusedMul(static_cast<f32>(origin.ptr()->x), dirX, step1);
    pt1.ptr()->y = addUnfusedMul(static_cast<f32>(origin.ptr()->y), dirY, step1) + oneVal;
    pt1.ptr()->z = static_cast<f32>(origin.ptr()->z) + (dirZ + dirZ);

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, posPtr);
    botw::abi::call<void>(0x02e37f54u, rayPtr, pt1.ptr());
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        offsetHitPointWrapper(rayPtr, zeroVal, halfVal, threeVal, readGlobalF32(0x10216520u),
                              pt1.ptr());
    }

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, pt1.ptr());
    endPt.ptr()->x = pt1.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt1.ptr()->y) - probeH;
    endPt.ptr()->z = pt1.ptr()->z;
    botw::abi::call<void>(0x02e37f54u, rayPtr, endPt.ptr());
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
        pt1.ptr()->y = hitPos.ptr()->y;
    } else {
        pt1.ptr()->y = origin.ptr()->y;
    }

    const f32 d1x = static_cast<f32>(pt1.ptr()->x) - static_cast<f32>(origin.ptr()->x);
    const f32 d1y = static_cast<f32>(pt1.ptr()->y) - static_cast<f32>(origin.ptr()->y);
    const f32 d1z = static_cast<f32>(pt1.ptr()->z) - static_cast<f32>(origin.ptr()->z);
    const f32 xzSq1 = std::fma(d1x, d1x, d1z * d1z);
    const f32 xzLen1 =
        (xzSq1 > zeroVal) ? (invSqrt(xzSq1, halfVal, threeVal) * xzSq1) : (zeroVal * xzSq1);
    const f32 ang1 = botw::abi::call<f32>(0x04210e90u, d1y, xzLen1) * readGlobalF32(0x102164d0u);
    const f32 w1 = (ang1 >= 0.0f) ? readGlobalF32(0x10216524u) : readGlobalF32(0x10216528u);
    const f32 slope1 = ang1 * w1;

    const f32 yRaise = readGlobalF32(0x1021652cu);
    botw::GuestLocal<GuestVec3> pt2;
    pt2.ptr()->x = addUnfusedMul(static_cast<f32>(origin.ptr()->x), dirX, probeH);
    pt2.ptr()->y = addUnfusedMul(static_cast<f32>(origin.ptr()->y), dirY, probeH) + yRaise;
    pt2.ptr()->z = addUnfusedMul(static_cast<f32>(origin.ptr()->z), dirZ, probeH);

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, posPtr);
    botw::abi::call<void>(0x02e37f54u, rayPtr, pt2.ptr());
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        offsetHitPointWrapper(rayPtr, zeroVal, halfVal, threeVal, readGlobalF32(0x10216520u),
                              pt2.ptr());
    }

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, pt2.ptr());
    endPt.ptr()->x = pt2.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt2.ptr()->y) - probeH;
    endPt.ptr()->z = pt2.ptr()->z;
    botw::abi::call<void>(0x02e37f54u, rayPtr, endPt.ptr());
    f32 y2 = origin.ptr()->y;
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
        y2 = hitPos.ptr()->y;
    }

    const f32 step3 = readGlobalF32(0x10216530u);
    botw::GuestLocal<GuestVec3> pt3;
    pt3.ptr()->x = addUnfusedMul(static_cast<f32>(origin.ptr()->x), dirX, step3);
    pt3.ptr()->y = addUnfusedMul(static_cast<f32>(origin.ptr()->y), dirY, step3) + yRaise;
    pt3.ptr()->z = addUnfusedMul(static_cast<f32>(origin.ptr()->z), dirZ, step3);

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, posPtr);
    botw::abi::call<void>(0x02e37f54u, rayPtr, pt3.ptr());
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        offsetHitPointWrapper(rayPtr, zeroVal, halfVal, threeVal, readGlobalF32(0x10216520u),
                              pt3.ptr());
    }

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x02e37f04u, rayPtr, pt3.ptr());
    endPt.ptr()->x = pt3.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt3.ptr()->y) - probeH;
    endPt.ptr()->z = pt3.ptr()->z;
    botw::abi::call<void>(0x02e37f54u, rayPtr, endPt.ptr());
    f32 y3 = origin.ptr()->y;
    if (botw::abi::call<u32>(0x02e37efcu, rayPtr) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        botw::abi::call<void>(0x02e382a0u, rayPtr, hitPos.ptr());
        y3 = hitPos.ptr()->y;
    }

    pt2.ptr()->y = halfVal * (y2 + y3);
    const f32 d2x = static_cast<f32>(pt2.ptr()->x) - static_cast<f32>(origin.ptr()->x);
    const f32 d2y = static_cast<f32>(pt2.ptr()->y) - static_cast<f32>(origin.ptr()->y);
    const f32 d2z = static_cast<f32>(pt2.ptr()->z) - static_cast<f32>(origin.ptr()->z);
    const f32 xzSq2 = std::fma(d2x, d2x, d2z * d2z);
    const f32 xzLen2 =
        (xzSq2 > zeroVal) ? (invSqrt(xzSq2, halfVal, threeVal) * xzSq2) : (zeroVal * xzSq2);
    const f32 ang2 = botw::abi::call<f32>(0x04210e90u, d2y, xzLen2) * readGlobalF32(0x102164d0u);
    const f32 w2 = (ang2 >= 0.0f) ? readGlobalF32(0x10216534u) : readGlobalF32(0x102164e4u);
    const f32 slope2 = ang2 * w2;

    f32 result = zeroVal;
    if (zeroVal < slope1 && zeroVal < slope2) {
        result = -(((slope2 - slope1) >= 0.0f) ? slope2 : slope1);
    } else if (!(zeroVal < slope1) && !(slope2 > zeroVal)) {
        result = -(((slope2 - slope1) >= 0.0f) ? slope1 : slope2);
    } else {
        result = -std::fma(slope1, readGlobalF32(0x10216538u), slope2 * readGlobalF32(0x102164e4u));
    }

    botw::abi::call<void>(0x02e37ea8u, rayPtr, 2u);
    return result;
#else
    (void)posPtr;
    (void)prevPosPtr;
    return 0.0f;
#endif
}

f32 calcCameraTerrainPitch_02e5d40c(u8* posPtr, u8* dirPtr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_uiUnit02e5e5a8;

    const f32 zeroVal = readGlobalF32(0x10216180u);
    if (readF32(dirPtr, 0u) == zeroVal && readF32(dirPtr, 8u) == zeroVal)
        return zeroVal;

    botw::GuestLocal<std::array<u8, 152>> ray;
    u8* rayPtr = ray.ptr()->data();
    botw::GuestLocal<botw::be<u32>> maskVal;
    *maskVal.ptr() = 15u;
    botw::abi::call<void>(0x034cc1f8u, rayPtr, 0u, maskVal.ptr());
    *maskVal.ptr() = 8u;
    botw::abi::call<void>(0x034c9b4cu, rayPtr, maskVal.ptr());
    *maskVal.ptr() = 10u;
    botw::abi::call<void>(0x034c9b4cu, rayPtr, maskVal.ptr());
    *maskVal.ptr() = 2u;
    botw::abi::call<void>(0x034c9b4cu, rayPtr, maskVal.ptr());

    const f32 step1 = readGlobalF32(0x10216488u);
    const f32 probeH = readGlobalF32(0x10216518u);
    botw::GuestLocal<GuestVec3> origin;
    origin.ptr()->x = readF32(posPtr, 0u);
    origin.ptr()->y = readF32(posPtr, 4u) + step1;
    origin.ptr()->z = readF32(posPtr, 8u);

    botw::GuestLocal<GuestVec3> endPt;
    endPt.ptr()->x = origin.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(origin.ptr()->y) + probeH;
    endPt.ptr()->z = origin.ptr()->z;
    botw::abi::call<void>(0x034c9df4u, rayPtr, origin.ptr(), endPt.ptr());

    f32 topY = endPt.ptr()->y;
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        copyGlobalZeroVec(hitPos.ptr());
        botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
        topY = hitPos.ptr()->y;
    }
    botw::abi::call<void>(0x034c9a48u, rayPtr);

    endPt.ptr()->x = origin.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(origin.ptr()->y) - probeH;
    endPt.ptr()->z = origin.ptr()->z;
    botw::abi::call<void>(0x034c9df4u, rayPtr, origin.ptr(), endPt.ptr());

    f32 botY = endPt.ptr()->y;
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        copyGlobalZeroVec(hitPos.ptr());
        botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
        botY = hitPos.ptr()->y;
    }

    if ((topY - botY) < readGlobalF32(0x1021651cu)) {
        botw::abi::call<void>(0x034cc278u, rayPtr, 2u);
        return zeroVal;
    }

    const f32 threeVal = readGlobalF32(0x1021648cu);
    const f32 halfVal = readGlobalF32(0x10216470u);
    botw::GuestLocal<GuestVec3> negDir;
    f32 ndx = -readF32(dirPtr, 0u);
    f32 ndy = zeroVal;
    f32 ndz = -readF32(dirPtr, 8u);
    const f32 dirLenSq = std::fma(ndx, ndx, ndz * ndz);
    if (dirLenSq > zeroVal) {
        const f32 inv = invSqrt(dirLenSq, halfVal, threeVal);
        ndx *= inv;
        ndy *= inv;
        ndz *= inv;
    }
    negDir.ptr()->x = ndx;
    negDir.ptr()->y = ndy;
    negDir.ptr()->z = ndz;

    if (botw::abi::call<u32>(0x02e5d244u, origin.ptr(), negDir.ptr(), botY) != 0u) {
        botw::abi::call<void>(0x034cc278u, rayPtr, 2u);
        return zeroVal;
    }

    const f32 normalOff = readGlobalF32(0x10216520u);
    botw::GuestLocal<GuestVec3> pt1;
    pt1.ptr()->x = static_cast<f32>(origin.ptr()->x) + ndx * step1;
    pt1.ptr()->y = static_cast<f32>(origin.ptr()->y) + ndy * step1;
    pt1.ptr()->z = static_cast<f32>(origin.ptr()->z) + (ndz + ndz);

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, origin.ptr(), pt1.ptr());
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u)
        offsetHitPointDirect(rayPtr, zeroVal, halfVal, threeVal, normalOff, pt1.ptr());

    endPt.ptr()->x = pt1.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt1.ptr()->y) - probeH;
    endPt.ptr()->z = pt1.ptr()->z;
    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, pt1.ptr(), endPt.ptr());
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        copyGlobalZeroVec(hitPos.ptr());
        botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
        pt1.ptr()->y = hitPos.ptr()->y;
    } else {
        pt1.ptr()->y = endPt.ptr()->y;
    }

    const f32 d1x = static_cast<f32>(pt1.ptr()->x) - static_cast<f32>(origin.ptr()->x);
    const f32 d1z = static_cast<f32>(pt1.ptr()->z) - static_cast<f32>(origin.ptr()->z);
    const f32 xzSq1 = std::fma(d1x, d1x, d1z * d1z);
    const f32 xzLen1 =
        (xzSq1 > zeroVal) ? (invSqrt(xzSq1, halfVal, threeVal) * xzSq1) : (zeroVal * xzSq1);
    const f32 ang1 =
        botw::abi::call<f32>(0x04210e90u, static_cast<f32>(pt1.ptr()->y) - botY, xzLen1) *
        readGlobalF32(0x102164d0u);
    const f32 scale1 =
        (zeroVal > ang1) ? botw::abi::call<f32>(0x02e550c0u) : botw::abi::call<f32>(0x02e550b4u);
    const f32 slope1 = ang1 * scale1;

    const f32 yRaise = readGlobalF32(0x1021652cu);
    const f32 downSpan = readGlobalF32(0x1021653cu);
    botw::GuestLocal<GuestVec3> pt2;
    pt2.ptr()->x = static_cast<f32>(origin.ptr()->x) + ndx * probeH;
    pt2.ptr()->y = (static_cast<f32>(origin.ptr()->y) + ndy * probeH) + yRaise;
    pt2.ptr()->z = static_cast<f32>(origin.ptr()->z) + ndz * probeH;

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, origin.ptr(), pt2.ptr());
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u)
        offsetHitPointDirect(rayPtr, zeroVal, halfVal, threeVal, normalOff, pt2.ptr());

    endPt.ptr()->x = pt2.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt2.ptr()->y) - downSpan;
    endPt.ptr()->z = pt2.ptr()->z;
    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, pt2.ptr(), endPt.ptr());
    f32 y2 = endPt.ptr()->y;
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        copyGlobalZeroVec(hitPos.ptr());
        botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
        y2 = hitPos.ptr()->y;
    }

    const f32 step3 = readGlobalF32(0x10216530u);
    botw::GuestLocal<GuestVec3> pt3;
    pt3.ptr()->x = static_cast<f32>(origin.ptr()->x) + ndx * step3;
    pt3.ptr()->y = (static_cast<f32>(origin.ptr()->y) + ndy * step3) + yRaise;
    pt3.ptr()->z = static_cast<f32>(origin.ptr()->z) + ndz * step3;

    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, origin.ptr(), pt3.ptr());
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u)
        offsetHitPointDirect(rayPtr, zeroVal, halfVal, threeVal, normalOff, pt3.ptr());

    endPt.ptr()->x = pt3.ptr()->x;
    endPt.ptr()->y = static_cast<f32>(pt3.ptr()->y) - downSpan;
    endPt.ptr()->z = pt3.ptr()->z;
    botw::abi::call<void>(0x034c9a48u, rayPtr);
    botw::abi::call<void>(0x034c9df4u, rayPtr, pt3.ptr(), endPt.ptr());
    f32 y3 = endPt.ptr()->y;
    if (botw::abi::call<u32>(0x034cc2ccu, rayPtr, 0u) != 0u) {
        botw::GuestLocal<GuestVec3> hitPos;
        copyGlobalZeroVec(hitPos.ptr());
        botw::abi::call<void>(0x034c9f68u, rayPtr, hitPos.ptr());
        y3 = hitPos.ptr()->y;
    }

    const f32 midY = halfVal * (y2 + y3);
    const f32 d2x = static_cast<f32>(pt2.ptr()->x) - static_cast<f32>(origin.ptr()->x);
    const f32 d2z = static_cast<f32>(pt2.ptr()->z) - static_cast<f32>(origin.ptr()->z);
    const f32 xzSq2 = std::fma(d2x, d2x, d2z * d2z);
    const f32 xzLen2 =
        (xzSq2 > zeroVal) ? (invSqrt(xzSq2, halfVal, threeVal) * xzSq2) : (zeroVal * xzSq2);
    const f32 ang2 =
        botw::abi::call<f32>(0x04210e90u, midY - botY, xzLen2) * readGlobalF32(0x102164d0u);
    const f32 scale2 =
        (zeroVal > ang2) ? botw::abi::call<f32>(0x02e550d8u) : botw::abi::call<f32>(0x02e550ccu);
    const f32 slope2 = ang2 * scale2;
    const f32 blend = botw::abi::call<f32>(0x02e550e4u);
    f32 result = -std::fma(slope1, blend, slope2 * (readGlobalF32(0x10216184u) - blend));

    const f32 minLim = botw::abi::call<f32>(0x02e550f0u);
    const f32 maxLim = botw::abi::call<f32>(0x02e550fcu);
    if (result < minLim)
        result = minLim;
    else if (result > maxLim)
        result = maxLim;

    botw::abi::call<void>(0x034cc278u, rayPtr, 2u);
    return result;
#else
    (void)posPtr;
    (void)dirPtr;
    return 0.0f;
#endif
}

BOTW_EXPORT(0x02e56ac8, &lookupOrNotifyActor_02e56ac8);
BOTW_EXPORT(0x02e5c390, &calcTerrainSlope_02e5c390);
BOTW_EXPORT(0x02e5d40c, &calcCameraTerrainPitch_02e5d40c);

} // namespace uking
