// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletWait.h"

namespace uking::action {

void RemainsWaterBulletWait::loadParams_() {
    botw::abi::call<void>(0x0237b144u,
                          this); // uking::action::RemainsWaterBulletAction::loadParams_
    getStaticParam(&mMaxChaseAngle_s, "MaxChaseAngle");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

bool RemainsWaterBulletWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a27cu, 0x1048a278u, 0x10093ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x10093cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10093cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10093cb0u>>(type);
}

BOTW_EXPORT(0x0237de70, &RemainsWaterBulletWait::loadParams_);

BOTW_EXPORT(0x0237ddd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0237aebcu>);
BOTW_EXPORT(0x0237ebe0, &RemainsWaterBulletWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
