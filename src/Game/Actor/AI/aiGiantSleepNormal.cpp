// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantSleepNormal.h"

namespace uking::ai {

void GiantSleepNormal::loadParams_() {
    botw::abi::call<void>(0x028e85b4u, this); // base::loadParams_
    getStaticParam(&mForceAwakeDist_s, "ForceAwakeDist");
    getStaticParam(&mAwakeRbName_s, "AwakeRbName");
}

BOTW_EXPORT(0x02657a70, &GiantSleepNormal::loadParams_);

} // namespace uking::ai
