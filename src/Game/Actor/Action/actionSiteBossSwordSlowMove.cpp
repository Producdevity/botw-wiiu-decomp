// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordSlowMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

[[maybe_unused]] f32 invSqrt(f32 x) {
    f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    f32 est_sq = static_cast<f32>(est * est);
    f32 half_est = static_cast<f32>(est * 0.5);
    f32 corr = static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(x), -3.0));
    return corr * half_est;
}

} // namespace

void SiteBossSwordSlowMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & ~0x20u);

    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a5cf0u);
    }
    if (void* a2 = detail::ptrOf(mActor); a2 != nullptr)
        detail::vcallAt<u32>(a2, 0xe8, 0x0c, detail::globalPtr(0x10487aa0u));

    void* a3 = detail::ptrOf(mActor);
    f32 m02 = detail::readField<f32>(a3, 0x200);
    f32 m03 = detail::readField<f32>(a3, 0x204);
    f32 m13 = detail::readField<f32>(a3, 0x214);
    f32 m22 = detail::readField<f32>(a3, 0x220);
    f32 m23 = detail::readField<f32>(a3, 0x224);

    f32 p0x = m03;
    f32 p0y = m13;
    f32 p0z = m23;
    const sead::Vector3f* img0 = detail::ptrOf(mAfterImage0Pos_d);
    f32 p1x = static_cast<f32>(img0->x);
    f32 p1y = static_cast<f32>(img0->y);
    f32 p1z = static_cast<f32>(img0->z);

    f32 cur_f = static_cast<f32>(*detail::ptrOf(mCurrentFrame_d));
    f32 f0 = static_cast<f32>(*detail::ptrOf(mAfterImage0AppearFrame_s));
    f32 ratio = cur_f / f0;
    if (!(cur_f < f0)) {
        f32 f1 = static_cast<f32>(*detail::ptrOf(mAfterImage1AppearFrame_s));
        if (cur_f < f1) {
            const sead::Vector3f* img1 = detail::ptrOf(mAfterImage1Pos_d);
            p0x = static_cast<f32>(img0->x);
            p0y = static_cast<f32>(img0->y);
            p0z = static_cast<f32>(img0->z);
            p1x = static_cast<f32>(img1->x);
            p1y = static_cast<f32>(img1->y);
            p1z = static_cast<f32>(img1->z);
            ratio = (f1 - cur_f) / (f1 - f0);
        } else {
            f32 fa = static_cast<f32>(*detail::ptrOf(mAppearFrame_s));
            const sead::Vector3f* img1 = detail::ptrOf(mAfterImage1Pos_d);
            const sead::Vector3f* dst = detail::ptrOf(mMoveDstPos_d);
            p0x = static_cast<f32>(img1->x);
            p0y = static_cast<f32>(img1->y);
            p0z = static_cast<f32>(img1->z);
            p1x = static_cast<f32>(dst->x);
            p1y = static_cast<f32>(dst->y);
            p1z = static_cast<f32>(dst->z);
            ratio = (fa - cur_f) / (fa - f1);
        }
    }

    f32 dx = p1x - p0x;
    f32 dy = p1y - p0y;
    f32 dz = p1z - p0z;
    f32 dsq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    f32 dist = dsq;
    if (dsq > 0.0f) {
        f32 inv = invSqrt(dsq);
        dist = dsq * inv;
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    f32 clamped_ratio = (1.0f - ratio) >= 0.0f ? ratio : 1.0f;
    f32 step = dist * clamped_ratio;
    botw::GuestLocal<sead::Vector3f> new_pos;
    new_pos->x = dx * step + p0x;
    new_pos->y = dy * step + p0y;
    new_pos->z = std::fmaf(dz, step, p0z);
    botw::abi::call<void>(0x0344b8e4u, phys, new_pos.ptr());

    f32 fx = m02;
    f32 fy = 0.0f;
    f32 fz = m22;
    f32 fsq = std::fmaf(fx, fx, fz * fz);
    if (fsq > 0.0f) {
        f32 inv = invSqrt(fsq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
    }
    botw::GuestLocal<sead::Vector3f> fwd_vec;
    fwd_vec->x = fx;
    fwd_vec->y = fy;
    fwd_vec->z = fz;

    botw::GuestLocal<sead::Vector3f> to_dst;
    to_dst->x = p1x - static_cast<f32>(new_pos->x);
    to_dst->y = p1y - static_cast<f32>(new_pos->y);
    to_dst->z = p1z - static_cast<f32>(new_pos->z);
    botw::GuestLocal<sead::Vector3f> up;
    up->x = detail::readGlobal<f32>(0x10549de8u);
    up->y = detail::readGlobal<f32>(0x10549decu);
    up->z = detail::readGlobal<f32>(0x10549df0u);
    botw::abi::call<void>(0x037cfcc4u, to_dst.ptr(), to_dst.ptr(), up.ptr());

    f32 tx = static_cast<f32>(to_dst->x);
    f32 ty = static_cast<f32>(to_dst->y);
    f32 tz = static_cast<f32>(to_dst->z);
    f32 tsq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (tsq > 0.0f) {
        f32 inv = invSqrt(tsq);
        tx *= inv;
        ty *= inv;
        tz *= inv;
        to_dst->x = tx;
        to_dst->y = ty;
        to_dst->z = tz;
    }

    botw::GuestLocal<sead::Vector3f> cross_out;
    botw::GuestLocal<be<f32>> angle_out;
    botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), fwd_vec.ptr(),
                          to_dst.ptr(), detail::globalPtr(0x10549de8u));
    f32 deg = (static_cast<f32>(*angle_out) * detail::readGlobal<f32>(0x100a5d10u)) *
              static_cast<f32>(cross_out->y);
    u32 as_addr = (!(deg < 0.0f) && deg < 180.0f) ? 0x100a5d1cu : 0x100a5d28u;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(as_addr), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x3c), detail::ptrOf(mActor));

    f32 rem = static_cast<f32>(*detail::ptrOf(mAppearFrame_s)) -
              static_cast<f32>(*detail::ptrOf(mCurrentFrame_d));
    detail::writeField<f32>(this, 0x38, -1.0f);
    detail::writeField<f32>(this, 0x30, rem);
    detail::writeField<f32>(this, 0x34, rem);
}

void SiteBossSwordSlowMove::calc_() {
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x3c), detail::ptrOf(mActor));

    void* actor = detail::ptrOf(mActor);
    const f32 p0x = detail::readField<f32>(actor, 0x204);
    const f32 p0y = detail::readField<f32>(actor, 0x214);
    const f32 p0z = detail::readField<f32>(actor, 0x224);
    const f32 m02 = detail::readField<f32>(actor, 0x200);
    const f32 m22 = detail::readField<f32>(actor, 0x220);

    botw::GuestLocal<std::array<be<u32>, 3>> up;
    (*up)[0] = detail::readGlobal<u32>(0x10549de8u);
    (*up)[1] = detail::readGlobal<u32>(0x10549decu);
    (*up)[2] = detail::readGlobal<u32>(0x10549df0u);

    const sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    const sead::Vector3f* dst = detail::ptrOf(mMoveDstPos_d);
    botw::GuestLocal<sead::Vector3f> to_target;
    to_target->x = static_cast<f32>(target->x) - static_cast<f32>(dst->x);
    to_target->y = static_cast<f32>(target->y) - static_cast<f32>(dst->y);
    to_target->z = static_cast<f32>(target->z) - static_cast<f32>(dst->z);
    botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), up.ptr());

    const f32 zero_f = detail::readGlobal<f32>(0x100a5d00u);
    f32 tx = static_cast<f32>(to_target->x);
    f32 ty = static_cast<f32>(to_target->y);
    f32 tz = static_cast<f32>(to_target->z);
    const f32 tsq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (tsq > zero_f) {
        const f32 inv = invSqrt(tsq);
        tx *= inv;
        ty *= inv;
        tz *= inv;
        to_target->x = tx;
        to_target->y = ty;
        to_target->z = tz;
    }

    botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x3c), to_target.ptr(), up.ptr(), 1u,
                          detail::readGlobal<f32>(0x100a5d34u),
                          detail::readGlobal<f32>(0x100a5d38u),
                          detail::readGlobal<f32>(0x100a5d3cu));
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x30));

    const f32 rem = detail::readField<f32>(this, 0x30);
    if (!(rem > detail::readGlobal<f32>(0x100a5d40u))) {
        botw::abi::call<void>(0x0344ae90u, phys, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, phys, detail::globalPtr(0x10549dd0u));
        detail::setFinished(this);
        return;
    }

    const sead::Vector3f* dst_pos = detail::ptrOf(mMoveDstPos_d);
    f32 gx = static_cast<f32>(dst_pos->x);
    f32 gy = static_cast<f32>(dst_pos->y);
    f32 gz = static_cast<f32>(dst_pos->z);

    const f32 appear = static_cast<f32>(*detail::ptrOf(mAppearFrame_s));
    const f32 elapsed = appear - rem;
    const f32 f0 = static_cast<f32>(*detail::ptrOf(mAfterImage0AppearFrame_s));
    bool check_anim = false;
    if (elapsed < f0) {
        const sead::Vector3f* img0 = detail::ptrOf(mAfterImage0Pos_d);
        gx = static_cast<f32>(img0->x);
        gy = static_cast<f32>(img0->y);
        gz = static_cast<f32>(img0->z);
    } else {
        const f32 f1 = static_cast<f32>(*detail::ptrOf(mAfterImage1AppearFrame_s));
        if (elapsed < f1) {
            const sead::Vector3f* img1 = detail::ptrOf(mAfterImage1Pos_d);
            gx = static_cast<f32>(img1->x);
            gy = static_cast<f32>(img1->y);
            gz = static_cast<f32>(img1->z);
            if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0x30), appear - f0) != 0u)
                check_anim = true;
        } else {
            if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0x30), appear - f1) != 0u)
                check_anim = true;
        }
    }

    f32 dx = gx - p0x;
    f32 dy = gy - p0y;
    f32 dz = gz - p0z;
    const f32 dsq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    f32 dist = dsq;
    if (dsq > zero_f) {
        const f32 inv = invSqrt(dsq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        dist = dsq * inv;
    }

    if (check_anim) {
        f32 fx = m02;
        f32 fy = zero_f;
        f32 fz = m22;
        const f32 fsq = std::fmaf(fx, fx, fz * fz);
        if (fsq > zero_f) {
            const f32 inv = invSqrt(fsq);
            fx *= inv;
            fy *= inv;
            fz *= inv;
        }
        botw::GuestLocal<sead::Vector3f> fwd_vec;
        fwd_vec->x = fx;
        fwd_vec->y = fy;
        fwd_vec->z = fz;

        botw::GuestLocal<sead::Vector3f> delta_dir;
        delta_dir->x = dx;
        delta_dir->y = dy;
        delta_dir->z = dz;

        botw::GuestLocal<sead::Vector3f> cross_out;
        botw::GuestLocal<be<f32>> angle_out;
        botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), fwd_vec.ptr(),
                              delta_dir.ptr(), detail::globalPtr(0x10549de8u));
        const f32 deg = (static_cast<f32>(*angle_out) * detail::readGlobal<f32>(0x100a5d10u)) *
                        static_cast<f32>(cross_out->y);
        const u32 as_addr = (!(deg < zero_f) && deg < detail::readGlobal<f32>(0x100a5d14u))
                                ? 0x100a5d48u
                                : 0x100a5d54u;
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(as_addr), 0u, 0u, 0u,
                              detail::readGlobal<f32>(0x100a5d18u));
    }

    const f32 max_step = detail::readGlobal<f32>(0x100a5d44u);
    const f32 step = (dist - max_step >= 0.0f) ? max_step : dist;
    const f32 nx = dx * step + p0x;
    const f32 ny = dy * step + p0y;
    const f32 nz = std::fmaf(dz, step, p0z);

    botw::GuestLocal<std::array<be<u32>, 12>> mtx;
    (*mtx)[0] = detail::readField<u32>(this, 0x3c);
    (*mtx)[1] = detail::readField<u32>(this, 0x40);
    (*mtx)[2] = detail::readField<u32>(this, 0x44);
    (*mtx)[3] = std::bit_cast<u32>(nx);
    (*mtx)[4] = detail::readField<u32>(this, 0x48);
    (*mtx)[5] = detail::readField<u32>(this, 0x4c);
    (*mtx)[6] = detail::readField<u32>(this, 0x50);
    (*mtx)[7] = std::bit_cast<u32>(ny);
    (*mtx)[8] = detail::readField<u32>(this, 0x54);
    (*mtx)[9] = detail::readField<u32>(this, 0x58);
    (*mtx)[10] = detail::readField<u32>(this, 0x5c);
    (*mtx)[11] = std::bit_cast<u32>(nz);
    botw::abi::call<void>(0x0344b07cu, phys, mtx.ptr());
}

void SiteBossSwordSlowMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool SiteBossSwordSlowMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a80cu, 0x1048a808u, 0x100a5ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5c80u>>(type);
}

BOTW_EXPORT(0x023e2f50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e2fac, &SiteBossSwordSlowMove::enter_);
BOTW_EXPORT(0x023e34f4, &SiteBossSwordSlowMove::calc_);
BOTW_EXPORT(0x023e3ac8, &SiteBossSwordSlowMove::loadParams_);
BOTW_EXPORT(0x023e473c, &SiteBossSwordSlowMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
