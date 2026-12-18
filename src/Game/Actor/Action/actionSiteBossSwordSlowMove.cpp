// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordSlowMove.h"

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
BOTW_EXPORT(0x023e3ac8, &SiteBossSwordSlowMove::loadParams_);
BOTW_EXPORT(0x023e473c, &SiteBossSwordSlowMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
