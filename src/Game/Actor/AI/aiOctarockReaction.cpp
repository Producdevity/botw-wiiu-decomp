// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockReaction.h"

namespace uking::ai {

void OctarockReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsWigBreackByGust_s, "IsWigBreackByGust");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

BOTW_EXPORT(0x027db008, &OctarockReaction::loadParams_);

} // namespace uking::ai
