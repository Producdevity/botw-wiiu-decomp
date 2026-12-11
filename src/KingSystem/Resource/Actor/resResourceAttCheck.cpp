// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAttCheck.h"

#include <cmath>

namespace ksys::res {

bool AttCheckEachOtherArea::parse(const CreateArg&) {
    mForceEditModelArea.init(false, "ForceEditModelArea", "", "", &mObj);
    mRadius.init(0.0f, "Radius", "", "Min=0.f,Max=100.f", &mObj);
    mTop.init(0.0f, "Top", "", "Min=-100.f,Max=100.f", &mObj);
    mBottom.init(0.0f, "Bottom", "", "Min=-100.f,Max=100.f", &mObj);
    mFixedRadius.init(-1.0f, "FixedRadius", "", "Min=-1.f,Max=100.f", &mObj);
    mFixedTop.init(-1.0f, "FixedTop", "", "Min=-1.f,Max=100.f", &mObj);
    mFixedBottom.init(-1.0f, "FixedBottom", "", "Min=-1.f,Max=100.f", &mObj);
    mForceEditMargin.init(false, "ForceEditMargin", "", "", &mObj);
    mMarginRadius.init(1.0f, "MarginRadius", "", "Min=0.f,Max=100.f", &mObj);
    mMarginTop.init(1.0f, "MarginTop", "", "Min=0.f,Max=100.f", &mObj);
    mMarginBottom.init(1.0f, "MarginBottom", "", "Min=0.f,Max=100.f", &mObj);
    mOffsetTop.init(0.0f, "OffsetTop", "", "Min=-100,Max=100", &mObj);
    mOffsetBottom.init(0.0f, "OffsetBottom", "", "Min=-100,Max=100", &mObj);
    return true;
}

void AttCheckEachOtherArea::calcMtx(const void* actor, void* out_mtx) const {
#if BOTW_GUEST_LAYOUT
    const auto* mtx = reinterpret_cast<const u8*>(actor) + 0x1f8;
    botw::abi::tail_call<void>(kCopyMatrix34, mtx, out_mtx);
#else
    (void)actor;
    (void)out_mtx;
#endif
}

f32 AttCheckEachOtherArea::calcMaxRange(const void* actor, const be<f32>* scale) const {
#if BOTW_GUEST_LAYOUT
    const f32 s = static_cast<f32>(*scale);
    const f32 top = botw::abi::call<f32>(0x035db180u, this, actor, 1, s);
    const f32 bottom = botw::abi::call<f32>(0x035db210u, this, actor, 1, s);
    const f32 abs_top = std::fabs(top);
    const f32 abs_bot = std::fabs(bottom);
    const f32 max_v = ((abs_bot - abs_top) >= 0.0f) ? abs_bot : abs_top;
    const f32 v = max_v + static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ee3f4u));
    const f32 radius_bias = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102edb30u));
    const f32 rad = botw::abi::call<f32>(0x035db2a0u, this, actor, 1, s, radius_bias);
    const f32 r = rad + static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed458u));
    const f32 sq = std::fma(v, v, r * r);
    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    if (sq > zero) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq));
        const f32 s2 = static_cast<f32>(est * est);
        const f32 half_est = static_cast<f32>(est * 0.5);
        const f32 nr =
            static_cast<f32>(-std::fma(static_cast<f64>(s2), static_cast<f64>(sq), -3.0));
        return (nr * half_est) * sq;
    }
    return rad;
#else
    (void)actor;
    (void)scale;
    return 0.0f;
#endif
}

BOTW_EXPORT(0x035da73c, &AttCheckEachOtherArea::parse);
BOTW_EXPORT(0x035dab54, &AttCheckEachOtherArea::calcMtx);
BOTW_EXPORT(0x035db350, &AttCheckEachOtherArea::calcMaxRange);

} // namespace ksys::res
