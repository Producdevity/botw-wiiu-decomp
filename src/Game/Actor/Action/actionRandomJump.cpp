// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRandomJump.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

using detail::invSqrt;

[[maybe_unused]] f32 randUnitF32() {
    void* rng = detail::readGlobalPtr(0x1046c948u);
    u32 raw = botw::abi::call<u32>(0x030c499cu, rng);
    return std::bit_cast<f32>((raw >> 9) | 0x3f800000u) - 1.0f;
}

} // namespace

bool RandomJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1c4u, 0x1048a1c0u, 0x10091580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091560u>>(type);
}

bool RandomJump::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void RandomJump::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x48, 0u);
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);

    f32 ang_lim = static_cast<f32>(*detail::ptrOf(mAngleLimit_s));
    f32 ang = std::fmaf(randUnitF32(), ang_lim - (-ang_lim), -ang_lim);

    f32 dist_off = static_cast<f32>(*detail::ptrOf(mDistanceMaxOffset_s));
    f32 dist_min = static_cast<f32>(*detail::ptrOf(mDistanceMin_s));
    f32 dist = std::fmaf(randUnitF32(), dist_off, dist_min);

    f32 h_off = static_cast<f32>(*detail::ptrOf(mHeightMaxOffset_s));
    f32 h_min = static_cast<f32>(*detail::ptrOf(mHeightMin_s));
    f32 h = std::fmaf(randUnitF32(), h_off, h_min);

    void* a2 = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> fwd;
    fwd->x = detail::readField<f32>(a2, 0x200);
    fwd->y = detail::readField<f32>(a2, 0x210);
    fwd->z = detail::readField<f32>(a2, 0x220);

    f32 gx = -detail::readField<f32>(phys, 0x40);
    f32 gy = -detail::readField<f32>(phys, 0x44);
    f32 gz = -detail::readField<f32>(phys, 0x48);
    f32 gsq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
    f32 glen = gsq;
    if (gsq > 0.0f) {
        f32 inv = invSqrt(gsq);
        gx *= inv;
        gy *= inv;
        gz *= inv;
        glen = gsq * inv;
    }
    if (glen < detail::readGlobal<f32>(0x100915a0u)) {
        gx = detail::readGlobal<f32>(0x10549de8u);
        gy = detail::readGlobal<f32>(0x10549decu);
        gz = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> up;
    up->x = gx;
    up->y = gy;
    up->z = gz;
    botw::abi::call<void>(0x037cfcc4u, fwd.ptr(), fwd.ptr(), up.ptr());
    botw::abi::call<void>(0x037ce568u, fwd.ptr(), ang);

    f32 fx = static_cast<f32>(fwd->x);
    f32 fy = static_cast<f32>(fwd->y);
    f32 fz = static_cast<f32>(fwd->z);
    f32 fsq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (fsq > 0.0f) {
        f32 inv = invSqrt(fsq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
        fwd->x = fx;
        fwd->y = fy;
        fwd->z = fz;
    }
    detail::writeField<f32>(this, 0x70, fx);
    detail::writeField<f32>(this, 0x74, fy);
    detail::writeField<f32>(this, 0x78, fz);

    botw::GuestLocal<sead::Vector3f> dst;
    dst->x = fx * dist + static_cast<f32>(pos->x);
    dst->y = fy * dist + static_cast<f32>(pos->y);
    dst->z = std::fmaf(fz, dist, static_cast<f32>(pos->z));

    botw::GuestLocal<sead::Vector3f> grav;
    botw::abi::call<void>(0x02b6659cu, grav.ptr(), detail::ptrOf(mActor));
    f32 dt2 = detail::readGlobal<f32>(0x100915a4u);
    botw::GuestLocal<sead::Vector3f> scaled_grav;
    scaled_grav->x = static_cast<f32>(grav->x) * dt2;
    scaled_grav->y = static_cast<f32>(grav->y) * dt2;
    scaled_grav->z = static_cast<f32>(grav->z) * dt2;

    botw::GuestLocal<be<f32>> out_speed(0.0f);
    botw::GuestLocal<be<f32>> out_time;
    u32 ok = botw::abi::call<u32>(0x02b651a4u, out_time.ptr(), out_speed.ptr(), pos.ptr(),
                                  dst.ptr(), scaled_grav.ptr(), h);
    f32 jump_time = ok != 0u ? static_cast<f32>(*out_time) : 0.0f;
    detail::writeField<f32>(this, 0x30, jump_time);
    detail::writeField<f32>(this, 0x34, jump_time);
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x30));
    botw::abi::call<void>(0x0344a2b8u, phys, 1.0f);
    f32 speed = detail::readField<f32>(this, 0x30) * 30.0f;
    botw::abi::call<void>(0x03448b44u, phys, speed);
    botw::abi::call<void>(0x02b63230u, phys, fwd.ptr());
    botw::abi::call<void>(0x0344e840u, phys, h);
    botw::abi::call<void>(0x0344a3e8u, phys, 1u);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x7c, 0u);
    mASName_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u, 0u, 0u, -1.0f);
}

void RandomJump::loadParams_() {
    getStaticParam(&mAngleLimit_s, "AngleLimit");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMaxOffset_s, "HeightMaxOffset");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMaxOffset_s, "DistanceMaxOffset");
    getStaticParam(&mIsReturnByHitWall_s, "IsReturnByHitWall");
    getStaticParam(&mASName_s, "ASName");
}

void RandomJump::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
    if (res_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_2, detail::globalPtr(0x10549dd0u));
}

bool RandomJump::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x48);
    if (static_cast<s32>(val_1) == 2) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    if ((val_2 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    if (static_cast<s32>(val_1) != 1) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_3 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0236eacc, &RandomJump::leave_);
BOTW_EXPORT(0x0236ec38, &RandomJump::isFinished);
BOTW_EXPORT(0x0236ed84, &RandomJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0236ee40, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236e178, &RandomJump::init_);
BOTW_EXPORT(0x0236e180, &RandomJump::enter_);
BOTW_EXPORT(0x0236eb24, &RandomJump::loadParams_);

} // namespace uking::action
