#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kSampleTileUvAddr = 0x03695d78u;

constexpr u32 kOneConstAddr = 0x10304614u;
constexpr u32 kZeroConstAddr = 0x1030461cu;
constexpr u32 kHalfConstAddr = 0x10304620u;
constexpr u32 kThreeConstAddr = 0x10304624u;
constexpr u32 kMaxU16ConstAddr = 0x10304628u;
constexpr u32 kZeroDoubleConstAddr = 0x10304638u;
constexpr u32 kMaxU8ConstAddr = 0x10304648u;
constexpr u32 kDefaultUvGlobalAddr = 0x10549db0u;
#endif

constexpr u32 kTileDataOffset = 0x450u;
constexpr u32 kTileWorldUnitsOffset = 0x0au;
constexpr u32 kTileRowStrideOffset = 0x0cu;
constexpr u32 kTileTexSizeOffset = 0x0eu;
constexpr u32 kTileBorderOffset = 0x10u;
constexpr u32 kTileLayerStride = 0x4cu;
constexpr u32 kTileLayerDataPtrOffset = 0xb4u;
constexpr u32 kTileXStrideOffset = 0x578u;
constexpr u32 kMgrTableOffset = 0x04u;
constexpr u32 kMgrLevelStride = 0x460u;
constexpr u32 kMgrLevelScaleOffset = 0x18u;
constexpr u16 kTileHoleFlagMask = 0x80u;

struct KsysUnit0369ed5cQuad {
    const u8* topLeft;
    const u8* topRight;
    const u8* bottomLeft;
    const u8* bottomRight;
};

#if BOTW_GUEST_LAYOUT
inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}
#endif

inline f32 zeroF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kZeroConstAddr);
#else
    return 0.0f;
#endif
}

inline f32 oneF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kOneConstAddr);
#else
    return 1.0f;
#endif
}

inline f32 halfF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kHalfConstAddr);
#else
    return 0.5f;
#endif
}

inline f32 threeF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kThreeConstAddr);
#else
    return 3.0f;
#endif
}

inline f32 maxU8F32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kMaxU8ConstAddr);
#else
    return 255.0f;
#endif
}

inline f32 maxU16F32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kMaxU16ConstAddr);
#else
    return 65535.0f;
#endif
}

inline f64 zeroF64() {
#if BOTW_GUEST_LAYOUT
    return readGuestF64(kZeroDoubleConstAddr);
#else
    return 0.0;
#endif
}

inline void initDefaultUv(std::array<botw::be<u32>, 2>& uvBits) {
#if BOTW_GUEST_LAYOUT
    uvBits[0] = readGuestU32(kDefaultUvGlobalAddr);
    uvBits[1] = readGuestU32(kDefaultUvGlobalAddr + 4u);
#else
    uvBits[0] = 0u;
    uvBits[1] = 0u;
#endif
}

inline const u8* addGuestOffset(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> value{};
    std::memcpy(&value, ptr, sizeof(value));
    return static_cast<u16>(value);
}

inline u16 readLeU16(const u8* ptr) {
    return static_cast<u16>((static_cast<u32>(ptr[1]) << 8u) | static_cast<u32>(ptr[0]));
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> value{};
    std::memcpy(&value, ptr, sizeof(value));
    return static_cast<u32>(value);
}

inline f32 readF32(const u8* ptr) {
    botw::be<f32> value{};
    std::memcpy(&value, ptr, sizeof(value));
    return static_cast<f32>(value);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> value{};
    std::memcpy(&value, ptr, sizeof(value));
#if BOTW_GUEST_LAYOUT
    return value.get();
#else
    return value;
#endif
}

inline void writeF32(u8* ptr, f32 value) {
    const botw::be<f32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

#if BOTW_GUEST_LAYOUT
template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}
#endif

inline f32 negF32(f32 value) { return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u); }

inline u32 fctiwzToU32(f32 value) {
    if (std::isnan(value)) {
        return 0x80000000u;
    }
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0) {
        return 0x7fffffffu;
    }
    if (wide <= -2147483648.0) {
        return 0x80000000u;
    }
    return static_cast<u32>(static_cast<s32>(wide));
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

inline f32 wrapUnit(f32 coord, f32 zeroConst, f32 oneConst) {
    if (coord < zeroConst) {
        return coord + oneConst;
    }
    if (coord > oneConst) {
        return coord - oneConst;
    }
    return coord;
}

inline void wrapAndFloor(f32 coord, f32 sizeF, f64 zeroDouble, f32 zeroConst, f32 oneConst,
                         u32& outIndex, f32& outFrac) {
    const f64 sizeD = static_cast<f64>(sizeF);
    f32 wrapped = coord;
    if (static_cast<f64>(coord) < zeroDouble) {
        if (static_cast<f64>(coord) <= -sizeD) {
            wrapped = zeroConst;
        } else {
            wrapped = coord + sizeF;
        }
    } else {
        const f32 shifted = coord + oneConst;
        if (static_cast<f64>(shifted) > sizeD) {
            const f32 twiceSize = sizeF + sizeF;
            if (static_cast<f64>(coord) < static_cast<f64>(twiceSize)) {
                wrapped = coord - sizeF;
            } else {
                wrapped = sizeF - oneConst;
            }
        }
    }

    u32 index = fctiwzToU32(wrapped);
    const f32 truncF = static_cast<f32>(static_cast<s32>(index));
    if (truncF != wrapped && wrapped < zeroConst) {
        index -= 1u;
    }
    const f32 floorF = static_cast<f32>(static_cast<s32>(index));
    outIndex = index;
    outFrac = wrapped - floorF;
}

inline KsysUnit0369ed5cQuad resolveTexQuad(const u8* basePtr, u32 rowStride, u32 xStride,
                                           u32 texDim, u32 cellX, u32 cellY) {
    const u32 maxIdx = texDim - 1u;
    const u32 x0 = cellX < maxIdx ? cellX : maxIdx;
    const u32 y0 = cellY < maxIdx ? cellY : maxIdx;
    const u32 x1Candidate = cellX + 1u;
    const u32 y1Candidate = cellY + 1u;
    const u32 x1 = x1Candidate < maxIdx ? x1Candidate : maxIdx;
    const u32 y1 = y1Candidate < maxIdx ? y1Candidate : maxIdx;

    const u32 row0 = y0 * rowStride;
    const u32 row1 = y1 * rowStride;
    const u32 col0 = x0 * xStride;
    const u32 col1 = x1 * xStride;
    return {
        addGuestOffset(basePtr, row0 + col0),
        addGuestOffset(basePtr, row0 + col1),
        addGuestOffset(basePtr, row1 + col0),
        addGuestOffset(basePtr, row1 + col1),
    };
}

inline const u8* selectNearest(const KsysUnit0369ed5cQuad& quad, f32 fracX, f32 fracY,
                               f32 halfConst) {
    if (fracY < halfConst) {
        return fracX < halfConst ? quad.topLeft : quad.topRight;
    }
    return fracX < halfConst ? quad.bottomLeft : quad.bottomRight;
}

inline f32 clamp01(f32 value, f32 zeroConst, f32 oneConst) {
    if (value < zeroConst) {
        return zeroConst;
    }
    return (value - oneConst) >= zeroConst ? oneConst : value;
}

inline f32 readNormByteCenter(const u8* texel, u32 channelOffset, f32 halfConst, f32 scale255,
                              f32 zeroConst, f32 oneConst) {
    const f32 raw = static_cast<f32>(static_cast<u32>(readU8(texel + channelOffset)));
    return clamp01((raw + halfConst) / scale255, zeroConst, oneConst);
}

inline f32 bilerp(f32 v00, f32 v10, f32 v01, f32 v11, f32 fracX, f32 fracY) {
    const f32 row0 = std::fmaf(v10 - v00, fracX, v00);
    const f32 row1 = std::fmaf(v11 - v01, fracX, v01);
    return std::fmaf(row1 - row0, fracY, row0);
}

inline u8 sampleBlendedByte2(const KsysUnit0369ed5cQuad& quad, f32 fracX, f32 fracY, f32 zeroConst,
                             f32 oneConst, f32 halfConst, f32 scale255) {
    const f32 s00 = readNormByteCenter(quad.topLeft, 2u, halfConst, scale255, zeroConst, oneConst);
    const f32 s10 = readNormByteCenter(quad.topRight, 2u, halfConst, scale255, zeroConst, oneConst);
    const f32 s01 =
        readNormByteCenter(quad.bottomLeft, 2u, halfConst, scale255, zeroConst, oneConst);
    const f32 s11 =
        readNormByteCenter(quad.bottomRight, 2u, halfConst, scale255, zeroConst, oneConst);
    const f32 blended = clamp01(bilerp(s00, s10, s01, s11, fracX, fracY), zeroConst, oneConst);
    return static_cast<u8>(fctiwzToU32(std::fmaf(blended, scale255, halfConst)));
}

template <typename MgrArg>
inline u32 sampleTileUv(botw::be<u32>* localUv, botw::be<u32>* localLevel, u32 queryArg,
                        u8* terrainTile, MgrArg mgrArg) {
#if BOTW_GUEST_LAYOUT
    return callU32(kSampleTileUvAddr, localUv, localLevel, queryArg, terrainTile, mgrArg,
                   0xffffffffu);
#else
    (void)localUv;
    (void)localLevel;
    (void)queryArg;
    (void)terrainTile;
    (void)mgrArg;
    return 0u;
#endif
}

inline KsysUnit0369ed5cQuad resolveTileLayerQuad(const std::array<botw::be<u32>, 2>& localUv,
                                                 u32 level, const u8* tileData, f64 zeroDouble,
                                                 f32 zeroConst, f32 oneConst, f32& outFracX,
                                                 f32& outFracY) {
    const f32 border = readF32(tileData + kTileBorderOffset);
    const f32 uvX =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>(localUv[0])) - border, zeroConst, oneConst);
    const f32 uvY =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>(localUv[1])) - border, zeroConst, oneConst);
    const u32 texSize = static_cast<u32>(readU16(tileData + kTileTexSizeOffset));
    const f32 texSizeF = static_cast<f32>(texSize);

    u32 cellX = 0u;
    u32 cellY = 0u;
    wrapAndFloor(uvX * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellX, outFracX);
    wrapAndFloor(uvY * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellY, outFracY);

    const u32 rowStride = static_cast<u32>(readU16(tileData + kTileRowStrideOffset));
    const u32 xStride = readU32(tileData + kTileXStrideOffset);
    const u8* const layerBase =
        readPtr(addGuestOffset(tileData, level * kTileLayerStride) + kTileLayerDataPtrOffset);
    return resolveTexQuad(layerBase, rowStride, xStride, texSize, cellX, cellY);
}

} // namespace

namespace ksys {

u32 sampleTileMaterial036976dc(u8* outPacked, u32 queryArg, u8* terrainTile, u32 mgrArg) {
    const u8 flags = readU8(terrainTile);
    if (((flags >> 1u) & 1u) == 0u || (flags & 1u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    initDefaultUv(*localUv);

    const u32 hit = sampleTileUv(localUv->data(), localLevel.ptr(), queryArg, terrainTile, mgrArg);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = zeroF32();
    const f32 oneConst = oneF32();
    const f32 halfConst = halfF32();
    const f32 scale255 = maxU8F32();
    const f64 zeroDouble = zeroF64();

    const u8* const tileData = readPtr(terrainTile + kTileDataOffset);
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const KsysUnit0369ed5cQuad quad =
        resolveTileLayerQuad(*localUv, static_cast<u32>(*localLevel), tileData, zeroDouble,
                             zeroConst, oneConst, fracX, fracY);

    const u8* const nearest = selectNearest(quad, fracX, fracY, halfConst);
    const u8 blendByte =
        sampleBlendedByte2(quad, fracX, fracY, zeroConst, oneConst, halfConst, scale255);
    const std::array<u8, 4> packed{
        readU8(nearest),
        readU8(nearest + 1u),
        blendByte,
        readU8(nearest + 3u),
    };
    std::memcpy(outPacked, packed.data(), packed.size());
    return hit;
}

u32 sampleTileMaskAndColor0369ae40(u8* outMask, u8* outColor, u32 queryArg, u8* terrainTile,
                                   u32 mgrArg) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    initDefaultUv(*localUv);

    const u32 hit = sampleTileUv(localUv->data(), localLevel.ptr(), queryArg, terrainTile, mgrArg);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = zeroF32();
    const f32 oneConst = oneF32();
    const f32 scale255 = maxU8F32();
    const f64 zeroDouble = zeroF64();

    const u8* const tileData = readPtr(terrainTile + kTileDataOffset);
    const u32 level = static_cast<u32>(*localLevel);

    f32 maskFracX = 0.0f;
    f32 maskFracY = 0.0f;
    const KsysUnit0369ed5cQuad maskQuad = resolveTileLayerQuad(
        *localUv, level, tileData, zeroDouble, zeroConst, oneConst, maskFracX, maskFracY);
    const f32 m00 = static_cast<f32>(static_cast<u32>(readU8(maskQuad.topLeft))) / scale255;
    const f32 m10 = static_cast<f32>(static_cast<u32>(readU8(maskQuad.topRight))) / scale255;
    const f32 m01 = static_cast<f32>(static_cast<u32>(readU8(maskQuad.bottomLeft))) / scale255;
    const f32 m11 = static_cast<f32>(static_cast<u32>(readU8(maskQuad.bottomRight))) / scale255;
    writeF32(outMask, bilerp(m00, m10, m01, m11, maskFracX, maskFracY));

    f32 colorFracX = 0.0f;
    f32 colorFracY = 0.0f;
    const KsysUnit0369ed5cQuad colorQuad = resolveTileLayerQuad(
        *localUv, level, tileData, zeroDouble, zeroConst, oneConst, colorFracX, colorFracY);

    const f32 c1_00 = static_cast<f32>(static_cast<u32>(readU8(colorQuad.topLeft + 1u))) / scale255;
    const f32 c1_10 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.topRight + 1u))) / scale255;
    const f32 c1_01 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomLeft + 1u))) / scale255;
    const f32 c1_11 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomRight + 1u))) / scale255;

    const f32 c2_00 = static_cast<f32>(static_cast<u32>(readU8(colorQuad.topLeft + 2u))) / scale255;
    const f32 c2_10 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.topRight + 2u))) / scale255;
    const f32 c2_01 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomLeft + 2u))) / scale255;
    const f32 c2_11 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomRight + 2u))) / scale255;

    const f32 c3_00 = static_cast<f32>(static_cast<u32>(readU8(colorQuad.topLeft + 3u))) / scale255;
    const f32 c3_10 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.topRight + 3u))) / scale255;
    const f32 c3_01 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomLeft + 3u))) / scale255;
    const f32 c3_11 =
        static_cast<f32>(static_cast<u32>(readU8(colorQuad.bottomRight + 3u))) / scale255;

    writeF32(outColor + 0x00u, bilerp(c1_00, c1_10, c1_01, c1_11, colorFracX, colorFracY));
    writeF32(outColor + 0x04u, bilerp(c2_00, c2_10, c2_01, c2_11, colorFracX, colorFracY));
    writeF32(outColor + 0x08u, bilerp(c3_00, c3_10, c3_01, c3_11, colorFracX, colorFracY));
    writeF32(outColor + 0x0cu, oneConst);
    return hit;
}

u32 sampleTileHeightAndNormal0369d1f0(u8* outHeight, u8* outNormal, u32 queryArg, u8* terrainTile,
                                      u8* terrainMgr, f32 minHeight, f32 maxHeight) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    initDefaultUv(*localUv);

    const u32 hit =
        sampleTileUv(localUv->data(), localLevel.ptr(), queryArg, terrainTile, terrainMgr);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = zeroF32();
    const f32 oneConst = oneF32();
    const f32 halfConst = halfF32();
    const f64 zeroDouble = zeroF64();

    const u8* const tileData = readPtr(terrainTile + kTileDataOffset);
    const f32 border = readF32(tileData + kTileBorderOffset);
    const f32 uvX =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[0])) - border, zeroConst, oneConst);
    const f32 uvY =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[1])) - border, zeroConst, oneConst);
    const u32 texSize = static_cast<u32>(readU16(tileData + kTileTexSizeOffset));
    const f32 texSizeF = static_cast<f32>(texSize);

    u32 cellX = 0u;
    u32 cellY = 0u;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    wrapAndFloor(uvX * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellX, fracX);
    wrapAndFloor(uvY * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellY, fracY);

    const u32 level = static_cast<u32>(*localLevel);
    const u32 rowStride = static_cast<u32>(readU16(tileData + kTileRowStrideOffset));
    const u32 xStride = readU32(tileData + kTileXStrideOffset);
    const u8* const layerBase =
        readPtr(addGuestOffset(tileData, level * kTileLayerStride) + kTileLayerDataPtrOffset);

    const u32 maxIdx = texSize - 1u;
    const u32 stepX = fracX < halfConst ? 0u : 1u;
    const u32 stepY = fracY < halfConst ? 0u : 1u;
    const u32 nearestX = (cellX + stepX) < maxIdx ? (cellX + stepX) : maxIdx;
    const u32 nearestY = (cellY + stepY) < maxIdx ? (cellY + stepY) : maxIdx;
    const u8* const nearestTexel =
        addGuestOffset(layerBase, nearestY * rowStride + nearestX * xStride);
    const u16 flagBits = readLeU16(nearestTexel + 6u);
    if ((flagBits & kTileHoleFlagMask) != 0u) {
        writeF32(outHeight, zeroConst);
        writeF32(outNormal + 0x00u, zeroConst);
        writeF32(outNormal + 0x04u, oneConst);
        writeF32(outNormal + 0x08u, zeroConst);
        return 0xffffffffu;
    }

    const KsysUnit0369ed5cQuad quad =
        resolveTexQuad(layerBase, rowStride, xStride, texSize, cellX, cellY);
    const f32 scale65535 = maxU16F32();
    const f32 h00 = static_cast<f32>(static_cast<u32>(readLeU16(quad.topLeft))) / scale65535;
    const f32 h10 = static_cast<f32>(static_cast<u32>(readLeU16(quad.topRight))) / scale65535;
    const f32 h01 = static_cast<f32>(static_cast<u32>(readLeU16(quad.bottomLeft))) / scale65535;
    const f32 h11 = static_cast<f32>(static_cast<u32>(readLeU16(quad.bottomRight))) / scale65535;

    const f32 dx0 = h10 - h00;
    const f32 dx1 = h11 - h01;
    const f32 dy0 = h01 - h00;
    const f32 dy1 = h11 - h10;
    const f32 gradX = std::fmaf(dx1 - dx0, zeroConst, dx0);
    const f32 gradY = std::fmaf(dy1 - dy0, zeroConst, dy0);
    const f32 row0 = std::fmaf(dx0, fracX, h00);
    const f32 row1 = std::fmaf(dx1, fracX, h01);
    const f32 heightNorm = std::fmaf(row1 - row0, fracY, row0);

    const f32 heightSpan = maxHeight - minHeight;
    const f32 unscaledNx = negF32(gradX);
    const f32 unscaledNz = negF32(gradY);
    writeF32(outNormal + 0x04u, oneConst);
    const f32 normalY = oneConst / heightSpan;
    writeF32(outNormal + 0x00u, unscaledNx);
    writeF32(outNormal + 0x08u, unscaledNz);

    const f32 tileUnits =
        static_cast<f32>(static_cast<u32>(readU16(terrainTile + kTileWorldUnitsOffset)));
    const u8* const levelDesc =
        addGuestOffset(readPtr(terrainMgr + kMgrTableOffset), level * kMgrLevelStride);
    const f32 slopeScale = tileUnits / readF32(levelDesc + kMgrLevelScaleOffset);
    const f32 normalX = unscaledNx * slopeScale;
    const f32 normalZ = unscaledNz * slopeScale;

    f32 lenSq = std::fmaf(normalX, normalX, normalY * normalY);
    writeF32(outNormal + 0x04u, normalY);
    writeF32(outNormal + 0x08u, normalZ);
    lenSq = std::fmaf(normalZ, normalZ, lenSq);
    writeF32(outNormal + 0x00u, normalX);

    if (lenSq > zeroConst) {
        const f32 invLen = invSqrt(lenSq, threeF32(), halfConst);
        writeF32(outNormal + 0x00u, normalX * invLen);
        writeF32(outNormal + 0x04u, normalY * invLen);
        writeF32(outNormal + 0x08u, normalZ * invLen);
    }

    writeF32(outHeight, std::fmaf(maxHeight - minHeight, heightNorm, minHeight));
    return hit;
}

} // namespace ksys

BOTW_EXPORT(0x036976dc, &ksys::sampleTileMaterial036976dc);
BOTW_EXPORT(0x0369ae40, &ksys::sampleTileMaskAndColor0369ae40);
BOTW_EXPORT(0x0369d1f0, &ksys::sampleTileHeightAndNormal0369d1f0);
