// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalElectricWaterBall.h"

namespace uking::action {

void ChemicalElectricWaterBall::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mScaleKeep_s, "ScaleKeep");
    getAITreeVariable(&mChemicalBulletBindActor_a, "ChemicalBulletBindActor");
}

bool ChemicalElectricWaterBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c58u, 0x10487c5cu, 0x1002b5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1002b578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1002b568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b548u>>(type);
}

BOTW_EXPORT(0x0213fc84, &ChemicalElectricWaterBall::loadParams_);

BOTW_EXPORT(0x02140084, &ChemicalElectricWaterBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
