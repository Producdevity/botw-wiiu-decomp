// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace sead {

struct Color4u8 {
    bool operator==(const Color4u8& rhs) const;

    u8 r;
    u8 g;
    u8 b;
    u8 a;
};
BOTW_CHECK_SIZE(Color4u8, 4);

struct Color4f {
    void setGammaCollection(const Color4f& src, f32 gamma);
    void operator+=(const Color4f& rhs);
    void operator*=(const Color4f& rhs);
    void operator*=(f32 x);
    void operator/=(f32 x);
    bool operator==(const Color4f& rhs) const;

    static void add(Color4f* out, const Color4f& lhs, const Color4f& rhs);
    static void mul(Color4f* out, const Color4f& lhs, const Color4f& rhs);
    static void mulScalar(Color4f* out, const Color4f& lhs, f32 x);
    static void divScalar(Color4f* out, const Color4f& lhs, f32 x);

    be<f32> r;
    be<f32> g;
    be<f32> b;
    be<f32> a;
};
BOTW_CHECK_SIZE(Color4f, 16);
BOTW_CHECK_OFFSET(Color4f, r, 0x00);
BOTW_CHECK_OFFSET(Color4f, g, 0x04);
BOTW_CHECK_OFFSET(Color4f, b, 0x08);
BOTW_CHECK_OFFSET(Color4f, a, 0x0c);

} // namespace sead
