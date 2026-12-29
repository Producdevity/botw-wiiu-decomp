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

#if BOTW_GUEST_LAYOUT
namespace detail_03692c04p2 {

constexpr u32 kDispatchTileDrawAddr = 0x0367c0dcu;
constexpr u32 kMovePendingHandleAAddr = 0x03688320u;
constexpr u32 kReadFieldU32At14Addr = 0x03693c24u;
constexpr u32 kReadFieldU32At10Addr = 0x03693c94u;
constexpr u32 kConvertS64ToF64Addr = 0x04211484u;
constexpr u32 kConvertF64ToU64Addr = 0x04211720u;

constexpr u32 kZeroConstAddr = 0x10303e78u;
constexpr u32 kOneConstAddr = 0x10303e7cu;
constexpr u32 kAltConstAddr = 0x10303e80u;
constexpr u32 kHalfConstAddr = 0x10303e84u;
constexpr u32 kUnsignedBiasConstAddr = 0x10303e88u;
constexpr u32 kSignedBiasConstAddr = 0x10303e90u;
constexpr u32 kPendingKeyAAddr = 0x10303fccu;
constexpr u32 kBaseMinConstAddr = 0x10304034u;
constexpr u32 kBaseMaxConstAddr = 0x10304038u;
constexpr u32 kTickScaleAAddr = 0x10304040u;
constexpr u32 kQuantScaleConstAddr = 0x10304048u;
constexpr u32 kCoordScaleConstAddr = 0x1030404cu;
constexpr u32 kCellThreshConstAddr = 0x10304054u;
constexpr u32 kSysMgrGlobalAddr = 0x1047bf14u;
constexpr u32 kSystemTickGlobalAddr = 0x1054ab18u;

struct WrappedTileDrawReq {
    botw::be<u32> tileAddr;
    botw::be<u32> field04;
    botw::be<u32> field08;
    u8 field0c;
    u8 field0d;
    u8 pad0e[2];
    botw::be<u32> selfField08;
    botw::be<u32> layerOrTex;
    botw::be<u32> callbackFlag;
    botw::be<f32> x0;
    botw::be<f32> y0;
    botw::be<f32> x1;
    botw::be<f32> y1;
    botw::be<u32> wrapOffXBits;
    botw::be<u32> wrapOffYBits;
    botw::be<u32> handle;
};
BOTW_CHECK_SIZE(WrappedTileDrawReq, 0x38);
BOTW_CHECK_OFFSET(WrappedTileDrawReq, field0c, 0x0c);
BOTW_CHECK_OFFSET(WrappedTileDrawReq, selfField08, 0x10);
BOTW_CHECK_OFFSET(WrappedTileDrawReq, x0, 0x1c);
BOTW_CHECK_OFFSET(WrappedTileDrawReq, wrapOffXBits, 0x2c);
BOTW_CHECK_OFFSET(WrappedTileDrawReq, handle, 0x34);

struct TileNodeRef {
    botw::be<u32> nodeAddr;
    botw::be<u32> posXBits;
    botw::be<u32> posYBits;
    botw::be<f32> refScale;
};
BOTW_CHECK_SIZE(TileNodeRef, 0x10);

struct PendingHandlePair {
    botw::gptr<u8> entry;
    u8 dirty;
    u8 pad[3];
};
BOTW_CHECK_SIZE(PendingHandlePair, 8);
BOTW_CHECK_OFFSET(PendingHandlePair, dirty, 4);

struct LayerPair {
    botw::be<u32> key;
    botw::gptr<u8> layer;
};
BOTW_CHECK_SIZE(LayerPair, 8);
BOTW_CHECK_OFFSET(LayerPair, layer, 4);

struct TileCallbackCtx {
    botw::gptr<u8> context;
    botw::gptr<u8> layer;
    botw::be<u32> key;
    u8 tileIdx;
    u8 gridSide;
    u8 flag;
    u8 pad;
};
BOTW_CHECK_SIZE(TileCallbackCtx, 0x10);
BOTW_CHECK_OFFSET(TileCallbackCtx, key, 0x08);
BOTW_CHECK_OFFSET(TileCallbackCtx, tileIdx, 0x0c);
BOTW_CHECK_OFFSET(TileCallbackCtx, gridSide, 0x0d);
BOTW_CHECK_OFFSET(TileCallbackCtx, flag, 0x0e);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

inline s64 readGuestS64(u32 addr) {
    return static_cast<s64>(*botw::guest_to_host<botw::be<s64>>(addr));
}

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* readGuestPtr(u32 addr) {
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline u32 toGuestAddr(const void* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8* addGuestSignedOffset(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline s16 readS16(const u8* ptr) {
    botw::be<s16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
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

inline void writeS16(u8* ptr, s16 val) {
    const botw::be<s16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU64(u8* ptr, u64 val) {
    const botw::be<u64> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

inline u32 shlPowerPc32(u32 value, u32 shiftAmount) {
    const u32 masked = shiftAmount & 0x3fu;
    return (masked < 32u) ? (value << masked) : 0u;
}

inline s32 ppcFctiwz(f64 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (value <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

inline f32 signedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

inline f32 unsignedWordToFloat(u32 word, f64 biasDouble) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(word);
    return static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
}

inline s16 clampToS16(s32 value) {
    if (value < -32768) {
        return static_cast<s16>(-32768);
    }
    if (value > 32767) {
        return static_cast<s16>(32767);
    }
    return static_cast<s16>(value);
}

inline f32 s16ToFloat(s16 value, f64 signedBias, f32 coordScale) {
    return signedWordToFloat(static_cast<u32>(static_cast<s32>(value)), signedBias) * coordScale;
}

inline s16 floatToS16(f32 value, f32 quantScale) {
    return clampToS16(ppcFctiwz(static_cast<f64>(value * quantScale)));
}

inline void mergeTileInterval(u8* dst, const u8* src, f64 signedBias, f32 coordScale,
                              f32 quantScale) {
    const f32 dstLo = s16ToFloat(readS16(dst + 0x00u), signedBias, coordScale);
    const f32 dstHi = s16ToFloat(readS16(dst + 0x02u), signedBias, coordScale);
    if (dstLo < dstHi) {
        const f32 srcLo = s16ToFloat(readS16(src + 0x00u), signedBias, coordScale);
        const f32 srcHi = s16ToFloat(readS16(src + 0x02u), signedBias, coordScale);
        if (srcLo < srcHi) {
            if (srcLo < dstLo) {
                writeS16(dst + 0x00u, floatToS16(srcLo, quantScale));
            }
            const f32 curDstHi = s16ToFloat(readS16(dst + 0x02u), signedBias, coordScale);
            const f32 curSrcHi = s16ToFloat(readS16(src + 0x02u), signedBias, coordScale);
            if (curSrcHi > curDstHi) {
                writeS16(dst + 0x02u, floatToS16(curSrcHi, quantScale));
            }
        }
    } else {
        writeU16(dst + 0x00u, readU16(src + 0x00u));
        writeU16(dst + 0x02u, readU16(src + 0x02u));
    }
}

inline void clampTileInterval(u8* dst, const u8* limit, f64 signedBias, f32 coordScale,
                              f32 quantScale) {
    const f32 limitLo = s16ToFloat(readS16(limit + 0x00u), signedBias, coordScale);
    const f32 limitHi = s16ToFloat(readS16(limit + 0x02u), signedBias, coordScale);
    if (!(limitLo < limitHi)) {
        return;
    }
    const f32 dstLo = s16ToFloat(readS16(dst + 0x00u), signedBias, coordScale);
    const f32 dstHi = s16ToFloat(readS16(dst + 0x02u), signedBias, coordScale);
    if (!(dstLo < dstHi)) {
        return;
    }
    const f32 curLimitLo = s16ToFloat(readS16(limit + 0x00u), signedBias, coordScale);
    if (dstLo < curLimitLo) {
        writeS16(dst + 0x00u, floatToS16(curLimitLo, quantScale));
    }
    const f32 curDstHi = s16ToFloat(readS16(dst + 0x02u), signedBias, coordScale);
    const f32 curLimitHi = s16ToFloat(readS16(limit + 0x02u), signedBias, coordScale);
    if (curDstHi > curLimitHi) {
        writeS16(dst + 0x02u, floatToS16(curLimitHi, quantScale));
    }
}

inline u32 splitWrappedRange(f32 lo, f32 hi, f32 zeroConst, f32 oneConst, f32 quantScale,
                             std::array<s16, 4>& outRanges) {
    if (lo < zeroConst && zeroConst < hi) {
        outRanges[0] = floatToS16(lo + oneConst, quantScale);
        outRanges[1] = 8192;
        outRanges[2] = 0;
        outRanges[3] = floatToS16(hi, quantScale);
        return 2u;
    }
    if (lo < oneConst && oneConst < hi) {
        outRanges[0] = floatToS16(lo, quantScale);
        outRanges[1] = 8192;
        outRanges[2] = 0;
        outRanges[3] = floatToS16(hi - oneConst, quantScale);
        return 2u;
    }
    outRanges[0] = floatToS16(lo, quantScale);
    outRanges[1] = floatToS16(hi, quantScale);
    return 1u;
}

inline u8* lookupNodeSlot(u8* node, const u8* query) {
    const u16 queryType = readU16(query + 0x00u);
    switch (queryType) {
    case 0u: {
        const u32 addr = toGuestAddr(node) + 0x2cu;
        return addr != 0u ? addGuestOffset(node, 0x2cu) : nullptr;
    }
    case 1u: {
        const u32 addr = toGuestAddr(node) + 0x40u;
        return addr != 0u ? addGuestOffset(node, 0x40u) : nullptr;
    }
    case 2u: {
        const u16 subId = readU16(query + 0x02u);
        u8* const head = addGuestOffset(node, 0x58u);
        for (u8* it = readPtr(node + 0x5cu); it != head; it = readPtr(it + 0x04u)) {
            u8* const item = readPtr(it + 0x08u);
            u8* const entry = callPtr(kReadFieldU32At14Addr, item);
            if (static_cast<u32>(readU16(readPtr(entry + 0x04u))) == static_cast<u32>(subId)) {
                return callPtr(kReadFieldU32At10Addr, item);
            }
        }
        return callPtr(kReadFieldU32At10Addr, static_cast<u8*>(nullptr));
    }
    case 3u: {
        const u16 subId = readU16(query + 0x02u);
        u8* const head = addGuestOffset(node, 0x64u);
        for (u8* it = readPtr(node + 0x68u); it != head; it = readPtr(it + 0x04u)) {
            u8* const item = readPtr(it + 0x08u);
            if (static_cast<u32>(readU8(item + 0x25u)) == static_cast<u32>(subId)) {
                return item;
            }
        }
        return nullptr;
    }
    default:
        return nullptr;
    }
}

inline void runTileCellPass(u32 calleeAddr, TileCallbackCtx* cbCtx) {
    u32 row = 0u;
    u32 rowOff = 0u;
    do {
        u32 col = 0u;
        u32 colOff = rowOff;
        do {
            u8* const layer = static_cast<u8*>(cbCtx->layer);
            const u32 tileIdx = static_cast<u32>(cbCtx->tileIdx);
            u8* const tileBase = addGuestOffset(readPtr(layer + 0x04u), tileIdx * 0x460u);
            u8* const cellObj = readPtr(tileBase + colOff + 0x6cu);
            if (cellObj != nullptr) {
                callVoid(calleeAddr, static_cast<u8*>(cbCtx->context), cellObj, &cbCtx->key);
            }
            ++col;
            colOff += 0x18u;
        } while (col <= static_cast<u32>(cbCtx->gridSide));
        ++row;
        rowOff += 0x78u;
    } while (row <= static_cast<u32>(cbCtx->gridSide));
}

inline bool isBoxInFrustum(const u8* frustum, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    const f32 minX = (x0 < x1) ? x0 : x1;
    const f32 maxX = (x0 < x1) ? x1 : x0;
    const f32 minY = (y0 < y1) ? y0 : y1;
    const f32 maxY = (y0 < y1) ? y1 : y0;
    const f32 minZ = (z0 < z1) ? z0 : z1;
    const f32 maxZ = (z0 < z1) ? z1 : z0;

    if (readF32(frustum + 0x228u) < minX) {
        return false;
    }
    if (maxX < readF32(frustum + 0x21cu)) {
        return false;
    }
    if (readF32(frustum + 0x22cu) < minY) {
        return false;
    }
    if (maxY < readF32(frustum + 0x220u)) {
        return false;
    }
    if (readF32(frustum + 0x230u) < minZ) {
        return false;
    }
    if (maxZ < readF32(frustum + 0x224u)) {
        return false;
    }

    const u8* plane = frustum + 0x1a4u;
    for (u32 planeIdx = 0u; planeIdx < 6u; ++planeIdx, plane += 0x10u) {
        const f32 px = readF32(plane + 0x00u);
        const f32 posX = (0.0f < px) ? minX : maxX;
        const f32 py = readF32(plane + 0x04u);
        const f32 posY = (0.0f < py) ? minY : maxY;
        const f32 pz = readF32(plane + 0x08u);
        const f32 posZ = (0.0f < pz) ? minZ : maxZ;
        const f32 dotXY = posX * px + posY * py;
        const f32 dotXYZ = std::fma(posZ, pz, dotXY);
        if (readF32(plane + 0x0cu) + dotXYZ > 0.0f) {
            return false;
        }
    }
    return true;
}

} // namespace detail_03692c04p2
#endif

namespace ksys {

void updateTileBounds036871b0(u8* self, s32 tileIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p2;
    const s32 shiftBits = static_cast<s32>(readU32(self + 0x14u) << 21u) >> 29;
    const s32 gridSize = static_cast<s32>(shlPowerPc32(1u, static_cast<u32>(shiftBits))) + 1;
    if (gridSize == 0) {
        return;
    }

    u8* const tile = addGuestOffset(readPtr(self + 0x04u), static_cast<u32>(tileIdx) * 0x460u);
    const f32 quantScale = readGuestF32(kQuantScaleConstAddr);
    const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
    const f64 signedBias = readGuestF64(kSignedBiasConstAddr);

    for (s32 row = 0; row < gridSize; ++row) {
        const u32 rowBase = static_cast<u32>(row) * 5u;
        u8* cellPtr = tile + 0x60u + rowBase * 0x18u;
        u8* statePtr = tile + 0x2b8u + rowBase * 0x10u;
        u8* rowLimitPtr = tile + 0x38u;
        u8* const colLimitPtr = tile + 0x4cu + static_cast<u32>(row) * 4u;

        for (s32 col = 0; col < gridSize; ++col) {
            const u16 prev0 = readU16(statePtr + 0x08u);
            const u16 prev1 = readU16(statePtr + 0x0au);
            writeU16(statePtr + 0x00u, prev0);
            writeU16(statePtr + 0x02u, prev1);
            const u16 prev2 = readU16(statePtr + 0x0cu);
            const u16 prev3 = readU16(statePtr + 0x0eu);
            writeU16(statePtr + 0x04u, prev2);
            writeU16(statePtr + 0x06u, prev3);

            mergeTileInterval(statePtr + 0x00u, cellPtr + 0x00u, signedBias, coordScale,
                              quantScale);
            mergeTileInterval(statePtr + 0x04u, cellPtr + 0x04u, signedBias, coordScale,
                              quantScale);
            clampTileInterval(statePtr + 0x00u, rowLimitPtr, signedBias, coordScale, quantScale);
            clampTileInterval(statePtr + 0x04u, colLimitPtr, signedBias, coordScale, quantScale);

            writeU16(statePtr + 0x08u, readU16(cellPtr + 0x00u));
            writeU16(statePtr + 0x0au, readU16(cellPtr + 0x02u));
            writeU16(statePtr + 0x0cu, readU16(cellPtr + 0x04u));
            writeU16(statePtr + 0x0eu, readU16(cellPtr + 0x06u));

            cellPtr += 0x18u;
            rowLimitPtr += 0x04u;
            statePtr += 0x10u;
        }
    }
#else
    (void)self;
    (void)tileIdx;
#endif
}

u32 submitWrappedTileDraw03681218(u8* self, u8* tileDesc, u32 layerOrTex, u32 callbackFlag,
                                  u8* outHandle, u8* boxMin, u8* boxMax) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p2;
    const f64 unsignedBias = readGuestF64(kUnsignedBiasConstAddr);
    const f64 signedBias = readGuestF64(kSignedBiasConstAddr);
    const f32 halfWrap = readF32(readPtr(tileDesc + 0x00u) + 0x0cu) *
                         unsignedWordToFloat(readU32(self + 0x04u), unsignedBias);
    const f32 oneConst = readGuestF32(kOneConstAddr);
    const f32 zeroConst = readGuestF32(kZeroConstAddr);
    const u32 baseMinBits = readGuestU32(kBaseMinConstAddr);
    const u32 baseMaxBits = readGuestU32(kBaseMaxConstAddr);
    const f32 wrapBound = readF32(tileDesc + 0x0cu);
    const f32 negWrap = -wrapBound;

    u32 wrapOffXBits = readGuestU32(kZeroConstAddr);
    const f32 curMinX = readF32(boxMin + 0x00u);
    if (curMinX < negWrap) {
        const f32 curMaxX = readF32(boxMax + 0x00u);
        writeF32(boxMin + 0x00u, curMinX + oneConst);
        writeF32(boxMax + 0x00u, curMaxX + oneConst);
        wrapOffXBits = readGuestU32(kOneConstAddr);
    } else if (readF32(boxMax + 0x00u) > wrapBound + oneConst) {
        const f32 curMaxX = readF32(boxMax + 0x00u);
        writeF32(boxMin + 0x00u, curMinX - oneConst);
        writeF32(boxMax + 0x00u, curMaxX - oneConst);
        wrapOffXBits = readGuestU32(kAltConstAddr);
    }

    u32 wrapOffYBits = readGuestU32(kZeroConstAddr);
    const f32 curMinY = readF32(boxMin + 0x04u);
    if (curMinY < negWrap) {
        const f32 curMaxY = readF32(boxMax + 0x04u);
        writeF32(boxMin + 0x04u, curMinY + oneConst);
        writeF32(boxMax + 0x04u, curMaxY + oneConst);
        wrapOffYBits = readGuestU32(kOneConstAddr);
    } else if (readF32(boxMax + 0x04u) > wrapBound + oneConst) {
        const f32 curMaxY = readF32(boxMax + 0x04u);
        writeF32(boxMin + 0x04u, curMinY - oneConst);
        writeF32(boxMax + 0x04u, curMaxY - oneConst);
        wrapOffYBits = readGuestU32(kAltConstAddr);
    }

    const f32 expandedMinX = readF32(boxMin + 0x00u) - halfWrap;
    const f32 expandedMinY = readF32(boxMin + 0x04u) - halfWrap;
    writeF32(boxMin + 0x00u, expandedMinX);
    writeF32(boxMin + 0x04u, expandedMinY);

    const f32 expandedMaxX = readF32(boxMax + 0x00u) + halfWrap;
    const f32 expandedMaxY = readF32(boxMax + 0x04u) + halfWrap;
    writeF32(boxMax + 0x00u, expandedMaxX);
    writeF32(boxMax + 0x04u, expandedMaxY);

    botw::GuestLocal<WrappedTileDrawReq> reqLocal;
    WrappedTileDrawReq* const req = reqLocal.ptr();
    req->tileAddr = readU32(tileDesc + 0x00u);
    req->field04 = readU32(tileDesc + 0x04u);
    req->field08 = readU32(tileDesc + 0x08u);
    req->field0c = readU8(tileDesc + 0x10u);
    req->field0d = readU8(tileDesc + 0x11u);
    req->selfField08 = readU32(self + 0x08u);
    req->layerOrTex = layerOrTex;
    req->callbackFlag = callbackFlag;
    req->x0 = std::bit_cast<f32>(baseMinBits);
    req->y0 = std::bit_cast<f32>(baseMinBits);
    req->x1 = std::bit_cast<f32>(baseMaxBits);
    req->y1 = std::bit_cast<f32>(baseMaxBits);
    req->wrapOffXBits = wrapOffXBits;
    req->wrapOffYBits = wrapOffYBits;
    req->handle = readU32(outHandle);

    const f32 quantScale = readGuestF32(kQuantScaleConstAddr);
    const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
    std::array<s16, 4> yRanges{};
    const u32 numY = splitWrappedRange(readF32(boxMin + 0x04u), readF32(boxMax + 0x04u), zeroConst,
                                       oneConst, quantScale, yRanges);
    std::array<s16, 4> xRanges{};
    const u32 numX = splitWrappedRange(readF32(boxMin + 0x00u), readF32(boxMax + 0x00u), zeroConst,
                                       oneConst, quantScale, xRanges);

    u32 result = 1u;
    for (u32 yIdx = 0u; yIdx < numY; ++yIdx) {
        const f32 y0 = s16ToFloat(yRanges[yIdx * 2u], signedBias, coordScale);
        const f32 y1 = s16ToFloat(yRanges[yIdx * 2u + 1u], signedBias, coordScale);
        for (u32 xIdx = 0u; xIdx < numX; ++xIdx) {
            const f32 x0 = s16ToFloat(xRanges[xIdx * 2u], signedBias, coordScale);
            const f32 x1 = s16ToFloat(xRanges[xIdx * 2u + 1u], signedBias, coordScale);
            req->x0 = x0;
            req->y0 = y0;
            req->x1 = x1;
            req->y1 = y1;
            u8* const vtbl = readPtr(self + 0x2cu);
            const u32 fnAddr = readU32(vtbl + 0x0cu);
            const u64 ret = callU64(fnAddr, self + 0x2cu, readU32(tileDesc + 0x14u), req);
            writeU32(outHandle, static_cast<u32>(ret >> 32u));
            const u32 status = static_cast<u32>(ret & 0xffffffffu);
            if (status == 0u) {
                result = 0u;
            } else if (status == 2u) {
                return 2u;
            }
        }
    }
    return result;
#else
    (void)self;
    (void)tileDesc;
    (void)layerOrTex;
    (void)callbackFlag;
    (void)outHandle;
    (void)boxMin;
    (void)boxMax;
    return 0u;
#endif
}

void dispatchTileEntries03681c28(u8* self, u8* callbackTarget, u8* query, u32 tileIdx, u8* outTris,
                                 u32 useFeedback, u8* outHandle) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p2;
    const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
    const f64 signedBias = readGuestF64(kSignedBiasConstAddr);
    u8* const mgr = readPtr(query + 0x04u);
    u8* const tile = addGuestOffset(readPtr(mgr + 0x04u), tileIdx * 0x460u);
    u8* const prevTile = (tileIdx != 0u) ? addGuestSignedOffset(tile, -0x460) : nullptr;

    const u32 baseShift = static_cast<u32>(readU8(self + 0x05u));
    const u32 levelShift = (tileIdx != 0u) ? (tileIdx + baseShift) : baseShift;
    const f32 wrapBound =
        readF32(self + 0x0cu) * readGuestF32(kHalfConstAddr) * readGuestF32(kCellThreshConstAddr);
    const f32 refScale =
        readF32(query + 0x10u) / signedWordToFloat(shlPowerPc32(1u, levelShift), signedBias);
    const u32 gridSide = shlPowerPc32(1u, baseShift) + 1u;

    botw::GuestLocal<std::array<botw::be<f32>, 2>> boxMinLocal;
    botw::GuestLocal<std::array<botw::be<f32>, 2>> boxMaxLocal;
    botw::GuestLocal<TileNodeRef> nodeRefLocal;
    botw::GuestLocal<PendingHandlePair> foundLocal;

    if (useFeedback == 0u) {
        for (u32 idx = 0u; idx < readU32(outTris + 0x04u); ++idx) {
            u8* const tri = addGuestOffset(readPtr(outTris + 0x08u), idx * 12u);
            const u32 cellIdx =
                static_cast<u32>(readU8(tri + 0x01u)) * 5u + static_cast<u32>(readU8(tri + 0x00u));
            u8* const cell = tile + 0x60u + cellIdx * 0x18u;
            if ((readU16(tri + 0x02u) & 0x80u) == 0u) {
                continue;
            }
            (*boxMinLocal.ptr())[0] = s16ToFloat(readS16(tri + 0x04u), signedBias, coordScale);
            (*boxMinLocal.ptr())[1] = s16ToFloat(readS16(tri + 0x08u), signedBias, coordScale);
            (*boxMaxLocal.ptr())[0] = s16ToFloat(readS16(tri + 0x06u), signedBias, coordScale);
            (*boxMaxLocal.ptr())[1] = s16ToFloat(readS16(tri + 0x0au), signedBias, coordScale);

            u8* const node = readPtr(cell + 0x0cu);
            u8* const slot = (node != nullptr) ? lookupNodeSlot(node, query) : nullptr;
            nodeRefLocal.ptr()->nodeAddr =
                (slot != nullptr && (readU32(slot + 0x00u) & 0x04u) != 0u) ? readU32(cell + 0x0cu)
                                                                           : 0u;
            nodeRefLocal.ptr()->posXBits = readU32(cell + 0x10u);
            nodeRefLocal.ptr()->posYBits = readU32(cell + 0x14u);
            nodeRefLocal.ptr()->refScale = refScale;
            callU32(kDispatchTileDrawAddr, self, callbackTarget, query, nodeRefLocal.ptr(), tileIdx,
                    boxMinLocal.ptr()->data(), boxMaxLocal.ptr()->data(), outHandle, wrapBound);
        }
        return;
    }

    u8 allClean = 1u;
    if (readU32(outTris + 0x04u) != 0u) {
        const f64 scaledTick = readGuestF64(kTickScaleAAddr) *
                               callF64(kConvertS64ToF64Addr, readGuestS64(kSystemTickGlobalAddr));
        for (u32 idx = 0u; idx < readU32(outTris + 0x04u); ++idx) {
            u8* const tri = addGuestOffset(readPtr(outTris + 0x08u), idx * 12u);
            const u32 cellIdx =
                static_cast<u32>(readU8(tri + 0x01u)) * 5u + static_cast<u32>(readU8(tri + 0x00u));
            u8* const statusByte = tile + 0x1cu + cellIdx;
            u8* const cell = tile + 0x60u + cellIdx * 0x18u;
            u8 nextState = 0u;

            if ((readU16(tri + 0x02u) & 0x80u) != 0u) {
                (*boxMinLocal.ptr())[0] = s16ToFloat(readS16(tri + 0x04u), signedBias, coordScale);
                (*boxMinLocal.ptr())[1] = s16ToFloat(readS16(tri + 0x08u), signedBias, coordScale);
                (*boxMaxLocal.ptr())[0] = s16ToFloat(readS16(tri + 0x06u), signedBias, coordScale);
                (*boxMaxLocal.ptr())[1] = s16ToFloat(readS16(tri + 0x0au), signedBias, coordScale);

                nodeRefLocal.ptr()->nodeAddr = readU32(cell + 0x0cu);
                nodeRefLocal.ptr()->posXBits = readU32(cell + 0x10u);
                nodeRefLocal.ptr()->posYBits = readU32(cell + 0x14u);
                nodeRefLocal.ptr()->refScale = refScale;

                u8* const node = readPtr(cell + 0x0cu);
                if (node == nullptr || static_cast<u32>(readU8(node + 0x00u)) != levelShift) {
                    callU32(kDispatchTileDrawAddr, self, callbackTarget, query, nodeRefLocal.ptr(),
                            tileIdx, boxMinLocal.ptr()->data(), boxMaxLocal.ptr()->data(),
                            outHandle, wrapBound);
                    if (prevTile != nullptr) {
                        const u8 colBits = readU8(cell + 0x09u);
                        const u8 rowBits = readU8(cell + 0x0au);
                        const u32 colHi = static_cast<u32>(colBits >> 4u) * 0x18u;
                        const u32 colLo = static_cast<u32>(colBits & 0x0fu) * 0x18u;
                        u8* const rowHi =
                            prevTile + 0x60u + static_cast<u32>(rowBits >> 4u) * 0x78u;
                        u8* const rowLo =
                            prevTile + 0x60u + static_cast<u32>(rowBits & 0x0fu) * 0x78u;
                        if (readU8(rowHi + colHi + 0x08u) != 0u ||
                            readU8(rowHi + colLo + 0x08u) != 0u ||
                            readU8(rowLo + colHi + 0x08u) != 0u ||
                            readU8(rowLo + colLo + 0x08u) != 0u) {
                            nextState = 3u;
                        }
                    }
                } else {
                    u8* const slot = lookupNodeSlot(node, query);
                    if (slot == nullptr || (readU32(slot + 0x00u) & 0x04u) == 0u) {
                        nodeRefLocal.ptr()->nodeAddr = 0u;
                        callU32(kDispatchTileDrawAddr, self, callbackTarget, query,
                                nodeRefLocal.ptr(), tileIdx, boxMinLocal.ptr()->data(),
                                boxMaxLocal.ptr()->data(), outHandle, wrapBound);
                        nextState = 2u;
                    } else if (callU32(kDispatchTileDrawAddr, self, callbackTarget, query,
                                       nodeRefLocal.ptr(), tileIdx, boxMinLocal.ptr()->data(),
                                       boxMaxLocal.ptr()->data(), outHandle, wrapBound) == 0u) {
                        u8* const sysSub = readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
                        if (sysSub != nullptr) {
                            callVoid(kMovePendingHandleAAddr, sysSub + 0x58u, foundLocal.ptr(),
                                     guestPtr(kPendingKeyAAddr));
                            u8* const found = static_cast<u8*>(foundLocal.ptr()->entry);
                            if (found != nullptr) {
                                const u64 stamp = callU64(kConvertF64ToU64Addr, scaledTick);
                                writeU64(found + 0x20u, stamp);
                                if (foundLocal.ptr()->dirty != 0u) {
                                    writeU8(static_cast<u8*>(foundLocal.ptr()->entry) + 0x2cu, 1u);
                                }
                            }
                        }
                        nextState = 1u;
                    }
                }
            }

            if ((readU16(tri + 0x02u) & 0x40u) != 0u) {
                if (readU8(cell + 0x08u) == 1u) {
                    writeU8(statusByte, static_cast<u8>((readU8(statusByte) & 0x0fu) | 0x10u));
                }
                if (nextState != 0u) {
                    writeU8(cell + 0x08u, nextState);
                    allClean = 0u;
                    writeU8(statusByte, static_cast<u8>(readU8(statusByte) & 0xf0u));
                } else if (readU8(cell + 0x08u) != 0u) {
                    writeS16(cell + 0x00u, 8192);
                    writeS16(cell + 0x02u, 0);
                    writeS16(cell + 0x04u, 8192);
                    writeS16(cell + 0x06u, 0);
                    writeU8(cell + 0x08u, 0u);
                    writeU8(statusByte, static_cast<u8>((readU8(statusByte) & 0xf0u) | 1u));
                }
            }
        }
    }

    if (allClean != 0u) {
        for (u32 row = 0u; row < gridSide; ++row) {
            for (u32 col = 0u; col < gridSide; ++col) {
                if ((readU8(tile + 0x1cu + row * 5u + col) & 0x0fu) == 0u) {
                    allClean = 0u;
                    break;
                }
            }
        }
    }

    const u32 curFlags = readU32(tile + 0x34u);
    writeU32(tile + 0x34u, (curFlags & 0xff0fffffu) | (static_cast<u32>(allClean) << 20u));
#else
    (void)self;
    (void)callbackTarget;
    (void)query;
    (void)tileIdx;
    (void)outTris;
    (void)useFeedback;
    (void)outHandle;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03681218, &ksys::submitWrappedTileDraw03681218);
BOTW_EXPORT(0x03681c28, &ksys::dispatchTileEntries03681c28);
BOTW_EXPORT(0x036871b0, &ksys::updateTileBounds036871b0);
