// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkJumpToTargetOnDownEnd.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Buf, 0x30);

[[maybe_unused]] f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * half_est;
}

} // namespace

bool ForkJumpToTargetOnDownEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bdcu, 0x10488bd8u, 0x10054f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054f58u>>(type);
}

bool ForkJumpToTargetOnDownEnd::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void ForkJumpToTargetOnDownEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    actor_pos->x = detail::readField<f32>(actor, 0x204);
    actor_pos->y = detail::readField<f32>(actor, 0x214);
    actor_pos->z = detail::readField<f32>(actor, 0x224);

    const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
    const f32 zero = detail::readGlobal<f32>(0x10054f54u);
    const f32 dx = static_cast<f32>(target_pos->x) - static_cast<f32>(actor_pos->x);
    const f32 dz = static_cast<f32>(target_pos->z) - static_cast<f32>(actor_pos->z);
    mJumpDir.x = dx;
    mJumpDir.y = zero;
    mJumpDir.z = dz;

    f32 dist = std::fmaf(dx, dx, dz * dz);
    if (dist > zero) {
        const f32 inv = rsqrtFast(dist);
        mJumpDir.x = static_cast<f32>(mJumpDir.x) * inv;
        mJumpDir.y = static_cast<f32>(mJumpDir.y) * inv;
        mJumpDir.z = static_cast<f32>(mJumpDir.z) * inv;
        dist = dist * inv;
    }

    botw::GuestLocal<sead::Vector3f> jump_target;
    const bool basis_by_target = detail::readBool(*detail::ptrOf(mIsBasisByTarget_s));
    if (basis_by_target) {
        const f32 jump_dist = static_cast<f32>(*detail::ptrOf(mJumpDist_s));
        const f32 min_dist = static_cast<f32>(*detail::ptrOf(mJumpMinDist_s));
        if (dist + jump_dist < min_dist) {
            jump_target->x =
                static_cast<f32>(mJumpDir.x) * min_dist + static_cast<f32>(actor_pos->x);
            jump_target->y =
                static_cast<f32>(mJumpDir.y) * min_dist + static_cast<f32>(actor_pos->y);
            jump_target->z =
                static_cast<f32>(mJumpDir.z) * min_dist + static_cast<f32>(actor_pos->z);
        } else {
            jump_target->x =
                static_cast<f32>(target_pos->x) + static_cast<f32>(mJumpDir.x) * jump_dist;
            jump_target->y = actor_pos->y;
            jump_target->z =
                static_cast<f32>(target_pos->z) + static_cast<f32>(mJumpDir.z) * jump_dist;
        }
    } else {
        const f32 jump_dist = static_cast<f32>(*detail::ptrOf(mJumpDist_s));
        const f32 scale = detail::readGlobal<f32>(0x10054f90u);
        const f32 ox = static_cast<f32>(mJumpDir.x) * jump_dist * scale;
        const f32 oy = static_cast<f32>(mJumpDir.y) * jump_dist * scale;
        const f32 oz = static_cast<f32>(mJumpDir.z) * jump_dist;
        jump_target->x = static_cast<f32>(actor_pos->x) + ox;
        jump_target->y = static_cast<f32>(actor_pos->y) + oy;
        jump_target->z = static_cast<f32>(actor_pos->z) + (oz + oz);
    }

    if (detail::readBool(*detail::ptrOf(mOnGround_s))) {
        const auto* ey = detail::globalPtr<sead::Vector3f>(0x10549de8u);
        if (detail::readBool(*detail::ptrOf(mIsBasisByTarget_s))) {
            botw::GuestLocal<sead::Vector3f> down;
            down->x = -static_cast<f32>(ey->x);
            down->y = -static_cast<f32>(ey->y);
            down->z = -static_cast<f32>(ey->z);
            botw::abi::call<void>(0x02b67150u, jump_target.ptr(), jump_target.ptr(), down.ptr(),
                                  detail::readGlobal<f32>(0x10054f94u));
        } else {
            botw::GuestLocal<be<f32>> ground_y;
            if (botw::abi::call<bool>(0x02b636b4u, ground_y.ptr(), jump_target.ptr())) {
                jump_target->y = *ground_y;
            } else {
                botw::GuestLocal<sead::Vector3f> down;
                down->x = -static_cast<f32>(ey->x);
                down->y = -static_cast<f32>(ey->y);
                down->z = -static_cast<f32>(ey->z);
                botw::abi::call<void>(0x02b67150u, jump_target.ptr(), jump_target.ptr(), down.ptr(),
                                      detail::readGlobal<f32>(0x10054f98u));
            }
        }
    }

    void* mover = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (mover) {
        botw::GuestLocal<be<f32>> speed_out(zero);
        botw::GuestLocal<be<f32>> time_out(zero);
        botw::GuestLocal<sead::Vector3f> gravity;
        botw::abi::call<void>(0x02b6659cu, gravity.ptr(), detail::ptrOf(mActor));

        const f32 dt_sq = detail::readGlobal<f32>(0x10054f9cu);
        botw::GuestLocal<sead::Vector3f> scaled_grav;
        scaled_grav->x = static_cast<f32>(gravity->x) * dt_sq;
        scaled_grav->y = static_cast<f32>(gravity->y) * dt_sq;
        scaled_grav->z = static_cast<f32>(gravity->z) * dt_sq;

        botw::abi::call<void>(0x02b651a4u, speed_out.ptr(), time_out.ptr(), actor_pos.ptr(),
                              jump_target.ptr(), scaled_grav.ptr(),
                              static_cast<f32>(*detail::ptrOf(mJumpHeight_s)));

        mInitJumpSpeed = *speed_out;
        mJumpSpeed = *speed_out;
        botw::abi::call<void>(0x0344a2b8u, mover, detail::readGlobal<f32>(0x10054fa0u));
        botw::abi::call<void>(0x03448b44u, mover, static_cast<f32>(*speed_out));

        const f32 angle = static_cast<f32>(*detail::ptrOf(mAngleDir_s));
        if (detail::readGlobal<f32>(0x10054fa4u) > angle ||
            angle > detail::readGlobal<f32>(0x10054fa8u)) {
            botw::GuestLocal<sead::Vector3f> rot_vec;
            rot_vec->x = zero;
            rot_vec->y = angle;
            rot_vec->z = zero;
            botw::GuestLocal<Matrix34Buf> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), &mJumpDir, &mJumpDir);
        }

        botw::abi::call<void>(0x02b63230u, mover, &mJumpDir);
        botw::abi::call<void>(0x0344e840u, mover, static_cast<f32>(*detail::ptrOf(mJumpHeight_s)));
        botw::abi::call<void>(0x0344a3e8u, mover, 1);
    }

    mFlag4c = 1;
    mFlag4d = 0;
}

void ForkJumpToTargetOnDownEnd::calc_() {
    if (mFlag4c != 0) {
        mFlag4c = 0;
        return;
    }

    auto* actor = detail::ptrOf(mActor);
    void* mover = botw::abi::call<void*>(0x037966a8u, actor);
    if (mover) {
        const f32 speed_scale = detail::readGlobal<f32>(0x10054facu);
        botw::abi::call<void>(0x03448b44u, mover, static_cast<f32>(mJumpSpeed) * speed_scale);
        botw::abi::call<void>(0x02b63230u, mover, &mJumpDir);
    }

    const f32 end_speed = static_cast<f32>(*detail::ptrOf(mEndGrSpeed_s));
    if (detail::readField<f32>(actor, 0x260) > end_speed)
        mFlag4d = 1;
    if (mFlag4d != 0 && !(detail::readField<f32>(actor, 0x260) > end_speed)) {
        detail::setFinished(this);
        return;
    }
    if (botw::abi::call<bool>(0x02c1b6c0u, actor, 0u))
        detail::setFinished(this);
}

void ForkJumpToTargetOnDownEnd::leave_() {}

void ForkJumpToTargetOnDownEnd::loadParams_() {
    getStaticParam(&mAngleDir_s, "AngleDir");
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mLimitSpeed_s, "LimitSpeed");
    getStaticParam(&mEndGrSpeed_s, "EndGrSpeed");
    getStaticParam(&mJumpMinDist_s, "JumpMinDist");
    getStaticParam(&mOnGround_s, "OnGround");
    getStaticParam(&mIsBasisByTarget_s, "IsBasisByTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0220ffd0, &ForkJumpToTargetOnDownEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220f3e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220f434, &ForkJumpToTargetOnDownEnd::init_);
BOTW_EXPORT(0x0220f43c, &ForkJumpToTargetOnDownEnd::enter_);
BOTW_EXPORT(0x0220f974, &ForkJumpToTargetOnDownEnd::calc_);
BOTW_EXPORT(0x0220fa80, &ForkJumpToTargetOnDownEnd::leave_);
BOTW_EXPORT(0x0220fa84, &ForkJumpToTargetOnDownEnd::loadParams_);

} // namespace uking::action
