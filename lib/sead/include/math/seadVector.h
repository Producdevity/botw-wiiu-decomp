// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace sead {

struct Vector2f {
    be<f32> x;
    be<f32> y;
};
BOTW_CHECK_SIZE(Vector2f, 8);

struct Vector3f {
    static Vector3f zero() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Vector3f>(0x10549dd0u);
#else
        return Vector3f{0.0f, 0.0f, 0.0f};
#endif
    }
    static Vector3f ex() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Vector3f>(0x10549ddcu);
#else
        return Vector3f{1.0f, 0.0f, 0.0f};
#endif
    }
    static Vector3f ey() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Vector3f>(0x10549de8u);
#else
        return Vector3f{0.0f, 1.0f, 0.0f};
#endif
    }
    static Vector3f ez() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Vector3f>(0x10549df4u);
#else
        return Vector3f{0.0f, 0.0f, 1.0f};
#endif
    }
    static Vector3f ones() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Vector3f>(0x10549e00u);
#else
        return Vector3f{1.0f, 1.0f, 1.0f};
#endif
    }

    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(Vector3f, 12);

struct Vector4f {
    be<f32> x;
    be<f32> y;
    be<f32> z;
    be<f32> w;
};
BOTW_CHECK_SIZE(Vector4f, 16);

struct Vector2i {
    be<s32> x;
    be<s32> y;
};
BOTW_CHECK_SIZE(Vector2i, 8);

struct Vector3i {
    be<s32> x;
    be<s32> y;
    be<s32> z;
};
BOTW_CHECK_SIZE(Vector3i, 12);

} // namespace sead
