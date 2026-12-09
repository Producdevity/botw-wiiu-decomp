// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "math/seadVector.h"

namespace sead {

struct BoundBox2f {
    f32 getSizeX() const { return static_cast<f32>(mMax.x) - static_cast<f32>(mMin.x); }
    f32 getSizeY() const { return static_cast<f32>(mMax.y) - static_cast<f32>(mMin.y); }
    f32 getHalfSizeX() const { return getSizeX() * 0.5f; }
    f32 getHalfSizeY() const { return getSizeY() * 0.5f; }

    Vector2f mMin;
    Vector2f mMax;
};
BOTW_CHECK_SIZE(BoundBox2f, 0x10);

} // namespace sead
