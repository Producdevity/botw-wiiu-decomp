// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyDropItemRoot.h"

namespace uking::ai {

void PreyDropItemRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mMaxDropCount_s, "MaxDropCount");
    getStaticParam(&mForceDeleteInterval_s, "ForceDeleteInterval");
    getStaticParam(&mInitialVelocity_s, "InitialVelocity");
}

BOTW_EXPORT(0x027eef90, &PreyDropItemRoot::loadParams_);

} // namespace uking::ai
