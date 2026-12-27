// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefEscapeFreeMoveAction.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "random/seadRandom.h"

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
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 half_est = static_cast<f32>(est * 0.5);
    const f32 sq = static_cast<f32>(est * est);
    const f32 nr = -std::fmaf(sq, x, -3.0f);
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

void DefEscapeFreeMoveAction::calc_() {
    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!motion_ctrl) {
        detail::setFailed(this);
        return;
    }

    const auto* actor = reinterpret_cast<const DefEscapeActorView*>(detail::ptrOf(mActor));
    const f32 ax = static_cast<f32>(actor->mMtx.m[3]);
    const f32 ay = static_cast<f32>(actor->mMtx.m[7]);
    const f32 az = static_cast<f32>(actor->mMtx.m[11]);

    botw::GuestLocal<sead::Vector3f> diff_vec{};
    diff_vec->x = ax - static_cast<f32>(mStartPos.x);
    diff_vec->y = ay - static_cast<f32>(mStartPos.y);
    diff_vec->z = az - static_cast<f32>(mStartPos.z);
    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff_vec.ptr());
    if (dist > static_cast<f32>(*mRunAwayDistanceMax_s)) {
        detail::setFinished(this);
        return;
    }

    if (detail::readBool(*mInWater_s)) {
        const void* actor_raw = detail::ptrOf(mActor);
        if (detail::readField<u8>(actor_raw, 0x437) == 0u) {
            detail::setFinished(this);
            return;
        }
        const f32 water_y = detail::readField<f32>(actor_raw, 0x474);
        if (water_y - ay < detail::readGlobal<f32>(0x102a6de0u)) {
            detail::setFinished(this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x032be27cu, this) == 0u) {
        const f32 retry_dur = detail::readGlobal<f32>(0x102a6dc8u);
        mRetryTimer = retry_dur;
        mRetryDuration = retry_dur;
        mRetryScale = detail::readGlobal<f32>(0x102a6dccu);
    } else {
        botw::abi::call<void>(0x037924b4u, &mRetryTimer);
        if (!(static_cast<f32>(mRetryTimer) > detail::readGlobal<f32>(0x102a6de4u))) {
            detail::setFinished(this);
            return;
        }
    }

    botw::abi::call<void>(0x032bdea4u, this);

    botw::GuestLocal<sead::Vector3f> target_dir{};
    std::memcpy(target_dir.ptr(), &mMoveDir, sizeof(sead::Vector3f));

    const f32 three = detail::readGlobal<f32>(0x102a6dd4u);
    const f32 half = detail::readGlobal<f32>(0x102a6dd0u);
    const f32 one = detail::readGlobal<f32>(0x102a6db4u);
    const f32 zero = detail::readGlobal<f32>(0x102a6db0u);

    if (detail::readBool(*mIsSnake_s)) {
        const u32 phase = static_cast<u32>(mSnakePhase);
        const u32 table_off = (phase >> 20u) & 0xff0u;
        const u64 bias_bits =
            (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(phase & 0x00ffffffu);
        const f32 frac =
            static_cast<f32>(std::bit_cast<f64>(bias_bits) - detail::readGlobal<f64>(0x102a6dd8u)) *
            detail::readGlobal<f32>(0x102a6de8u);
        const f32 cos_slope = detail::readGlobal<f32>(0x10261374u + table_off);
        const f32 cos_base = detail::readGlobal<f32>(0x10261370u + table_off);
        const f32 angle_y =
            detail::readGlobal<f32>(0x102a6decu) * std::fmaf(cos_slope, frac, cos_base);

        botw::GuestLocal<sead::Vector3f> rot_vec{};
        rot_vec->x = zero;
        rot_vec->y = angle_y;
        rot_vec->z = zero;

        botw::GuestLocal<Matrix34Buf> rot_mtx{};
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_vec.ptr());

        const f32 tx = static_cast<f32>(target_dir->x);
        const f32 ty = static_cast<f32>(target_dir->y);
        const f32 tz = static_cast<f32>(target_dir->z);
        const f32 nx = std::fmaf(
            static_cast<f32>(rot_mtx->m[2]), tz,
            std::fmaf(static_cast<f32>(rot_mtx->m[0]), tx, static_cast<f32>(rot_mtx->m[1]) * ty));
        const f32 ny = std::fmaf(
            static_cast<f32>(rot_mtx->m[5]), tz,
            std::fmaf(static_cast<f32>(rot_mtx->m[3]), tx, static_cast<f32>(rot_mtx->m[4]) * ty));
        const f32 nz = std::fmaf(
            static_cast<f32>(rot_mtx->m[8]), tz,
            std::fmaf(static_cast<f32>(rot_mtx->m[6]), tx, static_cast<f32>(rot_mtx->m[7]) * ty));
        target_dir->x = nx;
        target_dir->y = ny;
        target_dir->z = nz;

        const f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
        if (len_sq > zero) {
            const f32 inv = rsqrtFast(len_sq);
            target_dir->x = nx * inv;
            target_dir->y = ny * inv;
            target_dir->z = nz * inv;
        }

        auto* rng_inst = detail::readGlobalPtr<sead::Random>(0x1046c948u);
        const u32 rng = rng_inst ? rng_inst->getU32() : 0u;
        const f32 rand_01 = std::bit_cast<f32>((rng >> 9u) | 0x3f800000u) - one;
        const f32 step_f = std::fmaf(rand_01, three, detail::readGlobal<f32>(0x102a6df0u)) *
                           detail::readGlobal<f32>(0x102a6df4u);
        const u64 conv = botw::abi::call<u64>(0x0421184cu, static_cast<f64>(step_f));
        mSnakePhase = phase + static_cast<u32>(conv & 0xffffffffull);
    }

    botw::GuestLocal<sead::Vector3f> cur_dir{};
    detail::copyWords(cur_dir.ptr(), detail::fieldPtr(motion_ctrl, 0x34), 3u);
    const f32 angle_speed = static_cast<f32>(*mRunAwayAngleSpeed_s);

    botw::GuestLocal<sead::Vector3f> cross_vec{};
    botw::abi::call<void>(0x03c6fc8cu, cur_dir.ptr(), target_dir.ptr(), cross_vec.ptr());

    const f32 dot_xy = (static_cast<f32>(cur_dir->x) * static_cast<f32>(target_dir->x)) +
                       (static_cast<f32>(cur_dir->y) * static_cast<f32>(target_dir->y));
    const f32 dot =
        std::fmaf(static_cast<f32>(cur_dir->z), static_cast<f32>(target_dir->z), dot_xy);

    if (!((dot + one) > detail::readGlobal<f32>(0x102a6df8u))) {
        detail::rotateVecByQuat(*cur_dir, zero, zero, zero, one);
    } else {
        const f32 cos_max = botw::abi::call<f32>(0x04210d48u, angle_speed);
        f32 qx = zero;
        f32 qy = zero;
        f32 qz = zero;
        f32 qw = zero;
        if (cos_max > dot) {
            const f32 two_cos_plus_one = (cos_max + one) + (cos_max + one);
            const f32 qw_half_inv = (two_cos_plus_one > zero) ? rsqrtFast(two_cos_plus_one) : zero;
            const f32 sin_max = botw::abi::call<f32>(0x04210514u, angle_speed);
            const f32 one_minus_dot_sq = detail::nmsub(dot, dot, one);
            const f32 s = (one_minus_dot_sq > zero) ? (sin_max * rsqrtFast(one_minus_dot_sq))
                                                    : (sin_max * zero);
            const f32 q_scale = qw_half_inv * s;
            qx = static_cast<f32>(cross_vec->x) * q_scale;
            qy = static_cast<f32>(cross_vec->y) * q_scale;
            qz = static_cast<f32>(cross_vec->z) * q_scale;
            qw = (two_cos_plus_one * qw_half_inv) * half;
        } else {
            const f32 two_dot_plus_one = (dot + one) + (dot + one);
            if (two_dot_plus_one > zero) {
                const f32 q_scale = rsqrtFast(two_dot_plus_one);
                qx = static_cast<f32>(cross_vec->x) * q_scale;
                qy = static_cast<f32>(cross_vec->y) * q_scale;
                qz = static_cast<f32>(cross_vec->z) * q_scale;
                qw = (two_dot_plus_one * q_scale) * half;
            }
        }
        detail::rotateVecByQuat(*cur_dir, qx, qy, qz, qw);
    }

    const f32 cx = static_cast<f32>(cur_dir->x);
    const f32 cy = static_cast<f32>(cur_dir->y);
    const f32 cz = static_cast<f32>(cur_dir->z);
    const f32 cur_len_sq = std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy));
    if (cur_len_sq > zero) {
        const f32 inv = rsqrtFast(cur_len_sq);
        cur_dir->x = cx * inv;
        cur_dir->y = cy * inv;
        cur_dir->z = cz * inv;
    }

    botw::abi::call<void>(0x0344a29cu, motion_ctrl, cur_dir.ptr());

    botw::GuestLocal<sead::Vector3f> xz_dir{};
    std::memcpy(&xz_dir->x, &cur_dir->x, sizeof(f32));
    xz_dir->y = zero;
    std::memcpy(&xz_dir->z, &cur_dir->z, sizeof(f32));
    const f32 xzx = static_cast<f32>(xz_dir->x);
    const f32 xzz = static_cast<f32>(xz_dir->z);
    const f32 xz_sq = std::fmaf(xzz, xzz, xzx * xzx);
    if (xz_sq > zero) {
        const f32 inv = rsqrtFast(xz_sq);
        xz_dir->x = xzx * inv;
        xz_dir->y = zero * inv;
        xz_dir->z = xzz * inv;
    }
    botw::abi::call<void>(0x0344b2bcu, motion_ctrl, xz_dir.ptr());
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
BOTW_EXPORT(0x032be518, &DefEscapeFreeMoveAction::calc_);
BOTW_EXPORT(0x032bf298, &DefEscapeFreeMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032bf354, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032bdbc4, &DefEscapeFreeMoveAction::init_);
BOTW_EXPORT(0x032bed40, &DefEscapeFreeMoveAction::loadParams_);

} // namespace uking::action
