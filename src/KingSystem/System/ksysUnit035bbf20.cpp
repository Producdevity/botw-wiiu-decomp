#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "random/seadRandom.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

constexpr s32 kGridDim = 47;
constexpr u32 kGridCellStride = 0x18u;
constexpr u32 kGridRowStride = 0x468u;
constexpr u32 kAuxEntryStride = 0x04u;
constexpr u32 kAuxRowStride = 0xbcu;

#if BOTW_GUEST_LAYOUT
constexpr s32 kGridMaxIndex = kGridDim - 1;
constexpr s32 kGridHalfDim = 23;
constexpr u32 kGridCellsOffset = 0x1068u;
constexpr u32 kGridRingXOffset = 0xdf80u;
constexpr u32 kGridRingZOffset = 0xdf84u;
constexpr u32 kGridOriginXOffset = 0xdf88u;
constexpr u32 kGridOriginZOffset = 0xdf8cu;

constexpr u32 kGlobalSystemMgrPtrAddr = 0x1047bf14u;
constexpr u32 kGlobalRandomPtrAddr = 0x1046c948u;
constexpr u32 kGlobalTableACountAddr = 0x105580fcu;
constexpr u32 kGlobalTableAPtrAddr = 0x10558100u;
constexpr u32 kGlobalTableBPtrAddr = 0x10558108u;
constexpr u32 kGlobalTableCPtrAddr = 0x10558110u;
constexpr u32 kGlobalFlagParamCAddr = 0x104726ccu;
constexpr u32 kGlobalFlagParamBAddr = 0x104726d0u;
constexpr u32 kGlobalLoClampAddr = 0x104726d4u;
constexpr u32 kGlobalHiClampAddr = 0x104726d8u;
constexpr u32 kGlobalResCParamAAddr = 0x104726dcu;
constexpr u32 kGlobalResCParamBAddr = 0x104726e0u;
constexpr u32 kGlobalDirtyFlagAddr = 0x104726e4u;

constexpr u32 kConstZeroF32Addr = 0x102e9310u;
constexpr u32 kConstSignedBiasF64Addr = 0x102e9318u;
constexpr u32 kConstUnsignedBiasF64Addr = 0x102e9320u;
constexpr u32 kConstMaxU16F32Addr = 0x102e9328u;
constexpr u32 kConstHalfF32Addr = 0x102e94c0u;
constexpr u32 kConstMinAgeF32Addr = 0x102e94c4u;
constexpr u32 kConstOneF32Addr = 0x102e94d8u;
constexpr u32 kConstMaxU8F32Addr = 0x102e9570u;
constexpr u32 kConstQuarterF32Addr = 0x102e9574u;
constexpr u32 kConstAgeBiasF32Addr = 0x102e9578u;
constexpr u32 kConstAgeDivF32Addr = 0x102e957cu;
constexpr u32 kConstPopCountScaleF32Addr = 0x102e9580u;
constexpr u32 kConstCellSizeF32Addr = 0x102e9584u;
constexpr u32 kConstHeightScaleF32Addr = 0x102e95b8u;
constexpr u32 kConstQuatScaleF32Addr = 0x102e95f0u;
constexpr u32 kConstSubCellOffsetF32Addr = 0x102e9600u;
constexpr u32 kConstNormalWeightF32Addr = 0x102e9608u;
constexpr u32 kConstPadF32Addr = 0x102e9670u;
constexpr u32 kConstSubOffsetsXAddr = 0x102e9684u;
constexpr u32 kConstSubOffsetsZAddr = 0x102e9694u;
constexpr u32 kConstEighthF32Addr = 0x102e96a4u;

constexpr u32 kFnPopCount = 0x030ac2ecu;
constexpr u32 kFnLockMutex = 0x030bb668u;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnLerpQuatfSafe = 0x030c023cu;
constexpr u32 kFnSampleSurface = 0x035a9450u;
constexpr u32 kFnOnSubCellCleared = 0x035b7ce4u;
constexpr u32 kFnGetResA = 0x035c69f8u;
constexpr u32 kFnGetResB = 0x035c6a2cu;
constexpr u32 kFnGetResC = 0x035c6a60u;
constexpr u32 kFnGetSubMgr = 0x036f3c04u;
constexpr u32 kFnDrawDebugRange = 0x037010c8u;
constexpr u32 kFnCalcWaveFactor = 0x03908ea4u;
constexpr u32 kFnSubmitDrawDesc = 0x03a4d724u;
constexpr u32 kFnBindUniformSlot = 0x03a83cbcu;
constexpr u32 kFnUploadUniformSlot = 0x03a84008u;

inline u32 readGuestU32(u32 addr) {
    botw::be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<u32>(val);
}

inline f32 readGuestF32(u32 addr) {
    botw::be<f32> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<f32>(val);
}

inline f64 readGuestF64(u32 addr) {
    botw::be<f64> val{};
    std::memcpy(&val, botw::guest_to_host<const u8>(addr), sizeof(val));
    return static_cast<f64>(val);
}

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void copyGuestU32(u8* dst, u32 addr) {
    std::memcpy(dst, botw::guest_to_host<const u8>(addr), sizeof(u32));
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

inline f32 constHalfF32() { return readGuestF32(kConstHalfF32Addr); }
inline f32 constQuarterF32() { return readGuestF32(kConstQuarterF32Addr); }
inline f32 constEighthF32() { return readGuestF32(kConstEighthF32Addr); }
inline f32 constCellSizeF32() { return readGuestF32(kConstCellSizeF32Addr); }
inline f32 constMaxU8F32() { return readGuestF32(kConstMaxU8F32Addr); }
inline f64 constSignedBiasF64() { return readGuestF64(kConstSignedBiasF64Addr); }
inline f64 constUnsignedBiasF64() { return readGuestF64(kConstUnsignedBiasF64Addr); }
#endif

inline f32 constZeroF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstZeroF32Addr);
#else
    return 0.0f;
#endif
}

inline f32 constOneF32() {
#if BOTW_GUEST_LAYOUT
    return readGuestF32(kConstOneF32Addr);
#else
    return 1.0f;
#endif
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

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

inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline const u8* addGuestOffset(const u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

inline s32 wrappingAddS32(s32 a, s32 b) {
    return static_cast<s32>(static_cast<u32>(a) + static_cast<u32>(b));
}

inline s32 wrappingSubS32(s32 a, s32 b) {
    return static_cast<s32>(static_cast<u32>(a) - static_cast<u32>(b));
}

#if BOTW_GUEST_LAYOUT
inline u8 readU8(const u8* ptr) { return *ptr; }

inline s32 readS8(const u8* ptr) { return static_cast<s32>(static_cast<s8>(*ptr)); }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline s32 readS16(const u8* ptr) { return static_cast<s32>(static_cast<s16>(readU16(ptr))); }

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline void copyU32(u8* dst, const u8* src) {
    u32 bits = 0u;
    std::memcpy(&bits, src, sizeof(bits));
    std::memcpy(dst, &bits, sizeof(bits));
}

inline s32 wrappingMulS32(s32 a, s32 b) {
    return static_cast<s32>(static_cast<u32>(a) * static_cast<u32>(b));
}

inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (0x43300000ull << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (0x43300000ull << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

inline f32 u8ToNorm(u8 val, f64 unsignedBias, f32 scaleU8) {
    return static_cast<f32>(u32ToF64Sub(static_cast<u32>(val), unsignedBias)) / scaleU8;
}

inline s32 fctiwz(f32 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    const f64 wide = static_cast<f64>(value);
    if (wide >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (wide <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(wide);
}

inline s32 floorToInt(f32 ratio, f32 zeroConst, f64 signedBias) {
    s32 cell = fctiwz(ratio);
    const f32 cellF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(cell), signedBias));
    if (cellF != ratio && ratio < zeroConst) {
        cell = wrappingSubS32(cell, 1);
    }
    return cell;
}

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    const f32 estSq = est * est;
    const f32 halfEst = est * halfConst;
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}
#endif

inline u32 nextGlobalRandomU32() {
#if BOTW_GUEST_LAYOUT
    const u32 rngAddr = readGuestU32(kGlobalRandomPtrAddr);
    sead::Random* const rng = botw::guest_to_host<sead::Random>(rngAddr);
    return rng->getU32();
#else
    return 0u;
#endif
}

inline void resetCell(u8* cell, u8* auxEntry, f32 zeroConst, f32 oneConst) {
    u8* data = readPtr(addGuestOffset(cell, 0x0cu));
    writeU8(addGuestOffset(data, 0x00u), 0u);
    for (u32 i = 1u; i <= 4u; ++i) {
        writeU8(addGuestOffset(data, i), 0u);
    }
    writeU8(addGuestOffset(cell, 0x17u), 0u);
    writeU8(addGuestOffset(cell, 0x16u), 0xffu);
    writeU8(addGuestOffset(cell, 0x15u), 0u);
    writeU32(addGuestOffset(cell, 0x08u), 0u);
    writeU8(addGuestOffset(cell, 0x14u), 0u);

    data = readPtr(addGuestOffset(cell, 0x0cu));
    writeU8(addGuestOffset(data, 0x07u), 0u);
    writeU8(addGuestOffset(data, 0x08u), 0u);
    writeU8(addGuestOffset(data, 0x09u), 0u);
    writeU8(addGuestOffset(data, 0x0au), 0u);
    writeU16(addGuestOffset(cell, 0x12u), 0u);
    writeU16(addGuestOffset(data, 0x0cu), 0u);
    writeU16(addGuestOffset(data, 0x0eu), 0u);
    writeU16(addGuestOffset(data, 0x10u), 0u);
    writeU16(addGuestOffset(data, 0x12u), 0xffffu);
    writeU16(addGuestOffset(data, 0x14u), 0xffffu);
    writeU8(addGuestOffset(data, 0x16u), 0u);
    writeU8(addGuestOffset(data, 0x17u), 0u);
    writeU8(addGuestOffset(data, 0x18u), 0xffu);
    writeU8(addGuestOffset(data, 0x19u), 0u);
    writeF32(addGuestOffset(data, 0x1cu), zeroConst);
    writeF32(addGuestOffset(data, 0x20u), zeroConst);
    writeU8(addGuestOffset(data, 0x3fu), 0u);
    writeU16(addGuestOffset(cell, 0x10u), 0u);
    writeU8(addGuestOffset(data, 0x24u), 0u);
    writeU8(addGuestOffset(data, 0x25u), 0u);
    writeU8(addGuestOffset(data, 0x26u), 0u);
    writeU8(addGuestOffset(data, 0x27u), 0u);
    writeU32(addGuestOffset(data, 0x28u), 0u);
    writeU32(addGuestOffset(data, 0x2cu), 0u);

    const u32 rFloat = nextGlobalRandomU32();
    const f32 randUnit = std::bit_cast<f32>((rFloat >> 9u) | 0x3f800000u) - oneConst;
    writeF32(addGuestOffset(readPtr(addGuestOffset(cell, 0x0cu)), 0x30u), randUnit);

    const u32 rByteA = nextGlobalRandomU32();
    writeU8(addGuestOffset(readPtr(addGuestOffset(cell, 0x0cu)), 0x05u),
            static_cast<u8>((static_cast<u64>(rByteA) * 255ull) >> 32u));

    const u32 rByteB = nextGlobalRandomU32();
    writeU8(addGuestOffset(readPtr(addGuestOffset(cell, 0x0cu)), 0x06u),
            static_cast<u8>((static_cast<u64>(rByteB) * 255ull) >> 32u));

    data = readPtr(addGuestOffset(cell, 0x0cu));
    writeU8(addGuestOffset(data, 0x34u), 0u);
    writeU8(addGuestOffset(data, 0x35u), 0xffu);
    writeU8(addGuestOffset(data, 0x36u), 0xffu);
    writeU8(addGuestOffset(data, 0x37u), 0xffu);
    writeU8(addGuestOffset(data, 0x3cu), 0u);
    writeU8(addGuestOffset(data, 0x3du), 0u);
    writeU8(addGuestOffset(data, 0x3eu), 0u);

    writeU8(addGuestOffset(auxEntry, 0x02u), 0u);
    writeU16(addGuestOffset(auxEntry, 0x00u), 0u);
}

#if BOTW_GUEST_LAYOUT
inline f32 fsel(f32 cond, f32 ifGeZero, f32 ifLtZero) { return cond >= 0.0f ? ifGeZero : ifLtZero; }

inline const u8* addGuestSignedOffset(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline void clearCacheLines(u8* base, s32 byteCount) {
    const u32 baseAddr = botw::host_to_guest(base);
    s32 offset = 0;
    while (offset < byteCount) {
        const u32 lineAddr = (baseAddr + static_cast<u32>(offset)) & ~31u;
        std::memset(botw::guest_to_host<u8>(lineAddr), 0, 32u);
        offset = wrappingAddS32(offset, 32);
    }
}

inline void copyVec4Blocks(u8* dst, u32 dstOff, u32 srcPtrAddr, u32 blockCount) {
    for (u32 i = 0u; i < blockCount; ++i) {
        const u32 off = i * 16u;
        const u8* const src = addGuestOffset(readGuestPtr(srcPtrAddr), off);
        u8* const out = addGuestOffset(dst, dstOff + off);
        for (u32 w = 0u; w < 4u; ++w) {
            copyU32(addGuestOffset(out, w * 4u), addGuestOffset(src, w * 4u));
        }
    }
}

inline void copyTableAPair(u8* dst, u32 idUnsigned, u32 tableStride, u32 srcOffA, u32 srcOffB) {
    for (u32 i = 0u; i < 12u; ++i) {
        const u32 off = i * 16u;
        const u32 countA = readGuestU32(kGlobalTableACountAddr);
        const u8* baseA = readGuestPtr(kGlobalTableAPtrAddr);
        if (idUnsigned < countA) {
            baseA = addGuestOffset(baseA, tableStride);
        }
        const u8* const srcA = addGuestOffset(baseA, srcOffA + off);
        u8* const outA = addGuestOffset(dst, 0x0f0u + off);
        for (u32 w = 0u; w < 4u; ++w) {
            copyU32(addGuestOffset(outA, w * 4u), addGuestOffset(srcA, w * 4u));
        }

        const u32 countB = readGuestU32(kGlobalTableACountAddr);
        const u8* baseB = readGuestPtr(kGlobalTableAPtrAddr);
        if (idUnsigned < countB) {
            baseB = addGuestOffset(baseB, tableStride);
        }
        const u8* const srcB = addGuestOffset(baseB, srcOffB + off);
        u8* const outB = addGuestOffset(dst, 0x1b0u + off);
        for (u32 w = 0u; w < 4u; ++w) {
            copyU32(addGuestOffset(outB, w * 4u), addGuestOffset(srcB, w * 4u));
        }
    }
}
#endif

} // namespace

namespace ksys {

f32 evalCellFactor_035af91c(u8* self, u32 mode, const u8* cell, u32 layerIdx, u8* outTag) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)mode;
    (void)cell;
    (void)layerIdx;
    (void)outTag;
    return constZeroF32();
#else
    u8* const subMgr = callPtr(kFnGetSubMgr, readGuestPtr(kGlobalSystemMgrPtrAddr));
    u8* const resMgr = readPtr(addGuestOffset(subMgr, 0x20u));
    const f32 cZero = constZeroF32();
    const f32 cOne = constOneF32();
    const f32 cScaleU8 = constMaxU8F32();
    const f32 cHalf = constHalfF32();
    const f64 dUnsignedBias = constUnsignedBiasF64();
    const f64 dSignedBias = constSignedBiasF64();

    const u32 flags = readU32(addGuestOffset(cell, 0x08u));
    if ((flags & 1u) == 0u || ((flags >> 1u) & 1u) != 0u) {
        return cZero;
    }

    const u8* const data = readPtr(addGuestOffset(cell, 0x0cu));
    u32 outTagVal = 0u;
    u32 extraFlag = 0u;
    s32 blendIdx = 0;
    bool forceFullBlend = true;
    f32 scaleFactor = cOne;
    f32 minVal = cZero;
    f32 maxVal = cOne;
    f32 blendRatio = cZero;

    if (mode < 3u) {
        if (mode < 2u) {
            if (((flags & 0x1c0u) != 0u && ((flags >> 25u) & 1u) == 0u) ||
                (((flags >> 5u) & 1u) != 0u && ((flags >> 10u) & 1u) == 0u)) {
                return cZero;
            }
            const s32 resId = readS8(addGuestOffset(data, 0x35u));
            if (resId == -1 || readU8(addGuestOffset(data, 0x18u)) < 2u) {
                return cZero;
            }
            const bool isMode1 = (mode == 1u);
            u8* const res = callPtr(kFnGetResA, resMgr, resId);
            if (res == nullptr) {
                return cZero;
            }
            if (mode == 0u) {
                if (u8ToNorm(readU8(addGuestOffset(data, 0x0au)), dUnsignedBias, cScaleU8) >
                        cHalf ||
                    u8ToNorm(readU8(addGuestOffset(data, 0x3eu)), dUnsignedBias, cScaleU8) >
                        cHalf) {
                    return cZero;
                }
            }
            const u32 flagsNow = readU32(addGuestOffset(cell, 0x08u));
            const bool isSpecial = ((flagsNow & 0x200u) != 0u) || ((flagsNow & 0x420u) == 0x420u);
            if (isSpecial) {
                if (isMode1) {
                    outTagVal = readU32(addGuestOffset(res, 0x134u));
                    blendIdx = readS32(addGuestOffset(res, 0x144u));
                    maxVal = readF32(addGuestOffset(res, 0x124u));
                    minVal = readF32(addGuestOffset(res, 0x114u));
                    extraFlag = readU8(addGuestOffset(res, 0x157u));
                } else {
                    const u32 slot = (layerIdx < 3u) ? layerIdx : 0u;
                    const u8* const entry = readPtr(addGuestOffset(res, 0xa4u + slot * 4u));
                    blendIdx = readS32(addGuestOffset(entry, 0x88u));
                    extraFlag = readU8(addGuestOffset(entry, 0x9bu));
                    minVal = readF32(addGuestOffset(entry, 0x58u));
                    maxVal = readF32(addGuestOffset(entry, 0x68u));
                    outTagVal = readU32(addGuestOffset(entry, 0x78u));
                }
                scaleFactor =
                    u8ToNorm(readU8(addGuestOffset(data, 0x25u)), dUnsignedBias, cScaleU8);
                if (!(scaleFactor > cZero)) {
                    return cZero;
                }
                blendRatio =
                    u8ToNorm(readU8(addGuestSignedOffset(data, wrappingAddS32(blendIdx, 0x38))),
                             dUnsignedBias, cScaleU8);
            } else if (isMode1) {
                const u32 mask = static_cast<u32>(readU16(addGuestOffset(data, 0x12u)) &
                                                  readU16(addGuestOffset(data, 0x14u)));
                if (mask == 0xffffu) {
                    return cZero;
                }
                const f32 weight =
                    u8ToNorm(readU8(addGuestOffset(data, 0x24u)), dUnsignedBias, cScaleU8);
                const u32 bits = callU32(kFnPopCount, mask);
                const f32 bitsF = static_cast<f32>(s32ToF64Sub(bits, dSignedBias));
                const f32 factor =
                    -std::fmaf(bitsF, readGuestF32(kConstPopCountScaleF32Addr), -cOne);
                const f32 rawVal = weight * factor;
                const f32 hi = readGuestF32(kGlobalHiClampAddr);
                const f32 clampedHi = fsel(rawVal - hi, hi, rawVal);
                const f32 lo = readGuestF32(kGlobalLoClampAddr);
                maxVal = fsel(clampedHi - lo, lo, clampedHi);
                outTagVal = 0u;
                extraFlag = 0u;
                blendRatio = u8ToNorm(readU8(addGuestOffset(data, 0x38u)), dUnsignedBias, cScaleU8);
            } else {
                const u32 mask = static_cast<u32>(readU16(addGuestOffset(data, 0x12u)) &
                                                  readU16(addGuestOffset(data, 0x14u)));
                const s32 bits = static_cast<s32>(callU32(kFnPopCount, mask));
                if (bits < 8) {
                    return cZero;
                }
                const u32 slot = (layerIdx < 3u) ? layerIdx : 0u;
                const u8* const entry = readPtr(addGuestOffset(res, 0x98u + slot * 4u));
                blendIdx = readS32(addGuestOffset(entry, 0x88u));
                extraFlag = readU8(addGuestOffset(entry, 0x9bu));
                minVal = readF32(addGuestOffset(entry, 0x58u));
                maxVal = readF32(addGuestOffset(entry, 0x68u));
                outTagVal = readU32(addGuestOffset(entry, 0x78u));
                blendRatio =
                    u8ToNorm(readU8(addGuestSignedOffset(data, wrappingAddS32(blendIdx, 0x38))),
                             dUnsignedBias, cScaleU8);
            }
        } else {
            const u8* const res = callPtr(kFnGetResB, resMgr, readS8(addGuestOffset(data, 0x36u)));
            if (res == nullptr) {
                return cZero;
            }
            outTagVal = readU32(addGuestOffset(res, 0x17cu));
            blendIdx = readS32(addGuestOffset(res, 0x18cu));
            extraFlag = readU8(addGuestOffset(res, 0x19fu));
            minVal = readF32(addGuestOffset(res, 0x15cu));
            maxVal = readF32(addGuestOffset(res, 0x16cu));
            scaleFactor = u8ToNorm(readU8(addGuestOffset(data, 0x26u)), dUnsignedBias, cScaleU8);
            if (!(scaleFactor > cZero)) {
                return cZero;
            }
            blendRatio =
                u8ToNorm(readU8(addGuestSignedOffset(data, wrappingAddS32(blendIdx, 0x38))),
                         dUnsignedBias, cScaleU8);
        }
    } else if (mode < 4u) {
        const bool useScale =
            !(u8ToNorm(readU8(addGuestOffset(data, 0x3eu)), dUnsignedBias, cScaleU8) > cHalf);
        const bool missingFlags =
            ((flags & 0x220u) == 0u) || (((flags & 0x1c0u) != 0u) && (((flags >> 25u) & 1u) == 0u));
        if (useScale) {
            if (missingFlags) {
                return cZero;
            }
        } else if (missingFlags && readU16(addGuestOffset(data, 0x12u)) == 0xffffu) {
            return cZero;
        }
        if (readU8(addGuestOffset(data, 0x19u)) != 0u) {
            return cZero;
        }
        const u8* const res = callPtr(kFnGetResC, resMgr, readS8(addGuestOffset(data, 0x37u)));
        if (res == nullptr) {
            return cZero;
        }
        outTagVal = readU32(addGuestOffset(res, 0x140u));
        extraFlag = readU8(addGuestOffset(res, 0x163u));
        minVal = readF32(addGuestOffset(res, 0x120u));
        maxVal = readF32(addGuestOffset(res, 0x130u));
        blendIdx = readS32(addGuestOffset(res, 0x150u));
        if (useScale) {
            scaleFactor = u8ToNorm(readU8(addGuestOffset(data, 0x27u)), dUnsignedBias, cScaleU8);
            if (!(scaleFactor > cZero)) {
                return cZero;
            }
        }
        blendRatio = u8ToNorm(readU8(addGuestSignedOffset(data, wrappingAddS32(blendIdx, 0x38))),
                              dUnsignedBias, cScaleU8);
    } else if (mode == 4u) {
        const u8 matTag = readU8(addGuestOffset(data, 0x34u));
        const f32 tagWeight = (matTag == 0x1cu || matTag == 0x3eu) ? cOne : cZero;
        const u8 layerA = readU8(addGuestOffset(data, 0x07u));
        const u8 layerB = readU8(addGuestOffset(data, 0x08u));
        const f32 weightA = (layerA >= 6u && layerA <= 7u) ? cOne : cZero;
        const f32 weightB = (layerB >= 6u && layerB <= 7u) ? cOne : cZero;
        const f32 lerpT = u8ToNorm(readU8(addGuestOffset(data, 0x09u)), dUnsignedBias, cScaleU8);
        const f32 mixedW = std::fmaf(weightB - weightA, lerpT, weightA);
        f32 rawAge =
            (static_cast<f32>(u32ToF64Sub(readU8(addGuestOffset(data, 0x18u)), dUnsignedBias)) -
             readGuestF32(kConstAgeBiasF32Addr)) /
            readGuestF32(kConstAgeDivF32Addr);
        if (rawAge < cZero) {
            rawAge = cZero;
        } else if (rawAge > cOne) {
            rawAge = cOne;
        }
        f32 invAge = cOne - rawAge;
        const f32 minAge = readGuestF32(kConstMinAgeF32Addr);
        if (invAge < minAge) {
            invAge = minAge;
        }
        minVal = cZero;
        maxVal = (tagWeight * mixedW) * invAge;
        blendRatio = u8ToNorm(readU8(addGuestOffset(data, 0x38u)), dUnsignedBias, cScaleU8);
    } else if (mode == 5u) {
        const u8 layerA = readU8(addGuestOffset(data, 0x07u));
        const u8 layerB = readU8(addGuestOffset(data, 0x08u));
        const bool aIsR = (layerA == static_cast<u8>('R'));
        const bool bIsR = (layerB == static_cast<u8>('R'));
        forceFullBlend = !aIsR && !bIsR;
        const f32 weightA = aIsR ? cOne : cZero;
        const f32 weightB = bIsR ? cOne : cZero;
        const f32 lerpT = u8ToNorm(readU8(addGuestOffset(data, 0x09u)), dUnsignedBias, cScaleU8);
        f32 mixedW = std::fmaf(weightB - weightA, lerpT, weightA);
        if (readU8(addGuestOffset(data, 0x18u)) < 2u) {
            mixedW = cZero;
        }
        minVal = cZero;
        maxVal = mixedW * constQuarterF32();
        blendRatio = u8ToNorm(readU8(addGuestOffset(data, 0x3bu)), dUnsignedBias, cScaleU8);
        if (!forceFullBlend) {
            blendRatio = cOne;
        }
    } else {
        blendRatio = u8ToNorm(readU8(addGuestOffset(data, 0x38u)), dUnsignedBias, cScaleU8);
    }

    if ((extraFlag & 1u) != 0u && (((flags >> 11u) & 1u) != 0u || ((flags >> 12u) & 1u) != 0u)) {
        outTagVal = 0u;
        blendRatio = cOne;
    }

    f32 curve = std::fmaf(blendRatio, readF32(addGuestOffset(self, 0x33f04u)),
                          -readF32(addGuestOffset(self, 0x33f00u)));
    if (curve < cZero) {
        curve = cZero;
    } else if (curve > cOne) {
        curve = cOne;
    }

    const f32 result = std::fmaf(maxVal - minVal, curve, minVal) * scaleFactor;
    if (outTag != nullptr) {
        writeU32(outTag, outTagVal);
    }
    return result;
#endif
}

void updateGridUniforms_035b6c04(u8* self, u8* targetParam) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)targetParam;
#else
    u8* const lockPtr = addGuestOffset(self, 0x04u);
    callVoid(kFnLockMutex, lockPtr);

    u8* const subMgr = callPtr(kFnGetSubMgr, readGuestPtr(kGlobalSystemMgrPtrAddr));
    u8* const resMgr = readPtr(addGuestOffset(subMgr, 0x20u));
    const u32 count = readU32(addGuestOffset(self, 0x58u));

    if (count != 0u) {
        const f32 cQuatScale = readGuestF32(kConstQuatScaleF32Addr);
        const f32 cHeightScale = readGuestF32(kConstHeightScaleF32Addr);
        const f32 cMaxU16 = readGuestF32(kConstMaxU16F32Addr);
        const f32 cMaxU8 = constMaxU8F32();
        const f32 cPad = readGuestF32(kConstPadF32Addr);
        const f32 cNormalWeight = readGuestF32(kConstNormalWeightF32Addr);
        const f32 cZero = constZeroF32();
        const f32 cOne = constOneF32();
        const f64 dSignedBias = constSignedBiasF64();
        const f64 dUnsignedBias = constUnsignedBiasF64();

        u32 iter = 0u;
        while (iter < count && static_cast<s32>(iter) < readS32(addGuestOffset(self, 0x32ea8u))) {
            const u32 cellIdx = static_cast<u32>(readU16(addGuestOffset(self, 0x5cu + iter * 4u)));
            const u32 row = cellIdx / static_cast<u32>(kGridDim);
            const u32 col = cellIdx % static_cast<u32>(kGridDim);
            u8* const cellArray = readPtr(addGuestOffset(self, 0x85cu));
            u8* const cell =
                addGuestOffset(cellArray, row * kGridRowStride + col * kGridCellStride);
            const u8* const cellData = readPtr(addGuestOffset(cell, 0x0cu));

            u8* const resA = callPtr(kFnGetResA, resMgr, readS8(addGuestOffset(cellData, 0x35u)));
            const u8* const resB =
                callPtr(kFnGetResB, resMgr, readS8(addGuestOffset(cellData, 0x36u)));
            const u8* const resC =
                callPtr(kFnGetResC, resMgr, readS8(addGuestOffset(cellData, 0x37u)));

            const s32 clearSize = readS32(addGuestOffset(self, 0x32eb0u));
            u8* const buf = readPtr(addGuestOffset(self, 0x32eb4u));
            if (clearSize > 0) {
                clearCacheLines(buf, clearSize);
            }

            const f32 rawHeight =
                static_cast<f32>(u32ToF64Sub(static_cast<u32>(readU16(addGuestOffset(cell, 0x10u))),
                                             dUnsignedBias)) /
                cMaxU16;
            const f32 waveArg =
                cOne / ((rawHeight * cHeightScale) * readF32(addGuestOffset(self, 0x32edcu)));
            const f64 waveVal = callF64(kFnCalcWaveFactor, targetParam, waveArg);

            const s32 cx = readS16(addGuestOffset(cell, 0x00u));
            const s32 cz = readS16(addGuestOffset(cell, 0x04u));
            const f32 minX = static_cast<f32>(s32ToF64Sub(static_cast<u32>(cx), dSignedBias));
            const f32 maxX =
                static_cast<f32>(s32ToF64Sub(static_cast<u32>(wrappingAddS32(cx, 3)), dSignedBias));
            const f32 minZ = static_cast<f32>(s32ToF64Sub(static_cast<u32>(cz), dSignedBias));
            const f32 maxZ =
                static_cast<f32>(s32ToF64Sub(static_cast<u32>(wrappingAddS32(cz, 3)), dSignedBias));
            writeF32(addGuestOffset(buf, 0x00u), maxX - minX);
            writeF32(addGuestOffset(buf, 0x04u), maxZ - minZ);
            writeF32(addGuestOffset(buf, 0x08u), minX);
            writeF32(addGuestOffset(buf, 0x0cu), minZ);

            const f32 padMinX = minX - cPad;
            const f32 padMaxX = maxX + cPad;
            const f32 padMinZ = minZ - cPad;
            const f32 padMaxZ = maxZ + cPad;
            const u8* const regionBase = readPtr(addGuestOffset(readPtr(self), 0x08u));
            for (u32 regIdx = 0u; regIdx < 3u; ++regIdx) {
                const u8* const region = addGuestOffset(regionBase, regIdx * 0x348u);
                if (readF32(addGuestOffset(region, 0x310u)) < padMinX &&
                    padMaxX < readF32(addGuestOffset(region, 0x318u)) &&
                    readF32(addGuestOffset(region, 0x314u)) < padMinZ &&
                    padMaxZ < readF32(addGuestOffset(region, 0x31cu))) {
                    const f32 sx = readF32(addGuestOffset(region, 0x320u));
                    const f32 sz = readF32(addGuestOffset(region, 0x324u));
                    const f32 ox = readF32(addGuestOffset(region, 0x328u));
                    const f32 oz = readF32(addGuestOffset(region, 0x32cu));
                    const f32 u0 = std::fmaf(minX, sx, ox);
                    const f32 u1 = std::fmaf(maxX, sx, ox);
                    const f32 v0 = std::fmaf(minZ, sz, oz);
                    const f32 v1 = std::fmaf(maxZ, sz, oz);
                    writeF32(addGuestOffset(buf, 0x10u), u1 - u0);
                    writeF32(addGuestOffset(buf, 0x14u), v1 - v0);
                    writeF32(addGuestOffset(buf, 0x18u), u0);
                    writeF32(addGuestOffset(buf, 0x1cu), v0);
                    break;
                }
            }

            const u32 flags = readU32(addGuestOffset(cell, 0x08u));
            const bool isSpecial = ((flags & 0x200u) != 0u) || ((flags & 0x420u) == 0x420u);
            const f32 waveDiff = static_cast<f32>(static_cast<f64>(cOne) - waveVal);
            writeF32(addGuestOffset(buf, 0x20u), waveDiff * waveDiff);
            writeF32(addGuestOffset(buf, 0x24u), isSpecial ? cZero : cNormalWeight);
            copyU32(addGuestOffset(buf, 0x28u), addGuestOffset(cellData, 0x20u));
            copyGuestU32(addGuestOffset(buf, 0x2cu), kGlobalFlagParamBAddr);
            copyU32(addGuestOffset(buf, 0x30u), addGuestOffset(cellData, 0x30u));
            if ((readU32(addGuestOffset(cell, 0x08u)) & 0x10000u) != 0u) {
                copyGuestU32(addGuestOffset(buf, 0x34u), kGlobalFlagParamCAddr);
            } else {
                writeF32(addGuestOffset(buf, 0x34u), cZero);
            }
            writeF32(addGuestOffset(buf, 0x38u), cZero);
            writeF32(addGuestOffset(buf, 0x3cu), cZero);

            if (resA != nullptr) {
                botw::GuestLocal<std::array<u8, 16>> baseQuat{};
                writeF32(addGuestOffset(baseQuat.ptr()->data(), 0x00u), cZero);
                writeF32(addGuestOffset(baseQuat.ptr()->data(), 0x04u), cZero);
                writeF32(addGuestOffset(baseQuat.ptr()->data(), 0x08u), cZero);
                writeF32(addGuestOffset(baseQuat.ptr()->data(), 0x0cu), cOne);

                botw::GuestLocal<std::array<u8, 16>> colorA{};
                botw::GuestLocal<std::array<u8, 16>> colorB{};
                for (u32 c = 0u; c < 4u; ++c) {
                    writeF32(addGuestOffset(colorA.ptr()->data(), c * 4u),
                             u8ToNorm(readU8(addGuestOffset(cellData, 0x2cu + c)), dUnsignedBias,
                                      cMaxU8));
                    writeF32(addGuestOffset(colorB.ptr()->data(), c * 4u),
                             u8ToNorm(readU8(addGuestOffset(cellData, 0x28u + c)), dUnsignedBias,
                                      cMaxU8));
                }

                const f32 rangeHeight =
                    (static_cast<f32>(u32ToF64Sub(
                         static_cast<u32>(readU16(addGuestOffset(cell, 0x10u))), dUnsignedBias)) /
                     cMaxU16) *
                    cHeightScale;
                callVoid(kFnDrawDebugRange, subMgr, baseQuat.ptr()->data(), colorB.ptr()->data(),
                         static_cast<u32>(readU8(addGuestOffset(cellData, 0x3cu))), rangeHeight);

                botw::GuestLocal<std::array<u8, 16>> outQuat{};
                const f32 quatT =
                    u8ToNorm(readU8(addGuestOffset(cellData, 0x24u)), dUnsignedBias, cMaxU8) *
                    cQuatScale;
                callVoid(kFnLerpQuatfSafe, outQuat.ptr()->data(), addGuestOffset(resA, 0xd8u),
                         baseQuat.ptr()->data(), quatT);

                for (u32 w = 0u; w < 4u; ++w) {
                    copyU32(addGuestOffset(buf, 0x40u + w * 4u),
                            addGuestOffset(colorA.ptr()->data(), w * 4u));
                    copyU32(addGuestOffset(buf, 0x50u + w * 4u),
                            addGuestOffset(outQuat.ptr()->data(), w * 4u));
                }
                copyU32(addGuestOffset(buf, 0x60u), addGuestOffset(resA, 0xf4u));
                copyU32(addGuestOffset(buf, 0x64u), addGuestOffset(resA, 0x104u));
                writeF32(addGuestOffset(buf, 0x68u),
                         u8ToNorm(readU8(addGuestOffset(cellData, 0x05u)), dUnsignedBias, cMaxU8));
                writeF32(addGuestOffset(buf, 0x6cu),
                         u8ToNorm(readU8(addGuestOffset(cellData, 0x06u)), dUnsignedBias, cMaxU8));
            }

            if (resB != nullptr) {
                copyU32(addGuestOffset(buf, 0x70u), addGuestOffset(resB, 0xb4u));
                copyU32(addGuestOffset(buf, 0x74u), addGuestOffset(resB, 0xb8u));
                copyU32(addGuestOffset(buf, 0x78u), addGuestOffset(resB, 0xbcu));
                writeF32(addGuestOffset(buf, 0x7cu),
                         static_cast<f32>(
                             s32ToF64Sub(readU32(addGuestOffset(resB, 0xa4u)), dSignedBias)));
                copyU32(addGuestOffset(buf, 0x80u), addGuestOffset(resB, 0xd0u));
                copyU32(addGuestOffset(buf, 0x84u), addGuestOffset(resB, 0xd4u));
                copyU32(addGuestOffset(buf, 0x88u), addGuestOffset(resB, 0xd8u));
                copyU32(addGuestOffset(buf, 0x8cu), addGuestOffset(resB, 0xecu));
                const f32 b11c = readF32(addGuestOffset(resB, 0x11cu));
                const f32 b12c = readF32(addGuestOffset(resB, 0x12cu));
                writeF32(addGuestOffset(buf, 0x90u), b11c);
                writeF32(addGuestOffset(buf, 0x94u), b11c * b12c);
                copyU32(addGuestOffset(buf, 0x98u), addGuestOffset(resB, 0x13cu));
                writeF32(addGuestOffset(buf, 0x9cu), cZero);
                const f32 b0fc = readF32(addGuestOffset(resB, 0xfcu));
                copyU32(addGuestOffset(buf, 0xa0u), addGuestOffset(resB, 0x10cu));
                writeF32(addGuestOffset(buf, 0xa4u), b0fc * cPad);
                copyU32(addGuestOffset(buf, 0xa8u), addGuestOffset(resB, 0x14cu));
                writeF32(addGuestOffset(buf, 0xacu), cZero);
            }

            if (resC != nullptr) {
                copyU32(addGuestOffset(buf, 0xb0u), addGuestOffset(resC, 0xd0u));
                copyU32(addGuestOffset(buf, 0xb4u), addGuestOffset(resC, 0xe0u));
                copyU32(addGuestOffset(buf, 0xb8u), addGuestOffset(resC, 0xf0u));
                copyU32(addGuestOffset(buf, 0xbcu), addGuestOffset(resC, 0x100u));
                copyGuestU32(addGuestOffset(buf, 0xc0u), kGlobalResCParamAAddr);
                copyGuestU32(addGuestOffset(buf, 0xc4u), kGlobalResCParamBAddr);
                copyU32(addGuestOffset(buf, 0xc8u), addGuestOffset(resC, 0xc0u));
                writeF32(addGuestOffset(buf, 0xccu), readF32(addGuestOffset(resC, 0x110u)) - cOne);
                copyU32(addGuestOffset(buf, 0xd0u), addGuestOffset(resC, 0xa4u));
                copyU32(addGuestOffset(buf, 0xd4u), addGuestOffset(resC, 0xa8u));
                copyU32(addGuestOffset(buf, 0xd8u), addGuestOffset(resC, 0xacu));
                copyU32(addGuestOffset(buf, 0xdcu), addGuestOffset(resC, 0xb0u));
            }

            if (resA != nullptr) {
                const s32 idSigned = readS8(addGuestOffset(cellData, 0x35u));
                const u32 idUnsigned = static_cast<u32>(idSigned);
                const u32 tableStride = static_cast<u32>(wrappingMulS32(idSigned, 0x300));
                const u32 flagsNow = readU32(addGuestOffset(cell, 0x08u));
                const bool specialNow =
                    ((flagsNow & 0x200u) != 0u) || ((flagsNow & 0x420u) == 0x420u);
                const u32 srcOffA = specialNow ? 0x000u : 0x180u;
                const u32 srcOffB = specialNow ? 0x0c0u : 0x240u;
                copyTableAPair(buf, idUnsigned, tableStride, srcOffA, srcOffB);
            }

            if ((readU32(addGuestOffset(cell, 0x08u)) & 0x00800000u) != 0u) {
                copyVec4Blocks(buf, 0x270u, kGlobalTableBPtrAddr, 5u);
            }

            if ((readU32(addGuestOffset(cell, 0x08u)) & 0x01000000u) != 0u) {
                const u8* const dataNow = readPtr(addGuestOffset(cell, 0x0cu));
                const u32 scaled = static_cast<u32>(readU8(addGuestOffset(dataNow, 0x3du))) * 3u;
                writeF32(addGuestOffset(buf, 0xe0u),
                         static_cast<f32>(s32ToF64Sub(scaled, dSignedBias)));
                writeF32(addGuestOffset(buf, 0xe4u), cZero);
                writeF32(addGuestOffset(buf, 0xe8u), cZero);
                writeF32(addGuestOffset(buf, 0xecu), cZero);
                copyVec4Blocks(buf, 0x2c0u, kGlobalTableCPtrAddr, 6u);
            }

            const u32 slotCount = readU32(addGuestOffset(self, 0x32ea8u));
            u8* slot = readPtr(addGuestOffset(self, 0x32eacu));
            if (iter < slotCount) {
                slot = addGuestOffset(slot, iter * 0x2cu);
            }
            callVoid(kFnBindUniformSlot, slot, 0u);
            callVoid(kFnUploadUniformSlot, slot, readU32(addGuestOffset(slot, 0x04u)), 0u, buf, 0u,
                     1u, 800u);

            botw::GuestLocal<std::array<u8, 12>> drawDesc{};
            const u32 desc0 = readU32(addGuestOffset(slot, 0x14u));
            const u32 desc1 = readU32(addGuestOffset(slot, 0x0cu)) *
                                  static_cast<u32>(readU8(addGuestOffset(slot, 0x21u))) *
                                  static_cast<u32>(readU16(addGuestOffset(slot, 0x24u))) +
                              readU32(addGuestOffset(slot, 0x18u));
            const u32 desc2 = readU32(addGuestOffset(slot, 0x1cu));
            writeU32(addGuestOffset(drawDesc.ptr()->data(), 0x00u), desc0);
            writeU32(addGuestOffset(drawDesc.ptr()->data(), 0x04u), desc1);
            writeU32(addGuestOffset(drawDesc.ptr()->data(), 0x08u), desc2);
            callVoid(kFnSubmitDrawDesc, drawDesc.ptr()->data(),
                     readU32(addGuestOffset(slot, 0x08u)));

            ++iter;
        }
    }

    writeGuestU8(kGlobalDirtyFlagAddr, 0u);
    callVoid(kFnUnlockMutex, lockPtr);
#endif
}

void updateGridSubCells_035b8070(u8* self, const u8* pos, s32 maskSelect, s32 checkFlag, f32 radius,
                                 f32 blend) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)pos;
    (void)maskSelect;
    (void)checkFlag;
    (void)radius;
    (void)blend;
#else
    u8* const lockPtr = addGuestOffset(self, 0x04u);
    callVoid(kFnLockMutex, lockPtr);

    const f32 cHalf = constHalfF32();
    const f32 cCellSize = constCellSizeF32();
    const f32 cZero = constZeroF32();
    const f32 cOne = constOneF32();
    const f64 dSignedBias = constSignedBiasF64();
    const f64 dUnsignedBias = constUnsignedBiasF64();

    const f32 halfRadius = radius * cHalf;
    const f32 px = readF32(addGuestOffset(pos, 0x00u));
    const f32 pz = readF32(addGuestOffset(pos, 0x04u));
    const s32 originX = readS32(addGuestOffset(self, kGridOriginXOffset));
    const s32 originZ = readS32(addGuestOffset(self, kGridOriginZOffset));
    const s32 ringX = readS32(addGuestOffset(self, kGridRingXOffset));
    const s32 ringZ = readS32(addGuestOffset(self, kGridRingZOffset));

    s32 minX = wrappingAddS32(
        wrappingSubS32(floorToInt((px - halfRadius) / cCellSize, cZero, dSignedBias), originX),
        kGridHalfDim);
    if (minX < 0) {
        minX = 0;
    }
    s32 minZ = wrappingAddS32(
        wrappingSubS32(floorToInt((pz - halfRadius) / cCellSize, cZero, dSignedBias), originZ),
        kGridHalfDim);
    if (minZ < 0) {
        minZ = 0;
    }
    s32 maxX = wrappingAddS32(
        wrappingSubS32(floorToInt((px + halfRadius) / cCellSize, cZero, dSignedBias), originX),
        kGridHalfDim);
    if (maxX > kGridMaxIndex) {
        maxX = kGridMaxIndex;
    }
    s32 maxZ = wrappingAddS32(
        wrappingSubS32(floorToInt((pz + halfRadius) / cCellSize, cZero, dSignedBias), originZ),
        kGridHalfDim);
    if (maxZ > kGridMaxIndex) {
        maxZ = kGridMaxIndex;
    }

    const s32 countX = wrappingAddS32(wrappingSubS32(maxX, minX), 1);
    const s32 countZ = wrappingAddS32(wrappingSubS32(maxZ, minZ), 1);

    if (countZ > 0 && countX > 0) {
        const f32 cSubOffset = readGuestF32(kConstSubCellOffsetF32Addr);
        const f32 cThreshold = constQuarterF32();
        const f32 cMaxU8 = constMaxU8F32();
        const f32 baseBlend = cOne - blend;
        const u32 maskOff = (maskSelect == 0) ? 0x12u : 0x14u;

        std::array<f32, 4> offX{};
        std::array<f32, 4> offZ{};
        for (u32 i = 0u; i < 4u; ++i) {
            offX[i] = readGuestF32(kConstSubOffsetsXAddr + i * 4u);
            offZ[i] = readGuestF32(kConstSubOffsetsZAddr + i * 4u);
        }

        for (s32 dz = 0; dz < countZ; ++dz) {
            for (s32 dx = 0; dx < countX; ++dx) {
                const s32 row = wrappingAddS32(wrappingAddS32(dz, minZ), ringZ) % kGridDim;
                const s32 col = wrappingAddS32(wrappingAddS32(dx, minX), ringX) % kGridDim;
                const u32 cellOffset =
                    kGridCellsOffset + static_cast<u32>(wrappingAddS32(
                                           wrappingMulS32(row, static_cast<s32>(kGridRowStride)),
                                           wrappingMulS32(col, static_cast<s32>(kGridCellStride))));
                const u8* const cell = addGuestOffset(self, cellOffset);
                if ((readU32(addGuestOffset(cell, 0x08u)) & 1u) == 0u) {
                    continue;
                }

                u8* const cellData = readPtr(addGuestOffset(cell, 0x0cu));
                const f32 cellBaseX = static_cast<f32>(s32ToF64Sub(
                    static_cast<u32>(readS16(addGuestOffset(cell, 0x00u))), dSignedBias));
                const f32 cellBaseZ = static_cast<f32>(s32ToF64Sub(
                    static_cast<u32>(readS16(addGuestOffset(cell, 0x04u))), dSignedBias));

                u32 bitIdx = 0u;
                for (std::size_t iy = 0u; iy < 4u; ++iy) {
                    const f32 rowBaseX = std::fmaf(offX[iy], cCellSize, cellBaseX) + cSubOffset;
                    const f32 rowBaseZ = std::fmaf(offZ[iy], cCellSize, cellBaseZ) + cSubOffset;
                    for (std::size_t ix = 0u; ix < 4u; ++ix, ++bitIdx) {
                        const u16 bitMask = static_cast<u16>(1u << bitIdx);
                        if ((readU16(addGuestOffset(cellData, maskOff)) & bitMask) == 0u) {
                            continue;
                        }

                        const f32 subX = std::fmaf(offX[ix] * cHalf, cThreshold, rowBaseX);
                        const f32 subZ = std::fmaf(offZ[ix] * cHalf, cThreshold, rowBaseZ);
                        botw::GuestLocal<std::array<u8, 8>> subPos{};
                        writeF32(addGuestOffset(subPos.ptr()->data(), 0x00u), subX);
                        writeF32(addGuestOffset(subPos.ptr()->data(), 0x04u), subZ);

                        const f32 diffZ = readF32(addGuestOffset(pos, 0x04u)) - subZ;
                        const f32 diffX = readF32(addGuestOffset(pos, 0x00u)) - subX;
                        const f32 distSq = std::fmaf(diffX, diffX, diffZ * diffZ);
                        const f32 dist = (distSq > cZero)
                                             ? (invSqrt(distSq, cCellSize, cHalf) * distSq)
                                             : (cZero * distSq);
                        f32 val = std::fmaf(dist / halfRadius, blend, baseBlend);
                        if (val < cZero) {
                            val = cZero;
                        } else if (val > cOne) {
                            val = cOne;
                        }

                        u16 mask = readU16(addGuestOffset(cellData, maskOff));
                        if (val > cThreshold) {
                            mask = static_cast<u16>(mask | bitMask);
                        } else {
                            mask = static_cast<u16>(mask & static_cast<u16>(~bitMask));
                        }
                        writeU16(addGuestOffset(cellData, maskOff), mask);

                        u8* const queryHolder = readPtr(addGuestOffset(readPtr(self), 0x10u));
                        u8* const queryTarget = readPtr(addGuestOffset(queryHolder, 0x18u));
                        const f64 sampleVal =
                            callF64(kFnSampleSurface, queryTarget, subPos.ptr()->data());
                        if (checkFlag != 0 && sampleVal > static_cast<f64>(cThreshold) &&
                            !(val > cThreshold)) {
                            const f32 h = u8ToNorm(readU8(addGuestOffset(cellData, 0x24u)),
                                                   dUnsignedBias, cMaxU8);
                            if (h > cThreshold) {
                                u8* const counterPtr = addGuestOffset(self, 0x33f40u);
                                writeF32(counterPtr, readF32(counterPtr) + cOne);
                                callVoid(kFnOnSubCellCleared, self, subPos.ptr()->data());
                            }
                        }
                    }
                }
            }
        }
    }

    callVoid(kFnUnlockMutex, lockPtr);
#endif
}

u32 queryGridSubCellOverlap_035b8e80(u8* self, u8* outHit, const u8* pos, f32 radius) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outHit;
    (void)pos;
    (void)radius;
    return 0u;
#else
    u8* const lockPtr = addGuestOffset(self, 0x04u);
    callVoid(kFnLockMutex, lockPtr);

    const f32 cCellSize = constCellSizeF32();
    const f32 cZero = constZeroF32();
    const f64 dSignedBias = constSignedBiasF64();

    const f32 px = readF32(addGuestOffset(pos, 0x00u));
    const f32 pz = readF32(addGuestOffset(pos, 0x04u));
    const s32 originX = readS32(addGuestOffset(self, kGridOriginXOffset));
    const s32 originZ = readS32(addGuestOffset(self, kGridOriginZOffset));
    const s32 ringX = readS32(addGuestOffset(self, kGridRingXOffset));
    const s32 ringZ = readS32(addGuestOffset(self, kGridRingZOffset));

    s32 minX = wrappingAddS32(
        wrappingSubS32(floorToInt((px - radius) / cCellSize, cZero, dSignedBias), originX),
        kGridHalfDim);
    if (minX < 0) {
        minX = 0;
    }
    s32 minZ = wrappingAddS32(
        wrappingSubS32(floorToInt((pz - radius) / cCellSize, cZero, dSignedBias), originZ),
        kGridHalfDim);
    if (minZ < 0) {
        minZ = 0;
    }
    s32 maxX = wrappingAddS32(
        wrappingSubS32(floorToInt((px + radius) / cCellSize, cZero, dSignedBias), originX),
        kGridHalfDim);
    if (maxX > kGridMaxIndex) {
        maxX = kGridMaxIndex;
    }
    s32 maxZ = wrappingAddS32(
        wrappingSubS32(floorToInt((pz + radius) / cCellSize, cZero, dSignedBias), originZ),
        kGridHalfDim);
    if (maxZ > kGridMaxIndex) {
        maxZ = kGridMaxIndex;
    }

    if (minX == 0 || minZ == 0 || maxX == kGridMaxIndex || maxZ == kGridMaxIndex) {
        callVoid(kFnUnlockMutex, lockPtr);
        return 0u;
    }

    const s32 countX = wrappingAddS32(wrappingSubS32(maxX, minX), 1);
    const s32 countZ = wrappingAddS32(wrappingSubS32(maxZ, minZ), 1);

    if (countZ > 0 && countX > 0) {
        const f32 cHalf = constHalfF32();
        const f32 cQuarter = constQuarterF32();
        const f32 cEighth = constEighthF32();

        for (s32 dz = 0; dz < countZ; ++dz) {
            for (s32 dx = 0; dx < countX; ++dx) {
                const s32 row = wrappingAddS32(wrappingAddS32(dz, minZ), ringZ) % kGridDim;
                const s32 col = wrappingAddS32(wrappingAddS32(dx, minX), ringX) % kGridDim;
                const u32 cellOffset =
                    kGridCellsOffset + static_cast<u32>(wrappingAddS32(
                                           wrappingMulS32(row, static_cast<s32>(kGridRowStride)),
                                           wrappingMulS32(col, static_cast<s32>(kGridCellStride))));
                const u8* const cell = addGuestOffset(self, cellOffset);
                const u32 flags = readU32(addGuestOffset(cell, 0x08u));
                if ((flags & 1u) == 0u || ((flags >> 2u) & 1u) == 0u) {
                    callVoid(kFnUnlockMutex, lockPtr);
                    return 0u;
                }

                const u8* const cellData = readPtr(addGuestOffset(cell, 0x0cu));
                if (readU16(addGuestOffset(cellData, 0x12u)) != 0xffffu) {
                    for (u32 bitIdx = 0u; bitIdx < 16u; ++bitIdx) {
                        const u16 bitMask = static_cast<u16>(1u << bitIdx);
                        if ((readU16(addGuestOffset(cellData, 0x12u)) & bitMask) == 0u) {
                            const f32 cellX = static_cast<f32>(
                                s32ToF64Sub(static_cast<u32>(readS16(addGuestOffset(cell, 0x00u))),
                                            dSignedBias));
                            const f32 cellZ = static_cast<f32>(
                                s32ToF64Sub(static_cast<u32>(readS16(addGuestOffset(cell, 0x04u))),
                                            dSignedBias));
                            const f32 bx0 =
                                static_cast<f32>(s32ToF64Sub((bitIdx >> 2u) & 1u, dSignedBias));
                            const f32 bx1 = static_cast<f32>(s32ToF64Sub(bitIdx & 1u, dSignedBias));
                            const f32 bz0 = static_cast<f32>(s32ToF64Sub(
                                static_cast<u32>(static_cast<s32>(bitIdx) >> 3), dSignedBias));
                            const f32 bz1 =
                                static_cast<f32>(s32ToF64Sub((bitIdx & 3u) >> 1u, dSignedBias));

                            const f32 localX = std::fmaf(cHalf, bx0, cQuarter * bx1) + cEighth;
                            const f32 localZ = std::fmaf(cHalf, bz0, cQuarter * bz1) + cEighth;
                            const f32 subX = std::fmaf(cCellSize, localX, cellX);
                            const f32 subZ = std::fmaf(cCellSize, localZ, cellZ);
                            const f32 diffZ = subZ - readF32(addGuestOffset(pos, 0x04u));
                            const f32 diffX = subX - readF32(addGuestOffset(pos, 0x00u));
                            const f32 distSq = std::fmaf(diffX, diffX, diffZ * diffZ);
                            const f32 dist = (distSq > cZero)
                                                 ? (invSqrt(distSq, cCellSize, cHalf) * distSq)
                                                 : (cZero * distSq);
                            if (dist < radius) {
                                writeU8(outHit, 1u);
                                callVoid(kFnUnlockMutex, lockPtr);
                                return 1u;
                            }
                        }
                    }
                }
            }
        }
    }

    writeU8(outHit, 0u);
    callVoid(kFnUnlockMutex, lockPtr);
    return 1u;
#endif
}

void scrollGridAndResetCells_035be6ac(u8* gridCells, u8* ringOffset, u8* worldOrigin,
                                      const u8* targetOrigin, u8* auxGrid) {
    const f32 cZero = constZeroF32();
    const f32 cOne = constOneF32();

    const s32 dx = wrappingSubS32(readS32(addGuestOffset(targetOrigin, 0x00u)),
                                  readS32(addGuestOffset(worldOrigin, 0x00u)));
    if (dx < 0) {
        u32 remaining = (dx < -1) ? (0u - static_cast<u32>(dx)) : 1u;
        s32 step = -1;
        do {
            s32 col = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x00u)), step) % kGridDim;
            if (col < 0) {
                col += kGridDim;
            }
            for (s32 row = 0; row < kGridDim; ++row) {
                const u32 cellOff = static_cast<u32>(row) * kGridRowStride +
                                    static_cast<u32>(col) * kGridCellStride;
                const u32 auxOff =
                    static_cast<u32>(row) * kAuxRowStride + static_cast<u32>(col) * kAuxEntryStride;
                resetCell(addGuestOffset(gridCells, cellOff), addGuestOffset(auxGrid, auxOff),
                          cZero, cOne);
            }
            --remaining;
            step = wrappingSubS32(step, 1);
        } while (remaining != 0u);

        writeS32(addGuestOffset(worldOrigin, 0x00u),
                 wrappingAddS32(readS32(addGuestOffset(worldOrigin, 0x00u)), dx));
        s32 newOffX = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x00u)), dx) % kGridDim;
        if (newOffX < 0) {
            newOffX += kGridDim;
        }
        writeS32(addGuestOffset(ringOffset, 0x00u), newOffX);
    } else if (dx > 0) {
        for (s32 step = 0; step < dx; ++step) {
            const s32 col =
                wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x00u)), step) % kGridDim;
            for (s32 row = 0; row < kGridDim; ++row) {
                const u32 cellOff = static_cast<u32>(row) * kGridRowStride +
                                    static_cast<u32>(col) * kGridCellStride;
                const u32 auxOff =
                    static_cast<u32>(row) * kAuxRowStride + static_cast<u32>(col) * kAuxEntryStride;
                resetCell(addGuestOffset(gridCells, cellOff), addGuestOffset(auxGrid, auxOff),
                          cZero, cOne);
            }
        }

        writeS32(addGuestOffset(worldOrigin, 0x00u),
                 wrappingAddS32(readS32(addGuestOffset(worldOrigin, 0x00u)), dx));
        s32 newOffX = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x00u)), dx) % kGridDim;
        if (newOffX < 0) {
            newOffX += kGridDim;
        }
        writeS32(addGuestOffset(ringOffset, 0x00u), newOffX);
    }

    const s32 dz = wrappingSubS32(readS32(addGuestOffset(targetOrigin, 0x04u)),
                                  readS32(addGuestOffset(worldOrigin, 0x04u)));
    if (dz < 0) {
        u32 remaining = (dz < -1) ? (0u - static_cast<u32>(dz)) : 1u;
        s32 step = -1;
        do {
            s32 row = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x04u)), step) % kGridDim;
            if (row < 0) {
                row += kGridDim;
            }
            for (s32 col = 0; col < kGridDim; ++col) {
                const u32 cellOff = static_cast<u32>(row) * kGridRowStride +
                                    static_cast<u32>(col) * kGridCellStride;
                const u32 auxOff =
                    static_cast<u32>(row) * kAuxRowStride + static_cast<u32>(col) * kAuxEntryStride;
                resetCell(addGuestOffset(gridCells, cellOff), addGuestOffset(auxGrid, auxOff),
                          cZero, cOne);
            }
            --remaining;
            step = wrappingSubS32(step, 1);
        } while (remaining != 0u);

        writeS32(addGuestOffset(worldOrigin, 0x04u),
                 wrappingAddS32(readS32(addGuestOffset(worldOrigin, 0x04u)), dz));
        s32 newOffZ = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x04u)), dz) % kGridDim;
        if (newOffZ < 0) {
            newOffZ += kGridDim;
        }
        writeS32(addGuestOffset(ringOffset, 0x04u), newOffZ);
    } else if (dz > 0) {
        for (s32 step = 0; step < dz; ++step) {
            const s32 row =
                wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x04u)), step) % kGridDim;
            for (s32 col = 0; col < kGridDim; ++col) {
                const u32 cellOff = static_cast<u32>(row) * kGridRowStride +
                                    static_cast<u32>(col) * kGridCellStride;
                const u32 auxOff =
                    static_cast<u32>(row) * kAuxRowStride + static_cast<u32>(col) * kAuxEntryStride;
                resetCell(addGuestOffset(gridCells, cellOff), addGuestOffset(auxGrid, auxOff),
                          cZero, cOne);
            }
        }

        writeS32(addGuestOffset(worldOrigin, 0x04u),
                 wrappingAddS32(readS32(addGuestOffset(worldOrigin, 0x04u)), dz));
        s32 newOffZ = wrappingAddS32(readS32(addGuestOffset(ringOffset, 0x04u)), dz) % kGridDim;
        if (newOffZ < 0) {
            newOffZ += kGridDim;
        }
        writeS32(addGuestOffset(ringOffset, 0x04u), newOffZ);
    }
}

} // namespace ksys

BOTW_EXPORT(0x035af91c, &ksys::evalCellFactor_035af91c);
BOTW_EXPORT(0x035b6c04, &ksys::updateGridUniforms_035b6c04);
BOTW_EXPORT(0x035b8070, &ksys::updateGridSubCells_035b8070);
BOTW_EXPORT(0x035b8e80, &ksys::queryGridSubCellOverlap_035b8e80);
BOTW_EXPORT(0x035be6ac, &ksys::scrollGridAndResetCells_035be6ac);
