// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStartFlying.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct CollaboActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
};
BOTW_CHECK_OFFSET(CollaboActorView, mRigidF4, 0xf4);

} // namespace

void CollaboShootingStartFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mVec3c.x = 0.0f;
    mVec3c.y = 0.0f;
    mVec3c.z = 0.0f;
    const f32 maxT = static_cast<f32>(*detail::ptrOf(mMaxTime_s));
    const f32 minT = static_cast<f32>(*detail::ptrOf(mMinTime_s));
    const f32 diff = maxT - minT;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const f32 rf = std::bit_cast<f32>((r >> 9) | 0x3f800000u) - 1.0f;
    mDuration48 = std::fmaf(rf, diff, minT) * 30.0f;
    botw::abi::call<void>(0x0214790cu, this);
    auto* actor = reinterpret_cast<CollaboActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0348cfa4u, detail::ptrOf(actor->mRigidF4), 0.0f);
}

bool CollaboShootingStartFlying::init_(sead::Heap* heap) { return true; }

void CollaboShootingStartFlying::leave_() {}

void CollaboShootingStartFlying::loadParams_() {
    getStaticParam(&mMaxTime_s, "InitialVelocityMax");
    getStaticParam(&mMinTime_s, "InitialVelocityMin");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getAITreeVariable(&mCollaboShootingStarId_a, "CollaboShootingStarId");
    auto* star_id = detail::ptrOf(mCollaboShootingStarId_a);
    detail::vcallAt<void>(star_id, 0x04, 0x1c);
    botw::GuestLocal<sead::SafeString> tmp(star_id->cstr());
    botw::abi::call<void>(0x030b0cb8u, &mStarIdName, tmp.ptr());
    detail::vcallAt<void>(tmp.ptr(), 0x04, 0x1c);
    mStarIdHash = botw::abi::call<u32>(0x030c5d30u, tmp->cstr());
}

bool CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cf4u, 0x10487cf0u, 0x1002cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cf34u>>(type);
}

BOTW_EXPORT(0x021478b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02147904, &CollaboShootingStartFlying::init_);
BOTW_EXPORT(0x02147aa4, &CollaboShootingStartFlying::enter_);
BOTW_EXPORT(0x021485f4, &CollaboShootingStartFlying::leave_);
BOTW_EXPORT(0x021485f8, &CollaboShootingStartFlying::loadParams_);
BOTW_EXPORT(0x021487f8, &CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
