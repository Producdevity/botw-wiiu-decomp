// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEscape.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct Matrix33Buf {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(Matrix33Buf, 0x24);

f32 nextRandUnit01() {
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const u32 bits = (rnd >> 9) | 0x3f800000u;
    f32 val = 0.0f;
    std::memcpy(&val, &bits, sizeof(val));
    return val - 1.0f;
}

} // namespace

void NPCEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 min_dist = static_cast<f32>(*mMinDistance_s);
    const f32 max_dist = static_cast<f32>(*mMaxDistance_s);
    const f32 ang_range = static_cast<f32>(*mAngularRange_s);

    botw::abi::call<void>(0x0311638cu, this, params);

    mTimerCurrent = 300.0f;
    mTimerRate = -1.0f;
    mTimerDuration = 300.0f;

    void* actor = detail::ptrOf(mActor);
    mStartPos.x = detail::readField<f32>(actor, 0x204);
    mStartPos.y = detail::readField<f32>(actor, 0x214);
    mStartPos.z = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = static_cast<f32>(mStartPos.x) - static_cast<f32>(mTargetPos_d->x);
    dir->y = 0.0f;
    dir->z = static_cast<f32>(mStartPos.z) - static_cast<f32>(mTargetPos_d->z);
    const f32 len_sq = std::fmaf(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                 static_cast<f32>(dir->z) * static_cast<f32>(dir->z));
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        dir->x = static_cast<f32>(dir->x) * inv;
        dir->y = static_cast<f32>(dir->y) * inv;
        dir->z = static_cast<f32>(dir->z) * inv;
    }

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> rel_vel{};
    rel_vel->x = static_cast<f32>(mTargetVel_d->x) - detail::readField<f32>(cur_actor, 0x25c);
    rel_vel->y = static_cast<f32>(mTargetVel_d->y) - detail::readField<f32>(cur_actor, 0x260);
    rel_vel->z = static_cast<f32>(mTargetVel_d->z) - detail::readField<f32>(cur_actor, 0x264);

    botw::GuestLocal<sead::Vector3f> proj{};
    botw::abi::call<void>(0x037cfc78u, proj.ptr(), rel_vel.ptr(), dir.ptr());
    proj->y = 0.0f;

    const f32 xy_dot = static_cast<f32>(proj->x) * static_cast<f32>(dir->x) +
                       static_cast<f32>(proj->y) * static_cast<f32>(dir->y);
    const f32 dot = std::fmaf(static_cast<f32>(proj->z), static_cast<f32>(dir->z), xy_dot);
    botw::GuestLocal<sead::Vector3f> cross_vec{};
    botw::abi::call<void>(0x03c6fc8cu, proj.ptr(), dir.ptr(), cross_vec.ptr());
    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_vec.ptr());
    const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);

    u32 found = 0u;
    constexpr f32 kHalfPi = 1.5707963705062866f;
    if (angle < kHalfPi &&
        botw::abi::call<f32>(0x03c6fcf0u, proj.ptr()) > static_cast<f32>(*mVerticalEscapeSpeed_s)) {
        botw::GuestLocal<sead::Vector3f> esc_dir(*dir);
        botw::GuestLocal<sead::Vector3f> cross2{};
        botw::abi::call<void>(0x03c6fc8cu, dir.ptr(), detail::ptrOf(mTargetVel_d), cross2.ptr());
        const f32 sign = -(static_cast<f32>(cross2->y) >= 0.0f ? 1.0f : -1.0f);
        const f32 jitter = std::fmaf(nextRandUnit01(), 0.1745329201221466f, -0.0872664600610733f);
        const f32 rot_y = std::fmaf(kHalfPi, sign, jitter);
        botw::GuestLocal<sead::Vector3f> rot_vec{};
        rot_vec->x = 0.0f;
        rot_vec->y = rot_y;
        rot_vec->z = 0.0f;
        botw::GuestLocal<Matrix33Buf> mtx{};
        botw::abi::call<void>(0x020344ecu, mtx.ptr(), rot_vec.ptr());

        const f32 ex = static_cast<f32>(esc_dir->x);
        const f32 ey = static_cast<f32>(esc_dir->y);
        const f32 ez = static_cast<f32>(esc_dir->z);
        esc_dir->x = std::fmaf(
            static_cast<f32>(mtx->m[0][2]), ez,
            std::fmaf(static_cast<f32>(mtx->m[0][0]), ex, static_cast<f32>(mtx->m[0][1]) * ey));
        esc_dir->y = std::fmaf(
            static_cast<f32>(mtx->m[1][2]), ez,
            std::fmaf(static_cast<f32>(mtx->m[1][0]), ex, static_cast<f32>(mtx->m[1][1]) * ey));
        esc_dir->z = std::fmaf(
            static_cast<f32>(mtx->m[2][2]), ez,
            std::fmaf(static_cast<f32>(mtx->m[2][0]), ex, static_cast<f32>(mtx->m[2][1]) * ey));
        found = botw::abi::call<u32>(0x02312624u, this, esc_dir.ptr(), min_dist, 0.0f);
    } else {
        const f32 dist_span = max_dist - min_dist;
        for (s32 attempt = 0; attempt < 100; ++attempt) {
            const f32 dist = std::fmaf(nextRandUnit01(), dist_span, min_dist);
            found = botw::abi::call<u32>(0x02312624u, this, dir.ptr(), dist, ang_range);
            if (found != 0u)
                break;
        }
    }

    if (found == 0u) {
        const f32 dist_span = max_dist - min_dist;
        const f32 dist = std::fmaf(nextRandUnit01(), dist_span, min_dist);
        botw::GuestLocal<sead::Vector3f> neg_dir{};
        neg_dir->x = -static_cast<f32>(dir->x);
        neg_dir->y = -static_cast<f32>(dir->y);
        neg_dir->z = -static_cast<f32>(dir->z);
        found = botw::abi::call<u32>(0x02312624u, this, neg_dir.ptr(), dist, 0.2617993950843811f);
    }

    void* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (found == 0u || nav == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x03467784u, nav, 5.0f);
    detail::writeField<f32>(nav, 0x284, std::numeric_limits<f32>::infinity());
    mASName_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u, -1.0f);
}

void NPCEscape::calc_() {
#if BOTW_GUEST_LAYOUT
    void* const act_ctx = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    void* nav = nullptr;
    if (act_ctx != nullptr)
        nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);

    if (act_ctx == nullptr || nav == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mTimerCurrent);
    if (!(static_cast<f32>(mTimerCurrent) > detail::readGlobal<f32>(0x10082e5cu))) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x031164c8u, this);

    void* const actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> front_vec;
    detail::writeField<u32>(front_vec.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(front_vec.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(front_vec.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x0344a29cu, act_ctx, front_vec.ptr());
    botw::abi::call<void>(0x0344a2b8u, act_ctx, detail::readGlobal<f32>(0x10082e10u));
    botw::abi::call<void>(0x0344a2c8u, act_ctx, detail::readGlobal<f32>(0x10082e0cu));
    botw::abi::call<void>(0x02312f54u, this);

    const void* const as_vel =
        botw::abi::call<const void*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
    botw::GuestLocal<sead::Vector3f> move_vel;
    detail::writeField<u32>(move_vel.ptr(), 0x00, detail::readField<u32>(as_vel, 0x00));
    detail::writeField<u32>(move_vel.ptr(), 0x04, detail::readField<u32>(as_vel, 0x04));
    detail::writeField<u32>(move_vel.ptr(), 0x08, detail::readField<u32>(as_vel, 0x08));

    botw::GuestLocal<std::array<be<f32>, 12>> body_mtx;
    botw::abi::call<void>(0x0344e6a0u, act_ctx, body_mtx.ptr());
    botw::abi::call<void>(0x03c6fe08u, body_mtx.ptr(), move_vel.ptr(), move_vel.ptr());

    const f32 mult_60 = detail::readGlobal<f32>(0x10082e60u);
    if (botw::abi::call<u32>(0x02313004u, this, move_vel.ptr()) != 0u) {
        move_vel->x = detail::readGlobal<f32>(0x10549dd0u);
        move_vel->y = detail::readGlobal<f32>(0x10549dd4u);
        move_vel->z = detail::readGlobal<f32>(0x10549dd8u);
    }

    botw::GuestLocal<sead::Vector3f> vel_out;
    vel_out->x = static_cast<f32>(move_vel->x) * mult_60;
    vel_out->y = static_cast<f32>(move_vel->y) * mult_60;
    vel_out->z = static_cast<f32>(move_vel->z) * mult_60;

    botw::GuestLocal<sead::Vector3f> cur_vel;
    botw::abi::call<void>(0x0344a890u, act_ctx, cur_vel.ptr());
    detail::writeField<u32>(vel_out.ptr(), 0x04, detail::readField<u32>(cur_vel.ptr(), 0x04));
    botw::abi::call<void>(0x0344ae90u, act_ctx, vel_out.ptr());

    botw::GuestLocal<sead::Vector3f> nav_dir;
    detail::writeField<u32>(nav_dir.ptr(), 0x00, detail::readField<u32>(nav, 0x1fc));
    detail::writeField<u32>(nav_dir.ptr(), 0x04, detail::readField<u32>(nav, 0x200));
    detail::writeField<u32>(nav_dir.ptr(), 0x08, detail::readField<u32>(nav, 0x204));

    botw::GuestLocal<sead::Vector3f> cross_out;
    botw::GuestLocal<be<f32>> angle_out;
    botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), front_vec.ptr(),
                          nav_dir.ptr(), detail::globalPtr(0x10549de8u));

    const f32 signed_angle = static_cast<f32>(*angle_out) * static_cast<f32>(cross_out->y);

    botw::GuestLocal<sead::Vector3f> cur_ang_vel;
    botw::abi::call<void>(0x0344e698u, act_ctx, cur_ang_vel.ptr());

    const f32 k_e64 = detail::readGlobal<f32>(0x10082e64u);
    const f32 k_e68 = detail::readGlobal<f32>(0x10082e68u);
    const f32 scaled_x = static_cast<f32>(cur_ang_vel->x) * k_e64;
    const f32 scaled_y = static_cast<f32>(cur_ang_vel->y) * k_e64;
    const f32 scaled_z = static_cast<f32>(cur_ang_vel->z) * k_e64;
    const f32 desired_y = std::fmaf(signed_angle - scaled_y, k_e68, scaled_y);

    void* const world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const u32 offset = 0x3cu + (slot < 3u ? slot * 4u : 0u);
    void* const frame_ptr = detail::readPtr(world_mgr, static_cast<s32>(offset));
    const f32 dt = detail::readField<f32>(frame_ptr, 0);

    const f32 out_y =
        (std::fabs(desired_y * dt) > std::fabs(signed_angle)) ? (signed_angle / dt) : desired_y;

    botw::GuestLocal<sead::Vector3f> ang_vel_out;
    ang_vel_out->x = scaled_x * mult_60;
    ang_vel_out->y = out_y * mult_60;
    ang_vel_out->z = scaled_z * mult_60;
    botw::abi::call<void>(0x0344afc8u, act_ctx, ang_vel_out.ptr());
#endif
}

void NPCEscape::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMinDistance_s, "MinDistance");
    getStaticParam(&mAngularRange_s, "AngularRange");
    getStaticParam(&mVerticalEscapeSpeed_s, "VerticalEscapeSpeed");
    getStaticParam(&mIsTurnToTargetPos_s, "IsTurnToTargetPos");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

bool NPCEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cf4u, 0x10489cf0u, 0x10082df0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10082dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082d90u>>(type);
}

bool NPCEscape::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x68, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10082de0u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x68, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x68, static_cast<u32>(0u));
            return true;
        }
    }
}

BOTW_EXPORT(0x02312594, &NPCEscape::init_);
BOTW_EXPORT(0x02312988, &NPCEscape::enter_);
BOTW_EXPORT(0x02313250, &NPCEscape::calc_);
BOTW_EXPORT(0x023136bc, &NPCEscape::loadParams_);

BOTW_EXPORT(0x02312540, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02313da0, &NPCEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
