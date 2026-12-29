#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_038dbfa0 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnAllocMemory = 0x0308e5a0u;
constexpr u32 kFnCreateShapeMesh = 0x034b25bcu;
constexpr u32 kFnSetMeshVertex = 0x034b2654u;
constexpr u32 kFnCalcTetraVolumeCentroid = 0x038d6170u;
constexpr u32 kFnIntersectSegmentPlaneY = 0x038d6fb4u;
constexpr u32 kFnVec3ArrayCtor = 0x038d979cu;
constexpr u32 kFnConstructBuoyancyShape = 0x038dadd0u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnVec3Dist = 0x03c6fcc8u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnVec3DistAlt = 0x03c6fd44u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnApproxSin = 0x04210514u;
constexpr u32 kFnApproxCos = 0x04210d48u;

constexpr u32 kConstOneF32Addr = 0x1033322cu;
constexpr u32 kConstPlaneMinDiffF32Addr = 0x10333238u;
constexpr u32 kConstPlaneMaxDiffF32Addr = 0x1033323cu;
constexpr u32 kConstHalfF32Addr = 0x10333240u;
constexpr u32 kConstInvSixF32Addr = 0x10333244u;
constexpr u32 kConstNegOneF32Addr = 0x10333248u;
constexpr u32 kConstOctantAngleF32Addr = 0x1033367cu;
constexpr u32 kConstU32ToF64BiasAddr = 0x10333680u;
constexpr u32 kConstAxisZeroF32Addr = 0x10333688u;
constexpr u32 kConstAxisOneF32Addr = 0x1033368cu;

constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kUpVec3Addr = 0x10549de8u;
constexpr u32 kGlobalMgrAddr = 0x10549fecu;

constexpr u32 kBoxVertexCount = 8u;
constexpr u32 kVec3Stride = 12u;

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline f64 readF64(const u8* ptr) {
    botw::be<f64> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f64>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline f32 readGuestF32(u32 addr) { return readF32(guestPtr(addr)); }

inline f64 readGuestF64(u32 addr) { return readF64(guestPtr(addr)); }

inline Vec3 readVec3(const u8* ptr) {
    return Vec3{
        readF32(addOffset(ptr, 0x00u)),
        readF32(addOffset(ptr, 0x04u)),
        readF32(addOffset(ptr, 0x08u)),
    };
}

inline void writeVec3(u8* ptr, const Vec3& v) {
    writeF32(addOffset(ptr, 0x00u), v.x);
    writeF32(addOffset(ptr, 0x04u), v.y);
    writeF32(addOffset(ptr, 0x08u), v.z);
}

inline Vec3 addVec3(const Vec3& a, const Vec3& b) { return Vec3{a.x + b.x, a.y + b.y, a.z + b.z}; }

inline Vec3 subVec3(const Vec3& a, const Vec3& b) { return Vec3{a.x - b.x, a.y - b.y, a.z - b.z}; }

inline Vec3 mulVec3Scalar(const Vec3& a, f32 s) { return Vec3{a.x * s, a.y * s, a.z * s}; }

inline Vec3 lerpVec3Fma(const Vec3& start, const Vec3& end, f32 t) {
    return Vec3{
        std::fmaf(end.x - start.x, t, start.x),
        std::fmaf(end.y - start.y, t, start.y),
        std::fmaf(end.z - start.z, t, start.z),
    };
}

inline const u8* boxVertexPtr(const u8* vertices, u32 idx) {
    return idx < kBoxVertexCount ? addOffset(vertices, idx * kVec3Stride) : vertices;
}

inline u32 alignedBase4(u32 idx) { return static_cast<u32>(static_cast<s32>(idx) >> 2) * 4u; }

inline f32 u32ToF32ViaBias(u32 value, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(value ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 addr, Args&&... args) {
    return botw::abi::call<f32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 addr, Args&&... args) {
    return botw::abi::call<f64>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(u8* obj, u32 vtableOffset, u32 slotOffset, Args&&... args) {
    const u8* const vtable = readPtr(addOffset(obj, vtableOffset));
    const u32 fnAddr = readU32(addOffset(vtable, slotOffset));
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
}
#endif

} // namespace detail_038dbfa0

void computeSubmergedBox2(u8* outVolume, u8* outCentroid, const u8* vertices, const u8* indices,
                          f32 waterY) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038dbfa0;

    const u32 idx0 = readU32(addOffset(indices, 0x00u));
    const u32 idx1 = readU32(addOffset(indices, 0x04u));
    const u8* const v0Ptr = boxVertexPtr(vertices, idx0);
    const u8* const v1Ptr = boxVertexPtr(vertices, idx1);

    const u32 base = alignedBase4(idx0);
    const u32 neighbor1 = base + ((idx0 + 1u) & 3u);
    const u32 neighbor3 = base + ((idx0 + 3u) & 3u);
    const u32 opposite = (idx0 + 4u) & 7u;

    std::array<u32, 3> localIdx{idx0, neighbor1, 0u};
    u32 count = (neighbor1 == idx1) ? 1u : 2u;
    localIdx[count] = neighbor3;
    if (localIdx[count] == idx1 || count + 1u < 3u) {
        localIdx[2] = opposite;
    }

    const Vec3 v0 = readVec3(v0Ptr);
    const Vec3 v1 = readVec3(v1Ptr);
    const Vec3 vA = readVec3(boxVertexPtr(vertices, localIdx[1]));
    const Vec3 vB = readVec3(boxVertexPtr(vertices, localIdx[2]));

    const Vec3 dir0 = subVec3(vA, v0);
    const Vec3 dir1 = subVec3(vB, v0);

    const f32 cOne = readGuestF32(kConstOneF32Addr);
    const f32 invDir0Y = cOne / dir0.y;
    const f32 invDir1Y = cOne / dir1.y;

    const Vec3 p0 = addVec3(v0, mulVec3Scalar(mulVec3Scalar(dir0, waterY - v0.y), invDir0Y));
    const Vec3 p1 = addVec3(v0, mulVec3Scalar(mulVec3Scalar(dir1, waterY - v0.y), invDir1Y));
    const Vec3 p2 = addVec3(v1, mulVec3Scalar(mulVec3Scalar(dir0, waterY - v1.y), invDir0Y));
    const Vec3 p3 = addVec3(v1, mulVec3Scalar(mulVec3Scalar(dir1, waterY - v1.y), invDir1Y));

    const f32 diffY = v0.y - v1.y;
    const f32 minDiff = readGuestF32(kConstPlaneMinDiffF32Addr);
    const f32 maxDiff = readGuestF32(kConstPlaneMaxDiffF32Addr);

    if (!(minDiff > diffY) && !(diffY > maxDiff)) {
        botw::GuestLocal<std::array<u8, 12>> edge0Buf;
        botw::GuestLocal<std::array<u8, 12>> edge1Buf;
        botw::GuestLocal<std::array<u8, 12>> crossBuf;

        writeVec3(edge0Buf.ptr()->data(), subVec3(p0, v0));
        writeVec3(edge1Buf.ptr()->data(), subVec3(p1, v0));
        callVoid(kFnVec3Cross, edge0Buf.ptr()->data(), edge1Buf.ptr()->data(),
                 crossBuf.ptr()->data());

        const f32 area2 = callF32(kFnVec3Length, crossBuf.ptr()->data());
        const f32 halfArea = area2 * readGuestF32(kConstHalfF32Addr);
        const f32 edgeLen = callF32(kFnVec3DistAlt, v0Ptr, v1Ptr);
        writeF32(outVolume, halfArea * edgeLen);

        const Vec3 sum = addVec3(addVec3(addVec3(addVec3(addVec3(v0, p0), p1), v1), p2), p3);
        const f32 invSix = readGuestF32(kConstInvSixF32Addr);
        writeVec3(outCentroid, mulVec3Scalar(sum, invSix));
        return;
    }

    const f32 t = (v0.y - waterY) / (v0.y - v1.y);
    const Vec3 mid = lerpVec3Fma(v0, v1, t);

    botw::GuestLocal<std::array<u8, 12>> midBuf;
    botw::GuestLocal<std::array<u8, 12>> p0Buf;
    botw::GuestLocal<std::array<u8, 12>> p1Buf;
    botw::GuestLocal<std::array<u8, 12>> p2Buf;
    botw::GuestLocal<std::array<u8, 12>> p3Buf;
    botw::GuestLocal<std::array<u8, 12>> c0Buf;
    botw::GuestLocal<std::array<u8, 12>> c1Buf;
    botw::GuestLocal<std::array<u8, 8>> volsBuf;

    writeVec3(midBuf.ptr()->data(), mid);
    writeVec3(p0Buf.ptr()->data(), p0);
    writeVec3(p1Buf.ptr()->data(), p1);
    writeVec3(p2Buf.ptr()->data(), p2);
    writeVec3(p3Buf.ptr()->data(), p3);

    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x00u),
             c0Buf.ptr()->data(), midBuf.ptr()->data(), v0Ptr, p0Buf.ptr()->data(),
             p1Buf.ptr()->data());
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x04u),
             c1Buf.ptr()->data(), midBuf.ptr()->data(), v1Ptr, p2Buf.ptr()->data(),
             p3Buf.ptr()->data());

    const f32 vol0 = readF32(addOffset(volsBuf.ptr()->data(), 0x00u));
    const f32 vol1 = readF32(addOffset(volsBuf.ptr()->data(), 0x04u));
    const f32 volDiff = vol0 - vol1;
    writeF32(outVolume, std::fabs(volDiff));

    const Vec3 c0 = readVec3(c0Buf.ptr()->data());
    const Vec3 c1 = readVec3(c1Buf.ptr()->data());
    const Vec3 weightedDiff = subVec3(mulVec3Scalar(c0, vol0), mulVec3Scalar(c1, vol1));
    const f32 invDiff = cOne / volDiff;
    writeVec3(outCentroid, mulVec3Scalar(weightedDiff, invDiff));
#else
    (void)outVolume;
    (void)outCentroid;
    (void)vertices;
    (void)indices;
    (void)waterY;
#endif
}

void computeSubmergedBox3(u8* outVolume, u8* outCentroid, const u8* vertices, const u8* indices,
                          s32 isAboveWater, f32 waterY) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038dbfa0;

    std::array<u32, 3> idx{
        readU32(addOffset(indices, 0x00u)),
        readU32(addOffset(indices, 0x04u)),
        readU32(addOffset(indices, 0x08u)),
    };

    f32 bestY = readF32(addOffset(boxVertexPtr(vertices, idx[0]), 0x04u));
    for (u32 i = 1u; i < 3u; ++i) {
        const f32 curY = readF32(addOffset(boxVertexPtr(vertices, idx[i]), 0x04u));
        const bool shouldSwap = (isAboveWater == 0) ? (bestY > curY) : (bestY < curY);
        if (shouldSwap) {
            bestY = curY;
            std::swap(idx[0], idx[i]);
        }
    }

    const u32 i0 = idx[0];
    const u32 base = alignedBase4(i0);
    const u32 neighbor1 = base + ((i0 + 1u) & 3u);
    const u32 neighbor3 = base + ((i0 + 3u) & 3u);
    const u32 opposite = (i0 + 4u) & 7u;

    u32 farIdx = neighbor1;
    if (neighbor1 == idx[1] || neighbor1 == idx[2]) {
        farIdx = (neighbor3 == idx[1] || neighbor3 == idx[2]) ? opposite : neighbor3;
    }

    botw::GuestLocal<std::array<u8, 60>> verts5Buf;
    botw::GuestLocal<std::array<u8, 36>> centroidsBuf;
    botw::GuestLocal<std::array<u8, 36>> intersBuf;
    botw::GuestLocal<std::array<u8, 12>> volsBuf;
    botw::GuestLocal<std::array<u8, 12>> tempInterBuf;

    callVoid(kFnConstructArray, verts5Buf.ptr()->data(), 5u, kVec3Stride, kFnVec3ArrayCtor);
    callVoid(kFnConstructArray, centroidsBuf.ptr()->data(), 3u, kVec3Stride, kFnVec3ArrayCtor);
    callVoid(kFnConstructArray, intersBuf.ptr()->data(), 3u, kVec3Stride, kFnVec3ArrayCtor);

    const Vec3 edge =
        subVec3(readVec3(boxVertexPtr(vertices, i0)), readVec3(boxVertexPtr(vertices, farIdx)));
    const f32 negOne = readGuestF32(kConstNegOneF32Addr);
    const f32 posOne = readGuestF32(kConstOneF32Addr);
    const f32 factor = (isAboveWater == 0) ? posOne : negOne;

    for (u32 k = 0u; k < 3u; ++k) {
        const Vec3 vk = readVec3(boxVertexPtr(vertices, idx[k]));
        const Vec3 endPt = addVec3(vk, edge);
        const f32 t = (factor * (vk.y - waterY)) / std::fabs(edge.y);
        writeVec3(addOffset(verts5Buf.ptr()->data(), k * kVec3Stride), lerpVec3Fma(vk, endPt, t));
    }

    const u8* const v0Ptr = boxVertexPtr(vertices, idx[0]);
    const Vec3 v0 = readVec3(v0Ptr);

    for (u32 m = 0u; m < 2u; ++m) {
        const u32 otherIdx = (m == 0u) ? idx[2] : idx[1];
        const Vec3 dir = subVec3(v0, readVec3(boxVertexPtr(vertices, otherIdx)));
        const u8* const vmPtr = boxVertexPtr(vertices, idx[m + 1u]);
        const Vec3 vm = readVec3(vmPtr);
        const Vec3 endPt = addVec3(vm, dir);
        const f32 t = (factor * (vm.y - waterY)) / std::fabs(dir.y);

        u8* const wingVertPtr = addOffset(verts5Buf.ptr()->data(), (m + 3u) * kVec3Stride);
        writeVec3(wingVertPtr, lerpVec3Fma(vm, endPt, t));

        u8* const interPtr = addOffset(intersBuf.ptr()->data(), (m + 1u) * kVec3Stride);
        callVoid(kFnIntersectSegmentPlaneY, tempInterBuf.ptr()->data(), v0Ptr, vmPtr, waterY);
        writeVec3(interPtr, readVec3(tempInterBuf.ptr()->data()));

        callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), (m + 1u) * 4u),
                 addOffset(centroidsBuf.ptr()->data(), (m + 1u) * kVec3Stride), interPtr, vmPtr,
                 addOffset(verts5Buf.ptr()->data(), (m + 1u) * kVec3Stride), wingVertPtr);
    }

    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x00u),
             addOffset(centroidsBuf.ptr()->data(), 0x00u),
             addOffset(verts5Buf.ptr()->data(), 0x00u), v0Ptr,
             addOffset(intersBuf.ptr()->data(), 0x0cu), addOffset(intersBuf.ptr()->data(), 0x18u));

    const f32 vol0 = readF32(addOffset(volsBuf.ptr()->data(), 0x00u));
    const f32 vol1 = readF32(addOffset(volsBuf.ptr()->data(), 0x04u));
    const f32 vol2 = readF32(addOffset(volsBuf.ptr()->data(), 0x08u));
    const f32 netVol = vol0 - (vol1 + vol2);
    writeF32(outVolume, netVol);

    const Vec3 c0 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x00u));
    const Vec3 c1 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x0cu));
    const Vec3 c2 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x18u));
    const Vec3 weighted =
        subVec3(subVec3(mulVec3Scalar(c0, vol0), mulVec3Scalar(c1, vol1)), mulVec3Scalar(c2, vol2));
    const f32 invNet = posOne / netVol;
    writeVec3(outCentroid, mulVec3Scalar(weighted, invNet));
#else
    (void)outVolume;
    (void)outCentroid;
    (void)vertices;
    (void)indices;
    (void)isAboveWater;
    (void)waterY;
#endif
}

void computeSubmergedBoxCorner4(u8* outVolume, u8* outCentroid, const u8* vertices,
                                const u8* indices, f32 waterY) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038dbfa0;

    std::array<u32, 4> idx{
        readU32(addOffset(indices, 0x00u)),
        readU32(addOffset(indices, 0x04u)),
        readU32(addOffset(indices, 0x08u)),
        readU32(addOffset(indices, 0x0cu)),
    };

    botw::GuestLocal<std::array<u8, 72>> wingPtsBuf;
    botw::GuestLocal<std::array<u8, 48>> centroidsBuf;
    botw::GuestLocal<std::array<u8, 36>> intersBuf;
    botw::GuestLocal<std::array<u8, 16>> volsBuf;
    botw::GuestLocal<std::array<u8, 12>> tempInterBuf;

    callVoid(kFnConstructArray, wingPtsBuf.ptr()->data(), 6u, kVec3Stride, kFnVec3ArrayCtor);
    callVoid(kFnConstructArray, centroidsBuf.ptr()->data(), 4u, kVec3Stride, kFnVec3ArrayCtor);
    callVoid(kFnConstructArray, intersBuf.ptr()->data(), 3u, kVec3Stride, kFnVec3ArrayCtor);

    const u8* const v3Ptr = boxVertexPtr(vertices, idx[3]);
    const Vec3 v3 = readVec3(v3Ptr);

    for (u32 k = 0u; k < 3u; ++k) {
        const u32 nextSlot = (k + 1u) % 3u;
        const u32 prevSlot = (k + 2u) % 3u;
        const u8* const vkPtr = boxVertexPtr(vertices, idx[k]);
        const Vec3 vk = readVec3(vkPtr);

        const Vec3 dirNext = subVec3(readVec3(boxVertexPtr(vertices, idx[nextSlot])), v3);
        const Vec3 endNext = addVec3(vk, dirNext);
        const f32 tNext = (waterY - vk.y) / std::fabs(dirNext.y);
        u8* const wing0Ptr = addOffset(wingPtsBuf.ptr()->data(), (2u * k) * kVec3Stride);
        writeVec3(wing0Ptr, lerpVec3Fma(vk, endNext, tNext));

        const Vec3 dirPrev = subVec3(readVec3(boxVertexPtr(vertices, idx[prevSlot])), v3);
        const Vec3 endPrev = addVec3(vk, dirPrev);
        const f32 tPrev = (waterY - vk.y) / std::fabs(dirPrev.y);
        u8* const wing1Ptr = addOffset(wingPtsBuf.ptr()->data(), (2u * k + 1u) * kVec3Stride);
        writeVec3(wing1Ptr, lerpVec3Fma(vk, endPrev, tPrev));

        u8* const interPtr = addOffset(intersBuf.ptr()->data(), k * kVec3Stride);
        callVoid(kFnIntersectSegmentPlaneY, tempInterBuf.ptr()->data(), v3Ptr, vkPtr, waterY);
        writeVec3(interPtr, readVec3(tempInterBuf.ptr()->data()));

        callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), k * 4u),
                 addOffset(centroidsBuf.ptr()->data(), k * kVec3Stride), vkPtr, interPtr, wing0Ptr,
                 wing1Ptr);
    }

    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x0cu),
             addOffset(centroidsBuf.ptr()->data(), 0x24u), v3Ptr,
             addOffset(intersBuf.ptr()->data(), 0x00u), addOffset(intersBuf.ptr()->data(), 0x0cu),
             addOffset(intersBuf.ptr()->data(), 0x18u));

    const f32 vol0 = readF32(addOffset(volsBuf.ptr()->data(), 0x00u));
    const f32 vol1 = readF32(addOffset(volsBuf.ptr()->data(), 0x04u));
    const f32 vol2 = readF32(addOffset(volsBuf.ptr()->data(), 0x08u));
    const f32 vol3 = readF32(addOffset(volsBuf.ptr()->data(), 0x0cu));
    const f32 netVol = vol3 - ((vol0 + vol1) + vol2);
    writeF32(outVolume, netVol);

    const Vec3 c0 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x00u));
    const Vec3 c1 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x0cu));
    const Vec3 c2 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x18u));
    const Vec3 c3 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x24u));
    const Vec3 weighted = subVec3(
        subVec3(subVec3(mulVec3Scalar(c3, vol3), mulVec3Scalar(c0, vol0)), mulVec3Scalar(c1, vol1)),
        mulVec3Scalar(c2, vol2));
    const f32 invNet = readGuestF32(kConstOneF32Addr) / netVol;
    writeVec3(outCentroid, mulVec3Scalar(weighted, invNet));
#else
    (void)outVolume;
    (void)outCentroid;
    (void)vertices;
    (void)indices;
    (void)waterY;
#endif
}

void computeSubmergedBox4(u8* outVolume, u8* outCentroid, const u8* vertices, const u8* indices,
                          f32 waterY) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038dbfa0;

    botw::GuestLocal<std::array<u8, 16>> idxBuf;
    std::array<u32, 4> idx{
        readU32(addOffset(indices, 0x00u)),
        readU32(addOffset(indices, 0x04u)),
        readU32(addOffset(indices, 0x08u)),
        readU32(addOffset(indices, 0x0cu)),
    };

    f32 minY = readF32(addOffset(boxVertexPtr(vertices, idx[3]), 0x04u));
    for (u32 i = 0u; i < 3u; ++i) {
        const f32 curY = readF32(addOffset(boxVertexPtr(vertices, idx[i]), 0x04u));
        if (minY > curY) {
            minY = curY;
            std::swap(idx[3], idx[i]);
        }
    }

    const u32 i3 = idx[3];
    const u32 base = alignedBase4(i3);
    const std::array<u32, 3> candidates{
        base + ((i3 + 1u) & 3u),
        base + ((i3 + 3u) & 3u),
        (i3 + 4u) & 7u,
    };

    bool foundMissing = false;
    u32 missingIdx = 0u;
    for (u32 candidate : candidates) {
        const bool present = (candidate == idx[0] || candidate == idx[1] || candidate == idx[2]);
        if (!present) {
            foundMissing = true;
            missingIdx = candidate;
            break;
        }
    }

    if (!foundMissing) {
        for (u32 i = 0u; i < 4u; ++i) {
            writeU32(addOffset(idxBuf.ptr()->data(), i * 4u), idx[i]);
        }
        computeSubmergedBoxCorner4(outVolume, outCentroid, vertices, idxBuf.ptr()->data(), waterY);
        return;
    }

    const u8* const v3Ptr = boxVertexPtr(vertices, idx[3]);
    f32 maxDist = callF32(kFnVec3Dist, v3Ptr, boxVertexPtr(vertices, idx[0]));
    for (u32 i = 1u; i < 3u; ++i) {
        const f32 dist = callF32(kFnVec3Dist, v3Ptr, boxVertexPtr(vertices, idx[i]));
        if (maxDist < dist) {
            std::swap(idx[0], idx[i]);
            maxDist = dist;
        }
    }

    botw::GuestLocal<std::array<u8, 48>> basePtsBuf;
    botw::GuestLocal<std::array<u8, 72>> centroidsBuf;
    botw::GuestLocal<std::array<u8, 24>> volsBuf;

    callVoid(kFnConstructArray, basePtsBuf.ptr()->data(), 4u, kVec3Stride, kFnVec3ArrayCtor);
    const Vec3 edge =
        subVec3(readVec3(boxVertexPtr(vertices, missingIdx)), readVec3(boxVertexPtr(vertices, i3)));
    const f32 absEdgeY = std::fabs(edge.y);

    for (u32 k = 0u; k < 4u; ++k) {
        const Vec3 vk = readVec3(boxVertexPtr(vertices, idx[k]));
        const Vec3 endPt = addVec3(vk, edge);
        const f32 t = (waterY - vk.y) / absEdgeY;
        writeVec3(addOffset(basePtsBuf.ptr()->data(), k * kVec3Stride), lerpVec3Fma(vk, endPt, t));
    }

    callVoid(kFnConstructArray, centroidsBuf.ptr()->data(), 6u, kVec3Stride, kFnVec3ArrayCtor);

    u8* const b0 = addOffset(basePtsBuf.ptr()->data(), 0x00u);
    u8* const b1 = addOffset(basePtsBuf.ptr()->data(), 0x0cu);
    u8* const b2 = addOffset(basePtsBuf.ptr()->data(), 0x18u);
    u8* const b3 = addOffset(basePtsBuf.ptr()->data(), 0x24u);
    const u8* const v0 = boxVertexPtr(vertices, idx[0]);
    const u8* const v1 = boxVertexPtr(vertices, idx[1]);
    const u8* const v2 = boxVertexPtr(vertices, idx[2]);
    const u8* const v3 = boxVertexPtr(vertices, idx[3]);

    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x00u),
             addOffset(centroidsBuf.ptr()->data(), 0x00u), b0, b1, b3, v0);
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x04u),
             addOffset(centroidsBuf.ptr()->data(), 0x0cu), b1, b3, v0, v1);
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x08u),
             addOffset(centroidsBuf.ptr()->data(), 0x18u), b3, v0, v1, v3);
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x0cu),
             addOffset(centroidsBuf.ptr()->data(), 0x24u), b0, b2, b3, v0);
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x10u),
             addOffset(centroidsBuf.ptr()->data(), 0x30u), b2, b3, v0, v2);
    callVoid(kFnCalcTetraVolumeCentroid, addOffset(volsBuf.ptr()->data(), 0x14u),
             addOffset(centroidsBuf.ptr()->data(), 0x3cu), b3, v0, v2, v3);

    const f32 vol0 = readF32(addOffset(volsBuf.ptr()->data(), 0x00u));
    const f32 vol1 = readF32(addOffset(volsBuf.ptr()->data(), 0x04u));
    const f32 vol2 = readF32(addOffset(volsBuf.ptr()->data(), 0x08u));
    const f32 vol3 = readF32(addOffset(volsBuf.ptr()->data(), 0x0cu));
    const f32 vol4 = readF32(addOffset(volsBuf.ptr()->data(), 0x10u));
    const f32 vol5 = readF32(addOffset(volsBuf.ptr()->data(), 0x14u));
    const f32 totalVol = ((((vol0 + vol1) + vol2) + vol3) + vol4) + vol5;
    writeF32(outVolume, totalVol);

    const Vec3 c0 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x00u));
    const Vec3 c1 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x0cu));
    const Vec3 c2 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x18u));
    const Vec3 c3 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x24u));
    const Vec3 c4 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x30u));
    const Vec3 c5 = readVec3(addOffset(centroidsBuf.ptr()->data(), 0x3cu));

    Vec3 weighted = addVec3(mulVec3Scalar(c0, vol0), mulVec3Scalar(c1, vol1));
    weighted = addVec3(weighted, mulVec3Scalar(c2, vol2));
    weighted = addVec3(weighted, mulVec3Scalar(c3, vol3));
    weighted = addVec3(weighted, mulVec3Scalar(c4, vol4));
    weighted = addVec3(weighted, mulVec3Scalar(c5, vol5));

    const f32 invTotal = readGuestF32(kConstOneF32Addr) / totalVol;
    writeVec3(outCentroid, mulVec3Scalar(weighted, invTotal));
#else
    (void)outVolume;
    (void)outCentroid;
    (void)vertices;
    (void)indices;
    (void)waterY;
#endif
}

u8* createBuoyancyCylinderShape(const u8* params, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038dbfa0;

    botw::GuestLocal<std::array<u8, 24>> descBuf;
    botw::GuestLocal<std::array<u8, 12>> vertexBuf;
    botw::GuestLocal<std::array<u8, 16>> queryAxisBuf;
    botw::GuestLocal<std::array<u8, 16>> supportVecBuf;

    u8* const desc = descBuf.ptr()->data();
    writeU16(addOffset(desc, 0x00u), 0x20u);
    writeU32(addOffset(desc, 0x04u), 0u);
    vcallAt<void>(guestPtr(kGlobalMgrAddr), 0x04u, 0x1cu);

    writeU16(addOffset(desc, 0x00u), 0x12u);
    writeU32(addOffset(desc, 0x04u), readU32(addOffset(params, 0x1cu)));
    writeU32(addOffset(desc, 0x08u), readU32(addOffset(params, 0x20u)));
    writeU32(addOffset(desc, 0x0cu), readU32(addOffset(params, 0x24u)));
    writeU32(addOffset(desc, 0x10u), readU32(addOffset(params, 0x28u)));
    writeU8(addOffset(desc, 0x14u), readU8(addOffset(params, 0x2cu)));

    u8* const mesh = callPtr(kFnCreateShapeMesh, desc, heap);
    const u8* const originPtr = addOffset(params, 0x10u);
    const Vec3 zeroVec = readVec3(guestPtr(kZeroVec3Addr));
    const Vec3 upVec = readVec3(guestPtr(kUpVec3Addr));
    const f32 angleStep = readGuestF32(kConstOctantAngleF32Addr);
    const f64 bias = readGuestF64(kConstU32ToF64BiasAddr);

    writeVec3(vertexBuf.ptr()->data(), addVec3(zeroVec, readVec3(originPtr)));
    callVoid(kFnSetMeshVertex, mesh, 0u, vertexBuf.ptr()->data());

    u32 vertexIdx = 1u;
    for (u32 i = 0u; i < 8u; ++i) {
        const f32 angle = angleStep * u32ToF32ViaBias(i, bias);
        const f32 radius0 = readF32(addOffset(params, 0x00u));
        const f32 x = static_cast<f32>(static_cast<f64>(radius0) *
                                       callF64(kFnApproxSin, static_cast<f64>(angle)));
        const f32 radius1 = readF32(addOffset(params, 0x00u));
        const f32 z = static_cast<f32>(static_cast<f64>(radius1) *
                                       callF64(kFnApproxCos, static_cast<f64>(angle)));
        const f32 lowY = readF32(addOffset(params, 0x04u));
        const Vec3 origin = readVec3(originPtr);
        writeVec3(vertexBuf.ptr()->data(), addVec3(Vec3{x, lowY, z}, origin));
        callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
        ++vertexIdx;

        const f32 highY = readF32(addOffset(params, 0x08u));
        writeVec3(vertexBuf.ptr()->data(), addVec3(Vec3{x, highY, z}, origin));
        callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
        ++vertexIdx;
    }

    const f32 topHeight = readF32(addOffset(params, 0x0cu));
    writeVec3(vertexBuf.ptr()->data(),
              addVec3(mulVec3Scalar(upVec, topHeight), readVec3(originPtr)));
    callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
    vcallAt<void>(mesh, 0x00u, 0x44u);

    const f32 axisZero = readGuestF32(kConstAxisZeroF32Addr);
    const f32 axisOne = readGuestF32(kConstAxisOneF32Addr);
    writeF32(addOffset(queryAxisBuf.ptr()->data(), 0x00u), axisZero);
    writeF32(addOffset(queryAxisBuf.ptr()->data(), 0x04u), axisOne);
    writeF32(addOffset(queryAxisBuf.ptr()->data(), 0x08u), axisZero);
    writeF32(addOffset(queryAxisBuf.ptr()->data(), 0x0cu), axisZero);

    u8* const innerShape = readPtr(addOffset(mesh, 0x40u));
    vcallAt<void>(innerShape, 0x00u, 0x54u, queryAxisBuf.ptr()->data(),
                  supportVecBuf.ptr()->data());

    const f32 supportY = readF32(addOffset(supportVecBuf.ptr()->data(), 0x04u));
    const f32 margin = readF32(addOffset(readPtr(addOffset(mesh, 0x40u)), 0x10u));
    const f32 offsetY = supportY - margin;
    const Vec3 shift = mulVec3Scalar(upVec, offsetY);

    writeVec3(vertexBuf.ptr()->data(), subVec3(addVec3(zeroVec, readVec3(originPtr)), shift));
    callVoid(kFnSetMeshVertex, mesh, 0u, vertexBuf.ptr()->data());

    vertexIdx = 1u;
    for (u32 i = 0u; i < 8u; ++i) {
        const f32 angle = angleStep * u32ToF32ViaBias(i, bias);
        const f32 radius0 = readF32(addOffset(params, 0x00u));
        const f32 x = static_cast<f32>(static_cast<f64>(radius0) *
                                       callF64(kFnApproxSin, static_cast<f64>(angle)));
        const f32 radius1 = readF32(addOffset(params, 0x00u));
        const f32 z = static_cast<f32>(static_cast<f64>(radius1) *
                                       callF64(kFnApproxCos, static_cast<f64>(angle)));
        const f32 lowY = readF32(addOffset(params, 0x04u));
        const Vec3 origin = readVec3(originPtr);
        writeVec3(vertexBuf.ptr()->data(), subVec3(addVec3(Vec3{x, lowY, z}, origin), shift));
        callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
        ++vertexIdx;

        const f32 highY = readF32(addOffset(params, 0x08u));
        writeVec3(vertexBuf.ptr()->data(), addVec3(Vec3{x, highY, z}, origin));
        callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
        ++vertexIdx;
    }

    const f32 topHeightPass2 = readF32(addOffset(params, 0x0cu));
    writeVec3(vertexBuf.ptr()->data(),
              addVec3(mulVec3Scalar(upVec, topHeightPass2), readVec3(originPtr)));
    callVoid(kFnSetMeshVertex, mesh, vertexIdx, vertexBuf.ptr()->data());
    vcallAt<void>(mesh, 0x00u, 0x44u);

    u8* shape = callPtr(kFnAllocMemory, 0x28u, heap, 4u);
    if (shape != nullptr) {
        shape = callPtr(kFnConstructBuoyancyShape, shape, params, mesh);
    }
    return shape;
#else
    (void)params;
    (void)heap;
    return nullptr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x038d6670, &ksys::computeSubmergedBox2);
BOTW_EXPORT(0x038d7020, &ksys::computeSubmergedBox3);
BOTW_EXPORT(0x038d7a34, &ksys::computeSubmergedBoxCorner4);
BOTW_EXPORT(0x038d828c, &ksys::computeSubmergedBox4);
BOTW_EXPORT(0x038dae70, &ksys::createBuoyancyCylinderShape);
