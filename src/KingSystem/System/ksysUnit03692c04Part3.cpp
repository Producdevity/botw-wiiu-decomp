#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#if BOTW_GUEST_LAYOUT
namespace detail_03692c04p3 {

constexpr u32 kAllocAlignedAddr = 0x0308e5a0u;
constexpr u32 kGetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kSyncLayerStateAddr = 0x0367d16cu;
constexpr u32 kInitLayerGridAddr = 0x0367d980u;
constexpr u32 kInitLayerStorageAddr = 0x036831acu;
constexpr u32 kRectCtorAddr = 0x036882ccu;
constexpr u32 kSetClipmapCenterAddr = 0x036893e0u;
constexpr u32 kUpdateShaderParamGroupsAddr = 0x03689454u;
constexpr u32 kTraverseVisibleSubtreeAddr = 0x03692cdcu;
constexpr u32 kComputeNodeSpanAddr = 0x036a6660u;
constexpr u32 kConstructRenderMgrAddr = 0x036c15b4u;
constexpr u32 kInitRenderMgrAddr = 0x036c1ad4u;
constexpr u32 kAllocRenderBuffersAddr = 0x036c45d0u;
constexpr u32 kOsGetTimeAddr = 0x040050a8u;
constexpr u32 kVecNewAddr = 0x0420cb94u;

constexpr u32 kZeroConstAddr = 0x10303e78u;
constexpr u32 kOneConstAddr = 0x10303e7cu;
constexpr u32 kHalfConstAddr = 0x10303e84u;
constexpr u32 kBaseMinConstAddr = 0x10304034u;
constexpr u32 kBaseMaxConstAddr = 0x10304038u;
constexpr u32 kQuantScaleConstAddr = 0x10304048u;
constexpr u32 kCoordScaleConstAddr = 0x1030404cu;
constexpr u32 kCellThreshConstAddr = 0x10304054u;
constexpr u32 kRectEpsConstAddr = 0x10304058u;
constexpr u32 kInitZeroConstAddr = 0x10304240u;
constexpr u32 kHalfViewConstAddr = 0x103042c0u;
constexpr u32 kHeapMgrGlobalAddr = 0x1046c8b0u;
constexpr u32 kSysMgrGlobalAddr = 0x1047bf14u;
constexpr u32 kVecNewOffsetAddr = 0x104809b8u;

struct LayerInitParam {
    botw::gptr<u8> heap;
    botw::be<u32> field04;
    botw::be<u32> levelCount;
    botw::be<u32> tileSize;
    botw::be<u32> poolCapacity;
    botw::be<u32> enableFlag;
    botw::be<u32> layerIndex;
    botw::be<u32> formatInfo;
    botw::be<u32> channelCount;
    u8 flag0;
    u8 flag1;
    u8 flag2;
    u8 pad;
};
BOTW_CHECK_SIZE(LayerInitParam, 0x28);
BOTW_CHECK_OFFSET(LayerInitParam, formatInfo, 0x1c);
BOTW_CHECK_OFFSET(LayerInitParam, flag0, 0x24);
BOTW_CHECK_OFFSET(LayerInitParam, flag2, 0x26);

struct RenderMgrInitArg {
    botw::gptr<u8> heap;
    botw::be<u32> config;
};
BOTW_CHECK_SIZE(RenderMgrInitArg, 8);

struct CollectTraversalCtx {
    botw::gptr<u8> clipmap;
    botw::be<u32> depth;
    botw::gptr<u8> item;
    botw::gptr<u8> listBuf;
    botw::be<u32> count;
    botw::be<s32> lastLevel;
};
BOTW_CHECK_SIZE(CollectTraversalCtx, 0x18);
BOTW_CHECK_OFFSET(CollectTraversalCtx, count, 0x10);
BOTW_CHECK_OFFSET(CollectTraversalCtx, lastLevel, 0x14);

struct Box2D {
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u16 readU16(const u8* base, s32 offset) {
    botw::be<u16> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u16>(val);
}

inline s16 readS16(const u8* base, s32 offset) {
    botw::be<s16> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<s16>(val);
}

inline u32 readU32(const u8* base, s32 offset) {
    botw::be<u32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, s32 offset) {
    botw::be<s32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readF32(const u8* base, s32 offset) {
    botw::be<f32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU16(u8* base, s32 offset, u16 value) {
    botw::be<u16> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeS16(u8* base, s32 offset, s16 value) {
    botw::be<s16> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeU32(u8* base, s32 offset, u32 value) {
    botw::be<u32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeU64(u8* base, s32 offset, u64 value) {
    botw::be<u64> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    botw::be<f32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writePtr(u8* base, s32 offset, const u8* ptr) {
    writeU32(base, offset, ptr != nullptr ? botw::host_to_guest(ptr) : 0u);
}

inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 masked = shift & 0x3fu;
    return masked < 32u ? (val << masked) : 0u;
}

inline f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return cond >= 0.0f ? geZero : ltZero; }

inline s32 ppcFctiwz(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f)
        return -2147483647 - 1;
    if (val >= 2147483647.0f)
        return 2147483647;
    return static_cast<s32>(val);
}

inline f32 s32ToF32(s32 val) { return static_cast<f32>(static_cast<f64>(val)); }

inline s16 clampToS16(s32 val) {
    if (val < -32768)
        return -32768;
    if (val > 32767)
        return 32767;
    return static_cast<s16>(val);
}

inline Box2D computeTileBox(const u8* tile, s32 centerOff, s32 extentOff, f32 half) {
    const f32 cx = readF32(tile, centerOff);
    const f32 cz = readF32(tile, centerOff + 4);
    const f32 halfExtent = readF32(tile, extentOff) * half;
    return Box2D{cx - halfExtent, cz - halfExtent, cx + halfExtent, cz + halfExtent};
}

inline bool boxContains(const Box2D& outer, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    return !(outer.minX > minX) && !(outer.minZ > minZ) && !(outer.maxX < maxX) &&
           !(outer.maxZ < maxZ);
}

inline bool boxOverlaps(const Box2D& box, f32 minX, f32 minZ, f32 maxX, f32 maxZ) {
    return !(box.minX > maxX) && !(minX > box.maxX) && !(box.minZ > maxZ) && !(minZ > box.maxZ);
}

inline void appendOrMergeNode(CollectTraversalCtx* ctx, u8* node, s32 levelTag) {
    u8* listBuf = static_cast<u8*>(ctx->listBuf);
    const u32 curCount = static_cast<u32>(ctx->count);
    if (!(curCount < readU32(listBuf, 0)))
        return;

    const f32 x0 = readF32(node, 8);
    const f32 z0 = readF32(node, 16);
    const f32 x1 = readF32(node, 20);
    const f32 z1 = readF32(node, 28);

    if (static_cast<s32>(ctx->lastLevel) != levelTag) {
        ctx->count = curCount + 1u;
        u8* dst = offsetGuest(readPtr(listBuf, 4), static_cast<s32>(curCount * 100u));
        writePtr(dst, 0, static_cast<u8*>(ctx->item));
        writePtr(dst, 4, node);
        writePtr(dst, 8, node);
        writeF32(dst, 36, x0);
        writeF32(dst, 40, z0);
        writeF32(dst, 44, x1);
        writeF32(dst, 48, z1);
        writeU32(dst, 16, 0u);
        ctx->lastLevel = levelTag;
        return;
    }

    u8* dst = offsetGuest(readPtr(listBuf, 4), static_cast<s32>((curCount - 1u) * 100u));
    if (x0 < readF32(dst, 36))
        writeF32(dst, 36, x0);
    if (z0 < readF32(dst, 40))
        writeF32(dst, 40, z0);
    if (x1 > readF32(dst, 44))
        writeF32(dst, 44, x1);
    if (z1 > readF32(dst, 48))
        writeF32(dst, 48, z1);
    writePtr(dst, 8, node);
}

inline u8* allocFromHeapArg(u8* initArg, u32 size) {
    u8* heap = readPtr(initArg, 0);
    if (heap == nullptr)
        heap = botw::abi::call<u8*>(kGetCurrentHeapAddr, readGuestPtr(kHeapMgrGlobalAddr));
    const u8* vtable = readPtr(heap, 0x0c);
    const u32 allocFn = readU32(vtable, 0x34);
    return botw::abi::call<u8*>(allocFn, heap, size, 4u);
}

inline void zeroU32ArrayField(u8* self, s32 countOff, s32 ptrOff) {
    const s32 count = readS32(self, countOff);
    if (count <= 0)
        return;
    for (s32 i = 0; i < count; ++i)
        writeU32(readPtr(self, ptrOff), i * 4, 0u);
}

} // namespace detail_03692c04p3
#endif

namespace ksys {

bool buildClipmapDrawRects0367f344(u8* self, u8* outRange, u8* rectPool, u32 unusedParam,
                                   u8* rectPtrs, u32 rectCount, u32 tileIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p3;
    static_cast<void>(unusedParam);

    botw::GuestLocal<std::array<u8, 4096>> scratchBuf;
    const u32 bufAddr = botw::host_to_guest(scratchBuf.ptr()->data());
    const u32 vecOffset = readGuestU32(kVecNewOffsetAddr);
    u8* arr = nullptr;
    if (bufAddr != 0u) {
        arr = botw::abi::call<u8*>(kVecNewAddr, bufAddr + vecOffset, rectCount, 16u, kRectCtorAddr,
                                   0u);
    }

    const u32 tileOff = tileIdx * 1120u;
    u8* tile = offsetGuest(readPtr(self, 4), static_cast<s32>(tileOff));
    writePtr(outRange, 0, self);
    writeU32(outRange, 4, 0u);
    writeU32(outRange, 8, 0u);
    if (rectCount == 0u)
        return false;

    const f32 half = readGuestF32(kHalfConstAddr);
    u32 keptCount = 0u;
    u8* keepDst = arr;
    for (u32 i = 0u; i < rectCount; ++i) {
        const f32 halfExtent = readF32(tile, 24) * half;
        const f32 cx = readF32(tile, 0);
        const f32 cz = readF32(tile, 4);
        const f32 minX = cx - halfExtent;
        const f32 minZ = cz - halfExtent;
        const f32 maxX = cx + halfExtent;
        const f32 maxZ = cz + halfExtent;

        const u8* srcRect = readPtr(rectPtrs, static_cast<s32>(i * 4u));
        const f32 rx0 = readF32(srcRect, 0);
        if (rx0 > maxX)
            continue;
        const f32 rx1 = readF32(srcRect, 8);
        if (minX > rx1)
            continue;
        const f32 rz0 = readF32(srcRect, 4);
        if (rz0 > maxZ)
            continue;
        const f32 rz1 = readF32(srcRect, 12);
        if (minZ > rz1)
            continue;

        writeU32(keepDst, 0, readU32(srcRect, 0));
        writeU32(keepDst, 4, readU32(srcRect, 4));
        writeU32(keepDst, 8, readU32(srcRect, 8));
        writeU32(keepDst, 12, readU32(srcRect, 12));
        ++keptCount;
        keepDst = offsetGuest(keepDst, 16);
    }

    if (keptCount == 0u)
        return false;

    const f32 cellSize = readF32(self, 16) * half;
    const u32 packedInfo = readU32(self, 20);
    const s32 gridShift = static_cast<s32>(packedInfo << 21) >> 29;
    const f32 thresh = cellSize * readGuestF32(kCellThreshConstAddr);
    const u32 gridCount = ppcSlw(1u, static_cast<u32>(gridShift)) + 1u;
    const f32 zero = readGuestF32(kZeroConstAddr);
    const f32 pad = cellSize * zero;
    const f32 threshSq = thresh * thresh;
    const f32 one = readGuestF32(kOneConstAddr);

    u32 validCount = 0u;
    u8* validDst = arr;
    for (u32 i = 0u; i < keptCount; ++i) {
        const u8* src = offsetGuest(arr, static_cast<s32>(i * 16u));
        const f32 ox = readF32(tile, 16);
        const f32 oz = readF32(tile, 20);
        const f32 invScale0 = one / readF32(tile, 24);
        f32 lx0 = (readF32(src, 0) - ox) * invScale0;
        f32 lz0 = (readF32(src, 4) - oz) * invScale0;

        const f32 invScale1 = one / readF32(tile, 24);
        f32 lx1 = (readF32(src, 8) - ox) * invScale1;
        f32 lz1 = (readF32(src, 12) - oz) * invScale1;

        const f32 dx = lx1 - lx0;
        const f32 dz = lz1 - lz0;
        if (std::fma(dx, dx, dz * dz) < threshSq)
            continue;

        lx0 -= pad;
        lz0 -= pad;
        lx1 += pad;
        lz1 += pad;

        {
            const f32 q = lx0 / cellSize;
            s32 iq = ppcFctiwz(q);
            if (!(s32ToF32(iq) == q) && q < zero)
                --iq;
            lx0 = s32ToF32(iq) * cellSize;
        }
        {
            const f32 q = lz0 / cellSize;
            s32 iq = ppcFctiwz(q);
            if (!(s32ToF32(iq) == q) && q < zero)
                --iq;
            lz0 = s32ToF32(iq) * cellSize;
        }
        {
            const f32 q = lx1 / cellSize;
            s32 iq = ppcFctiwz(q);
            if (!(s32ToF32(iq) == q) && !(q < zero))
                ++iq;
            lx1 = s32ToF32(iq) * cellSize;
        }
        {
            const f32 q = lz1 / cellSize;
            s32 iq = ppcFctiwz(q);
            if (!(s32ToF32(iq) == q) && !(q < zero))
                ++iq;
            lz1 = s32ToF32(iq) * cellSize;
        }

        const f32 clampMinX = readF32(tile, 8) - half;
        const f32 clampMinZ = readF32(tile, 12) - half;
        const f32 clampMaxX = readF32(tile, 8) + half;
        const f32 clampMaxZ = readF32(tile, 12) + half;

        lx0 = (lx0 < clampMinX) ? clampMinX : ppcFsel(lx0 - clampMaxX, clampMaxX, lx0);
        lz0 = (lz0 < clampMinZ) ? clampMinZ : ppcFsel(lz0 - clampMaxZ, clampMaxZ, lz0);
        lx1 = (lx1 < clampMinX) ? clampMinX : ppcFsel(lx1 - clampMaxX, clampMaxX, lx1);
        lz1 = (lz1 < clampMinZ) ? clampMinZ : ppcFsel(lz1 - clampMaxZ, clampMaxZ, lz1);

        writeF32(validDst, 0, lx0);
        writeF32(validDst, 4, lz0);
        writeF32(validDst, 8, lx1);
        writeF32(validDst, 12, lz1);
        ++validCount;
        validDst = offsetGuest(validDst, 16);
    }

    if (validCount == 0u)
        return false;

    u8* tileFresh = offsetGuest(readPtr(self, 4), static_cast<s32>(tileOff));
    const u32 startPoolCount = readU32(rectPool, 4);
    u32 curPoolCount = startPoolCount;
    if (gridCount == 0u)
        return false;

    const f32 quantScale = readGuestF32(kQuantScaleConstAddr);
    const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
    const f32 baseMin = readGuestF32(kBaseMinConstAddr);
    const f32 baseMax = readGuestF32(kBaseMaxConstAddr);
    const f32 rectEps = readGuestF32(kRectEpsConstAddr);

    const u8* colCoords = offsetGuest(tileFresh, 56);
    const u8* rowCoords = offsetGuest(tileFresh, 76);

    for (u32 gz = 0u; gz < gridCount; ++gz) {
        for (u32 gx = 0u; gx < gridCount; ++gx) {
            f32 accMinX = baseMin;
            f32 accMinZ = baseMin;
            f32 accMaxX = baseMax;
            f32 accMaxZ = baseMax;

            const f32 cx0 = s32ToF32(readS16(colCoords, static_cast<s32>(gx * 4u))) * coordScale;
            const f32 cx1 =
                s32ToF32(readS16(colCoords, static_cast<s32>(gx * 4u) + 2)) * coordScale;
            const f32 cz0 = s32ToF32(readS16(rowCoords, static_cast<s32>(gz * 4u))) * coordScale;
            const f32 cz1 =
                s32ToF32(readS16(rowCoords, static_cast<s32>(gz * 4u) + 2)) * coordScale;

            const f32 cellMinX = (cx0 < cx1) ? cx0 : cx1;
            const f32 cellMaxX = (cx0 < cx1) ? cx1 : cx0;
            const f32 cellMinZ = (cz0 < cz1) ? cz0 : cz1;
            const f32 cellMaxZ = (cz0 < cz1) ? cz1 : cz0;

            bool anyHit = false;
            for (u32 i = 0u; i < validCount; ++i) {
                const u8* r = offsetGuest(arr, static_cast<s32>(i * 16u));
                const f32 rx0 = readF32(r, 0);
                const f32 rz0 = readF32(r, 4);
                const f32 rx1 = readF32(r, 8);
                const f32 rz1 = readF32(r, 12);

                const f32 ix0 = (rx0 > cellMinX) ? rx0 : cellMinX;
                const f32 iz0 = (rz0 > cellMinZ) ? rz0 : cellMinZ;
                const f32 ix1 = (rx1 < cellMaxX) ? rx1 : cellMaxX;
                const f32 iz1 = (rz1 < cellMaxZ) ? rz1 : cellMaxZ;

                if (!(ix0 + rectEps < ix1))
                    continue;
                const f32 absX0 = std::fabs(ix0);
                const f32 absX1 = std::fabs(ix1);
                const f32 maxAbsX = ppcFsel(absX1 - absX0, absX1, absX0);
                const f32 scaleX = ppcFsel(one - maxAbsX, one, maxAbsX);
                if (!(std::fma(rectEps, scaleX, ix0) < ix1))
                    continue;

                if (!(iz0 + rectEps < iz1))
                    continue;
                const f32 absZ0 = std::fabs(iz0);
                const f32 absZ1 = std::fabs(iz1);
                const f32 maxAbsZ = ppcFsel(absZ1 - absZ0, absZ1, absZ0);
                const f32 scaleZ = ppcFsel(one - maxAbsZ, one, maxAbsZ);
                if (!(std::fma(rectEps, scaleZ, iz0) < iz1))
                    continue;

                if (!anyHit) {
                    accMinX = ix0;
                    accMinZ = iz0;
                    accMaxX = ix1;
                    accMaxZ = iz1;
                    anyHit = true;
                } else {
                    accMinX = ppcFsel(accMinX - ix0, ix0, accMinX);
                    accMaxX = ppcFsel(accMaxX - ix1, accMaxX, ix1);
                    accMinZ = ppcFsel(accMinZ - iz0, iz0, accMinZ);
                    accMaxZ = ppcFsel(accMaxZ - iz1, accMaxZ, iz1);
                }
            }

            if (!anyHit)
                continue;

            u8* poolData = readPtr(rectPool, 8);
            u8* entry = offsetGuest(poolData, static_cast<s32>(curPoolCount * 12u));
            const u32 curEnd = readU32(rectPool, 12);
            const u32 nextEnd = botw::host_to_guest(entry) + 12u;
            writeU32(rectPool, 4, curPoolCount + 1u);

            if (curEnd < nextEnd) {
                const u32 capEnd = botw::host_to_guest(poolData) + readU32(rectPool, 0) * 12u;
                const u32 alignedNext = (nextEnd + 31u) & ~31u;
                const u32 targetEnd = (alignedNext < capEnd) ? alignedNext : capEnd;
                const u32 zEnd = targetEnd & ~31u;
                for (u32 zCur = (curEnd + 31u) & ~31u; zCur < zEnd; zCur += 32u)
                    std::memset(botw::guest_to_host<u8>(zCur), 0, 32u);
                writeU32(rectPool, 12, targetEnd);
            }

            writeS16(entry, 4, clampToS16(ppcFctiwz(accMinX * quantScale)));
            writeS16(entry, 6, clampToS16(ppcFctiwz(accMaxX * quantScale)));
            writeS16(entry, 8, clampToS16(ppcFctiwz(accMinZ * quantScale)));
            writeS16(entry, 10, clampToS16(ppcFctiwz(accMaxZ * quantScale)));
            entry[1] = static_cast<u8>(gz);
            entry[2] = static_cast<u8>(tileIdx);
            writeU16(entry, 2, static_cast<u16>(readU16(entry, 2) | 0x00c0u));
            entry[0] = static_cast<u8>(gx);
            curPoolCount = readU32(rectPool, 4);
        }
    }

    if (startPoolCount == curPoolCount)
        return false;

    writePtr(outRange, 8,
             offsetGuest(readPtr(rectPool, 8), static_cast<s32>(startPoolCount * 12u)));
    writeU32(outRange, 4, readU32(rectPool, 4) - startPoolCount);
    return true;
#else
    static_cast<void>(self);
    static_cast<void>(outRange);
    static_cast<void>(rectPool);
    static_cast<void>(unusedParam);
    static_cast<void>(rectPtrs);
    static_cast<void>(rectCount);
    static_cast<void>(tileIdx);
    return false;
#endif
}

void initTerrainClipmap0368966c(u8* self, u8* initArg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p3;

    {
        u8* heap = readPtr(initArg, 0);
        const u8* vtable = readPtr(heap, 0x0c);
        botw::abi::call<void>(readU32(vtable, 0x7c), heap);
    }

    if (u8* buf = allocFromHeapArg(initArg, 20u); buf != nullptr) {
        writePtr(self, 0x2978, buf);
        writeU32(self, 0x2974, 5u);
    }
    if (u8* buf = allocFromHeapArg(initArg, 8u); buf != nullptr) {
        writePtr(self, 0x2980, buf);
        writeU32(self, 0x297c, 2u);
    }
    if (u8* buf = allocFromHeapArg(initArg, 12u); buf != nullptr) {
        writePtr(self, 0x2988, buf);
        writeU32(self, 0x2984, 3u);
    }

    zeroU32ArrayField(self, 0x2974, 0x2978);
    zeroU32ArrayField(self, 0x297c, 0x2980);
    zeroU32ArrayField(self, 0x2984, 0x2988);

    botw::abi::call<void>(kInitLayerStorageAddr, self, readPtr(initArg, 0), readU32(initArg, 8),
                          readU32(initArg, 0x20), readU32(initArg, 0x24));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x08d8), readPtr(initArg, 0),
                          readU32(initArg, 8), readU32(initArg, 0x30), readU32(initArg, 0x34));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x0d44), readPtr(initArg, 0),
                          readU32(initArg, 8), readU32(initArg, 0x40), readU32(initArg, 0x44));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x11b0), readPtr(initArg, 0),
                          readU32(initArg, 8), readU32(initArg, 0x50), readU32(initArg, 0x54));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x046c), readPtr(initArg, 0),
                          readU32(initArg, 8), readU32(initArg, 0x20), 0u);

    botw::GuestLocal<LayerInitParam> layerParam;
    auto initSubLayer = [&](s32 subOff, u32 levelCount, u32 tileSize, u32 poolCap, u32 enableFlag,
                            u32 layerIdx, u32 fmtInfo, u32 chanCount, u8 flag0, u8 flag1,
                            u8 flag2) {
        layerParam->heap = readPtr(initArg, 0);
        layerParam->field04 = 0u;
        layerParam->levelCount = levelCount;
        layerParam->tileSize = tileSize;
        layerParam->poolCapacity = poolCap;
        layerParam->enableFlag = enableFlag;
        layerParam->layerIndex = layerIdx;
        layerParam->formatInfo = fmtInfo;
        layerParam->channelCount = chanCount;
        layerParam->flag0 = flag0;
        layerParam->flag1 = flag1;
        layerParam->flag2 = flag2;
        botw::abi::call<void>(kInitLayerGridAddr, offsetGuest(self, subOff), layerParam.ptr());
    };

    initSubLayer(0x0018, readU32(initArg, 0x24), readU32(initArg, 0x20), 5u, 1u, 0u,
                 readU32(initArg, 8), 4u, 1u, initArg[0x28], 0u);
    initSubLayer(0x0484, readU32(initArg, 0x24) - 1u, readU32(initArg, 0x20), 29u, 1u, 1u,
                 readU32(initArg, 8), 1u, 1u, initArg[0x28], 0u);
    initSubLayer(0x08f0, readU32(initArg, 0x34), readU32(initArg, 0x30), 29u, 0u, 2u,
                 readU32(initArg, 8), 1u, 1u, initArg[0x38], 0u);
    initSubLayer(0x0d5c, readU32(initArg, 0x44), readU32(initArg, 0x40), 29u, 1u, 3u,
                 readU32(initArg, 8), 1u, 1u, initArg[0x48], 0u);
    initSubLayer(0x11c8, readU32(initArg, 0x54), readU32(initArg, 0x50), 39u, 1u, 4u,
                 readU32(initArg, 8), 1u, 1u, initArg[0x58], 0u);

    self[0x0018] |= 0x10u;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x0018));
    self[0x0484] |= 0x10u;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x0484));
    self[0x08f0] |= 0x10u;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x08f0));
    self[0x0d5c] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x0d5c));
    self[0x11c8] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x11c8));

    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x161c), readPtr(initArg, 0),
                          readU32(initArg, 0x0c), readU32(initArg, 0x60), readU32(initArg, 0x64));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x1a88), readPtr(initArg, 0),
                          readU32(initArg, 0x0c), readU32(initArg, 0x70), readU32(initArg, 0x74));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x1ef4), readPtr(initArg, 0),
                          readU32(initArg, 0x0c), readU32(initArg, 0x80), readU32(initArg, 0x84));
    botw::abi::call<void>(kInitLayerStorageAddr, offsetGuest(self, 0x2360), readPtr(initArg, 0),
                          readU32(initArg, 0x0c), readU32(initArg, 0x90), readU32(initArg, 0x94));

    initSubLayer(0x1634, readU32(initArg, 0x64), readU32(initArg, 0x60), 5u, 1u, 0u,
                 readU32(initArg, 0x0c), 14u, 0u, initArg[0x68], initArg[0x68] != 0u ? 1u : 0u);
    initSubLayer(0x1aa0, readU32(initArg, 0x74), readU32(initArg, 0x70), 29u, 0u, 0u,
                 readU32(initArg, 0x0c), 1u, 0u, initArg[0x78], initArg[0x78] != 0u ? 1u : 0u);
    initSubLayer(0x1f0c, readU32(initArg, 0x84), readU32(initArg, 0x80), 29u, 1u, 0u,
                 readU32(initArg, 0x0c), 1u, 0u, initArg[0x88], initArg[0x88] != 0u ? 1u : 0u);
    initSubLayer(0x2378, readU32(initArg, 0x94), readU32(initArg, 0x90), 39u, 1u, 0u,
                 readU32(initArg, 0x0c), 14u, 0u, initArg[0x98], initArg[0x98] != 0u ? 1u : 0u);

    self[0x1634] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x1634));
    self[0x1aa0] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x1aa0));
    self[0x1f0c] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x1f0c));
    self[0x2378] &= 0xefu;
    botw::abi::call<void>(kSyncLayerStateAddr, offsetGuest(self, 0x2378));

    u8* renderMgr = botw::abi::call<u8*>(kAllocAlignedAddr, 0x5410u, readPtr(initArg, 0), 4u);
    if (renderMgr != nullptr)
        renderMgr = botw::abi::call<u8*>(kConstructRenderMgrAddr, renderMgr);
    writePtr(self, 0x2994, renderMgr);

    botw::GuestLocal<RenderMgrInitArg> rmInit;
    rmInit->heap = readPtr(initArg, 0);
    rmInit->config = readU32(initArg, 0x14);
    botw::abi::call<void>(kInitRenderMgrAddr, renderMgr, rmInit.ptr());
    botw::abi::call<void>(kSetClipmapCenterAddr, self, readU32(initArg, 0x10), 0u);
    botw::abi::call<void>(kAllocRenderBuffersAddr, readPtr(self, 0x2994), readPtr(initArg, 0),
                          0x000ac800u);

    const u32 initValBits = readGuestU32(kInitZeroConstAddr);
    for (s32 i = 0; i < 19; ++i) {
        writeU32(self, 0x2840 + i * 8, initValBits);
        writeU32(self, 0x2840 + i * 8 + 4, initValBits);
        writeU32(self, 0x28d8 + i * 8, initValBits);
        writeU32(self, 0x28d8 + i * 8 + 4, initValBits);
    }

    const u8* sysMgr = readGuestPtr(kSysMgrGlobalAddr);
    const u32 lim0 = sysMgr[0x320];
    const u32 lim1 = sysMgr[0x321];
    const u32 lim2 = sysMgr[0x322];
    for (u32 idx = 0u; idx < 19u; ++idx) {
        u32 tier = 3u;
        if (!(idx < lim2))
            tier = (idx < lim1) ? 2u : (idx < lim0 ? 1u : 0u);
        writeU32(self, 0x27f4 + static_cast<s32>(idx * 4u), tier);
    }

    u32 maxShift = self[0x001d];
    if (self[0x0489] > maxShift)
        maxShift = self[0x0489];
    if (self[0x08f5] > maxShift)
        maxShift = self[0x08f5];
    writeU32(self, 0x27f0, maxShift);
    for (s32 off = 0x0d5c; off <= 0x11c8; off += 0x046c) {
        if (self[off + 5] > maxShift)
            maxShift = self[off + 5];
        writeU32(self, 0x27f0, maxShift);
    }

    const u64 timestamp = botw::abi::call<u64>(kOsGetTimeAddr);
    writeU64(self, 0x29d8, timestamp);
    writeU32(self, 0x29e0, readU32(self, 0x29e0) | 0x19u);

    if (u8* paramObj = readPtr(initArg, 4); paramObj != nullptr)
        botw::abi::call<void>(kUpdateShaderParamGroupsAddr, self, paramObj);
#else
    static_cast<void>(self);
    static_cast<void>(initArg);
#endif
}

u32 collectVisibleTerrainNodes0368b510(u8* listBuf, u32 count, u8* clipmap, u8* worldCtx,
                                       u8* item) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p3;
    static_cast<void>(worldCtx);

    botw::GuestLocal<CollectTraversalCtx> ctx;
    ctx->clipmap = clipmap;
    ctx->depth = static_cast<u32>(clipmap[0x1b]);
    ctx->item = item;
    ctx->listBuf = listBuf;
    ctx->count = count;
    ctx->lastLevel = -1;

    const f32 half = readGuestF32(kHalfViewConstAddr);
    u8* rootNode = readPtr(item, 0x2c);

    const Box2D box0 = computeTileBox(readPtr(clipmap, 0), 0, 24, half);
    const f32 rx0 = readF32(rootNode, 8);
    const f32 rz0 = readF32(rootNode, 16);
    const f32 rx1 = readF32(rootNode, 20);
    const f32 rz1 = readF32(rootNode, 28);

    if (static_cast<u32>(ctx->depth) != 0u && boxContains(box0, rx0, rz0, rx1, rz1)) {
        const u8* tile = readPtr(static_cast<u8*>(ctx->clipmap), 0);
        const Box2D box1 = computeTileBox(tile, 28, 52, half);
        const f32 nx0 = readF32(rootNode, 8);
        const f32 nz0 = readF32(rootNode, 16);
        const f32 nx1 = readF32(rootNode, 20);
        const f32 nz1 = readF32(rootNode, 28);

        if (static_cast<u32>(ctx->depth) > 1u && boxContains(box1, nx0, nz0, nx1, nz1)) {
            botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), rootNode, 2u);
        } else if (u8* left = readPtr(rootNode, 0);
                   left != nullptr && boxOverlaps(box1, nx0, nz0, nx1, nz1)) {
            botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), left, 1u);
            botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), readPtr(rootNode, 4), 1u);
        } else {
            appendOrMergeNode(ctx.ptr(), rootNode, 1);
        }
    } else if (u8* child0 = readPtr(rootNode, 0);
               child0 != nullptr && boxOverlaps(box0, rx0, rz0, rx1, rz1)) {
        auto visitChild = [&](u8* child) {
            const Box2D childBox =
                computeTileBox(readPtr(static_cast<u8*>(ctx->clipmap), 0), 0, 24, half);
            const f32 cx0 = readF32(child, 8);
            const f32 cz0 = readF32(child, 16);
            const f32 cx1 = readF32(child, 20);
            const f32 cz1 = readF32(child, 28);

            if (static_cast<u32>(ctx->depth) != 0u && boxContains(childBox, cx0, cz0, cx1, cz1)) {
                botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), child, 1u);
            } else if (u8* grandLeft = readPtr(child, 0);
                       grandLeft != nullptr && boxOverlaps(childBox, cx0, cz0, cx1, cz1)) {
                botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), grandLeft, 0u);
                botw::abi::call<void>(kTraverseVisibleSubtreeAddr, ctx.ptr(), readPtr(child, 4),
                                      0u);
            } else {
                appendOrMergeNode(ctx.ptr(), child, 0);
            }
        };

        visitChild(child0);
        visitChild(readPtr(rootNode, 4));
    } else {
        appendOrMergeNode(ctx.ptr(), rootNode, 0);
    }

    for (u32 i = count; i < static_cast<u32>(ctx->count); ++i) {
        u8* dst = offsetGuest(readPtr(listBuf, 4), static_cast<s32>(i * 100u));
        const u32 span = botw::abi::call<u32>(kComputeNodeSpanAddr, static_cast<u8*>(ctx->item),
                                              readPtr(dst, 4), readPtr(dst, 8));
        writeU32(dst, 12, span);
    }

    return static_cast<u32>(ctx->count);
#else
    static_cast<void>(listBuf);
    static_cast<void>(clipmap);
    static_cast<void>(worldCtx);
    static_cast<void>(item);
    return count;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0367f344, &ksys::buildClipmapDrawRects0367f344);
BOTW_EXPORT(0x0368966c, &ksys::initTerrainClipmap0368966c);
BOTW_EXPORT(0x0368b510, &ksys::collectVisibleTerrainNodes0368b510);
