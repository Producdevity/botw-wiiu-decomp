// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectTwoActionBase.h"

namespace uking::ai {

void RandomSelectTwoActionBase::loadParams_() {
    getStaticParam(&mCorrectRateToA_s, "CorrectRateToA");
    getStaticParam(&mCorrectRateToB_s, "CorrectRateToB");
}

BOTW_EXPORT(0x0284d5a4, &RandomSelectTwoActionBase::loadParams_);

} // namespace uking::ai
