// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossMove.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

f32 invSqrtPriestMove(f32 x) {
    const f32 half = detail::readGlobal<f32>(0x10011318u);
    const f32 three = detail::readGlobal<f32>(0x1001131cu);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half;
    const f32 corr = -std::fmaf(est_sq, x, -three);
    return corr * half_est;
}

void copyActorPos(void* dst, const void* actor) {
    detail::writeField<u32>(dst, 0x00, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(dst, 0x04, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(dst, 0x08, detail::readField<u32>(actor, 0x224));
}

} // namespace

void PriestBossMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* phys_body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys_body == nullptr)
        return;

    void* actor = detail::ptrOf(mActor);
    const f32 vel_x = detail::readField<f32>(actor, 0x25c);
    const f32 vel_z = detail::readField<f32>(actor, 0x264);
    const f32 speed_sq = std::fmaf(vel_x, vel_x, vel_z * vel_z);
    const f32 zero = detail::readGlobal<f32>(0x10011310u);

    if (speed_sq > zero) {
        mSpeed = invSqrtPriestMove(speed_sq) * speed_sq;
    } else {
        mSpeed = zero * speed_sq;
    }

    botw::abi::call<void>(0x02b816e8u, mSub88, detail::ptrOf(mActor));

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(this, 0x6c, detail::readField<u32>(detail::ptrOf(mInitRotSpd_s), 0));
    detail::writeField<u32>(this, 0xc4, detail::readField<u32>(detail::ptrOf(mMaxRotSpd_s), 0));
    copyActorPos(&mPrevPos, actor);
    detail::copyWords(&mTargetDir, detail::ptrOf(mMoveTargetPos_d), 3u);

    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);

    const f32 dx = static_cast<f32>(mTargetDir.x) - pos_x;
    const f32 dy = static_cast<f32>(mTargetDir.y) - pos_y;
    const f32 dz = static_cast<f32>(mTargetDir.z) - pos_z;
    mTargetDir.x = dx;
    mTargetDir.y = dy;
    mTargetDir.z = dz;

    const f32 dist_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dist_sq > zero) {
        const f32 inv = invSqrtPriestMove(dist_sq);
        mTargetDir.x = static_cast<f32>(mTargetDir.x) * inv;
        mTargetDir.y = static_cast<f32>(mTargetDir.y) * inv;
        mTargetDir.z = static_cast<f32>(mTargetDir.z) * inv;
    }

    botw::abi::call<void>(0x0344c45cu, phys_body);
    botw::abi::call<void>(0x02b738c0u, phys_body, static_cast<f32>(mSpeed));

    mFirstCalc = 1u;
    if (detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c) != nullptr) {
        void* weapon_info = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
        const u16 weapon_kind = static_cast<u16>(detail::readField<u32>(weapon_info, 0x258));
        mIsWeapon5 = (weapon_kind == 5u) ? 1u : 0u;
    } else {
        mIsWeapon5 = 1u;
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x10011310u);
    const u32 one_bits = detail::readGlobal<u32>(0x10011314u);
    detail::writeField<u32>(this, 0x70, zero_bits);
    detail::writeField<u32>(this, 0x74, zero_bits);
    detail::writeField<u32>(this, 0x78, one_bits);
    detail::writeField<u32>(this, 0x7c, zero_bits);
    detail::writeField<u32>(this, 0x80, zero_bits);
    detail::writeField<u32>(this, 0x84, one_bits);

    const char* as_name = detail::ptrOf(mASName_s.mStringTop);
    if (static_cast<u8>(as_name[0]) != detail::readGlobal<u8>(0x10263a00u)) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 1u, 0u, 0u,
                              detail::readGlobal<f32>(0x10011320u));
    }

    mFlags.set(Flag_Changeable);
}

void PriestBossMove::calc_() {
    void* phys_body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys_body == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> actor_pos{};
    copyActorPos(actor_pos.ptr(), detail::ptrOf(mActor));

    f32 nx = std::bit_cast<f32>(detail::readField<u32>(phys_body, 0x40) ^ 0x80000000u);
    f32 ny = std::bit_cast<f32>(detail::readField<u32>(phys_body, 0x44) ^ 0x80000000u);
    f32 nz = std::bit_cast<f32>(detail::readField<u32>(phys_body, 0x48) ^ 0x80000000u);
    f32 norm_len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    const f32 zero = detail::readGlobal<f32>(0x10011310u);
    if (norm_len_sq > zero) {
        const f32 inv = invSqrtPriestMove(norm_len_sq);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        norm_len_sq *= inv;
    }

    botw::GuestLocal<sead::Vector3f> ground_normal{};
    if (norm_len_sq < detail::readGlobal<f32>(0x10011328u)) {
        detail::copyWords(ground_normal.ptr(), detail::globalPtr(0x10549de8u), 3u);
    } else {
        ground_normal->x = nx;
        ground_normal->y = ny;
        ground_normal->z = nz;
    }

    botw::GuestLocal<sead::Vector3f> move_dir{};
    const auto* target_pos = detail::ptrOf(mMoveTargetPos_d);
    move_dir->x = static_cast<f32>(target_pos->x) - static_cast<f32>(actor_pos->x);
    move_dir->y = static_cast<f32>(target_pos->y) - static_cast<f32>(actor_pos->y);
    move_dir->z = static_cast<f32>(target_pos->z) - static_cast<f32>(actor_pos->z);
    botw::abi::call<void>(0x037cfcc4u, move_dir.ptr(), move_dir.ptr(), ground_normal.ptr());

    const f32 mx = static_cast<f32>(move_dir->x);
    const f32 my = static_cast<f32>(move_dir->y);
    const f32 mz = static_cast<f32>(move_dir->z);
    f32 dist = std::fmaf(mz, mz, std::fmaf(mx, mx, my * my));
    if (dist > zero) {
        const f32 inv = invSqrtPriestMove(dist);
        move_dir->x = mx * inv;
        move_dir->y = my * inv;
        move_dir->z = mz * inv;
        dist *= inv;
    }

    botw::GuestLocal<sead::Vector3f> front_dir{};
    detail::vcallAt<void>(this, 0x0c, 0x104, front_dir.ptr());

    botw::GuestLocal<sead::Vector3f> steer_dir{};
    detail::copyWords(steer_dir.ptr(), move_dir.ptr(), 3u);
    detail::copyWords(&mTargetDir, move_dir.ptr(), 3u);

    const f32 one = detail::readGlobal<f32>(0x10011314u);
    if (detail::readField<u8>(detail::ptrOf(mIgnoreMoveDirCoHit_s), 0) == 0u &&
        botw::abi::call<u32>(0x02c1b38cu, detail::ptrOf(mActor), 0u) != 0u) {
        void* hit = botw::abi::call<void*>(0x02c1b350u, detail::ptrOf(mActor), 0u);
        botw::GuestLocal<sead::Vector3f> hit_dir{};
        detail::copyWords(hit_dir.ptr(), detail::addOffset(hit, 0x0c), 3u);
        botw::abi::call<void>(0x037cfcc4u, hit_dir.ptr(), hit_dir.ptr(), ground_normal.ptr());

        const f32 hx = static_cast<f32>(hit_dir->x);
        const f32 hy = static_cast<f32>(hit_dir->y);
        const f32 hz = static_cast<f32>(hit_dir->z);
        const f32 hit_len_sq = std::fmaf(hz, hz, std::fmaf(hx, hx, hy * hy));
        if (hit_len_sq > zero) {
            const f32 inv = invSqrtPriestMove(hit_len_sq);
            hit_dir->x = hx * inv;
            hit_dir->y = hy * inv;
            hit_dir->z = hz * inv;
        }

        const f32 neg_hx = -static_cast<f32>(hit_dir->x);
        const f32 neg_hy = -static_cast<f32>(hit_dir->y);
        const f32 neg_hz = -static_cast<f32>(hit_dir->z);
        const f32 dot = std::fmaf(neg_hz, static_cast<f32>(move_dir->z),
                                  neg_hx * static_cast<f32>(move_dir->x) +
                                      neg_hy * static_cast<f32>(move_dir->y));
        const f32 cos_thresh =
            botw::abi::call<f32>(0x0205495cu, detail::readGlobal<f32>(0x1001132cu));
        if (!(dot < cos_thresh)) {
            const f32 old_hx = static_cast<f32>(hit_dir->x);
            const f32 old_hz = static_cast<f32>(hit_dir->z);
            hit_dir->x = -old_hz;
            hit_dir->z = old_hx;
            if (detail::vcallAt<u32>(this, 0x0c, 0x11c, one, hit_dir.ptr(), actor_pos.ptr()) ==
                0u) {
                detail::copyWords(steer_dir.ptr(), hit_dir.ptr(), 3u);
            }
        }
    }

    const u32 check_res =
        detail::vcallAt<u32>(this, 0x0c, 0x11c, dist, front_dir.ptr(), actor_pos.ptr());
    u32 move_state = check_res;
    const f32 cliff_angle = detail::readField<f32>(detail::ptrOf(mFrontCliffAngle_s), 0);
    if (cliff_angle < zero) {
        move_state = 1u;
    } else {
        const f32 dot_front =
            std::fmaf(static_cast<f32>(move_dir->z), static_cast<f32>(front_dir->z),
                      static_cast<f32>(move_dir->x) * static_cast<f32>(front_dir->x) +
                          static_cast<f32>(move_dir->y) * static_cast<f32>(front_dir->y));
        const f32 cos_cliff = botw::abi::call<f32>(0x0205495cu, cliff_angle);
        if (dot_front < cos_cliff)
            move_state = 1u;
    }

    const u32 dir_check = detail::vcallAt<u32>(this, 0x0c, 0x124, move_dir.ptr());
    if (move_state != 0u && dir_check == 0u) {
        if (move_state != 2u) {
            detail::writeField<u32>(this, 0x70, detail::readGlobal<u32>(0x10011310u));
            detail::writeField<u32>(this, 0x74, detail::readGlobal<u32>(0x10011310u));
            detail::writeField<u32>(this, 0x78, detail::readGlobal<u32>(0x10011314u));
        }
        const s32 wall_limit = detail::readField<s32>(detail::ptrOf(mWallHitLimitTime_s), 0);
        if (static_cast<f32>(mWallHitTimer) > static_cast<f32>(wall_limit)) {
            setFailed();
            return;
        }
    } else {
        botw::abi::call<void>(0x037924b4u, &mWallHitTimer);
        const s32 wall_limit = detail::readField<s32>(detail::ptrOf(mWallHitLimitTime_s), 0);
        if (static_cast<f32>(mWallHitTimer) > static_cast<f32>(wall_limit)) {
            setFailed();
            return;
        }
    }

    if (move_state != 1u) {
        const s32 cliff_limit = detail::readField<s32>(detail::ptrOf(mMoveAngCliffLimitTime_s), 0);
        if (static_cast<f32>(mWallHitTimer) > static_cast<f32>(cliff_limit)) {
            setFailed();
            return;
        }
    }

    if (detail::vcallAt<u32>(this, 0x0c, 0x12c) != 0u) {
        setFailed();
        return;
    }

    const u32 blocked = (check_res == 0u) ? 1u : 0u;
    const f32 rot_diff = botw::abi::call<f32>(0x0208e320u, this, front_dir.ptr(), move_dir.ptr());
    const f32 weapon_spd = botw::abi::call<f32>(
        0x02b6bce4u, detail::ptrOf(mActor),
        static_cast<u32>(detail::readField<s32>(detail::ptrOf(mWeaponIdx_s), 0)));
    const f32 stop_dist = detail::readField<f32>(detail::ptrOf(mFinRadius_s), 0) + weapon_spd;

    detail::vcallAt<void>(this, 0x0c, 0x114, phys_body, steer_dir.ptr());

    const f32 jump_reduce = detail::readField<f32>(detail::ptrOf(mJumpUpSpeedReduceRatio_s), 0);
    if (jump_reduce < one) {
        botw::abi::call<void>(0x02b74344u, phys_body, jump_reduce);
    }

    botw::abi::call<void>(0x0208e35cu, this, &mSpeed, blocked, dir_check, static_cast<f32>(mSpeed),
                          stop_dist, dist, rot_diff);
    botw::abi::call<void>(0x02b738c4u, phys_body, front_dir.ptr(), static_cast<f32>(mSpeed));

    const f32 fin_min_dist = detail::readGlobal<f32>(0x10011338u);
    if (!(dist > fin_min_dist)) {
        detail::vcallAt<void>(this, 0x0c, 0x10c);
    } else if (dist < stop_dist) {
        const f32 dot_target =
            std::fmaf(static_cast<f32>(mTargetDir.z), static_cast<f32>(move_dir->z),
                      static_cast<f32>(mTargetDir.x) * static_cast<f32>(move_dir->x) +
                          static_cast<f32>(mTargetDir.y) * static_cast<f32>(move_dir->y));
        const f32 cos_fin = botw::abi::call<f32>(0x0205495cu, detail::readGlobal<f32>(0x1001133cu));
        if (!(dot_target < cos_fin) ||
            !(rot_diff > detail::readField<f32>(detail::ptrOf(mFinRotate_s), 0))) {
            detail::vcallAt<void>(this, 0x0c, 0x10c);
        }
    }

    detail::copyWords(&mPrevPos, actor_pos.ptr(), 3u);
    mFirstCalc = 0u;
}

void PriestBossMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWallHitLimitTime_s, "WallHitLimitTime");
    getStaticParam(&mMoveAngCliffLimitTime_s, "MoveAngCliffLimitTime");
    getStaticParam(&mNotMoveLimitTime_s, "NotMoveLimitTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mInitRotSpd_s, "InitRotSpd");
    getStaticParam(&mAccRotSpd_s, "AccRotSpd");
    getStaticParam(&mMaxRotSpd_s, "MaxRotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mFrontCliffDistance_s, "FrontCliffDistance");
    getStaticParam(&mFrontCliffAngle_s, "FrontCliffAngle");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mNotMoveDistanceThreshold_s, "NotMoveDistanceThreshold");
    getStaticParam(&mFollowGround_s, "FollowGround");
    getStaticParam(&mIgnoreLastCurve_s, "IgnoreLastCurve");
    getStaticParam(&mIgnoreDecelerationFrontCliff_s, "IgnoreDecelerationFrontCliff");
    getStaticParam(&mIgnoreMoveDirCoHit_s, "IgnoreMoveDirCoHit");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
}

bool PriestBossMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487138u, 0x10487134u, 0x10011300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100112f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100112e0u>>(type);
}

void PriestBossMove::leave_() {}

BOTW_EXPORT(0x0208e5c4, &PriestBossMove::calc_);
BOTW_EXPORT(0x0208ece0, &PriestBossMove::loadParams_);

BOTW_EXPORT(0x0208df7c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208fc2c, &PriestBossMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0208fce8, &PriestBossMove::leave_);

} // namespace uking::action
