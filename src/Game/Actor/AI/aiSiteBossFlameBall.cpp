// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossFlameBall.h"

namespace uking::ai {

void SiteBossFlameBall::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this); // uking::ai::GanonFlameBall::loadParams_
    getStaticParam(&mChemicalIndex_s, "ChemicalIndex");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
    getStaticParam(&mCountOffset_s, "CountOffset");
    getStaticParam(&mIsInfluence_s, "IsInfluence");
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

BOTW_EXPORT(0x028b1a38, &SiteBossFlameBall::loadParams_);

} // namespace uking::ai
