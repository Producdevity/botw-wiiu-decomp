#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_038afd54 {

constexpr u32 kDecalMgrPtrAddr = 0x1046f428u;
constexpr u32 kBoxSizeScaleAddr = 0x1058d3acu;

constexpr u32 kAabbMinInitAddr = 0x10330cc8u;
constexpr u32 kAabbMaxInitAddr = 0x10330cccu;
constexpr u32 kHalfF32Addr = 0x10330ce8u;

constexpr u32 kFnGetDecalPresetBox = 0x038abc50u;
constexpr u32 kFnMtx34MulVec3 = 0x03c6fdb4u;
constexpr u32 kFnMtx34NormalizeRot = 0x03c6fe5cu;

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

using Mtx34Raw = std::array<botw::be<f32>, 12>;

inline u8* guestByte(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u16 readU16(u8* base, s32 offset) {
    return static_cast<u16>(*botw::guest_to_host<const botw::be<u16>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline u32 readU32(u8* base, s32 offset) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + static_cast<u32>(offset)) =
        value;
}

inline f32 readF32(u8* base, s32 offset) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    *botw::guest_to_host<botw::be<f32>>(botw::host_to_guest(base) + static_cast<u32>(offset)) =
        value;
}

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void expandBox(f32& minX, f32& minY, f32& minZ, f32& maxX, f32& maxY, f32& maxZ, f32 px,
                      f32 py, f32 pz) {
    if (minX > px)
        minX = px;
    if (minY > py)
        minY = py;
    if (minZ > pz)
        minZ = pz;
    if (maxX < px)
        maxX = px;
    if (maxY < py)
        maxY = py;
    if (maxZ < pz)
        maxZ = pz;
}

} // namespace detail_038afd54

#endif // BOTW_GUEST_LAYOUT

void calcDecalObb_038ad9cc(u8* model, u32 shapeIdx, u32 presetIdx, u32 usePresetBox, u8* outCenter,
                           u8* outSize, u8* outMtx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_038afd54;

    botw::GuestLocal<Mtx34Raw> baseMtx;
    const u32 getMtxFn = readGlobalU32(readU32(model, 0x74) + 0x74u);
    botw::abi::call<void>(getMtxFn, model, baseMtx.ptr(), shapeIdx);

    const f32 cMaxInit = readGlobalF32(kAabbMaxInitAddr);
    const f32 cMinInit = readGlobalF32(kAabbMinInitAddr);

    f32 minAX = cMinInit;
    f32 minAY = cMinInit;
    f32 minAZ = cMinInit;
    f32 maxAX = cMaxInit;
    f32 maxAY = cMaxInit;
    f32 maxAZ = cMaxInit;

    f32 minBX = cMinInit;
    f32 minBY = cMinInit;
    f32 minBZ = cMinInit;
    f32 maxBX = cMaxInit;
    f32 maxBY = cMaxInit;
    f32 maxBZ = cMaxInit;

    if (usePresetBox != 0u) {
        u8* mgr = guestByte(readGlobalU32(kDecalMgrPtrAddr));
        u8* presetBox =
            botw::abi::call<u8*>(kFnGetDecalPresetBox, guestByte(readU32(mgr, 0x1f8)), presetIdx);
        minAX = readF32(presetBox, 0);
        minAY = readF32(presetBox, 4);
        minAZ = readF32(presetBox, 8);
        maxAX = readF32(presetBox, 12);
        maxAY = readF32(presetBox, 16);
        maxAZ = readF32(presetBox, 20);
    } else {
        u8* shapeHolder = guestByte(readU32(model, 0xa0));
        const u32 resShapeAddr = readU32(shapeHolder, 0);
        u8* resShape = guestByte(resShapeAddr);
        const u32 off30 = readU32(resShape, 0x30);
        const u32 subMeshBase = (off30 == 0u) ? 0u : (resShapeAddr + 0x30u + off30);
        const u32 off24 = readU32(resShape, 0x24);
        const u32 headerBase = (off24 == 0u) ? 0u : (resShapeAddr + 0x24u + off24);
        const u16 bvhIdx = readU16(guestByte(headerBase), 0xc);
        u8* bvhNode = guestByte(subMeshBase + static_cast<u32>(bvhIdx) * 24u);

        const f32 cx = readF32(bvhNode, 0);
        const f32 cy = readF32(bvhNode, 4);
        const f32 cz = readF32(bvhNode, 8);
        const f32 ex = readF32(bvhNode, 12);
        const f32 ey = readF32(bvhNode, 16);
        const f32 ez = readF32(bvhNode, 20);

        expandBox(minAX, minAY, minAZ, maxAX, maxAY, maxAZ, cx - ex, cy - ey, cz - ez);
        expandBox(minAX, minAY, minAZ, maxAX, maxAY, maxAZ, cx + ex, cy + ey, cz + ez);
    }

    const f32 halfF = readGlobalF32(kHalfF32Addr);
    botw::GuestLocal<Vec3fRaw> centerA;
    centerA->x = (minAX + maxAX) * halfF;
    centerA->y = (minAY + maxAY) * halfF;
    centerA->z = (minAZ + maxAZ) * halfF;
    botw::abi::call<void>(kFnMtx34MulVec3, baseMtx.ptr(), centerA.ptr(), centerA.ptr());

    const f32 hx = (maxAX - minAX) * halfF;
    const f32 hy = (maxAY - minAY) * halfF;
    const f32 hz = (maxAZ - minAZ) * halfF;
    const f32 cax = static_cast<f32>(centerA->x);
    const f32 cay = static_cast<f32>(centerA->y);
    const f32 caz = static_cast<f32>(centerA->z);

    expandBox(minBX, minBY, minBZ, maxBX, maxBY, maxBZ, cax - hx, cay - hy, caz - hz);
    expandBox(minBX, minBY, minBZ, maxBX, maxBY, maxBZ, cax + hx, cay + hy, caz + hz);

    writeF32(outCenter, 0, (minBX + maxBX) * halfF);
    writeF32(outCenter, 4, (minBY + maxBY) * halfF);
    writeF32(outCenter, 8, (minBZ + maxBZ) * halfF);

    writeF32(outSize, 0, (maxBX - minBX) * readGlobalF32(kBoxSizeScaleAddr + 0u));
    writeF32(outSize, 4, (maxBY - minBY) * readGlobalF32(kBoxSizeScaleAddr + 4u));
    writeF32(outSize, 8, (maxBZ - minBZ) * readGlobalF32(kBoxSizeScaleAddr + 8u));

    botw::abi::call<void>(kFnMtx34NormalizeRot, baseMtx.ptr(), outMtx);

    const f32 sx = readF32(outSize, 0);
    const f32 sy = readF32(outSize, 4);
    const f32 sz = readF32(outSize, 8);
    for (s32 r = 0; r < 3; ++r) {
        const s32 rowOff = r * 16;
        writeF32(outMtx, rowOff + 0, readF32(outMtx, rowOff + 0) * sx);
        writeF32(outMtx, rowOff + 4, readF32(outMtx, rowOff + 4) * sy);
        writeF32(outMtx, rowOff + 8, readF32(outMtx, rowOff + 8) * sz);
        writeU32(outMtx, rowOff + 12, readU32(outCenter, r * 4));
    }
#else
    (void)model;
    (void)shapeIdx;
    (void)presetIdx;
    (void)usePresetBox;
    (void)outCenter;
    (void)outSize;
    (void)outMtx;
#endif
}

BOTW_EXPORT(0x038ad9cc, &calcDecalObb_038ad9cc);

} // namespace ksys
