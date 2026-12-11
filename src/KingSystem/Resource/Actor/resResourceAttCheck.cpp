// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAttCheck.h"

#include <cmath>

namespace ksys::res {

namespace {

struct ActorHandleStorage {
    be<u8> mFlag;
    BOTW_PAD(0x01, 3);
    be<u32> mLink;
    be<u8> mState;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorHandleStorage, 0x0c);

} // namespace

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

f32 AttCheckEachOtherArea::getRadius(const void* actor) const {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(0x035da40cu, this) != 0u)
        return static_cast<f32>(mRadius.mValue);
    botw::GuestLocal<be<f32>> rad(
        static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu)));
    botw::abi::call<void>(0x038697acu, actor, rad.ptr());
    return static_cast<f32>(*rad);
#else
    (void)actor;
    return static_cast<f32>(mRadius.mValue);
#endif
}

f32 AttCheckEachOtherArea::getTop(const void* actor) const {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(0x035da40cu, this) != 0u)
        return static_cast<f32>(mTop.mValue);
    const auto* zero = botw::guest_to_host<const sead::Vector3f>(0x10549dd0u);
    botw::GuestLocal<sead::Vector3f> min_v(*zero);
    botw::GuestLocal<sead::Vector3f> max_v(*zero);
    botw::abi::call<void>(0x030e1e64u, actor, min_v.ptr(), max_v.ptr());
    return static_cast<f32>(max_v->y);
#else
    (void)actor;
    return static_cast<f32>(mTop.mValue);
#endif
}

f32 AttCheckEachOtherArea::getBottom(const void* actor) const {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(0x035da40cu, this) != 0u)
        return static_cast<f32>(mBottom.mValue);
    const auto* zero = botw::guest_to_host<const sead::Vector3f>(0x10549dd0u);
    botw::GuestLocal<sead::Vector3f> min_v(*zero);
    botw::GuestLocal<sead::Vector3f> max_v(*zero);
    botw::abi::call<void>(0x030e1e64u, actor, min_v.ptr(), max_v.ptr());
    return static_cast<f32>(min_v->y);
#else
    (void)actor;
    return static_cast<f32>(mBottom.mValue);
#endif
}

f32 AttCheckEachOtherArea::calcHeightDiff(const Matrix34f* mtx, const sead::Vector3f* target_pos,
                                          const be<f32>* scale) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::Vector3f> y_axis;
    y_axis->x = static_cast<f32>(mtx->m[0][1]);
    y_axis->y = static_cast<f32>(mtx->m[1][1]);
    y_axis->z = static_cast<f32>(mtx->m[2][1]);

    botw::GuestLocal<sead::Vector3f> diff;
    diff->x = static_cast<f32>(mtx->m[0][3]) - static_cast<f32>(target_pos->x);
    diff->y = static_cast<f32>(mtx->m[1][3]) - static_cast<f32>(target_pos->y);
    diff->z = static_cast<f32>(mtx->m[2][3]) - static_cast<f32>(target_pos->z);

    const f32 px = static_cast<f32>(diff->x) * static_cast<f32>(y_axis->x);
    const f32 py = static_cast<f32>(diff->y) * static_cast<f32>(y_axis->y);
    const f32 dot_xy = px + py;
    const f32 dot = std::fma(static_cast<f32>(y_axis->z), static_cast<f32>(diff->z), dot_xy);
    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    const f32 sign = (dot < zero)
                         ? static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102edb30u))
                         : static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed458u));
    const f32 dist = botw::abi::call<f32>(0x037cfd58u, diff.ptr(), y_axis.ptr());
    return (dist * sign) * static_cast<f32>(*scale);
#else
    (void)mtx;
    (void)target_pos;
    (void)scale;
    return 0.0f;
#endif
}

void AttCheckEachOtherArea::calcModelTopBottom(const void* actor, be<f32>* out_top,
                                               be<f32>* out_bottom) const {
#if BOTW_GUEST_LAYOUT
    const auto* zero = botw::guest_to_host<const sead::Vector3f>(0x10549dd0u);
    botw::GuestLocal<sead::Vector3f> min_v(*zero);
    botw::GuestLocal<sead::Vector3f> max_v(*zero);
    botw::abi::call<void>(0x030e1e64u, actor, min_v.ptr(), max_v.ptr());
    *out_top = static_cast<f32>(max_v->y) + static_cast<f32>(mOffsetTop.mValue);
    *out_bottom = static_cast<f32>(min_v->y) - static_cast<f32>(mOffsetBottom.mValue);
#else
    (void)actor;
    (void)out_top;
    (void)out_bottom;
#endif
}

bool AttCheckEachOtherArea::check(const void* actor, const void* target_actor, const Matrix34f* mtx,
                                  const be<f32>* scale, const CheckContext* ctx,
                                  s32 use_margin) const {
#if BOTW_GUEST_LAYOUT
    if (!actor)
        return false;
    if (ctx && static_cast<u8>(ctx->mForcePass) != 0u)
        return true;

    botw::GuestLocal<ActorHandleStorage> handle;
    handle->mFlag = 0u;
    handle->mLink = 0u;
    botw::abi::call<void>(0x031f9dc0u, handle.ptr(), actor);
    handle->mState = 0u;

    const auto* zero_vec = botw::guest_to_host<const sead::Vector3f>(0x10549dd0u);
    botw::GuestLocal<sead::Vector3f> actor_pos(*zero_vec);
    botw::abi::call<void>(0x030e5374u, handle.ptr(), actor_pos.ptr());

    const auto* target_mtx = botw::abi::call<const Matrix34f*>(0x030e3a9cu, target_actor);
    const f32 tx = static_cast<f32>(target_mtx->m[0][3]);
    const f32 ty = static_cast<f32>(target_mtx->m[1][3]);
    const f32 tz = static_cast<f32>(target_mtx->m[2][3]);
    const f32 dz = static_cast<f32>(actor_pos->z) - tz;
    const f32 dx = static_cast<f32>(actor_pos->x) - tx;
    const f32 dist_xz_sq = std::fma(dx, dx, dz * dz);

    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    const f32 my_base_rad = getRadius(handle.ptr()) * static_cast<f32>(*scale);
    f32 rad_bias = 0.0f;
    if (ctx && !(static_cast<f32>(ctx->mRadiusBias) < zero)) {
        rad_bias = static_cast<f32>(ctx->mRadiusBias);
    } else {
        rad_bias = botw::abi::call<f32>(0x035da578u, this);
    }
    const f32 margin_rad = (use_margin != 0) ? botw::abi::call<f32>(0x035da598u, this) : zero;
    const f32 my_rad = (my_base_rad + rad_bias) + margin_rad;

    botw::GuestLocal<be<f32>> target_rad(zero);
    botw::abi::call<void>(0x038697acu, target_actor, target_rad.ptr());
    const f32 total_rad = my_rad + static_cast<f32>(*target_rad);
    if (total_rad * total_rad < dist_xz_sq) {
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return false;
    }

    const f32 height_diff = calcHeightDiff(mtx, actor_pos.ptr(), scale);
    const f32 my_base_top = getTop(handle.ptr()) * static_cast<f32>(*scale);
    const f32 offset_top = botw::abi::call<f32>(0x035da580u, this);
    const f32 margin_top = (use_margin != 0) ? botw::abi::call<f32>(0x035da624u, this) : zero;
    const f32 my_top = ((my_base_top + offset_top) + margin_top) + height_diff;

    const f32 my_base_bot = getBottom(handle.ptr()) * static_cast<f32>(*scale);
    const f32 offset_bot = botw::abi::call<f32>(0x035da588u, this);
    const f32 margin_bot = (use_margin != 0) ? botw::abi::call<f32>(0x035da6b0u, this) : zero;
    const f32 my_bot = ((my_base_bot - offset_bot) - margin_bot) + height_diff;

    botw::GuestLocal<be<f32>> out_top(zero);
    botw::GuestLocal<be<f32>> out_bot(zero);
    calcModelTopBottom(target_actor, out_top.ptr(), out_bot.ptr());

    const f32 dy = ty - static_cast<f32>(actor_pos->y);
    const f32 target_top = static_cast<f32>(*out_top) + dy;
    const f32 target_bot = static_cast<f32>(*out_bot) + dy;

    bool hit = false;
    if (!(my_bot > target_top) && !(target_top > my_top)) {
        hit = true;
    } else if (!(my_bot > target_bot) && !(target_bot > my_top)) {
        hit = true;
    } else if (!(target_bot > my_bot) && !(my_bot > target_top)) {
        hit = true;
    }

    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    return hit;
#else
    (void)actor;
    (void)target_actor;
    (void)mtx;
    (void)scale;
    (void)ctx;
    (void)use_margin;
    return false;
#endif
}

f32 AttCheckEachOtherArea::calcTop(const void* actor, s32 use_margin, f32 scale) const {
#if BOTW_GUEST_LAYOUT
    const f32 base = getTop(actor) * scale;
    const f32 offset = botw::abi::call<f32>(0x035da580u, this);
    const f32 margin = (use_margin != 0)
                           ? botw::abi::call<f32>(0x035da624u, this)
                           : static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    return (base + offset) + margin;
#else
    (void)actor;
    (void)use_margin;
    (void)scale;
    return 0.0f;
#endif
}

f32 AttCheckEachOtherArea::calcBottom(const void* actor, s32 use_margin, f32 scale) const {
#if BOTW_GUEST_LAYOUT
    const f32 base = getBottom(actor) * scale;
    const f32 offset = botw::abi::call<f32>(0x035da588u, this);
    const f32 margin = (use_margin != 0)
                           ? botw::abi::call<f32>(0x035da6b0u, this)
                           : static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    return (base - offset) - margin;
#else
    (void)actor;
    (void)use_margin;
    (void)scale;
    return 0.0f;
#endif
}

f32 AttCheckEachOtherArea::calcRadius(const void* actor, s32 use_margin, f32 scale,
                                      f32 bias) const {
#if BOTW_GUEST_LAYOUT
    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    const f32 base = getRadius(actor) * scale;
    const f32 adj = (bias < zero) ? botw::abi::call<f32>(0x035da578u, this) : bias;
    const f32 margin = (use_margin != 0) ? botw::abi::call<f32>(0x035da598u, this) : zero;
    return (base + adj) + margin;
#else
    (void)actor;
    (void)use_margin;
    (void)scale;
    (void)bias;
    return 0.0f;
#endif
}

f32 AttCheckEachOtherArea::calcMaxRange(const void* actor, const be<f32>* scale) const {
#if BOTW_GUEST_LAYOUT
    const f32 s = static_cast<f32>(*scale);
    const f32 top = calcTop(actor, 1, s);
    const f32 bottom = calcBottom(actor, 1, s);
    const f32 abs_top = std::fabs(top);
    const f32 abs_bot = std::fabs(bottom);
    const f32 max_v = ((abs_bot - abs_top) >= 0.0f) ? abs_bot : abs_top;
    const f32 v = max_v + static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ee3f4u));
    const f32 radius_bias = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102edb30u));
    const f32 rad = calcRadius(actor, 1, s, radius_bias);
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
    return zero * sq;
#else
    (void)actor;
    (void)scale;
    return 0.0f;
#endif
}

BOTW_EXPORT(0x035da414, &AttCheckEachOtherArea::getRadius);
BOTW_EXPORT(0x035da470, &AttCheckEachOtherArea::getTop);
BOTW_EXPORT(0x035da4f4, &AttCheckEachOtherArea::getBottom);
BOTW_EXPORT(0x035da73c, &AttCheckEachOtherArea::parse);
BOTW_EXPORT(0x035dab54, &AttCheckEachOtherArea::calcMtx);
BOTW_EXPORT(0x035dab60, &AttCheckEachOtherArea::calcHeightDiff);
BOTW_EXPORT(0x035daca4, &AttCheckEachOtherArea::calcModelTopBottom);
BOTW_EXPORT(0x035dad40, &AttCheckEachOtherArea::check);
BOTW_EXPORT(0x035db180, &AttCheckEachOtherArea::calcTop);
BOTW_EXPORT(0x035db210, &AttCheckEachOtherArea::calcBottom);
BOTW_EXPORT(0x035db2a0, &AttCheckEachOtherArea::calcRadius);
BOTW_EXPORT(0x035db350, &AttCheckEachOtherArea::calcMaxRange);

bool AttCheckAngle::parse(const CreateArg&) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x035e0ed8u, reinterpret_cast<u8*>(this) + 0x4cu, &mObj, 0x102ee3f8u,
                          0x102ee400u, 0x102ee408u, 0x102ee42cu);
    const u32 name_cstr = *botw::guest_to_host<const be<u32>>(0x1047aee4u);
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_cstr));
    botw::GuestLocal<sead::SafeString> label(sead::SafeString::fromGuestAddr(0x102ee410u));
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102ee418u));
    mAngleParam.initializeListNode(*name, *label, *meta, &mObj);
    mAngleRad = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
#endif
    return true;
}

bool AttCheckAngle::check(const void* actor, const void* target_actor,
                          const AttCheckEachOtherArea::Matrix34f* mtx) const {
#if BOTW_GUEST_LAYOUT
    const auto* pos_a = botw::abi::call<const sead::Vector3f*>(0x037988bcu, actor);
    const auto* pos_b = botw::abi::call<const sead::Vector3f*>(0x030e3b74u, target_actor);

    const f32 zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ed45cu));
    const f32 three = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ede0cu));
    const f32 half = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ede08u));

    auto normalize_xz = [&](f32& x, f32& y, f32& z) -> bool {
        f32 len = std::fma(x, x, z * z);
        if (len > zero) {
            const f64 est = 1.0 / std::sqrt(static_cast<f64>(len));
            const f32 s2 = static_cast<f32>(est * est);
            const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
            const f32 nr = static_cast<f32>(
                -std::fma(static_cast<f64>(s2), static_cast<f64>(len), -static_cast<f64>(three)));
            const f32 inv = nr * half_est;
            x *= inv;
            y *= inv;
            z *= inv;
            len *= inv;
        }
        return !(zero == len);
    };

    f32 dx = static_cast<f32>(pos_b->x) - static_cast<f32>(pos_a->x);
    f32 dy = zero;
    f32 dz = static_cast<f32>(pos_b->z) - static_cast<f32>(pos_a->z);
    if (!normalize_xz(dx, dy, dz))
        return false;

    f32 fax = -static_cast<f32>(mtx->m[2][0]);
    f32 fay = zero;
    f32 faz = static_cast<f32>(mtx->m[0][0]);
    if (!normalize_xz(fax, fay, faz))
        return false;

    const auto* target_mtx =
        botw::abi::call<const AttCheckEachOtherArea::Matrix34f*>(0x030e3a9cu, target_actor);
    f32 fbx = static_cast<f32>(target_mtx->m[0][2]);
    f32 fby = zero;
    f32 fbz = static_cast<f32>(target_mtx->m[2][2]);
    if (!normalize_xz(fbx, fby, fbz))
        return false;

    const f32 dpx = fax * dx;
    const f32 dpy = fay * dy;
    const f32 dot_dir = std::fma(dz, faz, dpx + dpy);

    const f32 fpx = fax * fbx;
    const f32 fpy = fay * fby;
    const f32 dot_fwd = std::fma(faz, fbz, fpx + fpy);

    const f32 cos_lim = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(mAngleRad));
    if (zero < dot_dir) {
        if (dot_fwd > -cos_lim)
            return false;
        return true;
    }
    if (cos_lim > dot_fwd)
        return false;
    return true;
#else
    (void)actor;
    (void)target_actor;
    (void)mtx;
    return false;
#endif
}

BOTW_EXPORT(0x035db464, &AttCheckAngle::check);
BOTW_EXPORT(0x035db744, &AttCheckAngle::parse);

} // namespace ksys::res
