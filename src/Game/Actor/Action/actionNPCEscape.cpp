// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEscape.h"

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
BOTW_EXPORT(0x023136bc, &NPCEscape::loadParams_);

BOTW_EXPORT(0x02312540, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02313da0, &NPCEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
