#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace detail_0369ed5cp2 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kSampleTileUvAddr = 0x03695d78u;

constexpr u32 kOneConstAddr = 0x10304614u;
constexpr u32 kZeroConstAddr = 0x1030461cu;
constexpr u32 kHalfConstAddr = 0x10304620u;
constexpr u32 kThreeConstAddr = 0x10304624u;
constexpr u32 kMaxU16ConstAddr = 0x10304628u;
constexpr u32 kZeroDoubleConstAddr = 0x10304638u;
constexpr u32 kMaxU8ConstAddr = 0x10304648u;
constexpr u32 kSlopeDeadzoneConstAddr = 0x1030464cu;
constexpr u32 kDefaultUvGlobalAddr = 0x10549db0u;

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}
#endif

constexpr u32 kTileDataOffset = 0x450u;
constexpr u32 kTileWorldUnitsOffset = 0x0au;
constexpr u32 kTileRowStrideOffset = 0x0cu;
constexpr u32 kTileTexSizeOffset = 0x0eu;
constexpr u32 kTileBorderOffset = 0x10u;
constexpr u32 kTileSlotStride = 0x0cu;
constexpr u32 kTileLayerStride = 0x4cu;
constexpr u32 kTileLayerDataPtrOffset = 0xb4u;
constexpr u32 kTileXStrideOffset = 0x578u;
constexpr u32 kMgrTableOffset = 0x04u;
constexpr u32 kMgrLevelStride = 0x460u;
constexpr u32 kMgrLevelScaleOffset = 0x18u;
constexpr u16 kTileHoleFlagMask = 0x80u;

struct TileQuad {
    const u8* topLeft;
    const u8* topRight;
    const u8* bottomLeft;
    const u8* bottomRight;
};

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

inline f32 slopeDeadzoneF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kSlopeDeadzoneConstAddr);
#else
    return 1.0f / 65535.0f;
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
    return static_cast<u8*>(value);
}

inline void writeF32(u8* ptr, f32 value) {
    const botw::be<f32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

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
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 estSq = static_cast<f32>(est * est);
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
        if (static_cast<f64>(coord) > -sizeD) {
            wrapped = coord + sizeF;
        } else {
            wrapped = zeroConst;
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

inline TileQuad resolveTexQuad(const u8* basePtr, u32 rowStride, u32 xStride, u32 texDim, u32 cellX,
                               u32 cellY) {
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

inline f32 bilerp(f32 v00, f32 v10, f32 v01, f32 v11, f32 fracX, f32 fracY) {
    const f32 row0 = std::fmaf(v10 - v00, fracX, v00);
    const f32 row1 = std::fmaf(v11 - v01, fracX, v01);
    return std::fmaf(row1 - row0, fracY, row0);
}

inline f32 readNormU16(const u8* ptr, u32 byteOffset, f32 scale65535) {
    return static_cast<f32>(static_cast<u32>(readLeU16(ptr + byteOffset))) / scale65535;
}

inline f32 readNormU8(const u8* ptr, u32 byteOffset, f32 scale255) {
    return static_cast<f32>(static_cast<u32>(readU8(ptr + byteOffset))) / scale255;
}

template <typename MgrArg>
inline u32 sampleTileUv(botw::be<u32>* localUv, botw::be<u32>* localLevel, u32 queryArg,
                        u8* terrainTile, MgrArg mgrArg, u32 extraArg) {
#if BOTW_GUEST_LAYOUT
    return callU32(kSampleTileUvAddr, localUv, localLevel, queryArg, terrainTile, mgrArg, extraArg);
#else
    (void)localUv;
    (void)localLevel;
    (void)queryArg;
    (void)terrainTile;
    (void)mgrArg;
    (void)extraArg;
    return 0u;
#endif
}

inline TileQuad resolveTileLayerQuad(const std::array<botw::be<u32>, 2>& localUv, u32 level,
                                     u32 layerIndex, const u8* tileData, f64 zeroDouble,
                                     f32 zeroConst, f32 oneConst, u32& outCellX, u32& outCellY,
                                     u32& outTexSize, u32& outRowStride, u32& outXStride,
                                     const u8*& outLayerBase, f32& outFracX, f32& outFracY) {
    const u32 slotOffset = layerIndex * kTileSlotStride;
    const f32 border = readF32(addGuestOffset(tileData, slotOffset + kTileBorderOffset));
    const f32 uvX =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>(localUv[0])) - border, zeroConst, oneConst);
    const f32 uvY =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>(localUv[1])) - border, zeroConst, oneConst);
    const u32 texSize =
        static_cast<u32>(readU16(addGuestOffset(tileData, slotOffset + kTileTexSizeOffset)));
    const f32 texSizeF = static_cast<f32>(texSize);

    u32 cellX = 0u;
    u32 cellY = 0u;
    wrapAndFloor(uvX * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellX, outFracX);
    wrapAndFloor(uvY * texSizeF, texSizeF, zeroDouble, zeroConst, oneConst, cellY, outFracY);

    const u32 rowStride =
        static_cast<u32>(readU16(addGuestOffset(tileData, slotOffset + kTileRowStrideOffset)));
    const u32 xStride = readU32(tileData + kTileXStrideOffset);
    const u8* const layerBase = readPtr(addGuestOffset(
        tileData, kTileLayerDataPtrOffset + level * kTileLayerStride + layerIndex * 4u));

    outCellX = cellX;
    outCellY = cellY;
    outTexSize = texSize;
    outRowStride = rowStride;
    outXStride = xStride;
    outLayerBase = layerBase;
    return resolveTexQuad(layerBase, rowStride, xStride, texSize, cellX, cellY);
}

} // namespace detail_0369ed5cp2

namespace ksys {

u32 sampleTileChannel03695ed4(u8* outHeight, u32 queryArg, u8* terrainTile, u32 mgrArg,
                              u32 extraArg, u32 layerIndex, f32 minHeight, f32 maxHeight) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    detail_0369ed5cp2::initDefaultUv(*localUv);

    const u32 hit = detail_0369ed5cp2::sampleTileUv(localUv.ptr()->data(), localLevel.ptr(),
                                                    queryArg, terrainTile, mgrArg, extraArg);
    if (hit == 0u) {
        return 0u;
    }

    const u8* const tileData =
        detail_0369ed5cp2::readPtr(terrainTile + detail_0369ed5cp2::kTileDataOffset);
    u32 cellX = 0u;
    u32 cellY = 0u;
    u32 texSize = 0u;
    u32 rowStride = 0u;
    u32 xStride = 0u;
    const u8* layerBase = nullptr;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const detail_0369ed5cp2::TileQuad quad = detail_0369ed5cp2::resolveTileLayerQuad(
        *localUv, static_cast<u32>(*localLevel), layerIndex, tileData, detail_0369ed5cp2::zeroF64(),
        detail_0369ed5cp2::zeroF32(), detail_0369ed5cp2::oneF32(), cellX, cellY, texSize, rowStride,
        xStride, layerBase, fracX, fracY);

    const f32 scale65535 = detail_0369ed5cp2::maxU16F32();
    const f32 h00 = detail_0369ed5cp2::readNormU16(quad.topLeft, 0u, scale65535);
    const f32 h10 = detail_0369ed5cp2::readNormU16(quad.topRight, 0u, scale65535);
    const f32 h01 = detail_0369ed5cp2::readNormU16(quad.bottomLeft, 0u, scale65535);
    const f32 h11 = detail_0369ed5cp2::readNormU16(quad.bottomRight, 0u, scale65535);
    const f32 heightNorm = detail_0369ed5cp2::bilerp(h00, h10, h01, h11, fracX, fracY);
    detail_0369ed5cp2::writeF32(outHeight, std::fmaf(maxHeight - minHeight, heightNorm, minHeight));
    return hit;
}

u32 sampleTileHeightAndNormalLayer03696e08(u8* outHeight, u8* outNormal, u32 queryArg,
                                           u8* terrainTile, u8* terrainMgr, u32 extraArg,
                                           u32 layerIndex, f32 minHeight, f32 maxHeight) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    detail_0369ed5cp2::initDefaultUv(*localUv);

    const u32 hit = detail_0369ed5cp2::sampleTileUv(localUv.ptr()->data(), localLevel.ptr(),
                                                    queryArg, terrainTile, terrainMgr, extraArg);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = detail_0369ed5cp2::zeroF32();
    const f32 oneConst = detail_0369ed5cp2::oneF32();
    const f32 halfConst = detail_0369ed5cp2::halfF32();

    const u8* const tileData =
        detail_0369ed5cp2::readPtr(terrainTile + detail_0369ed5cp2::kTileDataOffset);
    const u32 level = static_cast<u32>(*localLevel);
    u32 cellX = 0u;
    u32 cellY = 0u;
    u32 texSize = 0u;
    u32 rowStride = 0u;
    u32 xStride = 0u;
    const u8* layerBase = nullptr;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const detail_0369ed5cp2::TileQuad quad = detail_0369ed5cp2::resolveTileLayerQuad(
        *localUv, level, layerIndex, tileData, detail_0369ed5cp2::zeroF64(), zeroConst, oneConst,
        cellX, cellY, texSize, rowStride, xStride, layerBase, fracX, fracY);

    const f32 scale65535 = detail_0369ed5cp2::maxU16F32();
    const f32 h00 = detail_0369ed5cp2::readNormU16(quad.topLeft, 0u, scale65535);
    const f32 h10 = detail_0369ed5cp2::readNormU16(quad.topRight, 0u, scale65535);
    const f32 h01 = detail_0369ed5cp2::readNormU16(quad.bottomLeft, 0u, scale65535);
    const f32 h11 = detail_0369ed5cp2::readNormU16(quad.bottomRight, 0u, scale65535);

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
    const f32 unscaledNx = detail_0369ed5cp2::negF32(gradX);
    const f32 unscaledNz = detail_0369ed5cp2::negF32(gradY);
    detail_0369ed5cp2::writeF32(outNormal + 0x04u, oneConst);
    const f32 normalY = oneConst / heightSpan;
    detail_0369ed5cp2::writeF32(outNormal + 0x00u, unscaledNx);
    detail_0369ed5cp2::writeF32(outNormal + 0x08u, unscaledNz);

    const f32 tileUnits = static_cast<f32>(static_cast<u32>(
        detail_0369ed5cp2::readU16(terrainTile + detail_0369ed5cp2::kTileWorldUnitsOffset)));
    const u8* const levelDesc = detail_0369ed5cp2::addGuestOffset(
        detail_0369ed5cp2::readPtr(terrainMgr + detail_0369ed5cp2::kMgrTableOffset),
        level * detail_0369ed5cp2::kMgrLevelStride);
    const f32 slopeScale =
        tileUnits / detail_0369ed5cp2::readF32(levelDesc + detail_0369ed5cp2::kMgrLevelScaleOffset);
    const f32 normalX = unscaledNx * slopeScale;
    const f32 normalZ = unscaledNz * slopeScale;

    f32 lenSq = std::fmaf(normalX, normalX, normalY * normalY);
    detail_0369ed5cp2::writeF32(outNormal + 0x04u, normalY);
    detail_0369ed5cp2::writeF32(outNormal + 0x08u, normalZ);
    lenSq = std::fmaf(normalZ, normalZ, lenSq);
    detail_0369ed5cp2::writeF32(outNormal + 0x00u, normalX);

    if (lenSq > zeroConst) {
        const f32 invLen =
            detail_0369ed5cp2::invSqrt(lenSq, detail_0369ed5cp2::threeF32(), halfConst);
        detail_0369ed5cp2::writeF32(outNormal + 0x08u, normalZ * invLen);
        detail_0369ed5cp2::writeF32(outNormal + 0x00u, normalX * invLen);
        detail_0369ed5cp2::writeF32(outNormal + 0x04u, normalY * invLen);
    }

    detail_0369ed5cp2::writeF32(outHeight, std::fmaf(maxHeight - minHeight, heightNorm, minHeight));
    return hit;
}

u32 sampleTileColor03699d0c(u8* outColor, u32 queryArg, u8* terrainTile, u32 mgrArg) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    detail_0369ed5cp2::initDefaultUv(*localUv);

    const u32 hit = detail_0369ed5cp2::sampleTileUv(localUv.ptr()->data(), localLevel.ptr(),
                                                    queryArg, terrainTile, mgrArg, 0xffffffffu);
    if (hit == 0u) {
        return 0u;
    }

    const f32 oneConst = detail_0369ed5cp2::oneF32();
    const f32 scale255 = detail_0369ed5cp2::maxU8F32();

    const u8* const tileData =
        detail_0369ed5cp2::readPtr(terrainTile + detail_0369ed5cp2::kTileDataOffset);
    u32 cellX = 0u;
    u32 cellY = 0u;
    u32 texSize = 0u;
    u32 rowStride = 0u;
    u32 xStride = 0u;
    const u8* layerBase = nullptr;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const detail_0369ed5cp2::TileQuad quad = detail_0369ed5cp2::resolveTileLayerQuad(
        *localUv, static_cast<u32>(*localLevel), 0u, tileData, detail_0369ed5cp2::zeroF64(),
        detail_0369ed5cp2::zeroF32(), oneConst, cellX, cellY, texSize, rowStride, xStride,
        layerBase, fracX, fracY);

    const f32 c1_00 = detail_0369ed5cp2::readNormU8(quad.topLeft, 1u, scale255);
    const f32 c1_10 = detail_0369ed5cp2::readNormU8(quad.topRight, 1u, scale255);
    const f32 c1_01 = detail_0369ed5cp2::readNormU8(quad.bottomLeft, 1u, scale255);
    const f32 c1_11 = detail_0369ed5cp2::readNormU8(quad.bottomRight, 1u, scale255);

    const f32 c2_00 = detail_0369ed5cp2::readNormU8(quad.topLeft, 2u, scale255);
    const f32 c2_10 = detail_0369ed5cp2::readNormU8(quad.topRight, 2u, scale255);
    const f32 c2_01 = detail_0369ed5cp2::readNormU8(quad.bottomLeft, 2u, scale255);
    const f32 c2_11 = detail_0369ed5cp2::readNormU8(quad.bottomRight, 2u, scale255);

    const f32 c3_00 = detail_0369ed5cp2::readNormU8(quad.topLeft, 3u, scale255);
    const f32 c3_10 = detail_0369ed5cp2::readNormU8(quad.topRight, 3u, scale255);
    const f32 c3_01 = detail_0369ed5cp2::readNormU8(quad.bottomLeft, 3u, scale255);
    const f32 c3_11 = detail_0369ed5cp2::readNormU8(quad.bottomRight, 3u, scale255);

    detail_0369ed5cp2::writeF32(
        outColor + 0x00u, detail_0369ed5cp2::bilerp(c1_00, c1_10, c1_01, c1_11, fracX, fracY));
    detail_0369ed5cp2::writeF32(
        outColor + 0x04u, detail_0369ed5cp2::bilerp(c2_00, c2_10, c2_01, c2_11, fracX, fracY));
    detail_0369ed5cp2::writeF32(
        outColor + 0x08u, detail_0369ed5cp2::bilerp(c3_00, c3_10, c3_01, c3_11, fracX, fracY));
    detail_0369ed5cp2::writeF32(outColor + 0x0cu, oneConst);
    return hit;
}

u32 sampleTileHeight0369c990(u8* outHeight, u32 queryArg, u8* terrainTile, u32 mgrArg,
                             f32 minHeight, f32 maxHeight) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    detail_0369ed5cp2::initDefaultUv(*localUv);

    const u32 hit = detail_0369ed5cp2::sampleTileUv(localUv.ptr()->data(), localLevel.ptr(),
                                                    queryArg, terrainTile, mgrArg, 0xffffffffu);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = detail_0369ed5cp2::zeroF32();
    const f32 oneConst = detail_0369ed5cp2::oneF32();
    const f32 halfConst = detail_0369ed5cp2::halfF32();

    const u8* const tileData =
        detail_0369ed5cp2::readPtr(terrainTile + detail_0369ed5cp2::kTileDataOffset);
    u32 cellX = 0u;
    u32 cellY = 0u;
    u32 texSize = 0u;
    u32 rowStride = 0u;
    u32 xStride = 0u;
    const u8* layerBase = nullptr;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const detail_0369ed5cp2::TileQuad quad = detail_0369ed5cp2::resolveTileLayerQuad(
        *localUv, static_cast<u32>(*localLevel), 0u, tileData, detail_0369ed5cp2::zeroF64(),
        zeroConst, oneConst, cellX, cellY, texSize, rowStride, xStride, layerBase, fracX, fracY);

    const u32 maxIdx = texSize - 1u;
    const u32 stepX = fracX < halfConst ? 0u : 1u;
    const u32 stepY = fracY < halfConst ? 0u : 1u;
    const u32 nearestX = (cellX + stepX) < maxIdx ? (cellX + stepX) : maxIdx;
    const u32 nearestY = (cellY + stepY) < maxIdx ? (cellY + stepY) : maxIdx;
    const u8* const nearestTexel =
        detail_0369ed5cp2::addGuestOffset(layerBase, nearestY * rowStride + nearestX * xStride);
    const u16 flagBits = detail_0369ed5cp2::readLeU16(nearestTexel + 6u);
    if ((flagBits & detail_0369ed5cp2::kTileHoleFlagMask) != 0u) {
        detail_0369ed5cp2::writeF32(outHeight, zeroConst);
        return 0xffffffffu;
    }

    const f32 scale65535 = detail_0369ed5cp2::maxU16F32();
    const f32 h00 = detail_0369ed5cp2::readNormU16(quad.topLeft, 0u, scale65535);
    const f32 h10 = detail_0369ed5cp2::readNormU16(quad.topRight, 0u, scale65535);
    const f32 h01 = detail_0369ed5cp2::readNormU16(quad.bottomLeft, 0u, scale65535);
    const f32 h11 = detail_0369ed5cp2::readNormU16(quad.bottomRight, 0u, scale65535);
    const f32 heightNorm = detail_0369ed5cp2::bilerp(h00, h10, h01, h11, fracX, fracY);
    detail_0369ed5cp2::writeF32(outHeight, std::fmaf(maxHeight - minHeight, heightNorm, minHeight));
    return hit;
}

u32 sampleTileVec20369db48(u8* outVec2, u32 queryArg, u8* terrainTile, u32 mgrArg, f32 scale) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    detail_0369ed5cp2::initDefaultUv(*localUv);

    const u32 hit = detail_0369ed5cp2::sampleTileUv(localUv.ptr()->data(), localLevel.ptr(),
                                                    queryArg, terrainTile, mgrArg, 0xffffffffu);
    if (hit == 0u) {
        return 0u;
    }

    const f32 zeroConst = detail_0369ed5cp2::zeroF32();
    const f32 oneConst = detail_0369ed5cp2::oneF32();
    const f32 scale65535 = detail_0369ed5cp2::maxU16F32();

    const u8* const tileData =
        detail_0369ed5cp2::readPtr(terrainTile + detail_0369ed5cp2::kTileDataOffset);
    u32 cellX = 0u;
    u32 cellY = 0u;
    u32 texSize = 0u;
    u32 rowStride = 0u;
    u32 xStride = 0u;
    const u8* layerBase = nullptr;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    const detail_0369ed5cp2::TileQuad quad = detail_0369ed5cp2::resolveTileLayerQuad(
        *localUv, static_cast<u32>(*localLevel), 0u, tileData, detail_0369ed5cp2::zeroF64(),
        zeroConst, oneConst, cellX, cellY, texSize, rowStride, xStride, layerBase, fracX, fracY);

    const f32 x00 = detail_0369ed5cp2::readNormU16(quad.topLeft, 2u, scale65535);
    const f32 x10 = detail_0369ed5cp2::readNormU16(quad.topRight, 2u, scale65535);
    const f32 x01 = detail_0369ed5cp2::readNormU16(quad.bottomLeft, 2u, scale65535);
    const f32 x11 = detail_0369ed5cp2::readNormU16(quad.bottomRight, 2u, scale65535);

    const f32 y00 = detail_0369ed5cp2::readNormU16(quad.topLeft, 4u, scale65535);
    const f32 y10 = detail_0369ed5cp2::readNormU16(quad.topRight, 4u, scale65535);
    const f32 y01 = detail_0369ed5cp2::readNormU16(quad.bottomLeft, 4u, scale65535);
    const f32 y11 = detail_0369ed5cp2::readNormU16(quad.bottomRight, 4u, scale65535);

    const f32 rawX = detail_0369ed5cp2::bilerp(x00, x10, x01, x11, fracX, fracY);
    const f32 rawY = detail_0369ed5cp2::bilerp(y00, y10, y01, y11, fracX, fracY);

    f32 vecX = (rawX + rawX) - oneConst;
    f32 vecY = (rawY + rawY) - oneConst;
    const f32 deadzone = detail_0369ed5cp2::slopeDeadzoneF32();
    if (std::fabs(vecX) < deadzone) {
        vecX = zeroConst;
    }
    if (std::fabs(vecY) < deadzone) {
        vecY = zeroConst;
    }

    detail_0369ed5cp2::writeF32(outVec2 + 0x00u, vecX * scale);
    detail_0369ed5cp2::writeF32(outVec2 + 0x04u, vecY * scale);
    return hit;
}

} // namespace ksys

BOTW_EXPORT(0x03695ed4, &ksys::sampleTileChannel03695ed4);
BOTW_EXPORT(0x03696e08, &ksys::sampleTileHeightAndNormalLayer03696e08);
BOTW_EXPORT(0x03699d0c, &ksys::sampleTileColor03699d0c);
BOTW_EXPORT(0x0369c990, &ksys::sampleTileHeight0369c990);
BOTW_EXPORT(0x0369db48, &ksys::sampleTileVec20369db48);
