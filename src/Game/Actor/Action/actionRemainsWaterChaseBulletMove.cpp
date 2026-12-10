// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterChaseBulletMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainsWaterChaseBulletMove::loadParams_() {
    botw::abi::call<void>(0x0237b144u,
                          this); // uking::action::RemainsWaterBulletAction::loadParams_
    getStaticParam(&mBaseChaseSpd_s, "BaseChaseSpd");
    getStaticParam(&mMaxChaseSpd_s, "MaxChaseSpd");
    getStaticParam(&mChaseSpdRate_s, "ChaseSpdRate");
    getStaticParam(&mChaseAngleRate_s, "ChaseAngleRate");
    getStaticParam(&mDepthOffset_s, "DepthOffset");
    getStaticParam(&mMaxPredictFrame_s, "MaxPredictFrame");
    getStaticParam(&mMinPredictFrame_s, "MinPredictFrame");
    getStaticParam(&mStartPredictDist_s, "StartPredictDist");
    getStaticParam(&mEndPredictDist_s, "EndPredictDist");
    getStaticParam(&mWeakChaseTimer_s, "WeakChaseTimer");
    getStaticParam(&mBaseTargetOffset_s, "BaseTargetOffset");
    getStaticParam(&mBaseTargetRandOffset_s, "BaseTargetRandOffset");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

bool RemainsWaterChaseBulletMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2a4u, 0x1048a2a0u, 0x10094084u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x10094074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094054u>>(type);
}

bool RemainsWaterChaseBulletMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0237af10u, this, heap);
}
void RemainsWaterChaseBulletMove::leave_() { botw::abi::tail_call<void>(0x0237b0e4u, this); }

void RemainsWaterChaseBulletMove::calc_() {
    botw::abi::call<void>(0x0237b084u, this);
    u8 val_1 = detail::readField<u8>(this, 0xa0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x84));
    f32 fval_2 = detail::readField<f32>(this, 0x88);
    if (fval_2 > 1.1920929e-07f) {
        return;
    }
    detail::writeField<u8>(this, 0xa0, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0237f7e4, &RemainsWaterChaseBulletMove::calc_);
BOTW_EXPORT(0x0237f5bc, &RemainsWaterChaseBulletMove::init_);
BOTW_EXPORT(0x0237f840, &RemainsWaterChaseBulletMove::leave_);
BOTW_EXPORT(0x0237f844, &RemainsWaterChaseBulletMove::loadParams_);

BOTW_EXPORT(0x0237f568, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0237aebcu>);
BOTW_EXPORT(0x02380bd0, &RemainsWaterChaseBulletMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
