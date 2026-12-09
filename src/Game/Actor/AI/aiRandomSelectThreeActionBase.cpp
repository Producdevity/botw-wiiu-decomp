// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectThreeActionBase.h"

namespace uking::ai {

void RandomSelectThreeActionBase::loadParams_() {
    getStaticParam(&mCorrectRatioA_s, "CorrectRatioA");
    getStaticParam(&mCorrectRatioB_s, "CorrectRatioB");
    getStaticParam(&mCorrectRatioC_s, "CorrectRatioC");
}

BOTW_EXPORT(0x0284ccec, &RandomSelectThreeActionBase::loadParams_);

} // namespace uking::ai
