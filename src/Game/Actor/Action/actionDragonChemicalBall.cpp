// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonChemicalBall.h"

namespace uking::action {

bool DragonChemicalBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f88u, 0x10487f84u, 0x10033a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033a40u>>(type);
}

bool DragonChemicalBall::init_(sead::Heap* heap) { return true; }

void DragonChemicalBall::loadParams_() {
    getStaticParam(&mLife_s, "Life");
    getStaticParam(&mHitScale_s, "HitScale");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mHomingPower_s, "HomingPower");
    getStaticParam(&mHomingDistance_s, "HomingDistance");
    getStaticParam(&mHomingTime_s, "HomingTime");
}

BOTW_EXPORT(0x02169038, &DragonChemicalBall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02168268, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021682bc, &DragonChemicalBall::init_);
BOTW_EXPORT(0x02168778, &DragonChemicalBall::loadParams_);

} // namespace uking::action
