// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderToClimb.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct PlayerLadderToClimbActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0xdbc);
    be<u32> mAngle16a0{};
};
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerLadderToClimbActorView, mAngle16a0, 0x16a0);

} // namespace

void PlayerLadderToClimb::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerLadderToClimbActorView*>(detail::ptrOf(mActor));
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00200000u;
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x00000010u;
    botw::abi::call<void>(0x02d69d08u, p);
    botw::GuestLocal<be<u32>> curAngle;
    botw::abi::call<void>(0x02d5a5d8u, p, curAngle.ptr());
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> diffAngle;
    botw::GuestLocal<be<u32>> threshAngle;
    *diffAngle = (static_cast<u32>(p->mAngle16a0) - static_cast<u32>(*curAngle)) & mask;
    *threshAngle = mask & 0x20000000u;
    const u32 side = botw::abi::call<u32>(0x02d69d4cu, p, diffAngle.ptr(), threshAngle.ptr());
    const f32 spd = (side == 2u) ? -1.0f : 1.0f;
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 1u, 0u, spd);
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101d2a58u), 1u, -1.0f);
}

void PlayerLadderToClimb::calc_() {
    void* actor = detail::ptrOf(mActor);
    f32 fx = detail::readField<f32>(actor, 0x1570);
    const f32 fy = detail::readField<f32>(actor, 0x1580);
    f32 fz = detail::readField<f32>(actor, 0x1590);
    const f32 sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (sq > detail::readGlobal<f32>(0x101d2a68u)) {
        const f32 inv = detail::invSqrt(sq);
        fx *= inv;
        fz *= inv;
    }
    const f32 angle = botw::abi::call<f32>(0x04210e90u, fx, fz);

    const auto* raw_vel =
        botw::abi::call<const sead::Vector3f*>(0x0370eda4u, detail::readPtr(actor, 0x394));
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = raw_vel->x;
    vel->y = raw_vel->y;
    vel->z = raw_vel->z;
    botw::abi::call<void>(0x037ce568u, vel.ptr(), angle);

    if (void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); phys != nullptr) {
        const f32 vel_scale = detail::readGlobal<f32>(0x101d2a74u);
        botw::GuestLocal<sead::Vector3f> scaled_vel;
        scaled_vel->x = static_cast<f32>(vel->x) * vel_scale;
        scaled_vel->y = static_cast<f32>(vel->y) * vel_scale;
        scaled_vel->z = static_cast<f32>(vel->z) * vel_scale;
        botw::abi::call<void>(0x0344ae90u, phys, scaled_vel.ptr());
    }

    const f32 dt = detail::getWorldDelta();
    auto* pos = detail::fieldPtr<sead::Vector3f>(detail::ptrOf(mActor), 0x12d4);
    pos->x = static_cast<f32>(pos->x) + static_cast<f32>(vel->x) * dt;
    pos->y = static_cast<f32>(pos->y) + static_cast<f32>(vel->y) * dt;
    pos->z = static_cast<f32>(pos->z) + static_cast<f32>(vel->z) * dt;
    detail::vcallAt<void>(this, 0x0c, 0x104);
}

bool PlayerLadderToClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff8cu, 0x1049102cu, 0x101d2a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2a30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2a00u>>(type);
}

bool PlayerLadderToClimb::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca6adc, &PlayerLadderToClimb::enter_);
BOTW_EXPORT(0x02ca6c04, &PlayerLadderToClimb::calc_);
BOTW_EXPORT(0x02ca725c, &PlayerLadderToClimb::isChangeable);
BOTW_EXPORT(0x02ca70c8, &PlayerLadderToClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7208, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca6a78,
            &constructActionWithPad<PlayerLadderToClimb, 0x101d2a80u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
