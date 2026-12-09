// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainElectricCannonRoot.h"

namespace uking::ai {

void RemainElectricCannonRoot::loadParams_() {
    botw::abi::call<void>(0x0271529cu, this); // uking::ai::LargeCannonRoot::loadParams_
    getStaticParam(&mSearchMaxDistLoiter_s, "SearchMaxDistLoiter");
}

BOTW_EXPORT(0x0285ac78, &RemainElectricCannonRoot::loadParams_);

} // namespace uking::ai
