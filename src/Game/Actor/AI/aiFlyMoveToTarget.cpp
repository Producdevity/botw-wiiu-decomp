// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyMoveToTarget.h"

namespace uking::ai {

void FlyMoveToTarget::loadParams_() {
    getStaticParam(&mMoveFailCount_s, "MoveFailCount");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FlyMoveToTarget::init_(sead::Heap* heap) { return true; }

void FlyMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mMoveState = 0;
    const f32 y = static_cast<f32>(mTargetPos_d->y) + static_cast<f32>(*mOffsetHeight_s);
    const f32 z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mTargetPos_d->z)));
    const f32 x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mTargetPos_d->x)));
    mGoalPos.z = z;
    mGoalPos.x = x;
    mSpeedScale = 1.0f;
    mMoveTimer = 0.0f;
    mGoalPos.y = y;
    mHasArrived = false;
    mFailCounter = 0;
    mRetryCounter = 0;
    mStuckTimer = 0.0f;
    botw::abi::call<void>(0x0261b638u, this, params);
}

void FlyMoveToTarget::leave_() {}

bool FlyMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfdcu, 0x1048bfe0u, 0x100f81c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f81b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f81a8u>>(type);
}

BOTW_EXPORT(0x0261c640, &FlyMoveToTarget::loadParams_);

BOTW_EXPORT(0x0261b0c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261b11c, &FlyMoveToTarget::init_);
BOTW_EXPORT(0x0261b9f0, &FlyMoveToTarget::enter_);
BOTW_EXPORT(0x0261c63c, &FlyMoveToTarget::leave_);
BOTW_EXPORT(0x0261cda0, &FlyMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
