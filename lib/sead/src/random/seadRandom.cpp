// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "random/seadRandom.h"

#include "botw/abi.h"

namespace sead {

void Random::init() {
#if BOTW_GUEST_LAYOUT
    const u64 ticks = botw::abi::call<u64>(0x040050a8u); // OSGetTime
    init(static_cast<u32>(ticks));
#else
    init(0u);
#endif
}

void Random::init(u32 seed) {
    constexpr u32 kMultiplier = 0x6C078965u;
    const u32 x = kMultiplier * (seed ^ (seed >> 30u)) + 1u;
    const u32 y = kMultiplier * (x ^ (x >> 30u)) + 2u;
    const u32 z = kMultiplier * (y ^ (y >> 30u)) + 3u;
    const u32 w = kMultiplier * (z ^ (z >> 30u)) + 4u;
    mX = x;
    mY = y;
    mZ = z;
    mW = w;
}

void Random::init(u32 seed_x, u32 seed_y, u32 seed_z, u32 seed_w) {
    if ((seed_x | seed_y | seed_z | seed_w) == 0u) {
        init(0u);
        return;
    }
    mX = seed_x;
    mY = seed_y;
    mZ = seed_z;
    mW = seed_w;
}

u32 Random::getU32() {
    const u32 x = mX ^ (mX << 11u);
    mX = mY;
    mY = mZ;
    mZ = mW;
    const u32 w = mW ^ (mW >> 19u) ^ x ^ (x >> 8u);
    mW = w;
    return w;
}

void Random::getContext(be<u32>* x, be<u32>* y, be<u32>* z, be<u32>* w) const {
    // Interleaved read/store order matches Wii U aliasing behavior when outputs overlap.
    *x = mX;
    *y = mY;
    *z = mZ;
    *w = mW;
}

BOTW_EXPORT_OVERLOAD(0x030c48dc, void (Random::*)(u32), &Random::init);
BOTW_EXPORT_OVERLOAD(0x030c4938, void (Random::*)(), &Random::init);
BOTW_EXPORT_OVERLOAD(0x030c4970, void (Random::*)(u32, u32, u32, u32), &Random::init);
BOTW_EXPORT_OVERLOAD(0x030c499c, u32 (Random::*)(), &Random::getU32);
BOTW_EXPORT(0x030c49e0, &Random::getContext);

} // namespace sead
