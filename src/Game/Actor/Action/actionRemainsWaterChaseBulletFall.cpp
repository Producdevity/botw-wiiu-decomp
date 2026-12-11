// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterChaseBulletFall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ChaseBulletRigidBodyView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ChaseBulletRigidBodyView, mFlags, 0x50);

struct ChaseBulletActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<ChaseBulletRigidBodyView> mRigidBody;
    BOTW_PAD(0xf8, 0x11c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x17c);
    gptr<void> mModel;
    BOTW_PAD(0x398, 0x9f);
    be<u8> mIsInWater;
    BOTW_PAD(0x438, 0x3c);
    be<f32> mWaterSurfaceY;
};
BOTW_CHECK_OFFSET(ChaseBulletActorView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(ChaseBulletActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ChaseBulletActorView, mModel, 0x394);
BOTW_CHECK_OFFSET(ChaseBulletActorView, mIsInWater, 0x437);
BOTW_CHECK_OFFSET(ChaseBulletActorView, mWaterSurfaceY, 0x474);

struct MemberFuncRef {
    be<u32> mDelta;
    be<u32> mAddr;
};

} // namespace

bool RemainsWaterChaseBulletFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a298u, 0x1048a29cu, 0x10093ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10093ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10093ec4u>>(type);
}

bool RemainsWaterChaseBulletFall::init_(sead::Heap* heap) { return true; }

void RemainsWaterChaseBulletFall::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 end_timer =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mEndTimer_s))));
    mRemainTime = end_timer;
    mElapsedTime = -1.0f;
    mTotalTime = end_timer;

    auto* actor = reinterpret_cast<ChaseBulletActorView*>(detail::ptrOf(mActor));
    auto* rb = detail::ptrOf(actor->mRigidBody);
    if (rb != nullptr) {
        mPrevWaterFlag = (static_cast<u32>(rb->mFlags) & 0x00100000u) != 0 ? 1 : 0;
        rb->mFlags = static_cast<u32>(rb->mFlags) | 0x00100000u;

        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x0237edf8u, vel.ptr(), this);
        botw::abi::call<void>(0x03489708u, rb, vel.ptr(), 1.1920928955078125e-07f);
    }

    actor = reinterpret_cast<ChaseBulletActorView*>(detail::ptrOf(mActor));
    void* model = detail::ptrOf(actor->mModel);
    if (model != nullptr) {
        botw::GuestLocal<MemberFuncRef> set_fn;
        set_fn->mDelta = 0x0000ffffu;
        set_fn->mAddr = 0x03715de4u;
        botw::abi::call<void>(0x0370e720u, model, 0u, 0u, set_fn.ptr(), 0.0f);
    }
}

void RemainsWaterChaseBulletFall::loadParams_() {
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mSetVelocity_s, "SetVelocity");
    getStaticParam(&mSetVelocityFromWeapon_s, "SetVelocityFromWeapon");
}

void RemainsWaterChaseBulletFall::calc_() {
    f32 fval_1 = detail::readField<f32>(this, 0x20);
    if (!(fval_1 > 1.1920929e-07f)) {
        return;
    }
    botw::abi::tail_call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
}

void RemainsWaterChaseBulletFall::leave_() {
    auto* actor = reinterpret_cast<ChaseBulletActorView*>(detail::ptrOf(mActor));
    auto* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;
    if (static_cast<u8>(mPrevWaterFlag) != 0)
        rb->mFlags = static_cast<u32>(rb->mFlags) | 0x00100000u;
    else
        rb->mFlags = static_cast<u32>(rb->mFlags) & ~0x00100000u;
}

bool RemainsWaterChaseBulletFall::isFinished() {
    auto* actor = reinterpret_cast<ChaseBulletActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0)
        return true;

    const f32 in_water_depth = static_cast<f32>(*detail::ptrOf(mInWaterDepth_s));
    if (!(in_water_depth < 0.0f)) {
        if (static_cast<u8>(actor->mIsInWater) == 0) {
            if (!(0.0f < in_water_depth))
                return true;
        } else {
            const f32 submerge =
                static_cast<f32>(actor->mWaterSurfaceY) - static_cast<f32>(actor->mPosY);
            if (!(submerge < in_water_depth))
                return true;
        }
    }

    if (static_cast<f32>(*detail::ptrOf(mEndTimer_s)) > 0.0f) {
        if (!(static_cast<f32>(mRemainTime) > 1.1920928955078125e-07f))
            return true;
    }
    return false;
}

BOTW_EXPORT(0x0237ef94, &RemainsWaterChaseBulletFall::enter_);
BOTW_EXPORT(0x0237f078, &RemainsWaterChaseBulletFall::calc_);
BOTW_EXPORT(0x0237f094, &RemainsWaterChaseBulletFall::leave_);
BOTW_EXPORT(0x0237f19c, &RemainsWaterChaseBulletFall::isFinished);
BOTW_EXPORT(0x0237f358, &RemainsWaterChaseBulletFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237ed9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237edf0, &RemainsWaterChaseBulletFall::init_);
BOTW_EXPORT(0x0237f0e8, &RemainsWaterChaseBulletFall::loadParams_);

} // namespace uking::action
