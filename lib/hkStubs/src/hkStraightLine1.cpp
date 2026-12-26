#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

#include "hkClass.h"

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    const u64 hi = readU32(ptr);
    const u64 lo = readU32(ptr + 4u);
    return (hi << 32u) | lo;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    writeU32(ptr, static_cast<u32>(val >> 32u));
    writeU32(ptr + 4u, static_cast<u32>(val));
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct Uint128 {
    u64 hi;
    u64 lo;
};

[[maybe_unused]] inline Uint128 multiplyU64(u64 lhs, u64 rhs) {
    const u64 lhsHi = lhs >> 32u;
    const u64 lhsLo = static_cast<u32>(lhs);
    const u64 rhsHi = rhs >> 32u;
    const u64 rhsLo = static_cast<u32>(rhs);

    const u64 lowProduct = lhsLo * rhsLo;
    const u64 lowHighProduct = lhsLo * rhsHi;
    const u64 highLowProduct = lhsHi * rhsLo;
    const u64 highProduct = lhsHi * rhsHi;

    const u64 midLow = (lowProduct >> 32u) + static_cast<u32>(lowHighProduct);
    const u64 midTotal = midLow + static_cast<u32>(highLowProduct);
    const u64 lo = (midTotal << 32u) | static_cast<u32>(lowProduct);
    const u64 hi =
        highProduct + (lowHighProduct >> 32u) + (highLowProduct >> 32u) + (midTotal >> 32u);
    return {hi, lo};
}

[[maybe_unused]] inline void addUint256Words(u8* out, const u8* lhs, const u8* rhs) {
    std::array<u64, 4> lhsLimbs{};
    std::array<u64, 4> rhsLimbs{};
    for (u32 i = 0u; i < 4u; ++i) {
        lhsLimbs[i] = readU64(lhs + i * 8u);
        rhsLimbs[i] = readU64(rhs + i * 8u);
    }

    u64 carry = 0u;
    std::array<u64, 4> sumLimbs{};
    for (s32 i = 3; i >= 0; --i) {
        const u32 idx = static_cast<u32>(i);
        const u64 partial = lhsLimbs[idx] + rhsLimbs[idx];
        const u64 partialCarry = (partial < lhsLimbs[idx]) ? 1u : 0u;
        const u64 total = partial + carry;
        const u64 carryInOverflow = (total < partial) ? 1u : 0u;
        sumLimbs[idx] = total;
        carry = partialCarry + carryInOverflow;
    }

    for (u32 i = 0u; i < 4u; ++i) {
        writeU64(out + i * 8u, sumLimbs[i]);
    }
}

[[maybe_unused]] inline void writeRangePairU32(u32 baseAddr, u32 lo, u32 hi) {
    writeGuestU32(baseAddr + 0x0u, lo);
    writeGuestU32(baseAddr + 0x4u, hi);
    writeGuestU32(baseAddr + 0x8u, lo);
    writeGuestU32(baseAddr + 0xcu, hi);
}

} // namespace

namespace hk {

void combineScaledUint256Terms(u8* out, u8* base, const u8* coeffs) {
    botw::GuestLocal<std::array<u8, 32>> term0;
    botw::GuestLocal<std::array<u8, 32>> term1;
    botw::GuestLocal<std::array<u8, 32>> term2;

    callVoid(0x042a2940u, term0.ptr()->data(), base, readU32(coeffs + 0x08u),
             readU32(coeffs + 0x0cu));
    callVoid(0x042a2940u, term1.ptr()->data(), base + 0x10u, readU32(coeffs + 0x00u),
             readU32(coeffs + 0x04u));
    callVoid(0x042a2940u, term2.ptr()->data(), base + 0x20u, readU32(coeffs + 0x18u),
             readU32(coeffs + 0x1cu));

    std::array<u8, 32> sum01{};
    addUint256Words(sum01.data(), term0.ptr()->data(), term1.ptr()->data());
    addUint256Words(out, sum01.data(), term2.ptr()->data());
}

void multiplyUint64PairToUint128Pair(u8* out, const u8* lhs, const u8* rhs) {
    const Uint128 firstProduct = multiplyU64(readU64(lhs), readU64(rhs));
    writeU64(out + 0x00u, firstProduct.lo);
    writeU64(out + 0x08u, firstProduct.hi);

    const Uint128 secondProduct = multiplyU64(readU64(lhs + 0x10u), readU64(rhs + 0x10u));
    writeU64(out + 0x10u, secondProduct.lo);
    writeU64(out + 0x18u, secondProduct.hi);
}

void addGeneratedUint256Offset(u8* value) {
    botw::GuestLocal<std::array<u8, 32>> offset;
    callVoid(0x042a4380u, offset.ptr()->data());
    addUint256Words(value, value, offset.ptr()->data());
}

void addUint256(u8* out, const u8* lhs, const u8* rhs) { addUint256Words(out, lhs, rhs); }

void initReflectedClassTypeInfo() {
    const u32 val0 = readGuestU32(0x10450b3cu);
    const u32 val1 = readGuestU32(0x10450b40u);
    const u32 val2 = readGuestU32(0x10450b44u);
    const u32 val3 = readGuestU32(0x10450b48u);
    const u32 val4 = readGuestU32(0x10450b4cu);
    const u32 val5 = readGuestU32(0x10450b50u);
    const u32 val6 = readGuestU32(0x10450b54u);
    const u32 val7 = readGuestU32(0x10450b58u);

    writeRangePairU32(0x105d8fe4u, val0, val1);
    writeRangePairU32(0x105d8ff4u, val0, val1);
    writeRangePairU32(0x105d9004u, val0, val1);
    writeRangePairU32(0x105d9014u, val0, val1);
    writeRangePairU32(0x105d9024u, val2, val3);
    writeRangePairU32(0x105d9034u, 0u, 0x14u);
    writeRangePairU32(0x105d9044u, val0, val3);
    writeRangePairU32(0x105d9054u, val0, val4);
    writeRangePairU32(0x105d9064u, val0, val5);
    writeRangePairU32(0x105d9074u, val0, val6);
    writeRangePairU32(0x105d9084u, val0, val7);
    writeRangePairU32(0x105d9094u, 0u, 0x32u);

    for (u32 i = 0u; i < 6u; ++i) {
        const u32 baseAddr = 0x10484c0cu + i * 0x14u;
        writeGuestU8(baseAddr + 0x00u, 0u);
        writeGuestU8(baseAddr + 0x01u, 1u);
        writeGuestU8(baseAddr + 0x02u, 0u);
        writeGuestU8(baseAddr + 0x10u, 0u);
        writeGuestU8(baseAddr + 0x11u, 0u);
        writeGuestU8(baseAddr + 0x12u, 0u);
    }

    hk::registerHkClass(0x105d8f9cu, 0x10450b5cu, 0x105d8f54u, 0x90u, 0u, 0u, 0u, 0u, 0x10451054u,
                        0x13u, 0x1045121cu, 0u, 0u, 1u);
    const u32 classObj = callU32(0x0420ce94u, 0x10450de4u);

    writeGuestU32(0x105d8fccu, 0x10450b5cu);
    writeGuestU32(0x105d8fd0u, 0x10450b74u);
    writeGuestU32(0x105d8fd4u, 0x04327250u);
    writeGuestU32(0x105d8fd8u, 0x043272acu);
    writeGuestU32(0x105d8fdcu, classObj);
    writeGuestU32(0x105d8fe0u, 0x90u);
}

BOTW_EXPORT(0x042a365c, &combineScaledUint256Terms);
BOTW_EXPORT(0x042a14ac, &multiplyUint64PairToUint128Pair);
BOTW_EXPORT(0x042a58f8, &addGeneratedUint256Offset);
BOTW_EXPORT(0x0429818c, &addUint256);
BOTW_EXPORT(0x043272c0, &initReflectedClassTypeInfo);

} // namespace hk
