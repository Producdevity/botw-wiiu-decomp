// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDirectToWindDirection.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct Mtx34Buf {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Mtx34Buf, 0x30);

f32 rsqrtFastWithConsts(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    const f32 nr = -std::fmaf(sq, x, -three);
    return nr * half_est;
}

} // namespace

bool DirectToWindDirection::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487efcu, 0x10487ef8u, 0x10032218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100321f8u>>(type);
}

bool DirectToWindDirection::init_(sead::Heap* heap) { return true; }

void DirectToWindDirection::enter_(ksys::act::ai::InlineParamPack* params) {}

void DirectToWindDirection::calc_() {
    void* actor = detail::ptrOf(mActor);
    const f32 prev_angle = static_cast<f32>(mCurAngle);
    void* area_or_wind = detail::vcallAt<void*>(actor, 0xe8, 0x30c);
    if (area_or_wind == nullptr)
        return;

    const u32 wind_flag = (detail::readField<u32>(area_or_wind, 8) >> 24u) & 1u;
    const void* wind_src =
        (wind_flag == 0u) ? detail::fieldPtr(area_or_wind, 0xb8) : detail::globalPtr(0x10549dd0u);
    botw::GuestLocal<sead::Vector3f> wind_dir{};
    detail::copyWords(wind_dir.ptr(), wind_src, 3u);

    const f32 wind_speed = botw::abi::call<f32>(0x03c6fcf0u, wind_dir.ptr());
    const f32 zero = detail::readGlobal<f32>(0x100321f4u);
    const f32 half = detail::readGlobal<f32>(0x100321ecu);
    const f32 three = detail::readGlobal<f32>(0x1003222cu);
    const f32 speed_diff = wind_speed - detail::readGlobal<f32>(0x10032228u);
    const f32 eff_speed = (speed_diff >= 0.0f) ? speed_diff : zero;

    const f32 wx = static_cast<f32>(wind_dir->x);
    const f32 wy = static_cast<f32>(wind_dir->y);
    const f32 wz = static_cast<f32>(wind_dir->z);
    const f32 wind_len_sq = std::fmaf(wz, wz, std::fmaf(wx, wx, wy * wy));
    if (wind_len_sq > zero) {
        const f32 inv = rsqrtFastWithConsts(wind_len_sq, half, three);
        wind_dir->x = (wx * inv) * eff_speed;
        wind_dir->y = (wy * inv) * eff_speed;
        wind_dir->z = (wz * inv) * eff_speed;
    } else {
        wind_dir->x = wx * eff_speed;
        wind_dir->y = wy * eff_speed;
        wind_dir->z = wz * eff_speed;
    }

    const u16 area_flags = detail::readField<u16>(area_or_wind, 0x84);
    if (((area_flags >> 13u) & 1u) != 0u) {
        mTimer = detail::readGlobal<f32>(0x10032230u);
        detail::copyWords(&mWindVec, detail::fieldPtr(area_or_wind, 0xf4), 3u);
    }

    if (static_cast<f32>(mTimer) > zero) {
        botw::abi::call<void>(0x0379241cu, &mTimer, detail::readGlobal<f32>(0x10032234u));
        const f32 scale = detail::readGlobal<f32>(0x10032238u);
        wind_dir->x = static_cast<f32>(mWindVec.x) * scale;
        wind_dir->y = static_cast<f32>(mWindVec.y) * scale;
        wind_dir->z = static_cast<f32>(mWindVec.z) * scale;
    }

    botw::GuestLocal<Mtx34Buf> inv_mtx{};
    botw::abi::call<void>(0x03c6ff74u, detail::fieldPtr(actor, 0x1f8), inv_mtx.ptr());

    botw::GuestLocal<sead::Vector3f> local_wind{};
    botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(), wind_dir.ptr(), local_wind.ptr());

    botw::GuestLocal<sead::Vector3f> up{};
    std::memcpy(up.ptr(), detail::ptrOf(mUpDir_s), sizeof(sead::Vector3f));
    const f32 ux = static_cast<f32>(up->x);
    const f32 uy = static_cast<f32>(up->y);
    const f32 uz = static_cast<f32>(up->z);
    const f32 up_len_sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    if (up_len_sq > zero) {
        const f32 inv = rsqrtFastWithConsts(up_len_sq, half, three);
        up->x = ux * inv;
        up->y = uy * inv;
        up->z = uz * inv;
    }

    botw::GuestLocal<sead::Vector3f> front{};
    std::memcpy(front.ptr(), detail::ptrOf(mFrontDir_s), sizeof(sead::Vector3f));
    const f32 fx = static_cast<f32>(front->x);
    const f32 fy = static_cast<f32>(front->y);
    const f32 fz = static_cast<f32>(front->z);
    const f32 front_len_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (front_len_sq > zero) {
        const f32 inv = rsqrtFastWithConsts(front_len_sq, half, three);
        front->x = fx * inv;
        front->y = fy * inv;
        front->z = fz * inv;
    }

    const f32 up_x = static_cast<f32>(up->x);
    const f32 up_y = static_cast<f32>(up->y);
    const f32 up_z = static_cast<f32>(up->z);
    const f32 lw_x = static_cast<f32>(local_wind->x);
    const f32 lw_y = static_cast<f32>(local_wind->y);
    const f32 lw_z = static_cast<f32>(local_wind->z);
    const f32 up_dot_lw = std::fmaf(up_z, lw_z, (up_x * lw_x) + (up_y * lw_y));

    const f32 px = lw_x - (up_x * up_dot_lw);
    const f32 py = lw_y - (up_y * up_dot_lw);
    const f32 pz = lw_z - (up_z * up_dot_lw);
    local_wind->x = px;
    local_wind->y = py;
    local_wind->z = pz;

    f32 proj_len = std::fmaf(pz, pz, std::fmaf(px, px, py * py));
    if (proj_len > zero) {
        const f32 inv = rsqrtFastWithConsts(proj_len, half, three);
        local_wind->x = px * inv;
        local_wind->y = py * inv;
        local_wind->z = pz * inv;
        proj_len *= inv;
    }

    botw::GuestLocal<be<u32>> bone_idx{};
    *bone_idx.ptr() = 0u;
    void* ctrl = detail::readPtr(actor, 0x330);
    void* slot = (detail::readField<u32>(ctrl, 0x1c) != 0u)
                     ? detail::readPtr(detail::readPtr(ctrl, 0x24), 0)
                     : nullptr;
    void* target = detail::readPtr(slot, 0);

    botw::GuestLocal<Mtx34Buf> out_mtx90{};
    botw::GuestLocal<sead::Vector3f> out_vecC0{};
    detail::vcallAt<void>(target, 0x74, 0x64, out_mtx90.ptr(), out_vecC0.ptr(), 0u);

    botw::GuestLocal<sead::Vector3f> out_front{};
    botw::abi::call<void>(0x03c6fe08u, out_mtx90.ptr(), front.ptr(), out_front.ptr());

    const f32 dot =
        std::fmaf(static_cast<f32>(out_front->z), static_cast<f32>(local_wind->z),
                  (static_cast<f32>(out_front->x) * static_cast<f32>(local_wind->x)) +
                      (static_cast<f32>(out_front->y) * static_cast<f32>(local_wind->y)));

    botw::GuestLocal<sead::Vector3f> cross_vec{};
    botw::abi::call<void>(0x03c6fc8cu, out_front.ptr(), local_wind.ptr(), cross_vec.ptr());
    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_vec.ptr());
    const f32 angle = botw::abi::call<f32>(0x02022574u, cross_len, dot);

    const f32 one = detail::readGlobal<f32>(0x100321f0u);
    const f32 rot_speed = static_cast<f32>(*mRotSpeed_s);
    const f32 weight = std::fmaf(dot, half, half);
    f32 factor = one;
    if (weight >= zero) {
        const f32 clamped_w = (weight > one) ? one : weight;
        factor = one - clamped_w;
    }
    const f32 max_delta = proj_len * rot_speed;
    const f32 weighted_angle = angle * factor;
    const f32 step_mag = (max_delta - weighted_angle >= 0.0f) ? weighted_angle : max_delta;

    const f32 cross_dot_up = std::fmaf(static_cast<f32>(cross_vec->z), up_z,
                                       (static_cast<f32>(cross_vec->x) * up_x) +
                                           (static_cast<f32>(cross_vec->y) * up_y));
    const f32 sign = (cross_dot_up >= 0.0f) ? one : detail::readGlobal<f32>(0x10032234u);
    const f32 delta = step_mag * sign;

    const f32 max_step = (static_cast<f32>(mTimer) > zero)
                             ? detail::readGlobal<f32>(0x1003223cu)
                             : (detail::readGlobal<f32>(0x10032240u) * proj_len);

    f32 diff = delta - prev_angle;
    if ((delta > zero && delta > prev_angle) || (!(delta > zero) && delta < prev_angle)) {
        if (diff < -max_step)
            diff = -max_step;
        else if (diff > max_step)
            diff = max_step;
    }

    const f32 new_angle = prev_angle + diff;
    mCurAngle = new_angle;

    f32 ang = static_cast<f32>(mAngVel) + new_angle;
    const f32 rot_max = static_cast<f32>(*mRotMax_s);
    if (ang < -rot_max)
        ang = -rot_max;
    else if (rot_max < ang)
        ang = rot_max;
    mAngVel = ang;

    if (ang < detail::readGlobal<f32>(0x10032244u)) {
        ang += detail::readGlobal<f32>(0x10032248u);
        mAngVel = ang;
    } else if (!(detail::readGlobal<f32>(0x1003224cu) >= ang)) {
        ang -= detail::readGlobal<f32>(0x10032248u);
        mAngVel = ang;
    }

    botw::abi::call<void>(0x02017804u, out_mtx90.ptr(), up.ptr(), ang);
    botw::abi::call<void>(0x03986004u, detail::readPtr(actor, 0x330), bone_idx.ptr(),
                          out_mtx90.ptr());

    botw::GuestLocal<Mtx34Buf> actor_mtx_copy{};
    detail::copyWords(actor_mtx_copy.ptr(), detail::fieldPtr(actor, 0x1f8), 12u);
    botw::abi::call<void>(0x03c6fe90u, actor_mtx_copy.ptr(), out_mtx90.ptr(), actor_mtx_copy.ptr());

    if (void* mgr = detail::readPtr(actor, 0x448); mgr != nullptr) {
        if (void* body = botw::abi::call<void*>(0x032a0f48u, mgr, 0u); body != nullptr) {
            if (detail::readField<s32>(body, 0x1f4) > 0) {
                botw::abi::call<void>(0x032a5a0cu, body);
                void* sub_body = detail::readPtr(body, 0x1f8);
                void* rb = detail::readPtr(sub_body, 0);
                botw::abi::call<void>(0x03489a80u, rb, actor_mtx_copy.ptr(),
                                      detail::readGlobal<f32>(0x10032250u));
            }
        }
    }
}

void DirectToWindDirection::leave_() {}

void DirectToWindDirection::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotMax_s, "RotMax");
    getStaticParam(&mFrontDir_s, "FrontDir");
    getStaticParam(&mUpDir_s, "UpDir");
}

BOTW_EXPORT(0x02161aa4, &DirectToWindDirection::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02161128, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0216117c, &DirectToWindDirection::init_);
BOTW_EXPORT(0x02161184, &DirectToWindDirection::enter_);
BOTW_EXPORT(0x02161188, &DirectToWindDirection::calc_);
BOTW_EXPORT(0x021618ec, &DirectToWindDirection::leave_);
BOTW_EXPORT(0x021618f0, &DirectToWindDirection::loadParams_);

} // namespace uking::action
