// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuard.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

f32 guardInvSqrt(f32 x, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * half;
    const f32 corr = detail::nmsub(est_sq, x, three);
    return corr * half_est;
}

void copyVec3Raw(sead::Vector3f* dst, const void* src) {
    be<u32> words[3]{};
    std::memcpy(words, src, sizeof(words));
    std::memcpy(dst, words, sizeof(words));
}

void copyActorFrontRaw(sead::Vector3f* dst, const void* actor) {
    const u32 x = detail::readField<u32>(actor, 0x200);
    const u32 y = detail::readField<u32>(actor, 0x210);
    const u32 z = detail::readField<u32>(actor, 0x220);
    const be<u32> words[3] = {x, y, z};
    std::memcpy(dst, words, sizeof(words));
}

sead::Vector3f computeUpVector(const void* phys, f32 zero, f32 half, f32 three, f32 eps) {
    sead::Vector3f up{};
    const f32 ux = -detail::readField<f32>(phys, 0x40);
    const f32 uy = -detail::readField<f32>(phys, 0x44);
    const f32 uz = -detail::readField<f32>(phys, 0x48);
    up.x = ux;
    up.y = uy;
    up.z = uz;
    const f32 sq_len = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 len = sq_len;
    if (sq_len > zero) {
        const f32 inv = guardInvSqrt(sq_len, half, three);
        up.x = ux * inv;
        up.y = uy * inv;
        up.z = uz * inv;
        len = sq_len * inv;
    }
    if (len < eps) {
        copyVec3Raw(&up, detail::globalPtr(0x10549de8u));
    }
    return up;
}

void projectAndNormalize(sead::Vector3f* dir, const void* phys, f32 zero, f32 half, f32 three,
                         f32 eps) {
    botw::GuestLocal<sead::Vector3f> up(computeUpVector(phys, zero, half, three, eps));
    botw::abi::call<void>(0x037cfcc4u, dir, dir, up.ptr());
    const f32 dx = static_cast<f32>(dir->x);
    const f32 dy = static_cast<f32>(dir->y);
    const f32 dz = static_cast<f32>(dir->z);
    const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (sq_len > zero) {
        const f32 inv = guardInvSqrt(sq_len, half, three);
        dir->x = dx * inv;
        dir->y = dy * inv;
        dir->z = dz * inv;
    }
}

} // namespace

void Guard::enter_(ksys::act::ai::InlineParamPack* params) {
    void* const phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!phys)
        return;

    botw::abi::call<void>(0x022c4950u, this, params);
    const u32 has_target = botw::abi::call<u32>(0x02c19788u, detail::ptrOf(mActor));

    const f32 half = detail::readGlobal<f32>(0x10067620u);
    const f32 zero = detail::readGlobal<f32>(0x1006761cu);
    const f32 three = detail::readGlobal<f32>(0x10067624u);

    botw::GuestLocal<sead::Vector3f> target_dir{};
    if (has_target == 0u) {
        void* const actor = detail::ptrOf(mActor);
        copyActorFrontRaw(target_dir.ptr(), actor);
        botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 16u, 0u, zero);
        detail::vcallAt<void>(this, 0xc, 0x134);
        copyVec3Raw(&mTargetDir, target_dir.ptr());
    } else {
        void* const target = botw::abi::call<void*>(0x02b75304u, detail::ptrOf(mActor));
        if (target == nullptr) {
            void* const actor = detail::ptrOf(mActor);
            copyActorFrontRaw(target_dir.ptr(), actor);
            botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 16u, 0u, zero);
            detail::vcallAt<void>(this, 0xc, 0x134);
            copyVec3Raw(&mTargetDir, target_dir.ptr());
        } else {
            if (botw::abi::call<u32>(0x02c17e84u, target, 8u) != 0u) {
                copyActorFrontRaw(target_dir.ptr(), detail::ptrOf(mActor));
            } else {
                const u32 status_res =
                    botw::abi::call<u32>(0x03397b64u, detail::fieldPtr(target, 0xbc));
                const f32 eps = detail::readGlobal<f32>(0x10067628u);
                if (status_res != 0u) {
                    const f32 vx = detail::readField<f32>(target, 0x6c);
                    const f32 vz = detail::readField<f32>(target, 0x74);
                    if (vx == zero && vz == zero) {
                        copyActorFrontRaw(target_dir.ptr(), detail::ptrOf(mActor));
                    } else {
                        target_dir->x = -vx;
                        target_dir->y = detail::readGlobal<f32>(0x1006762cu);
                        target_dir->z = -vz;
                        projectAndNormalize(target_dir.ptr(), phys, zero, half, three, eps);
                    }
                } else {
                    void* const actor = detail::ptrOf(mActor);
                    const f32 tx =
                        detail::readField<f32>(target, 0x48) - detail::readField<f32>(actor, 0x204);
                    const f32 ty =
                        detail::readField<f32>(target, 0x58) - detail::readField<f32>(actor, 0x214);
                    const f32 tz =
                        detail::readField<f32>(target, 0x68) - detail::readField<f32>(actor, 0x224);
                    target_dir->x = tx;
                    target_dir->y = ty;
                    target_dir->z = tz;
                    projectAndNormalize(target_dir.ptr(), phys, zero, half, three, eps);
                }
            }
            void* const actor = detail::ptrOf(mActor);
            const f32 dy =
                detail::readField<f32>(target, 0x4) - detail::readField<f32>(actor, 0x214);
            botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 16u, 0u, dy);
            detail::vcallAt<void>(this, 0xc, 0x134);
            copyVec3Raw(&mTargetDir, target_dir.ptr());
        }
    }

    botw::GuestLocal<sead::Vector3f> front_norm{};
    void* const actor = detail::ptrOf(mActor);
    const f32 fx = detail::readField<f32>(actor, 0x200);
    const f32 fy = detail::readField<f32>(actor, 0x210);
    const f32 fz = detail::readField<f32>(actor, 0x220);
    front_norm->x = fx;
    front_norm->y = fy;
    front_norm->z = fz;
    const f32 sq_len = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (sq_len > zero) {
        const f32 inv = guardInvSqrt(sq_len, half, three);
        front_norm->x = fx * inv;
        front_norm->y = fy * inv;
        front_norm->z = fz * inv;
    }

    botw::GuestLocal<sead::Vector3f> rot_axis{};
    botw::GuestLocal<be<f32>> rot_angle{};
    botw::abi::call<void>(0x037cd9b8u, rot_axis.ptr(), rot_angle.ptr(), front_norm.ptr(),
                          target_dir.ptr(), detail::globalPtr(0x10549de8u));

    const f32 scale =
        (static_cast<f32>(*rot_angle) * static_cast<f32>(*detail::ptrOf(mRotSubsAngRate_s))) *
        detail::readGlobal<f32>(0x10067630u);
    botw::GuestLocal<sead::Vector3f> ang_vel{};
    ang_vel->x = static_cast<f32>(rot_axis->x) * scale;
    ang_vel->y = static_cast<f32>(rot_axis->y) * scale;
    ang_vel->z = static_cast<f32>(rot_axis->z) * scale;
    botw::abi::call<void>(0x0344afc8u, phys, ang_vel.ptr());

    mFlags.set(Flag_Changeable);
}

void Guard::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

bool Guard::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x1006760cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100675fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100675ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100675dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100675ccu>>(type);
}

bool Guard::isChangeable() const { return true; }

BOTW_EXPORT(0x0226ac48, &Guard::enter_);
BOTW_EXPORT(0x0226b3cc, &Guard::loadParams_);

BOTW_EXPORT(0x0226b52c, &Guard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0226b66c, &Guard::isChangeable);

} // namespace uking::action
