// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterExplodeBulletMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainsWaterExplodeBulletMove::loadParams_() {
    botw::abi::call<void>(0x0237b144u,
                          this); // uking::action::RemainsWaterBulletAction::loadParams_
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mCloseRadius_s, "CloseRadius");
    getStaticParam(&mChaseAngleMulRate_s, "ChaseAngleMulRate");
    getStaticParam(&mFarRadius_s, "FarRadius");
    getStaticParam(&mChaseRotSpdRate_s, "ChaseRotSpdRate");
    getStaticParam(&mChaseSpdRate_s, "ChaseSpdRate");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

bool RemainsWaterExplodeBulletMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2acu, 0x1048a2a8u, 0x10094348u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x10094338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094318u>>(type);
}

bool RemainsWaterExplodeBulletMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0237af10u, this, heap);
}

void RemainsWaterExplodeBulletMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x6c, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x84, 1.0f);
    detail::writeField<f32>(this, 0x80, 1.0f);
    botw::abi::tail_call<void>(0x0237af18u, this);
}

void RemainsWaterExplodeBulletMove::calc_() {
    botw::abi::call<void>(0x02380e1cu, this);
    botw::abi::call<void>(0x0237b084u, this);
}

BOTW_EXPORT(0x02380e00, &RemainsWaterExplodeBulletMove::enter_);
BOTW_EXPORT(0x02381fb0, &RemainsWaterExplodeBulletMove::calc_);
BOTW_EXPORT(0x02380dfc, &RemainsWaterExplodeBulletMove::init_);
BOTW_EXPORT(0x02382028, &RemainsWaterExplodeBulletMove::loadParams_);

BOTW_EXPORT(0x02380da8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0237aebcu>);
BOTW_EXPORT(0x02383304, &RemainsWaterExplodeBulletMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
