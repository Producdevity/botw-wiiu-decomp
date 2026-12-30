// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_03692c04p4 {

constexpr u32 kComputeIntervalRangesAddr = 0x03683990u;
constexpr u32 kMovePendingHandleAddr = 0x03688320u;
constexpr u32 kCellCtorAddr = 0x03688dfcu;
constexpr u32 kReadFieldU32At14Addr = 0x03693c24u;
constexpr u32 kReadFieldU32At10Addr = 0x03693c94u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kConvertS64ToF64Addr = 0x04211484u;
constexpr u32 kConvertF64ToU64Addr = 0x04211720u;

constexpr u32 kZeroConstAddr = 0x10303e78u;
constexpr u32 kOneConstAddr = 0x10303e7cu;
constexpr u32 kHalfConstAddr = 0x10303e84u;
constexpr u32 kUnsignedBiasConstAddr = 0x10303e88u;
constexpr u32 kSignedBiasConstAddr = 0x10303e90u;
constexpr u32 kXShifterVtableAddr = 0x10303eacu;
constexpr u32 kZShifterVtableAddr = 0x10303ec4u;
constexpr u32 kPendingKeyAddr = 0x10303fdcu;
constexpr u32 kTickScaleAddr = 0x10304040u;
constexpr u32 kQuantScaleConstAddr = 0x10304048u;
constexpr u32 kCoordScaleConstAddr = 0x1030404cu;
constexpr u32 kEdgeEpsConstAddr = 0x10304050u;
constexpr u32 kShiftEpsConstAddr = 0x10304084u;
constexpr u32 kSysMgrGlobalAddr = 0x1047bf14u;
constexpr u32 kSystemTickGlobalAddr = 0x1054ab18u;

struct PendingHandlePairP4 {
    botw::gptr<u8> entry;
    u8 dirty;
    u8 pad[3];
};
BOTW_CHECK_SIZE(PendingHandlePairP4, 0x08);
BOTW_CHECK_OFFSET(PendingHandlePairP4, dirty, 0x04);

struct ClipmapAxisShifterP4 {
    botw::gptr<u8> srcCells;
    botw::gptr<u8> srcStates;
    botw::gptr<u8> srcAges;
    botw::gptr<u8> dstCells;
    botw::gptr<u8> dstStates;
    botw::gptr<u8> dstAges;
    botw::be<u32> vtable;
};
BOTW_CHECK_SIZE(ClipmapAxisShifterP4, 0x1c);
BOTW_CHECK_OFFSET(ClipmapAxisShifterP4, vtable, 0x18);

struct ClipmapIntervalPairP4 {
    botw::be<s16> lo{};
    botw::be<s16> hi{};
};
BOTW_CHECK_SIZE(ClipmapIntervalPairP4, 0x04);

struct ClipmapIntervalArrayP4 {
    std::array<ClipmapIntervalPairP4, 5> items{};
};
BOTW_CHECK_SIZE(ClipmapIntervalArrayP4, 0x14);

struct ClipmapScratchCellsP4 {
    std::array<u8, 600> data{};
};
BOTW_CHECK_SIZE(ClipmapScratchCellsP4, 600);

struct ClipmapScratchStatesP4 {
    std::array<u8, 400> data{};
};
BOTW_CHECK_SIZE(ClipmapScratchStatesP4, 400);

struct ClipmapScratchAgesP4 {
    std::array<u8, 28> data{};
};
BOTW_CHECK_SIZE(ClipmapScratchAgesP4, 28);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<const botw::be<f64>>(addr));
}

inline s64 readGuestS64(u32 addr) {
    return static_cast<s64>(*botw::guest_to_host<const botw::be<s64>>(addr));
}

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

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
    const botw::be<u16> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS16(u8* ptr, s16 val) {
    const botw::be<s16> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU64(u8* ptr, u64 val) {
    const botw::be<u64> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, u8* val) { writeU32(ptr, toGuestAddr(val)); }

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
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

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtable = readU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtable + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline f32 negF32(f32 value) { return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u); }

inline f32 f32MulStrict(f32 a, f32 b) {
    const volatile f32 prod = a * b;
    return prod;
}

inline f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return (cond >= 0.0f) ? geZero : ltZero; }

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

inline f32 s16ToRawFloat(s16 value, f64 signedBias) {
    return signedWordToFloat(static_cast<u32>(static_cast<s32>(value)), signedBias);
}

inline f32 s16ToFloat(s16 value, f64 signedBias, f32 coordScale) {
    return f32MulStrict(s16ToRawFloat(value, signedBias), coordScale);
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

inline s16 floatToS16(f32 value, f32 quantScale) {
    return clampToS16(ppcFctiwz(static_cast<f64>(f32MulStrict(value, quantScale))));
}

inline u8* allocPoolEntry(u8* pool) {
    const u32 count = readU32(pool + 0x04u);
    const u32 baseAddr = readU32(pool + 0x08u);
    const u32 entryAddr = baseAddr + count * 12u;
    const u32 clearedEnd = readU32(pool + 0x0cu);
    const u32 neededEnd = entryAddr + 12u;
    writeU32(pool + 0x04u, count + 1u);
    if (clearedEnd < neededEnd) {
        const u32 capEnd = baseAddr + readU32(pool + 0x00u) * 12u;
        const u32 alignedNeeded = (neededEnd + 31u) & 0xffffffe0u;
        const u32 newEnd = (alignedNeeded < capEnd) ? alignedNeeded : capEnd;
        u32 line = (clearedEnd + 31u) & 0xffffffe0u;
        const u32 stopLine = newEnd & 0xffffffe0u;
        while (line < stopLine) {
            std::memset(guestPtr(line), 0, 32u);
            line += 32u;
        }
        writeU32(pool + 0x0cu, newEnd);
    }
    return guestPtr(entryAddr);
}

inline u8* lookupNodeSlot(u8* node, const u8* query) {
    const u16 queryType = readU16(query + 0x00u);
    switch (queryType) {
    case 0u: {
        const u32 addr = toGuestAddr(node) + 0x2cu;
        return addr != 0u ? guestPtr(addr) : nullptr;
    }
    case 1u: {
        const u32 addr = toGuestAddr(node) + 0x40u;
        return addr != 0u ? guestPtr(addr) : nullptr;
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

inline bool intervalsDiffer(const u8* oldPair, const u8* newPair, f64 signedBias, f32 coordScale,
                            f32 eps, f32 oneConst, f32& outNewLo) {
    const f32 oLo = s16ToFloat(readS16(oldPair + 0x00u), signedBias, coordScale);
    const f32 nLo = s16ToFloat(readS16(newPair + 0x00u), signedBias, coordScale);
    outNewLo = nLo;
    if (oLo - eps > nLo) {
        const f32 absN = std::fabs(nLo);
        const f32 absO = std::fabs(oLo);
        const f32 maxAbs = ppcFsel(absN - absO, absN, absO);
        const f32 scale = ppcFsel(oneConst - maxAbs, oneConst, maxAbs);
        if (-std::fma(eps, scale, -oLo) > nLo) {
            return true;
        }
    }
    const f32 oHi = s16ToFloat(readS16(oldPair + 0x02u), signedBias, coordScale);
    const f32 nHi = s16ToFloat(readS16(newPair + 0x02u), signedBias, coordScale);
    if (oHi + eps < nHi) {
        const f32 absN = std::fabs(nHi);
        const f32 absO = std::fabs(oHi);
        const f32 maxAbs = ppcFsel(absN - absO, absN, absO);
        const f32 scale = ppcFsel(oneConst - maxAbs, oneConst, maxAbs);
        if (std::fma(eps, scale, oHi) < nHi) {
            return true;
        }
    }
    return false;
}

inline void runAxisShiftPass(u8* shifterPtr, u8* oldIntervals, u8* newIntervals, u32 oldStart,
                             u32 newStart, u32 gridSize, f64 signedBias, f32 coordScale,
                             f32 quantScale, f32 shiftEps, f32 oneConst, f32 paddingBias) {
    const f32 oldStartLo =
        s16ToFloat(readS16(addGuestOffset(oldIntervals, oldStart * 4u)), signedBias, coordScale);
    const f32 newStartLo =
        s16ToFloat(readS16(addGuestOffset(newIntervals, newStart * 4u)), signedBias, coordScale);

    if (oldStartLo < newStartLo) {
        u32 oldIdx = oldStart;
        u32 skipped = 0u;
        if (gridSize != 0u) {
            const f32 targetLo = s16ToFloat(readS16(addGuestOffset(newIntervals, newStart * 4u)),
                                            signedBias, coordScale);
            for (u32 step = 0u; step < gridSize; ++step) {
                const u8* const oPair = addGuestOffset(oldIntervals, oldIdx * 4u);
                const f32 oLo = s16ToFloat(readS16(oPair + 0x00u), signedBias, coordScale);
                if (!(oLo > targetLo)) {
                    const f32 oHi = s16ToFloat(readS16(oPair + 0x02u), signedBias, coordScale);
                    if (!(oHi < targetLo)) {
                        break;
                    }
                }
                oldIdx = (oldIdx + 1u) % gridSize;
                ++skipped;
            }
        }

        const u32 overlapCount = gridSize - skipped;
        u32 curOld = oldIdx;
        u32 curNew = newStart;
        for (u32 k = 0u; k < overlapCount; ++k, ++curOld, ++curNew) {
            const u32 oi = curOld % gridSize;
            const u32 ni = curNew % gridSize;
            const u8* const oPair = addGuestOffset(oldIntervals, oi * 4u);
            const u8* const nPair = addGuestOffset(newIntervals, ni * 4u);
            f32 nLo = 0.0f;
            if (!intervalsDiffer(oPair, nPair, signedBias, coordScale, shiftEps, oneConst, nLo)) {
                vcallAt<void>(shifterPtr, 0x18u, 0x0cu, oi, ni, gridSize);
            } else {
                const f32 oHi = s16ToFloat(readS16(oPair + 0x02u), signedBias, coordScale);
                const f32 startF = ppcFsel(oHi - nLo, oHi, nLo) - paddingBias;
                const f32 endF = s16ToFloat(readS16(nPair + 0x02u), signedBias, coordScale);
                botw::GuestLocal<ClipmapIntervalPairP4> rng;
                rng->lo = floatToS16(startF, quantScale);
                rng->hi = floatToS16(endF, quantScale);
                vcallAt<void>(shifterPtr, 0x18u, 0x14u, rng.ptr(), oi, ni, gridSize);
            }
        }

        if (overlapCount < gridSize) {
            const u32 tailCount = gridSize - overlapCount;
            const f32 negPad = negF32(paddingBias);
            u32 tailOld = oldIdx + overlapCount;
            u32 tailNew = newStart + overlapCount;
            for (u32 k = 0u; k < tailCount; ++k, ++tailOld, ++tailNew) {
                const u32 oi = tailOld % gridSize;
                const u32 ni = tailNew % gridSize;
                const u8* const nPair = addGuestOffset(newIntervals, ni * 4u);
                const f32 nLoRaw = s16ToRawFloat(readS16(nPair + 0x00u), signedBias);
                const f32 startF = std::fma(nLoRaw, coordScale, negPad);
                const f32 endF = s16ToFloat(readS16(nPair + 0x02u), signedBias, coordScale);
                botw::GuestLocal<ClipmapIntervalPairP4> rng;
                rng->lo = floatToS16(startF, quantScale);
                rng->hi = floatToS16(endF, quantScale);
                vcallAt<void>(shifterPtr, 0x18u, 0x14u, rng.ptr(), oi, ni, gridSize);
            }
        }
    } else {
        u32 newIdx = newStart;
        u32 skipped = 0u;
        if (gridSize != 0u) {
            const f32 targetLo = s16ToFloat(readS16(addGuestOffset(oldIntervals, oldStart * 4u)),
                                            signedBias, coordScale);
            for (u32 step = 0u; step < gridSize; ++step) {
                const u8* const nPair = addGuestOffset(newIntervals, newIdx * 4u);
                const f32 nLo = s16ToFloat(readS16(nPair + 0x00u), signedBias, coordScale);
                if (!(nLo > targetLo)) {
                    const f32 nHi = s16ToFloat(readS16(nPair + 0x02u), signedBias, coordScale);
                    if (!(nHi < targetLo)) {
                        break;
                    }
                }
                newIdx = (newIdx + 1u) % gridSize;
                ++skipped;
            }
        }

        const u32 overlapCount = gridSize - skipped;
        u32 curOld = oldStart;
        u32 curNew = newIdx;
        for (u32 k = 0u; k < overlapCount; ++k, ++curOld, ++curNew) {
            const u32 oi = curOld % gridSize;
            const u32 ni = curNew % gridSize;
            const u8* const oPair = addGuestOffset(oldIntervals, oi * 4u);
            const u8* const nPair = addGuestOffset(newIntervals, ni * 4u);
            f32 nLo = 0.0f;
            if (!intervalsDiffer(oPair, nPair, signedBias, coordScale, shiftEps, oneConst, nLo)) {
                vcallAt<void>(shifterPtr, 0x18u, 0x0cu, oi, ni, gridSize);
            } else {
                const f32 oLo = s16ToFloat(readS16(oPair + 0x00u), signedBias, coordScale);
                const f32 nHi = s16ToFloat(readS16(nPair + 0x02u), signedBias, coordScale);
                const f32 endF = ppcFsel(oLo - nHi, nHi, oLo) + paddingBias;
                botw::GuestLocal<ClipmapIntervalPairP4> rng;
                rng->lo = floatToS16(nLo, quantScale);
                rng->hi = floatToS16(endF, quantScale);
                vcallAt<void>(shifterPtr, 0x18u, 0x14u, rng.ptr(), oi, ni, gridSize);
            }
        }

        if (overlapCount < gridSize) {
            const u32 tailCount = gridSize - overlapCount;
            u32 tailOld = oldStart + overlapCount;
            u32 tailNew = newIdx + overlapCount;
            for (u32 k = 0u; k < tailCount; ++k, ++tailOld, ++tailNew) {
                const u32 oi = tailOld % gridSize;
                const u32 ni = tailNew % gridSize;
                const u8* const nPair = addGuestOffset(newIntervals, ni * 4u);
                const f32 startF = s16ToFloat(readS16(nPair + 0x00u), signedBias, coordScale);
                const f32 nHiRaw = s16ToRawFloat(readS16(nPair + 0x02u), signedBias);
                const f32 endF = std::fma(nHiRaw, coordScale, paddingBias);
                botw::GuestLocal<ClipmapIntervalPairP4> rng;
                rng->lo = floatToS16(startF, quantScale);
                rng->hi = floatToS16(endF, quantScale);
                vcallAt<void>(shifterPtr, 0x18u, 0x14u, rng.ptr(), oi, ni, gridSize);
            }
        }
    }
}

inline void clampCellIntervalToLimit(u8* cellPair, const u8* limitPair, f64 signedBias,
                                     f32 coordScale, f32 quantScale) {
    const f32 cLo = s16ToFloat(readS16(cellPair + 0x00u), signedBias, coordScale);
    f32 cHi = s16ToFloat(readS16(cellPair + 0x02u), signedBias, coordScale);
    if (!(cLo < cHi)) {
        return;
    }
    const f32 limLo = s16ToFloat(readS16(limitPair + 0x00u), signedBias, coordScale);
    if (cLo < limLo) {
        writeS16(cellPair + 0x00u, floatToS16(limLo, quantScale));
        cHi = s16ToFloat(readS16(cellPair + 0x02u), signedBias, coordScale);
    }
    const f32 limHi = s16ToFloat(readS16(limitPair + 0x02u), signedBias, coordScale);
    if (cHi > limHi) {
        writeS16(cellPair + 0x02u, floatToS16(limHi, quantScale));
    }
}

} // namespace detail_03692c04p4
#endif

namespace ksys {

u32 collectDirtyTileRects0367ddc0(u8* self, u8* outSlice, u8* pool, const u8* query, s32 levelIdx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p4;

    writePtr(outSlice + 0x00u, self);
    writeU32(outSlice + 0x04u, 0u);
    writeU32(outSlice + 0x08u, 0u);

    const u32 levelOffset = static_cast<u32>(levelIdx) * 0x460u;
    u8* const tile = addGuestOffset(readPtr(self + 0x04u), levelOffset);
    const s32 shiftBits = static_cast<s32>(readU32(self + 0x14u) << 21u) >> 29;
    const u32 gridSize = shlPowerPc32(1u, static_cast<u32>(shiftBits)) + 1u;

    if (gridSize != 0u) {
        for (u32 row = 0u; row < gridSize; ++row) {
            for (u32 col = 0u; col < gridSize; ++col) {
                u8* const agePtr = tile + 0x1cu + row * 5u + col;
                u8 val = readU8(agePtr);
                u32 hi = (val >> 4u) & 0xfu;
                if (hi != 0u) {
                    hi = (hi + 1u > 15u) ? 15u : (hi + 1u);
                    val = static_cast<u8>((readU8(agePtr) & 0x0fu) | (hi << 4u));
                    writeU8(agePtr, val);
                }
                u32 lo = val & 0xfu;
                if (lo != 0u) {
                    lo = (lo + 1u > 15u) ? 15u : (lo + 1u);
                    val = static_cast<u8>((readU8(agePtr) & 0xf0u) | lo);
                    writeU8(agePtr, val);
                }
            }
        }
    }

    const u32 tileFlags = readU32(tile + 0x34u);
    const u32 tileAge = (tileFlags >> 20u) & 0xfu;
    if (tileAge != 0u) {
        const u32 nextAge = (tileAge + 1u > 15u) ? 15u : (tileAge + 1u);
        writeU32(tile + 0x34u, (tileFlags & 0xff0fffffu) | (nextAge << 20u));
        return 0u;
    }

    const f32 edgeEps = readGuestF32(kEdgeEpsConstAddr);
    const u32 initialCount = readU32(pool + 0x04u);
    u8* const prevTile =
        (levelIdx != 0)
            ? addGuestSignedOffset(addGuestOffset(readPtr(self + 0x04u), levelOffset), -0x460)
            : nullptr;

    if (gridSize != 0u) {
        const f64 tickF64 = callF64(kConvertS64ToF64Addr, readGuestS64(kSystemTickGlobalAddr));
        const f64 scaledTick = readGuestF64(kTickScaleAddr) * tickF64;
        const f32 quantScale = readGuestF32(kQuantScaleConstAddr);
        const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
        const f64 signedBias = readGuestF64(kSignedBiasConstAddr);

        for (u32 row = 0u; row < gridSize; ++row) {
            const u64 tickStamp = callU64(kConvertF64ToU64Addr, scaledTick);
            const u8* const colLimitPtr = tile + 0x4cu + row * 4u;

            for (u32 col = 0u; col < gridSize; ++col) {
                const u8* const rowLimitPtr = tile + 0x38u + col * 4u;
                const u8* const cellPtr = tile + 0x60u + row * 0x78u + col * 0x18u;
                const u8 cellState = readU8(cellPtr + 0x08u);
                if (cellState == 0u) {
                    continue;
                }

                if (cellState == 2u) {
                    u8* const slot = lookupNodeSlot(readPtr(cellPtr + 0x0cu), query);
                    if (slot == nullptr || ((readU32(slot) >> 2u) & 1u) == 0u) {
                        continue;
                    }
                } else if (cellState == 3u) {
                    const u8 packedX = readU8(cellPtr + 0x09u);
                    const u8 packedY = readU8(cellPtr + 0x0au);
                    const u32 x0 = (packedX >> 4u) & 0xfu;
                    const u32 x1 = packedX & 0xfu;
                    const u32 y0 = (packedY >> 4u) & 0xfu;
                    const u32 y1 = packedY & 0xfu;
                    const u8* const prevCells = prevTile + 0x60u;
                    if (readU8(prevCells + y0 * 0x78u + x0 * 0x18u + 0x08u) != 0u ||
                        readU8(prevCells + y0 * 0x78u + x1 * 0x18u + 0x08u) != 0u ||
                        readU8(prevCells + y1 * 0x78u + x0 * 0x18u + 0x08u) != 0u ||
                        readU8(prevCells + y1 * 0x78u + x1 * 0x18u + 0x08u) != 0u) {
                        continue;
                    }
                }

                u32 emitted = 0u;
                if (s16ToFloat(readS16(rowLimitPtr + 0x00u), signedBias, coordScale) <
                        s16ToFloat(readS16(rowLimitPtr + 0x02u), signedBias, coordScale) &&
                    s16ToFloat(readS16(cellPtr + 0x04u), signedBias, coordScale) <
                        s16ToFloat(readS16(cellPtr + 0x06u), signedBias, coordScale)) {
                    u8* const dst = allocPoolEntry(pool);
                    writeU16(dst + 0x04u, readU16(rowLimitPtr + 0x00u));
                    writeU16(dst + 0x06u, readU16(rowLimitPtr + 0x02u));
                    writeU16(dst + 0x08u, readU16(cellPtr + 0x04u));
                    writeU16(dst + 0x0au, readU16(cellPtr + 0x06u));
                    writeU8(dst + 0x00u, static_cast<u8>(col));
                    writeU8(dst + 0x01u, static_cast<u8>(row));
                    writeU8(dst + 0x02u, static_cast<u8>(levelIdx));
                    writeU16(dst + 0x02u, static_cast<u16>(readU16(dst + 0x02u) | 0xc0u));
                    ++emitted;
                }

                const f32 cxLo = s16ToFloat(readS16(cellPtr + 0x00u), signedBias, coordScale);
                const f32 cxHi = s16ToFloat(readS16(cellPtr + 0x02u), signedBias, coordScale);
                if (cxLo < cxHi) {
                    const f32 colLimLo =
                        s16ToFloat(readS16(colLimitPtr + 0x00u), signedBias, coordScale);
                    const f32 colLimHi =
                        s16ToFloat(readS16(colLimitPtr + 0x02u), signedBias, coordScale);
                    if (colLimLo < colLimHi) {
                        const f32 czLo =
                            s16ToFloat(readS16(cellPtr + 0x04u), signedBias, coordScale);
                        const f32 czHi =
                            s16ToFloat(readS16(cellPtr + 0x06u), signedBias, coordScale);

                        s16 rxLo = 0;
                        s16 rxHi = 0;
                        s16 rzLo = 0;
                        s16 rzHi = 0;
                        bool useRawCell = false;

                        if (!(czLo < czHi)) {
                            useRawCell = true;
                        } else {
                            const f32 rLimLo =
                                s16ToFloat(readS16(rowLimitPtr + 0x00u), signedBias, coordScale);
                            u32 edgeMask = 0u;
                            if (!(std::fabs(rLimLo - cxLo) > edgeEps)) {
                                edgeMask = 1u;
                            } else {
                                const f32 rLimHiRaw =
                                    s16ToRawFloat(readS16(rowLimitPtr + 0x02u), signedBias);
                                if (!(std::fabs(std::fma(rLimHiRaw, coordScale, -cxHi)) >
                                      edgeEps)) {
                                    edgeMask = 2u;
                                }
                            }
                            if (!(std::fabs(czLo - colLimLo) > edgeEps)) {
                                edgeMask |= 4u;
                            } else if (!(std::fabs(czHi - colLimHi) > edgeEps)) {
                                edgeMask |= 8u;
                            }

                            if (edgeMask == 5u || edgeMask == 6u) {
                                rxLo = floatToS16(cxLo, quantScale);
                                rxHi = floatToS16(cxHi, quantScale);
                                rzLo = floatToS16(czHi, quantScale);
                                rzHi = floatToS16(colLimHi, quantScale);
                            } else if (edgeMask == 9u || edgeMask == 10u) {
                                rxLo = floatToS16(cxLo, quantScale);
                                rxHi = floatToS16(cxHi, quantScale);
                                rzLo = floatToS16(colLimLo, quantScale);
                                rzHi = floatToS16(czLo, quantScale);
                            } else {
                                u8* const sysSub =
                                    readPtr(readGuestPtr(kSysMgrGlobalAddr) + 0x940u);
                                if (sysSub != nullptr) {
                                    const f32 rLimHi = s16ToFloat(readS16(rowLimitPtr + 0x02u),
                                                                  signedBias, coordScale);
                                    botw::GuestLocal<PendingHandlePairP4> handlePair;
                                    callVoid(kMovePendingHandleAddr, sysSub + 0x58u,
                                             handlePair.ptr(), guestPtr(kPendingKeyAddr), rLimLo,
                                             rLimHi, czLo, czHi, cxLo, cxHi, colLimLo, colLimHi);
                                    u8* const found = static_cast<u8*>(handlePair->entry);
                                    if (found != nullptr) {
                                        writeU64(found + 0x20u, tickStamp);
                                        if (handlePair->dirty != 0u) {
                                            writeU8(static_cast<u8*>(handlePair->entry) + 0x2cu,
                                                    1u);
                                        }
                                    }
                                }
                                useRawCell = true;
                            }
                        }

                        if (useRawCell) {
                            rxLo = readS16(cellPtr + 0x00u);
                            rxHi = readS16(cellPtr + 0x02u);
                            rzLo = readS16(colLimitPtr + 0x00u);
                            rzHi = readS16(colLimitPtr + 0x02u);
                        }

                        if (s16ToFloat(rxLo, signedBias, coordScale) <
                                s16ToFloat(rxHi, signedBias, coordScale) &&
                            s16ToFloat(rzLo, signedBias, coordScale) <
                                s16ToFloat(rzHi, signedBias, coordScale)) {
                            u8* const dst = allocPoolEntry(pool);
                            writeS16(dst + 0x04u, rxLo);
                            writeS16(dst + 0x06u, rxHi);
                            writeS16(dst + 0x08u, rzLo);
                            writeS16(dst + 0x0au, rzHi);
                            writeU8(dst + 0x00u, static_cast<u8>(col));
                            writeU8(dst + 0x01u, static_cast<u8>(row));
                            writeU8(dst + 0x02u, static_cast<u8>(levelIdx));
                            writeU16(dst + 0x02u, static_cast<u16>(readU16(dst + 0x02u) | 0xc0u));
                            ++emitted;
                        }
                    }
                }

                if (emitted == 0u) {
                    u8* const dst = allocPoolEntry(pool);
                    writeU8(dst + 0x01u, static_cast<u8>(row));
                    writeU8(dst + 0x02u, static_cast<u8>(levelIdx));
                    writeS16(dst + 0x04u, 8192);
                    writeS16(dst + 0x06u, 0);
                    writeS16(dst + 0x08u, 8192);
                    writeS16(dst + 0x0au, 0);
                    writeU16(dst + 0x02u,
                             static_cast<u16>((readU16(dst + 0x02u) & 0xff3fu) | 0x40u));
                    writeU8(dst + 0x00u, static_cast<u8>(col));
                }
            }
        }
    }

    const u32 finalCount = readU32(pool + 0x04u);
    if (initialCount == finalCount) {
        return 0u;
    }
    writeU32(outSlice + 0x08u, readU32(pool + 0x08u) + initialCount * 12u);
    writeU32(outSlice + 0x04u, finalCount - initialCount);
    return 1u;
#else
    (void)self;
    (void)outSlice;
    (void)pool;
    (void)query;
    (void)levelIdx;
    return 0u;
#endif
}

void shiftClipmapLevelGrid03683db4(u8* self, u8* tile, const u8* newArea) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03692c04p4;

    const f64 unsignedBias = readGuestF64(kUnsignedBiasConstAddr);
    const s32 shiftBits = static_cast<s32>(readU32(self + 0x14u) << 21u) >> 29;
    const u32 numCells = shlPowerPc32(1u, static_cast<u32>(shiftBits));
    const u32 gridSize = numCells + 1u;

    const f32 numCellsF = unsignedWordToFloat(numCells, unsignedBias);
    const f32 oneConst = readGuestF32(kOneConstAddr);
    const f32 halfConst = readGuestF32(kHalfConstAddr);
    const f32 zeroConst = readGuestF32(kZeroConstAddr);
    const f32 invNumCells = oneConst / numCellsF;

    const f32 invSpan = oneConst / readF32(newArea + 0x18u);
    const f32 oldRelX = f32MulStrict(readF32(tile + 0x00u) - readF32(newArea + 0x10u), invSpan);
    const f32 oldRelZ = f32MulStrict(readF32(tile + 0x04u) - readF32(newArea + 0x14u), invSpan);
    const f32 newOriginX = readF32(newArea + 0x08u);
    const f32 newOriginZ = readF32(newArea + 0x0cu);
    const f32 paddingBias = f32MulStrict(f32MulStrict(readF32(self + 0x10u), halfConst), zeroConst);

    botw::GuestLocal<ClipmapIntervalArrayP4> oldXIntervals;
    botw::GuestLocal<ClipmapIntervalArrayP4> oldZIntervals;
    auto* const oldXPtr = reinterpret_cast<u8*>(oldXIntervals.ptr());
    auto* const oldZPtr = reinterpret_cast<u8*>(oldZIntervals.ptr());
    u8* const tileXPtr = tile + 0x38u;
    u8* const tileZPtr = tile + 0x4cu;
    u8* const tileCells = tile + 0x60u;

    const u32 oldXStart =
        callU32(kComputeIntervalRangesAddr, oldXPtr, numCells, oldRelX, invNumCells);
    const u32 oldZStart =
        callU32(kComputeIntervalRangesAddr, oldZPtr, numCells, oldRelZ, invNumCells);

    const f32 coordScale = readGuestF32(kCoordScaleConstAddr);
    const f32 quantScale = readGuestF32(kQuantScaleConstAddr);
    const f64 signedBias = readGuestF64(kSignedBiasConstAddr);

    if (gridSize != 0u) {
        for (u32 idx = 0u; idx < gridSize; ++idx) {
            const f32 oldXLoRaw = s16ToRawFloat(readS16(oldXPtr + idx * 4u), signedBias);
            const f32 curXLo = s16ToFloat(readS16(tileXPtr + idx * 4u), signedBias, coordScale);
            const f32 diffX = std::fma(oldXLoRaw, coordScale, -curXLo);
            const s32 deltaXInt = ppcFctiwz(
                static_cast<f64>((diffX < zeroConst) ? (diffX - halfConst) : (diffX + halfConst)));
            const f32 deltaXF = signedWordToFloat(static_cast<u32>(deltaXInt), signedBias);

            for (u32 row = 0u; row < gridSize; ++row) {
                u8* const cell = tileCells + row * 0x78u + idx * 0x18u;
                if (readU8(cell + 0x08u) != 0u) {
                    const s16 q0 =
                        floatToS16(std::fma(s16ToRawFloat(readS16(cell + 0x00u), signedBias),
                                            coordScale, deltaXF),
                                   quantScale);
                    const s16 q1 =
                        floatToS16(std::fma(s16ToRawFloat(readS16(cell + 0x02u), signedBias),
                                            coordScale, deltaXF),
                                   quantScale);
                    writeS16(cell + 0x00u, q0);
                    writeS16(cell + 0x02u, q1);
                }
            }

            const f32 oldZLoRaw = s16ToRawFloat(readS16(oldZPtr + idx * 4u), signedBias);
            const f32 curZLo = s16ToFloat(readS16(tileZPtr + idx * 4u), signedBias, coordScale);
            const f32 diffZ = std::fma(oldZLoRaw, coordScale, -curZLo);
            const s32 deltaZInt = ppcFctiwz(
                static_cast<f64>((diffZ < zeroConst) ? (diffZ - halfConst) : (diffZ + halfConst)));
            const f32 deltaZF = signedWordToFloat(static_cast<u32>(deltaZInt), signedBias);

            for (u32 col = 0u; col < gridSize; ++col) {
                u8* const cell = tileCells + idx * 0x78u + col * 0x18u;
                if (readU8(cell + 0x08u) != 0u) {
                    const s16 q0 =
                        floatToS16(std::fma(s16ToRawFloat(readS16(cell + 0x04u), signedBias),
                                            coordScale, deltaZF),
                                   quantScale);
                    const s16 q1 =
                        floatToS16(std::fma(s16ToRawFloat(readS16(cell + 0x06u), signedBias),
                                            coordScale, deltaZF),
                                   quantScale);
                    writeS16(cell + 0x04u, q0);
                    writeS16(cell + 0x06u, q1);
                }
            }
        }
    }

    const u32 newXStart =
        callU32(kComputeIntervalRangesAddr, tileXPtr, numCells, newOriginX, invNumCells);
    writeU8(tile + 0x36u,
            static_cast<u8>((readU8(tile + 0x36u) & 0x0fu) | ((newXStart & 0xfu) << 4u)));
    const u32 newZStart =
        callU32(kComputeIntervalRangesAddr, tileZPtr, numCells, newOriginZ, invNumCells);
    writeU8(tile + 0x36u, static_cast<u8>((readU8(tile + 0x36u) & 0xf0u) | (newZStart & 0xfu)));

    botw::GuestLocal<ClipmapScratchCellsP4> scratchCells;
    botw::GuestLocal<ClipmapScratchStatesP4> scratchStates;
    botw::GuestLocal<ClipmapScratchAgesP4> scratchAges;
    auto* const scratchCellsPtr = scratchCells->data.data();
    auto* const scratchStatesPtr = scratchStates->data.data();
    auto* const scratchAgesPtr = scratchAges->data.data();
    callVoid(kConstructArrayAddr, scratchCellsPtr, 25u, 24u, kCellCtorAddr);

    const f32 shiftEps = readGuestF32(kShiftEpsConstAddr);
    const u8 packedStart = readU8(tile + 0x36u);

    {
        botw::GuestLocal<ClipmapAxisShifterP4> xShifter;
        xShifter->srcCells = tileCells;
        xShifter->srcStates = tile + 0x2b8u;
        xShifter->srcAges = tile + 0x1cu;
        xShifter->dstCells = scratchCellsPtr;
        xShifter->dstStates = scratchStatesPtr;
        xShifter->dstAges = scratchAgesPtr;
        xShifter->vtable = kXShifterVtableAddr;
        runAxisShiftPass(reinterpret_cast<u8*>(xShifter.ptr()), oldXPtr, tileXPtr, oldXStart,
                         (static_cast<u32>(packedStart) >> 4u) & 0xfu, gridSize, signedBias,
                         coordScale, quantScale, shiftEps, oneConst, paddingBias);
    }

    {
        const u8 packedStartZ = readU8(tile + 0x36u);
        botw::GuestLocal<ClipmapAxisShifterP4> zShifter;
        zShifter->srcCells = scratchCellsPtr;
        zShifter->srcStates = scratchStatesPtr;
        zShifter->srcAges = scratchAgesPtr;
        zShifter->dstCells = tileCells;
        zShifter->dstStates = tile + 0x2b8u;
        zShifter->dstAges = tile + 0x1cu;
        zShifter->vtable = kZShifterVtableAddr;
        runAxisShiftPass(reinterpret_cast<u8*>(zShifter.ptr()), oldZPtr, tileZPtr, oldZStart,
                         static_cast<u32>(packedStartZ) & 0xfu, gridSize, signedBias, coordScale,
                         quantScale, shiftEps, oneConst, paddingBias);
    }

    if (gridSize != 0u) {
        for (u32 row = 0u; row < gridSize; ++row) {
            const u8* const zLim = tileZPtr + row * 4u;
            for (u32 col = 0u; col < gridSize; ++col) {
                const u32 flatIdx = row * 5u + col;
                u8* const cell = tileCells + flatIdx * 0x18u;
                const u8* const xLim = tileXPtr + col * 4u;
                clampCellIntervalToLimit(cell + 0x00u, xLim, signedBias, coordScale, quantScale);
                clampCellIntervalToLimit(cell + 0x04u, zLim, signedBias, coordScale, quantScale);
                if (readU8(cell + 0x08u) == 1u) {
                    writeU8(tile + 0x1cu + flatIdx, 0u);
                }
            }
        }
    }

    for (u32 off = 0u; off < 28u; off += 4u) {
        writeU32(tile + off, readU32(newArea + off));
    }
#else
    (void)self;
    (void)tile;
    (void)newArea;
#endif
}

BOTW_EXPORT(0x0367ddc0, &collectDirtyTileRects0367ddc0);
BOTW_EXPORT(0x03683db4, &shiftClipmapLevelGrid03683db4);

} // namespace ksys
