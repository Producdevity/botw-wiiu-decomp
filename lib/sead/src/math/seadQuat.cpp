// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "math/seadQuat.h"

#include <cmath>

#include "botw/abi.h"

namespace sead {

Quatf* lerpQuatf(Quatf* out, const Quatf* q0, const Quatf* q1, f32 t) {
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }

    auto interp = [t](f32 a, f32 b) -> f32 { return std::fmaf(b - a, t, a); };

    out->w = interp(q0->w, q1->w);
    out->x = interp(q0->x, q1->x);
    out->y = interp(q0->y, q1->y);
    out->z = interp(q0->z, q1->z);
    return out;
}

void lerpQuatfSafe(Quatf* out, const Quatf* q0, const Quatf* q1, f32 t) {
    botw::GuestLocal<Quatf> tmp;
    tmp->x = 0.0f;
    tmp->y = 0.0f;
    tmp->z = 0.0f;
    tmp->w = 1.0f;
    Quatf* res = lerpQuatf(tmp.ptr(), q0, q1, t);
    out->x = res->x;
    out->y = res->y;
    out->z = res->z;
    out->w = res->w;
}

BOTW_EXPORT(0x030c00e4, &lerpQuatf);
BOTW_EXPORT(0x030c023c, &lerpQuatfSafe);

} // namespace sead
