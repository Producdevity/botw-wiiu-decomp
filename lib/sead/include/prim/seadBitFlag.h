// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

template <typename T> class BitFlag {
  public:
    BitFlag() = default;
    explicit BitFlag(T bits) : mBits(bits) {}

    T getDirect() const { return mBits; }
    void setDirect(T bits) { mBits = bits; }
    void makeAllZero() { mBits = 0; }

    bool isZero() const { return static_cast<T>(mBits) == 0; }
    bool isOn(T mask) const { return (static_cast<T>(mBits) & mask) != 0; }
    bool isOff(T mask) const { return !isOn(mask); }
    bool isOnBit(u32 bit) const { return isOn(static_cast<T>(T(1) << bit)); }

    void set(T mask) { mBits |= mask; }
    void reset(T mask) { mBits &= static_cast<T>(~mask); }
    void setBit(u32 bit) { set(static_cast<T>(T(1) << bit)); }
    void resetBit(u32 bit) { reset(static_cast<T>(T(1) << bit)); }
    void change(T mask, bool on) {
        if (on)
            set(mask);
        else
            reset(mask);
    }

  private:
    be<T> mBits{};
};

using BitFlag8 = BitFlag<u8>;
using BitFlag16 = BitFlag<u16>;
using BitFlag32 = BitFlag<u32>;
using BitFlag64 = BitFlag<u64>;

BOTW_CHECK_SIZE(BitFlag8, 1);
BOTW_CHECK_SIZE(BitFlag32, 4);

} // namespace sead
