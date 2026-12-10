// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct RigidBodyFlagsView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(RigidBodyFlagsView, mFlags, 0x50);

struct BulletActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<RigidBodyFlagsView> mRigidBody;
};
BOTW_CHECK_OFFSET(BulletActorView, mRigidBody, 0xf4);

} // namespace

void RemainsWaterBulletAction::loadParams_() {
    getStaticParam(&mSignASFrame_s, "SignASFrame");
    getStaticParam(&mMaxRotSpd_s, "MaxRotSpd");
    getStaticParam(&mMinRotSpd_s, "MinRotSpd");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIgnroeWater_s, "IgnroeWater");
    getStaticParam(&mIgnoreGravity_s, "IgnoreGravity");
    getStaticParam(&mUseParentRevDirRot_s, "UseParentRevDirRot");
    getStaticParam(&mSignASName_s, "SignASName");
}

bool RemainsWaterBulletAction::init_(sead::Heap* heap) { return true; }

void RemainsWaterBulletAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.reset(0x04);

    const f32 end_timer =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mEndTimer_s))));
    const f32 duration = end_timer > 0.0f ? end_timer : 0.0f;
    mSignPlayed = 0;
    mElapsedTime = -1.0f;
    mRemainTime = duration;
    mTotalTime = duration;

    auto* actor = reinterpret_cast<BulletActorView*>(detail::ptrOf(mActor));
    auto* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;

    mPrevIgnoreGravity = (static_cast<u32>(rb->mFlags) & 0x00100000u) != 0 ? 1 : 0;

    const u8 ignore_water = *reinterpret_cast<const u8*>(detail::ptrOf(mIgnroeWater_s));
    if (ignore_water != 0)
        rb->mFlags = static_cast<u32>(rb->mFlags) | 0x00100000u;
    else
        rb->mFlags = static_cast<u32>(rb->mFlags) & ~0x00100000u;

    mPrevGravityScale = botw::abi::call<f32>(0x0348d008u, rb);

    const u8 ignore_gravity = *reinterpret_cast<const u8*>(detail::ptrOf(mIgnoreGravity_s));
    botw::abi::call<void>(0x0348cfa4u, rb, ignore_gravity != 0 ? 0.0f : 1.0f);
}

void RemainsWaterBulletAction::leave_() {
    auto* actor = reinterpret_cast<BulletActorView*>(detail::ptrOf(mActor));
    auto* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;

    if (static_cast<u8>(mPrevIgnoreGravity) != 0)
        rb->mFlags = static_cast<u32>(rb->mFlags) | 0x00100000u;
    else
        rb->mFlags = static_cast<u32>(rb->mFlags) & ~0x00100000u;

    botw::abi::tail_call<void>(0x0348cfa4u, rb, static_cast<f32>(mPrevGravityScale));
}

bool RemainsWaterBulletAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x100936d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100936c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100936b8u>>(type);
}

BOTW_EXPORT(0x0237af18, &RemainsWaterBulletAction::enter_);
BOTW_EXPORT(0x0237b0e4, &RemainsWaterBulletAction::leave_);
BOTW_EXPORT(0x0237b144, &RemainsWaterBulletAction::loadParams_);

BOTW_EXPORT(0x0237aebc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237af10, &RemainsWaterBulletAction::init_);
BOTW_EXPORT(0x0237bdd4, &RemainsWaterBulletAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
