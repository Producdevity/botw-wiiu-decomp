// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallDashUp.h"

#include "Game/Actor/Action/actionCommon.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct PlayerWallDashUpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x4);
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x950);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x64);
    be<u8> mFlag12a8{};
    BOTW_PAD(0x12a9, 0x1f);
    sead::Vector3f mTargetPos12c8{};
    BOTW_PAD(0x12d4, 0x18);
    be<u32> mAngle12ec{};
    BOTW_PAD(0x12f0, 0x3a4);
    be<u32> mAngle1694{};
    BOTW_PAD(0x1698, 0x18);
    be<u32> mAngle16b0{};
    BOTW_PAD(0x16b4, 0x430);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
    BOTW_PAD(0x1aec, 0x94);
    be<f32> mHeight1b80{};
};
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mTargetPos12c8, 0x12c8);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mAngle12ec, 0x12ec);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mAngle1694, 0x1694);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mAngle16b0, 0x16b0);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerWallDashUpActorView, mHeight1b80, 0x1b80);

} // namespace

void PlayerWallDashUp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerWallDashUpActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x00000002u;
    p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x00280000u;
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    p->mAngle12ec = (static_cast<u32>(p->mAngle16b0) + 0x80000000u) & mask;
    p->mTargetPos12c8.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.x)));
    p->mTargetPos12c8.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.y)));
    p->mTargetPos12c8.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.z)));
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 16u, 0u,
                          static_cast<f32>(p->mPos1238.y) - static_cast<f32>(p->mHeight1b80));
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101dce84u), 1u, -1.0f);
    p->mAngle1694 = p->mAngle12ec;
    const f32 spd = static_cast<f32>(p->mSpeed1ae4) * 0.25f;
    const f32 minSpd = static_cast<f32>(*detail::ptrOf(mMinSpeedF_s));
    f32 clamped = spd;
    if (spd < minSpd) {
        clamped = minSpd;
    } else if (spd > minSpd) {
        clamped = minSpd;
    }
    p->mSpeed1ae4 = clamped;
    p->mSpeed1ae8 = clamped;
    p->mFlag12a8 = 1;
    botw::abi::call<void>(0x02d97c40u, p, 0u, 0u);
}

void PlayerWallDashUp::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mMinSpeedF_s, "MinSpeedF");
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
}

bool PlayerWallDashUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b8u, 0x1049115cu, 0x101dce6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dce5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dce4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dce3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dce2cu>>(type);
}

bool PlayerWallDashUp::isChangeable() const { return true; }

void PlayerWallDashUp::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x840, static_cast<u32>((val_1 & 0xfff7ffffu)));
}

BOTW_EXPORT(0x02cf6334, &PlayerWallDashUp::enter_);
BOTW_EXPORT(0x02cf667c, &PlayerWallDashUp::leave_);
BOTW_EXPORT(0x02cf6690, &PlayerWallDashUp::loadParams_);

BOTW_EXPORT(0x02cf69e8, &PlayerWallDashUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf6b28, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf6b7c, &PlayerWallDashUp::isChangeable);

} // namespace uking::action
