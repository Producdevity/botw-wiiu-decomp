// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefEscapeFreeMoveAction.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

struct DefEscapeActorView {
    BOTW_PAD(0x00, 0x1f8);
    Matrix34Buf mMtx;
    BOTW_PAD(0x228, 0x16c);
    gptr<void> mModel;
};
BOTW_CHECK_OFFSET(DefEscapeActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(DefEscapeActorView, mModel, 0x394);

[[maybe_unused]] f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * half_est;
}

} // namespace

bool DefEscapeFreeMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcecu, 0x10492cc8u, 0x102a6da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6d80u>>(type);
}

bool DefEscapeFreeMoveAction::init_([[maybe_unused]] sead::Heap* heap) { return true; }

void DefEscapeFreeMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!motion_ctrl) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    mPrevMoveMode = botw::abi::call<u32>(0x0344a464u, motion_ctrl);
    if (botw::abi::call<u32>(0x0344a464u, motion_ctrl) != 3u) {
        botw::GuestLocal<be<u32>> mode{3u};
        botw::abi::call<void>(0x0344a898u, motion_ctrl, mode.ptr());
    }

    const u32 rng = detail::readGlobal<u32>(0x1046c948u);
    mSnakePhase = botw::abi::call<u32>(0x030c499cu, rng);

    mRetryDuration = 15.0f;
    mRetryTimer = 15.0f;
    mRetryScale = -1.0f;

    const auto* actor = reinterpret_cast<const DefEscapeActorView*>(detail::ptrOf(mActor));
    const f32 ax = static_cast<f32>(actor->mMtx.m[3]);
    const f32 ay = static_cast<f32>(actor->mMtx.m[7]);
    const f32 az = static_cast<f32>(actor->mMtx.m[11]);

    mStartPos.x = ax;
    mStartPos.y = ay;
    mStartPos.z = az;
    mTargetPos.x = ax;
    mTargetPos.y = ay;
    mTargetPos.z = az;

    botw::GuestLocal<sead::Vector3f> escape_dir{};
    escape_dir->x = ax - static_cast<f32>(mTargetPos_d->x);
    escape_dir->y = ay - static_cast<f32>(mTargetPos_d->y);
    escape_dir->z = az - static_cast<f32>(mTargetPos_d->z);
    botw::abi::call<f32>(0x03c6fcf0u, escape_dir.ptr());

    const f32 dx = static_cast<f32>(escape_dir->x);
    const f32 dz = static_cast<f32>(escape_dir->z);
    const f32 xz_sq = std::fmaf(dx, dx, dz * dz);
    escape_dir->y = 0.0f;
    if (xz_sq > 0.0f) {
        const f32 inv = rsqrtFast(xz_sq);
        escape_dir->x = dx * inv;
        escape_dir->y = 0.0f * inv;
        escape_dir->z = dz * inv;
    }

    if (botw::abi::call<u32>(0x032bdbccu, this, escape_dir.ptr(),
                             static_cast<f32>(*mRunAwayDistanceMax_s)) == 0u) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    const f32 mx = static_cast<f32>(mTargetPos.x) - static_cast<f32>(mStartPos.x);
    const f32 my = static_cast<f32>(mTargetPos.y) - static_cast<f32>(mStartPos.y);
    const f32 mz = static_cast<f32>(mTargetPos.z) - static_cast<f32>(mStartPos.z);
    const f32 move_sq = std::fmaf(mz, mz, std::fmaf(mx, mx, my * my));
    mMoveDir.x = mx;
    mMoveDir.y = my;
    mMoveDir.z = mz;
    if (move_sq > 0.0f) {
        const f32 inv = rsqrtFast(move_sq);
        mMoveDir.x = mx * inv;
        mMoveDir.y = my * inv;
        mMoveDir.z = mz * inv;
    }

    botw::abi::call<void>(0x032bdea4u, this);
    const auto* cur_actor = reinterpret_cast<const DefEscapeActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0370dcf8u, detail::ptrOf(cur_actor->mModel), &mASKeyName_s, 0u, 0u, 1u,
                          -1.0f, -1.0f);
}

void DefEscapeFreeMoveAction::loadParams_() {
    getStaticParam(&mRunAwaySpeed_s, "RunAwaySpeed");
    getStaticParam(&mRunAwayAngleSpeed_s, "RunAwayAngleSpeed");
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mRunAwayDistanceMin_s, "RunAwayDistanceMin");
    getStaticParam(&mRunAwayHeightOffset_s, "RunAwayHeightOffset");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mInWater_s, "InWater");
    getStaticParam(&mIsSnake_s, "IsSnake");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032bdf8c, &DefEscapeFreeMoveAction::enter_);
BOTW_EXPORT(0x032bf298, &DefEscapeFreeMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032bf354, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032bdbc4, &DefEscapeFreeMoveAction::init_);
BOTW_EXPORT(0x032bed40, &DefEscapeFreeMoveAction::loadParams_);

} // namespace uking::action
