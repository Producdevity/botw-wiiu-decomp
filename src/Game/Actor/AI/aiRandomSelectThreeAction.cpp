// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectThreeAction.h"

namespace uking::ai {

void RandomSelectThreeAction::loadParams_() {
    botw::abi::call<void>(0x0284ccecu, this); // uking::ai::RandomSelectThreeActionBase::loadParams_
    getStaticParam(&mRateActionA_s, "RateActionA");
    getStaticParam(&mRateActionB_s, "RateActionB");
    getStaticParam(&mRateActionC_s, "RateActionC");
}

BOTW_EXPORT(0x0284c5c0, &RandomSelectThreeAction::loadParams_);

} // namespace uking::ai
