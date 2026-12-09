// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalEnemyRoot.h"

namespace uking::ai {

void ChemicalEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mIsElementNoHit_s, "IsElementNoHit");
    getStaticParam(&mIsElectricWater_s, "IsElectricWater");
    getStaticParam(&mColorASName_s, "ColorASName");
}

BOTW_EXPORT(0x0253ca18, &ChemicalEnemyRoot::loadParams_);

} // namespace uking::ai
