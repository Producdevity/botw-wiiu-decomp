// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonItemShootUp.h"

namespace uking::action {

bool DragonItemShootUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fc0u, 0x10487fbcu, 0x1003436cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003435cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003434cu>>(type);
}

bool DragonItemShootUp::init_(sead::Heap* heap) { return true; }

void DragonItemShootUp::leave_() {}

void DragonItemShootUp::loadParams_() {
    getStaticParam(&mFlyAwaySpeed_s, "FlyAwaySpeed");
    getStaticParam(&mContactSpeedDownXZ_s, "ContactSpeedDownXZ");
    getStaticParam(&mContactSpeedDownY_s, "ContactSpeedDownY");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0216c190, &DragonItemShootUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0216b5c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0216b614, &DragonItemShootUp::init_);
BOTW_EXPORT(0x0216bb0c, &DragonItemShootUp::leave_);
BOTW_EXPORT(0x0216bb10, &DragonItemShootUp::loadParams_);

} // namespace uking::action
