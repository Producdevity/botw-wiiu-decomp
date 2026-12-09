// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace sead {

struct Quatf {
    static Quatf unit() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Quatf>(0x10549c08u);
#else
        return Quatf{0.0f, 0.0f, 0.0f, 1.0f};
#endif
    }

    be<f32> x;
    be<f32> y;
    be<f32> z;
    be<f32> w;
};
BOTW_CHECK_SIZE(Quatf, 16);

} // namespace sead
