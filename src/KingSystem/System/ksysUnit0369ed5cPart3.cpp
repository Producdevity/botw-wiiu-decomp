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

namespace detail_0369ed5c_part3 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kSampleTileUvAddr = 0x03695d78u;

constexpr u32 kOneConstAddr = 0x10304614u;
constexpr u32 kZeroConstAddr = 0x1030461cu;
constexpr u32 kMaxU16ConstAddr = 0x10304628u;
constexpr u32 kZeroDoubleConstAddr = 0x10304638u;
constexpr u32 kMaxU8ConstAddr = 0x10304648u;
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
constexpr u32 kTileRowStrideOffset = 0x0cu;
constexpr u32 kTileTexSizeOffset = 0x0eu;
constexpr u32 kTileBorderOffset = 0x10u;
constexpr u32 kTileSlotStride = 0x0cu;
constexpr u32 kTileLayerStride = 0x4cu;
constexpr u32 kTileLayerDataPtrOffset = 0xb4u;
constexpr u32 kTileXStrideOffset = 0x578u;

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
    return static_cast<u8*>(value);
}

inline void writeF32(u8* ptr, f32 value) {
    const botw::be<f32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u32 fctiwzToU32(f32 value) {
    if (std::isnan(value))
        return 0x80000000u;
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0)
        return 0x7fffffffu;
    if (wide <= -2147483648.0)
        return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(wide));
}

inline f32 fselF32(f32 cond, f32 geVal, f32 ltVal) { return (cond >= 0.0f) ? geVal : ltVal; }

inline f32 wrapUnit(f32 coord, f32 zeroConst, f32 oneConst) {
    if (coord < zeroConst)
        return coord + oneConst;
    if (coord > oneConst)
        return coord - oneConst;
    return coord;
}

inline void wrapAndFloor(f32 coord, f32 sizeF, f64 zeroDouble, f32 zeroConst, f32 oneConst,
                         u32& outIndex, f32& outFrac) {
    const f64 sizeD = static_cast<f64>(sizeF);
    f32 wrapped = coord;
    if (static_cast<f64>(coord) < zeroDouble) {
        if (static_cast<f64>(coord) > -sizeD)
            wrapped = coord + sizeF;
        else
            wrapped = zeroConst;
    } else {
        const f32 shifted = coord + oneConst;
        if (static_cast<f64>(shifted) > sizeD) {
            const f32 twiceSize = sizeF + sizeF;
            if (static_cast<f64>(coord) < static_cast<f64>(twiceSize))
                wrapped = coord - sizeF;
            else
                wrapped = sizeF - oneConst;
        }
    }

    u32 index = fctiwzToU32(wrapped);
    const f32 truncF = static_cast<f32>(static_cast<s32>(index));
    if (truncF != wrapped && wrapped < zeroConst)
        index -= 1u;
    const f32 floorF = static_cast<f32>(static_cast<s32>(index));
    outIndex = index;
    outFrac = wrapped - floorF;
}

inline TileQuad resolveTexQuad(const u8* basePtr, u32 rowStride, u32 xStride, u32 texDim, u32 cellX,
                               u32 cellY) {
    const u32 maxIdx = texDim - 1u;
    const u32 x0 = (cellX < maxIdx) ? cellX : maxIdx;
    const u32 y0 = (cellY < maxIdx) ? cellY : maxIdx;
    const u32 x1Candidate = cellX + 1u;
    const u32 y1Candidate = cellY + 1u;
    const u32 x1 = (x1Candidate < maxIdx) ? x1Candidate : maxIdx;
    const u32 y1 = (y1Candidate < maxIdx) ? y1Candidate : maxIdx;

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

inline f32 readNormU8(const u8* ptr, u32 byteOffset, f32 scale255) {
    return static_cast<f32>(static_cast<u32>(readU8(addGuestOffset(ptr, byteOffset)))) / scale255;
}

inline f32 readNormU16(const u8* ptr, u32 byteOffset, f32 scale65535) {
    return static_cast<f32>(static_cast<u32>(readLeU16(addGuestOffset(ptr, byteOffset)))) /
           scale65535;
}

inline u32 sampleTileUv(botw::be<u32>* localUv, botw::be<u32>* localLevel, u32 queryArg,
                        u8* terrainTile, u32 mgrArg, u32 extraArg) {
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

} // namespace detail_0369ed5c_part3

u32 sampleTileMaxHeight03696680(u8* outHeight, u32 queryArg, u8* terrainTile, u32 mgrArg,
                                u32 extraArg, u32 layerIndex, f32 minHeight, f32 maxHeight) {
    using namespace detail_0369ed5c_part3;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    initDefaultUv(*localUv);

    const u32 hit = sampleTileUv(localUv.ptr()->data(), localLevel.ptr(), queryArg, terrainTile,
                                 mgrArg, extraArg);
    if (hit == 0u)
        return 0u;

    const u8* tileData = readPtr(addGuestOffset(terrainTile, kTileDataOffset));
    const u32 slotOffset = layerIndex * kTileSlotStride;
    const f32 border = readF32(addGuestOffset(tileData, slotOffset + kTileBorderOffset));
    const f32 zero = zeroF32();
    const f32 one = oneF32();
    const f64 zeroD = zeroF64();

    const f32 uvX =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[0])) - border, zero, one);
    const f32 uvY =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[1])) - border, zero, one);

    const u32 texSize =
        static_cast<u32>(readU16(addGuestOffset(tileData, slotOffset + kTileTexSizeOffset)));
    const f32 texSizeF = static_cast<f32>(texSize);

    u32 cellX = 0u;
    u32 cellY = 0u;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    wrapAndFloor(uvX * texSizeF, texSizeF, zeroD, zero, one, cellX, fracX);
    wrapAndFloor(uvY * texSizeF, texSizeF, zeroD, zero, one, cellY, fracY);

    const u32 level = static_cast<u32>(*localLevel);
    const u32 texDim =
        static_cast<u32>(readU16(addGuestOffset(tileData, slotOffset + kTileTexSizeOffset)));
    const u32 rowStride =
        static_cast<u32>(readU16(addGuestOffset(tileData, slotOffset + kTileRowStrideOffset)));
    const u32 xStride = readU32(addGuestOffset(tileData, kTileXStrideOffset));
    const u8* layerBase = readPtr(addGuestOffset(
        tileData, kTileLayerDataPtrOffset + level * kTileLayerStride + layerIndex * 4u));

    const TileQuad quad = resolveTexQuad(layerBase, rowStride, xStride, texDim, cellX, cellY);
    const f32 scale65535 = maxU16F32();
    const f32 h00 = readNormU16(quad.topLeft, 0u, scale65535);
    const f32 h10 = readNormU16(quad.topRight, 0u, scale65535);
    const f32 h01 = readNormU16(quad.bottomLeft, 0u, scale65535);
    const f32 h11 = readNormU16(quad.bottomRight, 0u, scale65535);

    const f32 maxBot = fselF32(h11 - h01, h11, h01);
    const f32 maxTop = fselF32(h10 - h00, h10, h00);
    const f32 maxAll = fselF32(maxBot - maxTop, maxBot, maxTop);
    writeF32(outHeight, std::fmaf(maxHeight - minHeight, maxAll, minHeight));
    return hit;
}

u32 sampleTileMaskU803698ed0(u8* outVal, u32 queryArg, u8* terrainTile, u32 mgrArg) {
    using namespace detail_0369ed5c_part3;

    botw::GuestLocal<std::array<botw::be<u32>, 2>> localUv;
    botw::GuestLocal<botw::be<u32>> localLevel(0u);
    initDefaultUv(*localUv);

    const u32 hit = sampleTileUv(localUv.ptr()->data(), localLevel.ptr(), queryArg, terrainTile,
                                 mgrArg, 0xffffffffu);
    if (hit == 0u)
        return 0u;

    const u8* tileData = readPtr(addGuestOffset(terrainTile, kTileDataOffset));
    const f32 border = readF32(addGuestOffset(tileData, kTileBorderOffset));
    const f32 zero = zeroF32();
    const f32 one = oneF32();
    const f64 zeroD = zeroF64();

    const f32 uvX =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[0])) - border, zero, one);
    const f32 uvY =
        wrapUnit(std::bit_cast<f32>(static_cast<u32>((*localUv)[1])) - border, zero, one);

    const u32 texSize = static_cast<u32>(readU16(addGuestOffset(tileData, kTileTexSizeOffset)));
    const f32 texSizeF = static_cast<f32>(texSize);

    u32 cellX = 0u;
    u32 cellY = 0u;
    f32 fracX = 0.0f;
    f32 fracY = 0.0f;
    wrapAndFloor(uvX * texSizeF, texSizeF, zeroD, zero, one, cellX, fracX);
    wrapAndFloor(uvY * texSizeF, texSizeF, zeroD, zero, one, cellY, fracY);

    const u32 level = static_cast<u32>(*localLevel);
    const u32 texDim = static_cast<u32>(readU16(addGuestOffset(tileData, kTileTexSizeOffset)));
    const u32 rowStride = static_cast<u32>(readU16(addGuestOffset(tileData, kTileRowStrideOffset)));
    const u32 xStride = readU32(addGuestOffset(tileData, kTileXStrideOffset));
    const u8* layerBase =
        readPtr(addGuestOffset(tileData, kTileLayerDataPtrOffset + level * kTileLayerStride));

    const TileQuad quad = resolveTexQuad(layerBase, rowStride, xStride, texDim, cellX, cellY);
    const f32 scale255 = maxU8F32();
    const f32 v00 = readNormU8(quad.topLeft, 0u, scale255);
    const f32 v10 = readNormU8(quad.topRight, 0u, scale255);
    const f32 v01 = readNormU8(quad.bottomLeft, 0u, scale255);
    const f32 v11 = readNormU8(quad.bottomRight, 0u, scale255);

    writeF32(outVal, bilerp(v00, v10, v01, v11, fracX, fracY));
    return hit;
}

BOTW_EXPORT(0x03696680, &sampleTileMaxHeight03696680);
BOTW_EXPORT(0x03698ed0, &sampleTileMaskU803698ed0);

} // namespace ksys
