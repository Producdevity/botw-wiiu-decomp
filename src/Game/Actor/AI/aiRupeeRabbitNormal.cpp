// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRupeeRabbitNormal.h"

namespace uking::ai {

void RupeeRabbitNormal::loadParams_() {
    botw::abi::call<void>(0x027f606cu, this); // uking::ai::PreyNormal::loadParams_
    getMapUnitParam(&mDeleteEndNushiTime_m, "DeleteEndNushiTime");
}

BOTW_EXPORT(0x0287984c, &RupeeRabbitNormal::loadParams_);

} // namespace uking::ai
