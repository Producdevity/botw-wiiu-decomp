// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <bit>

#include "basis/seadTypes.h"

namespace sead {

class Random {
  public:
    void init();
    void init(u32 seed);
    void init(u32 seed_x, u32 seed_y, u32 seed_z, u32 seed_w);

    u32 getU32();
    u64 getU64();
    u32 getU32(u32 max) { return static_cast<u32>((static_cast<u64>(getU32()) * max) >> 32u); }
    f32 getF32() { return std::bit_cast<f32>((getU32() >> 9u) | 0x3F800000u) - 1.0f; }
    f32 getF32Range(f32 a, f32 b) { return a + (b - a) * getF32(); }
    bool getBool() { return (getU32() & 0x80000000u) != 0; }

    void getContext(be<u32>* x, be<u32>* y, be<u32>* z, be<u32>* w) const;

  private:
    be<u32> mX;
    be<u32> mY;
    be<u32> mZ;
    be<u32> mW;
};

BOTW_CHECK_SIZE(Random, 0x10);

} // namespace sead
