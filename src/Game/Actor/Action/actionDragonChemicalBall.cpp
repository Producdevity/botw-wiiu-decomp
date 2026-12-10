// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonChemicalBall.h"

#include "Game/Actor/Action/actionCommon.h"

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

void DragonChemicalBall::leave_() {
    botw::abi::call<void>(0x02c1a1fcu, detail::ptrOf(mActor), 0u);
    botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x031983c8u, res_1, 0u);
}

BOTW_EXPORT(0x0216870c, &DragonChemicalBall::leave_);
BOTW_EXPORT(0x02169038, &DragonChemicalBall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02168268, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021682bc, &DragonChemicalBall::init_);
BOTW_EXPORT(0x02168778, &DragonChemicalBall::loadParams_);

} // namespace uking::action
