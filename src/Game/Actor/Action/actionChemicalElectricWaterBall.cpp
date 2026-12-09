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

BOTW_EXPORT(0x0213fc84, &ChemicalElectricWaterBall::loadParams_);

} // namespace uking::action
