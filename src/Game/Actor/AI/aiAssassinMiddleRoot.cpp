// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleRoot.h"

namespace uking::ai {

void AssassinMiddleRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mPodModelUnitIdx_s, "PodModelUnitIdx");
    getStaticParam(&mPodNodeName_s, "PodNodeName");
    getStaticParam(&mSheathOffset_s, "SheathOffset");
    getStaticParam(&mMagicUsePartsName_s, "MagicUsePartsName");
}

BOTW_EXPORT(0x02500a94, &AssassinMiddleRoot::loadParams_);

} // namespace uking::ai
