// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterChaseBulletFall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RemainsWaterChaseBulletFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a298u, 0x1048a29cu, 0x10093ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10093ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10093ec4u>>(type);
}

bool RemainsWaterChaseBulletFall::init_(sead::Heap* heap) { return true; }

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

BOTW_EXPORT(0x0237f078, &RemainsWaterChaseBulletFall::calc_);
BOTW_EXPORT(0x0237f358, &RemainsWaterChaseBulletFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237ed9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237edf0, &RemainsWaterChaseBulletFall::init_);
BOTW_EXPORT(0x0237f0e8, &RemainsWaterChaseBulletFall::loadParams_);

} // namespace uking::action
