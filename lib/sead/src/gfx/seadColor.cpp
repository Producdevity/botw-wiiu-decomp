// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "gfx/seadColor.h"

#include "botw/abi.h"

#include <cmath>

namespace sead {

namespace {
constexpr u32 kPowf = 0x0421067cu;
} // namespace

void Color4f::setGammaCollection(const Color4f& src, f32 gamma) {
    a = static_cast<f32>(static_cast<f64>(static_cast<f32>(src.a)));
#if BOTW_GUEST_LAYOUT
    r = botw::abi::call<f32>(kPowf, static_cast<f32>(src.r), gamma);
    g = botw::abi::call<f32>(kPowf, static_cast<f32>(src.g), gamma);
    b = botw::abi::call<f32>(kPowf, static_cast<f32>(src.b), gamma);
#else
    r = std::pow(static_cast<f32>(src.r), gamma);
    g = std::pow(static_cast<f32>(src.g), gamma);
    b = std::pow(static_cast<f32>(src.b), gamma);
#endif
}

bool Color4u8::operator==(const Color4u8& rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
}

void Color4f::operator+=(const Color4f& rhs) {
    r = static_cast<f32>(r) + static_cast<f32>(rhs.r);
    g = static_cast<f32>(g) + static_cast<f32>(rhs.g);
    b = static_cast<f32>(b) + static_cast<f32>(rhs.b);
    a = static_cast<f32>(a) + static_cast<f32>(rhs.a);
}

void Color4f::operator*=(const Color4f& rhs) {
    r = static_cast<f32>(r) * static_cast<f32>(rhs.r);
    g = static_cast<f32>(g) * static_cast<f32>(rhs.g);
    b = static_cast<f32>(b) * static_cast<f32>(rhs.b);
    a = static_cast<f32>(a) * static_cast<f32>(rhs.a);
}

void Color4f::operator*=(f32 x) {
    r = static_cast<f32>(r) * x;
    g = static_cast<f32>(g) * x;
    b = static_cast<f32>(b) * x;
    a = static_cast<f32>(a) * x;
}

void Color4f::operator/=(f32 x) {
    r = static_cast<f32>(r) / x;
    g = static_cast<f32>(g) / x;
    b = static_cast<f32>(b) / x;
    a = static_cast<f32>(a) / x;
}

bool Color4f::operator==(const Color4f& rhs) const {
    return static_cast<f32>(r) == static_cast<f32>(rhs.r) &&
           static_cast<f32>(g) == static_cast<f32>(rhs.g) &&
           static_cast<f32>(b) == static_cast<f32>(rhs.b) &&
           static_cast<f32>(a) == static_cast<f32>(rhs.a);
}

void Color4f::add(Color4f* out, const Color4f& lhs, const Color4f& rhs) {
    Color4f tmp = lhs;
    tmp += rhs;
    *out = tmp;
}

void Color4f::mul(Color4f* out, const Color4f& lhs, const Color4f& rhs) {
    Color4f tmp = lhs;
    tmp *= rhs;
    *out = tmp;
}

void Color4f::mulScalar(Color4f* out, const Color4f& lhs, f32 x) {
    Color4f tmp = lhs;
    tmp *= x;
    *out = tmp;
}

void Color4f::divScalar(Color4f* out, const Color4f& lhs, f32 x) {
    Color4f tmp = lhs;
    tmp /= x;
    *out = tmp;
}

BOTW_EXPORT(0x030c01b4, &Color4f::setGammaCollection);
BOTW_EXPORT(0x030c02a4, &Color4f::operator+=);
BOTW_EXPORT_OVERLOAD(0x030c02e8, void (Color4f::*)(const Color4f&), &Color4f::operator*=);
BOTW_EXPORT_OVERLOAD(0x030c032c, void (Color4f::*)(f32), &Color4f::operator*=);
BOTW_EXPORT(0x030c0360, &Color4f::operator/=);
BOTW_EXPORT(0x030c03c4, &Color4u8::operator==);
BOTW_EXPORT(0x030c0414, &Color4f::add);
BOTW_EXPORT(0x030c0480, &Color4f::mul);
BOTW_EXPORT(0x030c04ec, &Color4f::mulScalar);
BOTW_EXPORT(0x030c0554, &Color4f::divScalar);
BOTW_EXPORT(0x030c05bc, &Color4f::operator==);

} // namespace sead
